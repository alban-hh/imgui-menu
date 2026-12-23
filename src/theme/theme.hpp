#pragma once

#include "theme/icons.hpp"

#include <imgui.h>
#include <shell/config.hpp>

namespace shell::ui {

namespace color = config::color;

struct Theme {
    float scale;
    bool desktop;
    bool window;
    bool spacious;
    bool sidebar;
    ImFont* body;
    ImFont* bold;
    ImFont* title;
    ImFont* symbols;
};

inline Theme theme;
inline float px(float units) { return units * theme.scale; }
inline float px(float mobile, float desktop) { return px(theme.spacious ? desktop : mobile); }

}
