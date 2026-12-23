#include <shell/menu.hpp>

#include "theme/theme.hpp"
#include "font_data.hpp"

#include <algorithm>

namespace shell {

void setup(float scale, LayoutMode mode) {
    ImGuiIO& io = ImGui::GetIO();
    ui::theme.scale = std::max(scale, 0.5f);
    ui::theme.desktop = mode != LayoutMode::Mobile;
    ui::theme.window = mode == LayoutMode::Window;
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.RasterizerDensity = std::max(io.DisplayFramebufferScale.x, 1.0f);
    config.OversampleH = 2;

    auto load = [&](auto& bytes, float size, const ImWchar* ranges = nullptr) {
        return io.Fonts->AddFontFromMemoryTTF(bytes, sizeof(bytes), ui::px(size), &config, ranges);
    };

    ui::theme.body = load(interRegular, 18);
    ui::theme.bold = load(interBold, 18);
    ui::theme.title = load(interBold, 21);
    ui::theme.symbols = load(icons, 18, ui::icon::glyphRanges);
}

}
