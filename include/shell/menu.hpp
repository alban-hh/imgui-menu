#pragma once

#include <imgui.h>
#include <shell/config.hpp>
#include <shell/login.hpp>
#include <shell/options.hpp>

namespace shell {

void setup(float scale = 1.0f);

class Menu {
public:
    void draw(ImVec2 topLeftInset = {}, ImVec2 bottomRightInset = {});

    Options options;
    Tab tab = Tab::Aimbot;
    bool open = true;
    bool showLogin = config::showLogin;

private:
    Login login;
    bool minimized = false;
    ImVec2 anchor = {0.5f, 0.5f};
    bool scrolling = false;
    bool draggingSlider = false;
    float startScroll = 0;
    float contentHeight = 0;

    void header(ImVec2 travel);
    void tabs();
    void updateScroll();
    void content(float spacing);
    void page(float spacing);
};

}
