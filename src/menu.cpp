#include <shell/menu.hpp>

#include "widgets.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace shell {

using namespace ui;

namespace {

constexpr float headerHeight = 44;
constexpr float tabHeight = 40;
constexpr float rounding = 6;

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

void branding(float x, float y, float end, bool showGame) {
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
    Rect bar{pos.x, pos.y, ImGui::GetWindowWidth(), px(headerHeight)};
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
    branding(titleStart - px(3), bar.center(), titleEnd, options.showGame);
    ImGui::PopClipRect();

    if (hit({titleEnd, bar.y, bar.h, bar.h}, "##Close")) {
        login = {};
        open = false;
        minimized = false;
    }
    symbol(icon::close, titleEnd + bar.h / 2, bar.center(), 17,
           ImGui::IsItemHovered() ? color::white : color::secondary);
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
    Rect r{pos.x, pos.y + px(headerHeight), w / 4, px(tabHeight)};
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
            fill({r.x, r.y + r.h - px(2), r.w, px(2)}, color::accent);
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

    const float panelWidth = std::min(w, px(showLogin ? 396 : 468));
    const float top = px(headerHeight + (showLogin ? 0 : tabHeight));
    const float menuHeight = panelWidth < px(370) ? px(472) : px(396);
    const float idealHeight = showLogin ? px(304) : menuHeight;
    const float panelHeight = std::min(h, idealHeight);
    const float spacing = std::clamp((panelHeight - top - px(12)) / (idealHeight - top - px(12)), 0.81f, 1.f);
    const ImVec2 travel(w - panelWidth, h - panelHeight);
    const float x = std::round(topLeftInset.x + gap + travel.x * anchor.x);
    const float y = std::round(topLeftInset.y + gap + travel.y * anchor.y);
    const bool shrink = !showLogin && contentHeight > 0 && top + contentHeight + px(8) < panelHeight;
    const float height = shrink ? top + contentHeight : panelHeight;
    Rect bounds{x, y, panelWidth, minimized ? px(headerHeight) : height};
    if (!open)
        bounds = {x, y, px(48), px(48)};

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
        fill(bounds, ImGui::IsItemHovered() ? color::selected : color::header, rounding);
        symbol(icon::gamepad, x + bounds.w / 2, bounds.center(), 24, color::accent);
    } else {
        fill(bounds, ImGui::GetColorU32(color::panel, options.opacity / 100.f), rounding);
        header(travel);
        ImGui::GetWindowDrawList()->AddRect(bounds.min(), bounds.max(), color::line, px(rounding), 0, px(1));
        if (!minimized && bounds.h > top) {
            if (!showLogin)
                tabs();
            ImGui::SetCursorScreenPos({x, y + top});
            ImGui::PushID(showLogin ? -1 : static_cast<int>(tab));
            if (ImGui::BeginChild("Content", {bounds.w, bounds.h - top - px(2)})) {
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
                if (showLogin) {
                    if (login.draw(scrolling)) {
                        login = {};
                        showLogin = false;
                        contentHeight = 0;
                    }
                } else {
                    page(spacing);
                    contentHeight = ImGui::GetCursorPosY() + px(4);
                }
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
