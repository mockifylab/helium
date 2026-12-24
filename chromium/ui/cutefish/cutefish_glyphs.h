// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_GLYPHS_H_
#define UI_CUTEFISH_CUTEFISH_GLYPHS_H_

#include "third_party/skia/include/core/SkPath.h"
#include "ui/linux/nav_button_provider.h"

namespace cutefish {

// The stroke width the window control glyph for `type` is drawn with, for a
// glyph box `size` DIPs across.  The artwork ships as 14x14 SVGs stroked at
// 1.12, except the restore glyph at 1.2
// (cutefish-toolkit/data/icons/window-control-*.svg), and the toolkit scales it
// with the plate (window_controls.cpp: scaled()).
float WindowGlyphStrokeWidth(
    ui::NavButtonProvider::FrameButtonDisplayType type,
    float size);

// The glyph for one caption control, in a square of `size` DIPs with its top
// left at the origin.  These are open strokes with round caps and joins, so
// callers draw them with a stroking paint rather than a fill;
// WindowGlyphStrokeWidth() gives the width.
//
// Transcribed from the toolkit's own artwork rather than from Chromium's
// kWindowControl* icons, so the browser's controls match the desktop's:
//   window-control-close.svg     M3.967 3.967L10.033 10.033  M10.033 3.967L3.967 10.033
//   window-control-minimize.svg  M3.267 6.4H10.733
//   window-control-maximize.svg  M7.5 3.6H10.4V6.5  M6.5 10.4H3.6V7.5
//   window-control-restore.svg   M8.45 3.05V5.55H10.95  M5.55 10.95V8.45H3.05
SkPath WindowGlyphPath(ui::NavButtonProvider::FrameButtonDisplayType type,
                       float size);

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_GLYPHS_H_
