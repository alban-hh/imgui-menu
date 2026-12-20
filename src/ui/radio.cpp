#include "ui/controls.hpp"
#include "ui/flow.hpp"

namespace shell::ui {

void Controls::choices(std::initializer_list<const char*> items, int& index) {
    const int count = static_cast<int>(items.size());
    const auto title = [&](int i) { return items.begin()[i]; };
    const float radius = px(9);
    auto draw = ImGui::GetWindowDrawList();
    ImGui::PushID(&index);
    for (int i = 0; i < count;) {
        auto flow = fitRow(row(38), i, count, title, true);
        for (; i < flow.end; ++i) {
            const auto item = flow.next(i, title(i));
            ImGui::PushID(i);
            if (hit(item, "##choice") && !swiping)
                index = i;
            const bool hover = ImGui::IsItemHovered();
            ImGui::PopID();
            const bool selected = index == i;
            const ImVec2 dot{item.x + px(10), item.center()};
            draw->AddCircleFilled(dot, radius, color::track);
            draw->AddCircle(dot, radius, selected || hover ? color::accent : color::border, 0, px(1.5f));
            if (selected)
                draw->AddCircleFilled(dot, radius - px(3), color::accent);
            labelClipped(theme.body, title(i), item.x + px(28), item.center(), item.w - px(28),
                         selected ? color::accent : color::text);
        }
    }
    ImGui::PopID();
}

}
