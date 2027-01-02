// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/cutefish/cutefish_palette.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "base/numerics/safe_conversions.h"

namespace cutefish {

namespace {

// The base colours, straight from Mori's theme.cpp
// (mori-toolkit/src/ui/theme.cpp: light() and dark()).  Mori is a warm-paper,
// green-tinted palette rather than Cutefish's cool grey, so the surfaces and ink
// below follow Mori's own values.
constexpr SkColor kLightBackground = SkColorSetRGB(0xF6, 0xF4, 0xEF);
constexpr SkColor kLightSecondBackground = SkColorSetRGB(0xFC, 0xFB, 0xF8);
constexpr SkColor kLightAlternateBackground = SkColorSetRGB(0xEA, 0xE7, 0xDF);
constexpr SkColor kLightText = SkColorSetRGB(0x24, 0x33, 0x2F);
constexpr SkColor kLightDisabledText = SkColorSetRGB(0x57, 0x65, 0x5F);

constexpr SkColor kDarkBackground = SkColorSetRGB(0x14, 0x18, 0x17);
constexpr SkColor kDarkSecondBackground = SkColorSetRGB(0x1C, 0x21, 0x1F);
constexpr SkColor kDarkAlternateBackground = SkColorSetRGB(0x26, 0x2D, 0x2A);
constexpr SkColor kDarkText = SkColorSetRGB(0xEA, 0xF0, 0xEC);
constexpr SkColor kDarkDisabledText = SkColorSetRGB(0x93, 0xA2, 0x9C);

// Light ink on the accent is white; Mori's dark theme puts near-black on the
// sage accent (theme.cpp: dark() sets highlightedText to 0x101010).
constexpr SkColor kHighlightedText = SkColorSetRGB(0xFF, 0xFF, 0xFF);
constexpr SkColor kHighlightedTextDark = SkColorSetRGB(0x10, 0x10, 0x10);

// Mori's accents, in the order of its Appearance/AccentColor index
// (mori-toolkit/src/ui/theme.h: accent::all).  Index 0 is Mori's own accent,
// sage.  The desktop reports this index over D-Bus and the browser maps it back
// through this array, so the list and its order must match Mori's exactly.
constexpr std::array<SkColor, 9> kAccents = {
    SkColorSetRGB(0x1F, 0x7A, 0x6C),  // sage   (Mori product accent)
    SkColorSetRGB(0x1A, 0x76, 0xFF),  // blue
    SkColorSetRGB(0xFF, 0x5C, 0x6D),  // red
    SkColorSetRGB(0x35, 0xBF, 0x56),  // green
    SkColorSetRGB(0x8C, 0x7B, 0xD6),  // lavender
    SkColorSetRGB(0x82, 0x66, 0xFF),  // purple
    SkColorSetRGB(0xCA, 0x64, 0xAC),  // pink
    SkColorSetRGB(0xFE, 0xA0, 0x42),  // orange
    SkColorSetRGB(0x4F, 0x59, 0x6B),  // grey
};

// The palette is built once per appearance and handed out by reference, so the
// colour maths below runs at most twice per process.
SkColor ScaleValue(SkColor color, double factor, bool lighter) {
  if (factor <= 0.0) {
    return color;
  }
  // Qt's Color::lighter(0.5) means darker(2), and the callers here only pass
  // factors above 1, so normalise first.
  if (factor < 1.0) {
    return ScaleValue(color, 1.0 / factor, !lighter);
  }

  const int r = SkColorGetR(color);
  const int g = SkColorGetG(color);
  const int b = SkColorGetB(color);
  const int v_max = std::max(std::max(r, g), b);
  const int v_min = std::min(std::min(r, g), b);
  const double delta = static_cast<double>(v_max - v_min);

  double h_deg = 0.0;
  if (delta > 0.0) {
    if (v_max == r) {
      h_deg = 60.0 * std::fmod((g - b) / delta, 6.0);
    } else if (v_max == g) {
      h_deg = 60.0 * ((b - r) / delta + 2.0);
    } else {
      h_deg = 60.0 * ((r - g) / delta + 4.0);
    }
    if (h_deg < 0.0) {
      h_deg += 360.0;
    }
  }
  const double v = static_cast<double>(v_max) / 255.0;
  const double s = v_max == 0 ? 0.0 : delta / static_cast<double>(v_max);

  // geometry.cpp: hsv.v *= factor for lighter, hsv.v /= factor for darker.
  double new_v = lighter ? v * factor : (v == 0.0 ? 0.0 : v / factor);
  double new_s = s;
  if (new_v > 1.0) {
    new_s = std::max(0.0, new_s - (new_v - 1.0));
    new_v = 1.0;
  }
  new_v = std::clamp(new_v, 0.0, 1.0);

  // HSV -> RGB, the standard sector decomposition.
  const double c = new_v * new_s;
  const double x = c * (1.0 - std::fabs(std::fmod(h_deg / 60.0, 2.0) - 1.0));
  const double m = new_v - c;
  double r1 = 0.0, g1 = 0.0, b1 = 0.0;
  if (h_deg < 60.0) {
    r1 = c; g1 = x; b1 = 0;
  } else if (h_deg < 120.0) {
    r1 = x; g1 = c; b1 = 0;
  } else if (h_deg < 180.0) {
    r1 = 0; g1 = c; b1 = x;
  } else if (h_deg < 240.0) {
    r1 = 0; g1 = x; b1 = c;
  } else if (h_deg < 300.0) {
    r1 = x; g1 = 0; b1 = c;
  } else {
    r1 = c; g1 = 0; b1 = x;
  }
  return SkColorSetARGB(SkColorGetA(color),
                        base::saturated_cast<int>(std::lround((r1 + m) * 255.0)),
                        base::saturated_cast<int>(std::lround((g1 + m) * 255.0)),
                        base::saturated_cast<int>(std::lround((b1 + m) * 255.0)));
}

Palette MakePalette(bool dark) {
  Palette palette;
  palette.dark = dark;

  palette.background = dark ? kDarkBackground : kLightBackground;
  palette.second_background =
      dark ? kDarkSecondBackground : kLightSecondBackground;
  palette.alternate_background =
      dark ? kDarkAlternateBackground : kLightAlternateBackground;
  palette.text = dark ? kDarkText : kLightText;
  palette.disabled_text = dark ? kDarkDisabledText : kLightDisabledText;
  // The desktop's accent replaces this; see CutefishSettings.
  palette.highlight = kAccents[0];
  palette.highlighted_text = dark ? kHighlightedTextDark : kHighlightedText;

  // toolkit_colors.cpp.
  palette.destructive_action =
      dark ? SkColorSetRGB(0xFF, 0x45, 0x3A) : SkColorSetRGB(0xD9, 0x2D, 0x20);
  palette.separator =
      WithAlpha(palette.disabled_text, dark ? 0.3 : 0.1);
  palette.header_separator = WithAlpha(palette.text, dark ? 0.12 : 0.08);
  palette.item_pressed = WithAlpha(palette.text, dark ? 0.05 : 0.10);

  // toolkit_colors.cpp: ButtonBackground is alternateBackground, hovered is
  // lighter 1.2 in dark / darker 1.1 in light, pressed lighter 1.1 / darker 1.2,
  // and the focus ring is the highlight at 0.5.
  palette.button_background = palette.alternate_background;
  palette.button_background_hovered =
      dark ? ScaleValue(palette.button_background, 1.2, true)
           : ScaleValue(palette.button_background, 1.1, false);
  palette.button_background_pressed =
      dark ? ScaleValue(palette.button_background, 1.1, true)
           : ScaleValue(palette.button_background, 1.2, false);
  palette.button_focus_ring = WithAlpha(palette.highlight, 0.5);

  // The window body is translucent so the compositor's blur shows through.
  // Chromium cannot ask for that blur (see the note in
  // cutefish_chrome_color_mixer.cc), so only the alpha is reproduced here.
  palette.translucent_window_background =
      WithAlpha(palette.background, dark ? 0.85 : 0.80);
  palette.translucent_window_background_inactive =
      WithAlpha(palette.background, dark ? 0.92 : 0.90);

  palette.window_tab_bar_track =
      WithAlpha(dark ? SK_ColorWHITE : SK_ColorBLACK, dark ? 0.06 : 0.045);
  // "Light schemes are not always white; a translucent pill lifts off any of
  // them."
  palette.window_tab_bar_selected =
      WithAlpha(SK_ColorWHITE, dark ? 0.13 : 0.80);
  // "Light mode raises a white pill on a pale track; a hairline keeps its edge."
  palette.window_tab_bar_selected_edge =
      dark ? SK_ColorTRANSPARENT : SkColorSetARGB(0x0F, 0x00, 0x00, 0x00);

  palette.round_button_hovered =
      WithAlpha(palette.text, dark ? 0.12 : 0.11);
  palette.round_button_pressed =
      WithAlpha(palette.text, dark ? 0.06 : 0.21);

  // The plate of the edition's spec: a flat opaque disc, lit to a flat hover,
  // and stepped by the toolkit's own push-button factor for the pressed state.
  palette.control_plate = dark ? kControlFillDark : kControlFillLight;
  palette.control_plate_hovered =
      dark ? kControlHoverDark : kControlHoverLight;
  palette.control_plate_pressed = ScaleValue(palette.control_plate_hovered,
                                             kControlPressedStep, dark);

  // The rest of the spec's chrome.
  palette.toolbar = dark ? kToolbarDark : kToolbarLight;
  palette.toolbar_separator =
      dark ? kToolbarSeparatorDark : kToolbarSeparatorLight;
  palette.frame_border = dark ? kFrameBorderDark : kFrameBorderLight;
  palette.pill_fill = dark ? kPillFillDark : kPillFillLight;
  palette.pill_border = dark ? kPillBorderDark : kPillBorderLight;
  palette.pill_text = dark ? kPillTextDark : kPillTextLight;
  palette.tab_rail_background =
      dark ? kTabRailBackgroundDark : kTabRailBackgroundLight;
  palette.tab_rail_border = dark ? kTabRailBorderDark : kTabRailBorderLight;
  palette.tab_active_backdrop =
      dark ? kTabActiveBackdropDark : kTabActiveBackdropLight;
  palette.accent_green = dark ? kAccentGreenDark : kAccentGreenLight;

  palette.scroll_bar_thumb =
      dark ? SkColorSetRGB(0x8E, 0x8E, 0x8E) : SkColorSetRGB(0x99, 0x99, 0x99);
  palette.scroll_bar_thumb_dragging =
      dark ? SkColorSetRGB(0x77, 0x77, 0x77) : SkColorSetRGB(0x80, 0x80, 0x80);

  palette.menu_highlight =
      WithAlpha(palette.highlight, dark ? 0.82 : 0.90);
  palette.menu_separator =
      WithAlpha(dark ? SK_ColorWHITE : SK_ColorBLACK, dark ? 0.14 : 0.10);

  palette.tool_tip_background =
      WithAlpha(palette.second_background, 0.95);

  // The unlit coloured dot takes this, and dark mode tints with white.
  palette.header_button_tint = dark ? SK_ColorWHITE : kLightText;

  return palette;
}

}  // namespace

const Palette& GetPalette(bool dark) {
  static const Palette light = MakePalette(false);
  static const Palette dark_palette = MakePalette(true);
  return dark ? dark_palette : light;
}

SkColor BlendOver(SkColor src, SkColor dst) {
  const double sa = SkColorGetA(src) / 255.0;
  if (sa >= 1.0) {
    return src;
  }
  const double da = SkColorGetA(dst) / 255.0;
  // Porter-Duff "source over", in unpremultiplied form: the output alpha is the
  // union of the two coverage terms, and each channel is the coverage-weighted
  // mean of the two, renormalised by that union.
  const double out_alpha = sa + da * (1.0 - sa);
  if (out_alpha <= 0.0) {
    return SK_ColorTRANSPARENT;
  }
  const double shared = da * (1.0 - sa) / out_alpha;
  auto channel = [sa, shared](int source, int dest) {
    return base::saturated_cast<int>(std::lround(source * sa + dest * shared));
  };
  return SkColorSetARGB(base::saturated_cast<int>(std::lround(out_alpha * 255.0)),
                        channel(SkColorGetR(src), SkColorGetR(dst)),
                        channel(SkColorGetG(src), SkColorGetG(dst)),
                        channel(SkColorGetB(src), SkColorGetB(dst)));
}

SkColor AccentColorByIndex(int index) {
  if (index < 0 || index >= static_cast<int>(kAccents.size())) {
    return kAccents[0];
  }
  return kAccents[index];
}

int AccentCount() {
  return static_cast<int>(kAccents.size());
}

}  // namespace cutefish
