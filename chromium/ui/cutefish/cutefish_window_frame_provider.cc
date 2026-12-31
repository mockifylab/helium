// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/cutefish/cutefish_window_frame_provider.h"

#include <array>
#include <map>
#include <memory>

#include "base/no_destructor.h"
#include "cc/paint/paint_flags.h"
#include "cc/paint/paint_filter.h"
#include "third_party/skia/include/core/SkCanvas.h"
#include "third_party/skia/include/core/SkColor.h"
#include "third_party/skia/include/core/SkPoint.h"
#include "third_party/skia/include/core/SkRRect.h"
#include "third_party/skia/include/core/SkRect.h"
#include "third_party/skia/include/core/SkRefCnt.h"
#include "ui/cutefish/cutefish_palette.h"
#include "ui/cutefish/cutefish_settings.h"
#include "ui/gfx/canvas.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/gfx/geometry/rect.h"
#include "ui/gfx/geometry/rect_f.h"
#include "ui/gfx/geometry/skia_conversions.h"
#include "ui/gfx/scoped_canvas.h"

namespace cutefish {

namespace {

// One Gaussian lobe of the window shadow, as the shell describes it.
struct ShadowLobe {
  float sigma;
  float offset_y;
  float opacity;
};

// The three lobes the Cutefish shell lays under a top-level window
// (cutefish-compositor/src/decoration/decoration_theme.h: shadowFor(), which is
// lobes(24, 9, 14, 1.0) for an active window).  `sigma` is a Gaussian standard
// deviation in logical pixels and `opacity` the lobe's alpha.
constexpr std::array<ShadowLobe, 3> kWindowShadowLobes = {{
    {24.0f, 14.0f, 0.22f},
    {9.0f, 7.0f, 0.15f},
    {1.5f, 1.0f, 0.16f},
}};

// An inactive window keeps the same geometry and 55% of the strength
// (decoration_theme.h: shadowFor(ShadowElevation::Inactive)).
constexpr float kInactiveShadowStrength = 0.55f;

// Room kept around the window for the shadow, in DIPs.  The shell truncates a
// lobe at 3 sigma (decoration/shadow.cpp), which would ask for 86 DIP below a
// window here; Chromium draws the client-side decoration inside the window
// itself, so that room has to come off the window.  These margins keep the part
// of the shadow anyone can see - up to about one sigma past the edge - and are
// the order of magnitude a GTK theme asks for.  What is left of the widest lobe
// past the margin is a few percent alpha and gets cut by the window boundary.
constexpr int kShadowMargin = 24;
constexpr int kShadowMarginBottom = 30;

// The highlight just inside the shell's hairline
// (decoration/window_visual_style.cpp: kHighlightColor and kDarkHighlightColor).
// The hairline itself is the edition's spec colour, kFrameBorderDark and
// kFrameBorderLight.  kOutlineWidthPx says the line is one *physical* pixel
// wide, so it is divided by the scale factor when drawn.
constexpr double kHighlightAlphaLight = 0.15;
constexpr double kHighlightAlphaDark = 0.2;

// Keys the per-frame-settings cache of GetCutefishWindowFrameProvider().
int CacheKey(ui::FrameType type, bool solid_frame, bool tiled, bool maximized) {
  return (static_cast<int>(type) << 3) | (solid_frame ? 4 : 0) |
         (tiled ? 2 : 0) | (maximized ? 1 : 0);
}

// The rounded rectangle a window is cut to, in DIPs.  PaintWindowFrame() is
// handed the whole frame area, so the window itself is that rectangle inset by
// the frame thickness - the same reading WindowFrameProviderGtk uses.
SkRRect BodyRRect(const gfx::Rect& rect, const gfx::Insets& thickness,
                  int radius) {
  gfx::Rect body(rect);
  body.Inset(thickness);
  const SkScalar r = static_cast<SkScalar>(radius);
  const SkVector corners[4] = {{r, r}, {r, r}, {r, r}, {r, r}};
  SkRRect rrect;
  rrect.setRectRadii(gfx::RectFToSkRect(gfx::RectF(body)), corners);
  return rrect;
}

}  // namespace

CutefishWindowFrameProvider::CutefishWindowFrameProvider(ui::FrameType type,
                                                          bool solid_frame,
                                                          bool tiled,
                                                          bool maximized)
    : type_(type),
      solid_frame_(solid_frame),
      tiled_(tiled),
      maximized_(maximized) {}

CutefishWindowFrameProvider::~CutefishWindowFrameProvider() = default;

int CutefishWindowFrameProvider::GetTopCornerRadiusDip() {
  if (!drawsFrame()) {
    return 0;
  }
  // window_visual_style.cpp: kRadius, "Logical pixels, all four corners".
  return static_cast<int>(kWindowRadius);
}

bool CutefishWindowFrameProvider::IsTopFrameTranslucent() {
  // The header is opaque.  The toolkit draws its window as a translucent surface
  // over the desktop's blurred backdrop, but nothing here can ask a compositor for
  // that blur: ui/ozone names no blur protocol - grep -rln "background.effect"
  // ui/ozone is empty - and there is no cutefish-surface-blur-v1 anywhere in the
  // tree; third_party/wayland-protocols has the ext-background-effect-v1 XML and an
  // ext_background_effect_protocol target (BUILD.gn:38) that nothing binds.  So the
  // bar is painted from the flat colour in cutefish_chrome_color_mixer.cc instead,
  // and the only transparent pixels this provider leaves are the ones outside the
  // rounded corners, which are not part of the frame's top area.
  //
  // Reporting true here would be a real defect, not a hint: the answer becomes
  // BrowserFrameViewLinuxNative::GetTranslucentTopAreaHeight(), which the desktop
  // window tree host subtracts from the window's opaque region.  The whole 44 DIP
  // bar was therefore declared non-opaque, which is how the band behind the
  // caption buttons ended up unpainted on a session with no compositor.  The GTK
  // provider answers the same question with `!solid_frame_ &&
  // HeaderIsTranslucent()` (ui/gtk/window_frame_provider_gtk.cc), i.e. false for
  // an opaque theme; the corner radius still comes from
  // GetTopCornerRadiusDip(), so the corners stay soft.
  return false;
}

gfx::Insets CutefishWindowFrameProvider::GetFrameThicknessDip() {
  if (!drawsFrame()) {
    return gfx::Insets();
  }
  return gfx::Insets::TLBR(kShadowMargin, kShadowMargin, kShadowMarginBottom,
                           kShadowMargin);
}

int CutefishWindowFrameProvider::GetTopAreaMinHeightDip() {
  // The header is kHeaderHeight tall overall; the caller adds the padding below
  // to this to get there.
  return kHeaderHeight - 2 * headerMargin();
}

gfx::Insets CutefishWindowFrameProvider::GetTopAreaPaddingDip() {
  return gfx::Insets(headerMargin());
}

gfx::Insets CutefishWindowFrameProvider::GetTopAreaBorderDip() {
  // decoration_theme.h: Metrics::borderWidth = 0.  The one-pixel hairline is
  // painted as part of the frame and takes no room of its own.
  return gfx::Insets();
}

void CutefishWindowFrameProvider::PaintWindowFrame(
    gfx::Canvas* canvas,
    const gfx::Rect& rect,
    int /* top_area_height */,
    bool focused,
    const gfx::Insets& /* input_insets */) {
  const gfx::Insets thickness = GetFrameThicknessDip();
  if (thickness.IsEmpty()) {
    return;
  }

  const bool dark = CutefishSettings::GetInstance()->IsDarkMode();
  const SkRRect body =
      BodyRRect(rect, thickness, GetTopCornerRadiusDip());

  gfx::ScopedCanvas scoped_canvas(canvas);

  // The shadow lobes.
  //
  // Chromium 159 has no mask filter on cc::PaintFlags (cc/paint/paint_flags.h
  // offers setColorFilter, setShader, setImageFilter and setLooper) and
  // cc::PaintCanvas only takes cc::PaintFlags, so the blur the shell gets from
  // SkMaskFilter::MakeBlur(kOuter, ...) is done with the equivalent
  // decal-tiled blur filter, the way //third_party/blink does it in
  // fe_gaussian_blur.cc.  A blur filter feathers both sides of the shape where
  // kOuter feathers only the outside; the inside half falls under the window's
  // own opaque pixels, so what anyone can see is the same falloff.
  cc::PaintFlags flags;
  flags.setAntiAlias(true);
  flags.setStyle(cc::PaintFlags::kFill_Style);
  const double strength = focused ? 1.0 : kInactiveShadowStrength;
  for (const ShadowLobe& lobe : kWindowShadowLobes) {
    flags.setColor(WithAlpha(SK_ColorBLACK, lobe.opacity * strength));
    // Sigma is in DIPs, which is what the shell calls "logical pixels", so the
    // shadow stays the same size at every scale factor - the canvas is already
    // scaled when it gets here.
    flags.setImageFilter(
        sk_make_sp<cc::BlurPaintFilter>(lobe.sigma, lobe.sigma,
                                        SkTileMode::kDecal, nullptr));
    canvas->sk_canvas()->save();
    canvas->sk_canvas()->translate(0.0f, lobe.offset_y);
    canvas->sk_canvas()->drawRRect(body, flags);
    canvas->sk_canvas()->restore();
  }

  // The hairline on the window's edge and the highlight just inside it.
  const float line_width = 1.0f / canvas->image_scale();
  flags.setImageFilter(nullptr);
  flags.setStyle(cc::PaintFlags::kStroke_Style);
  flags.setStrokeWidth(line_width);
  for (const bool highlight : {false, true}) {
    flags.setColor(highlight
                       ? WithAlpha(SK_ColorWHITE, dark ? kHighlightAlphaDark
                                                       : kHighlightAlphaLight)
                       : (dark ? kFrameBorderDark : kFrameBorderLight));
    // The highlight sits one pixel inside the outline
    // (window_visual_style.cpp: "Drawn just inside the outline").
    SkRRect line = body;
    if (highlight) {
      line.inset(line_width, line_width);
    }
    canvas->sk_canvas()->drawRRect(line, flags);
  }
}

bool CutefishWindowFrameProvider::drawsFrame() const {
  // A maximized or tiled window reaches a screen edge, so the shell gives it
  // neither shadow nor corner; a solid frame cannot be transparent at all.
  return !solid_frame_ && !tiled_ && !maximized_;
}

int CutefishWindowFrameProvider::headerMargin() const {
  // window_header.cpp: m_buttonMargin is 4 for a normal window and 8 for a
  // dialog.  ui::FrameType only tells the browser window from the rest, so the
  // wider margin goes with everything that is not the browser window.
  return type_ == ui::FrameType::kBrowser ? kControlMargin
                                         : kDialogControlMargin;
}

ui::WindowFrameProvider* GetCutefishWindowFrameProvider(ui::FrameType type,
                                                        bool solid_frame,
                                                        bool tiled,
                                                        bool maximized) {
  static base::NoDestructor<
      std::map<int, std::unique_ptr<ui::WindowFrameProvider>>>
      providers;
  auto it = providers->find(CacheKey(type, solid_frame, tiled, maximized));
  if (it == providers->end()) {
    it = providers
             ->emplace(CacheKey(type, solid_frame, tiled, maximized),
                       std::make_unique<CutefishWindowFrameProvider>(
                           type, solid_frame, tiled, maximized))
             .first;
  }
  return it->second.get();
}

}  // namespace cutefish
