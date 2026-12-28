// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_menu.h"
#include "../../../../sdk/app/appmngr.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/inet/content.h"
#include "../stdbrwsr.h"
#include "../../common/tabbed_menu_handler.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TBrowserMenu BrowserMenu_New(TStandardBrowser in_browser);
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
extern "C" void TBrowserMenu_Delete(TBrowserMenu self);
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
extern "C" void TBrowserMenu_DoModal(TBrowserMenu self);
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
extern "C" void TBrowserMenu_EndDialog(TBrowserMenu self);
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
using slim_bool = unsigned int;
extern "C" slim_bool TBrowserMenu_IsShowing(TBrowserMenu self);
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
extern "C" void TBrowserMenu_Update(TBrowserMenu self);
using iTBrowserMenu = iTBrowserMenu_;
using TBrowserMenu = iTBrowserMenu* *;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TBrowserMenu_Wnd(TBrowserMenu self);

using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserMenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) __asm__("BrowserMenu_HandleActionProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserMenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) __asm__("BrowserMenu_SetupItemProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_opaque = slim_opaque_*;
static void BrowserMenu_CloseDialogProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) __asm__("BrowserMenu_CloseDialogProc");
using iTTabbedMenuHandler = iTTabbedMenuHandler_;
using TTabbedMenuHandler = iTTabbedMenuHandler* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static void BrowserMenu_GetHelpStringRscIDProc(TTabbedMenuHandler in_handler, slim_int in_nth, slim_int in_idx, slim_opaque in_user_data, slim_int* inout_id) __asm__("BrowserMenu_GetHelpStringRscIDProc");
__attribute__((weak)) TBrowserMenu BrowserMenu_New(TStandardBrowser in_browser) {
    DDON_STUB("BrowserMenu_New")
    return {};
}

__attribute__((weak)) void TBrowserMenu_Delete(TBrowserMenu self) {
    DDON_STUB("TBrowserMenu_Delete")
    /* stub */
}

__attribute__((weak)) TWnd TBrowserMenu_Wnd(TBrowserMenu self) {
    DDON_STUB("TBrowserMenu_Wnd")
    return {};
}

__attribute__((weak)) slim_bool TBrowserMenu_IsShowing(TBrowserMenu self) {
    DDON_STUB("TBrowserMenu_IsShowing")
    return {};
}

__attribute__((weak)) void TBrowserMenu_DoModal(TBrowserMenu self) {
    DDON_STUB("TBrowserMenu_DoModal")
    /* stub */
}

__attribute__((weak)) void TBrowserMenu_EndDialog(TBrowserMenu self) {
    DDON_STUB("TBrowserMenu_EndDialog")
    /* stub */
}

__attribute__((weak)) void TBrowserMenu_Update(TBrowserMenu self) {
    DDON_STUB("TBrowserMenu_Update")
    /* stub */
}

static __attribute__((used)) void BrowserMenu_HandleActionProc(TTabbedMenuHandler in_handler, slim_int in_action_id, slim_opaque in_user_data) {
    DDON_STUB("BrowserMenu_HandleActionProc")
    /* stub */
}

static __attribute__((used)) void BrowserMenu_SetupItemProc(TTabbedMenuHandler in_handler, TWnd in_list, slim_int in_nth, slim_opaque in_user_data) {
    DDON_STUB("BrowserMenu_SetupItemProc")
    /* stub */
}

static __attribute__((used)) void BrowserMenu_CloseDialogProc(TTabbedMenuHandler in_handler, slim_opaque in_user_data) {
    DDON_STUB("BrowserMenu_CloseDialogProc")
    /* stub */
}

static __attribute__((used)) void BrowserMenu_GetHelpStringRscIDProc(TTabbedMenuHandler in_handler, slim_int in_nth, slim_int in_idx, slim_opaque in_user_data, slim_int* inout_id) {
    DDON_STUB("BrowserMenu_GetHelpStringRscIDProc")
    /* stub */
}

