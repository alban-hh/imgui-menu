#include "ui/controls.hpp"

#include <algorithm>

namespace shell::ui {

bool Controls::button(const char* title, const char* glyph) {
    const auto r = row(44);
    bool pressed = hit(r, title);
    const float height = px(34, 38);
    fill({r.x, r.center() - height / 2, r.w, height}, ImGui::IsItemHovered() ? color::hover : color::accent, 3);
    const float extra = glyph ? px(22) : 0.f;
    const float available = r.w - px(24) - extra;
    const float x = r.x + (r.w - std::min(width(theme.bold, title), available) - extra) / 2;
    if (glyph)
        symbol(glyph, x + px(7), r.center(), 15, color::panel);
    labelClipped(theme.bold, title, x + extra, r.center(), available, color::panel);
    return pressed && !swiping;
}

}
