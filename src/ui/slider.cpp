#include "ui/controls.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace shell::ui {

void Controls::slider(const char* title, float& value, float low, float high, float step, const char* format) {
    if (high <= low || step <= 0)
        return;
    char text[64];
    const auto formatValue = [&](float number) {
        std::snprintf(text, sizeof text, format, number);
        return width(theme.bold, text);
    };
    const float available = span();
    const float gap = px(12, 16);
    const float inlineSpace = available - width(theme.body, title) - gap;
    const float minimum = std::max(px(104), std::max(formatValue(low), formatValue(high)) + px(20));
    const bool stacked = inlineSpace < minimum;
    if (stacked) {
        const auto heading = row(26);
        labelClipped(theme.body, title, heading.x, heading.center(), heading.w, color::text);
    }
    const Rect r = row(36);
    const bool trailing = theme.window && !stacked;
    const float trackWidth = stacked ? r.w : std::clamp(trailing ? fieldWidth(r.w) : r.w - px(122, 138), minimum, inlineSpace);
    const float height = std::min(px(28, 32), r.h - px(5));
    const Rect track{trailing ? r.right() - trackWidth : r.x, r.center() - height / 2, trackWidth, height};
    const bool tapped = hit({track.x, r.y, trackWidth, r.h}, title);
    const bool mouse = theme.window && ImGui::GetIO().MouseSource == ImGuiMouseSource_Mouse;
    const bool dragging = ImGui::IsItemActive() && (mouse || ImGui::IsMouseDragging(0, px(5)));
    // mos e leviz sliderin kur ben scroll
    if (!swiping && (tapped || dragging)) {
        sliderActive |= dragging;
        float t = std::clamp((ImGui::GetMousePos().x - track.x) / track.w, 0.f, 1.f);
        value = std::clamp(low + std::round(t * (high - low) / step) * step, low, high);
    }

    const float t = std::clamp((value - low) / (high - low), 0.f, 1.f);
    const float grab = px(5);
    const float x = track.x + (track.w - grab) * t;
    const auto ink = ImGui::IsItemHovered() || dragging ? color::hover : color::accent;
    fill(track, color::track, 3);
    fill({track.x, track.y, x - track.x + grab, track.h}, color::tint, 3);

    const float textWidth = std::min(formatValue(value), track.w - px(8));
    const float center = track.x + track.w / 2;
    const bool behindText = std::abs(x + grab / 2 - center) < textWidth / 2 + px(5);
    fill({x, track.y, grab, track.h}, ImGui::GetColorU32(ink, behindText ? 0.35f : 1.f), 2);
    labelClipped(theme.bold, text, center - textWidth / 2, r.center(), track.w - px(8), color::white);
    if (!stacked)
        label(theme.body, title, trailing ? r.x : track.right() + gap, r.center(), color::text);
}

}
