#include "widgets.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace shell::ui {

float width(ImFont* font, const char* text) {
    return font->CalcTextSizeA(font->FontSize, FLT_MAX, 0, text).x;
}

void label(ImFont* font, const char* text, float x, float centerY, ImU32 color, const char* end) {
    ImVec2 pos(std::round(x), std::round(centerY - font->FontSize / 2));
    ImGui::GetWindowDrawList()->AddText(font, font->FontSize, pos, color, text, end);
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

Controls::Controls(bool swiping, float spacing) : swiping(swiping), spacing(spacing), inset(px(12)) {}

Rect Controls::row(float height) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    float h = std::floor(px(height) * spacing);
    ImGui::Dummy({w, h});
    return {pos.x + inset, pos.y, w - 2 * inset, h};
}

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

bool Controls::section(const char* title) {
    const auto r = row(38);
    auto storage = ImGui::GetStateStorage();
    const auto id = ImGui::GetID(title);
    bool expanded = storage->GetBool(id, true);
    if (hit(r, title) && !swiping) {
        expanded = !expanded;
        storage->SetBool(id, expanded);
    }
    const float height = std::min(px(30), r.h - px(4));
    fill({r.x, r.center() - height / 2, r.w, height}, ImGui::IsItemHovered() ? color::tint : color::selected, 3);
    symbol(expanded ? icon::down : icon::right, r.x + px(15), r.center(), 13, color::accent);
    label(theme.bold, title, r.x + px(31), r.center(), color::accent);
    return expanded;
}

void Controls::slider(const char* title, float& value, float low, float high, float step, const char* format) {
    const Rect r = row(36);
    const float trackWidth = r.w - px(122);
    const float height = std::min(px(28), r.h - px(5));
    const Rect track{r.x, r.center() - height / 2, trackWidth, height};
    const bool tapped = hit({r.x, r.y, trackWidth, r.h}, title);
    const bool dragging = ImGui::IsItemActive() && ImGui::IsMouseDragging(0, px(5));
    // mos e leviz sliderin kur ben scroll
    if (!swiping && (tapped || dragging)) {
        sliderActive |= dragging;
        float t = std::clamp((ImGui::GetMousePos().x - track.x) / track.w, 0.f, 1.f);
        value = std::clamp(low + std::round(t * (high - low) / step) * step, low, high);
    }

    const float t = std::clamp((value - low) / (high - low), 0.f, 1.f);
    const float grab = px(5);
    const float x = track.x + (track.w - grab) * t;
    const auto ink = ImGui::IsItemHovered() || dragging ? color::hover : color::accent;
    fill(track, color::track, 3);
    fill({track.x, track.y, x - track.x + grab, track.h}, color::tint, 3);

    char text[32];
    std::snprintf(text, sizeof text, format, value);
    const float textWidth = width(theme.bold, text);
    const float center = track.x + track.w / 2;
    const bool behindText = std::abs(x + grab / 2 - center) < textWidth / 2 + px(5);
    fill({x, track.y, grab, track.h}, ImGui::GetColorU32(ink, behindText ? 0.35f : 1.f), 2);
    label(theme.bold, text, center - textWidth / 2, r.center(), color::white);
    label(theme.body, title, track.right() + px(12), r.center(), color::text);
}

void Controls::dropdown(const char* title, std::initializer_list<const char*> items, int& index) {
    const auto r = row(42);
    const float size = std::min(r.w * 0.55f, px(185));
    const Rect box{r.right() - size, r.center() - px(15), size, px(30)};
    label(theme.body, title, r.x, r.center(), color::text);
    if (hit(r, title) && !swiping)
        ImGui::OpenPopup(title);
    fill(box, ImGui::IsItemHovered() ? color::tint : color::track, 3);
    label(theme.bold, items.begin()[index], box.x + px(12), r.center(), color::accent);
    symbol(icon::down, r.right() - px(18), r.center(), 13, color::secondary);
    const float height = px(44) * items.size() + px(8);
    float y = box.y + box.h + px(4);
    if (y + height > ImGui::GetIO().DisplaySize.y - px(8))
        y = std::max(px(8), box.y - height - px(4));
    ImGui::SetNextWindowSize({size, height});
    ImGui::SetNextWindowPos({box.x, y});
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, px(3));
    ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, {0, 0.5f});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {px(12), px(4)});
    ImGui::PushStyleColor(ImGuiCol_PopupBg, color::surface);
    ImGui::PushStyleColor(ImGuiCol_Border, color::border);
    ImGui::PushStyleColor(ImGuiCol_Header, color::tint);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, color::selected);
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
