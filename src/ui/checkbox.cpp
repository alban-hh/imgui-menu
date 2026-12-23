#include "ui/controls.hpp"
#include "ui/flow.hpp"

namespace shell::ui {

namespace {

float press(const char* title, Rect r, bool& value, bool swiping, bool& hover) {
    ImGui::PushID(&value);
    if (hit(r, title) && !swiping)
        value = !value;
    hover = ImGui::IsItemHovered();
    const float on = ease(value);
    ImGui::PopID();
    return on;
}

void checkbox(Rect r, const char* title, bool& value, bool swiping, ImFont* font) {
    bool hover;
    const float on = press(title, r, value, swiping, hover);
    Rect box{r.x, r.center() - px(10), px(20), px(20)};
    fill(box, mix(color::track, hover ? color::hover : color::accent, on), 3);
    ImGui::GetWindowDrawList()->AddRect(box.min(), box.max(), ImGui::GetColorU32(hover ? color::accent : color::border, 1 - on),
                                        px(3), 0, px(1));
    symbol(icon::check, box.x + px(10), r.center(), 14, ImGui::GetColorU32(color::panel, on));
    labelClipped(font, title, r.x + px(28), r.center(), r.w - px(28), color::text);
}

void toggleSwitch(Rect r, const char* title, bool& value, bool swiping) {
    bool hover;
    const float on = press(title, r, value, swiping, hover);
    const Rect track{r.right() - px(40), r.center() - px(11), px(40), px(22)};
    auto draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(track.min(), track.max(), mix(color::track, hover ? color::hover : color::accent, on), px(11));
    draw->AddRect(track.min(), track.max(), ImGui::GetColorU32(hover ? color::accent : color::border, 1 - on), px(11), 0, px(1));
    draw->AddCircleFilled({track.x + px(11) + px(18) * on, r.center()}, px(7), mix(color::secondary, color::panel, on));
    labelClipped(theme.bold, title, r.x, r.center(), r.w - px(56), color::text);
}

void divider(Rect r) {
    fill({r.x, r.y + r.h - px(1), r.w, px(1)}, color::line);
}

}

void Controls::toggle(const char* title, bool& value) {
    const auto r = row(42);
    if (theme.window)
        toggleSwitch(r, title, value, swiping);
    else
        checkbox(r, title, value, swiping, theme.bold);
    divider(r);
}

void Controls::checks(std::initializer_list<std::pair<const char*, bool*>> items) {
    const int count = static_cast<int>(items.size());
    const auto title = [&](int i) { return items.begin()[i].first; };
    for (int i = 0; i < count;) {
        const auto line = row(38);
        auto flow = fitRow(line, i, count, title, theme.window);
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
