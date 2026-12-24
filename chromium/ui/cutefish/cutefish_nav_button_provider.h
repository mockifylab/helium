// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_NAV_BUTTON_PROVIDER_H_
#define UI_CUTEFISH_CUTEFISH_NAV_BUTTON_PROVIDER_H_

#include <map>

#include "base/containers/flat_map.h"
#include "third_party/skia/include/core/SkRect.h"
#include "ui/base/ui_base_types.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/gfx/geometry/rect.h"
#include "ui/gfx/geometry/size.h"
#include "ui/gfx/image/image_skia.h"
#include "ui/linux/nav_button_provider.h"

namespace gfx {
class Canvas;
}

namespace cutefish {

// How lit a control's plate is.  Kept separate from
// ui::NavButtonProvider::ButtonState so that the toolbar buttons, which are not
// caption buttons, can ask for the same plate without pulling in ui/linux.
enum class PlateState { kNormal, kHovered, kPressed, kDisabled };

// Paints the plate a control sits on, without a glyph: the flat opaque fill for
// its state, the light mode's shadow under it and the rim over it.  `plate` is
// the square the control occupies and `radius` how round its corners are, so the
// same call gives the caption controls their disc and the toolbar buttons their
// rounded square.
//
// The colours are the edition's spec; the shadow, the rim and the disabled
// opacity come from cutefish-toolkit/src/ui/window_controls.cpp
// (paintPlateBody, paintLightRim, multiplyOpacity).  The toolbar buttons use this
// too, which is why it is here rather than buried in the image source below.
void PaintControlPlate(gfx::Canvas* canvas,
                       const SkRect& plate,
                       PlateState state,
                       bool dark,
                       float radius);

// Draws the browser's caption buttons the way the Cutefish toolkit draws its
// own: a round glass plate carrying a stroked glyph, darkening (in light mode)
// or lightening (in dark mode) as the pointer comes over it, and - only when
// the desktop asks for coloured controls - a red, amber or green dot instead.
//
// See cutefish-toolkit/src/ui/window_controls.cpp (paintPlate, paintColored,
// paintPlateBody) and src/ui/window_header.cpp for where the buttons sit.
// ui::NavButtonProvider is Chromium's hook for a desktop to supply its own
// caption art: BrowserFrameViewLinuxNative asks the active ui::LinuxUiTheme for
// one and paints the returned images into views::ImageButtons.
class CutefishNavButtonProvider : public ui::NavButtonProvider {
 public:
  explicit CutefishNavButtonProvider(ui::FrameType frame_type);

  CutefishNavButtonProvider(const CutefishNavButtonProvider&) = delete;
  CutefishNavButtonProvider& operator=(const CutefishNavButtonProvider&) =
      delete;

  ~CutefishNavButtonProvider() override;

  // ui::NavButtonProvider:
  void RedrawImages(int top_area_height, bool maximized, bool active) override;
  gfx::ImageSkia GetImage(ui::NavButtonProvider::FrameButtonDisplayType type,
                          ButtonState state) const override;
  gfx::Insets GetNavButtonMargin(
      ui::NavButtonProvider::FrameButtonDisplayType type) const override;
  gfx::Insets GetTopAreaSpacing() const override;
  int GetNavButtonHeight(bool maximized) const override;
  int GetInterNavButtonSpacing() const override;

 private:
  const ui::FrameType frame_type_;

  // The square the plate is drawn in, in DIPs, and the whole image around it
  // including the band reserved for its shadow.
  int plate_side_ = 0;
  gfx::Size image_size_;
  gfx::Insets button_margin_;
  int vertical_margin_ = 0;
  int inter_button_spacing_ = 0;
  int leading_spacing_ = 0;
  bool active_ = true;

  std::map<ui::NavButtonProvider::FrameButtonDisplayType,
           base::flat_map<ui::NavButtonProvider::ButtonState, gfx::ImageSkia>>
      button_images_;
};

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_NAV_BUTTON_PROVIDER_H_
