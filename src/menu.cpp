#include <shell/menu.hpp>
#include <shell/config.hpp>

#include "widgets.hpp"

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
    for (int i = 1; i <= 12; ++i) {
        float blur = px(i * 1.6f);
        draw->AddRectFilled({r.x - blur, r.y + px(6) - blur},
                            {r.right() + blur, r.y + r.h + px(6) + blur},
                            IM_COL32(0, 3, 10, 12 - i), px(14) + blur);
    }
}

bool headerButton(Rect rect, const char* id, const char* glyph) {
    bool pressed = hit(rect, id);
    if (ImGui::IsItemHovered())
        fill({rect.x + px(4), rect.y + px(9), px(36), px(36)}, IM_COL32(255, 255, 255, 34), 8);
    symbol(glyph, rect.x + rect.w / 2, rect.center(), 18, color::white);
    return pressed;
}

}

void Menu::header(ImVec2 travel) {
    const auto pos = ImGui::GetWindowPos();
    Rect bar{pos.x, pos.y, ImGui::GetWindowWidth(), px(54)};
    fill(bar, color::header, 14, minimized ? ImDrawFlags_RoundCornersAll : ImDrawFlags_RoundCornersTop);
    const float right = bar.right() - px(6);
    const float titleEnd = right - px(88);
    if (!options.lockPosition) {
        hit({bar.x, bar.y, titleEnd - bar.x, bar.h}, "##Move");
        if (ImGui::IsItemActive()) {
            const auto delta = ImGui::GetIO().MouseDelta;
            if (travel.x > 0)
                anchor.x = std::clamp(anchor.x + delta.x / travel.x, 0.f, 1.f);
            if (travel.y > 0)
                anchor.y = std::clamp(anchor.y + delta.y / travel.y, 0.f, 1.f);
        }
    }

    ImGui::PushClipRect(bar.min(), {titleEnd, bar.y + bar.h}, true);
    symbol(icon::gamepad, bar.x + px(31), bar.center(), 22, color::white);
    const float titleX = bar.x + px(56);
    label(theme.title, config::brand, titleX, bar.center(), color::white);
    const float divider = titleX + width(theme.title, config::brand) + px(15);
    if (options.showGame && divider + px(14) + width(theme.body, config::game) <= titleEnd) {
        fill({divider, bar.center() - px(9), px(1), px(18)}, IM_COL32(255, 255, 255, 88));
        label(theme.body, config::game, divider + px(14), bar.center(), IM_COL32(223, 237, 255, 255));
    }
    ImGui::PopClipRect();

    if (headerButton({titleEnd, bar.y, px(44), bar.h}, "##Fold", minimized ? icon::plus : icon::minus))
        minimized = !minimized;
    if (headerButton({right - px(44), bar.y, px(44), bar.h}, "##Close", icon::close)) {
        open = false;
        minimized = false;
    }
}

void Menu::tabs() {
    struct Entry { Tab page; const char* name; const char* glyph; };
    static constexpr Entry entries[] = {
        {Tab::ESP, "ESP", icon::eye},
        {Tab::Aimbot, "Aimbot", icon::aim},
        {Tab::Mods, "Mods", icon::mods},
        {Tab::Settings, "Settings", icon::gear}
    };

    const auto pos = ImGui::GetWindowPos();
    const float w = ImGui::GetWindowWidth();
    Rect r{pos.x, pos.y + px(54), w / 4, px(44)};
    fill({r.x, r.y, w, r.h}, color::surface);
    fill({r.x, r.y + r.h - px(1), w, px(1)}, color::line);
    const bool showIcons = options.tabIcons && w >= px(404);
    for (const auto& entry : entries) {
        if (hit(r, entry.name))
            tab = entry.page;
        const bool selected = tab == entry.page;
        const auto ink = selected ? color::accent : ImGui::IsItemHovered() ? color::white : color::secondary;
        if (selected) {
            fill(r, color::selected);
            fill({r.x, r.y + r.h - px(3), r.w, px(3)}, color::blue, 2);
        }
        const float extra = showIcons ? px(25) : 0;
        const float x = r.x + (r.w - width(theme.bold, entry.name) - extra) / 2;
        if (showIcons)
            symbol(entry.glyph, x + px(8), r.center(), 15, ink);
        label(theme.bold, entry.name, x + extra, r.center(), ink);
        r.x += r.w;
    }
}

void Menu::draw(ImVec2 topLeftInset, ImVec2 bottomRightInset) {
    auto& io = ImGui::GetIO();
    const float gap = px(8);
    const float w = io.DisplaySize.x - topLeftInset.x - bottomRightInset.x - 2 * gap;
    const float h = io.DisplaySize.y - topLeftInset.y - bottomRightInset.y - 2 * gap;
    if (w < px(240) || h < px(156))
        return;

    const float panelWidth = std::min(w, px(500));
    const float panelHeight = std::min(h, px(488));
    const ImVec2 travel(w - panelWidth, h - panelHeight);
    const float x = std::round(topLeftInset.x + gap + travel.x * anchor.x);
    const float y = std::round(topLeftInset.y + gap + travel.y * anchor.y);
    Rect bounds{x, y, panelWidth, minimized ? px(54) : panelHeight};
    if (!open)
        bounds = {x, y, px(54), px(54)};

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {0, 0});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, px(6));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, color::border);
    ImGui::SetNextWindowPos(bounds.min());
    ImGui::SetNextWindowSize({bounds.w, bounds.h});
    ImGui::Begin(open ? "##Menu" : "##Launcher", nullptr, windowFlags);
    shadow(bounds);
    if (!open) {
        if (hit(bounds, "##Restore"))
            open = true;
        fill(bounds, ImGui::IsItemHovered() ? color::blue : color::header, 14);
        symbol(icon::gamepad, x + bounds.w / 2, bounds.center(), 24, color::white);
    } else {
        fill(bounds, ImGui::GetColorU32(color::panel, options.opacity / 100.f), 14);
        ImGui::GetWindowDrawList()->AddRect(bounds.min(), bounds.max(), color::line, px(14), 0, px(1));
        header(travel);
        if (!minimized && bounds.h > px(98)) {
            tabs();
            ImGui::SetCursorScreenPos({x, y + px(98)});
            ImGui::PushID(static_cast<int>(tab));
            if (ImGui::BeginChild("Content", {bounds.w, bounds.h - px(102)})) {
                if (ImGui::IsMouseClicked(0) || !ImGui::IsMouseDown(0)) {
                    startScroll = ImGui::GetScrollY();
                    if (!ImGui::IsMouseReleased(0))
                        scrolling = false;
                }
                auto drag = ImGui::GetMouseDragDelta(0, px(5));
                if (ImGui::GetScrollMaxY() > 0 && !draggingSlider &&
                    ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) &&
                    std::abs(drag.y) > std::abs(drag.x))
                    scrolling = true;
                if (scrolling && ImGui::IsMouseDown(0))
                    ImGui::SetScrollY(startScroll - drag.y);
                page();
            }
            ImGui::EndChild();
            ImGui::PopID();
        }
    }
    ImGui::Dummy({0, 0});
    ImGui::End();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(4);
}

}
