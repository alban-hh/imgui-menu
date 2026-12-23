#pragma once

#include "theme/theme.hpp"

namespace shell::ui {

struct Rect {
    float x, y, w, h;
    float right() const { return x + w; }
    float center() const { return y + h / 2; }
    ImVec2 min() const { return {x, y}; }
    ImVec2 max() const { return {right(), y + h}; }
};

float width(ImFont* font, const char* text);
void label(ImFont* font, const char* text, float x, float centerY, ImU32 color, const char* end = nullptr);
void labelClipped(ImFont* font, const char* text, float x, float centerY, float maxWidth, ImU32 color);
void symbol(const char* icon, float x, float centerY, float size, ImU32 color);
void fill(Rect rect, ImU32 color, float radius = 0, ImDrawFlags corners = 0);
bool hit(Rect rect, const char* id);
float ease(bool on, int slot = 0);
ImU32 mix(ImU32 from, ImU32 to, float amount);

}
