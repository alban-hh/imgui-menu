#pragma once

#include "theme.hpp"

#include <initializer_list>
#include <utility>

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
void symbol(const char* icon, float x, float centerY, float size, ImU32 color);
void fill(Rect rect, ImU32 color, float radius = 0, ImDrawFlags corners = 0);
bool hit(Rect rect, const char* id);

class Controls {
public:
    Controls(bool swiping, float spacing);

    void toggle(const char* title, bool& value);
    void checks(std::initializer_list<std::pair<const char*, bool*>> items);
    void choices(std::initializer_list<const char*> items, int& index);
    bool section(const char* title);
    void slider(const char* title, float& value, float low, float high, float step, const char* format);
    void dropdown(const char* title, std::initializer_list<const char*> items, int& index);
    bool button(const char* title, const char* glyph = nullptr);

    bool sliderActive = false;

private:
    Rect row(float height);
    bool swiping;
    float spacing;
    float inset;
};

}
