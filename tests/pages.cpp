#include "harness.hpp"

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
}
