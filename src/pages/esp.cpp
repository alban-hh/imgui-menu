#include "pages/pages.hpp"

namespace shell::pages {

void esp(ui::Controls& controls, Menu& menu) {
    auto& options = menu.options;
    controls.toggle("ESP", options.esp);
    controls.checks({{"Boxes", &options.boxes}, {"Names", &options.names}, {"Health", &options.health}});
    controls.dropdown("Box style", {"Outline", "Corners", "Filled"}, options.boxStyle);
    if (controls.section("Display settings")) {
        controls.slider("Line width", options.lineWidth, 0.5f, 5, 0.5f, "%.1f px");
        controls.slider("Max distance", options.espDistance, 0, 500, 5, "%.0f m");
        controls.slider("ESP text scale", options.textScale, 0.5f, 2.f, 0.1f, u8"%.1f\u00d7");
    }
}

}
