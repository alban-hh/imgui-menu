#include "harness.hpp"

#include <shell/config.hpp>

#include <algorithm>
#include <functional>

namespace {
using shell::LayoutMode;
using namespace test;
namespace config = shell::config;

struct Probe {
    bool enabled = false;
    float amount = 0;
    float filler = 0;
    float scroll = 0;
    ImRect toggle, slider, button;

    static ImRect last() { return {ImGui::GetItemRectMin(), ImGui::GetItemRectMax()}; }

    void operator()(shell::ui::Controls& ui, shell::Menu&) {
        scroll = ImGui::GetScrollY();
        ui.toggle("Enabled", enabled);
        toggle = last();
        ui.slider("Amount", amount, 0, 100, 1, "%.0f");
        slider = last();
        ui.button("Apply");
        button = last();
        ImGui::Dummy({0, filler});
    }
};

struct Window {
    Probe probe;
    Harness app;

    Window(ImVec2 size, float scale, ImGuiMouseSource source)
        : app({size.x * scale, size.y * scale}, {}, {}, scale, 1, source, LayoutMode::Window) {
        app.menu = shell::Menu(false);
        app.menu.showLogin = false;
        app.menu.addPage("First", std::ref(probe));
        app.menu.addPage("Second", [](shell::ui::Controls&, shell::Menu&) {});
        settle();
    }

    void settle() {
        app.frame();
        app.frame();
    }

    void resize(ImVec2 size) {
        ImGui::GetIO().DisplaySize = size;
        settle();
    }
};

void checkSidebar(float scale) {
    Window window({940, 600}, scale, ImGuiMouseSource_Mouse);
    auto& [probe, app] = window;
    const auto panel = app.centeredPanel();
    require(panel.GetWidth() == 940 * scale && panel.GetHeight() == 600 * scale, "Window layout left a gap around the menu");

    const float side = config::sidebarWidth * scale;
    app.gesture({side / 2, 75 * scale});
    require(app.menu.tab == "Second", "Sidebar did not open the second page");
    app.gesture({side / 2, 31 * scale});
    require(app.menu.tab == "First", "Sidebar did not return to the first page");

    const float row = std::min(940 - config::sidebarWidth - 56, config::contentWidth) * scale;
    require(probe.toggle.Min.x == side + 28 * scale && probe.toggle.GetWidth() == row, "Rows do not start beside the sidebar");
    require(probe.slider.Max.x == probe.toggle.Max.x && probe.slider.GetWidth() == 320 * scale, "Slider is not aligned to the right");
    require(probe.button.Min.x == probe.toggle.Min.x && probe.button.GetWidth() < row / 2, "Button stretched across a wide row");
    app.gesture({probe.toggle.Max.x - 20 * scale, probe.toggle.GetCenter().y});
    require(probe.enabled, "Switch did not toggle");

    auto& io = ImGui::GetIO();
    const auto middle = probe.slider.GetCenter();
    io.AddMousePosEvent(middle.x, middle.y);
    app.frame();
    io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
    window.settle();
    require(probe.amount > 40 && probe.amount < 60, "Slider waited for a drag");
    io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
    window.settle();
}

void checkResize() {
    Window window({940, 600}, 1, ImGuiMouseSource_Mouse);
    auto& [probe, app] = window;
    window.resize({1600, 900});
    require(probe.toggle.GetWidth() == config::contentWidth, "Rows grew past the content width");
    if constexpr (config::sidebarWidth > 0) {
        const float spare = (1600 - config::sidebarWidth - config::contentWidth - 56) / 2;
        require(probe.toggle.Min.x == spare + config::sidebarWidth + 28 && probe.toggle.Max.x == 1600 - spare - 28,
                "Wide window did not center the sidebar and the page");
        app.gesture({spare + config::sidebarWidth / 2, 75});
        require(app.menu.tab == "Second", "Centered sidebar did not open the second page");
        app.gesture({spare / 2, 31});
        require(app.menu.tab == "Second", "Empty side of the sidebar opened a page");
        app.gesture({spare + config::sidebarWidth / 2, 31});
        require(app.menu.tab == "First", "Centered sidebar did not return to the first page");
    }

    window.resize({480, 600});
    const auto panel = app.centeredPanel();
    require(panel.GetWidth() == 480 && probe.toggle.Min.x == 12 && probe.toggle.GetWidth() == 456, "Narrow window kept the sidebar");
    app.gesture({360, 20});
    require(app.menu.tab == "Second", "Narrow window did not fall back to tabs");

    app.menu.open = false;
    window.settle();
    const auto* closed = ImGui::FindWindowByName("##Menu");
    require(!closed->Active && !ImGui::FindWindowByName("##Launcher"), "Closed window layout still drew");
}

void checkScroll(ImGuiMouseSource source) {
    Window window({940, 600}, 1, source);
    auto& [probe, app] = window;
    probe.filler = 900;
    window.settle();
    app.gesture({600, 500}, {0, -200});
    if (source == ImGuiMouseSource_TouchScreen) {
        require(probe.scroll > 0, "Swipe did not scroll the window layout");
        return;
    }
    require(probe.scroll == 0, "Dragging with the mouse scrolled the page");
    ImGui::GetIO().AddMouseWheelEvent(0, -2);
    window.settle();
    require(probe.scroll > 0, "Wheel did not scroll the page");
}

void checkEnter(LayoutMode mode, float username) {
    Harness app({900, 600}, {}, {}, 1, 1, ImGuiMouseSource_Mouse, mode);
    app.menu.showLogin = true;
    app.frame();
    app.frame();
    const auto panel = app.centeredPanel();
    app.gesture({panel.GetCenter().x, panel.Min.y + username});
    auto& io = ImGui::GetIO();
    require(io.WantTextInput, "Username focus failed");
    io.AddInputCharactersUTF8("demo");
    app.frame();
    io.AddKeyEvent(ImGuiKey_Enter, true);
    app.frame();
    io.AddKeyEvent(ImGuiKey_Enter, false);
    app.frame();
    if (mode == LayoutMode::Mobile)
        require(app.menu.showLogin, "Enter submitted the login on mobile");
    else
        require(!app.menu.showLogin, "Enter did not continue past the login");
}

void checkBuiltIn() {
    checkEnter(LayoutMode::Window, 264);
    checkEnter(LayoutMode::Desktop, 140);
    checkEnter(LayoutMode::Mobile, 140);

    Harness app({940, 600}, {}, {}, 1, 1, ImGuiMouseSource_Mouse, LayoutMode::Window);
    app.menu.showLogin = true;
    app.frame();
    app.frame();
    const auto login = app.centeredPanel();
    require(login.GetWidth() == 940 && login.GetHeight() == 600, "Window login left a gap around the menu");
    app.gesture({470, 432});
    require(!app.menu.showLogin, "Window login did not continue");

    const auto checkPage = [&](const char* name, bool enabled) {
        require(app.menu.selectPage(name) == enabled, name);
        app.frame();
        app.frame();
        visibleWindow();
    };
    checkPage("ESP", config::showESP);
    checkPage("Aimbot", config::showAimbot);
    checkPage("Mods", config::showMods);
    checkPage("Settings", config::showSettings);
    checkPage("Profiles", config::showProfiles);
}
}

void checkWindow() {
    if constexpr (config::sidebarWidth > 0) {
        checkSidebar(1);
        checkSidebar(2);
    }
    checkResize();
    checkScroll(ImGuiMouseSource_Mouse);
    checkScroll(ImGuiMouseSource_TouchScreen);
    checkBuiltIn();
}
