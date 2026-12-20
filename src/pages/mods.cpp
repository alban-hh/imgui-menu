#include "pages/pages.hpp"

namespace shell::pages {

void mods(ui::Controls& controls, Menu& menu) {
    auto& options = menu.options;
    controls.toggle("Custom crosshair", options.crosshair);
    controls.checks({{"Center dot", &options.centerDot}, {"Outline", &options.outline}});
    controls.choices({"Cross", "Circle", "Dot"}, options.reticle);
    if (controls.section("Crosshair settings")) {
        controls.slider("Radius", options.radius, 2, 32, 1, "%.0f px");
        controls.slider("Thickness", options.thickness, 1, 8, 1, "%.0f px");
    }
}

}
