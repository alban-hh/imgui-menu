#pragma once

#include <shell/menu.hpp>
#include <imgui_internal.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace test {

inline void require(bool condition, const char* message) {
    if (condition)
        return;
    const auto size = ImGui::GetIO().DisplaySize;
    std::fprintf(stderr, "%.0fx%.0f: %s\n", size.x, size.y, message);
    std::exit(EXIT_FAILURE);
}

inline ImRect visibleWindow(const char* name = "##Menu") {
    const auto* window = ImGui::FindWindowByName(name);
    require(window && window->Active && !window->Hidden, name);
    const auto* data = ImGui::GetDrawData();
    require(data && data->Valid && data->TotalVtxCount > 0, "Empty render");
    return window->Rect();
}

struct Harness {
    shell::Menu menu;
    const ImVec2 start, end;
    const float scale;
    const ImGuiMouseSource source;

    Harness(ImVec2 size, ImVec2 start, ImVec2 end, float scale, float density,
            ImGuiMouseSource source = ImGuiMouseSource_TouchScreen,
            shell::LayoutMode mode = shell::LayoutMode::Mobile)
        : start(start), end(end), scale(scale), source(source) {
        ImGui::CreateContext();
        auto& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.DisplaySize = size;
        io.DisplayFramebufferScale = {density, density};
        shell::setup(scale, mode);
        require(io.Fonts->Build(), "Font atlas failed");
        frame();
        frame();
    }

    Harness(const Harness&) = delete;
    Harness& operator=(const Harness&) = delete;
    ~Harness() { ImGui::DestroyContext(); }

    bool desktop() const { return source == ImGuiMouseSource_Mouse; }

    void frame() {
        ImGui::NewFrame();
        menu.draw(start, end);
        ImGui::Render();
    }

    void gesture(ImVec2 point, ImVec2 delta = {}) {
        auto& io = ImGui::GetIO();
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
    }

    ImRect centeredPanel() const {
        const auto size = ImGui::GetIO().DisplaySize;
        const auto rect = visibleWindow();
        require(rect.Min.x >= start.x && rect.Min.y >= start.y &&
                rect.Max.x <= size.x - end.x && rect.Max.y <= size.y - end.y,
                "Menu exceeds safe area");
        const auto center = rect.GetCenter();
        require(std::abs(center.x - (size.x + start.x - end.x) / 2) <= 1 &&
                std::abs(center.y - (size.y + start.y - end.y) / 2) <= 1,
                "Menu is off center");
        return rect;
    }
};

}
