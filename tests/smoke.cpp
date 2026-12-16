#include <shell/config.hpp>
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
    const auto gesture = [&](ImVec2 point, ImVec2 delta = {}) {
        io.AddMouseSourceEvent(source);
        io.AddMousePosEvent(point.x, point.y);
        frame();
        io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
        frame();
        if (delta.x != 0 || delta.y != 0) {
            io.AddMousePosEvent(point.x + delta.x, point.y + delta.y);
            frame();
        }
        io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
        frame();
        frame();
        frame();
    };

    const auto centeredPanel = [&] {
        const auto rect = visibleWindow("##Menu");
        require(rect.Min.x >= start.x && rect.Min.y >= start.y &&
                rect.Max.x <= size.x - end.x && rect.Max.y <= size.y - end.y,
                "Menu exceeds safe area");
        const auto center = rect.GetCenter();
        require(std::abs(center.x - (size.x + start.x - end.x) / 2) <= 1 &&
                std::abs(center.y - (size.y + start.y - end.y) / 2) <= 1,
                "Menu is off center");
        return rect;
    };

    frame();
    frame();
    if constexpr (shell::config::showLogin) {
        require(menu.showLogin, "Login did not open");
        const auto login = centeredPanel();
        const float x = login.GetCenter().x;
        if (source == ImGuiMouseSource_Mouse) {
            gesture({x, login.Min.y + 129 * scale});
            const auto username = ImGui::GetActiveID();
            require(io.WantTextInput && ImGui::GetInputTextState(username), "Username focus failed");
            io.AddInputCharactersUTF8("demo");
            frame();

            gesture({x, login.Min.y + 197 * scale});
            const auto password = ImGui::GetActiveID();
            const auto* field = ImGui::GetInputTextState(password);
            require(io.WantTextInput && password != username && field, "Password focus failed");
            require(field->Flags & ImGuiInputTextFlags_Password, "Password is not masked");
            io.AddInputCharactersUTF8("sample");
            frame();
        }
        gesture({x, login.Max.y - 35 * scale});
    }
    require(!menu.showLogin, "Main menu did not open");
    const auto panel = centeredPanel();
    const auto center = panel.GetCenter();

    require(menu.tab == shell::Tab::Aimbot, "Unexpected initial tab");
    const float tabY = panel.Min.y + 64 * scale;
    gesture({panel.Min.x + panel.GetWidth() / 8, tabY});
    require(menu.tab == shell::Tab::ESP, "ESP tap failed");
    if (source == ImGuiMouseSource_Mouse) {
        gesture({panel.Max.x - 80, panel.Min.y + 185});
        gesture({panel.Max.x - 80, panel.Min.y + 274});
        require(menu.options.boxStyle == 1, "Dropdown selection failed");
    }
    gesture({panel.Min.x + panel.GetWidth() * 3 / 8, tabY});
    require(menu.tab == shell::Tab::Aimbot, "Aimbot tap failed");

    if (source == ImGuiMouseSource_Mouse) {
        const auto initial = menu.options;
        const auto& options = menu.options;
        const float left = panel.Min.x;
        const float body = panel.Min.y + 84;
        gesture({left + 36, body + 21});
        require(options.aimbot != initial.aimbot, "Toggle did not change");
        gesture({left + 36, body + 61});
        require(options.aimLock != initial.aimLock, "Checkbox did not change");
        gesture({left + 36, body + 99});
        require(options.target == 0, "Head selection failed");
        gesture({left + 90, body + 174}, {160, 0});
        require(options.fov > 90 && options.fov < 180, "Field of view drag failed");

        gesture({left + panel.GetWidth() * 7 / 8, tabY});
        require(menu.tab == shell::Tab::Settings, "Settings tap failed");
        gesture({center.x, body + 192});
        require(options.aimbot == initial.aimbot && options.aimLock == initial.aimLock &&
                options.target == initial.target && options.fov == initial.fov,
                "Reset failed to restore defaults");

        gesture({center.x, panel.Min.y + 22}, {40, 20});
        const auto moved = visibleWindow("##Menu");
        require(std::abs(moved.Min.x - left - 40) <= 1 &&
                std::abs(moved.Min.y - panel.Min.y - 20) <= 1, "Header drag failed");
    }

    const auto current = visibleWindow("##Menu");
    const ImVec2 fold(current.Min.x + 22 * scale, current.Min.y + 22 * scale);
    gesture(fold);
    require(visibleWindow("##Menu").GetHeight() <= 45 * scale, "Collapse failed");
    gesture(fold);
    require(visibleWindow("##Menu").GetHeight() > 45 * scale, "Expand failed");
    gesture({current.Max.x - 22 * scale, current.Min.y + 22 * scale});
    gesture(visibleWindow("##Launcher").GetCenter());
    visibleWindow("##Menu");
    ImGui::DestroyContext();
}
}

int main() {
    IMGUI_CHECKVERSION();
    exercise({900, 600}, {}, {}, 1, 1, ImGuiMouseSource_Mouse);
    exercise({320, 568}, {}, {}, 1, 2);
    exercise({667, 356}, {}, {}, 1, 2);
    exercise({390, 844}, {0, 47}, {0, 34}, 1, 3);
    exercise({844, 390}, {47, 0}, {47, 21}, 1, 3);
    exercise({1080, 2400}, {0, 96}, {0, 72}, 3, 1);
    exercise({1280, 720}, {80, 0}, {0, 44}, 2, 1);
}
