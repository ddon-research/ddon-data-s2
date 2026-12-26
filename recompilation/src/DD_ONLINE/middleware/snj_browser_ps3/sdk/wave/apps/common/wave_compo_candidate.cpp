// Reconstructed from the game's DWARF debug information.
#include <new>
#include "wave_compo_candidate.h"
#include "../../../../slim/slim/basis/base.h"
#include "candcomp.h"
#include "../../../../slim/slim/basis/coll_s.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TCandidateCompo_IsSelectedItem(TWnd self, slim_int in_index);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TCandidateCompo_ItemFlag(TWnd self, slim_int in_index);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TCandidateCompo_ItemHeight(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TCandidateCompo_ItemIndexByPosition(TWnd self, slim_int in_x, slim_int in_y);
using TRect = TRect_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TCandidateCompo_ItemRect(TWnd self, slim_int in_index, TRect* out_r);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TCandidateCompo_SetCurrentPage(TWnd self, slim_int in_page);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TCandidateCompo_SetCurrentSelectedItem(TWnd self, slim_int in_index);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TCandidateCompo_ShowingItems(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TCandidateCompo_State(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TCandidateCompo_TopIndexOfCurrentPage(TWnd self);
using TCandidateCompoMode = TCandidateCompoMode_;
using TWave = TWave_;
extern "C" TCandidateCompoMode* TWave_CandidateCompo_ClassMode(TWave* in_wave);
using TCandidateCompoStyle = TCandidateCompoStyle_;
using TWave = TWave_;
extern "C" TCandidateCompoStyle* TWave_CandidateCompo_ClassStyle(TWave* in_wave);
using TWave = TWave_;
using TWndClass = TWndClass_;
extern "C" TWndClass* TWave_CandidateCompo_RegisterClass(TWave* in_wave);
using TWave = TWave_;
extern "C" void TWave_CandidateCompo_UnregisterClass(TWave* in_wave);

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static slim_int TCandidateCompo_TopIndexOfPage(TWnd self, slim_int in_page) __asm__("TCandidateCompo_TopIndexOfPage");
static __attribute__((used)) slim_int TCandidateCompo_TopIndexOfPage(TWnd self, slim_int in_page) {
    DDON_STUB("TCandidateCompo_TopIndexOfPage")
    return {};
}

using TCandidateCompoItemList = TCandidateCompoItemList_;
using slim_int = int;
using slim_pix = slim_pix_*;
static slim_pix TCandidateCompoItemList_NthChild(TCandidateCompoItemList* self, slim_pix in_parent, slim_int in_n, slim_int in_items) __asm__("TCandidateCompoItemList_NthChild");
static __attribute__((used)) slim_pix TCandidateCompoItemList_NthChild(TCandidateCompoItemList* self, slim_pix in_parent, slim_int in_n, slim_int in_items) {
    DDON_STUB("TCandidateCompoItemList_NthChild")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
static void TCandidateCompo_Layout(TWnd self) __asm__("TCandidateCompo_Layout");
static __attribute__((used)) void TCandidateCompo_Layout(TWnd self) {
    DDON_STUB("TCandidateCompo_Layout")
    /* stub */
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static void TCandidateCompo_InvalItemRect(TWnd self, slim_int in_index) __asm__("TCandidateCompo_InvalItemRect");
static __attribute__((used)) void TCandidateCompo_InvalItemRect(TWnd self, slim_int in_index) {
    DDON_STUB("TCandidateCompo_InvalItemRect")
    /* stub */
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static void TCandidateCompo_SendActionEvent(TWnd self, slim_int in_action) __asm__("TCandidateCompo_SendActionEvent");
static __attribute__((used)) void TCandidateCompo_SendActionEvent(TWnd self, slim_int in_action) {
    DDON_STUB("TCandidateCompo_SendActionEvent")
    /* stub */
}

using TCandidateCompoItemList = TCandidateCompoItemList_;
using TTreeVisit = TTreeVisit_;
using TCandidateCompoItemListVisit = TTreeVisit;
using slim_bool = unsigned int;
using slim_pix = slim_pix_*;
static slim_bool TCandidateCompoItemList_BeginVisit(TCandidateCompoItemList* self, slim_pix in_pix, TCandidateCompoItemListVisit* inout_visit) __asm__("TCandidateCompoItemList_BeginVisit");
static __attribute__((used)) slim_bool TCandidateCompoItemList_BeginVisit(TCandidateCompoItemList* self, slim_pix in_pix, TCandidateCompoItemListVisit* inout_visit) {
    DDON_STUB("TCandidateCompoItemList_BeginVisit")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_WndBehaviorProc(TWnd self, TEvent* in_event) __asm__("TCandidateCompo_WndBehaviorProc");
static __attribute__((used)) slim_bool TCandidateCompo_WndBehaviorProc(TWnd self, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_WndBehaviorProc")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_opaque = slim_opaque_*;
static slim_bool TCandidateCompo_HandleInitialize(TWnd self, slim_opaque in_auxarg, TEvent* in_event) __asm__("TCandidateCompo_HandleInitialize");
static __attribute__((used)) slim_bool TCandidateCompo_HandleInitialize(TWnd self, slim_opaque in_auxarg, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleInitialize")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_HandleFinalize(TWnd self, TEvent* in_event) __asm__("TCandidateCompo_HandleFinalize");
static __attribute__((used)) slim_bool TCandidateCompo_HandleFinalize(TWnd self, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleFinalize")
    return {};
}

using TEvent = TEvent_;
using TRect = TRect_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_HandleCalcContentRect(TWnd self, TRect* in_frame, TRect* out_content, TEvent* in_event) __asm__("TCandidateCompo_HandleCalcContentRect");
static __attribute__((used)) slim_bool TCandidateCompo_HandleCalcContentRect(TWnd self, TRect* in_frame, TRect* out_content, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleCalcContentRect")
    return {};
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("TCandidateCompo_HandlePaint");
static __attribute__((used)) slim_bool TCandidateCompo_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandlePaint")
    return {};
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_HandleFramePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("TCandidateCompo_HandleFramePaint");
static __attribute__((used)) slim_bool TCandidateCompo_HandleFramePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleFramePaint")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("TCandidateCompo_HandleKeyPress");
static __attribute__((used)) slim_bool TCandidateCompo_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleKeyPress")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleKeyRelease(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("TCandidateCompo_HandleKeyRelease");
static __attribute__((used)) slim_bool TCandidateCompo_HandleKeyRelease(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleKeyRelease")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleMouseMove(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TCandidateCompo_HandleMouseMove");
static __attribute__((used)) slim_bool TCandidateCompo_HandleMouseMove(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleMouseMove")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleMouseEnter(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TCandidateCompo_HandleMouseEnter");
static __attribute__((used)) slim_bool TCandidateCompo_HandleMouseEnter(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleMouseEnter")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleMouseExit(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TCandidateCompo_HandleMouseExit");
static __attribute__((used)) slim_bool TCandidateCompo_HandleMouseExit(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleMouseExit")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TCandidateCompo_HandleMouseDown");
static __attribute__((used)) slim_bool TCandidateCompo_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleMouseDown")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TCandidateCompo_HandleMouseUp(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TCandidateCompo_HandleMouseUp");
static __attribute__((used)) slim_bool TCandidateCompo_HandleMouseUp(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleMouseUp")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_HandleGotFocus(TWnd self, TWnd in_wnd, TEvent* in_event) __asm__("TCandidateCompo_HandleGotFocus");
static __attribute__((used)) slim_bool TCandidateCompo_HandleGotFocus(TWnd self, TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleGotFocus")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TCandidateCompo_HandleLostFocus(TWnd self, TWnd in_wnd, TEvent* in_event) __asm__("TCandidateCompo_HandleLostFocus");
static __attribute__((used)) slim_bool TCandidateCompo_HandleLostFocus(TWnd self, TWnd in_wnd, TEvent* in_event) {
    DDON_STUB("TCandidateCompo_HandleLostFocus")
    return {};
}

using TPreviousCaretInfo = TPreviousCaretInfo_;
static void TPreviousCaretInfo_Tidy(TPreviousCaretInfo* self) __asm__("TPreviousCaretInfo_Tidy");
static __attribute__((used)) void TPreviousCaretInfo_Tidy(TPreviousCaretInfo* self) {
    self->fOriginCaretIndex = -1;
    self->fDestinationCaretIndex = -1;
    self->fKeyCode = 65536;
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static slim_int TCandidateCompo_SetHilightAt(TWnd self, slim_int in_x, slim_int in_y) __asm__("TCandidateCompo_SetHilightAt");
static __attribute__((used)) slim_int TCandidateCompo_SetHilightAt(TWnd self, slim_int in_x, slim_int in_y) {
    slim_int t0 = TCandidateCompo_ItemIndexByPosition(self, in_x, in_y);
    if (t0 > -1) {
        if (TCandidateCompo_IsSelectedItem(self, t0) == 0) {
            TCandidateCompo_SetCurrentSelectedItem(self, t0);
        }
    }
    return t0;
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static slim_int TCandidateCompo_ItemIndexByPageAndLine(TWnd self, slim_int in_page, slim_int in_line, slim_int in_edge, slim_int* out_adjusted_line) __asm__("TCandidateCompo_ItemIndexByPageAndLine");
static __attribute__((used)) slim_int TCandidateCompo_ItemIndexByPageAndLine(TWnd self, slim_int in_page, slim_int in_line, slim_int in_edge, slim_int* out_adjusted_line) {
    DDON_STUB("TCandidateCompo_ItemIndexByPageAndLine")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static slim_int TCandidateCompo_ItemIndexByNeighbor(TWnd self, slim_int in_dir) __asm__("TCandidateCompo_ItemIndexByNeighbor");
static __attribute__((used)) slim_int TCandidateCompo_ItemIndexByNeighbor(TWnd self, slim_int in_dir) {
    DDON_STUB("TCandidateCompo_ItemIndexByNeighbor")
    return {};
}

using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
static void TCandidateCompo_DrawItems(TWnd self, TGraphics* in_g) __asm__("TCandidateCompo_DrawItems");
static __attribute__((used)) void TCandidateCompo_DrawItems(TWnd self, TGraphics* in_g) {
    DDON_STUB("TCandidateCompo_DrawItems")
    /* stub */
}

using TCandidateCompoItem = TCandidateCompoItem_;
using TCandidateCompoItemList = TCandidateCompoItemList_;
using TTreeVisit = TTreeVisit_;
using TCandidateCompoItemListVisit = TTreeVisit;
static TCandidateCompoItem* TCandidateCompoItemList_VisitFirst(TCandidateCompoItemList* self, TCandidateCompoItemListVisit* inout_visit) __asm__("TCandidateCompoItemList_VisitFirst");
static __attribute__((used)) TCandidateCompoItem* TCandidateCompoItemList_VisitFirst(TCandidateCompoItemList* self, TCandidateCompoItemListVisit* inout_visit) {
    DDON_STUB("TCandidateCompoItemList_VisitFirst")
    return nullptr;
}

using TCandidateCompoItemList = TCandidateCompoItemList_;
using slim_bool = unsigned int;
static slim_bool TCandidateCompoItemList_Initialize(TCandidateCompoItemList* self) __asm__("TCandidateCompoItemList_Initialize");
static __attribute__((used)) slim_bool TCandidateCompoItemList_Initialize(TCandidateCompoItemList* self) {
    DDON_STUB("TCandidateCompoItemList_Initialize")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static slim_int TCandidateCompo_HeadOrTailIndexOfPage(TWnd self, slim_int in_page, slim_int in_head) __asm__("TCandidateCompo_HeadOrTailIndexOfPage");
static __attribute__((used)) slim_int TCandidateCompo_HeadOrTailIndexOfPage(TWnd self, slim_int in_page, slim_int in_head) {
    DDON_STUB("TCandidateCompo_HeadOrTailIndexOfPage")
    return {};
}

__attribute__((weak)) slim_int TCandidateCompo_TopIndexOfCurrentPage(TWnd self) {
    DDON_STUB("TCandidateCompo_TopIndexOfCurrentPage")
    return {};
}

__attribute__((weak)) void TCandidateCompo_SetCurrentPage(TWnd self, slim_int in_page) {
    DDON_STUB("TCandidateCompo_SetCurrentPage")
    /* stub */
}

__attribute__((weak)) void TCandidateCompo_SetCurrentSelectedItem(TWnd self, slim_int in_index) {
    DDON_STUB("TCandidateCompo_SetCurrentSelectedItem")
    /* stub */
}

__attribute__((weak)) slim_int TCandidateCompo_State(TWnd self) {
    DDON_STUB("TCandidateCompo_State")
    return {};
}

__attribute__((weak)) slim_bool TCandidateCompo_IsSelectedItem(TWnd self, slim_int in_index) {
    DDON_STUB("TCandidateCompo_IsSelectedItem")
    return {};
}

__attribute__((weak)) slim_int TCandidateCompo_ItemIndexByPosition(TWnd self, slim_int in_x, slim_int in_y) {
    DDON_STUB("TCandidateCompo_ItemIndexByPosition")
    return {};
}

__attribute__((weak)) slim_int TCandidateCompo_ShowingItems(TWnd self) {
    DDON_STUB("TCandidateCompo_ShowingItems")
    return {};
}

__attribute__((weak)) slim_bool TCandidateCompo_ItemRect(TWnd self, slim_int in_index, TRect* out_r) {
    DDON_STUB("TCandidateCompo_ItemRect")
    return {};
}

__attribute__((weak)) slim_int TCandidateCompo_ItemHeight(TWnd self) {
    DDON_STUB("TCandidateCompo_ItemHeight")
    return {};
}

__attribute__((weak)) slim_int TCandidateCompo_ItemFlag(TWnd self, slim_int in_index) {
    DDON_STUB("TCandidateCompo_ItemFlag")
    return {};
}

__attribute__((weak)) TWndClass* TWave_CandidateCompo_RegisterClass(TWave* in_wave) {
    DDON_STUB("TWave_CandidateCompo_RegisterClass")
    return nullptr;
}

__attribute__((weak)) void TWave_CandidateCompo_UnregisterClass(TWave* in_wave) {
    DDON_STUB("TWave_CandidateCompo_UnregisterClass")
    /* stub */
}

__attribute__((weak)) TCandidateCompoStyle* TWave_CandidateCompo_ClassStyle(TWave* in_wave) {
    DDON_STUB("TWave_CandidateCompo_ClassStyle")
    return nullptr;
}

__attribute__((weak)) TCandidateCompoMode* TWave_CandidateCompo_ClassMode(TWave* in_wave) {
    DDON_STUB("TWave_CandidateCompo_ClassMode")
    return nullptr;
}

