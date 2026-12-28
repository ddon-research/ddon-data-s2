// Reconstructed from the game's DWARF debug information.
#include <new>
#include "base.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TAnimationIconWnd_StartAnimation(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TAnimationIconWnd_UserData(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TConnectionIconWnd_EndConnection(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TConnectionIconWnd_Finalize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool TConnectionIconWnd_Initialize(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" void TConnectionIconWnd_SetConnected(TWnd self, slim_bool in_connected);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TConnectionIconWnd_StartConnection(TWnd self);

using slim_object = void*;
using TWnd = slim_object;
static void TConnectionIconWnd_Update(TWnd self) __asm__("TConnectionIconWnd_Update");
__attribute__((weak)) slim_bool TConnectionIconWnd_Initialize(TWnd self) {
    DDON_STUB("TConnectionIconWnd_Initialize")
    return {};
}

__attribute__((weak)) void TConnectionIconWnd_Finalize(TWnd self) {
    DDON_STUB("TConnectionIconWnd_Finalize")
    /* stub */
}

__attribute__((weak)) void TConnectionIconWnd_EndConnection(TWnd self) {
    DDON_STUB("TConnectionIconWnd_EndConnection")
    /* stub */
}

void TConnectionIconWnd_StartConnection(TWnd self) {
    TAnimationIconWnd_UserData(self)->fDummy = 1;
    TAnimationIconWnd_StartAnimation(self);
}

static __attribute__((used)) void TConnectionIconWnd_Update(TWnd self) {
    DDON_STUB("TConnectionIconWnd_Update")
    /* stub */
}

__attribute__((weak)) void TConnectionIconWnd_SetConnected(TWnd self, slim_bool in_connected) {
    DDON_STUB("TConnectionIconWnd_SetConnected")
    /* stub */
}

