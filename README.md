<h1 align="center">imgui-menu</h1>

<p align="center">A touch-friendly Dear ImGui mod menu shell for Android, iOS and Windows.</p>

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-84D4FF?logo=cplusplus&amp;logoColor=84D4FF&amp;labelColor=2E3035">
  <img alt="Dear ImGui v1.91.9b" src="https://img.shields.io/badge/Dear_ImGui-v1.91.9b-84D4FF?labelColor=2E3035">
  <img alt="CMake 3.22+" src="https://img.shields.io/badge/CMake-3.22%2B-84D4FF?logo=cmake&amp;logoColor=84D4FF&amp;labelColor=2E3035">
</p>

| Menu | Optional login |
| :---: | :---: |
| ![Charcoal menu with light blue controls](docs/menu.png) | ![Login preview with empty fields](docs/login.png) |

## Try it

On Windows, run [`preview.cmd`](preview.cmd) and click **Continue** with both fields empty. The login is a mockup. The controls only change the preview.

Drag the title bar to move the menu. In **Settings**, try changing the opacity or locking the menu in place. **Reset defaults** brings it back to the center.

**Build guides** · [Windows](docs/setup.md#windows) · [Android](docs/setup.md#android) · [iOS](docs/setup.md#ios)

## Customize

Change the title in [`config.hpp`](include/shell/config.hpp) and rebuild. Login is on by default. Set `showLogin` to `false` to skip it.

```cpp
inline constexpr char brand[] = "banesito.gg";
inline constexpr char game[] = "Game Name";
inline constexpr bool showLogin = false;
```

[Tabs](src/menu/tabs.cpp) · [Controls](src/pages/) · [Default values](include/shell/options.hpp) · [Colors and fonts](src/theme/)
