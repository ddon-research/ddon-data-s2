// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGrassReceiver.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawTexture.h"
#include "sGrass.h"
#include "uGrass.h"
#include "uGrass2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uGrassReceiver::usage() {
}

const MtDTI& uGrassReceiver::getDTI() const {
    return uGrassReceiver::DTI;
}

uGrassReceiver::~uGrassReceiver() {
    (sGrass::mpInstance)->sGrass::releaseLightMask();
}

void uGrassReceiver::setup() {
}

void uGrassReceiver::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
}

MtUI* uGrassReceiver::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uGrassReceiver::sync() {
    DDON_STUB("uGrassReceiver::sync")
    /* stub */
}

void uGrassReceiver::draw(cDraw* pdraw) {
    if (!mUsingPointMap) {
        return;
    }
    if (((pdraw->mContext.drawmode & mDrawMode) & 1u) == 0) {
        return;
    }
    drawPointMap(pdraw);
}

__attribute__((weak)) void uGrassReceiver::drawPointMap(cDraw* pdraw) {
    DDON_STUB("uGrassReceiver::drawPointMap")
    /* stub */
}

inline uGrassReceiver::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrassReceiver::MyDTI uGrassReceiver::DTI("uGrassReceiver", &::cUnit::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* uGrassReceiver::MyDTI::newInstance() const {
    DDON_STUB("uGrassReceiver::MyDTI::newInstance")
    return nullptr;
}

