#pragma once

#include <imgui.h>

namespace shell::ui {

namespace color {
constexpr auto panel = IM_COL32(13, 19, 30, 255);
constexpr auto surface = IM_COL32(22, 31, 46, 255);
constexpr auto line = IM_COL32(39, 51, 71, 255);
constexpr auto border = IM_COL32(55, 72, 99, 255);
constexpr auto track = IM_COL32(45, 58, 78, 255);
constexpr auto blue = IM_COL32(40, 124, 255, 255);
constexpr auto header = IM_COL32(24, 99, 232, 255);
constexpr auto accent = IM_COL32(99, 170, 255, 255);
constexpr auto tint = IM_COL32(25, 47, 80, 255);
constexpr auto selected = IM_COL32(22, 40, 68, 255);
constexpr auto text = IM_COL32(238, 243, 252, 255);
constexpr auto secondary = IM_COL32(175, 190, 213, 255);
constexpr auto white = IM_COL32_WHITE;
}

namespace icon {
constexpr auto gamepad = u8"\uf11b";
constexpr auto minus = u8"\uf068";
constexpr auto close = u8"\uf00d";
constexpr auto plus = u8"\uf067";
constexpr auto eye = u8"\uf06e";
constexpr auto aim = u8"\uf05b";
constexpr auto mods = u8"\uf5fd";
constexpr auto gear = u8"\uf013";
constexpr auto sliders = u8"\uf1de";
constexpr auto down = u8"\uf078";
constexpr auto up = u8"\uf077";
constexpr auto check = u8"\uf00c";
constexpr auto reset = u8"\uf2ea";
}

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
