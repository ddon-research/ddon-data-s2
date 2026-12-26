// Reconstructed from the game's DWARF debug information.
#include <new>
#include "base.h"
#include "../../../sdk/wave/apps/browser/stdbrwsr.h"
#include "../wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TDecoDialogCompo_Delete(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TSearchMenu_Delete(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TSearchMenu_DoModal(TWnd self);

__attribute__((weak)) slim_opaque TSearchMenu_DoModal(TWnd self) {
    DDON_STUB("TSearchMenu_DoModal")
    return {};
}

void TSearchMenu_Delete(TWnd self) {
    if (self != nullptr) {
        TDecoDialogCompo_Delete(self);
    }
}

