set(font_data "${CMAKE_CURRENT_BINARY_DIR}/font_data.hpp")
add_custom_command(OUTPUT "${font_data}"
    COMMAND "${CMAKE_COMMAND}" "-DOUTPUT=${font_data}" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/fonts.cmake"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    DEPENDS cmake/fonts.cmake assets/Inter-Regular.ttf assets/Inter-SemiBold.ttf assets/icons/fa-solid-900.ttf
    VERBATIM
)
