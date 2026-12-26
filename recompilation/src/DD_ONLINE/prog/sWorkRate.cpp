// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sWorkRate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sWorkRate::getDTI() const {
    return sWorkRate::DTI;
}

void* sWorkRate::operator new(size_t sz, u32 align) {
    return sWorkRate::getAllocator()->memAlloc(sz, align, sWorkRate::DTI.getID());
}

sWorkRate::sWorkRate() {
    mpInstance = this;
    initialize();
    setThreadSafe(true);
}

sWorkRate::~sWorkRate() {
}

void sWorkRate::move() {
    for (u32 i = 0; i < 6; i++) {
        if (mMoveTimer[i] <= -1.0f) {
            mMoveTimer[i] = -1.0f;
        } else if (!sMain::getInstance()->isPause()) {
            mMoveTimer[i] -= sMain::getInstance()->getDeltaTime();
            if (mMoveTimer[i] < 0.0f) {
                mMoveTimer[i] = -1.0f;
                mRate[i] = 1.0f;
                mPrio[i] = -1;
            }
        }
    }
}

void sWorkRate::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRate", &mRate[0], 32u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveTimer", &mMoveTimer[0], 32u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "mPrio", &mPrio[0], 32u, 6u);
}

f32 sWorkRate::calc(u32 bit) {
    f32 sysRate = sMain::getInstance()->getDeltaTime();
    f32 rate = calcRaw(bit);
    return sysRate * rate;
}

f32 sWorkRate::calcRaw(u32 bit) {
    f32 rate = 1.0f;
    for (s32 i = 0; i < 6; i++) {
        if ((bit & (1u << i)) != 0) {
            rate *= mRate[i];
        }
    }
    return rate;
}

inline sWorkRate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sWorkRate::MyDTI sWorkRate::DTI("sWorkRate", &::cSystem::DTI, 96ul, 0u, 0u);

sWorkRate* sWorkRate::mpInstance;

MtObject* sWorkRate::MyDTI::newInstance() const {
    return new (16u) sWorkRate;
}

