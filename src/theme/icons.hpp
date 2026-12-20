#pragma once

#include <imgui.h>

namespace shell::ui::icon {

constexpr auto gamepad = u8"\uf11b";
constexpr auto user = u8"\uf007";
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

inline constexpr ImWchar glyphRanges[] = {
    0xf007, 0xf007, 0xf00c, 0xf00d, 0xf013, 0xf013, 0xf023, 0xf023, 0xf054, 0xf054,
    0xf05b, 0xf05b, 0xf06e, 0xf06e, 0xf070, 0xf070, 0xf078, 0xf078, 0xf11b, 0xf11b,
    0xf2ea, 0xf2ea, 0xf5fd, 0xf5fd, 0
};

}
