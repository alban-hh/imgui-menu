#include <shell/menu.hpp>

#include "menu/layout.hpp"

#include <algorithm>
#include <cmath>

namespace shell {

using namespace ui;

void Menu::window(Rect area) {
    fill(area, color::panel);
    if (showLogin) {
        const float w = std::min(area.w, px(396, 456));
        const float form = std::min(area.h, px(260, 300));
        const float title = area.h >= form + px(128) ? px(56) : 0;
        const float y = area.y + std::round((area.h - form - title) * 0.45f);
        if (title > 0) {
            const float x = area.x + std::round((area.w - brandWidth(options.showGame)) / 2);
            brand(x, y + px(20), area.right(), options.showGame);
        }
        body({area.x + std::round((area.w - w) / 2), y + title, w, form}, 1);
    } else if (theme.sidebar) {
        // ne dritare shume te gjere sidebari dhe faqja rrine bashke ne mes
        const float page = px(config::sidebarWidth + config::contentWidth + 56);
        const float side = std::floor(std::max(0.f, area.w - page) / 2) + px(config::sidebarWidth);
        sidebar({area.x, area.y, side, area.h});
        body({area.x + side, area.y, area.w - side, area.h}, 1);
    } else {
        tabs(0);
        body({area.x, area.y + tabHeight(), area.w, area.h - tabHeight()}, 1);
    }
}

}
