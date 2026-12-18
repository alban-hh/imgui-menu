#include <shell/menu.hpp>

#include "menu/layout.hpp"
#include "pages/pages.hpp"

namespace shell {

using namespace ui;

void Menu::tabs() {
    struct Entry { Tab page; const char* name; const char* glyph; };
    static constexpr Entry entries[] = {
        {Tab::ESP, "ESP", icon::eye},
        {Tab::Aimbot, "Aimbot", icon::aim},
        {Tab::Mods, "Mods", icon::mods},
        {Tab::Settings, "Settings", icon::gear}
    };

    const auto pos = ImGui::GetWindowPos();
    const float w = ImGui::GetWindowWidth();
    Rect r{pos.x, pos.y + px(headerHeight), w / 4, px(tabHeight)};
    fill({r.x, r.y, w, r.h}, color::surface);
    fill({r.x, r.y + r.h - px(1), w, px(1)}, color::line);
    const bool showIcons = options.tabIcons && w >= px(404);
    for (const auto& entry : entries) {
        if (hit(r, entry.name))
            tab = entry.page;
        const bool selected = tab == entry.page;
        const auto ink = selected ? color::accent : ImGui::IsItemHovered() ? color::white : color::secondary;
        if (selected) {
            fill(r, color::selected);
            fill({r.x, r.y + r.h - px(2), r.w, px(2)}, color::accent);
        }
        const float extra = showIcons ? px(25) : 0;
        const float x = r.x + (r.w - width(theme.bold, entry.name) - extra) / 2;
        if (showIcons)
            symbol(entry.glyph, x + px(8), r.center(), 15, ink);
        label(theme.bold, entry.name, x + extra, r.center(), ink);
        r.x += r.w;
    }
}

void Menu::page(float spacing) {
    ui::Controls controls(scrolling, spacing);
    switch (tab) {
    case Tab::Aimbot:
        pages::aimbot(controls, options);
        break;
    case Tab::ESP:
        pages::esp(controls, options);
        break;
    case Tab::Mods:
        pages::mods(controls, options);
        break;
    case Tab::Settings:
        pages::settings(controls, options, anchor);
        break;
    }
    draggingSlider = controls.sliderActive;
    ImGui::Dummy({0, ui::px(8)});
}

}
