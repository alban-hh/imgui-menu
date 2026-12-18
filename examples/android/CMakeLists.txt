cmake_minimum_required(VERSION 3.22.1)
project(MenuPreview LANGUAGES C CXX)

add_subdirectory(../.. shell)

set(NATIVE_GLUE "${CMAKE_ANDROID_NDK}/sources/android/native_app_glue")
add_library(menu_preview SHARED
    main.cpp
    surface.cpp
    surface.hpp
    "${NATIVE_GLUE}/android_native_app_glue.c"
    "${IMGUI_DIR}/backends/imgui_impl_android.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(menu_preview PRIVATE "${NATIVE_GLUE}" "${IMGUI_DIR}/backends")
target_link_options(menu_preview PRIVATE "LINKER:-u,ANativeActivity_onCreate")
if(CMAKE_HOST_WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_link_options(menu_preview PRIVATE --driver-mode=g++)
endif()
target_link_libraries(menu_preview PRIVATE menu_shell android log EGL GLESv3)
