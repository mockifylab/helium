// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_VIEWS_TOOLBAR_CUTEFISH_TOOLBAR_PLATE_H_
#define CHROME_BROWSER_UI_VIEWS_TOOLBAR_CUTEFISH_TOOLBAR_PLATE_H_

#include <memory>

namespace views {
class Background;
}

namespace cutefish {

// A background that lays the Cutefish control plate - the same solid glassy disc
// the caption buttons sit on - behind a toolbar button's icon, and lights it as
// the pointer comes over or presses it.
//
// ToolbarButton::UpdateColorsAndInsets() installs it in place of Chromium's own
// button background, which is a flat rounded rectangle that only shows while the
// button is lit.  The caption controls get theirs from ui::NavButtonProvider, a
// hook the toolbar buttons do not have, hence a background of its own here.
std::unique_ptr<views::Background> CreateToolbarPlateBackground();

}  // namespace cutefish

#endif  // CHROME_BROWSER_UI_VIEWS_TOOLBAR_CUTEFISH_TOOLBAR_PLATE_H_
