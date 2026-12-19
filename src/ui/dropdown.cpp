#include "ui/controls.hpp"

#include <algorithm>
#include <initializer_list>

namespace shell::ui {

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
    const float padding = px(2);
    const float rowHeight = px(44);
    const float height = rowHeight * items.size() + 2 * padding;
    float y = box.y + box.h + px(4);
    if (y + height > ImGui::GetIO().DisplaySize.y - px(8))
        y = std::max(px(8), box.y - height - px(4));
    ImGui::SetNextWindowSize({size, height});
    ImGui::SetNextWindowPos({box.x, y});
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, px(3));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {padding, padding});
    ImGui::PushStyleColor(ImGuiCol_PopupBg, color::surface);
    ImGui::PushStyleColor(ImGuiCol_Border, color::border);
    ImGui::PushStyleColor(ImGuiCol_Header, color::selected);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, color::tint);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, color::tint);
    if (ImGui::BeginPopup(title, ImGuiWindowFlags_NoScrollbar)) {
        const float left = ImGui::GetWindowPos().x;
        int i = 0;
        for (const char* option : items) {
            ImGui::PushID(i);
            // mos e ngushto rreshtin se prishet hoveri
            if (ImGui::Selectable("##Option", index == i, 0, {0, rowHeight}))
                index = i;
            const float center = ImGui::GetItemRectMin().y + rowHeight / 2;
            label(theme.body, option, left + px(12), center, index == i ? color::accent : color::text);
            if (index == i)
                symbol(icon::check, left + size - px(18), center, 14, color::accent);
            ImGui::PopID();
            ++i;
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar(2);
}

}
