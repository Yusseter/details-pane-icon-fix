# Details Pane Icon Fix

A Windhawk mod for Windows 11 users who keep the **Details** pane open in File Explorer. It stops the pane from making file, folder and desktop icons blurry.

## The problem

File Explorer keeps its icons in small and large sizes that all of its windows and the desktop share. The Details pane sometimes shows a "stack" icon, for example when several items are selected. To draw it, the pane changes the size of the shared icons.

From then on, folder windows and the desktop enlarge the small icons instead of using the large ones. The icons look blurry and lose details such as the app badges on file icons. They stay that way until Explorer is restarted.

With this mod, the pane works on its own copy. The pane looks the same, and the shared icons keep their sizes.

## Requirements

- Windows 11 with the Details pane in File Explorer
- [Windhawk](https://windhawk.net/)

Tested on Windows 11 26H2, build 26300.10253.

## Installation

1. Download `details-pane-icon-fix.wh.cpp` from the newest version on the [Releases](https://github.com/Yusseter/details-pane-icon-fix/releases) page.
2. Open Windhawk and create a new local mod.
3. Replace the mod's source with the contents of the file.
4. Select **Compile Mod** and make sure the mod is enabled.
5. Restart Explorer.

> [!NOTE]
> The mod prevents the problem but doesn't repair icons that are already blurry. That is why Explorer has to be restarted once after the installation.

The mod has no settings.

## Development

### Cause

`ShellItemHelpers::GetShellStockIcon` in `FileExplorerExtensions.dll` gets the shared 256 px image list with `SHGetImageList(SHIL_JUMBO)` and calls `IImageList2::Resize` on it. That list is layered over the shared 48 px list, so both are resized, to 96 px at 100% scaling. Views that need 96 px icons then pick the former 48 px list, whose icons are still loaded at 48 px and stretched.

The mod hooks `SHGetImageList`. When `FileExplorerExtensions.dll` asks for `SHIL_JUMBO`, the mod passes `-1` instead. This undocumented value returns a new list that combines the shared ones and can be resized on its own. The same DLL already uses it for its other icons.

### Checking a change

Icons also look right after a plain Explorer restart, so they don't show whether the mod works. Open the Details pane, select several items and check that the shared 48 px and 256 px lists still have their original sizes.

This command checks the syntax without Windhawk:

```powershell
& 'C:\Program Files\Windhawk\Compiler\bin\clang++.exe' '@C:\Program Files\Windhawk\Compiler\compile_flags.txt' -fsyntax-only details-pane-icon-fix.wh.cpp
```

### VS Code

Press `Ctrl+Shift+B` while the `.wh.cpp` file is active to copy its contents to the clipboard, then paste them into Windhawk and select **Compile Mod**.
