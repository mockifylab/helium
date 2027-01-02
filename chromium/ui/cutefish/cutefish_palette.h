// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_PALETTE_H_
#define UI_CUTEFISH_CUTEFISH_PALETTE_H_

#include "third_party/skia/include/core/SkColor.h"

namespace cutefish {

// Design tokens for the Cutefish appearance.
//
// Two authorities, and every value names the one it came from:
//
//  (1) The Cutefish toolkit, which decides anything the spec below leaves open:
//   cutefish-toolkit/src/ui/theme.h            (radii, spacing, accents)
//   cutefish-toolkit/src/ui/theme.cpp          (light and dark base colors)
//   cutefish-toolkit/src/ui/toolkit_colors.cpp (derived roles and alphas)
//   cutefish-toolkit/src/ui/window_controls.cpp (caption painting)
//   cutefish-toolkit/src/ui/window_header.cpp  (caption placement)
//   cutefish-toolkit/src/ui/window_tab_bar.cpp (tab bar metrics)
//
//  (2) The edition's own UI spec, restated in the "The chrome, per the spec"
//   block below and measured against its reference mockup.  Where the two
//   disagree - the caption control is 20 DIPs there and 22 in the toolkit, the
//   plate is a flat fill there and a glassy gradient in the toolkit - the spec
//   wins, because it is what this edition is meant to look like.  Values the
//   spec does not give are still derived from the toolkit and marked as such.
//   Nothing is invented without a note saying so.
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
// Window header and caption controls.
//
// The metrics marked "spec" are the unified top bar of the edition's UI spec:
// 44 DIPs tall, three 20 DIP circular controls, 8 apart, 14 in from the corner.
// The mockup measures 41 and 19 at its own scale, which is the same layout.
// ----------------------------------------------------------------------------
// The header bar is 44 DIPs tall (spec; the toolkit's own header is 40).
inline constexpr int kHeaderHeight = 44;
// The controls sit in the 32-pixel slot the apps centre their margins on.
inline constexpr int kControlHeaderSlot = 32;
// Gap from the top and the start of the header, 4 by default and 8 in dialogs.
inline constexpr int kControlMargin = 4;
inline constexpr int kDialogControlMargin = 8;
// Gap before the caption row in the browser's top bar (spec: leftMargin 14).
inline constexpr int kControlBrowserMargin = 14;
// A control is drawn in a square this wide (spec; the toolkit uses 22).
inline constexpr int kControlButtonSize = 20;
// Gap between two neighbouring controls (spec; the toolkit uses 6).
inline constexpr int kControlSpacing = 8;
// Gap between the coloured dots, which sit closer than the plates.
inline constexpr int kControlColoredSpacing = 1;
// Room left around a plate for its shadow (window_controls.h: kShadowMargin).
inline constexpr int kControlShadowMargin = 5;
// The glyph drawn inside a control (window_controls.cpp: kArtwork).  The spec
// gives no glyph size; 14 in a 22 stays about the same share of a 20.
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

// Ink of a caption glyph.  The spec gives one colour per appearance; the weak
// form, used while the window is inactive and the pointer is elsewhere, is that
// colour at the toolkit's own inactive alpha (window_controls.cpp: inkColor()).
// The strong colours are Mori's own text (theme.cpp: 0x24332F light, 0xEAF0EC
// dark), so the glyphs read as the same ink the rest of the desktop uses.
inline constexpr SkColor kControlInkLightStrong =
    SkColorSetRGB(0x24, 0x33, 0x2F);
inline constexpr SkColor kControlInkLightWeak =
    SkColorSetARGB(0x80, 0x24, 0x33, 0x2F);
inline constexpr SkColor kControlInkDarkStrong = SkColorSetRGB(0xEA, 0xF0, 0xEC);
inline constexpr SkColor kControlInkDarkWeak =
    SkColorSetARGB(0x80, 0xEA, 0xF0, 0xEC);

// ----------------------------------------------------------------------------
// The chrome, per the edition's UI spec.
//
// The spec's own values, retargeted onto Mori's warm-paper surfaces: each fill
// and border is one of Mori's theme.cpp tones (background 0xF6F4EF / 0x141817,
// second 0xFCFBF8 / 0x1C211F, alternate 0xEAE7DF / 0x262D2A) rather than
// Cutefish's cool grey.  Each pair is dark then light.
// ----------------------------------------------------------------------------
// The unified top bar: 44 DIPs tall, matte, with a hairline along its bottom.
inline constexpr SkColor kToolbarDark = SkColorSetRGB(0x1C, 0x21, 0x1F);
inline constexpr SkColor kToolbarLight = SkColorSetRGB(0xF6, 0xF4, 0xEF);
inline constexpr SkColor kToolbarSeparatorDark = SkColorSetRGB(0x26, 0x2D, 0x2A);
inline constexpr SkColor kToolbarSeparatorLight =
    SkColorSetRGB(0xEA, 0xE7, 0xDF);
// The hairline round the window itself.
inline constexpr SkColor kFrameBorderDark = SkColorSetRGB(0x2A, 0x32, 0x2E);
inline constexpr SkColor kFrameBorderLight = SkColorSetRGB(0xE0, 0xDD, 0xD4);
// A control's plate: a flat opaque disc, lit to a second flat colour on hover.
inline constexpr SkColor kControlFillDark = SkColorSetRGB(0x26, 0x2D, 0x2A);
inline constexpr SkColor kControlFillLight = SkColorSetRGB(0xEA, 0xE7, 0xDF);
inline constexpr SkColor kControlHoverDark = SkColorSetRGB(0x30, 0x3A, 0x35);
inline constexpr SkColor kControlHoverLight = SkColorSetRGB(0xDE, 0xDB, 0xD2);
// The spec gives no pressed colour.  The toolkit's own push buttons step the
// surface's value by 1.1 (toolkit_colors.cpp: ButtonBackgroundPressed), so the
// plate takes the same step from its hover colour and nothing is invented.
inline constexpr double kControlPressedStep = 1.1;

// The centred pill: 28 DIPs tall, 8 of corner, from 280 to 540 wide.
inline constexpr int kPillHeight = 28;
inline constexpr float kPillRadius = 8.0f;
inline constexpr int kPillMinimumWidth = 280;
inline constexpr int kPillMaximumWidth = 540;
inline constexpr SkColor kPillFillDark = SkColorSetRGB(0x26, 0x2D, 0x2A);
inline constexpr SkColor kPillFillLight = SkColorSetRGB(0xEA, 0xE7, 0xDF);
inline constexpr SkColor kPillBorderDark = SkColorSetRGB(0x30, 0x3A, 0x35);
inline constexpr SkColor kPillBorderLight = SkColorSetRGB(0xDE, 0xDB, 0xD2);

// A toolbar button: 28 DIPs square with 7 of corner, 6 apart.
inline constexpr int kToolbarButtonSize = 28;
inline constexpr float kToolbarButtonRadius = 7.0f;
inline constexpr int kToolbarButtonSpacing = 6;
inline constexpr int kToolbarRightMargin = 12;

// The vertical tab rail on the right: 42 wide, favicons 28 square, 8 apart,
// 10 in from the top, and a new-tab disc of 26 below them.
inline constexpr int kTabRailWidth = 42;
inline constexpr int kTabRailFaviconSize = 28;
inline constexpr int kTabRailSpacing = 8;
inline constexpr int kTabRailTopMargin = 10;
inline constexpr int kTabRailNewTabSize = 26;
inline constexpr SkColor kTabRailBackgroundDark = SkColorSetRGB(0x14, 0x18, 0x17);
inline constexpr SkColor kTabRailBackgroundLight =
    SkColorSetRGB(0xEF, 0xEC, 0xE5);
inline constexpr SkColor kTabRailBorderDark = SkColorSetRGB(0x26, 0x2D, 0x2A);
inline constexpr SkColor kTabRailBorderLight = SkColorSetRGB(0xE4, 0xE1, 0xD9);
// The chosen tab: a 2 ring and a tinted backdrop, plus a 3x16 pill on the
// inner edge.
inline constexpr int kTabRailRingWidth = 2;
inline constexpr int kTabRailAccentWidth = 3;
inline constexpr int kTabRailAccentHeight = 16;
// The chosen tab's accent pill and tinted backdrop follow Mori's sage, not the
// spec's original iOS green (theme.h: accent::sage, dark() highlight 0x4FB39D).
inline constexpr SkColor kAccentGreenDark = SkColorSetRGB(0x4F, 0xB3, 0x9D);
inline constexpr SkColor kAccentGreenLight = SkColorSetRGB(0x1F, 0x7A, 0x6C);
inline constexpr SkColor kTabActiveBackdropDark =
    SkColorSetRGB(0x1E, 0x2A, 0x26);
inline constexpr SkColor kTabActiveBackdropLight =
    SkColorSetRGB(0xE3, 0xEF, 0xEA);

// Text on the pill, in Mori's own ink.
inline constexpr SkColor kPillTextDark = SkColorSetRGB(0xEA, 0xF0, 0xEC);
inline constexpr SkColor kPillTextLight = SkColorSetRGB(0x24, 0x33, 0x2F);

// A disabled control keeps its shape at this opacity
// (window_controls.cpp: paintPlate(), multiplyOpacity()).
inline constexpr double kControlDisabledOpacity = 0.35;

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

  // The plate a control sits on.  The spec's is a flat opaque disc - fill,
  // hover, pressed - so nothing behind it shows through and the caption buttons
  // and the toolbar buttons read as solid rather than as smudges on the window.
  SkColor control_plate = SK_ColorWHITE;
  SkColor control_plate_hovered = SK_ColorWHITE;
  SkColor control_plate_pressed = SK_ColorWHITE;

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

  // The chrome of the edition's UI spec, resolved for this appearance.  The
  // colour mixer reads these rather than the constants, so a value the desktop
  // can still override - the accent - has one place to be overridden in.
  SkColor toolbar = SK_ColorWHITE;
  SkColor toolbar_separator = SK_ColorBLACK;
  SkColor frame_border = SK_ColorBLACK;
  SkColor pill_fill = SK_ColorWHITE;
  SkColor pill_border = SK_ColorBLACK;
  SkColor pill_text = SK_ColorBLACK;
  SkColor tab_rail_background = SK_ColorWHITE;
  SkColor tab_rail_border = SK_ColorBLACK;
  SkColor tab_active_backdrop = SK_ColorWHITE;
  SkColor accent_green = SK_ColorBLACK;
};

// The static palette for an appearance, before any desktop accent is applied.
const Palette& GetPalette(bool dark);

// The nine accents Mori offers, in the order its `accentColor` D-Bus property
// indexes (mori-toolkit/src/ui/theme.h: accent::all).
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

// `src` laid over `dst`, the way Skia composites them, in unpremultiplied
// terms: the result is opaque whenever `dst` is.
//
// The toolkit builds most of its surfaces by laying a translucent colour on the
// window - a tab track that is black at 4.5%, a raised pill that is white at
// 80% - because its window itself is translucent over the desktop's blurred
// backdrop.  This edition draws an opaque bar (see the note at the top of
// cutefish_chrome_color_mixer.cc), so the colour a Chromium colour id needs is
// the one that comes out of that layering, not the layer: flattening it here
// keeps the toolkit's exact appearance while leaving no colour id carrying an
// alpha that would otherwise show whatever happens to be behind the view.
SkColor BlendOver(SkColor src, SkColor dst);

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_PALETTE_H_
