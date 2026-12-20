// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_WINDOW_FRAME_PROVIDER_H_
#define UI_CUTEFISH_CUTEFISH_WINDOW_FRAME_PROVIDER_H_

#include "ui/base/ui_base_types.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/linux/window_frame_provider.h"

namespace cutefish {

// Draws the browser window's own frame the way the Cutefish shell draws one:
// three soft shadow lobes, a one-pixel hairline and a 14 DIP corner, with no
// border of its own.
//
// Only the top corners are rounded here, because that is all Chromium can draw:
// the web contents are not clipped to a mask (ui::FrameView::GetClientMask()
// returns false for the browser frame), so a rounded bottom corner would leave
// the page's own square corner sticking out of the frame.  The shell rounds and
// clips the whole surface itself in its ServerExterior mode, so on a Cutefish
// session all four corners are round in the end.
//
// The numbers come from cutefish-compositor/src/decoration/, which is what
// paints a Cutefish window on screen:
//   decoration_theme.h  Metrics (titleBarHeight 36, borderWidth 0, resizeMargin
//                       5, the shadow lobes of shadowFor()).
//   window_visual_style.cpp  kRadius = 14 ("Logical pixels, all four corners"),
//                            kOutlineWidthPx = 1.0 and the outline/highlight
//                            colours.
//   shadow.cpp  how the shell turns those lobes into margins.
//
// Chromium's ui::WindowFrameProvider is the hook a desktop uses to draw its own
// client-side decorations; FallbackLinuxUi hands out one of these when the
// session is Cutefish, which makes BrowserFrameViewLinuxNative use it.
class CutefishWindowFrameProvider : public ui::WindowFrameProvider {
 public:
  CutefishWindowFrameProvider(ui::FrameType type,
                              bool solid_frame,
                              bool tiled,
                              bool maximized);

  CutefishWindowFrameProvider(const CutefishWindowFrameProvider&) = delete;
  CutefishWindowFrameProvider& operator=(const CutefishWindowFrameProvider&) =
      delete;

  ~CutefishWindowFrameProvider() override;

  // ui::WindowFrameProvider:
  int GetTopCornerRadiusDip() override;
  bool IsTopFrameTranslucent() override;
  gfx::Insets GetFrameThicknessDip() override;
  int GetTopAreaMinHeightDip() override;
  gfx::Insets GetTopAreaPaddingDip() override;
  gfx::Insets GetTopAreaBorderDip() override;
  void PaintWindowFrame(gfx::Canvas* canvas,
                        const gfx::Rect& rect,
                        int top_area_height,
                        bool focused,
                        const gfx::Insets& input_insets) override;

 private:
  // False for the window states the shell decorates squarely: no shadow, no
  // corner, no hairline.
  bool drawsFrame() const;

  // The margin the shell leaves inside the header, which differs between the
  // browser window and a dialog (window_header.cpp: m_buttonMargin).
  int headerMargin() const;

  const ui::FrameType type_;
  const bool solid_frame_;
  const bool tiled_;
  const bool maximized_;
};

// Returns the provider for one combination of frame settings, creating it on
// first use.  The result is owned by this file and lives until the process
// ends, which is what ui::LinuxUiTheme::GetWindowFrameProvider() promises.
ui::WindowFrameProvider* GetCutefishWindowFrameProvider(ui::FrameType type,
                                                        bool solid_frame,
                                                        bool tiled,
                                                        bool maximized);

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_WINDOW_FRAME_PROVIDER_H_
