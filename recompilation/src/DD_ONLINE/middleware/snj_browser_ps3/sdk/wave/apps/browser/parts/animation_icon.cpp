// Reconstructed from the game's DWARF debug information.
#include <new>
#include "animation_icon.h"
#include "../../../../../slim/slim/basis/base.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TAnimationIconWnd_Finalize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TAnimationIconWnd_Initialize(TWnd self, slim_int* in_bmprsc_ids, slim_int in_frame_num);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TAnimationIconWnd_SetCurrentFrame(TWnd self, slim_int in_frame);
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" void TAnimationIconWnd_SetTimerInterval(TWnd self, slim_int in_interval);
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" void TAnimationIconWnd_SetUserData(TWnd self, slim_opaque in_userdata);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TAnimationIconWnd_StartAnimation(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TAnimationIconWnd_StopAnimation(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TAnimationIconWnd_UpdateFrame(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TAnimationIconWnd_UserData(TWnd self);

using TAnimationIconContext = TAnimationIconContext_;
using slim_int = int;
static TAnimationIconContext* AnimationIconContext_New(slim_int* in_bmprsc_ids, slim_int in_frame_num) __asm__("AnimationIconContext_New");
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool AnimationIconWnd_WBP(TWnd self, TEvent* in_event) __asm__("AnimationIconWnd_WBP");
using TAnimationIconContext = TAnimationIconContext_;
static void TAnimationIconContext_Delete(TAnimationIconContext* self) __asm__("TAnimationIconContext_Delete");
using TAnimationIconContext = TAnimationIconContext_;
using slim_handle = slim_handle_*;
static slim_handle TAnimationIconContext_CurrentPixelMap(TAnimationIconContext* self) __asm__("TAnimationIconContext_CurrentPixelMap");
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
static void TAnimationIconWnd_NextFrameProc(TWnd self, slim_opaque in_ctx) __asm__("TAnimationIconWnd_NextFrameProc");
using TAnimationIconContext = TAnimationIconContext_;
static void TAnimationIconContext_IncrementFrame(TAnimationIconContext* self) __asm__("TAnimationIconContext_IncrementFrame");
__attribute__((weak)) slim_bool TAnimationIconWnd_Initialize(TWnd self, slim_int* in_bmprsc_ids, slim_int in_frame_num) {
    DDON_STUB("TAnimationIconWnd_Initialize")
    return {};
}

static __attribute__((used)) TAnimationIconContext* AnimationIconContext_New(slim_int* in_bmprsc_ids, slim_int in_frame_num) {
    DDON_STUB("AnimationIconContext_New")
    return nullptr;
}

static __attribute__((used)) slim_bool AnimationIconWnd_WBP(TWnd self, TEvent* in_event) {
    DDON_STUB("AnimationIconWnd_WBP")
    return {};
}

__attribute__((weak)) void TAnimationIconWnd_Finalize(TWnd self) {
    DDON_STUB("TAnimationIconWnd_Finalize")
    /* stub */
}

static __attribute__((used)) void TAnimationIconContext_Delete(TAnimationIconContext* self) {
    DDON_STUB("TAnimationIconContext_Delete")
    /* stub */
}

__attribute__((weak)) slim_opaque TAnimationIconWnd_UserData(TWnd self) {
    DDON_STUB("TAnimationIconWnd_UserData")
    return {};
}

__attribute__((weak)) void TAnimationIconWnd_SetUserData(TWnd self, slim_opaque in_userdata) {
    DDON_STUB("TAnimationIconWnd_SetUserData")
    /* stub */
}

__attribute__((weak)) void TAnimationIconWnd_SetTimerInterval(TWnd self, slim_int in_interval) {
    DDON_STUB("TAnimationIconWnd_SetTimerInterval")
    /* stub */
}

__attribute__((weak)) void TAnimationIconWnd_SetCurrentFrame(TWnd self, slim_int in_frame) {
    DDON_STUB("TAnimationIconWnd_SetCurrentFrame")
    /* stub */
}

__attribute__((weak)) void TAnimationIconWnd_UpdateFrame(TWnd self) {
    DDON_STUB("TAnimationIconWnd_UpdateFrame")
    /* stub */
}

static __attribute__((used)) slim_handle TAnimationIconContext_CurrentPixelMap(TAnimationIconContext* self) {
    return self->fPixelMapArray[self->fCurrentFrameNum];
}

__attribute__((weak)) void TAnimationIconWnd_StartAnimation(TWnd self) {
    DDON_STUB("TAnimationIconWnd_StartAnimation")
    /* stub */
}

static __attribute__((used)) void TAnimationIconWnd_NextFrameProc(TWnd self, slim_opaque in_ctx) {
    DDON_STUB("TAnimationIconWnd_NextFrameProc")
    /* stub */
}

__attribute__((weak)) void TAnimationIconWnd_StopAnimation(TWnd self) {
    DDON_STUB("TAnimationIconWnd_StopAnimation")
    /* stub */
}

static __attribute__((used)) void TAnimationIconContext_IncrementFrame(TAnimationIconContext* self) {
    self->fCurrentFrameNum = (self->fCurrentFrameNum + 1) % self->fFrameNum;
}

