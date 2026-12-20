#include "harness.hpp"

#include <shell/profiles.hpp>

namespace {
using shell::LayoutMode;
using namespace test;

struct Metrics {
    float width, height, slider;
};

Metrics measure(LayoutMode mode, float scale = 1, ImVec2 size = {900, 600}) {
    Harness app({size.x * scale, size.y * scale}, {}, {}, scale, 1, ImGuiMouseSource_Mouse, mode);
    app.menu = shell::Menu(false);
    app.menu.showLogin = false;
    app.menu.options.tabIcons = true;
    app.menu.addPage("Profiles", shell::Profiles{});
    app.frame();
    app.frame();
    const auto panel = app.centeredPanel();
    Metrics result{panel.GetWidth() / scale, panel.GetHeight() / scale, 0};
    if (size.x < 468)
        return result;

    const ImVec2 fold{panel.Min.x + 22 * scale, panel.Min.y + 22 * scale};
    app.gesture(fold);
    require(visibleWindow().GetHeight() < panel.GetHeight() / 2, "Panel did not fold");
    app.gesture(fold);
    require(visibleWindow().GetHeight() == panel.GetHeight(), "Panel did not expand");

    app.gesture({panel.Min.x + 30 * scale, panel.Max.y - 0.27f * panel.GetHeight()});
    const auto shorter = visibleWindow();
    result.slider = (panel.GetHeight() - shorter.GetHeight()) / scale;
    require(result.slider > 0, "Off did not hide the duration slider");
    app.gesture({shorter.GetCenter().x, shorter.Max.y - 32 * scale});
    require(visibleWindow().GetHeight() == panel.GetHeight(), "Reset did not restore the slider");
    return result;
}
}

void checkDesktop() {
    const auto mobile = measure(LayoutMode::Mobile);
    require(mobile.width == 468 && mobile.height == 412, "Mobile profile dimensions changed");
    const auto desktop = measure(LayoutMode::Desktop);
    require(desktop.width > 540 && desktop.height > 460, "Desktop panel is too small");
    require(desktop.slider > mobile.slider, "Desktop controls did not gain vertical space");

    const auto scaled = measure(LayoutMode::Desktop, 2);
    require(std::abs(scaled.width - desktop.width) < 1 && std::abs(scaled.height - desktop.height) < 5,
            "High DPI changed the logical desktop layout");
    const auto phone = measure(LayoutMode::Mobile, 1, {320, 568});
    const auto compact = measure(LayoutMode::Desktop, 1, {320, 568});
    require(compact.width == phone.width && compact.height == phone.height, "Narrow desktop did not fall back");

    Harness laptop({900, 600}, {}, {}, 1, 1, ImGuiMouseSource_TouchScreen, LayoutMode::Desktop);
    laptop.menu.showLogin = true;
    laptop.frame();
    const auto login = laptop.centeredPanel();
    require(login.GetWidth() == 456 && login.GetHeight() == 352, "Desktop login dimensions changed");
    laptop.gesture({login.GetCenter().x, login.Max.y - 34});
    require(!laptop.menu.showLogin, "Desktop login did not accept touch");
}
