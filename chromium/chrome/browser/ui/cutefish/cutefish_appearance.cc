// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/cutefish/cutefish_appearance.h"

#include "build/build_config.h"
#include "ui/native_theme/native_theme.h"

namespace cutefish {

CutefishAppearance::CutefishAppearance() = default;

CutefishAppearance::~CutefishAppearance() = default;

// static
CutefishAppearance* CutefishAppearance::GetInstance() {
  static base::NoDestructor<CutefishAppearance> instance;
  return instance.get();
}

void CutefishAppearance::SetDarkMode(std::optional<bool> dark) {
  if (dark_mode_ == dark) {
    return;
  }
  dark_mode_ = dark;

  // The desktop's word wins over the toolkit default, which on the fallback
  // theme is always light.  key.color_mode comes from here
  // (NativeTheme::GetColorProviderKey()), so every colour lookup follows it.
  if (ui::NativeTheme* theme =
          ui::NativeTheme::GetInstanceForNativeUi()) {
    theme->set_preferred_color_scheme(
        dark.value_or(false)
            ? ui::NativeTheme::PreferredColorScheme::kDark
            : ui::NativeTheme::PreferredColorScheme::kLight);
  }
  NotifyChanged();
}

void CutefishAppearance::SetAccent(std::optional<SkColor> accent) {
  if (accent_ == accent) {
    return;
  }
  accent_ = accent;
  NotifyChanged();
}

void CutefishAppearance::SetContinuousCorners(bool continuous) {
  if (continuous_corners_ == continuous) {
    return;
  }
  continuous_corners_ = continuous;
  NotifyChanged();
}

void CutefishAppearance::SetColoredWindowControls(bool colored) {
  if (colored_window_controls_ == colored) {
    return;
  }
  colored_window_controls_ = colored;
  // Only the frame repaints, but going through NotifyChanged keeps the caption
  // buttons in step with everything else that watches the appearance.
  NotifyChanged();
}

void CutefishAppearance::ApplyToNativeTheme() {
  ui::NativeTheme* theme = ui::NativeTheme::GetInstanceForNativeUi();
  if (!theme || !accent_.has_value()) {
    return;
  }
  // key.user_color comes from here, and ref_color_mixer.cc builds the whole
  // Material ramp from it when user_color_source is kAccent.
  theme->set_user_color(accent_);
  theme->NotifyOnNativeThemeUpdated();
}

base::CallbackListSubscription CutefishAppearance::AddObserver(
    base::RepeatingClosure callback) {
  return observers_.Add(std::move(callback));
}

void CutefishAppearance::NotifyChanged() {
  ApplyToNativeTheme();
  observers_.Notify();
}

}  // namespace cutefish
