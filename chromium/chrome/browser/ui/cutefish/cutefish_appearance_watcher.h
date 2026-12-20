// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_APPEARANCE_WATCHER_H_
#define CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_APPEARANCE_WATCHER_H_

namespace cutefish {

// Starts following the desktop's appearance settings, and keeps
// CutefishAppearance in step with them.
//
// Talks to the same service the Cutefish toolkit itself uses:
//   bus       : session
//   service   : org.cutefish.Services
//   path      : /org/cutefish/Services/Appearance
//   interface : org.cutefish.Services.Appearance
// (cutefish-toolkit/src/ui/appearance.cpp: kService, kPath, kInterface).
//
// Reads isDarkMode, accentColor, continuousCorners and coloredWindowControls,
// then follows PropertiesChanged.  Where cutefish-services is not running - a
// plain X11 session, another desktop, tests - nothing arrives and the browser
// keeps the appearance it already had, so this never becomes a hard dependency.
//
// Call on the UI thread once the main message loop exists.
void StartCutefishAppearanceWatcher();

}  // namespace cutefish

#endif  // CHROME_BROWSER_UI_CUTEFISH_CUTEFISH_APPEARANCE_WATCHER_H_
