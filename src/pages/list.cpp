#include "pages/pages.hpp"

#include <shell/profiles.hpp>

#include "theme/icons.hpp"

namespace shell {

Menu::Menu(bool withDefaults) {
    if (!withDefaults)
        return;

    if (config::showESP)
        addPage(Tab::ESP, pages::esp, ui::icon::eye);
    if (config::showAimbot)
        addPage(Tab::Aimbot, pages::aimbot, ui::icon::aim);
    if (config::showMods)
        addPage(Tab::Mods, pages::mods, ui::icon::mods);
    if (config::showSettings)
        addPage(Tab::Settings, pages::settings, ui::icon::gear);
    if (config::showProfiles)
        addPage("Profiles", Profiles{}, ui::icon::user);

    selectPage(Tab::Aimbot);
}

}
