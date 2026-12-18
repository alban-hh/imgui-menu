#include "ui/controls.hpp"

#include <algorithm>

namespace shell::ui {

namespace {

void checkbox(Rect r, const char* title, bool& value, bool swiping, ImFont* font) {
    if (hit(r, title) && !swiping)
        value = !value;
    const bool hover = ImGui::IsItemHovered();
    Rect box{r.x, r.center() - px(10), px(20), px(20)};
    fill(box, value ? (hover ? color::hover : color::accent) : color::track, 3);
    if (value)
        symbol(icon::check, box.x + px(10), r.center(), 14, color::panel);
    else
        ImGui::GetWindowDrawList()->AddRect(box.min(), box.max(), hover ? color::accent : color::border, px(3), 0, px(1));
    label(font, title, r.x + px(28), r.center(), color::text);
}

void divider(Rect r) {
    fill({r.x, r.y + r.h - px(1), r.w, px(1)}, color::line);
}

}

void Controls::toggle(const char* title, bool& value) {
    const auto r = row(42);
    checkbox(r, title, value, swiping, theme.bold);
    divider(r);
}

void Controls::checks(std::initializer_list<std::pair<const char*, bool*>> items) {
    float total = 0;
    for (const auto& item : items)
        total += px(28) + width(theme.body, item.first);

    const float available = ImGui::GetContentRegionAvail().x - 2 * inset;
    const float gap = (available - total) / std::max(1, int(items.size()) - 1);
    const bool stack = gap < px(6) || (items.size() == 3 && ImGui::GetWindowWidth() < px(370));
    Rect r = stack ? Rect{} : row(38);
    const Rect line = r;
    for (const auto& [title, value] : items) {
        if (stack)
            r = row(38);
        else
            r.w = px(28) + width(theme.body, title);
        checkbox(r, title, *value, swiping, theme.body);
        r.x += r.w + gap;
    }
    if (!stack)
        divider(line);
}

}
