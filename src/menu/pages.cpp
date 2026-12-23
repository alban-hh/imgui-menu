#include <shell/menu.hpp>

#include "theme/theme.hpp"

#include <utility>

namespace shell {

Menu::Page* Menu::findPage(const std::string& name) {
    for (auto& entry : pages)
        if (entry.name == name)
            return &entry;
    return nullptr;
}

bool Menu::addPage(std::string name, PageDraw draw, std::string glyph) {
    if (name.empty() || !draw || findPage(name))
        return false;
    if (pages.empty())
        tab = name;
    pages.push_back({std::move(name), std::move(draw), std::move(glyph)});
    return true;
}

bool Menu::selectPage(const std::string& name) {
    if (!findPage(name))
        return false;
    revealedTab.clear();
    if (name != tab) {
        tab = name;
        contentHeight = 0;
        scrolling = scrollStartedInside = draggingSlider = false;
    }
    return true;
}

void Menu::resetDefaults() {
    options = {};
    previousTravel = -1;
    anchor = {0.5f, 0.5f};
}

void Menu::page(float spacing) {
    if (auto* current = findPage(tab)) {
        // rreshti i pare bie ne nje vije me tabin e pare te sidebarit
        if (const float top = ui::px(ui::theme.sidebar ? 10 : 0, 6); top > 0)
            ImGui::Dummy({0, top});
        ui::Controls controls(scrolling, spacing);
        current->draw(controls, *this);
        draggingSlider = controls.isDraggingSlider();
    } else {
        ImGui::TextDisabled("No pages enabled");
    }
    ImGui::Dummy({0, ui::px(8, 14)});
}

}
