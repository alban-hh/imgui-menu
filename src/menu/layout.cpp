#include "menu/layout.hpp"

#include <algorithm>
#include <cmath>

namespace shell::ui {

std::optional<Layout> layout(ImVec2 topLeftInset, ImVec2 bottomRightInset, ImVec2 anchor,
                             float contentHeight, bool showLogin, bool minimized, bool open) {
    const auto& io = ImGui::GetIO();
    const float gap = theme.window ? 0 : px(8);
    const float w = io.DisplaySize.x - topLeftInset.x - bottomRightInset.x - 2 * gap;
    const float h = io.DisplaySize.y - topLeftInset.y - bottomRightInset.y - 2 * gap;
    if (w < px(240) || h < px(156))
        return std::nullopt;
    if (theme.window)
        return Layout{{topLeftInset.x, topLeftInset.y, w, h}, {}, 0, 1};

    const float panelWidth = std::min(w, showLogin ? px(396, 456) : px(468, config::desktopWidth));
    const float top = headerHeight() + (showLogin ? 0 : tabHeight());
    const float idealHeight = showLogin ? px(304, 352) : px(396, 488);
    const float preferred = !showLogin && contentHeight > 0 ? top + contentHeight : idealHeight;
    const float panelHeight = std::min({h, preferred, px(520)});
    const float spacing = std::clamp((h - top - px(12)) / (idealHeight - top - px(12)), 0.81f, 1.f);
    const ImVec2 travel(w - panelWidth, h - panelHeight);
    const float x = std::round(topLeftInset.x + gap + travel.x * anchor.x);
    const float y = std::round(topLeftInset.y + gap + travel.y * anchor.y);
    Rect bounds{x, y, panelWidth, minimized ? headerHeight() : panelHeight};
    if (!open)
        bounds = {x, y, px(48), px(48)};

    return Layout{bounds, travel, top, spacing};
}

}
