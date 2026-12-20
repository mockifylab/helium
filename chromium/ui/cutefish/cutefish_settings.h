// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_SETTINGS_H_
#define UI_CUTEFISH_CUTEFISH_SETTINGS_H_

#include <optional>

#include "base/callback_list.h"
#include "base/functional/callback.h"
#include "base/no_destructor.h"
#include "third_party/skia/include/core/SkColor.h"

namespace cutefish {

// What the Cutefish desktop has decided the appearance should be.
//
// The values come from cutefish-services over D-Bus
// (org.cutefish.Services.Appearance, see cutefish-toolkit/src/ui/appearance.cpp)
// and, for the colour scheme, from the freedesktop portal that
// xdg-desktop-portal-cutefish publishes.  When neither is running the defaults
// below stand, which are the toolkit's own defaults.
//
// Dark mode and the accent are pushed into ui::NativeTheme, which puts them in
// every ui::ColorProviderKey it hands out: NativeTheme::GetColorProviderKey()
// sets key.color_mode from preferred_color_scheme() and key.user_color from
// user_color().  Colour lookups therefore read them from the key rather than
// from here, which keeps Chromium's own cache invalidation in charge of
// redrawing when the desktop changes.
class CutefishSettings {
 public:
  static CutefishSettings* GetInstance();

  CutefishSettings(const CutefishSettings&) = delete;
  CutefishSettings& operator=(const CutefishSettings&) = delete;

  // nullopt while the desktop has not said, in which case the browser's own
  // theme choice stands.
  std::optional<bool> dark_mode() const { return dark_mode_; }
  std::optional<SkColor> accent() const { return accent_; }

  // theme.h: continuousCorners.  Squircle corners are approximated by a plain
  // radius in Chromium, because ui/gfx draws circular rrects.
  bool continuous_corners() const { return continuous_corners_; }
  // theme.h: coloredWindowControls.  False draws the glassy plates, which is
  // the desktop default; true draws red, amber and green dots instead.
  bool colored_window_controls() const { return colored_window_controls_; }

  // Whether the palette should be read as dark right now, taking the desktop's
  // word when it has said and falling back to the browser's choice otherwise.
  bool IsDarkMode() const { return dark_mode_.value_or(false); }

  // Sets one property and, when it changed, tells the desktop theme so the
  // window colours are rebuilt.
  void SetDarkMode(std::optional<bool> dark);
  void SetAccent(std::optional<SkColor> accent);
  void SetContinuousCorners(bool continuous);
  void SetColoredWindowControls(bool colored);

  // Re-reads the desktop's dark mode and accent into ui::NativeTheme.  Called
  // when something else has replaced those, such as the browser's theme picker
  // or the freedesktop portal answering after the desktop.
  void ApplyToNativeTheme();

  // Fires whenever any of the above changes, on the UI thread.  Views use this
  // to repaint art that Chromium's colour provider does not cover.
  base::CallbackListSubscription AddObserver(
      base::RepeatingClosure callback);

  // Connects to org.cutefish.Services and starts following its appearance
  // properties.  Safe to call more than once; does nothing when D-Bus or the
  // desktop is absent.  Called from the browser process startup.
  void StartWatching();

 private:
  friend class base::NoDestructor<CutefishSettings>;

  CutefishSettings();
  ~CutefishSettings();

  void NotifyChanged();

  std::optional<bool> dark_mode_;
  std::optional<SkColor> accent_;
  // The toolkit defaults, theme.h: continuousCorners = true and
  // coloredWindowControls = false.
  bool continuous_corners_ = true;
  bool colored_window_controls_ = false;
  bool watching_ = false;

  base::RepeatingClosureList observers_;
};

// True when this session is Cutefish Desktop, worked out from the environment
// variables the desktop sets.  Cached; the answer cannot change while the
// process runs.
bool IsCutefishDesktop();

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_SETTINGS_H_
