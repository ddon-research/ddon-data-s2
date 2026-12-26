// Reconstructed from the game's DWARF debug information.
#include <new>
#include "wave_compo_itembox.h"
#include "../../../../slim/slim/basis/base.h"
#include "../../../../slim/slim/codec/bmp.h"
#include "../../../../slim/slim/codec/codec.h"
#include "../../../../slim/slim/codec/gif.h"
#include "../../../../slim/slim/basis/guibase.h"
#include "../../../../slim/slim/codec/ijgjpeg.h"
#include "../../../../slim/slim/codec/libpng.h"
#include "../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_int = int;
extern "C" slim_int ItemboxCompo_GetLowerState(slim_int in_state);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" void TWave_ItemboxCompo_ChangeFocusPaint(TWnd self, slim_bool in_focustype);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" void TWave_ItemboxCompo_ChangeShowLabel(TWnd self, slim_bool in_titleflag);
using TWave = TWave_;
using slim_int = int;
using TWndClassHandle = slim_int;
extern "C" TWndClassHandle TWave_ItemboxCompo_ClassHandle(TWave* in_wave);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" slim_int TWave_ItemboxCompo_GetIndex(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TWave_ItemboxCompo_IsImageInside(TWnd self, slim_int in_x, slim_int in_y);
using TRect = TRect_;
using TWave = TWave_;
using slim_object = void*;
using TWnd = slim_object;
extern "C" TWnd TWave_ItemboxCompo_New(TWnd in_parent, TWave* in_wave, TRect* in_bounds);
using TWave = TWave_;
using TWndClass = TWndClass_;
extern "C" TWndClass* TWave_ItemboxCompo_RegisterClass(TWave* in_wave);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TWave_ItemboxCompo_SetEmpty(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_byte = unsigned char;
using slim_int = int;
extern "C" void TWave_ItemboxCompo_SetImage(TWnd self, slim_byte* in_data, slim_int in_len, slim_int in_type);
using TRect = TRect_;
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TWave_ItemboxCompo_SetImageRect(TWnd self, TRect* in_bound);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TWave_ItemboxCompo_SetIndex(TWnd self, slim_int in_index);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TWave_ItemboxCompo_SetItemMode(TWnd self, slim_int in_mode);
using TWave = TWave_;
extern "C" void TWave_ItemboxCompo_UnregisterClass(TWave* in_wave);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_WndBehaviorProc(TWnd self, TEvent* in_event) __asm__("TItemboxCompo_WndBehaviorProc");
static __attribute__((used)) slim_bool TItemboxCompo_WndBehaviorProc(TWnd self, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_WndBehaviorProc")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_opaque = slim_opaque_*;
static slim_bool TItemboxCompo_HandleInitialize(TWnd self, slim_opaque in_arg, TEvent* in_event) __asm__("TItemboxCompo_HandleInitialize");
static __attribute__((used)) slim_bool TItemboxCompo_HandleInitialize(TWnd self, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandleInitialize")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_HandleFinalize(TWnd self, TEvent* in_event) __asm__("TItemboxCompo_HandleFinalize");
static __attribute__((used)) slim_bool TItemboxCompo_HandleFinalize(TWnd self, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandleFinalize")
    return {};
}

using TEvent = TEvent_;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) __asm__("TItemboxCompo_HandlePaint");
static __attribute__((used)) slim_bool TItemboxCompo_HandlePaint(TWnd self, TGraphics* in_g, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandlePaint")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TItemboxCompo_HandleKeyRelease(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("TItemboxCompo_HandleKeyRelease");
static __attribute__((used)) slim_bool TItemboxCompo_HandleKeyRelease(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandleKeyRelease")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TItemboxCompo_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) __asm__("TItemboxCompo_HandleMouseDown");
static __attribute__((used)) slim_bool TItemboxCompo_HandleMouseDown(TWnd self, slim_int in_x, slim_int in_y, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandleMouseDown")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_HandleGotFocus(TWnd self, TWnd in_lost, TEvent* in_event) __asm__("TItemboxCompo_HandleGotFocus");
static __attribute__((used)) slim_bool TItemboxCompo_HandleGotFocus(TWnd self, TWnd in_lost, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandleGotFocus")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_HandleLostFocus(TWnd self, TWnd in_got, TEvent* in_event) __asm__("TItemboxCompo_HandleLostFocus");
static __attribute__((used)) slim_bool TItemboxCompo_HandleLostFocus(TWnd self, TWnd in_got, TEvent* in_event) {
    DDON_STUB("TItemboxCompo_HandleLostFocus")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_EndMarquee(TWnd self) __asm__("TItemboxCompo_EndMarquee");
static __attribute__((used)) slim_bool TItemboxCompo_EndMarquee(TWnd self) {
    DDON_STUB("TItemboxCompo_EndMarquee")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void TItemboxCompo_ChangeIconTimerProc(TWnd self, slim_opaque in_arg) __asm__("TItemboxCompo_ChangeIconTimerProc");
static __attribute__((used)) void TItemboxCompo_ChangeIconTimerProc(TWnd self, slim_opaque in_arg) {
    DDON_STUB("TItemboxCompo_ChangeIconTimerProc")
    /* stub */
}

using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void TItemboxCompo_MarqueeTimerProc(TWnd self, slim_opaque in_arg) __asm__("TItemboxCompo_MarqueeTimerProc");
static __attribute__((used)) void TItemboxCompo_MarqueeTimerProc(TWnd self, slim_opaque in_arg) {
    DDON_STUB("TItemboxCompo_MarqueeTimerProc")
    /* stub */
}

using TRect = TRect_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static void ItemboxCompo_GetDrawTitleArea(TWnd self, TRect* out_r, slim_int in_state) __asm__("ItemboxCompo_GetDrawTitleArea");
static __attribute__((used)) void ItemboxCompo_GetDrawTitleArea(TWnd self, TRect* out_r, slim_int in_state) {
    DDON_STUB("ItemboxCompo_GetDrawTitleArea")
    /* stub */
}

using slim_word = unsigned int;
using TColor = slim_word;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_GetItemTextColor(TWnd self, TColor* out_color) __asm__("TItemboxCompo_GetItemTextColor");
static __attribute__((used)) slim_bool TItemboxCompo_GetItemTextColor(TWnd self, TColor* out_color) {
    DDON_STUB("TItemboxCompo_GetItemTextColor")
    return {};
}

using slim_word = unsigned int;
using TColor = slim_word;
using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TItemboxCompo_SetFont(TWnd self, TGraphics* in_g, slim_int in_type, TColor in_color) __asm__("TItemboxCompo_SetFont");
static __attribute__((used)) slim_bool TItemboxCompo_SetFont(TWnd self, TGraphics* in_g, slim_int in_type, TColor in_color) {
    DDON_STUB("TItemboxCompo_SetFont")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TItemboxCompo_StartMarquee(TWnd self, slim_int in_init_delay, slim_int in_delay) __asm__("TItemboxCompo_StartMarquee");
static __attribute__((used)) slim_bool TItemboxCompo_StartMarquee(TWnd self, slim_int in_init_delay, slim_int in_delay) {
    DDON_STUB("TItemboxCompo_StartMarquee")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static void TItemboxCompo_SendActionEvent(TWnd self, slim_int in_type) __asm__("TItemboxCompo_SendActionEvent");
static __attribute__((used)) void TItemboxCompo_SendActionEvent(TWnd self, slim_int in_type) {
    DDON_STUB("TItemboxCompo_SendActionEvent")
    /* stub */
}

using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
static void TItemboxCompo_DrawFocus(TWnd self, TGraphics* in_g) __asm__("TItemboxCompo_DrawFocus");
static __attribute__((used)) void TItemboxCompo_DrawFocus(TWnd self, TGraphics* in_g) {
    DDON_STUB("TItemboxCompo_DrawFocus")
    /* stub */
}

using TGraphics = TGraphics_;
using TItemboxCompoAuxData = TItemboxCompoAuxData_;
using slim_object = void*;
using TWnd = slim_object;
static void TItemboxCompo_ImagePaint(TWnd self, TItemboxCompoAuxData* auxdata, TGraphics* in_g) __asm__("TItemboxCompo_ImagePaint");
static __attribute__((used)) void TItemboxCompo_ImagePaint(TWnd self, TItemboxCompoAuxData* auxdata, TGraphics* in_g) {
    DDON_STUB("TItemboxCompo_ImagePaint")
    /* stub */
}

using TWWWPixelMap = TWWWPixelMap_;
using iTWWWImage = iTWWWImage_;
using slim_int = int;
static slim_int iItemboxCompo_PixelMapToType(iTWWWImage* in_i_image, TWWWPixelMap* in_map) __asm__("iItemboxCompo_PixelMapToType");
static __attribute__((used)) slim_int iItemboxCompo_PixelMapToType(iTWWWImage* in_i_image, TWWWPixelMap* in_map) {
    DDON_STUB("iItemboxCompo_PixelMapToType")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TItemboxCompo_GetPixelMapID(TWnd self, slim_int in_state, slim_int* out_id) __asm__("TItemboxCompo_GetPixelMapID");
static __attribute__((used)) slim_bool TItemboxCompo_GetPixelMapID(TWnd self, slim_int in_state, slim_int* out_id) {
    switch (static_cast<unsigned int>((in_state & -17) - 6)) {
        case 0:
        {
            *out_id = 100521;
            return 1;
        }
        case 1:
        {
            *out_id = 100522;
            return 1;
        }
        case 2:
        {
            *out_id = 100523;
            return 1;
        }
        case 3:
        {
            *out_id = 100524;
            return 1;
        }
        default:
        {
            return 0;
        }
    }
}

using slim_word = unsigned int;
using TColor = slim_word;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TItemboxCompo_GetItemBackGroundColor(TWnd self, TColor* out_color) __asm__("TItemboxCompo_GetItemBackGroundColor");
static __attribute__((used)) slim_bool TItemboxCompo_GetItemBackGroundColor(TWnd self, TColor* out_color) {
    DDON_STUB("TItemboxCompo_GetItemBackGroundColor")
    return {};
}

using TGraphics = TGraphics_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TWave_ItemboxCompo_ShadowPaint(TWnd self, TGraphics* in_g, slim_int in_state) __asm__("TWave_ItemboxCompo_ShadowPaint");
static __attribute__((used)) slim_bool TWave_ItemboxCompo_ShadowPaint(TWnd self, TGraphics* in_g, slim_int in_state) {
    DDON_STUB("TWave_ItemboxCompo_ShadowPaint")
    return {};
}

slim_int ItemboxCompo_GetLowerState(slim_int in_state) {
    return in_state & 15;
}

__attribute__((weak)) TWndClass* TWave_ItemboxCompo_RegisterClass(TWave* in_wave) {
    DDON_STUB("TWave_ItemboxCompo_RegisterClass")
    return nullptr;
}

__attribute__((weak)) void TWave_ItemboxCompo_UnregisterClass(TWave* in_wave) {
    DDON_STUB("TWave_ItemboxCompo_UnregisterClass")
    /* stub */
}

__attribute__((weak)) TWnd TWave_ItemboxCompo_New(TWnd in_parent, TWave* in_wave, TRect* in_bounds) {
    DDON_STUB("TWave_ItemboxCompo_New")
    return {};
}

TWndClassHandle TWave_ItemboxCompo_ClassHandle(TWave* in_wave) {
    return static_cast<TWndClassHandle>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(in_wave->fClassContexts[35]) + 40));
}

__attribute__((weak)) void TWave_ItemboxCompo_SetIndex(TWnd self, slim_int in_index) {
    DDON_STUB("TWave_ItemboxCompo_SetIndex")
    /* stub */
}

__attribute__((weak)) slim_int TWave_ItemboxCompo_GetIndex(TWnd self) {
    DDON_STUB("TWave_ItemboxCompo_GetIndex")
    return {};
}

__attribute__((weak)) void TWave_ItemboxCompo_SetImage(TWnd self, slim_byte* in_data, slim_int in_len, slim_int in_type) {
    DDON_STUB("TWave_ItemboxCompo_SetImage")
    /* stub */
}

__attribute__((weak)) void TWave_ItemboxCompo_SetEmpty(TWnd self) {
    DDON_STUB("TWave_ItemboxCompo_SetEmpty")
    /* stub */
}

__attribute__((weak)) void TWave_ItemboxCompo_SetItemMode(TWnd self, slim_int in_mode) {
    DDON_STUB("TWave_ItemboxCompo_SetItemMode")
    /* stub */
}

__attribute__((weak)) void TWave_ItemboxCompo_ChangeShowLabel(TWnd self, slim_bool in_titleflag) {
    DDON_STUB("TWave_ItemboxCompo_ChangeShowLabel")
    /* stub */
}

__attribute__((weak)) void TWave_ItemboxCompo_ChangeFocusPaint(TWnd self, slim_bool in_focustype) {
    DDON_STUB("TWave_ItemboxCompo_ChangeFocusPaint")
    /* stub */
}

__attribute__((weak)) void TWave_ItemboxCompo_SetImageRect(TWnd self, TRect* in_bound) {
    DDON_STUB("TWave_ItemboxCompo_SetImageRect")
    /* stub */
}

__attribute__((weak)) slim_bool TWave_ItemboxCompo_IsImageInside(TWnd self, slim_int in_x, slim_int in_y) {
    DDON_STUB("TWave_ItemboxCompo_IsImageInside")
    return {};
}

