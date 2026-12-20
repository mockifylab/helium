// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_COLOR_CUTEFISH_CHROME_COLOR_MIXER_H_
#define CHROME_BROWSER_UI_COLOR_CUTEFISH_CHROME_COLOR_MIXER_H_

#include "ui/color/color_id.h"
#include "ui/color/color_provider.h"
#include "ui/color/color_provider_key.h"

namespace cutefish {

// Maps the Cutefish palette onto Chromium's colour ids.
//
// Registered after AddHeliumChromeColorMixer() and before
// AddNativeChromeColorMixer(), so that:
//   - Helium's privacy and layout decisions stay in place, and
//   - Chromium's native mixer still has the last word for high contrast and for
//     a custom theme the user picked, which must not be overridden.
//
// The appearance reaches the mixer through `key`, which is what makes
// Chromium's colour cache correct on its own; the only thing read from outside
// is whether this session is Cutefish at all, so that the mixer does nothing
// anywhere else.
void AddCutefishChromeColorMixer(ui::ColorProvider* provider,
                                 const ui::ColorProviderKey& key);

}  // namespace cutefish

#endif  // CHROME_BROWSER_UI_COLOR_CUTEFISH_CHROME_COLOR_MIXER_H_
