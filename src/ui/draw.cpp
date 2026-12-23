#include "ui/draw.hpp"

#include <algorithm>
#include <cfloat>
#include <cmath>

namespace shell::ui {

float width(ImFont* font, const char* text) {
    return font->CalcTextSizeA(font->FontSize, FLT_MAX, 0, text).x;
}

void label(ImFont* font, const char* text, float x, float centerY, ImU32 color, const char* end) {
    ImVec2 pos(std::round(x), std::round(centerY - font->FontSize / 2));
    ImGui::GetWindowDrawList()->AddText(font, font->FontSize, pos, color, text, end);
}

void labelClipped(ImFont* font, const char* text, float x, float centerY, float maxWidth, ImU32 color) {
    if (maxWidth <= 0)
        return;
    if (width(font, text) <= maxWidth) {
        label(font, text, x, centerY, color);
        return;
    }

    const float available = maxWidth - width(font, "...");
    if (available < 0)
        return;
    const char* end;
    const float prefix = font->CalcTextSizeA(font->FontSize, available, 0, text, nullptr, &end).x;
    auto draw = ImGui::GetWindowDrawList();
    draw->PushClipRect({x, draw->GetClipRectMin().y}, {x + maxWidth, draw->GetClipRectMax().y}, true);
    label(font, text, x, centerY, color, end);
    label(font, "...", x + prefix, centerY, color);
    draw->PopClipRect();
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

// ndjek itemin e fundit, slot ndan dy animime mbi te njejtin item
float ease(bool on, int slot) {
    float& value = *ImGui::GetStateStorage()->GetFloatRef(ImGui::GetItemID() + 1 + slot, on ? 1.f : 0.f);
    const float step = ImGui::GetIO().DeltaTime / 0.12f;
    value = std::clamp(value + (on ? step : -step), 0.f, 1.f);
    return value * value * (3 - 2 * value);
}

ImU32 mix(ImU32 from, ImU32 to, float amount) {
    const ImVec4 a = ImGui::ColorConvertU32ToFloat4(from);
    const ImVec4 b = ImGui::ColorConvertU32ToFloat4(to);
    return ImGui::ColorConvertFloat4ToU32({a.x + (b.x - a.x) * amount, a.y + (b.y - a.y) * amount,
                                           a.z + (b.z - a.z) * amount, a.w + (b.w - a.w) * amount});
}

}
