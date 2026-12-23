[Docs](README.md) / Controls

# Build a page from controls

This example puts every page control in one tab. It only changes the preview. Try switching **Alerts** off, then back on. Your choices stay put until you press **Reset alerts** or restart.

## Copy the Alerts page

Save this as `include/shell/alerts.hpp`.

```cpp
#pragma once

#include <shell/menu.hpp>

namespace shell {

struct Alerts {
    bool enabled = true;
    bool sound = false;
    bool badge = true;
    int position = 0;
    int style = 1;
    float seconds = 3;

    void operator()(ui::Controls& ui, Menu&) {
        ui.toggle("Alerts", enabled);
        if (enabled) {
            ui.checks({{"Sound", &sound}, {"Badge", &badge}});
            ui.dropdown("Position", {"Top", "Bottom"}, position);
            if (ui.section("Appearance")) {
                ui.choices({"Compact", "Full"}, style);
                ui.slider("Duration", seconds, 1, 10, 0.5f, "%.1f s");
            }
        }
        if (ui.button("Reset alerts"))
            *this = {};
    }
};

}
```

In [list.cpp](../src/pages/list.cpp), add `#include <shell/alerts.hpp>` with the other includes. Put `addPage("Alerts", Alerts{});` above the final `selectPage` call. Rebuild and open **Alerts**.

## Pick a control

| Use | For | Value |
| --- | --- | --- |
| `toggle` | One on/off switch | A `bool` |
| `checks` | Several independent switches | Pairs of labels and pointers like `&sound` |
| `choices` | One choice from a short list | An `int` starting at 0 |
| `dropdown` | One choice in less space | An `int` starting at 0 |
| `section` | A collapsible group | Returns true while expanded |
| `slider` | A number within a range | A `float`, minimum, maximum, step and format |
| `button` | A single action | Returns true on the frame you press it |

For **Duration**, the slider moves from 1 to 10 in half-second steps. `"%.1f s"` displays `3.0 s`. Use `"%.0f%%"` for a whole percentage. Keep the step positive and the maximum above the minimum.

The same code works everywhere. In a [PC window](window.png) the shell lays the rows out for a mouse. `toggle` becomes a switch at the right edge, sliders and dropdowns line up in one column on the right and a button takes only the width it needs.

## Keep values between frames

The draw function runs every frame. Put a page's private values above `operator()`, as in **Alerts**. A local `bool` inside the function would start over every frame.

For a shared setting, add a field to [Options](../include/shell/options.hpp) and use `menu.options` from a [named callback](pages.md#make-a-display-tab). **Reset defaults** resets those shared values. The Alerts button resets just its own page.

## Fit a smaller screen

Write controls in the order you want them. Checks and choices wrap into rows. Sliders and dropdowns put long labels above the field when needed. Use distinct labels on the same page, especially for sections and popups.

For text input, see the [login layout](../src/pages/login.cpp) and its [text field helper](../src/ui/text_field.cpp). Text fields are internal to the preview. The [public controls header](../include/shell/controls.hpp) lists the page API.
