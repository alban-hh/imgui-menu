#include <shell/menu.hpp>

#include "menu/layout.hpp"

#include <algorithm>
#include <cmath>

namespace shell {

using namespace ui;

namespace {

constexpr auto windowFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollWithMouse |
                             ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoNav;

void shadow(Rect r) {
    auto draw = ImGui::GetBackgroundDrawList();
    for (int i = 1; i <= 10; ++i) {
        float blur = px(i * 1.5f);
        draw->AddRectFilled({r.x - blur, r.y + px(5) - blur},
                            {r.right() + blur, r.y + r.h + px(5) + blur},
                            IM_COL32(0, 0, 0, 15 - i), px(rounding) + blur);
    }
}

bool launcher(Rect bounds) {
    const bool pressed = hit(bounds, "##Restore");
    fill(bounds, ImGui::IsItemHovered() ? color::selected : color::header, rounding);
    symbol(icon::gamepad, bounds.x + bounds.w / 2, bounds.center(), 24, color::accent);
    return pressed;
}

}

void Menu::content(float spacing) {
    updateScroll();
    if (!showLogin) {
        page(spacing);
        contentHeight = ImGui::GetCursorPosY() + px(4);
    } else if (login.draw(scrolling)) {
        login = {};
        showLogin = false;
        contentHeight = 0;
    }
}

void Menu::body(Rect area, float spacing) {
    ImGui::SetCursorScreenPos(area.min());
    if (showLogin)
        ImGui::PushID(-1);
    else
        ImGui::PushID(tab.c_str());
    if (ImGui::BeginChild("Content", {area.w, area.h}))
        content(spacing);
    ImGui::EndChild();
    ImGui::PopID();
}

void Menu::draw(ImVec2 topLeftInset, ImVec2 bottomRightInset) {
    const auto size = ImGui::GetIO().DisplaySize;
    const ImVec2 viewport{size.x - topLeftInset.x - bottomRightInset.x, size.y - topLeftInset.y - bottomRightInset.y};
    theme.spacious = theme.desktop && viewport.x >= px(600) && viewport.y >= px(540);
    theme.sidebar = theme.window && !showLogin && config::sidebarWidth > 0 &&
                    viewport.x >= px(config::sidebarWidth + 424);
    if (viewport.x != lastViewport.x || viewport.y != lastViewport.y || showLogin) {
        contentHeight = 0;
        previousTravel = -1;
        lastViewport = viewport;
    }
    auto panel = layout(topLeftInset, bottomRightInset, anchor, contentHeight, showLogin, minimized, open);
    if (!panel || (theme.window && !open))
        return;

    auto& [bounds, travel, top, spacing] = *panel;
    if (contentHeight > 0) {
        if (previousTravel >= 0 && travel.y > 0 && travel.y != previousTravel) {
            anchor.y = std::min(1.f, anchor.y * previousTravel / travel.y);
            bounds.y = std::round(topLeftInset.y + px(8) + travel.y * anchor.y);
        }
        previousTravel = travel.y;
    }
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, px(6));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, color::border);
    ImGui::SetNextWindowPos(bounds.min());
    ImGui::SetNextWindowSize({bounds.w, bounds.h});
    ImGui::Begin(open ? "##Menu" : "##Launcher", nullptr, windowFlags);
    if (theme.window) {
        window(bounds);
    } else if (!open) {
        shadow(bounds);
        open = launcher(bounds);
    } else {
        shadow(bounds);
        fill(bounds, ImGui::GetColorU32(color::panel, options.opacity / 100.f), rounding);
        header(travel);
        ImGui::GetWindowDrawList()->AddRect(bounds.min(), bounds.max(), color::line, px(rounding), 0, px(1));
        if (!minimized && bounds.h > top) {
            if (!showLogin)
                tabs(headerHeight());
            body({bounds.x, bounds.y + top, bounds.w, bounds.h - top - px(2)}, spacing);
        }
    }
    ImGui::Dummy({0, 0});
    ImGui::End();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(4);
}

}
