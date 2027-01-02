// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/ui/views/toolbar/cutefish_toolbar_plate.h"

#include <algorithm>
#include <memory>

#include "ui/cutefish/cutefish_nav_button_provider.h"
#include "ui/cutefish/cutefish_palette.h"
#include "ui/cutefish/cutefish_settings.h"
#include "ui/gfx/canvas.h"
#include "ui/views/background.h"
#include "ui/views/controls/button/button.h"
#include "ui/views/controls/button/label_button.h"
#include "ui/views/view.h"

namespace cutefish {

namespace {

// The plate behind a toolbar button.  It is the caption control's plate with the
// spec's own shape - same fill, same hover, same rim, a rounded square instead of
// a disc - so that the row of buttons along the top of the window reads as one
// set of controls rather than two.
class ToolbarPlateBackground : public views::Background {
 public:
  void Paint(gfx::Canvas* canvas, views::View* view) const override {
    auto* button = static_cast<views::LabelButton*>(view);

    // Only the icon buttons get a plate.  A button carrying a label - a chip in
    // a promotion, a suggested action - is a pill of its own, and a disc behind
    // its text would read as a rendering fault.
    if (!button->GetText().empty()) {
      return;
    }

    const gfx::Rect bounds = view->GetLocalBounds();
    // The spec's toolbar button is a 28 square with 7 of corner, centred in
    // whatever the layout gives it; a smaller button takes the plate at its own
    // size and keeps the same proportion of corner.
    const int side =
        std::min(kToolbarButtonSize,
                 std::min(bounds.width(), bounds.height()));
    if (side <= 0) {
      return;
    }
    const SkRect plate = SkRect::MakeXYWH(
        (bounds.width() - side) / 2.0f, (bounds.height() - side) / 2.0f, side,
        side);

    // A toolbar button carries no plate until the pointer is on it or pressed,
    // exactly as Mori's header buttons (header_button.cpp: paintEvent() draws the
    // glass only while hovered, pressed or highlighted).  The glyph stands on the
    // bar bare; the glass appears under it on interaction.  The caption controls
    // keep their faint resting disc, which is what the native apps do too.
    const PlateState state = StateOf(button->GetState());
    if (state != PlateState::kHovered && state != PlateState::kPressed) {
      return;
    }

    PaintControlPlate(canvas, plate, state,
                      CutefishSettings::GetInstance()->IsDarkMode(),
                      kToolbarButtonRadius * side / kToolbarButtonSize);
  }

 private:
  static PlateState StateOf(views::Button::ButtonState state) {
    switch (state) {
      case views::Button::STATE_HOVERED:
        return PlateState::kHovered;
      case views::Button::STATE_PRESSED:
        return PlateState::kPressed;
      case views::Button::STATE_DISABLED:
        return PlateState::kDisabled;
      default:
        return PlateState::kNormal;
    }
  }
};

}  // namespace

std::unique_ptr<views::Background> CreateToolbarPlateBackground() {
  return std::make_unique<ToolbarPlateBackground>();
}

}  // namespace cutefish
