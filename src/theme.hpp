#pragma once

#include <imgui.h>

namespace shell::ui {

namespace color {
constexpr auto panel = IM_COL32(29, 30, 33, 255);
constexpr auto surface = IM_COL32(39, 40, 44, 255);
constexpr auto header = IM_COL32(48, 50, 55, 255);
constexpr auto line = IM_COL32(58, 60, 65, 255);
constexpr auto border = IM_COL32(77, 80, 86, 255);
constexpr auto track = IM_COL32(50, 52, 57, 255);
constexpr auto accent = IM_COL32(138, 211, 255, 255);
constexpr auto hover = IM_COL32(181, 228, 255, 255);
constexpr auto tint = IM_COL32(57, 83, 100, 255);
constexpr auto selected = IM_COL32(40, 52, 60, 255);
constexpr auto text = IM_COL32(237, 239, 243, 255);
constexpr auto secondary = IM_COL32(181, 185, 193, 255);
constexpr auto white = IM_COL32_WHITE;
}

namespace icon {
constexpr auto gamepad = u8"\uf11b";
constexpr auto close = u8"\uf00d";
constexpr auto right = u8"\uf054";
constexpr auto eye = u8"\uf06e";
constexpr auto eyeSlash = u8"\uf070";
constexpr auto lock = u8"\uf023";
constexpr auto aim = u8"\uf05b";
constexpr auto mods = u8"\uf5fd";
constexpr auto gear = u8"\uf013";
constexpr auto down = u8"\uf078";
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
