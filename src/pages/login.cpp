#include <shell/login.hpp>

#include "ui/controls.hpp"
#include "ui/text_field.hpp"

namespace shell {

using namespace ui;

bool Login::draw(bool swiping) {
    const auto pos = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const float inset = px(12, 18);
    const float y = pos.y + px(21, 26);
    symbol(icon::lock, pos.x + inset + px(8), y, 16, color::accent);
    label(theme.title, "Sign in", pos.x + inset + px(25), y, color::text);
    const char* note = "Preview only";
    label(theme.body, note, pos.x + w - inset - width(theme.body, note), y, color::secondary);
    ImGui::Dummy({w, px(41, 48)});

    bool entered = textField("Username", username, sizeof username);
    entered |= textField("Password", password, sizeof password, &reveal);

    fill({pos.x + inset, pos.y + px(190, 223), w - 2 * inset, px(1)}, color::line);
    ImGui::Dummy({w, px(26, 32)});
    // ne telefon Enter vetem mbyll tastieren
    return Controls(swiping, 1).button("Continue") || (entered && theme.desktop);
}

}
