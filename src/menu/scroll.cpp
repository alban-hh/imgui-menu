#include <shell/menu.hpp>

#include "theme/theme.hpp"

#include <cmath>

namespace shell {

void Menu::updateScroll() {
    // swipe vetem per touch, mouse perdor rroten
    if (ui::theme.window && ImGui::GetIO().MouseSource == ImGuiMouseSource_Mouse) {
        scrolling = false;
        return;
    }
    if (ImGui::IsMouseClicked(0) || !ImGui::IsMouseDown(0)) {
        startScroll = ImGui::GetScrollY();
        scrollStartedInside = ImGui::IsMouseClicked(0) && ImGui::IsWindowHovered();
        if (!ImGui::IsMouseReleased(0))
            scrolling = false;
    }
    const auto drag = ImGui::GetMouseDragDelta(0, ui::px(5));
    if (scrollStartedInside && ImGui::GetScrollMaxY() > 0 && !draggingSlider &&
        std::abs(drag.y) > std::abs(drag.x))
        scrolling = true;
    if (scrolling && ImGui::IsMouseDown(0))
        ImGui::SetScrollY(startScroll - drag.y);
}

}
