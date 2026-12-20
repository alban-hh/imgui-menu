# Building the previews

The first build downloads Dear ImGui v1.91.9b. To use a local copy with CMake, pass `-DIMGUI_DIR=/path/to/imgui`.

## Windows

Install Visual Studio with Desktop development with C++ and CMake tools. Double-click [preview.cmd](../preview.cmd). Close the preview before rebuilding.

After the first build, open the MenuShell solution under `build/windows` and press F5 to run MenuPreview.

## Android

Open [examples/android](../examples/android/) in Android Studio. The project uses Android SDK 36, NDK 27.2.12479018 and CMake 3.22.1.

## iOS

On a Mac, run this from the project root.

```sh
cmake -S . -B build/ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
```

Open the generated Xcode project and select MenuPreview. For a physical device, set your signing team and bundle ID.

## Using the menu

Tap **Continue** with both fields empty. The [login screen](login.png) is a mockup. It never checks, saves or sends credentials. The mobile examples do not open a software keyboard.

Drag the title bar to move the menu. Tap the arrow to collapse it or the gamepad to reopen it. Swipe up inside a long page to scroll. Swipe across an overflowing tab bar, use the arrows or turn the mouse wheel to reveal more tabs.

## Editing the UI

| Change | File or folder |
| --- | --- |
| Brand, game name, colors, login and visible tabs | [config.hpp](../include/shell/config.hpp) |
| Login layout | [login.cpp](../src/pages/login.cpp) |
| Page order and startup tab | [list.cpp](../src/pages/list.cpp) |
| Copyable page | [profiles.hpp](../include/shell/profiles.hpp) |
| Controls on each tab | [src/pages](../src/pages/) |
| Default values | [options.hpp](../include/shell/options.hpp) |
| Icons and fonts | [src/theme](../src/theme/) |
| Available widgets | [controls.hpp](../include/shell/controls.hpp) |

To skip login, set `showLogin = false` in [config.hpp](../include/shell/config.hpp) and rebuild.

## Add a page

For a quick example, set `showProfiles = true` in [config.hpp](../include/shell/config.hpp). The [Profiles page](profiles.png) keeps its own preview values in memory. **Reset profile** restores them. Nothing is saved to disk.

For your own page, open [list.cpp](../src/pages/list.cpp). Inside `namespace shell`, above the constructor, write the controls in display order.

```cpp
void drawDisplay(ui::Controls& ui, Menu& menu) {
    ui.toggle("Tab icons", menu.options.tabIcons);
    ui.slider("Opacity", menu.options.opacity, 50, 100, 1, "%.0f%%");
}
```

Register it once in the constructor alongside the other pages and rebuild.

```cpp
addPage("Display", drawDisplay);
```

For a separate file, copy [profiles.hpp](../include/shell/profiles.hpp), rename the struct to `Display`, and include the new header in `list.cpp`. Register it with `addPage("Display", Display{});` instead. Both approaches work without editing CMake or the tab bar.

In a host app, use `shell::Menu menu(false);` to start with no built-in pages. Call `menu.addPage(...)` once at startup. The first page opens automatically. Use `menu.selectPage("Display")` to switch later. Page names must be unique.

## Dependencies

Include the licenses for [Dear ImGui](../assets/ImGui-LICENSE.txt), [Inter](../assets/OFL.txt) and [Font Awesome Free](../assets/icons/LICENSE.txt) when distributing binaries.
