[Docs](README.md) / Pages

# Add a tab

Want to see a fifth tab first? Set `showProfiles = true` in [config.hpp](../include/shell/config.hpp) and rebuild. Open **Profiles** and choose **Off** under **Switch notification**. The duration slider disappears and the page gets shorter.

## Make a Display tab

Everything below goes in [src/pages/list.cpp](../src/pages/list.cpp). This example uses the same settings as the built-in Settings page, so you can see changes from either tab.

**1. Draw the page.** Inside `namespace shell`, just above `Menu::Menu(bool withDefaults)`, add this function.

```cpp
void drawDisplay(ui::Controls& ui, Menu& menu) {
    ui.toggle("Tab icons", menu.options.tabIcons);
    ui.toggle("Show game name", menu.options.showGame);
    ui.slider("Opacity", menu.options.opacity, 50, 100, 1, "%.0f%%");
}
```

**2. Register it.** Inside the constructor, put this line just above `selectPage(Tab::Aimbot);`.

```cpp
    addPage("Display", drawDisplay);
```

**3. Rebuild.** Open **Display** and drag **Opacity**. If the tab is offscreen, swipe the tab bar or tap the right arrow.

That's the full change. The tab bar, the PC sidebar, spacing and scrolling come from the shell.

## Change the tabs

| I want to | What to edit |
| --- | --- |
| Hide a built-in page | Turn off its [visibility flag](../include/shell/config.hpp). Its code stays in place. |
| Move a tab | Move its `addPage` line in [list.cpp](../src/pages/list.cpp). Keep the `if` line with it. |
| Open Display first | Replace the final `selectPage(Tab::Aimbot);` with `selectPage("Display");`. |
| Rename Display | Change the string in `addPage` and any matching `selectPage` calls. |
| Rename a built-in tab | Edit its string in [options.hpp](../include/shell/options.hpp). Update any tests that use the old name. |
| Give Display an icon | Use `addPage("Display", drawDisplay, ui::icon::eye);` and enable **Show tab icons** in Settings. The PC sidebar shows it right away. |
| Remove Display | Delete the registration and function. Restore the startup selection if you changed it. |

Every tab needs a unique, nonempty name. If the requested startup page is hidden, the first registered page stays selected. If you hide every page, add one of your own.

## Give a page its own file

Copy [profiles.hpp](../include/shell/profiles.hpp) to `include/shell/alerts.hpp` and rename `struct Profiles` to `struct Alerts`. Or use the [complete Alerts example](controls.md). Keep the values you want to remember as fields on the struct.

At the top of [list.cpp](../src/pages/list.cpp), add the include.

```cpp
#include <shell/alerts.hpp>
```

In the constructor, register the page once.

```cpp
    addPage("Alerts", Alerts{});
```

This header works on all three platforms without a CMake change. If you split the implementation into a new `.cpp`, add that file to `shell_sources` in [CMakeLists.txt](../CMakeLists.txt).

For an app with only your own tabs, see [Start with an empty menu](integration.md#start-with-an-empty-menu).
