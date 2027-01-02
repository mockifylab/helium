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

// Black of `alpha`, for the edges.
constexpr SkColor4f Black(float alpha) {
  return SkColor4f{0.0f, 0.0f, 0.0f, alpha};
}

constexpr SkColor4f kClear = SkColor4f{0.0f, 0.0f, 0.0f, 0.0f};

// The caption button's state as the plate painter wants it.
PlateState PlateStateOf(ButtonState state) {
  switch (state) {
    case ButtonState::kHovered:
      return PlateState::kHovered;
    case ButtonState::kPressed:
      return PlateState::kPressed;
    case ButtonState::kDisabled:
      return PlateState::kDisabled;
    case ButtonState::kNormal:
      break;
  }
  return PlateState::kNormal;
}

}  // namespace

void PaintControlPlate(gfx::Canvas* canvas,
                       const SkRect& plate,
                       PlateState state,
                       bool dark,
                       float radius) {
  const float side = plate.height();
  radius = std::clamp(radius, 0.0f, side / 2.0f);
  const SkRRect rrect = SkRRect::MakeRectXY(plate, radius, radius);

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
        /*is_pill_shaped=*/radius * 2.0f >= side)}));
    canvas->sk_canvas()->drawRRect(rrect, shadow_flags);
  }

  const bool hovered = state == PlateState::kHovered;
  const bool pressed = state == PlateState::kPressed;

  // A disabled control keeps its shape at this opacity
  // (window_controls.cpp: multiplyOpacity()).
  if (state == PlateState::kDisabled) {
    canvas->SaveLayerAlpha(AlphaOf(kControlDisabledOpacity));
  } else {
    canvas->Save();
  }

  canvas->sk_canvas()->clipRRect(rrect, true);

  // A glassy disc, not a flat opaque one.  Mori's window_controls.cpp paints the
  // plate as a surface "barely apart from the window, lit a little in its
  // middle" - a translucent sheen with edge light, never a solid fill - so a
  // control never reads as a grey square behind its glyph.  Chromium's Wayland
  // path cannot get the compositor's backdrop blur (see the note in
  // cutefish_window_frame_provider.cc), so the glass is a gradient sheen laid
  // over the opaque bar rather than a see-through surface.
  {
    const SkPoint pts[2] = {SkPoint::Make(0, plate.fTop),
                            SkPoint::Make(0, plate.fBottom)};
    const float pos[3] = {0.0f, 0.5f, 1.0f};
    SkColor4f body[3];
    if (dark) {
      body[0] = SkColor4f{1.0f, 1.0f, 1.0f, 0.07f};
      body[1] = SkColor4f{1.0f, 1.0f, 1.0f, 0.025f};
      body[2] = SkColor4f{1.0f, 1.0f, 1.0f, 0.09f};
    } else {
      body[0] = SkColor4f{1.0f, 1.0f, 1.0f, 0.55f};
      body[1] = SkColor4f{1.0f, 1.0f, 1.0f, 0.18f};
      body[2] = SkColor4f{1.0f, 1.0f, 1.0f, 0.45f};
    }
    cc::PaintFlags body_flags;
    body_flags.setAntiAlias(true);
    body_flags.setStyle(cc::PaintFlags::kFill_Style);
    body_flags.setShader(cc::PaintShader::MakeLinearGradient(
        pts, body, pos, 3, SkTileMode::kClamp));
    canvas->sk_canvas()->drawRect(plate, body_flags);
  }

  // Hover and press lay a tint over the glass, at Mori's own overlay weights
  // (window_controls.cpp: paintPlate, lit overlay 0.04 hovered / 0.08 pressed).
  if (hovered || pressed) {
    cc::PaintFlags tint;
    tint.setAntiAlias(true);
    tint.setStyle(cc::PaintFlags::kFill_Style);
    tint.setColor(dark
                      ? WithAlpha(SK_ColorWHITE, pressed ? 0.10 : 0.06)
                      : WithAlpha(SK_ColorBLACK, pressed ? 0.10 : 0.06));
    canvas->sk_canvas()->drawRect(plate, tint);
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
}

namespace {

// The glassy plate, glyph and all.  One instance per (button, state);
// gfx::CanvasImageSource rasterizes it on demand at each device scale and
// gfx::ImageSkia keeps the result.
class ControlImageSource : public gfx::CanvasImageSource {
 public:
  // `band` is the transparent margin kept around the control inside the image,
  // which is where the light mode's plate shadow has room to fall.  A coloured
  // dot is drawn flat, so its image is just the control box.
  ControlImageSource(int plate_side,
                     int band,
                     DisplayType type,
                     ButtonState state,
                     bool active)
      : gfx::CanvasImageSource(gfx::Size(plate_side + 2 * band,
                                         plate_side + 2 * band)),
        plate_side_(plate_side),
        band_(band),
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
  const int band_;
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
  // A caption control is a disc: the spec's 20 DIP circle, radius half
  // its side.
  PaintControlPlate(canvas, plate, PlateStateOf(state_), dark,
                    plate_side_ / 2.0f);

  const bool hovered = state_ == ButtonState::kHovered;
  const bool pressed = state_ == ButtonState::kPressed;

  // The glyph, weak while the window is inactive and the pointer is elsewhere.
  const bool strong = active_ || hovered || pressed;
  const SkColor ink = dark ? (strong ? kControlInkDarkStrong
                                     : kControlInkDarkWeak)
                           : (strong ? kControlInkLightStrong
                                     : kControlInkLightWeak);
  DrawGlyph(canvas, plate,
            std::lround(kControlGlyphSize * plate_side_ / kControlButtonSize),
            ink);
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
  const float margin = static_cast<float>(band_);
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

  const bool colored =
      CutefishSettings::GetInstance()->colored_window_controls();
  // The transparent band kept inside each image, around the control.  A plate
  // needs one for the light mode's shadow; a coloured dot is flat, so its image
  // is the control and nothing more.
  const int band = colored ? 0 : kControlShadowMargin;

  // The toolkit keeps controls 22 DIPs across and lets a window that is too
  // short for them ask for smaller ones (window_header.h: setButtonSize()).
  // A browser frame is never that short, but keep the clamp so a squeezed
  // toolbar still shows whole plates.
  const int available = std::max(0, top_area_height);
  plate_side_ = std::clamp(available - 2 * band, kSmallSpacing,
                           kControlButtonSize);
  image_size_ = gfx::Size(plate_side_ + 2 * band, plate_side_ + 2 * band);
  vertical_margin_ =
      std::max(0, (available - image_size_.height()) / 2);

  // The close button is the leading one, and the row is inset from the header's
  // own padding: 8 DIPs in a dialog, 14 in the browser's top bar (spec:
  // leftMargin 14; window_header.cpp: m_buttonMargin, kDialogCloseInset).  The
  // inset is measured from the outside of the image, so the band comes off it -
  // which lands the visible control, not its transparent padding, 14 DIPs in.
  leading_spacing_ =
      (frame_type_ == ui::FrameType::kDefault ? kDialogControlMargin
                                              : kControlBrowserMargin) -
      band;
  button_margin_ =
      gfx::Insets::TLBR(vertical_margin_, std::max(0, leading_spacing_), 0, 0);

  // Chromium puts this gap between the *images*, while the spec's 8 DIPs - and
  // the toolkit's 6 - are between the visible controls, so the band on either
  // side of a plate comes off here.  The result is negative for a plate: the
  // images overlap by 2 DIPs of transparent padding, which leaves the discs 8
  // apart as drawn on a 28 DIP pitch (kControlButtonSize + kControlSpacing) and
  // the hit targets 30 DIPs wide.  A coloured dot needs no subtraction, because
  // its image already is its 20 DIP control box; the dots then come out 7 DIPs
  // apart rather than the spec's 1, and closing that last 6 would overlap the
  // images by 5 DIPs, handing the edge of one dot's hit box to its neighbour.
  inter_button_spacing_ =
      (colored ? kControlColoredSpacing : kControlSpacing) - 2 * band;

  button_images_.clear();
  for (auto type : {DisplayType::kClose, DisplayType::kMinimize,
                    DisplayType::kMaximize, DisplayType::kRestore}) {
    for (auto state : {ButtonState::kNormal, ButtonState::kHovered,
                       ButtonState::kPressed, ButtonState::kDisabled}) {
      button_images_[type][state] =
          gfx::CanvasImageSource::MakeImageSkia<ControlImageSource>(
              plate_side_, band, type, state, active);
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
