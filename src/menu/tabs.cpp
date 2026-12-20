#include <shell/menu.hpp>

#include "menu/layout.hpp"

#include <algorithm>
#include <cmath>

namespace shell {
using namespace ui;

namespace {

void chevron(Rect r, float direction, bool enabled, bool hovered) {
    const float x = r.x + r.w / 2;
    const float y = r.center();
    const float dx = direction * px(3);
    const ImVec2 points[] = {{x - dx, y - px(5)}, {x + dx, y}, {x - dx, y + px(5)}};
    const auto ink = !enabled ? color::border : hovered ? color::hover : color::accent;
    ImGui::GetWindowDrawList()->AddPolyline(points, 3, ink, 0, px(2));
}

void drawTab(Rect r, const char* name, const char* glyph, bool selected, bool hovered) {
    if (selected) {
        fill(r, color::selected);
        fill({r.x, r.y + r.h - px(2), r.w, px(2)}, color::accent);
    }
    const auto ink = selected ? color::accent : hovered ? color::white : color::secondary;
    const float extra = glyph ? px(25) : 0;
    const float x = r.x + std::max(px(10), (r.w - width(theme.bold, name) - extra) / 2);
    if (glyph)
        symbol(glyph, x + px(8), r.center(), 15, ink);
    labelClipped(theme.bold, name, x + extra, r.center(), r.w - extra - px(20), ink);
}

}

void Menu::tabs() {
    if (pages.empty())
        return;

    const auto pos = ImGui::GetWindowPos();
    const Rect bar{pos.x, pos.y + px(headerHeight), ImGui::GetWindowWidth(), px(tabHeight)};
    fill(bar, color::surface);
    fill({bar.x, bar.y + bar.h - px(1), bar.w, px(1)}, color::line);

    const auto hasIcon = [&](const Page& page) { return options.tabIcons && !page.glyph.empty(); };
    const auto needed = [&](const Page& page) {
        const float padding = px(hasIcon(page) ? 45 : 20);
        return std::max(px(56), width(theme.bold, page.name.c_str()) + padding);
    };
    const int count = static_cast<int>(pages.size());
    float total = 0, widest = 0;
    int selected = 0;
    for (int i = 0; i < count; ++i) {
        const float w = needed(pages[i]);
        total += w;
        widest = std::max(widest, w);
        if (pages[i].name == tab)
            selected = i;
    }

    const bool overflow = count > 1 && total > bar.w;
    const float edge = overflow ? bar.h : 0;
    const Rect view{bar.x + edge, bar.y, bar.w - 2 * edge, bar.h};
    const int shown = overflow ? std::max(1, int(view.w / widest)) : count;
    const float cell = view.w / shown;
    const float limit = float(count - shown);
    if (revealedTab != tab || visibleTabs != shown) {
        tabScroll = std::clamp(tabScroll, float(selected - shown + 1), float(selected));
        revealedTab = tab;
        visibleTabs = shown;
    }

    const bool pressed = hit(bar, "##Tabs");
    const bool held = ImGui::IsItemActive();
    const bool hovered = ImGui::IsItemHovered();
    const auto& io = ImGui::GetIO();
    const float x = io.MousePos.x;
    if (ImGui::IsItemActivated())
        tabDragStart = tabScroll;
    if (held || pressed) {
        const auto delta = ImGui::GetMouseDragDelta(0, px(6));
        tabDragging |= delta.x != 0 || delta.y != 0;
        if (tabDragging)
            tabScroll = tabDragStart - delta.x / cell;
    }
    const bool tap = pressed && !tabDragging;
    if (tap && x < view.x)
        --tabScroll;
    if (tap && x >= view.right())
        ++tabScroll;
    if (!held && hovered) {
        const float wheel = io.MouseWheelH != 0 ? io.MouseWheelH : io.MouseWheel;
        if (wheel != 0)
            tabScroll -= std::copysign(1.f, wheel);
    }
    if (!held) {
        const float shift = tabScroll - tabDragStart;
        if (tabDragging && std::abs(shift) * cell > px(24) && std::abs(shift) < 0.5f)
            tabScroll = tabDragStart + std::copysign(1.f, shift);
        tabScroll = std::round(tabScroll);
        tabDragging = false;
    }
    tabScroll = std::clamp(tabScroll, 0.f, limit);

    if (overflow) {
        chevron({bar.x, bar.y, edge, bar.h}, -1, tabScroll > 0, hovered && x < view.x);
        chevron({view.right(), bar.y, edge, bar.h}, 1, tabScroll < limit, hovered && x >= view.right());
    }
    auto draw = ImGui::GetWindowDrawList();
    draw->PushClipRect(view.min(), view.max(), true);
    const bool overView = hovered && !tabDragging && x >= view.x && x < view.right();
    Rect r{view.x - tabScroll * cell, view.y, cell, view.h};
    for (const auto& page : pages) {
        if (!overflow && widest > cell)
            r.w = needed(page) + (view.w - total) / count;
        if (r.right() > view.x && r.x < view.right()) {
            const bool over = overView && x >= r.x && x < r.right();
            if (over && tap)
                selectPage(page.name);
            const bool active = tap && overView ? over : page.name == tab;
            drawTab(r, page.name.c_str(), hasIcon(page) ? page.glyph.c_str() : nullptr, active, over);
        }
        r.x += r.w;
    }
    draw->PopClipRect();
}

}
