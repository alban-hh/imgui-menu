#pragma once

#include "ui/draw.hpp"

#include <algorithm>
#include <cmath>

namespace shell::ui {

inline float optionWidth(const char* title) {
    return std::max(px(38), px(28) + std::ceil(width(theme.body, title)));
}

struct FlowRow {
    Rect remaining;
    int end;
    float gap;
    float cellWidth;

    Rect next(int index, const char* title) {
        Rect cell = remaining;
        if (index + 1 < end)
            cell.w = cellWidth > 0 ? cellWidth : optionWidth(title) + gap;
        remaining.x += cell.w;
        remaining.w -= cell.w;
        return cell;
    }
};

template<class Label>
FlowRow fitRow(Rect row, int first, int count, Label title, bool even = false) {
    const float gap = px(8);
    float total = 0;
    float widest = 0;
    int end = first;
    for (; end < count; ++end) {
        const float w = optionWidth(title(end));
        if (end > first && total + w + gap * (end - first) > row.w)
            break;
        total += w;
        widest = std::max(widest, w);
    }

    if (end - first >= 3 && count - end == 1 &&
        optionWidth(title(end - 1)) + gap + optionWidth(title(end)) <= row.w) {
        total -= optionWidth(title(--end));
    }
    const int cells = end - first;
    const float cellWidth = row.w / cells;
    const float space = cells > 1 ? (row.w - total) / (cells - 1) : 0;
    const bool grid = even || first > 0 || end < count;
    return {row, end, space, grid && widest + gap <= cellWidth ? cellWidth : 0};
}

}
