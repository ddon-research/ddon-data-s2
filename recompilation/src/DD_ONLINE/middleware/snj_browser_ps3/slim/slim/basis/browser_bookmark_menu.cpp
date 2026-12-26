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
extern "C" void TBookmarkMenu_Delete(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TBookmarkMenu_DoModal(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TDecoDialogCompo_Delete(TWnd self);

__attribute__((weak)) slim_opaque TBookmarkMenu_DoModal(TWnd self) {
    DDON_STUB("TBookmarkMenu_DoModal")
    return {};
}

void TBookmarkMenu_Delete(TWnd self) {
    if (self != nullptr) {
        TDecoDialogCompo_Delete(self);
    }
}

