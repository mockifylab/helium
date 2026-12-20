// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_PALETTE_H_
#define UI_CUTEFISH_CUTEFISH_PALETTE_H_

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
//   cutefish-toolkit/src/ui/window_controls.cpp (caption painting)
//   cutefish-toolkit/src/ui/window_header.cpp  (caption placement)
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
// Typography (theme.h: fontPointSize, fontSize(), smallFontSize()).
// The toolkit keeps sizes in points and converts at the 96 dpi logical
// resolution, so 1pt == 4/3 DIP.
// ----------------------------------------------------------------------------
inline constexpr double kDefaultFontPointSize = 9.0;
constexpr double PointSizeToDip(double points) { return points * 4.0 / 3.0; }
constexpr double SmallFontSizeDip(double points) {
  return (points - 2.0) * 4.0 / 3.0;
}

// ----------------------------------------------------------------------------
// Window header and caption controls (window_header.cpp, window_controls.h).
// ----------------------------------------------------------------------------
// The header bar is 40 DIPs tall unless an app asks otherwise.
inline constexpr int kHeaderHeight = 40;
// The controls sit in the 32-pixel slot the apps centre their margins on.
inline constexpr int kControlHeaderSlot = 32;
// Gap from the top and the start of the header, 4 by default and 8 in dialogs.
inline constexpr int kControlMargin = 4;
inline constexpr int kDialogControlMargin = 8;
// A control is drawn in a square this wide.
inline constexpr int kControlButtonSize = 22;
// Gap between two neighbouring controls.
inline constexpr int kControlSpacing = 6;
// Gap between the coloured dots, which sit closer than the plates.
inline constexpr int kControlColoredSpacing = 1;
// Room left around a plate for its shadow (window_controls.h: kShadowMargin).
inline constexpr int kControlShadowMargin = 5;
// The glyph drawn inside a control (window_controls.cpp: kArtwork).
inline constexpr int kControlGlyphSize = 14;
// The dot drawn when the desktop asks for coloured controls (kColoredPlate).
inline constexpr int kControlColoredPlateSize = 14;
// Hairline around a coloured dot (window_controls.cpp: kRim).
inline constexpr float kControlRim = 0.5f;
// A control's square plate is fully round, so its radius is half its side.
constexpr int ControlPlateRadius(int side) { return side / 2; }

// Shadow under a plate in light mode (window_controls.cpp: shadowSigma(),
// shadowOffset()), as fractions of the plate's side.
inline constexpr double kControlShadowSigmaFactor = 0.1;
inline constexpr double kControlShadowOffsetFactor = 0.06;
// The shadow reaches this many sigmas before it falls under a level
// (window_controls.cpp: visualRect()).
inline constexpr double kControlShadowReachSigmas = 1.5;

// Ink of a caption glyph (window_controls.cpp: inkColor()).  Weak while the
// window is inactive and the pointer is elsewhere.
inline constexpr SkColor kControlInkLightStrong =
    SkColorSetARGB(0xFF, 0x0C, 0x0C, 0x0C);
inline constexpr SkColor kControlInkLightWeak =
    SkColorSetARGB(0x80, 0x0C, 0x0C, 0x0C);
inline constexpr SkColor kControlInkDarkStrong =
    SkColorSetARGB(0xFF, 0xFF, 0xFF, 0xFF);
inline constexpr SkColor kControlInkDarkWeak =
    SkColorSetARGB(0x80, 0xFF, 0xFF, 0xFF);

// A disabled control keeps its shape at this opacity
// (window_controls.cpp: paintPlate(), multiplyOpacity()).
inline constexpr double kControlDisabledOpacity = 0.35;
// How much the plate darkens (light) or lightens (dark) when lit.
inline constexpr double kControlHoverOverlay = 0.04;
inline constexpr double kControlPressedOverlay = 0.08;

// How the plate body is lit (window_controls.cpp: paintPlateBody()).  The
// plate is a horizontal white gradient, lightest in the middle, plus a
// vertical one that lifts the lower half; `kDarkBodyWeight` is the `body`
// factor used in dark mode.
inline constexpr double kLightBodyWeight = 1.0;
inline constexpr double kDarkBodyWeight = 0.25;
// Horizontal stops: leading, centre, trailing.
inline constexpr double kBodyGradientLeadingAlpha = 0.04;
inline constexpr double kBodyGradientCentreAlpha = 0.20;
// Vertical stop: nothing above 30% of the height, this much at 75%.
inline constexpr double kBodyGradientVerticalStart = 0.30;
inline constexpr double kBodyGradientVerticalEnd = 0.75;
inline constexpr double kBodyGradientVerticalAlpha = 0.32;
// The rim of a light plate, darkest at the middle of its height
// (window_controls.cpp: paintLightRim()).
inline constexpr double kLightRimAlphaTop = 0.10;
inline constexpr double kLightRimAlphaMiddle = 0.32;
inline constexpr double kLightRimAlphaBottom = 0.14;
// The dark plate's outer hairline (window_controls.cpp: lineAt()).
inline constexpr double kDarkEdgeLineAlpha = 0.65;

// The coloured dots, used only when the desktop asks for them
// (window_controls.cpp: paintColored()).
inline constexpr SkColor kColoredClose = SkColorSetRGB(0xEE, 0x5A, 0x6A);
inline constexpr SkColor kColoredMinimize = SkColorSetRGB(0xF4, 0xB6, 0x3F);
inline constexpr SkColor kColoredMaximize = SkColorSetRGB(0x3C, 0xC6, 0x8A);
// Pressed dots are the same colour at 80%.
inline constexpr double kColoredPressedFactor = 0.8;
// Untinted dot alpha, and the extra amount added while pressed.
inline constexpr double kColoredInactiveAlphaLight = 0.20;
inline constexpr double kColoredInactiveAlphaDark = 0.30;
inline constexpr double kColoredPressedAlpha = 0.12;
// Ink and rim on a coloured dot.
inline constexpr SkColor kColoredDotInk = SkColorSetARGB(0x99, 0, 0, 0);
inline constexpr SkColor kColoredDotRim = SkColorSetARGB(0x1F, 0, 0, 0);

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
// Widths the toolkit's tab bars use (window_tab_bar.cpp).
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

  // Push buttons - a dialog's, a settings page's - which the toolkit shades by
  // moving the surface's value up or down rather than by laying an overlay on it.
  SkColor button_background = SK_ColorWHITE;
  SkColor button_background_hovered = SK_ColorWHITE;
  SkColor button_background_pressed = SK_ColorWHITE;
  SkColor button_focus_ring = SK_ColorBLACK;

  SkColor scroll_bar_thumb = SK_ColorBLACK;
  SkColor scroll_bar_thumb_dragging = SK_ColorBLACK;

  SkColor menu_highlight = SK_ColorBLACK;
  SkColor menu_separator = SK_ColorBLACK;

  SkColor tool_tip_background = SK_ColorWHITE;

  // The header buttons' tint, which colours the unlit dots
  // (toolkit_colors.cpp: HeaderButtonTint).
  SkColor header_button_tint = SK_ColorBLACK;
};

// The static palette for an appearance, before any desktop accent is applied.
const Palette& GetPalette(bool dark);

// The seven accents the desktop offers, in the order its `accentColor`
// property indexes (cutefish-toolkit/src/ui/appearance.cpp: kAccents).
SkColor AccentColorByIndex(int index);

// Number of accents the desktop can name.
int AccentCount();

// Rounds an alpha in [0, 1] to a byte the way the toolkit does
// (geometry.h: withAlpha()).
constexpr uint8_t AlphaOf(double alpha) {
  return static_cast<uint8_t>(alpha * 255.0 + 0.5);
}

// `color` with its alpha replaced by `alpha` in [0, 1].
// Shades a colour the way cutefish::ui::Color::lighter()/darker() do: the value
// component of HSV is multiplied (lighter, factor > 1) or divided (darker,
// factor > 1), and past full value the colour turns towards white instead, which
// is what geometry.cpp's lighter() does with its saturation.
SkColor ScaleValue(SkColor color, double factor, bool lighter);

inline SkColor WithAlpha(SkColor color, double alpha) {
  return SkColorSetARGB(AlphaOf(alpha), SkColorGetR(color), SkColorGetG(color),
                        SkColorGetB(color));
}

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_PALETTE_H_
