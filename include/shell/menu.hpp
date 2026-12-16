#pragma once

#include <imgui.h>
#include <shell/config.hpp>
#include <shell/login.hpp>

namespace shell {

void setup(float scale = 1.0f);

enum class Tab { ESP, Aimbot, Mods, Settings };

struct Options {
    bool aimbot = true;
    bool aimLock = false;
    bool showFov = true;
    bool ignoreKnocked = true;
    int target = 1;
    float fov = 45;
    float distance = 192;
    float speed = 0.6f;
    float textScale = 1;

    bool esp = true;
    bool boxes = true;
    bool names = true;
    bool health = false;
    int boxStyle = 0;
    float lineWidth = 1.5f;
    float espDistance = 250;

    bool crosshair = false;
    int reticle = 0;
    float radius = 8;
    float thickness = 2;
    bool centerDot = true;
    bool outline = false;

    bool tabIcons = false;
    bool showGame = true;
    bool lockPosition = false;
    float opacity = 100;
};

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
    void page(float spacing);
};

}
