#include "ui/controls.hpp"

#include <cmath>

namespace shell::ui {

Controls::Controls(bool swiping, float spacing) : swiping(swiping), spacing(spacing), inset(px(12, 18)) {}

Rect Controls::row(float height) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const float h = std::floor(px(height, height + config::desktopRowPadding) * spacing);
    ImGui::Dummy({w, h});
    return {pos.x + inset, pos.y, w - 2 * inset, h};
}

}
