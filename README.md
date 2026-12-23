<h1 align="center">imgui-menu</h1>

<p align="center">A touch-friendly Dear ImGui mod menu shell for Android, iOS and Windows.</p>

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-84D4FF?logo=cplusplus&amp;logoColor=84D4FF&amp;labelColor=2E3035">
  <img alt="Dear ImGui v1.91.9b" src="https://img.shields.io/badge/Dear_ImGui-v1.91.9b-84D4FF?labelColor=2E3035">
  <img alt="CMake 3.22+" src="https://img.shields.io/badge/CMake-3.22%2B-84D4FF?logo=cmake&amp;logoColor=84D4FF&amp;labelColor=2E3035">
</p>

![The menu filling its own Windows window, with the tabs in a sidebar](docs/window.png)

| Mobile menu | Optional login |
| :---: | :---: |
| ![Charcoal menu with light blue controls](docs/menu.png) | ![Login preview with empty fields](docs/login.png) |

## Try it

On Windows, run [`preview.cmd`](preview.cmd) and click **Continue** with both fields empty. The login is a mockup. The controls only change the preview.

On PC the menu is the window. Move, minimize, maximize and close it with the Windows title bar, pick a page in the sidebar and resize the window as you like. The layout follows, and **Settings → Menu scale** makes everything bigger or smaller.

On a phone, drag the menu's title bar to move it. When tabs run out of room, swipe the tab bar or tap the arrows. The controls wrap to fit the screen.

**[All guides](docs/README.md)** · [Windows](docs/setup.md#windows) · [Android](docs/setup.md#android) · [iOS](docs/setup.md#ios)

## Customize

Edit [`config.hpp`](include/shell/config.hpp) for branding, colors and visible pages. Try these settings and rebuild to skip login and show Profiles on [PC](docs/profiles-pc.png) or [mobile](docs/profiles.png).

```cpp
inline constexpr char brand[] = "banesito.gg";
inline constexpr char game[] = "Game Name";
inline constexpr bool showLogin = false;
inline constexpr bool showProfiles = true;
inline constexpr bool tabIcons = true;
```

[Add a page](docs/pages.md) · [Copy a complete example](docs/controls.md) · [Customize the look](docs/customize.md) · [Use in your app](docs/integration.md)
