// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/cutefish/cutefish_appearance_watcher.h"

#include <string>
#include <utility>

#include "base/functional/bind.h"
#include "base/functional/callback_helpers.h"
#include "base/logging.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/scoped_refptr.h"
#include "base/memory/weak_ptr.h"
#include "base/no_destructor.h"
#include "build/build_config.h"
#include "chrome/browser/ui/cutefish/cutefish_appearance.h"
#include "chrome/browser/ui/cutefish/cutefish_palette.h"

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

#if BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)

namespace {

// appearance.cpp: kService, kPath, kInterface.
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
// CutefishAppearance.  Values the desktop reports under other names - wallpaper,
// cursor, fonts - are skipped, as they change nothing the browser draws here.
void ApplyDictionary(dbus::MessageReader* array_reader) {
  CutefishAppearance* appearance = CutefishAppearance::GetInstance();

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
        appearance->SetDarkMode(dark);
      }
    } else if (key == kAccentColor) {
      int32_t index = 0;
      if (value.PopInt32(&index)) {
        appearance->SetAccent(AccentColorByIndex(index));
      }
    } else if (key == kContinuousCorners) {
      bool continuous = false;
      if (value.PopBool(&continuous)) {
        appearance->SetContinuousCorners(continuous);
      }
    } else if (key == kColoredWindowControls) {
      bool colored = false;
      if (value.PopBool(&colored)) {
        appearance->SetColoredWindowControls(colored);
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
      VLOG(1) << kService << " is not running; keeping the browser's own theme";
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
    writer.WriteString(kInterface);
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
      LOG(WARNING) << "Malformed " << kGetAllMethod << " reply from " << kService;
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

void StartCutefishAppearanceWatcher() {
  AppearanceWatcher::GetInstance()->Start();
}

#else  // !IS_LINUX || !USE_DBUS

void StartCutefishAppearanceWatcher() {}

#endif  // BUILDFLAG(IS_LINUX) && BUILDFLAG(USE_DBUS)

}  // namespace cutefish
