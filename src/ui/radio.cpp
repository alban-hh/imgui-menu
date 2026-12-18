#include "ui/controls.hpp"

namespace shell::ui {

void Controls::choices(std::initializer_list<const char*> items, int& index) {
    const auto r = row(38);
    const bool narrow = r.w / items.size() < px(83);
    const float extra = narrow ? px(16) : 0;
    const float cell = (r.w - extra) / items.size();
    int i = 0;
    for (auto title : items) {
        Rect item{r.x + cell * i, r.y, cell, r.h};
        if (i + 1 == int(items.size()))
            item.w += extra;
        if (hit(item, title) && !swiping)
            index = i;
        const bool selected = index == i++;
        const bool hover = ImGui::IsItemHovered();
        const float radius = px(narrow ? 7 : 9);
        const ImVec2 dot{item.x + px(10), item.center()};
        auto draw = ImGui::GetWindowDrawList();
        draw->AddCircleFilled(dot, radius, color::track);
        draw->AddCircle(dot, radius, selected || hover ? color::accent : color::border, 0, px(1.5f));
        if (selected)
            draw->AddCircleFilled(dot, radius - px(3), color::accent);
        label(theme.body, title, dot.x + radius + px(narrow ? 4 : 9), r.center(),
              selected ? color::accent : color::text);
    }
}

}
