[Docs](README.md) / Setup

# Run the preview

[Windows](#windows) · [Android](#android) · [iOS](#ios) · [Menu controls](#using-the-menu)

All three apps open the same standalone menu. On Windows it fills its own window. On Android and iOS it floats over the screen. The first build downloads Dear ImGui v1.91.9b unless you [use a local copy](#use-a-local-copy-of-dear-imgui).

## Windows

1. In Visual Studio Installer, select **Desktop development with C++** and **C++ CMake tools for Windows**.
2. Double-click [preview.cmd](../preview.cmd) in the project folder. It builds and opens `build/windows/Release/MenuPreview.exe`.
3. Click **Continue** with both fields empty, or click a field and press **Enter**.

The menu fills the whole window and follows your display scaling. See [what the window can do](#on-pc).

To edit in Visual Studio, open the generated **MenuShell** solution in `build/windows`. Close the preview window before rebuilding, then press **F5** to run **MenuPreview** again.

<details>
<summary>Run the UI tests</summary>

After the first build, open a Visual Studio developer terminal in the project folder.

```sh
cmake --build build/windows --config Release --target MenuTests
ctest --test-dir build/windows -C Release --output-on-failure
```

Look for **MenuSmoke** in the results. It checks the menu at several screen sizes.

</details>

## Android

1. Open [examples/android](../examples/android/) in Android Studio. This folder contains the Gradle project.
2. Install **SDK Platform 36**, **NDK 27.2.12479018** and **CMake 3.22.1** in SDK Manager. These versions match [build.gradle.kts](../examples/android/build.gradle.kts).
3. Sync Gradle, choose a device or emulator with API 24 or newer and OpenGL ES 3.0, then press **Run**.

If Android Studio asks for a Gradle installation, select a compatible local one. This project doesn't include a Gradle wrapper.

## iOS

On a Mac with Xcode and CMake 3.22 or newer, run these commands from the project folder.

```sh
cmake -S . -B build/ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0
open build/ios/MenuShell.xcodeproj
```

Select **MenuPreview**, choose a simulator and press **Run**. For an iPhone or iPad, set your signing team and replace `com.example.MenuPreview` with your own bundle ID. The preview uses Metal.

## Use a local copy of Dear ImGui

If the download fails, unpack v1.91.9b and point the build at the folder containing `imgui.cpp` and `backends/`.

- **Windows** · Run `cmake -S . -B build/windows -DIMGUI_DIR="C:/dev/imgui"` from the project folder, then launch `preview.cmd`.
- **Android** · Set the Gradle property `imguiDir=/path/to/imgui` in your user-level `gradle.properties`, then sync again.
- **iOS** · Add `-DIMGUI_DIR="/path/to/imgui"` to the CMake command above.

## Using the menu

The [login screen](login.png) is a mockup. It never checks, saves or sends credentials. Leave both fields blank and tap **Continue**. The mobile previews don't open a keyboard.

### On PC

![The Windows preview](window.png)

The menu is the window, so Windows handles the frame.

| To | Do this |
| --- | --- |
| Move, minimize, maximize or close | Use the window's own title bar and buttons. |
| Resize | Drag an edge or a corner. The controls follow. Below about 640 units wide the sidebar turns into a tab bar, and in a very wide or maximized window the sidebar and the page stay together in the middle. |
| Switch pages | Click a name in the sidebar. With many pages, scroll the wheel over it. |
| Scroll a page | Use the mouse wheel. On a touchscreen, swipe. |
| Make everything bigger or smaller | Drag **Settings → Menu scale**. The window grows with it. |
| Keep the menu above other windows | Turn on **Settings → Always on top**. |
| See through the window | Lower **Settings → Opacity**. |

### On a phone

The menu floats over the screen and draws its own title bar. A [floating PC panel](integration.md#fit-the-screen) works the same way.

| To | Do this |
| --- | --- |
| Move the menu | Drag the title bar. If it stays put, turn off **Lock menu position** in **Settings**. |
| Collapse or expand | Tap the arrow beside the title. |
| Reopen the menu | Tap the gamepad after closing the menu with **×**. |
| Find more tabs | Swipe across the tab bar, tap the arrows or scroll the wheel over it. |
| Scroll a page | Swipe up or down inside the page. |
| Center the menu | Choose **Settings → Reset defaults**. This also resets the built-in controls. |

## Editing the UI

To skip login, set `showLogin = false` in [config.hpp](../include/shell/config.hpp) and rebuild. The [customization guide](customize.md) covers the title, colors and visible tabs.

## Add a page

Set `showProfiles = true` to try the [example page](profiles.png). Then [add your own tab](pages.md) and [choose its controls](controls.md).

## Dependencies

Include the licenses for [Dear ImGui](../assets/ImGui-LICENSE.txt), [Inter](../assets/OFL.txt) and [Font Awesome Free](../assets/icons/LICENSE.txt) when distributing binaries.
