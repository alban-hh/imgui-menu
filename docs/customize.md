[Docs](README.md) / Customize

# Make it yours

Start in [config.hpp](../include/shell/config.hpp). Edit the existing lines, save, then [rebuild the preview](setup.md). That one file sets the defaults for all three platforms.

## Change the title

```cpp
inline constexpr char brand[] = "nova.gg";
inline constexpr char game[] = "Practice";
inline constexpr bool showGame = true;
```

The header colors the last dot and everything after it, so `.gg` gets the accent color. Set `showGame` to `false` for just the brand. If the game name disappears on a small screen, try a shorter title. The [header](../src/menu/header.cpp) hides the game name when space runs out.

On Windows the same two names become the window title, and the styled version sits above the login form.

## Skip login or hide a tab

| To do this | Change in `config.hpp` |
| --- | --- |
| Open straight to the menu | `showLogin = false` |
| Show the [Profiles example](profiles.png) | `showProfiles = true` |
| Hide a built-in page | Set `showESP`, `showAimbot`, `showMods` or `showSettings` to `false` |
| Show icons beside tab names | `tabIcons = true`. The PC sidebar always shows them. |

Try **Show tab icons** or **Show game name** in **Settings** before editing the file. These changes last for the current run. **Reset defaults** restores the values from [options.hpp](../include/shell/options.hpp) and centers the menu.

To change the login text, edit the labels and button in [login.cpp](../src/pages/login.cpp). [text_field.cpp](../src/ui/text_field.cpp) draws the input boxes and password eye. The [login screen](login.png) is a mockup. Leave both fields empty and tap **Continue**.

See [Pages](pages.md) to add, hide or reorder tabs and pick the opening page.

## Change the colors

For a mint accent, replace these four lines under `namespace color` in [config.hpp](../include/shell/config.hpp).

```cpp
inline constexpr auto accent = IM_COL32(134, 230, 195, 255);
inline constexpr auto hover = IM_COL32(182, 247, 224, 255);
inline constexpr auto tint = IM_COL32(45, 91, 77, 255);
inline constexpr auto selected = IM_COL32(35, 58, 51, 255);
```

The numbers are red, green, blue and opacity. Each runs from 0 to 255. Change `panel` for the background, `header` for the title bar and `track` for input boxes and slider tracks. `surface` covers the tab bar, the PC sidebar and dropdown lists.

The Windows title bar takes `header`, `text` and `line` from the same list, so it follows your colors without extra work.

## Change the PC window

On Windows the menu [fills its own window](window.png). These four lines in [config.hpp](../include/shell/config.hpp) set its shape at 1× scale.

```cpp
inline constexpr float windowWidth = 940;
inline constexpr float windowHeight = 600;
inline constexpr float sidebarWidth = 216;
inline constexpr float contentWidth = 720;
```

| To | Change |
| --- | --- |
| Open the window bigger or smaller | `windowWidth` and `windowHeight`. You can still resize it by hand. |
| Make the sidebar wider or narrower | `sidebarWidth` |
| Put the tabs on top instead | `sidebarWidth = 0` |
| Let rows stretch further in a wide window | `contentWidth`. Rows stop growing there, so fields stay close to their labels. Past that, the sidebar and the page stay together in the middle of the window. |
| Swap the window and taskbar icon | Replace [menu.ico](../examples/windows/menu.ico) with your own `.ico`. |
| Start at a different scale | Set `menuScale` in [options.hpp](../include/shell/options.hpp). `125` means 125%. |

At 1× scale the window never goes below 420 × 360. To change that, edit `smallestWidth` and `smallestHeight` at the top of [main.cpp](../examples/windows/main.cpp).

## Change the size

Compare the same Profiles page on [PC](profiles-pc.png) and [mobile](profiles.png). On mobile the panel stays at 468 × 412 at 1× scale when there’s room. Narrower phones [wrap the controls](compact.png).

For PC only, edit these two lines in [config.hpp](../include/shell/config.hpp). The first caps the width of the [floating PC panel](integration.md#fit-the-screen). The second adds space to each control row, in the window too.

```cpp
inline constexpr float desktopWidth = 568;
inline constexpr float desktopRowPadding = 8;
```

PC layouts use compact spacing below 600 units wide or 540 units tall. If you don't see the extra space, enlarge the window.

| What to adjust | Where |
| --- | --- |
| Whole menu | On Windows, drag **Settings → Menu scale**. Elsewhere, multiply the existing scale in `shell::setup` by `1.1f` for 10% larger text and controls. On [iOS](../examples/ios/MenuController.mm), use `shell::setup(1.1f)`. See [Windows](../examples/windows/main.cpp) and [Android](../examples/android/main.cpp) for the DPI calculation. |
| Header, tabs and corners | Edit `headerHeight`, `tabHeight` and `rounding` in [layout.hpp](../src/menu/layout.hpp). |
| Login width | In [layout.cpp](../src/menu/layout.cpp), `px(396, 456)` sets the mobile and desktop widths in that order. |
| Side padding | Change `px(12, 18)` in [controls.cpp](../src/ui/controls.cpp). The first value is mobile, the second is desktop. Beside the sidebar it's `px(28)`. |

## Change the font or add an icon

[fonts.cpp](../src/theme/fonts.cpp) sets the body and bold sizes to 18 and the title to 21. To swap typefaces, put your TTF files in [assets](../assets/) and update the filenames in both [fonts.cmake](../cmake/fonts.cmake) and [embed_fonts.cmake](../cmake/embed_fonts.cmake). Keep the `interRegular` and `interBold` variable names.

To give **Profiles** a star from the bundled icon font, enable `showProfiles` and `tabIcons`. In [icons.hpp](../src/theme/icons.hpp), add this beside the other icons.

```cpp
constexpr auto star = u8"\uf005";
```

Insert `0xf005, 0xf005,` at the start of `glyphRanges`. In [list.cpp](../src/pages/list.cpp), replace `ui::icon::user` with `ui::icon::star` and rebuild.
