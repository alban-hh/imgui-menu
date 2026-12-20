[Docs](README.md) / Integration

# Use the menu in your app

Already drawing a Dear ImGui frame? Keep your input and rendering code. The menu draws inside that frame. For a standalone app, [run a preview](setup.md) first.

## Link the library

Put the repo in `vendor/imgui-menu`. In your app's CMake file, after creating your target, replace `MyApp` with its name.

```cmake
add_subdirectory(vendor/imgui-menu)
target_link_libraries(MyApp PRIVATE menu_shell)
```

This brings in C++17, the public headers, embedded fonts and Dear ImGui core. Compile the platform and renderer backends in your app. See the [Windows](../examples/windows/CMakeLists.txt), [Android](../examples/android/CMakeLists.txt) and [iOS](../examples/ios/CMakeLists.txt) targets for examples.

[The build](../cmake/imgui.cmake) creates an `imgui` target. If your app already builds ImGui, remove the duplicate core sources or target and keep your backends. You can set `IMGUI_DIR` to a local source folder before `add_subdirectory`. That changes the source path but still creates the target.

## Draw the menu

Include the [public header](../include/shell/menu.hpp) and keep one menu in your app's UI state. Creating it every frame resets your selections.

```cpp
#include <shell/menu.hpp>

shell::Menu menu;
```

1. Create your ImGui context and set the framebuffer scale.
2. Call `shell::setup()` once, before the font atlas is built. Repeat if you recreate the context.
3. Each frame, run your backend frame calls, then draw the menu.

```cpp
ImGui::NewFrame();
menu.draw();
ImGui::Render();
```

Pass `ImGui::GetDrawData()` to your renderer as usual. Read `menu.options` after drawing. Keep calling `draw()` when `menu.open` is false so the gamepad button can reopen it.

## Start with an empty menu

Replace the default declaration to remove the built-in tabs.

```cpp
shell::Menu menu(false);
```

To skip login and show just the [Profiles example](../include/shell/profiles.hpp), include `<shell/profiles.hpp>` at the top of your file and run these lines once during startup.

```cpp
menu.showLogin = false;
menu.addPage("Profiles", shell::Profiles{});
```

The first page opens automatically. You can [add your own pages](pages.md) and switch with `menu.selectPage("Profiles")`.

## Fit the screen

Pass safe area margins in the same units as ImGui's display size. The second pair gives distances from the right and bottom edges.

```cpp
menu.draw({left, top}, {right, bottom});
```

The [Windows preview](../examples/windows/main.cpp) calls `shell::setup(dpi / 96.f, shell::LayoutMode::Desktop)` to use [more space on PC](customize.md#change-the-size). Small windows switch to compact spacing automatically.

The default is `shell::LayoutMode::Mobile`. [Android](../examples/android/main.cpp) uses density divided by 160. [iOS](../examples/ios/MenuController.mm) uses points, sets `DisplayFramebufferScale` and calls `shell::setup()` at its default size.

If nothing appears, check the available area after insets. The menu needs at least 256 × 172 units at 1× scale. Draw one menu at a time in the active ImGui context.
