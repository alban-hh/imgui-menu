cmake_minimum_required(VERSION 3.22)
project(MenuShell LANGUAGES CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)
if(NOT IMGUI_DIR)
    FetchContent_Declare(imgui
        URL https://codeload.github.com/ocornut/imgui/tar.gz/refs/tags/v1.91.9b
        URL_HASH SHA256=8e1bbc76c71d74fef2fb85db7e7ca8eba13d6a86623c54992b60162db554ffdb
    )
    FetchContent_MakeAvailable(imgui)
    set(IMGUI_DIR "${imgui_SOURCE_DIR}")
endif()
if(NOT PROJECT_IS_TOP_LEVEL)
    set(IMGUI_DIR "${IMGUI_DIR}" PARENT_SCOPE)
endif()

add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
)
target_include_directories(imgui PUBLIC "${IMGUI_DIR}")

set(font_data "${CMAKE_CURRENT_BINARY_DIR}/font_data.hpp")
add_custom_command(OUTPUT "${font_data}"
    COMMAND "${CMAKE_COMMAND}" "-DOUTPUT=${font_data}" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/fonts.cmake"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    DEPENDS cmake/fonts.cmake assets/Inter-Regular.ttf assets/Inter-SemiBold.ttf assets/icons/fa-solid-900.ttf
    VERBATIM
)
add_library(menu_shell STATIC
    src/menu.cpp
    src/pages.cpp
    src/widgets.cpp
    src/theme.cpp
    "${font_data}"
)
target_compile_features(menu_shell PUBLIC cxx_std_17)
target_include_directories(menu_shell PUBLIC include PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(menu_shell PUBLIC imgui)

if(PROJECT_IS_TOP_LEVEL)
    if(WIN32)
        add_subdirectory(examples/windows)
    elseif(IOS)
        add_subdirectory(examples/ios)
    endif()
    if(NOT CMAKE_CROSSCOMPILING)
        enable_testing()
        add_executable(MenuTests tests/smoke.cpp)
        target_link_libraries(MenuTests PRIVATE menu_shell)
        add_test(NAME MenuSmoke COMMAND MenuTests)
    endif()
endif()
