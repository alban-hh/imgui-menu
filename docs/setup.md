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

Drag the title bar to move the menu. Tap the arrow to collapse it or the gamepad to reopen it. On short screens, swipe inside the menu to scroll.

## Editing the UI

| Change | File or folder |
| --- | --- |
| Brand, game name and login toggle | [config.hpp](../include/shell/config.hpp) |
| Login layout | [login.cpp](../src/pages/login.cpp) |
| Tabs and window layout | [src/menu](../src/menu/) |
| Controls on each tab | [src/pages](../src/pages/) |
| Default values | [options.hpp](../include/shell/options.hpp) |
| Colors, icons and fonts | [src/theme](../src/theme/) |
| Shared widgets | [src/ui](../src/ui/) |

To skip login, set `showLogin = false` in [config.hpp](../include/shell/config.hpp) and rebuild.

To add a control, give it a field in `shell::Options` and bind it in the tab file. See [settings.cpp](../src/pages/settings.cpp) for an example. Your app can read `menu.options` after `menu.draw()`.

## Dependencies

Include the licenses for [Dear ImGui](../assets/ImGui-LICENSE.txt), [Inter](../assets/OFL.txt) and [Font Awesome Free](../assets/icons/LICENSE.txt) when distributing binaries.
