#include <shell/login.hpp>

#include "ui/controls.hpp"
#include "ui/text_field.hpp"

namespace shell {

using namespace ui;

bool Login::draw(bool swiping) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const float y = pos.y + px(21);
    symbol(icon::lock, pos.x + px(20), y, 16, color::accent);
    label(theme.title, "Sign in", pos.x + px(37), y, color::text);
    const char* note = "Preview only";
    label(theme.body, note, pos.x + w - px(12) - width(theme.body, note), y, color::secondary);
    ImGui::Dummy({w, px(41)});

    textField("Username", username, sizeof username);
    textField("Password", password, sizeof password, &reveal);

    fill({pos.x + px(12), pos.y + px(190), w - px(24), px(1)}, color::line);
    ImGui::Dummy({w, px(26)});
    return Controls(swiping, 1).button("Continue");
}

}
