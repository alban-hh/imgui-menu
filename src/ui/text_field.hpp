#pragma once

#include <cstddef>

namespace shell::ui {

void textField(const char* title, char* value, std::size_t capacity, bool* reveal = nullptr);

}
