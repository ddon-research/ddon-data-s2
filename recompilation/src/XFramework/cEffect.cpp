// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cEffect.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "cUnit.h"
#include "sCamera.h"
#include "sUnit.h"
#include "uCamera.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool cSynchronization::isRelation() const {
    // Approximate from the ELF
    if (mpParent != nullptr) {
        if ((mpParent->mBeFlag - 1u) > 1u) {
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cSynchronization::updateDraw(cUnit* pUnit) {
    DDON_STUB("cSynchronization::updateDraw")
    /* stub */
}

__attribute__((weak)) u32 cSynchronization::BoundaryParam::updateDrawView(u32 DrawView) {
    DDON_STUB("cSynchronization::BoundaryParam::updateDrawView")
    return {};
}

__attribute__((weak)) bool cSynchronization::BoundaryParam::isBoundaryCulling(u32 ViewportNo) {
    DDON_STUB("cSynchronization::BoundaryParam::isBoundaryCulling")
    return {};
}

