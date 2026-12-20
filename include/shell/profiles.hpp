#pragma once

#include <shell/menu.hpp>

namespace shell {

struct Profiles {
    int profile = 0;
    bool loadOnStartup = true;
    bool theme = true;
    bool position = false;
    bool controls = true;
    int notice = 1;
    float duration = 2.5f;

    void operator()(ui::Controls& ui, Menu&) {
        ui.dropdown("Active profile", {"Default", "Minimal", "Streaming"}, profile);
        ui.toggle("Load on startup", loadOnStartup);

        if (ui.section("Include in profile"))
            ui.checks({{"Theme", &theme}, {"Position", &position}, {"Controls", &controls}});

        if (ui.section("Switch notification")) {
            ui.choices({"Off", "Banner", "Toast"}, notice);
            if (notice != 0)
                ui.slider("Duration", duration, 0.5f, 5, 0.5f, "%.1f s");
        }

        if (ui.button("Reset profile"))
            *this = {};
    }
};

}
