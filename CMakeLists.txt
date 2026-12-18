cmake_minimum_required(VERSION 3.22)
project(MenuShell LANGUAGES CXX)

include(cmake/imgui.cmake)
include(cmake/embed_fonts.cmake)

add_library(menu_shell STATIC
    include/shell/config.hpp
    include/shell/login.hpp
    include/shell/menu.hpp
    include/shell/options.hpp
    src/login.cpp
    src/menu.cpp
    src/pages.cpp
    src/widgets.cpp
    src/widgets.hpp
    src/theme.cpp
    src/theme.hpp
    "${font_data}"
)
source_group("Branding" FILES include/shell/config.hpp)
source_group("Login" FILES include/shell/login.hpp src/login.cpp)
source_group("Menu" FILES include/shell/menu.hpp include/shell/options.hpp src/menu.cpp src/pages.cpp)
source_group("Theme" FILES src/theme.cpp src/theme.hpp)
source_group("Widgets" FILES src/widgets.cpp src/widgets.hpp)
source_group("Generated" FILES "${font_data}")
target_compile_features(menu_shell PUBLIC cxx_std_17)
target_include_directories(menu_shell PUBLIC include PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(menu_shell PUBLIC imgui)

if(PROJECT_IS_TOP_LEVEL)
    if(WIN32)
        add_subdirectory(examples/windows)
        set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT MenuPreview)
    elseif(IOS)
        add_subdirectory(examples/ios)
    endif()
    if(NOT CMAKE_CROSSCOMPILING)
        enable_testing()
        add_executable(MenuTests tests/smoke.cpp tests/harness.hpp)
        target_link_libraries(MenuTests PRIVATE menu_shell)
        add_test(NAME MenuSmoke COMMAND MenuTests)
    endif()
endif()
