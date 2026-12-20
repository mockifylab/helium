// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_APPEARANCE_H_
#define CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_APPEARANCE_H_

#include <optional>

#include "base/callback_list.h"
#include "base/functional/callback.h"
#include "base/no_destructor.h"
#include "third_party/skia/include/core/SkColor.h"

namespace cutefish {

// What the Cutefish desktop has decided the appearance should be, kept in step
// with cutefish-services by CutefishAppearanceWatcher.
//
// The dark mode and the accent are pushed into ui::NativeTheme, which puts them
// in every ui::ColorProviderKey it hands out (NativeTheme::GetColorProviderKey()
// sets key.color_mode from preferred_color_scheme() and key.user_color from
// user_color()).  Colour lookups therefore read them from the key rather than
// from here, which keeps Chromium's own cache invalidation in charge of redrawing
// when the desktop changes.
class CutefishAppearance {
 public:
  static CutefishAppearance* GetInstance();

  CutefishAppearance(const CutefishAppearance&) = delete;
  CutefishAppearance& operator=(const CutefishAppearance&) = delete;

  // nullopt while the desktop has not said, in which case the browser's own
  // theme choice stands.
  std::optional<bool> dark_mode() const { return dark_mode_; }
  std::optional<SkColor> accent() const { return accent_; }

  // theme.h: continuousCorners, which the compositor reports as true.  Squircle
  // corners are approximated by a plain radius in Chromium; see the frame patch.
  bool continuous_corners() const { return continuous_corners_; }
  // theme.h: coloredWindowControls.  False draws the glassy plates, which is the
  // desktop default and what this port wants; true would draw red, yellow and
  // green dots instead.
  bool colored_window_controls() const { return colored_window_controls_; }

  // Sets one property and, when it changed, tells the desktop theme so the
  // window colours are rebuilt.  `from_desktop` is false for the browser's own
  // settings page, whose choice must not be overwritten by the desktop.
  void SetDarkMode(std::optional<bool> dark);
  void SetAccent(std::optional<SkColor> accent);
  void SetContinuousCorners(bool continuous);
  void SetColoredWindowControls(bool colored);

  // Re-reads the desktop's accent into ui::NativeTheme.  Called when something
  // else has replaced the user colour, such as the browser's theme picker.
  void ApplyToNativeTheme();

  // Fires whenever any of the above changes, on the UI thread.
  base::CallbackListSubscription AddObserver(
      base::RepeatingClosure callback);

 private:
  friend class base::NoDestructor<CutefishAppearance>;

  CutefishAppearance();
  ~CutefishAppearance();

  void NotifyChanged();

  std::optional<bool> dark_mode_;
  std::optional<SkColor> accent_;
  bool continuous_corners_ = true;
  bool colored_window_controls_ = false;

  base::RepeatingClosureList observers_;
};

}  // namespace cutefish

#endif  // CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_APPEARANCE_H_
