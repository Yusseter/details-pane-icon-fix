// ==WindhawkMod==
// @id              details-pane-icon-fix
// @name            Details Pane Icon Fix
// @description     Keeps file and desktop icons sharp after File Explorer's Details pane has been used.
// @version         1.0.0
// @author          Yusseter
// @github          https://github.com/Yusseter
// @homepage        https://github.com/Yusseter/details-pane-icon-fix
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Details Pane Icon Fix

The Windows 11 Details pane sometimes draws a "stack" icon, for example when
several items are selected. To get it at the right size, the pane resizes the
icon lists that the whole Explorer process shares. From then on, folder windows
and the desktop stretch the small 48 px icons instead of using the 256 px ones,
so the icons look blurry until Explorer is restarted.

This mod gives the pane its own icon list to resize. The pane shows the same
icon, and the shared lists keep their original sizes.

Restart Explorer once after installing the mod if the icons are already blurry.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <commoncontrols.h>
#include <shellapi.h>

// Undocumented: returns a new list that combines the shared ones and has its own size.
constexpr int kPrivateImageList = -1;

using SHGetImageList_t = decltype(&SHGetImageList);
SHGetImageList_t SHGetImageList_Original;

HRESULT WINAPI SHGetImageList_Hook(int iImageList, REFIID riid, void** ppvObj) {
    HMODULE caller;
    if (iImageList == SHIL_JUMBO &&
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (PCWSTR)__builtin_return_address(0), &caller) &&
        caller == GetModuleHandleW(L"FileExplorerExtensions.dll")) {
        Wh_Log(L"Giving the Details pane its own icon list");
        iImageList = kPrivateImageList;
    }

    return SHGetImageList_Original(iImageList, riid, ppvObj);
}

BOOL Wh_ModInit() {
    // The shell32 export only jumps to this one, so the return address is still the caller's.
    HMODULE storage = LoadLibraryExW(L"windows.storage.dll", nullptr,
                                     LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto target =
        storage ? (SHGetImageList_t)GetProcAddress(storage, "SHGetImageList")
                : nullptr;
    if (!target) {
        Wh_Log(L"SHGetImageList not found");
        return FALSE;
    }

    return WindhawkUtils::SetFunctionHook(target, SHGetImageList_Hook,
                                          &SHGetImageList_Original);
}
