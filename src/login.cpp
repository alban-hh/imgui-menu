#include <shell/login.hpp>

#include "widgets.hpp"

namespace shell {

using namespace ui;

namespace {

void field(const char* title, char* value, size_t capacity, bool* reveal = nullptr) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const Rect box{pos.x + px(12), pos.y + px(24), w - px(24), px(40)};
    label(theme.body, title, box.x, pos.y + px(10), color::text);
    fill(box, color::track, 3);

    ImGui::PushID(title);
    ImGui::SetCursorScreenPos(box.min());
    ImGui::SetNextItemWidth(box.w - (reveal ? px(44) : 0));
    const bool masked = reveal && !*reveal;
    ImGui::InputText("##Input", value, capacity, masked ? ImGuiInputTextFlags_Password : 0);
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
    ImGui::Dummy({w, px(68)});
}

}

bool Login::draw(bool swiping) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const float y = pos.y + px(21);
    symbol(icon::lock, pos.x + px(20), y, 16, color::accent);
    label(theme.title, "Sign in", pos.x + px(37), y, color::text);
    const char* note = "Preview only";
    label(theme.body, note, pos.x + w - px(12) - width(theme.body, note), y, color::secondary);
    ImGui::Dummy({w, px(41)});

    ImGui::PushFont(theme.body);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {px(10), px(11)});
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_Text, color::text);
    ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, color::tint);
    field("Username", username, sizeof username);
    field("Password", password, sizeof password, &reveal);
    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar();
    ImGui::PopFont();

    fill({pos.x + px(12), pos.y + px(190), w - px(24), px(1)}, color::line);
    ImGui::Dummy({w, px(26)});
    return Controls(swiping, 1).button("Continue");
}

}
