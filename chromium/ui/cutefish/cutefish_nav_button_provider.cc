// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/cutefish/cutefish_nav_button_provider.h"

#include <algorithm>
#include <cmath>

#include "cc/paint/paint_flags.h"
#include "cc/paint/paint_shader.h"
#include "third_party/skia/include/core/SkCanvas.h"
#include "third_party/skia/include/core/SkColor.h"
#include "third_party/skia/include/core/SkPath.h"
#include "third_party/skia/include/core/SkPoint.h"
#include "third_party/skia/include/core/SkRRect.h"
#include "third_party/skia/include/core/SkRect.h"
#include "ui/cutefish/cutefish_glyphs.h"
#include "ui/cutefish/cutefish_palette.h"
#include "ui/cutefish/cutefish_settings.h"
#include "ui/gfx/canvas.h"
#include "ui/gfx/geometry/vector2d.h"
#include "ui/gfx/image/canvas_image_source.h"
#include "ui/gfx/shadow_value.h"
#include "ui/gfx/skia_paint_util.h"

namespace cutefish {

namespace {

using ButtonState = ui::NavButtonProvider::ButtonState;
using DisplayType = ui::NavButtonProvider::FrameButtonDisplayType;

// A white of `alpha`, for the gradients, which the toolkit builds from white.
constexpr SkColor4f White(float alpha) {
  return SkColor4f{1.0f, 1.0f, 1.0f, alpha};
}

// Black of `alpha`, for the edges.
constexpr SkColor4f Black(float alpha) {
  return SkColor4f{0.0f, 0.0f, 0.0f, alpha};
}

constexpr SkColor4f kClear = SkColor4f{0.0f, 0.0f, 0.0f, 0.0f};

// The glassy plate, glyph and all.  One instance per (button, state);
// gfx::CanvasImageSource rasterizes it on demand at each device scale and
// gfx::ImageSkia keeps the result.
class ControlImageSource : public gfx::CanvasImageSource {
 public:
  ControlImageSource(int plate_side,
                     DisplayType type,
                     ButtonState state,
                     bool active)
      : gfx::CanvasImageSource(
            gfx::Size(plate_side + 2 * kControlShadowMargin,
                      plate_side + 2 * kControlShadowMargin)),
        plate_side_(plate_side),
        type_(type),
        state_(state),
        active_(active) {}

  ~ControlImageSource() override = default;

  void Draw(gfx::Canvas* canvas) override;

 private:
  // The plate, with the body, its edge and the glyph over it.
  void DrawPlate(gfx::Canvas* canvas, const SkRect& plate, bool dark) const;
  // The red, amber and green dot, for the coloured-controls setting.
  void DrawColoredDot(gfx::Canvas* canvas, const SkRect& bounds) const;
  // The stroked artwork, centred in `bounds` at `artwork` DIPs across.
  void DrawGlyph(gfx::Canvas* canvas,
                 const SkRect& bounds,
                 float artwork,
                 SkColor ink) const;

  const int plate_side_;
  const DisplayType type_;
  const ButtonState state_;
  const bool active_;
};

void ControlImageSource::DrawGlyph(gfx::Canvas* canvas,
                                   const SkRect& bounds,
                                   float artwork,
                                   SkColor ink) const {
  cc::PaintFlags flags;
  flags.setAntiAlias(true);
  flags.setStyle(cc::PaintFlags::kStroke_Style);
  flags.setStrokeWidth(WindowGlyphStrokeWidth(type_, artwork));
  flags.setStrokeCap(cc::PaintFlags::Cap::kRound_Cap);
  flags.setStrokeJoin(cc::PaintFlags::Join::kRound_Join);
  flags.setColor(ink);

  const SkPath path = WindowGlyphPath(type_, artwork);
  canvas->Save();
  // The toolkit snaps the artwork box to whole device pixels and centres it in
  // the control (window_controls.cpp: paintPlate()).
  canvas->sk_canvas()->translate(
      bounds.fLeft + std::round((bounds.width() - artwork) / 2.0f),
      bounds.fTop + std::round((bounds.height() - artwork) / 2.0f));
  canvas->DrawPath(path, flags);
  canvas->Restore();
}

void ControlImageSource::DrawPlate(gfx::Canvas* canvas,
                                   const SkRect& plate,
                                   bool dark) const {
  const float side = plate_side_;
  const float radius = side / 2.0f;
  const SkRRect rrect = SkRRect::MakeRectXY(plate, radius, radius);

  cc::PaintFlags flags;
  flags.setAntiAlias(true);
  flags.setStyle(cc::PaintFlags::kFill_Style);

  // Light mode lays a faint shadow under the plate; dark mode does not
  // (window_controls.cpp: paintPlateBody()).
  if (!dark) {
    cc::PaintFlags shadow_flags;
    shadow_flags.setAntiAlias(true);
    shadow_flags.setStyle(cc::PaintFlags::kFill_Style);
    // Nothing of the shape itself shows: gfx::CreateShadowDrawLooper() draws
    // the original paint last, and it is transparent.  The shadow's blur field
    // is a CSS-like radius, which that helper halves before turning it into a
    // sigma, hence the four.
    const int sigma = std::lround(side * kControlShadowSigmaFactor);
    shadow_flags.setColor(SK_ColorTRANSPARENT);
    shadow_flags.setLooper(gfx::CreateShadowDrawLooper({gfx::ShadowValue(
        gfx::Vector2d(0, std::lround(side * kControlShadowOffsetFactor)),
        4 * sigma, WithAlpha(SK_ColorBLACK, 0.04),
        /*is_pill_shaped=*/true)}));
    canvas->sk_canvas()->drawRRect(rrect, shadow_flags);
  }

  const bool hovered = state_ == ButtonState::kHovered;
  const bool pressed = state_ == ButtonState::kPressed;
  const double overlay = pressed ? kControlPressedOverlay
                                 : (hovered ? kControlHoverOverlay : 0.0);
  const double body = dark ? kDarkBodyWeight : kLightBodyWeight;

  // The plate and the glyph together fade out when the control is disabled
  // (window_controls.cpp: multiplyOpacity()).
  if (state_ == ButtonState::kDisabled) {
    canvas->SaveLayerAlpha(AlphaOf(kControlDisabledOpacity));
  } else {
    canvas->Save();
  }

  canvas->sk_canvas()->clipRRect(rrect, true);

  // A horizontal band, brightest in the middle of the plate.
  {
    const SkPoint points[2] = {SkPoint::Make(plate.fLeft, 0),
                               SkPoint::Make(plate.fRight, 0)};
    const SkColor4f colors[3] = {
        White(kBodyGradientLeadingAlpha * body),
        White(kBodyGradientCentreAlpha * body),
        White(kBodyGradientLeadingAlpha * body),
    };
    const float positions[3] = {0.0f, 0.5f, 1.0f};
    flags.setShader(cc::PaintShader::MakeLinearGradient(
        points, colors, positions, 3, SkTileMode::kClamp));
    canvas->sk_canvas()->drawRect(plate, flags);
    flags.setShader(nullptr);
  }

  // A vertical lift through the lower half of the plate.
  {
    const SkPoint points[2] = {
        SkPoint::Make(0, plate.fTop + kBodyGradientVerticalStart * side),
        SkPoint::Make(0, plate.fTop + kBodyGradientVerticalEnd * side)};
    const SkColor4f colors[2] = {White(0.0f),
                                 White(kBodyGradientVerticalAlpha * body)};
    flags.setShader(cc::PaintShader::MakeLinearGradient(points, colors, nullptr,
                                                        2, SkTileMode::kClamp));
    canvas->sk_canvas()->drawRect(plate, flags);
    flags.setShader(nullptr);
  }

  // Light plates carry a gloss: bright along the top edge, bright again along
  // the bottom (window_controls.cpp: paintPlateBody(), the !dark branch).
  if (!dark) {
    const SkPoint points[2] = {SkPoint::Make(0, plate.fTop),
                               SkPoint::Make(0, plate.fBottom)};
    const SkColor4f colors[10] = {
        White(1.0f),  White(1.0f),   White(0.5f),  White(0.25f), White(0.0f),
        White(0.0f),  White(0.3f),   White(0.6f),  White(1.0f),  White(1.0f),
    };
    const float positions[10] = {0.0f, 0.035f, 0.07f, 0.12f,  0.25f,
                                 0.85f, 0.93f,  0.955f, 0.97f, 1.0f};
    flags.setShader(cc::PaintShader::MakeLinearGradient(
        points, colors, positions, 10, SkTileMode::kClamp));
    canvas->sk_canvas()->drawRect(plate, flags);
    flags.setShader(nullptr);
  }

  // Hovering darkens a light plate and brightens a dark one.
  if (overlay > 0.0) {
    flags.setColor(dark ? WithAlpha(SK_ColorWHITE, overlay)
                        : WithAlpha(SK_ColorBLACK, overlay));
    canvas->sk_canvas()->drawRect(plate, flags);
  }

  canvas->Restore();

  // The rim.  Both modes work it along the outline's angle, so it is strongest
  // at the sides and gone at the top and bottom; for a round plate a vertical
  // gradient across the stroke follows the same curve.  The light rim's alpha
  // runs 0.10 at the top, 0.32 in the middle, 0.14 at the bottom
  // (window_controls.cpp: paintLightRim()); the dark line is 0.65 at the sides
  // and absent at the top and bottom (window_controls.cpp: lineAt()).
  {
    // SkRRect has no makeInset(); inset() edits in place and rescales the radii
    // to match, which is what the light mode's inner line needs.
    SkRRect stroked = rrect;
    if (!dark) {
      stroked.inset(kControlRim / 2.0f, kControlRim / 2.0f);
    }
    cc::PaintFlags rim_flags;
    rim_flags.setAntiAlias(true);
    rim_flags.setStyle(cc::PaintFlags::kStroke_Style);
    rim_flags.setStrokeWidth(kControlRim);
    const SkPoint points[2] = {SkPoint::Make(0, plate.fTop),
                               SkPoint::Make(0, plate.fBottom)};
    const float positions[3] = {0.0f, 0.5f, 1.0f};
    SkColor4f colors[3] = {kClear, kClear, kClear};
    if (dark) {
      colors[0] = kClear;
      colors[1] = Black(kDarkEdgeLineAlpha);
      colors[2] = kClear;
    } else {
      colors[0] = Black(kLightRimAlphaTop);
      colors[1] = Black(kLightRimAlphaMiddle);
      colors[2] = Black(kLightRimAlphaBottom);
    }
    rim_flags.setShader(cc::PaintShader::MakeLinearGradient(
        points, colors, positions, 3, SkTileMode::kClamp));
    canvas->sk_canvas()->drawRRect(stroked, rim_flags);
  }

  // The glyph, weak while the window is inactive and the pointer is elsewhere.
  const bool strong = active_ || hovered || pressed;
  const SkColor ink = dark ? (strong ? kControlInkDarkStrong
                                     : kControlInkDarkWeak)
                           : (strong ? kControlInkLightStrong
                                     : kControlInkLightWeak);
  DrawGlyph(canvas, plate,
            std::lround(kControlGlyphSize * side / kControlButtonSize), ink);
}

void ControlImageSource::DrawColoredDot(gfx::Canvas* canvas,
                                         const SkRect& bounds) const {
  const float side = plate_side_;
  const bool hovered = state_ == ButtonState::kHovered;
  const bool pressed = state_ == ButtonState::kPressed;
  const bool enabled = state_ != ButtonState::kDisabled;
  const bool dark = CutefishSettings::GetInstance()->IsDarkMode();
  const Palette& palette = GetPalette(dark);

  // A dot of its own size, centred in the control (window_controls.cpp:
  // paintColored()).
  const float dot = std::lround(kControlColoredPlateSize * side /
                                kControlButtonSize);
  const SkRect rect = SkRect::MakeXYWH(
      bounds.fLeft + std::round((bounds.width() - dot) / 2.0f),
      bounds.fTop + std::round((bounds.height() - dot) / 2.0f), dot, dot);
  const float radius = dot / 2.0f;
  const SkRRect rrect = SkRRect::MakeRectXY(rect, radius, radius);

  if (!enabled) {
    canvas->SaveLayerAlpha(AlphaOf(kControlDisabledOpacity));
  } else {
    canvas->Save();
  }

  const SkColor base =
      type_ == DisplayType::kClose     ? kColoredClose
      : type_ == DisplayType::kMinimize ? kColoredMinimize
                                        : kColoredMaximize;
  const bool lit = (active_ || hovered || pressed) && enabled;

  cc::PaintFlags flags;
  flags.setAntiAlias(true);
  flags.setStyle(cc::PaintFlags::kFill_Style);
  if (lit) {
    SkColor fill = base;
    if (pressed) {
      fill = SkColorSetRGB(
          static_cast<int>(SkColorGetR(base) * kColoredPressedFactor),
          static_cast<int>(SkColorGetG(base) * kColoredPressedFactor),
          static_cast<int>(SkColorGetB(base) * kColoredPressedFactor));
    }
    flags.setColor(fill);
  } else {
    flags.setColor(WithAlpha(
        palette.header_button_tint,
        (dark ? kColoredInactiveAlphaDark : kColoredInactiveAlphaLight) +
            (pressed ? kColoredPressedAlpha : 0.0)));
  }
  canvas->sk_canvas()->drawRRect(rrect, flags);

  cc::PaintFlags rim_flags;
  rim_flags.setAntiAlias(true);
  rim_flags.setStyle(cc::PaintFlags::kStroke_Style);
  rim_flags.setStrokeWidth(kControlRim);
  rim_flags.setColor(kColoredDotRim);
  canvas->sk_canvas()->drawRRect(rrect, rim_flags);

  // A coloured dot shows its cross, bar or corners only while the pointer is
  // over the row.
  if (enabled && (hovered || pressed)) {
    DrawGlyph(canvas, rect,
              std::lround(kControlGlyphSize * side / kControlButtonSize),
              kColoredDotInk);
  }

  canvas->Restore();
}

void ControlImageSource::Draw(gfx::Canvas* canvas) {
  const float margin = kControlShadowMargin;
  const SkRect bounds = SkRect::MakeXYWH(
      margin, margin, plate_side_, plate_side_);

  CutefishSettings* settings = CutefishSettings::GetInstance();
  if (settings->colored_window_controls()) {
    DrawColoredDot(canvas, bounds);
    return;
  }
  DrawPlate(canvas, bounds, settings->IsDarkMode());
}

}  // namespace

CutefishNavButtonProvider::CutefishNavButtonProvider(ui::FrameType frame_type)
    : frame_type_(frame_type) {}

CutefishNavButtonProvider::~CutefishNavButtonProvider() = default;

void CutefishNavButtonProvider::RedrawImages(int top_area_height,
                                             bool maximized,
                                             bool active) {
  active_ = active;

  // The toolkit keeps controls 22 DIPs across and lets a window that is too
  // short for them ask for smaller ones (window_header.h: setButtonSize()).
  // A browser frame is never that short, but keep the clamp so a squeezed
  // toolbar still shows whole plates.
  const int available = std::max(0, top_area_height);
  plate_side_ = std::clamp(available - 2 * kControlShadowMargin,
                           kSmallSpacing, kControlButtonSize);
  image_size_ = gfx::Size(plate_side_ + 2 * kControlShadowMargin,
                          plate_side_ + 2 * kControlShadowMargin);
  vertical_margin_ =
      std::max(0, (available - image_size_.height()) / 2);

  // The close button is the leading one, and the desktop keeps a margin before
  // the row: 4 DIPs in a window, 8 in a dialog (window_header.cpp:
  // m_buttonMargin, kDialogCloseInset).  The image reserves its own band for the
  // shadow, which covers most of that already.
  leading_spacing_ = frame_type_ == ui::FrameType::kDefault
                         ? kDialogControlMargin - kControlShadowMargin
                         : kControlMargin - kControlShadowMargin;
  button_margin_ =
      gfx::Insets::TLBR(vertical_margin_, std::max(0, leading_spacing_), 0, 0);

  const bool colored = CutefishSettings::GetInstance()->colored_window_controls();
  inter_button_spacing_ =
      colored ? kControlColoredSpacing : kControlSpacing;

  button_images_.clear();
  for (auto type : {DisplayType::kClose, DisplayType::kMinimize,
                    DisplayType::kMaximize, DisplayType::kRestore}) {
    for (auto state : {ButtonState::kNormal, ButtonState::kHovered,
                       ButtonState::kPressed, ButtonState::kDisabled}) {
      button_images_[type][state] =
          gfx::CanvasImageSource::MakeImageSkia<ControlImageSource>(
              plate_side_, type, state, active);
    }
  }
}

gfx::ImageSkia CutefishNavButtonProvider::GetImage(
    ui::NavButtonProvider::FrameButtonDisplayType type,
    ButtonState state) const {
  auto type_it = button_images_.find(type);
  if (type_it == button_images_.end()) {
    return gfx::ImageSkia();
  }
  auto state_it = type_it->second.find(state);
  if (state_it == type_it->second.end()) {
    return gfx::ImageSkia();
  }
  return state_it->second;
}

gfx::Insets CutefishNavButtonProvider::GetNavButtonMargin(
    ui::NavButtonProvider::FrameButtonDisplayType type) const {
  if (type == DisplayType::kClose) {
    return button_margin_;
  }
  return gfx::Insets::TLBR(vertical_margin_, 0, 0, 0);
}

gfx::Insets CutefishNavButtonProvider::GetTopAreaSpacing() const {
  // The row of controls is inset from the header's own padding by the button
  // margin; the same gap is left before the content that follows.
  return gfx::Insets::TLBR(0, kControlMargin, 0, kControlSpacing);
}

int CutefishNavButtonProvider::GetNavButtonHeight(bool maximized) const {
  return image_size_.height() + vertical_margin_;
}

int CutefishNavButtonProvider::GetInterNavButtonSpacing() const {
  return inter_button_spacing_;
}

}  // namespace cutefish
