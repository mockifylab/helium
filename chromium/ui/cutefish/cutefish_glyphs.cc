// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/cutefish/cutefish_glyphs.h"

#include "third_party/skia/include/core/SkPathBuilder.h"

namespace cutefish {

namespace {

// The artwork files are 14x14; the restore glyph is stroked a little heavier
// than the other three.
constexpr float kArtworkViewBox = 14.0f;
constexpr float kArtworkStrokeWidth = 1.12f;
constexpr float kRestoreStrokeWidth = 1.2f;

}  // namespace

float WindowGlyphStrokeWidth(
    ui::NavButtonProvider::FrameButtonDisplayType type,
    float size) {
  const float width =
      type == ui::NavButtonProvider::FrameButtonDisplayType::kRestore
          ? kRestoreStrokeWidth
          : kArtworkStrokeWidth;
  return size * width / kArtworkViewBox;
}

SkPath WindowGlyphPath(ui::NavButtonProvider::FrameButtonDisplayType type,
                       float size) {
  const float scale = size / kArtworkViewBox;
  const auto x = [scale](float v) { return v * scale; };

  // The glyphs are stroked, so the paths stay open and the fill rule does not
  // matter.
  SkPathBuilder path;
  switch (type) {
    case ui::NavButtonProvider::FrameButtonDisplayType::kClose:
      // M3.967 3.967L10.033 10.033 M10.033 3.967L3.967 10.033
      path.moveTo(x(3.967f), x(3.967f));
      path.lineTo(x(10.033f), x(10.033f));
      path.moveTo(x(10.033f), x(3.967f));
      path.lineTo(x(3.967f), x(10.033f));
      break;
    case ui::NavButtonProvider::FrameButtonDisplayType::kMinimize:
      // M3.267 6.4H10.733
      path.moveTo(x(3.267f), x(6.4f));
      path.lineTo(x(10.733f), x(6.4f));
      break;
    case ui::NavButtonProvider::FrameButtonDisplayType::kMaximize:
      // M7.5 3.6H10.4V6.5 M6.5 10.4H3.6V7.5
      path.moveTo(x(7.5f), x(3.6f));
      path.lineTo(x(10.4f), x(3.6f));
      path.lineTo(x(10.4f), x(6.5f));
      path.moveTo(x(6.5f), x(10.4f));
      path.lineTo(x(3.6f), x(10.4f));
      path.lineTo(x(3.6f), x(7.5f));
      break;
    case ui::NavButtonProvider::FrameButtonDisplayType::kRestore:
      // M8.45 3.05V5.55H10.95 M5.55 10.95V8.45H3.05
      path.moveTo(x(8.45f), x(3.05f));
      path.lineTo(x(8.45f), x(5.55f));
      path.lineTo(x(10.95f), x(5.55f));
      path.moveTo(x(5.55f), x(10.95f));
      path.lineTo(x(5.55f), x(8.45f));
      path.lineTo(x(3.05f), x(8.45f));
      break;
  }
  return path.detach();
}

}  // namespace cutefish
