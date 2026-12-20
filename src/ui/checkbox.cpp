#include "ui/controls.hpp"
#include "ui/flow.hpp"

namespace shell::ui {

namespace {

void checkbox(Rect r, const char* title, bool& value, bool swiping, ImFont* font) {
    ImGui::PushID(&value);
    if (hit(r, title) && !swiping)
        value = !value;
    const bool hover = ImGui::IsItemHovered();
    ImGui::PopID();
    Rect box{r.x, r.center() - px(10), px(20), px(20)};
    fill(box, value ? (hover ? color::hover : color::accent) : color::track, 3);
    if (value)
        symbol(icon::check, box.x + px(10), r.center(), 14, color::panel);
    else
        ImGui::GetWindowDrawList()->AddRect(box.min(), box.max(), hover ? color::accent : color::border, px(3), 0, px(1));
    labelClipped(font, title, r.x + px(28), r.center(), r.w - px(28), color::text);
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
    const int count = static_cast<int>(items.size());
    const auto title = [&](int i) { return items.begin()[i].first; };
    for (int i = 0; i < count;) {
        const auto line = row(38);
        auto flow = fitRow(line, i, count, title);
        for (; i < flow.end; ++i) {
            const auto& [text, value] = items.begin()[i];
            ImGui::PushID(i);
            checkbox(flow.next(i, text), text, *value, swiping, theme.body);
            ImGui::PopID();
        }
        if (i == count)
            divider(line);
    }
}

}
