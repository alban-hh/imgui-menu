#include "ui/controls.hpp"

#include <algorithm>

namespace shell::ui {

bool Controls::section(const char* title) {
    const auto r = row(38);
    auto storage = ImGui::GetStateStorage();
    const auto id = ImGui::GetID(title);
    bool expanded = storage->GetBool(id, true);
    if (hit(r, title) && !swiping) {
        expanded = !expanded;
        storage->SetBool(id, expanded);
    }
    const float height = std::min(px(30, 34), r.h - px(4));
    fill({r.x, r.center() - height / 2, r.w, height}, ImGui::IsItemHovered() ? color::tint : color::selected, 3);
    symbol(expanded ? icon::down : icon::right, r.x + px(15), r.center(), 13, color::accent);
    labelClipped(theme.bold, title, r.x + px(31), r.center(), r.w - px(43), color::accent);
    return expanded;
}

}
