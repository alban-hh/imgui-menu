#include <shell/menu.hpp>
#include <imgui_internal.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        const auto size = ImGui::GetIO().DisplaySize;
        std::fprintf(stderr, "%.0fx%.0f: %s\n", size.x, size.y, message);
        std::exit(EXIT_FAILURE);
    }
}

ImRect visibleWindow(const char* name) {
    const auto* window = ImGui::FindWindowByName(name);
    require(window && window->Active && !window->Hidden, name);
    const auto* data = ImGui::GetDrawData();
    require(data && data->Valid && data->TotalVtxCount > 0, "Empty render");
    return window->Rect();
}

void exercise(ImVec2 size, ImVec2 start, ImVec2 end, float scale, float density,
              ImGuiMouseSource source = ImGuiMouseSource_TouchScreen) {
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = size;
    io.DisplayFramebufferScale = {density, density};
    shell::setup(scale);
    require(io.Fonts->Build(), "Font atlas failed");
    shell::Menu menu;

    const auto frame = [&] {
        ImGui::NewFrame();
        menu.draw(start, end);
        ImGui::Render();
    };
    const auto tap = [&](ImVec2 point) {
        io.AddMouseSourceEvent(source);
        io.AddMousePosEvent(point.x, point.y);
        io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
        frame();
        io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
        frame();
        frame();
        frame();
    };

    frame();
    frame();
    const auto panel = visibleWindow("##Menu");
    require(panel.Min.x >= start.x && panel.Min.y >= start.y &&
            panel.Max.x <= size.x - end.x && panel.Max.y <= size.y - end.y,
            "Menu exceeds safe area");
    const auto center = panel.GetCenter();
    require(std::abs(center.x - (size.x + start.x - end.x) / 2) <= 1 &&
            std::abs(center.y - (size.y + start.y - end.y) / 2) <= 1,
            "Menu is off center");

    require(menu.tab == shell::Tab::Aimbot, "Unexpected initial tab");
    const float tabY = panel.Min.y + 76 * scale;
    tap({panel.Min.x + panel.GetWidth() / 8, tabY});
    require(menu.tab == shell::Tab::ESP, "ESP tap failed");
    tap({panel.Min.x + panel.GetWidth() * 3 / 8, tabY});
    require(menu.tab == shell::Tab::Aimbot, "Aimbot tap failed");
    tap({panel.Max.x - 24 * scale, panel.Min.y + 26 * scale});
    tap(visibleWindow("##Launcher").GetCenter());
    visibleWindow("##Menu");
    ImGui::DestroyContext();
}
}

int main() {
    IMGUI_CHECKVERSION();
    exercise({900, 600}, {}, {}, 1, 1, ImGuiMouseSource_Mouse);
    exercise({390, 844}, {0, 47}, {0, 34}, 1, 3);
    exercise({844, 390}, {47, 0}, {47, 21}, 1, 3);
    exercise({1080, 2400}, {0, 96}, {0, 72}, 3, 1);
    exercise({1280, 720}, {80, 0}, {0, 44}, 2, 1);
}
