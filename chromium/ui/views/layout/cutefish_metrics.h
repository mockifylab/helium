// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_VIEWS_LAYOUT_CUTEFISH_METRICS_H_
#define UI_VIEWS_LAYOUT_CUTEFISH_METRICS_H_

#include <optional>

namespace views {

// Returns the corner radius the Cutefish toolkit uses for a ShapeContextToken,
// or nothing where the toolkit has no opinion.  Reads the token as an int the
// same way GetHeliumCornerRadius() does, because ShapeContextToken is an
// extensible enum whose values chrome/browser/ui/views adds to.
//
// Returns nothing at all off the Cutefish desktop, so that Chromium's own
// shaping stands there.
std::optional<int> GetCutefishCornerRadius(int token);

// The same for the ShapeSysTokens ramp, which is what Chrome's own shape tokens
// (the omnibox popup, the side panel, the app menu, the find bar) end up using.
std::optional<int> GetCutefishSysCornerRadius(int token);

}  // namespace views

#endif  // UI_VIEWS_LAYOUT_CUTEFISH_METRICS_H_
