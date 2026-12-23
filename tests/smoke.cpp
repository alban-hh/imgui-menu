#include "harness.hpp"

#include <shell/config.hpp>

void checkPages();
void checkProfiles();
void checkFlow();
void checkDesktop();
void checkWindow();

namespace {
using namespace test;

void checkLogin(Harness& app) {
    require(app.menu.showLogin, "Login did not open");
    const auto login = app.centeredPanel();
    const float x = login.GetCenter().x;
    if (app.desktop()) {
        auto& io = ImGui::GetIO();
        app.gesture({x, login.Min.y + 129 * app.scale});
        const auto username = ImGui::GetActiveID();
        require(io.WantTextInput && ImGui::GetInputTextState(username), "Username focus failed");
        io.AddInputCharactersUTF8("demo");
        app.frame();

        app.gesture({x, login.Min.y + 197 * app.scale});
        const auto password = ImGui::GetActiveID();
        const auto* field = ImGui::GetInputTextState(password);
        require(io.WantTextInput && password != username && field, "Password focus failed");
        require(field->Flags & ImGuiInputTextFlags_Password, "Password is not masked");
        io.AddInputCharactersUTF8("sample");
        app.frame();
    }
    app.gesture({x, login.Max.y - 35 * app.scale});
}

void checkNavigation(Harness& app, const ImRect& panel) {
    require(app.menu.tab == shell::Tab::Aimbot, "Unexpected initial tab");
    const float tabY = panel.Min.y + 64 * app.scale;
    app.gesture({panel.Min.x + panel.GetWidth() / 8, tabY});
    require(app.menu.tab == shell::Tab::ESP, "ESP tap failed");
    if (app.desktop()) {
        const float right = panel.Max.x - 12;
        const float left = right - 185;
        const auto selectStyle = [&](int row, float x, const char* error) {
            app.gesture({panel.Max.x - 80, panel.Min.y + 185});
            app.gesture({x, panel.Min.y + 274 + (row - 1) * 44});
            require(app.menu.options.boxStyle == row, error);
        };
        selectStyle(1, panel.Max.x - 80, "Dropdown selection failed");
        selectStyle(2, left + 5, "Dropdown left edge missed Filled");
        selectStyle(0, right - 5, "Dropdown right edge missed Outline");
        selectStyle(1, left + 5, "Dropdown left edge missed Corners");
    }
    app.gesture({panel.Min.x + panel.GetWidth() * 3 / 8, tabY});
    require(app.menu.tab == shell::Tab::Aimbot, "Aimbot tap failed");
}

void checkControls(Harness& app, const ImRect& panel) {
    const auto initial = app.menu.options;
    const auto& options = app.menu.options;
    const float left = panel.Min.x;
    const float body = panel.Min.y + 84;
    app.gesture({left + 36, body + 21});
    require(options.aimbot != initial.aimbot, "Toggle did not change");
    app.gesture({left + 36, body + 61});
    require(options.aimLock != initial.aimLock, "Checkbox did not change");
    app.gesture({left + 36, body + 99});
    require(options.target == 0, "Head selection failed");
    app.gesture({left + 90, body + 174}, {160, 0});
    require(options.fov > 90 && options.fov < 180, "Field of view drag failed");

    app.gesture({left + panel.GetWidth() * 7 / 8, panel.Min.y + 64});
    require(app.menu.tab == shell::Tab::Settings, "Settings tap failed");
    app.gesture({panel.GetCenter().x, body + 192});
    require(options.aimbot == initial.aimbot && options.aimLock == initial.aimLock &&
            options.target == initial.target && options.fov == initial.fov,
            "Reset failed to restore defaults");
}

void checkWindowActions(Harness& app) {
    if (app.desktop()) {
        const auto panel = visibleWindow();
        app.gesture({panel.GetCenter().x, panel.Min.y + 22}, {40, 20});
        const auto moved = visibleWindow();
        require(std::abs(moved.Min.x - panel.Min.x - 40) <= 1 &&
                std::abs(moved.Min.y - panel.Min.y - 20) <= 1, "Header drag failed");
    }

    const auto panel = visibleWindow();
    const ImVec2 fold(panel.Min.x + 22 * app.scale, panel.Min.y + 22 * app.scale);
    app.gesture(fold);
    require(visibleWindow().GetHeight() <= 45 * app.scale, "Collapse failed");
    app.gesture(fold);
    require(visibleWindow().GetHeight() > 45 * app.scale, "Expand failed");
    app.gesture({panel.Max.x - 22 * app.scale, panel.Min.y + 22 * app.scale});
    app.gesture(visibleWindow("##Launcher").GetCenter());
    visibleWindow();
}

void exercise(Harness app) {
    if constexpr (shell::config::showLogin)
        checkLogin(app);
    require(!app.menu.showLogin, "Main menu did not open");
    const auto panel = app.centeredPanel();
    using namespace shell::config;
    if (app.menu.pageCount() == 4 && showESP && showAimbot && showMods && showSettings && !tabIcons) {
        checkNavigation(app, panel);
        if (app.desktop())
            checkControls(app, panel);
    } else {
        const auto checkPage = [&](const char* name, bool enabled) {
            require(app.menu.selectPage(name) == enabled, name);
            app.frame();
            app.frame();
            visibleWindow();
        };
        checkPage("ESP", showESP);
        checkPage("Aimbot", showAimbot);
        checkPage("Mods", showMods);
        checkPage("Settings", showSettings);
        checkPage("Profiles", showProfiles);
    }
    checkWindowActions(app);
}
}

int main() {
    IMGUI_CHECKVERSION();
    checkPages();
    checkProfiles();
    checkFlow();
    checkDesktop();
    checkWindow();
    exercise({{900, 600}, {}, {}, 1, 1, ImGuiMouseSource_Mouse});
    exercise({{320, 568}, {}, {}, 1, 2});
    exercise({{667, 356}, {}, {}, 1, 2});
    exercise({{390, 844}, {0, 47}, {0, 34}, 1, 3});
    exercise({{844, 390}, {47, 0}, {47, 21}, 1, 3});
    exercise({{1080, 2400}, {0, 96}, {0, 72}, 3, 1});
    exercise({{1280, 720}, {80, 0}, {0, 44}, 2, 1});
}
