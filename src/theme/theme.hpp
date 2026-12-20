#pragma once

#include "theme/icons.hpp"

#include <imgui.h>
#include <shell/config.hpp>

namespace shell::ui {

namespace color = config::color;

struct Theme {
    float scale;
    ImFont* body;
    ImFont* bold;
    ImFont* title;
    ImFont* symbols;
};

inline Theme theme;
inline float px(float units) { return units * theme.scale; }

}
