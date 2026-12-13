#include "widgets.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace shell::ui {

float width(ImFont* font, const char* text) {
    return font->CalcTextSizeA(font->FontSize, FLT_MAX, 0, text).x;
}

void label(ImFont* font, const char* text, float x, float centerY, ImU32 color) {
    ImVec2 pos(std::round(x), std::round(centerY - font->FontSize / 2));
    ImGui::GetWindowDrawList()->AddText(font, font->FontSize, pos, color, text);
}

void symbol(const char* icon, float x, float centerY, float size, ImU32 color) {
    auto font = theme.symbols;
    const auto extents = font->CalcTextSizeA(px(size), FLT_MAX, 0, icon);
    ImVec2 pos(std::round(x - extents.x / 2), std::round(centerY - extents.y / 2));
    ImGui::GetWindowDrawList()->AddText(font, px(size), pos, color, icon);
}

void fill(Rect rect, ImU32 color, float radius, ImDrawFlags corners) {
    ImGui::GetWindowDrawList()->AddRectFilled(rect.min(), rect.max(), color, px(radius), corners);
}

bool hit(Rect rect, const char* id) {
    const auto cursor = ImGui::GetCursorScreenPos();
    ImGui::SetCursorScreenPos(rect.min());
    bool pressed = ImGui::InvisibleButton(id, {rect.w, rect.h});
    if (ImGui::IsItemHovered())
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
    ImGui::SetCursorScreenPos(cursor);
    return pressed;
}

Controls::Controls(bool swiping)
    : swiping(swiping), inset(ImGui::GetWindowWidth() < px(380) ? px(12) : px(18)) {}

Rect Controls::row(float height) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    ImGui::Dummy({w, px(height)});
    return {pos.x + inset, pos.y, w - 2 * inset, px(height)};
}

void Controls::toggle(const char* title, bool& value) {
    const auto r = row(52);
    if (hit(r, title) && !swiping)
        value = !value;
    label(theme.bold, title, r.x, r.center(), color::text);

    const Rect track{r.right() - px(42), r.center() - px(12), px(42), px(24)};
    const auto activeColor = ImGui::IsItemHovered() ? color::accent : color::blue;
    fill(track, value ? activeColor : color::track, 12);
    const float knob = value ? track.right() - px(12) : track.x + px(12);
    ImGui::GetWindowDrawList()->AddCircleFilled({knob, track.center()}, px(9), color::white);
    fill({r.x, r.y + r.h - px(1), r.w, px(1)}, color::line);
}

void Controls::checks(std::initializer_list<std::pair<const char*, bool*>> items) {
    float total = 0;
    for (const auto& item : items)
        total += px(27) + width(theme.body, item.first);

    const float available = ImGui::GetContentRegionAvail().x - 2 * inset;
    const bool stack = total + px(16) > available;
    const float gap = (available - total) / std::max(1, int(items.size()) - 1);
    Rect r = stack ? Rect{} : row(44);
    for (const auto& [title, value] : items) {
        if (stack)
            r = row(44);
        else
            r.w = px(27) + width(theme.body, title);

        if (hit(r, title) && !swiping)
            *value = !*value;
        Rect box{r.x, r.center() - px(9.5f), px(19), px(19)};
        fill(box, *value ? color::blue : color::surface, 5);
        if (*value) {
            symbol(icon::check, box.x + px(9.5f), r.center(), 13, color::white);
        } else {
            const auto stroke = ImGui::IsItemHovered() ? color::accent : color::border;
            ImGui::GetWindowDrawList()->AddRect(box.min(), box.max(), stroke, px(5), 0, px(1.5f));
        }
        label(theme.body, title, r.x + px(27), r.center(), color::text);
        r.x += r.w + gap;
    }
}

void Controls::choices(std::initializer_list<const char*> items, int& index) {
    auto r = row(54);
    const float count = float(items.size());
    r.w = (r.w - (count - 1) * px(6)) / count;
    int i = 0;
    for (auto title : items) {
        if (hit(r, title) && !swiping)
            index = i;
        const bool selected = index == i++;
        const bool hover = ImGui::IsItemHovered();
        Rect box{r.x, r.center() - px(18), r.w, px(36)};
        fill(box, selected ? color::tint : color::surface, 8);
        const auto edge = selected ? color::blue : (hover ? color::border : color::line);
        auto draw = ImGui::GetWindowDrawList();
        draw->AddRect(box.min(), box.max(), edge, px(8), 0, px(1));
        auto font = selected ? theme.bold : theme.body;
        float x = r.x + (r.w - width(font, title)) / 2;
        if (r.w >= px(88)) {
            const ImVec2 dot{x - px(4), r.center()};
            draw->AddCircle(dot, px(6.5f), selected ? color::accent : color::border, 0, px(1.5f));
            if (selected)
                draw->AddCircleFilled(dot, px(3.5f), color::accent);
            x += px(10);
        }
        label(font, title, x, r.center(), selected ? color::accent : color::secondary);
        r.x += r.w + px(6);
    }
}

bool Controls::section(const char* title) {
    Rect r = row(52);
    auto storage = ImGui::GetStateStorage();
    const auto id = ImGui::GetID(title);
    bool expanded = storage->GetBool(id, true);
    if (hit(r, title) && !swiping) {
        expanded = !expanded;
        storage->SetBool(id, expanded);
    }
    fill({r.x, r.center() - px(18), r.w, px(36)}, ImGui::IsItemHovered() ? color::tint : color::selected, 7);
    symbol(icon::sliders, r.x + px(20), r.center(), 15, color::accent);
    label(theme.bold, title, r.x + px(38), r.center(), color::text);
    symbol(expanded ? icon::up : icon::down, r.right() - px(20), r.center(), 14, color::accent);
    return expanded;
}

void Controls::slider(const char* title, float& value, float low, float high, float step, const char* format) {
    const Rect r = row(44);
    const float start = r.x + std::max(width(theme.body, title) + px(16), std::min(px(133), r.w * 0.33f));
    const float end = std::max(start + 1, r.right() - px(84));
    bool tapped = hit({start - px(9), r.y, end - start + px(18), r.h}, title);
    const bool dragging = ImGui::IsItemActive() && ImGui::IsMouseDragging(0, px(4));
    // mos e leviz sliderin kur ben scroll
    if (!swiping && (tapped || dragging)) {
        sliderActive |= dragging;
        float t = std::clamp((ImGui::GetMousePos().x - start) / (end - start), 0.f, 1.f);
        value = std::clamp(low + std::round(t * (high - low) / step) * step, low, high);
    }

    label(theme.body, title, r.x, r.center(), color::text);
    const float x = start + (value - low) / (high - low) * (end - start);
    fill({start, r.center() - px(2.5f), end - start, px(5)}, color::track, 3);
    fill({start, r.center() - px(2.5f), x - start, px(5)}, color::blue, 3);
    auto draw = ImGui::GetWindowDrawList();
    if (ImGui::IsItemHovered() || dragging)
        draw->AddCircleFilled({x, r.center()}, px(12), IM_COL32(45, 132, 255, 60));
    draw->AddCircleFilled({x, r.center()}, px(7.5f), color::blue);
    draw->AddCircleFilled({x, r.center()}, px(4.5f), color::white);

    char text[32];
    std::snprintf(text, sizeof text, format, value);
    fill({r.right() - px(64), r.center() - px(14), px(64), px(28)}, color::surface, 6);
    label(theme.bold, text, r.right() - px(32) - width(theme.bold, text) / 2, r.center(), color::accent);
}

void Controls::dropdown(const char* title, std::initializer_list<const char*> items, int& index) {
    const auto r = row(52);
    const float size = std::min(r.w * 0.55f, px(185));
    const Rect box{r.right() - size, r.center() - px(18), size, px(36)};
    label(theme.body, title, r.x, r.center(), color::text);
    if (hit(r, title) && !swiping)
        ImGui::OpenPopup(title);
    fill(box, ImGui::IsItemHovered() ? color::tint : color::surface, 7);
    label(theme.bold, items.begin()[index], box.x + px(12), r.center(), color::accent);
    symbol(icon::down, r.right() - px(18), r.center(), 13, color::secondary);
    const float height = px(44) * items.size() + px(8);
    float y = box.y + box.h + px(4);
    if (y + height > ImGui::GetIO().DisplaySize.y - px(8))
        y = std::max(px(8), box.y - height - px(4));
    ImGui::SetNextWindowSize({size, height});
    ImGui::SetNextWindowPos({box.x, y});
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, px(8));
    ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, {0, 0.5f});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {px(12), px(4)});
    ImGui::PushStyleColor(ImGuiCol_PopupBg, color::surface);
    ImGui::PushStyleColor(ImGuiCol_Border, color::border);
    ImGui::PushStyleColor(ImGuiCol_Header, color::tint);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, color::header);
    if (ImGui::BeginPopup(title, ImGuiWindowFlags_NoScrollbar)) {
        int i = 0;
        for (const char* option : items) {
            if (ImGui::Selectable(option, index == i, 0, {0, px(44)}))
                index = i;
            ++i;
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor(4);
    ImGui::PopStyleVar(3);
}

bool Controls::button(const char* title) {
    const auto r = row(56);
    bool pressed = hit(r, title);
    fill({r.x, r.center() - px(20), r.w, px(40)}, ImGui::IsItemHovered() ? color::blue : color::header, 8);
    float x = r.x + (r.w - width(theme.bold, title) - px(22)) / 2;
    symbol(icon::reset, x + px(7), r.center(), 15, color::white);
    label(theme.bold, title, x + px(22), r.center(), color::white);
    return pressed && !swiping;
}

}
