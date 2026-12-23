#pragma once

#include <shell/controls.hpp>

#include "ui/draw.hpp"

#include <algorithm>

namespace shell::ui {

inline float fieldWidth(float row) { return std::min(row * 0.5f, px(320)); }

}
