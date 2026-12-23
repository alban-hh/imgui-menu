# [imgui-menu](../README.md) / Docs

**First run?** Pick [Windows](setup.md#windows), [Android](setup.md#android) or [iOS](setup.md#ios). Leave the login fields blank and press **Continue**. Everything runs in the preview.

## What do you want to change?

| Task | Guide |
| --- | --- |
| Move, resize, collapse or reopen the menu | [Menu controls](setup.md#using-the-menu) |
| Change the brand or game name | [Title](customize.md#change-the-title) |
| Skip login, hide tabs or try Profiles | [Visibility settings](customize.md#skip-login-or-hide-a-tab) |
| Restyle the menu | [Colors](customize.md#change-the-colors) · [Size](customize.md#change-the-size) · [Fonts and icons](customize.md#change-the-font-or-add-an-icon) |
| Change the PC window | [Size, sidebar, icon and title bar](customize.md#change-the-pc-window) |
| Compare the Profiles layouts | [PC](profiles-pc.png) · [Mobile](profiles.png) |
| Add a tab in one file | [Display example](pages.md#make-a-display-tab) |
| Rename, reorder or pick the first tab | [Tab order and names](pages.md#change-the-tabs) |
| Build a page with its own settings | [Alerts example](controls.md#copy-the-alerts-page) |
| Add a switch, dropdown, slider or button | [Control reference](controls.md#pick-a-control) |
| Fit more controls on a phone | [Small screens](controls.md#fit-a-smaller-screen) · [Screenshot](compact.png) |
| Use the shell in your app | [Integration](integration.md) · [Start with an empty menu](integration.md#start-with-an-empty-menu) |
| Choose a floating panel or a full window on PC | [Layouts](integration.md#fit-the-screen) |

## Quick fixes

- **My edits don't show up.** Close the preview and [rebuild](setup.md). Running the old executable won't pick up C++ changes.
- **A tab is missing.** Swipe across the tab bar first, or scroll the sidebar on PC. If it's still missing, check its [visibility flag](../include/shell/config.hpp) and give it a unique name in [list.cpp](../src/pages/list.cpp).
- **A switch keeps flipping back.** [Keep its value between frames](controls.md#keep-values-between-frames).
