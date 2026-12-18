#pragma once

#include "ui/draw.hpp"

#include <optional>

namespace shell::ui {

inline constexpr float headerHeight = 44;
inline constexpr float tabHeight = 40;
inline constexpr float rounding = 6;

struct Layout {
    Rect bounds;
    ImVec2 travel;
    float top;
    float spacing;
};

std::optional<Layout> layout(ImVec2 topLeftInset, ImVec2 bottomRightInset, ImVec2 anchor,
                             float contentHeight, bool showLogin, bool minimized, bool open);

}
