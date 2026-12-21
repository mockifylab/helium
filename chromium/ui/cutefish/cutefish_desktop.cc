// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "ui/cutefish/cutefish_desktop.h"

#include <array>
#include <memory>
#include <optional>
#include <string>

#include "base/environment.h"
#include "base/strings/cstring_view.h"
#include "base/strings/string_util.h"

namespace cutefish {

bool IsCutefishDesktop() {
  static const bool is_cutefish = []() {
    std::unique_ptr<base::Environment> env = base::Environment::Create();

    // The desktop names itself in these, the same variables
    // base::nix::GetDesktopEnvironment() reads.  There is no
    // DESKTOP_ENVIRONMENT_CUTEFISH in base/nix/xdg_util.h, so the name is
    // matched here instead.
    for (base::cstring_view variable : std::array<base::cstring_view, 3>{
             "XDG_CURRENT_DESKTOP", "DESKTOP_SESSION", "XDG_SESSION_DESKTOP"}) {
      std::optional<std::string> value = env->GetVar(variable);
      if (value && base::ToLowerASCII(*value).find("cutefish") !=
                       std::string::npos) {
        return true;
      }
    }
    return false;
  }();
  return is_cutefish;
}

}  // namespace cutefish
