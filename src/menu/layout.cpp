#include "menu/layout.hpp"

#include <algorithm>
#include <cmath>

namespace shell::ui {

std::optional<Layout> layout(ImVec2 topLeftInset, ImVec2 bottomRightInset, ImVec2 anchor,
                             float contentHeight, bool showLogin, bool minimized, bool open) {
    const auto& io = ImGui::GetIO();
    const float gap = px(8);
    const float w = io.DisplaySize.x - topLeftInset.x - bottomRightInset.x - 2 * gap;
    const float h = io.DisplaySize.y - topLeftInset.y - bottomRightInset.y - 2 * gap;
    if (w < px(240) || h < px(156))
        return std::nullopt;

    const float panelWidth = std::min(w, px(showLogin ? 396 : 468));
    const float top = px(headerHeight + (showLogin ? 0 : tabHeight));
    const float menuHeight = panelWidth < px(370) ? px(472) : px(396);
    const float idealHeight = showLogin ? px(304) : menuHeight;
    const float panelHeight = std::min(h, idealHeight);
    const float spacing = std::clamp((panelHeight - top - px(12)) / (idealHeight - top - px(12)), 0.81f, 1.f);
    const ImVec2 travel(w - panelWidth, h - panelHeight);
    const float x = std::round(topLeftInset.x + gap + travel.x * anchor.x);
    const float y = std::round(topLeftInset.y + gap + travel.y * anchor.y);
    const bool shrink = !showLogin && contentHeight > 0 && top + contentHeight + px(8) < panelHeight;
    const float height = shrink ? top + contentHeight : panelHeight;
    Rect bounds{x, y, panelWidth, minimized ? px(headerHeight) : height};
    if (!open)
        bounds = {x, y, px(48), px(48)};

    return Layout{bounds, travel, top, spacing};
}

}
