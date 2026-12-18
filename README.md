# banesito.gg

Dear ImGui menu shell in C++17. Controls only change local UI state. No game connection or saved settings.

![Light-blue and charcoal menu](docs/menu.png)

## Optional login

Set `showLogin = false` in [config.hpp](include/shell/config.hpp) and rebuild to skip the login screen. No files need to be deleted.

The preview opens with login enabled. Choose **Continue** with blank fields to open the menu. Use sample text only. This screen never authenticates, saves or sends credentials. The mobile examples do not open a software keyboard.

![Login preview](docs/login.png)

## Windows

Double-click `preview.cmd` with Visual Studio's C++ desktop and CMake tools installed. Close the preview before rebuilding. The first clean build downloads Dear ImGui v1.91.9b.

- Open `build/windows/MenuShell.slnx` in Visual Studio after the first build. Press F5 to run MenuPreview.
- Drag the title bar to move the menu.
- Tap the arrow to collapse it. Tap the gamepad to reopen after closing.
- Swipe or scroll inside the menu on short screens.

## Contributor guide

| Change | Where to start |
| --- | --- |
| Brand, game name and login visibility | [config.hpp](include/shell/config.hpp) |
| Login fields and layout | [login.hpp](include/shell/login.hpp) and [login.cpp](src/pages/login.cpp) |
| Menu API, layout, title bar and tabs | [menu.hpp](include/shell/menu.hpp) and [src/menu](src/menu/) |
| Tab controls and defaults | [src/pages](src/pages/) and [options.hpp](include/shell/options.hpp) |
| Colors, icons and fonts | [theme.hpp](src/theme/theme.hpp), [icons.hpp](src/theme/icons.hpp) and [fonts.cpp](src/theme/fonts.cpp) |
| Shared drawing and controls | [src/ui](src/ui/) |
| Platform examples and smoke tests | [examples](examples/) and [tests](tests/) |

For a new control, define a field in `shell::Options` and bind it in the relevant tab file, such as [settings.cpp](src/pages/settings.cpp). Read `menu.options` after `menu.draw()` and keep app logic outside the rendering code.

## Mobile examples

**Android** — Open `examples/android` in Android Studio. It uses the Android 36 SDK, NDK 27.2.12479018 and CMake 3.22.1.

**iOS** — On macOS, run the command below, open the generated Xcode project and select the MenuPreview target. Set your signing team and bundle ID for a physical device.

```sh
cmake -S . -B build/ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
```

## Dependencies

[Dear ImGui](assets/ImGui-LICENSE.txt), [Inter](assets/OFL.txt) and [Font Awesome Free](assets/icons/LICENSE.txt). Include their license files when distributing binaries.
