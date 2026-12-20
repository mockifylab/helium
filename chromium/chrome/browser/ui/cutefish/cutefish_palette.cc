// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/cutefish/cutefish_palette.h"

#include <array>
#include <cmath>

namespace cutefish {

namespace {

// Cutefish replaces an alpha by rounding half up: uint8_t(alpha * 255 + 0.5)
// (cutefish-toolkit/src/ui/geometry.h: Color::withAlpha).
constexpr SkAlpha AlphaOf(double alpha) {
  return static_cast<SkAlpha>(std::floor(alpha * 255.0 + 0.5));
}

// The base colours, straight from cutefish-toolkit/src/ui/theme.cpp.
constexpr SkColor kLightBackground = SkColorSetRGB(0xF5, 0xF6, 0xFA);
constexpr SkColor kLightSecondBackground = SkColorSetRGB(0xFF, 0xFF, 0xFF);
constexpr SkColor kLightAlternateBackground = SkColorSetRGB(0xF2, 0xF4, 0xF5);
constexpr SkColor kLightText = SkColorSetRGB(0x32, 0x32, 0x38);
constexpr SkColor kLightDisabledText = SkColorSetRGB(0x64, 0x64, 0x6E);

constexpr SkColor kDarkBackground = SkColorSetRGB(0x1C, 0x1C, 0x1D);
constexpr SkColor kDarkSecondBackground = SkColorSetRGB(0x2C, 0x2C, 0x2D);
constexpr SkColor kDarkAlternateBackground = SkColorSetRGB(0x3C, 0x3C, 0x3D);
constexpr SkColor kDarkText = SkColorSetRGB(0xFF, 0xFF, 0xFF);
constexpr SkColor kDarkDisabledText = SkColorSetRGB(0x88, 0x88, 0x88);

constexpr SkColor kHighlightedText = SkColorSetRGB(0xFF, 0xFF, 0xFF);

// The palette is built once per appearance and handed out by reference, so the
// colour maths below runs at most twice per process.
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
  // The desktop's accent replaces this; see CutefishAppearance.
  palette.highlight = SkColorSetRGB(0x1A, 0x76, 0xFF);  // accent::blue
  palette.highlighted_text = kHighlightedText;

  // toolkit_colors.cpp.
  palette.destructive_action =
      dark ? SkColorSetRGB(0xFF, 0x45, 0x3A) : SkColorSetRGB(0xD9, 0x2D, 0x20);
  palette.separator = SkColorSetARGB(
      AlphaOf(dark ? 0.3 : 0.1), SkColorGetR(palette.disabled_text),
      SkColorGetG(palette.disabled_text), SkColorGetB(palette.disabled_text));
  palette.header_separator =
      SkColorSetARGB(AlphaOf(dark ? 0.12 : 0.08), SkColorGetR(palette.text),
                     SkColorGetG(palette.text), SkColorGetB(palette.text));
  palette.item_pressed =
      SkColorSetARGB(AlphaOf(dark ? 0.05 : 0.10), SkColorGetR(palette.text),
                     SkColorGetG(palette.text), SkColorGetB(palette.text));

  // "Inactive windows keep the blur and halve the see-through instead of going
  // opaque."  The alpha is what Chromium can express without a compositor
  // protocol; see the note in cutefish_chrome_color_mixer.cc.
  palette.translucent_window_background =
      SkColorSetARGB(AlphaOf(dark ? 0.85 : 0.80), SkColorGetR(palette.background),
                     SkColorGetG(palette.background),
                     SkColorGetB(palette.background));
  palette.translucent_window_background_inactive =
      SkColorSetARGB(AlphaOf(dark ? 0.92 : 0.90), SkColorGetR(palette.background),
                     SkColorGetG(palette.background),
                     SkColorGetB(palette.background));

  palette.window_tab_bar_track =
      dark ? SkColorSetARGB(AlphaOf(0.06), 0xFF, 0xFF, 0xFF)
           : SkColorSetARGB(AlphaOf(0.045), 0x00, 0x00, 0x00);
  // "Light schemes are not always white; a translucent pill lifts off any of
  // them."
  palette.window_tab_bar_selected =
      SkColorSetARGB(AlphaOf(dark ? 0.13 : 0.80), 0xFF, 0xFF, 0xFF);
  // "Light mode raises a white pill on a pale track; a hairline keeps its edge."
  palette.window_tab_bar_selected_edge =
      dark ? SK_ColorTRANSPARENT : SkColorSetARGB(0x0F, 0x00, 0x00, 0x00);

  palette.round_button_hovered =
      SkColorSetARGB(AlphaOf(dark ? 0.12 : 0.11), SkColorGetR(palette.text),
                     SkColorGetG(palette.text), SkColorGetB(palette.text));
  palette.round_button_pressed =
      SkColorSetARGB(AlphaOf(dark ? 0.06 : 0.21), SkColorGetR(palette.text),
                     SkColorGetG(palette.text), SkColorGetB(palette.text));

  palette.scroll_bar_thumb =
      dark ? SkColorSetRGB(0x8E, 0x8E, 0x8E) : SkColorSetRGB(0x99, 0x99, 0x99);
  palette.scroll_bar_thumb_dragging =
      dark ? SkColorSetRGB(0x77, 0x77, 0x77) : SkColorSetRGB(0x80, 0x80, 0x80);

  const SkAlpha menu_highlight_alpha = AlphaOf(dark ? 0.82 : 0.90);
  palette.menu_highlight =
      SkColorSetARGB(menu_highlight_alpha,
                     SkColorGetR(palette.highlight),
                     SkColorGetG(palette.highlight),
                     SkColorGetB(palette.highlight));
  palette.menu_separator =
      dark ? SkColorSetARGB(AlphaOf(0.14), 0xFF, 0xFF, 0xFF)
           : SkColorSetARGB(AlphaOf(0.10), 0x00, 0x00, 0x00);

  palette.tool_tip_background =
      SkColorSetARGB(AlphaOf(0.95), SkColorGetR(palette.second_background),
                     SkColorGetG(palette.second_background),
                     SkColorGetB(palette.second_background));

  return palette;
}

// theme.h: namespace accent, in the order appearance.cpp's kAccents lists them.
constexpr std::array<SkColor, 7> kAccents = {
    SkColorSetRGB(0x1A, 0x76, 0xFF),  // blue
    SkColorSetRGB(0xFF, 0x5C, 0x6D),  // red
    SkColorSetRGB(0x35, 0xBF, 0x56),  // green
    SkColorSetRGB(0x82, 0x66, 0xFF),  // purple
    SkColorSetRGB(0xCA, 0x64, 0xAC),  // pink
    SkColorSetRGB(0xFE, 0xA0, 0x42),  // orange
    SkColorSetRGB(0x4F, 0x59, 0x6B),  // grey
};

}  // namespace

const Palette& GetPalette(bool dark) {
  static const Palette light = MakePalette(false);
  static const Palette dark_palette = MakePalette(true);
  return dark ? dark_palette : light;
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
