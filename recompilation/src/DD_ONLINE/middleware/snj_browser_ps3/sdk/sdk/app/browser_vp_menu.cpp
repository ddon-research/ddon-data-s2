// Reconstructed from the game's DWARF debug information.
#include <new>
#include "appmngr.h"
#include "../../../slim/slim/basis/base.h"
#include "../../wave/apps/browser/stdbrwsr.h"
#include "../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TDecoDialogCompo_Delete(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TVPMenu_Delete(TWnd self);
using slim_object = void*;
using TWnd = slim_object;
using slim_opaque = slim_opaque_*;
extern "C" slim_opaque TVPMenu_DoModal(TWnd self);

__attribute__((weak)) slim_opaque TVPMenu_DoModal(TWnd self) {
    DDON_STUB("TVPMenu_DoModal")
    return {};
}

void TVPMenu_Delete(TWnd self) {
    if (self != nullptr) {
        TDecoDialogCompo_Delete(self);
    }
}

