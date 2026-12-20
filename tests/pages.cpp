#include "harness.hpp"

#include <shell/profiles.hpp>

#include <string>

void checkPages() {
    using test::require;
    test::Harness app{{320, 568}, {}, {}, 1, 2};
    auto& menu = app.menu;
    menu = shell::Menu(false);
    menu.showLogin = false;
    app.frame();

    const auto blank = [](shell::ui::Controls&, shell::Menu&) {};
    require(!menu.addPage("", blank), "Accepted an unnamed page");
    require(!menu.addPage("Missing", {}), "Accepted an empty callback");

    int drawn = -1;
    for (int i = 0; i < 12; ++i) {
        auto draw = [i, &drawn](shell::ui::Controls&, shell::Menu&) { drawn = i; };
        require(menu.addPage("Page " + std::to_string(i), draw), "Registration failed");
    }
    require(!menu.addPage("Page 0", blank), "Accepted a duplicate page");
    require(menu.pageCount() == 12, "Unexpected number of tabs");
    require(!menu.selectPage("Missing"), "Selected an unknown page");
    shell::Menu other(false);
    require(other.addPage("Page 1", blank) && other.tab == "Page 1", "Menus share page state");
    app.frame();
    app.frame();
    require(menu.tab == "Page 0" && drawn == 0, "First page did not open");

    const auto panel = test::visibleWindow();
    const float y = panel.Min.y + 64;
    const float swipe = panel.GetWidth() / 2;
    for (int i = 0; i < 12; ++i)
        app.gesture({panel.GetCenter().x + swipe / 2, y}, {-swipe, 0});
    require(menu.tab == "Page 0" && drawn == 0, "Swiping selected a tab");
    app.gesture({panel.Max.x - 65, y});
    require(menu.tab == "Page 11" && drawn == 11, "Could not tap the last tab after scrolling");

    require(menu.selectPage("Page 0"), "Programmatic selection failed");
    app.frame();
    require(drawn == 0, "Programmatic selection drew the wrong page");

    app.gesture({panel.Max.x - 20, y});
    app.gesture({panel.Min.x + 65, y});
    require(drawn == 1, "Right arrow did not reveal the next page");
    app.gesture({panel.Min.x + 20, y});
    app.gesture({panel.Min.x + 65, y});
    require(drawn == 0, "Left arrow did not return to the first page");
}

void checkProfiles() {
    using test::require;
    shell::Profiles profile;
    test::Harness app{{568, 480}, {}, {}, 1, 1};
    app.menu = shell::Menu(false);
    app.menu.showLogin = false;
    app.menu.addPage("Profiles", std::ref(profile));
    app.frame();
    app.frame();

    const auto panel = app.centeredPanel();
    app.gesture({panel.Min.x + 30, panel.Min.y + 147});
    require(!profile.loadOnStartup, "Example toggle failed");
    app.gesture({panel.Min.x + 30, panel.Max.y - 112});
    require(profile.notice == 0, "Could not disable notifications");
    const auto shorter = test::visibleWindow();
    require(shorter.GetHeight() < panel.GetHeight(), "Hidden slider still occupied space");
    require(shorter.Min.y == panel.Min.y, "Header shifted when the page resized");
    app.gesture({shorter.GetCenter().x, shorter.Max.y - 32});
    require(profile.loadOnStartup && profile.notice == 1, "Reset profile failed");
}
