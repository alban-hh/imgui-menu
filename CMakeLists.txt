cmake_minimum_required(VERSION 3.22)
project(MenuShell LANGUAGES CXX)

include(cmake/imgui.cmake)
include(cmake/embed_fonts.cmake)

set(public_headers
    include/shell/config.hpp
    include/shell/controls.hpp
    include/shell/login.hpp
    include/shell/menu.hpp
    include/shell/options.hpp
    include/shell/profiles.hpp
)
set(shell_sources
    src/menu/header.cpp
    src/menu/layout.cpp
    src/menu/layout.hpp
    src/menu/menu.cpp
    src/menu/pages.cpp
    src/menu/scroll.cpp
    src/menu/sidebar.cpp
    src/menu/tabs.cpp
    src/menu/window.cpp
    src/pages/aimbot.cpp
    src/pages/esp.cpp
    src/pages/list.cpp
    src/pages/login.cpp
    src/pages/mods.cpp
    src/pages/pages.hpp
    src/pages/settings.cpp
    src/theme/fonts.cpp
    src/theme/icons.hpp
    src/theme/theme.hpp
    src/ui/button.cpp
    src/ui/checkbox.cpp
    src/ui/controls.cpp
    src/ui/controls.hpp
    src/ui/draw.cpp
    src/ui/draw.hpp
    src/ui/dropdown.cpp
    src/ui/flow.hpp
    src/ui/radio.cpp
    src/ui/section.cpp
    src/ui/slider.cpp
    src/ui/text_field.cpp
    src/ui/text_field.hpp
)

add_library(menu_shell STATIC ${public_headers} ${shell_sources} "${font_data}")
source_group("Public" FILES ${public_headers})
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" FILES ${shell_sources})
source_group("Generated" FILES "${font_data}")
target_compile_features(menu_shell PUBLIC cxx_std_17)
target_include_directories(menu_shell PUBLIC include PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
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
        add_executable(MenuTests tests/smoke.cpp tests/harness.hpp tests/pages.cpp tests/flow.cpp tests/desktop.cpp tests/window.cpp)
        target_link_libraries(MenuTests PRIVATE menu_shell)
        add_test(NAME MenuSmoke COMMAND MenuTests)
    endif()
endif()
