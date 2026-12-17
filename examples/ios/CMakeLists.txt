enable_language(OBJCXX)

add_executable(MenuPreview MACOSX_BUNDLE
    main.mm
    MenuController.h
    MenuController.mm
    "${IMGUI_DIR}/backends/imgui_impl_metal.mm"
)

target_include_directories(MenuPreview PRIVATE "${IMGUI_DIR}/backends")
target_link_libraries(MenuPreview PRIVATE
    menu_shell
    "-framework Foundation"
    "-framework UIKit"
    "-framework Metal"
    "-framework MetalKit"
    "-framework QuartzCore"
)

set_target_properties(MenuPreview PROPERTIES
    OBJCXX_STANDARD 17
    OBJCXX_STANDARD_REQUIRED YES
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist"
    XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC YES
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.example.MenuPreview"
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
)
