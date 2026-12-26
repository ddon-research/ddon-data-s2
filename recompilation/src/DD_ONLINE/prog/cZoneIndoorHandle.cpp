// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneLayout.h"
#include "nDDOUtility.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cZoneIndoorHandle::cZoneIndoorHandle() {
    for (u32 i = 0; i < 5; i++) {
        mHandles.elems[i] = cZoneLayout::INVALID_HANDLE;
    }
}

void cZoneIndoorHandle::clear() {
    for (u32 i = 0; i < 5; i++) {
        mHandles.elems[i] = cZoneLayout::INVALID_HANDLE;
    }
}

