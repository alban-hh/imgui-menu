#pragma once

#include <shell/config.hpp>

namespace shell {

namespace Tab {
inline constexpr char ESP[] = "ESP";
inline constexpr char Aimbot[] = "Aimbot";
inline constexpr char Mods[] = "Mods";
inline constexpr char Settings[] = "Settings";
}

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

    bool tabIcons = config::tabIcons;
    bool showGame = config::showGame;
    bool lockPosition = false;
    bool alwaysOnTop = false;
    float menuScale = 100;
    float opacity = 100;
};

}
