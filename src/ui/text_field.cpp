#include "ui/text_field.hpp"

#include "ui/draw.hpp"

namespace shell::ui {

bool textField(const char* title, char* value, std::size_t capacity, bool* reveal) {
    ImGui::PushFont(theme.body);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {px(10, 12), px(11, 13)});
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_Text, color::text);
    ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, color::tint);

    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const float inset = px(12, 18);
    const Rect box{pos.x + inset, pos.y + px(24, 28), w - 2 * inset, px(40, 44)};
    label(theme.body, title, box.x, pos.y + px(10), color::text);
    fill(box, color::track, 3);

    ImGui::PushID(title);
    ImGui::SetCursorScreenPos(box.min());
    ImGui::SetNextItemWidth(box.w - (reveal ? px(44) : 0));
    const bool masked = reveal && !*reveal;
    const auto flags = ImGuiInputTextFlags_EnterReturnsTrue | (masked ? ImGuiInputTextFlags_Password : 0);
    const bool entered = ImGui::InputText("##Input", value, capacity, flags);
    const auto stroke = ImGui::IsItemActive() ? color::accent : color::border;
    ImGui::GetWindowDrawList()->AddRect(box.min(), box.max(), stroke, px(3), 0, px(1));
    if (reveal) {
        const Rect eye{box.right() - px(44), box.y, px(44), box.h};
        if (hit(eye, "##Visibility"))
            *reveal = !*reveal;
        symbol(*reveal ? icon::eyeSlash : icon::eye, eye.x + eye.w / 2, eye.center(), 16,
               ImGui::IsItemHovered() ? color::accent : color::secondary);
    }
    ImGui::PopID();
    ImGui::SetCursorScreenPos(pos);
    ImGui::Dummy({w, px(68, 80)});

    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar();
    ImGui::PopFont();
    return entered;
}

}
