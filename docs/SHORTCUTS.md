# Manual calculator key setup

The application does not register a global key or alter desktop settings.
Before assigning a key, inspect existing bindings, record any binding you choose
to replace, and restore it when undoing your change. Some keyboards, firmware,
drivers or desktop services intercept the calculator key; it may be named
`XF86Calculator` or report a different key. A normal unused key combination is
an alternative. Each launch opens a separate window by default.

## Optional window reuse (development builds after v1.1.0)

Use `open-calculator --single-instance` as the command on Linux. On Hyprland,
see [Reuse and focus one window](#reuse-and-focus-one-window) below.
On Windows, keep the executable path unchanged and supply `--single-instance`
as a program argument. Remove the argument to restore the default behavior.

The first launch with this flag opens a calculator. Later launches with the
same flag and user runtime directory ask that window to come forward. Windows
opened without the flag stay independent. The calculator uses a local socket
or named pipe while the window is open. It sends no expressions or results.
Closing the window ends the session. If the local connection fails, another
window can open. Desktop focus policies may prevent raising the window.

## Hyprland

These examples use Hyprland 0.57.2 Lua syntax. Check `hyprctl binds` for
`XF86Calculator` first. Choose **one** binding below. If you already have
a calculator binding, save it before replacing it. The window rule is optional
and works with either binding.

### Open a new window on each press

This works with v1.1.0 and later.

```lua
hl.bind("XF86Calculator", hl.dsp.exec_cmd("open-calculator"))
```

### Reuse and focus one window

Requires a development build with `--single-instance`. Close any existing
single-instance window after saving calculations you need, then launch with
the key first. Hyprland tags the window it launches. Subsequent presses focus
that window even if you have opened another calculator independently.

```lua
local function openCalculator()
    local selector = "tag:^open-calculator-key[*]?$"
    if hl.get_window(selector) then
        hl.dispatch(hl.dsp.focus({window = selector}))
    else
        hl.exec_cmd("open-calculator --single-instance", {tag = "open-calculator-key"})
    end
end
hl.bind("XF86Calculator", openCalculator)
```

Check `hyprctl clients` for the tag `open-calculator-key` or
`open-calculator-key*`. A window started from a terminal with the flag can
receive the launch request without acquiring the tag or keyboard focus.
The binding leaves the global focus policy unchanged.

### Float and center the calculator

```lua
hl.window_rule({
    match = { class = "^(io[.]github[.]Franek2009[.]OpenCalculator|OpenCalculator)$" },
    float = true, center = true, size = { 480, 560 },
})
```

The rule matches the native Wayland app ID and the XWayland class. The minimum
size is 420×480. The scientific shelf and history may need more space.

### Verify and undo

Reload your configuration and test on each monitor. For window reuse, calculate
`6*7`, switch to another window and press the calculator key again. Check that
the original window has focus and still shows `42`. To undo, remove only the
binding, function and rule you added, restore any previous binding and reload.

In an isolated Hyprland 0.57.2 session at 1280×720 and scale 1, the 480×560
window was centered. A virtual keyboard sent Linux `KEY_CALC` (140). The
tagged window regained focus in three trials and six rapid presses opened
no duplicates. Physical keyboard and vendor-specific behavior remain manual
checks. The centering rule was also tested at 1920×1080.

Older hyprlang configurations use different syntax. Consult the wiki for your
installed version. [Binds](https://wiki.hypr.land/0.57.0/configuring/core/binds/),
[dispatchers](https://wiki.hypr.land/0.57.0/configuring/core/dispatchers/),
[window rules](https://wiki.hypr.land/0.57.0/configuring/core/rules/window-rules/).

## KDE Plasma

Documentation-based; not tested in this change. In System Settings → Keyboard →
Shortcuts, add the installed Open Calculator application if needed, select its launch
action, then choose a custom shortcut and press the key. Plasma versions differ
in labels and the location of the application-add button. Review any conflict
before accepting it. Remove the custom shortcut in the same panel and restore
any previous assignment. [KDE shortcuts](https://docs.kde.org/stable_kf6/en/plasma-desktop/plasma-desktop/shortcuts.html).

## GNOME

Documentation-based; not tested in this change. In Settings → Keyboard → View
and Customize Shortcuts → Custom Shortcuts, add a shortcut named Open Calculator with
command `open-calculator`, then press the desired key. Names differ by GNOME
version. If a conflict is shown, choose whether to replace it only after recording
it. Remove the custom shortcut and restore the previous assignment to undo.
[GNOME keyboard shortcuts](https://help.gnome.org/gnome-help/keyboard-shortcuts-set).

## Xfce

Documentation-based; not tested in this change. Open Settings → Keyboard →
Application Shortcuts, choose Add, enter `open-calculator`, and press the key.
Inspect existing entries first; confirm any conflict only if you intend to replace
it. Remove the new entry and restore the previous one to undo. Labels vary by
version. [Xfce keyboard settings](https://docs.xfce.org/xfce/xfce4-settings/keyboard).

## Windows

Documentation-based; not tested with a physical calculator key. In PowerToys →
Keyboard Manager → Remap a shortcut, add an input using the detected key and
select **Run program** with the installed path
`%LOCALAPPDATA%\Programs\OpenCalculator\bin\OpenCalculator.exe` (expand it or
browse to the executable if the editor does not expand variables). Check existing
mappings and system/vendor bindings first. If the key cannot be detected or run
program is unavailable in your PowerToys version, use another shortcut or the
keyboard vendor's tool. Remove the mapping to undo and restore any previous one.
PowerToys must be running with Keyboard Manager enabled; it is optional and not
installed or started by Open Calculator. [Microsoft PowerToys](https://learn.microsoft.com/en-us/windows/powertoys/keyboard-manager).
