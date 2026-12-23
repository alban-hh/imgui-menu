#include <shell/menu.hpp>

#include "menu/layout.hpp"

namespace shell {

using namespace ui;

void Menu::sidebar(Rect area) {
    fill(area, color::surface);
    fill({area.right() - px(1), area.y, px(1), area.h}, color::line);

    bool icons = false;
    for (const auto& page : pages)
        icons |= !page.glyph.empty();

    ImGui::SetCursorScreenPos(area.min());
    if (ImGui::BeginChild("Sidebar", {area.w - px(1), area.h})) {
        ImGui::Dummy({0, px(9)});
        for (const auto& page : pages) {
            const auto pos = ImGui::GetCursorScreenPos();
            const float w = px(config::sidebarWidth - 21);
            ImGui::Dummy({w, px(44)});
            const Rect item{area.right() - px(11) - w, pos.y + px(2), w, px(40)};
            if (hit(item, page.name.c_str()))
                selectPage(page.name);
            const float over = ease(ImGui::IsItemHovered(), 1);
            const float on = ease(page.name == tab);
            fill(item, mix(mix(color::surface, color::header, over), color::selected, on), 5);
            if (on > 0)
                fill({item.x, item.center() - px(9) * on, px(3), px(18) * on}, color::accent, 2);
            const auto ink = mix(mix(color::secondary, color::white, over), color::accent, on);
            if (!page.glyph.empty())
                symbol(page.glyph.c_str(), item.x + px(25), item.center(), 16, ink);
            const float x = item.x + px(icons ? 46 : 16);
            labelClipped(theme.bold, page.name.c_str(), x, item.center(), item.right() - x - px(10), ink);
        }
        ImGui::Dummy({0, px(9)});
    }
    ImGui::EndChild();
}

}
