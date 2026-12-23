#pragma once

#include <cstddef>

namespace shell::ui {

bool textField(const char* title, char* value, std::size_t capacity, bool* reveal = nullptr);

}
