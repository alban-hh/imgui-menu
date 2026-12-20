#include "pages/pages.hpp"

namespace shell::pages {

void aimbot(ui::Controls& controls, Menu& menu) {
    auto& options = menu.options;
    controls.toggle("Aimbot", options.aimbot);
    controls.checks({{"Aim lock", &options.aimLock}, {"Show FOV", &options.showFov}, {"Ignore knocked", &options.ignoreKnocked}});
    controls.choices({"Head", "Neck", "Body", "Nearest"}, options.target);
    if (controls.section("Settings")) {
        controls.slider("FOV", options.fov, 0, 180, 1, u8"%.1f\u00b0");
        controls.slider("Max distance", options.distance, 0, 300, 1, "%.0f m");
        controls.slider("Speed", options.speed, 0, 2, 0.1f, u8"%.1f\u00d7");
        controls.slider("ESP text scale", options.textScale, 0.5f, 2.f, 0.1f, u8"%.1f\u00d7");
    }
}

}
