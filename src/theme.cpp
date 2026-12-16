#include <shell/menu.hpp>

#include "theme.hpp"
#include "font_data.hpp"

#include <algorithm>

namespace shell {

void setup(float scale) {
    ImGuiIO& io = ImGui::GetIO();
    ui::theme.scale = std::max(scale, 0.5f);
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.RasterizerDensity = std::max(io.DisplayFramebufferScale.x, 1.0f);
    config.OversampleH = 2;

    auto load = [&](auto& bytes, float size, const ImWchar* ranges = nullptr) {
        return io.Fonts->AddFontFromMemoryTTF(bytes, sizeof(bytes), ui::px(size), &config, ranges);
    };
    static const ImWchar symbols[] = {
        0xf00c, 0xf00d, 0xf013, 0xf013, 0xf023, 0xf023, 0xf054, 0xf054,
        0xf05b, 0xf05b, 0xf06e, 0xf06e, 0xf070, 0xf070, 0xf078, 0xf078, 0xf11b, 0xf11b,
        0xf2ea, 0xf2ea, 0xf5fd, 0xf5fd, 0
    };
    ui::theme.body = load(interRegular, 18);
    ui::theme.bold = load(interBold, 18);
    ui::theme.title = load(interBold, 21);
    ui::theme.symbols = load(icons, 18, symbols);
}

}
