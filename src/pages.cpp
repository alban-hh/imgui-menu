#include <shell/menu.hpp>

#include "ui/controls.hpp"

namespace shell {

void Menu::page(float spacing) {
    ui::Controls controls(scrolling, spacing);
    auto& o = options;
    switch (tab) {
    case Tab::Aimbot:
        controls.toggle("Aimbot", o.aimbot);
        controls.checks({{"Aim lock", &o.aimLock}, {"Show FOV", &o.showFov}, {"Ignore knocked", &o.ignoreKnocked}});
        controls.choices({"Head", "Neck", "Body", "Nearest"}, o.target);
        if (controls.section("Settings")) {
            controls.slider("FOV", o.fov, 0, 180, 1, u8"%.1f\u00b0");
            controls.slider("Max distance", o.distance, 0, 300, 1, "%.0f m");
            controls.slider("Speed", o.speed, 0, 2, 0.1f, u8"%.1f\u00d7");
            controls.slider("ESP text scale", o.textScale, 0.5f, 2.f, 0.1f, u8"%.1f\u00d7");
        }
        break;
    case Tab::ESP:
        controls.toggle("ESP", o.esp);
        controls.checks({{"Boxes", &o.boxes}, {"Names", &o.names}, {"Health", &o.health}});
        controls.dropdown("Box style", {"Outline", "Corners", "Filled"}, o.boxStyle);
        if (controls.section("Display settings")) {
            controls.slider("Line width", o.lineWidth, 0.5f, 5, 0.5f, "%.1f px");
            controls.slider("Max distance", o.espDistance, 0, 500, 5, "%.0f m");
            controls.slider("ESP text scale", o.textScale, 0.5f, 2.f, 0.1f, u8"%.1f\u00d7");
        }
        break;
    case Tab::Mods:
        controls.toggle("Custom crosshair", o.crosshair);
        controls.checks({{"Center dot", &o.centerDot}, {"Outline", &o.outline}});
        controls.choices({"Cross", "Circle", "Dot"}, o.reticle);
        if (controls.section("Crosshair settings")) {
            controls.slider("Radius", o.radius, 2, 32, 1, "%.0f px");
            controls.slider("Thickness", o.thickness, 1, 8, 1, "%.0f px");
        }
        break;
    case Tab::Settings:
        controls.toggle("Show game name", o.showGame);
        controls.toggle("Show tab icons", o.tabIcons);
        controls.toggle("Lock menu position", o.lockPosition);
        controls.slider("Opacity", o.opacity, 50, 100, 1, "%.0f%%");
        ImGui::Dummy({0, ui::px(16)});
        if (controls.button("Reset defaults", ui::icon::reset)) {
            options = {};
            anchor = {0.5f, 0.5f};
        }
        break;
    }
    draggingSlider = controls.sliderActive;
    ImGui::Dummy({0, ui::px(8)});
}

}
