#include <shell/menu.hpp>

#include "menu/layout.hpp"

#include <algorithm>
#include <cfloat>
#include <cstring>

namespace shell {

using namespace ui;

namespace ui {

float brandWidth(bool showGame) {
    const float w = width(theme.title, config::brand);
    return showGame ? w + px(28) + width(theme.body, config::game) : w;
}

void brand(float x, float y, float end, bool showGame) {
    const auto font = theme.title;
    const char* suffix = std::strrchr(config::brand, '.');
    label(font, config::brand, x, y, color::text, suffix);
    if (suffix) {
        float offset = font->CalcTextSizeA(font->FontSize, FLT_MAX, 0, config::brand, suffix).x;
        label(font, suffix, x + offset, y, color::accent);
    }
    const float divider = x + width(font, config::brand) + px(14);
    if (showGame && divider + px(14) + width(theme.body, config::game) <= end) {
        fill({divider, y - px(8), px(1), px(16)}, color::border);
        label(theme.body, config::game, divider + px(14), y, color::secondary);
    }
}

}

void Menu::header(ImVec2 travel) {
    const auto pos = ImGui::GetWindowPos();
    Rect bar{pos.x, pos.y, ImGui::GetWindowWidth(), headerHeight()};
    fill(bar, color::header, rounding, minimized ? ImDrawFlags_RoundCornersAll : ImDrawFlags_RoundCornersTop);
    const float titleEnd = bar.right() - bar.h;
    const float titleStart = bar.x + bar.h;
    if (hit({bar.x, bar.y, bar.h, bar.h}, "##Fold"))
        minimized = !minimized;
    symbol(minimized ? icon::right : icon::down, bar.x + bar.h / 2, bar.center(), 15,
           ImGui::IsItemHovered() ? color::hover : color::accent);

    if (!options.lockPosition) {
        hit({titleStart, bar.y, titleEnd - titleStart, bar.h}, "##Move");
        if (ImGui::IsItemHovered() || ImGui::IsItemActive())
            ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeAll);
        // pa kte menuja kercen sapo e prek
        if (ImGui::IsItemActive() && !ImGui::IsItemActivated()) {
            const auto delta = ImGui::GetIO().MouseDelta;
            if (travel.x > 0)
                anchor.x = std::clamp(anchor.x + delta.x / travel.x, 0.f, 1.f);
            if (travel.y > 0)
                anchor.y = std::clamp(anchor.y + delta.y / travel.y, 0.f, 1.f);
        }
    }

    ImGui::PushClipRect(bar.min(), {titleEnd, bar.y + bar.h}, true);
    brand(titleStart - px(3), bar.center(), titleEnd, options.showGame);
    ImGui::PopClipRect();

    if (hit({titleEnd, bar.y, bar.h, bar.h}, "##Close")) {
        login = {};
        open = false;
        minimized = false;
    }
    symbol(icon::close, titleEnd + bar.h / 2, bar.center(), 17,
           ImGui::IsItemHovered() ? color::white : color::secondary);
}

}
