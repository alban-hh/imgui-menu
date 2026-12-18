#pragma once

#include <shell/options.hpp>

#include "ui/controls.hpp"

namespace shell::pages {

void aimbot(ui::Controls& controls, Options& options);
void esp(ui::Controls& controls, Options& options);
void mods(ui::Controls& controls, Options& options);
void settings(ui::Controls& controls, Options& options, ImVec2& anchor);

}
