#pragma once

#include "ui/draw.hpp"

#include <optional>

namespace shell::ui {

inline float headerHeight() { return px(44, 52); }
inline float tabHeight() { return px(40, 48); }
inline constexpr float rounding = 6;

struct Layout {
    Rect bounds;
    ImVec2 travel;
    float top;
    float spacing;
};

std::optional<Layout> layout(ImVec2 topLeftInset, ImVec2 bottomRightInset, ImVec2 anchor,
                             float contentHeight, bool showLogin, bool minimized, bool open);

float brandWidth(bool showGame);
void brand(float x, float y, float end, bool showGame);

}
