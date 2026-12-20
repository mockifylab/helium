// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_PALETTE_H_
#define CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_PALETTE_H_

#include "third_party/skia/include/core/SkColor.h"

namespace cutefish {

// Design tokens for the Cutefish appearance.
//
// Every value here is transcribed from the Cutefish toolkit, which is the
// authority for what the desktop looks like; nothing is invented:
//   cutefish-toolkit/src/ui/theme.h            (radii, spacing, accents)
//   cutefish-toolkit/src/ui/theme.cpp          (light and dark base colors)
//   cutefish-toolkit/src/ui/toolkit_colors.cpp (derived roles and alphas)
//   cutefish-toolkit/src/ui/window_controls.h  (caption button metrics)
//   cutefish-toolkit/src/ui/window_tab_bar.cpp (tab bar metrics)
//
// Lengths are in DIPs, which is what the toolkit calls "logical pixels".

// ----------------------------------------------------------------------------
// Corner radii (theme.h: smallRadius ... windowRadius).
// ----------------------------------------------------------------------------
inline constexpr float kSmallRadius = 8.0f;
inline constexpr float kMediumRadius = 10.0f;
inline constexpr float kBigRadius = 12.0f;
inline constexpr float kHugeRadius = 14.0f;
// The compositor rounds top-level windows by this much.
inline constexpr float kWindowRadius = 14.0f;

// ----------------------------------------------------------------------------
// Spacing (theme.h: smallSpacing, mediumSpacing, largeSpacing).
// ----------------------------------------------------------------------------
inline constexpr int kSmallSpacing = 6;
inline constexpr int kMediumSpacing = 9;
inline constexpr int kLargeSpacing = 12;

// ----------------------------------------------------------------------------
// Typography (theme.h: fontPointSize and fontSize()/smallFontSize()).
// The toolkit keeps sizes in points and converts at the 96 dpi logical
// resolution, so 1pt == 4/3 DIP.
// ----------------------------------------------------------------------------
inline constexpr double kDefaultFontPointSize = 9.0;
constexpr double PointSizeToDip(double points) { return points * 4.0 / 3.0; }
constexpr double SmallFontSizeDip(double points) {
  return (points - 2.0) * 4.0 / 3.0;
}

// ----------------------------------------------------------------------------
// Window caption controls (window_controls.h).
// ----------------------------------------------------------------------------
// A control is drawn in a square this wide.
inline constexpr int kControlButtonSize = 22;
// Gap between two neighbouring controls.
inline constexpr int kControlSpacing = 6;
// Gap between the coloured dots, which sit closer than the plates.
inline constexpr int kControlColoredSpacing = 1;
// Room left around a plate for its shadow.
inline constexpr int kControlShadowMargin = 5;
// The glyph drawn inside a control (window_controls.cpp: kArtwork).
inline constexpr int kControlGlyphSize = 14;
// A control's square plate is fully round, so its radius is half its side.
constexpr int kControlPlateRadius = kControlButtonSize / 2;
// The header reserves this much room per control (window_header.cpp: kSlot).
inline constexpr int kControlHeaderSlot = 32;

// Ink of a caption glyph (window_controls.cpp: inkColor()).  Weak while the
// window is inactive and the pointer is elsewhere.
inline constexpr SkColor kControlInkLightStrong = SkColorSetARGB(0xFF, 0x0C, 0x0C, 0x0C);
inline constexpr SkColor kControlInkLightWeak = SkColorSetARGB(0x80, 0x0C, 0x0C, 0x0C);
inline constexpr SkColor kControlInkDarkStrong = SkColorSetARGB(0xFF, 0xFF, 0xFF, 0xFF);
inline constexpr SkColor kControlInkDarkWeak = SkColorSetARGB(0x80, 0xFF, 0xFF, 0xFF, 0xFF);

// A disabled control keeps its shape at this opacity
// (window_controls.cpp: paintPlate(), multiplyOpacity).
inline constexpr double kControlDisabledOpacity = 0.35;
// How much the plate darkens (light) or lightens (dark) when lit.
inline constexpr double kControlHoverOverlay = 0.04;
inline constexpr double kControlPressedOverlay = 0.08;

// The coloured dots, used only when the desktop asks for them
// (window_controls.cpp: paintColored()).
inline constexpr SkColor kColoredClose = SkColorSetRGB(0xEE, 0x5A, 0x6A);
inline constexpr SkColor kColoredMinimize = SkColorSetRGB(0xF4, 0xB6, 0x3F);
inline constexpr SkColor kColoredMaximize = SkColorSetRGB(0x5B, 0xC9, 0x6A);

// ----------------------------------------------------------------------------
// Tab bar (window_tab_bar.cpp).
// ----------------------------------------------------------------------------
// Tabs are pills, so their radius is half the track height.
inline constexpr int kTabCloseButtonSize = 16;
inline constexpr int kTabCloseInset = 8;
inline constexpr int kTabLabelMargin = 12;
// The label gives way to the close button once the tab gets crowded.
inline constexpr int kTabLabelMarginCrowded = 28;
// The hairline drawn between two tabs.
inline constexpr int kTabSeparatorWidth = 1;
inline constexpr int kTabSeparatorHeight = 14;
// Widths the terminal and the editor use (window_tab_bar.h).
inline constexpr int kTabMinimumWidth = 140;
inline constexpr int kTabMaximumWidth = 220;

// ----------------------------------------------------------------------------
// The palette in force for one appearance.
// ----------------------------------------------------------------------------
struct Palette {
  bool dark = false;

  // Base surfaces (theme.cpp: light()/dark()).
  SkColor background = SK_ColorWHITE;
  SkColor second_background = SK_ColorWHITE;
  SkColor alternate_background = SK_ColorWHITE;
  SkColor text = SK_ColorBLACK;
  SkColor disabled_text = SK_ColorBLACK;
  SkColor highlight = SK_ColorBLACK;
  SkColor highlighted_text = SK_ColorWHITE;

  // Derived roles (toolkit_colors.cpp).
  SkColor destructive_action = SK_ColorBLACK;
  SkColor separator = SK_ColorBLACK;
  SkColor header_separator = SK_ColorBLACK;
  SkColor item_pressed = SK_ColorBLACK;

  // Glass: the window body over the compositor's backdrop.
  SkColor translucent_window_background = SK_ColorWHITE;
  SkColor translucent_window_background_inactive = SK_ColorWHITE;

  // The tab strip: a recessed track with the chosen tab raised on it.
  SkColor window_tab_bar_track = SK_ColorBLACK;
  SkColor window_tab_bar_selected = SK_ColorWHITE;
  SkColor window_tab_bar_selected_edge = SK_ColorTRANSPARENT;

  // Round buttons, which is what the caption controls are.
  SkColor round_button_hovered = SK_ColorBLACK;
  SkColor round_button_pressed = SK_ColorBLACK;

  SkColor scroll_bar_thumb = SK_ColorBLACK;
  SkColor scroll_bar_thumb_dragging = SK_ColorBLACK;

  SkColor menu_highlight = SK_ColorBLACK;
  SkColor menu_separator = SK_ColorBLACK;

  SkColor tool_tip_background = SK_ColorWHITE;
};

// The static palette for an appearance, before any desktop accent is applied.
const Palette& GetPalette(bool dark);

// The seven accents the desktop offers, in the order its `accentColor`
// property indexes (appearance.cpp: kAccents).
SkColor AccentColorByIndex(int index);

// Number of accents the desktop can name.
int AccentCount();

}  // namespace cutefish

#endif  // CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_PALETTE_H_
