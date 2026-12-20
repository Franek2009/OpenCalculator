# Manual testing of CI artifacts

Download `OpenCalculator-release-assets` from the Package run linked in the PR's
checks. These are test builds, not a published release. Extract the artifact and
verify `sha256sum -c SHA256SUMS` on Arch, or `Get-FileHash -Algorithm SHA256`
for each file against `SHA256SUMS` in PowerShell on Windows. Review before
installing; the installer is unsigned. Test in a disposable account or VM where
possible.

## Arch Linux

Install base-devel, cmake, ninja, qt6-base and catch2 only with your consent.
From the extracted artifact directory, build and inspect the main package:

```sh
makepkg -s
pacman -Qlp ./open-calculator-1.1.0-1-x86_64.pkg.tar.zst
sudo pacman -U ./open-calculator-1.1.0-1-x86_64.pkg.tar.zst
open-calculator
```

Check logo, menu entry, calculations, keyboard input and shortcuts from
`SHORTCUTS.md`. Then remove with `sudo pacman -R open-calculator`. Confirm with
`pacman -Q open-calculator` (should report not installed) and verify the menu
entry and executable are gone. Existing `~/.local/bin/calculator` is untouched.

## Windows 11

Run `OpenCalculator-v1.1.0-windows-x86_64-setup.exe` from the extracted artifact,
review SmartScreen, install for your user, and launch Open Calculator from
Start. Check icon, calculations, shortcuts and upgrade/reinstall. Uninstall
through Settings → Apps → Installed apps and confirm the shortcut and installed
program files disappear. Test the portable ZIP separately by extracting it and
running `bin\OpenCalculator.exe`. Preserve any personal files during removal.
See `SHORTCUTS.md` for optional keyboard configuration and how to undo it.

## Development builds after v1.1.0

On Hyprland, test the [tagged binding](SHORTCUTS.md#reuse-and-focus-one-window)
separately from the command-line test below. Start with the key, calculate
`6*7`, then open a second calculator without the flag. Press the key again.
Verify that the first window receives focus, still shows `42` and accepts
keyboard input. Press the key several times quickly and check that exactly
two calculators remain. Close both before the command-line test.

1. Launch `open-calculator --single-instance` on Linux or
   `.\bin\OpenCalculator.exe --single-instance` from the extracted Windows ZIP.
2. Calculate `6*7`, minimize, then repeat the same launch several times. Check
   that one window remains with the result 42. Repeat with Appearance open.
   Record whether your desktop grants focus. A plain launch should still open
   an independent calculator with empty history.
3. Close Appearance. In the first window replace `6*7` with `Ans+`, then
   press ↑ and ↓. Check the unfinished expression returns. Type `1`, press
   Enter and Ctrl+Shift+C, then paste into
   a scratch document and expect `43`. This replaces your clipboard contents.
4. Open history with Ctrl+H, Tab to the list, select `6*7` with the arrows and
   copy with Ctrl+C. Expect `42`. Press Enter in the list to recall `6*7`.
5. Close both windows and start with the flag again. Check for an empty session.
