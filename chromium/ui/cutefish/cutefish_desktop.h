// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef UI_CUTEFISH_CUTEFISH_DESKTOP_H_
#define UI_CUTEFISH_CUTEFISH_DESKTOP_H_

namespace cutefish {

// True when this session is Cutefish Desktop, worked out from the environment
// variables the desktop sets.  Cached; the answer cannot change while the
// process runs.
//
// This lives in its own header and its own gn target (//ui/cutefish:desktop),
// which depends on //base alone.  //chrome/common reads it to pick the profile
// directory and cannot afford the rest of //ui/cutefish, which brings D-Bus and
// the whole of //ui/linux with it.
bool IsCutefishDesktop();

}  // namespace cutefish

#endif  // UI_CUTEFISH_CUTEFISH_DESKTOP_H_
