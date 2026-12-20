// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/cutefish/cutefish_settings.h"

#include <array>
#include <string>
#include <utility>

#include "base/environment.h"
#include "base/functional/bind.h"
#include "base/functional/callback_helpers.h"
#include "base/logging.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/scoped_refptr.h"
#include "base/memory/weak_ptr.h"
#include "base/strings/cstring_view.h"
#include "base/strings/string_util.h"
#include "build/build_config.h"
#include "ui/cutefish/cutefish_palette.h"
#include "ui/native_theme/native_theme.h"

#if BUILDFLAG(IS_LINUX)
#include "build/config/linux/dbus/buildflags.h"
#if BUILDFLAG(USE_DBUS)
#include "components/dbus/thread_linux/dbus_thread_linux.h"
#include "components/dbus/utils/name_has_owner.h"
#include "dbus/bus.h"
#include "dbus/message.h"
#include "dbus/object_path.h"
#include "dbus/object_proxy.h"
#endif  // BUILDFLAG(USE_DBUS)
#endif  // BUILDFLAG(IS_LINUX)

namespace cutefish {

CutefishSettings::CutefishSettings() = default;

CutefishSettings::~CutefishSettings() = default;

// static
CutefishSettings* CutefishSettings::GetInstance() {
  static base::NoDestructor<CutefishSettings> instance;
  return instance.get();
}

void CutefishSettings::SetDarkMode(std::optional<bool> dark) {
  if (dark_mode_ == dark) {
    return;
  }
  dark_mode_ = dark;

  // The desktop's word wins over the toolkit default, which on the fallback
  // theme is always light.  key.color_mode comes from here
  // (NativeTheme::GetColorProviderKey()), so every colour lookup follows it.
  //
  // Writing the native theme directly is safe on this path: the comment in
  // ui/linux/portal_settings_linux.cc warns against it for GTK and Qt, whose
  // OsSettingsProviders write the same value back.  The fallback theme has no
  // provider, so nothing races with this.
  if (ui::NativeTheme* theme =
          ui::NativeTheme::GetInstanceForNativeUi()) {
    theme->set_preferred_color_scheme(
        dark.value_or(false)
            ? ui::NativeTheme::PreferredColorScheme::kDark
            : ui::NativeTheme::PreferredColorScheme::kLight);
  }
  NotifyChanged();
}

void CutefishSettings::SetAccent(std::optional<SkColor> accent) {
  if (accent_ == accent) {
    return;
  }
  accent_ = accent;
  NotifyChanged();
}

void CutefishSettings::SetContinuousCorners(bool continuous) {
  if (continuous_corners_ == continuous) {
    return;
  }
  continuous_corners_ = continuous;
  NotifyChanged();
}

void CutefishSettings::SetColoredWindowControls(bool colored) {
  if (colored_window_controls_ == colored) {
    return;
  }
  colored_window_controls_ = colored;
  // Only the frame repaints, but going through NotifyChanged keeps the caption
  // controls in step with everything else that watches the appearance.
  NotifyChanged();
}

void CutefishSettings::ApplyToNativeTheme() {
  ui::NativeTheme* theme = ui::NativeTheme::GetInstanceForNativeUi();
  if (!theme || !accent_.has_value()) {
    return;
  }
  // key.user_color comes from here, and ui/color/ref_color_mixer.cc builds the
  // whole Material ramp from it when user_color_source is kAccent.
  theme->set_user_color(accent_);
  theme->NotifyOnNativeThemeUpdated();
}

base::CallbackListSubscription CutefishSettings::AddObserver(
    base::RepeatingClosure callback) {
  return observers_.Add(std::move(callback));
}

void CutefishSettings::NotifyChanged() {
  ApplyToNativeTheme();
  observers_.Notify();
}

bool IsCutefishDesktop() {
  static const bool is_cutefish = []() {
    std::unique_ptr<base::Environment> env = base::Environment::Create();

    // The desktop names itself in these, the same variables
    // base::nix::GetDesktopEnvironment() reads.  There is no
    // DESKTOP_ENVIRONMENT_CUTEFISH in base/nix/xdg_util.h, so the name is
    // matched here instead.
    for (base::cstring_view variable : std::array<base::cstring_view, 3>{
             "XDG_CURRENT_DESKTOP", "DESKTOP_SESSION", "XDG_SESSION_DESKTOP"}) {
      std::optional<std::string> value = env->GetVar(variable);
      if (value && base::ToLowerASCII(*value).find("cutefish") !=
                       std::string::npos) {
        return true;
      }
    }
    return false;
  }();
  return is_cutefish;
}

#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)

namespace {

// The D-Bus names in cutefish-toolkit/src/ui/appearance.cpp: kService, kPath,
// kInterface.
constexpr char kService[] = "org.cutefish.Services";
constexpr char kObjectPath[] = "/org/cutefish/Services/Appearance";
constexpr char kInterface[] = "org.cutefish.Services.Appearance";

constexpr char kPropertiesInterface[] = "org.freedesktop.DBus.Properties";
constexpr char kGetAllMethod[] = "GetAll";
constexpr char kPropertiesChangedSignal[] = "PropertiesChanged";

// The property names appearance.cpp's apply() matches.
constexpr char kIsDarkMode[] = "isDarkMode";
constexpr char kAccentColor[] = "accentColor";
constexpr char kContinuousCorners[] = "continuousCorners";
constexpr char kColoredWindowControls[] = "coloredWindowControls";

// Reads one a{sv} dictionary and hands each recognised property to
// CutefishSettings.  Values the desktop reports under other names - wallpaper,
// cursor, fonts - are skipped, as they change nothing the browser draws here.
void ApplyDictionary(dbus::MessageReader* array_reader) {
  CutefishSettings* settings = CutefishSettings::GetInstance();

  while (array_reader->HasMoreData()) {
    dbus::MessageReader entry(nullptr);
    if (!array_reader->PopDictEntry(&entry)) {
      return;
    }

    std::string key;
    if (!entry.PopString(&key)) {
      continue;
    }

    dbus::MessageReader value(nullptr);
    if (!entry.PopVariant(&value)) {
      continue;
    }

    if (key == kIsDarkMode) {
      bool dark = false;
      if (value.PopBool(&dark)) {
        settings->SetDarkMode(dark);
      }
    } else if (key == kAccentColor) {
      int32_t index = 0;
      if (value.PopInt32(&index)) {
        settings->SetAccent(AccentColorByIndex(index));
      }
    } else if (key == kContinuousCorners) {
      bool continuous = false;
      if (value.PopBool(&continuous)) {
        settings->SetContinuousCorners(continuous);
      }
    } else if (key == kColoredWindowControls) {
      bool colored = false;
      if (value.PopBool(&colored)) {
        settings->SetColoredWindowControls(colored);
      }
    }
  }
}

class AppearanceWatcher {
 public:
  static AppearanceWatcher* GetInstance() {
    static base::NoDestructor<AppearanceWatcher> instance;
    return instance.get();
  }

  AppearanceWatcher(const AppearanceWatcher&) = delete;
  AppearanceWatcher& operator=(const AppearanceWatcher&) = delete;

  void Start() {
    if (started_) {
      return;
    }
    started_ = true;

    // Calling a method on a service that is not running waits for a timeout
    // instead of failing at once, so ask whether it is there first.
    dbus_utils::NameHasOwner(
        bus_.get(), kService,
        base::BindOnce(&AppearanceWatcher::OnServiceHasOwner,
                       weak_factory_.GetWeakPtr()));
  }

 private:
  friend class base::NoDestructor<AppearanceWatcher>;

  AppearanceWatcher() : bus_(dbus_thread_linux::GetSharedSessionBus()) {}
  ~AppearanceWatcher() = default;

  void OnServiceHasOwner(std::optional<bool> name_has_owner) {
    if (!name_has_owner.value_or(false)) {
      VLOG(1) << kService << " is not running; keeping the toolkit defaults";
      return;
    }

    proxy_ = bus_->GetObjectProxy(kService, dbus::ObjectPath(kObjectPath));
    proxy_->ConnectToSignal(
        kPropertiesInterface, kPropertiesChangedSignal,
        base::BindRepeating(&AppearanceWatcher::OnPropertiesChanged,
                            weak_factory_.GetWeakPtr()),
        base::BindOnce(&AppearanceWatcher::OnSignalConnected,
                       weak_factory_.GetWeakPtr()));

    dbus::MethodCall call(kPropertiesInterface, kGetAllMethod);
    dbus::MessageWriter writer(&call);
    writer.AppendString(kInterface);
    proxy_->CallMethodWithErrorResponse(
        &call, dbus::ObjectProxy::TIMEOUT_USE_DEFAULT,
        base::BindOnce(&AppearanceWatcher::OnGetAll,
                       weak_factory_.GetWeakPtr()));
  }

  void OnSignalConnected(const std::string& interface,
                         const std::string& signal,
                         bool succeeded) {
    if (!succeeded) {
      VLOG(1) << "Cannot connect to " << signal << " of " << interface;
    }
  }

  void OnGetAll(dbus::Response* response, dbus::ErrorResponse* error) {
    if (!response) {
      VLOG(1) << kGetAllMethod << " on " << kService << " failed";
      return;
    }

    dbus::MessageReader reader(response);
    dbus::MessageReader array(nullptr);
    if (!reader.PopArray(&array)) {
      LOG(WARNING) << "Malformed " << kGetAllMethod << " reply from "
                   << kService;
      return;
    }
    ApplyDictionary(&array);
  }

  // PropertiesChanged, whose body is (interface_name, changed, invalidated).
  void OnPropertiesChanged(dbus::Signal* signal) {
    dbus::MessageReader reader(signal);

    std::string interface_name;
    if (!reader.PopString(&interface_name) || interface_name != kInterface) {
      return;
    }

    dbus::MessageReader changed(nullptr);
    if (!reader.PopArray(&changed)) {
      return;
    }
    ApplyDictionary(&changed);
  }

  scoped_refptr<dbus::Bus> bus_;
  raw_ptr<dbus::ObjectProxy> proxy_ = nullptr;
  bool started_ = false;

  base::WeakPtrFactory<AppearanceWatcher> weak_factory_{this};
};

}  // namespace

void CutefishSettings::StartWatching() {
  if (watching_) {
    return;
  }
  watching_ = true;
  AppearanceWatcher::GetInstance()->Start();
}

#else  // !IS_LINUX || !USE_DBUS

void CutefishSettings::StartWatching() {}

#endif  // BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)

}  // namespace cutefish
