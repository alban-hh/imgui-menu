#include <shell/menu.hpp>

#include "theme/theme.hpp"

#include <cmath>

namespace shell {

void Menu::updateScroll() {
    if (ImGui::IsMouseClicked(0) || !ImGui::IsMouseDown(0)) {
        startScroll = ImGui::GetScrollY();
        scrollStartedInside = ImGui::IsMouseClicked(0) && ImGui::IsWindowHovered();
        if (!ImGui::IsMouseReleased(0))
            scrolling = false;
    }
    const auto drag = ImGui::GetMouseDragDelta(0, ui::px(5));
    if (scrollStartedInside && ImGui::GetScrollMaxY() > 0 && !draggingSlider &&
        ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) &&
        std::abs(drag.y) > std::abs(drag.x))
        scrolling = true;
    if (scrolling && ImGui::IsMouseDown(0))
        ImGui::SetScrollY(startScroll - drag.y);
}

}
