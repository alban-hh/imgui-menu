#pragma once

#include <initializer_list>
#include <utility>

namespace shell::ui {

struct Rect;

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
    bool isDraggingSlider() const { return sliderActive; }

private:
    bool sliderActive = false;
    Rect row(float height);
    float span() const;
    bool swiping;
    float spacing;
    float inset;
};

}
