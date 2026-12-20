#include "harness.hpp"

#include <shell/controls.hpp>

void checkFlow() {
    using test::require;
    test::Harness app({640, 640}, {}, {}, 1, 1);
    app.menu = shell::Menu(false);
    app.menu.showLogin = false;

    struct Heights {
        float checks, choices, slider, dropdown;
    } rows{};
    bool sound = false, badges = false, notifications = false;
    int layout = 0, style = 99;
    float opacity = 1;
    ImVec2 lastCheck, lastChoice, sliderPoint;
    float scrollY = 0;

    app.menu.addPage("Test", [&](shell::ui::Controls& ui, shell::Menu&) {
        scrollY = ImGui::GetScrollY();
        float y = ImGui::GetCursorPosY();
        const auto height = [&] {
            const float start = y;
            y = ImGui::GetCursorPosY();
            return y - start;
        };
        int unused = 0;
        ui.checks({});
        ui.choices({}, unused);
        ui.dropdown("Empty", {}, unused);
        require(height() == 0, "Empty controls consumed space");

        ui.checks({{"Sound", &sound}, {"Badges", &badges}, {"Notifications", &notifications}});
        lastCheck = ImRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax()).GetCenter();
        rows.checks = height();
        ui.choices({"Compact", "Normal", "Expanded"}, layout);
        lastChoice = ImRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax()).GetCenter();
        rows.choices = height();
        ui.slider("Background transparency", opacity, 0, 1, 0.1f, "%.1f");
        sliderPoint = ImGui::GetItemRectMin();
        sliderPoint.x += 16;
        sliderPoint.y += 10;
        rows.slider = height();
        ui.dropdown("Preferred notification style", {"Round", "Square"}, style);
        rows.dropdown = height();
    });
    app.frame();
    app.frame();
    const auto wide = rows;
    require(style == 1, "Dropdown did not clamp its initial index");

    ImGui::GetIO().DisplaySize.x = 280;
    app.frame();
    app.frame();
    app.centeredPanel();
    require(rows.checks > wide.checks && rows.checks < 3 * wide.checks, "Checkboxes did not wrap into two rows");
    require(rows.choices > wide.choices && rows.choices < 3 * wide.choices, "Choices did not wrap into two rows");
    require(rows.slider > wide.slider, "Slider title did not stack");
    require(rows.dropdown > wide.dropdown, "Dropdown title did not stack");
    app.gesture(lastCheck);
    app.gesture(lastChoice);
    require(notifications && !sound && !badges, "Wrapped checkbox tap missed");
    require(layout == 2, "Wrapped radio tap missed");

    ImGui::GetIO().DisplaySize = {280, 282};
    app.frame();
    app.frame();
    require(test::visibleWindow().Contains(sliderPoint), "Slider not visible before swipe");
    const float before = opacity;
    app.gesture(sliderPoint, {0, -190});
    require(scrollY > 0, "Swipe past the header did not scroll the page");
    require(opacity == before, "A vertical swipe changed the slider");
}
