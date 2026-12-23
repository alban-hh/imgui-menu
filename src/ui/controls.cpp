#include "ui/controls.hpp"

#include <cmath>

namespace shell::ui {

Controls::Controls(bool swiping, float spacing)
    : swiping(swiping), spacing(spacing), inset(theme.sidebar ? px(28) : px(12, 18)) {}

float Controls::span() const {
    const float w = ImGui::GetContentRegionAvail().x - 2 * inset;
    return theme.window ? std::min(w, px(config::contentWidth)) : w;
}

Rect Controls::row(float height) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float available = ImGui::GetContentRegionAvail().x;
    const float h = std::floor(px(height, height + config::desktopRowPadding) * spacing);
    ImGui::Dummy({available, h});
    // pa sidebar rreshtat rrine ne mes te dritares se gjere
    const float w = span();
    const bool centered = theme.window && !theme.sidebar;
    return {pos.x + (centered ? std::floor((available - w) / 2) : inset), pos.y, w, h};
}

}
