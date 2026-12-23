#include "ui/controls.hpp"

#include <algorithm>
#include <initializer_list>

namespace shell::ui {

void Controls::dropdown(const char* title, std::initializer_list<const char*> items, int& index) {
    if (!items.size())
        return;
    index = std::clamp(index, 0, int(items.size()) - 1);

    const float available = span();
    const float inlineSpace = available - width(theme.body, title) - px(12, 16);
    float minimum = px(108);
    for (const char* option : items)
        minimum = std::max(minimum, width(theme.bold, option) + px(44));
    const bool stacked = inlineSpace < minimum;
    if (stacked) {
        const auto heading = row(26);
        labelClipped(theme.body, title, heading.x, heading.center(), heading.w, color::text);
    }
    const auto r = row(42);
    const float preferred = theme.window ? fieldWidth(r.w) : std::min(r.w * 0.55f, px(185, 216));
    const float size = stacked ? r.w : std::clamp(preferred, minimum, inlineSpace);
    const float boxHeight = px(30, 34);
    const Rect box{r.right() - size, r.center() - boxHeight / 2, size, boxHeight};
    if (!stacked)
        label(theme.body, title, r.x, r.center(), color::text);
    if (hit(r, title) && !swiping)
        ImGui::OpenPopup(title);
    fill(box, ImGui::IsItemHovered() ? color::tint : color::track, 3);
    labelClipped(theme.bold, items.begin()[index], box.x + px(12), r.center(), size - px(44), color::accent);
    symbol(icon::down, r.right() - px(18), r.center(), 13, color::secondary);

    const float padding = px(2);
    const float rowHeight = px(44);
    const float margin = px(8);
    const float bottom = ImGui::GetIO().DisplaySize.y - margin;
    const float height = std::min(rowHeight * items.size() + 2 * padding, bottom - margin);
    float y = box.y + box.h + px(4);
    if (y + height > bottom)
        y = std::max(margin, box.y - height - px(4));
    ImGui::SetNextWindowSize({size, height});
    ImGui::SetNextWindowPos({box.x, y});
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, px(3));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {padding, padding});
    ImGui::PushStyleColor(ImGuiCol_PopupBg, color::surface);
    ImGui::PushStyleColor(ImGuiCol_Border, color::border);
    ImGui::PushStyleColor(ImGuiCol_Header, color::selected);
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, color::tint);
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, color::tint);
    if (ImGui::BeginPopup(title)) {
        const float left = ImGui::GetWindowPos().x;
        int i = 0;
        for (const char* option : items) {
            ImGui::PushID(i);
            // mos e ngushto rreshtin se prishet hoveri
            if (ImGui::Selectable("##Option", index == i, 0, {0, rowHeight}))
                index = i;
            const float center = ImGui::GetItemRectMin().y + rowHeight / 2;
            const float right = ImGui::GetItemRectMax().x + padding;
            labelClipped(theme.body, option, left + px(12), center, right - left - px(44),
                         index == i ? color::accent : color::text);
            if (index == i)
                symbol(icon::check, right - px(18), center, 14, color::accent);
            ImGui::PopID();
            ++i;
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar(2);
}

}
