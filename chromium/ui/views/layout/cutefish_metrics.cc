// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/views/layout/cutefish_metrics.h"

#include "build/build_config.h"
#include "ui/cutefish/cutefish_palette.h"
#include "ui/cutefish/cutefish_settings.h"
#include "ui/views/layout/layout_provider.h"

#if BUILDFLAG(IS_LINUX)

namespace views {

std::optional<int> GetCutefishCornerRadius(int token) {
  if (!cutefish::IsCutefishDesktop()) {
    return std::nullopt;
  }

  using cutefish::kBigRadius;
  using cutefish::kHugeRadius;
  using cutefish::kMediumRadius;
  using cutefish::kSmallRadius;
  using cutefish::kWindowRadius;

  switch (token) {
    case kButtonRadius:
      // button.cpp: a button is painted with theme.mediumRadius.
      return static_cast<int>(kMediumRadius);
    case kComboboxRadius:
      // combo_box.cpp and row_combo_box.cpp: theme.smallRadius.
      return static_cast<int>(kSmallRadius);
    case kTextfieldRadius:
      // text_field.cpp: the box and its focus ring both use theme.smallRadius.
      return static_cast<int>(kSmallRadius);
    case kDialogRadius:
      // dialog_window.cpp: the dialog surface is blurred at windowRadius.
      return static_cast<int>(kWindowRadius);
    case kMenuRadius:
    case kMenuAuxRadius:
      // menu.cpp: fillRoundedRect(localRect(), theme.windowRadius, ...) and the
      // compositor clips the popup to the same radius.
      return static_cast<int>(kWindowRadius);
    case kMenuTouchRadius:
      // The toolkit has one menu shape; touch sizes the rows, not the corners.
      return static_cast<int>(kWindowRadius);
    case kBadgeRadius:
      // The smallest rounded thing the toolkit draws is a tooltip at
      // smallRadius (window.cpp: paintToolTip()); there is no 4 DIP corner.
      return static_cast<int>(kSmallRadius);
    case kContentSeparatorRadius:
      // Separators are hairlines in the toolkit, not rounded bars; 0 keeps them
      // square, which is what ui/views does with this token.
      return 0;
    default:
      return std::nullopt;
  }
}

std::optional<int> GetCutefishSysCornerRadius(int token) {
  if (!cutefish::IsCutefishDesktop()) {
    return std::nullopt;
  }

  // Chrome's own shape tokens (the omnibox popup, the side panel, the app menu,
  // the find bar) reach the corner through this ramp.  The toolkit's largest
  // corner is windowRadius, so nothing here may exceed it; kFull is already the
  // capsule the tab bar draws.
  switch (token) {
    case static_cast<int>(ShapeSysTokens::kXSmall):
      return static_cast<int>(cutefish::kSmallRadius);
    case static_cast<int>(ShapeSysTokens::kSmall):
      return static_cast<int>(cutefish::kSmallRadius);
    case static_cast<int>(ShapeSysTokens::kMediumSmall):
      // theme.h declares bigRadius (12) between medium and huge; the toolkit's
      // own widgets do not use it, so this is the ramp's own step, not a
      // measurement of a control.
      return static_cast<int>(cutefish::kBigRadius);
    case static_cast<int>(ShapeSysTokens::kMedium):
    case static_cast<int>(ShapeSysTokens::kLarge):
      return static_cast<int>(cutefish::kHugeRadius);
    default:
      return std::nullopt;
  }
}

}  // namespace views

#endif  // BUILDFLAG(IS_LINUX)
