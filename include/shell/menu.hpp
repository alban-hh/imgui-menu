#pragma once

#include <imgui.h>
#include <shell/config.hpp>
#include <shell/controls.hpp>
#include <shell/login.hpp>
#include <shell/options.hpp>

#include <cstddef>
#include <deque>
#include <functional>
#include <string>

namespace shell {

enum class LayoutMode { Mobile, Desktop, Window };

void setup(float scale = 1.0f, LayoutMode mode = LayoutMode::Mobile);

class Menu {
public:
    using PageDraw = std::function<void(ui::Controls&, Menu&)>;

    explicit Menu(bool withDefaults = true);
    bool addPage(std::string name, PageDraw draw, std::string glyph = {});
    bool selectPage(const std::string& name);
    std::size_t pageCount() const { return pages.size(); }
    void resetDefaults();
    void draw(ImVec2 topLeftInset = {}, ImVec2 bottomRightInset = {});

    Options options;
    std::string tab;
    bool open = true;
    bool showLogin = config::showLogin;

private:
    struct Page {
        std::string name;
        PageDraw draw;
        std::string glyph;
    };
    std::deque<Page> pages;
    float tabScroll = 0;
    float tabDragStart = 0;
    bool tabDragging = false;
    std::string revealedTab;
    int visibleTabs = 0;

    Login login;
    bool minimized = false;
    ImVec2 anchor = {0.5f, 0.5f};
    bool scrolling = false;
    bool scrollStartedInside = false;
    bool draggingSlider = false;
    float startScroll = 0;
    float contentHeight = 0;
    ImVec2 lastViewport = {};
    float previousTravel = -1;

    Page* findPage(const std::string& name);
    void header(ImVec2 travel);
    void tabs(float top);
    void sidebar(ui::Rect area);
    void window(ui::Rect area);
    void body(ui::Rect area, float spacing);
    void updateScroll();
    void content(float spacing);
    void page(float spacing);
};

}
