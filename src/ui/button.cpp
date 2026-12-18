#include "ui/controls.hpp"

namespace shell::ui {

bool Controls::button(const char* title, const char* glyph) {
    const auto r = row(44);
    bool pressed = hit(r, title);
    fill({r.x, r.center() - px(17), r.w, px(34)}, ImGui::IsItemHovered() ? color::hover : color::accent, 3);
    const float extra = glyph ? px(22) : 0.f;
    const float x = r.x + (r.w - width(theme.bold, title) - extra) / 2;
    if (glyph)
        symbol(glyph, x + px(7), r.center(), 15, color::panel);
    label(theme.bold, title, x + extra, r.center(), color::panel);
    return pressed && !swiping;
}

}
