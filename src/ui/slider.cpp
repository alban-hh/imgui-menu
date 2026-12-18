#include "ui/controls.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace shell::ui {

void Controls::slider(const char* title, float& value, float low, float high, float step, const char* format) {
    const Rect r = row(36);
    const float trackWidth = r.w - px(122);
    const float height = std::min(px(28), r.h - px(5));
    const Rect track{r.x, r.center() - height / 2, trackWidth, height};
    const bool tapped = hit({r.x, r.y, trackWidth, r.h}, title);
    const bool dragging = ImGui::IsItemActive() && ImGui::IsMouseDragging(0, px(5));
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

    char text[32];
    std::snprintf(text, sizeof text, format, value);
    const float textWidth = width(theme.bold, text);
    const float center = track.x + track.w / 2;
    const bool behindText = std::abs(x + grab / 2 - center) < textWidth / 2 + px(5);
    fill({x, track.y, grab, track.h}, ImGui::GetColorU32(ink, behindText ? 0.35f : 1.f), 2);
    label(theme.bold, text, center - textWidth / 2, r.center(), color::white);
    label(theme.body, title, track.right() + px(12), r.center(), color::text);
}

}
