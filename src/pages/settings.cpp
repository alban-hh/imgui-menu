#include "pages/pages.hpp"

#include "theme/theme.hpp"

namespace shell::pages {

void settings(ui::Controls& controls, Menu& menu) {
    auto& options = menu.options;
    controls.toggle("Show game name", options.showGame);
    controls.toggle("Show tab icons", options.tabIcons);
    controls.toggle("Lock menu position", options.lockPosition);
    controls.slider("Opacity", options.opacity, 50, 100, 1, "%.0f%%");
    ImGui::Dummy({0, ui::px(16)});
    if (controls.button("Reset defaults", ui::icon::reset))
        menu.resetDefaults();
}

}
