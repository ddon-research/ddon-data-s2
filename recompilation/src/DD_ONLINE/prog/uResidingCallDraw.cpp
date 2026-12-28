// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uResidingCallDraw.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDebug.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uResidingCallDraw::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uResidingCallDraw::MyDTI uResidingCallDraw::DTI("uResidingCallDraw", &::cUnit::DTI, 96ul, 0u, 3u);

MtObject* uResidingCallDraw::MyDTI::newInstance() const {
    return new (16u) uResidingCallDraw;
}

void* uResidingCallDraw::operator new(size_t sz, u32 align) {
    return uResidingCallDraw::getAllocator()->memAlloc(sz, align, uResidingCallDraw::DTI.getID());
}

uResidingCallDraw::uResidingCallDraw() {
    mfCallDraw = nullptr;
    mpCallObject = nullptr;
    mpLive = nullptr;
    mDrawMode = 1;
}

uResidingCallDraw::~uResidingCallDraw() {
    if (mpLive != nullptr) {
        *mpLive = 0;
    }
    mfCallDraw = nullptr;
    mpCallObject = nullptr;
}

const MtDTI& uResidingCallDraw::getDTI() const {
    return uResidingCallDraw::DTI;
}

void uResidingCallDraw::draw(cDraw* pdraw) {
    if (mpCallObject != nullptr && mfCallDraw != nullptr) {
        mfCallDraw(mpCallObject, pdraw);
        return;
    }
    MtDebug::mInstance.abort("residing call draw failure.");
}

