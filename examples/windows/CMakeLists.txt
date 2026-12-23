add_executable(MenuPreview WIN32
    main.cpp
    menu.rc
    renderer.cpp
    renderer.hpp
    "${IMGUI_DIR}/backends/imgui_impl_dx11.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_win32.cpp"
)

set_target_properties(MenuPreview PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_compile_definitions(MenuPreview PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
target_link_libraries(MenuPreview PRIVATE menu_shell d3d11 d3dcompiler dxgi dwmapi)
