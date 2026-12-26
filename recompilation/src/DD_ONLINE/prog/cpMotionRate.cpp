// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpMotionRate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpMotionRate::getDTI() const {
    return cpMotionRate::DTI;
}

void* cpMotionRate::operator new(size_t sz, u32 align) {
    return cpMotionRate::getAllocator()->memAlloc(sz, align, cpMotionRate::DTI.getID());
}

cpMotionRate::cpMotionRate() {
    mSeqPage = 1;
    mSeqNo = 22;
    mMkfNo = 2;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 168) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 160) = 0;
    mSpeed[0] = 1.0f;
    mSpeed[1] = 1.0f;
    mSpeed[2] = 1.0f;
    mSpeed[3] = 1.0f;
    mSaveMotSpeed[0] = 1.0f;
    mSaveMotSpeed[1] = 1.0f;
    mSaveMotSpeed[2] = 1.0f;
    mSaveMotSpeed[3] = 1.0f;
    mSpeed[4] = 1.0f;
    mSpeed[5] = 1.0f;
    mSaveMotSpeed[4] = 1.0f;
    mSaveMotSpeed[5] = 1.0f;
    mSpeed[6] = 1.0f;
    mSpeed[7] = 1.0f;
    mSaveMotSpeed[6] = 1.0f;
    mSaveMotSpeed[7] = 1.0f;
}

cpMotionRate::~cpMotionRate() {
}

void cpMotionRate::saveMotionSpeed(uDDOModel* pModel) {
    mSaveMotSpeed[0] = pModel->mMotion[0].mSpeed;
    mSaveMotSpeed[1] = pModel->mMotion[1].mSpeed;
    mSaveMotSpeed[2] = pModel->mMotion[2].mSpeed;
    mSaveMotSpeed[3] = pModel->mMotion[3].mSpeed;
    mSaveMotSpeed[4] = pModel->mMotion[4].mSpeed;
    mSaveMotSpeed[5] = pModel->mMotion[5].mSpeed;
    mSaveMotSpeed[6] = pModel->mMotion[6].mSpeed;
    mSaveMotSpeed[7] = pModel->mMotion[7].mSpeed;
}

void cpMotionRate::loadMotionSpeed(uDDOModel* pModel) {
    pModel->mMotion[0].mSpeed = mSaveMotSpeed[0];
    pModel->mMotion[1].mSpeed = mSaveMotSpeed[1];
    pModel->mMotion[2].mSpeed = mSaveMotSpeed[2];
    pModel->mMotion[3].mSpeed = mSaveMotSpeed[3];
    pModel->mMotion[4].mSpeed = mSaveMotSpeed[4];
    pModel->mMotion[5].mSpeed = mSaveMotSpeed[5];
    pModel->mMotion[6].mSpeed = mSaveMotSpeed[6];
    pModel->mMotion[7].mSpeed = mSaveMotSpeed[7];
}

__attribute__((weak)) void cpMotionRate::setMotionSpeed(uDDOModel* pModel) {
    DDON_STUB("cpMotionRate::setMotionSpeed")
    /* stub */
}

inline cpMotionRate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpMotionRate::MyDTI cpMotionRate::DTI("cpMotionRate", &::cpComponent::DTI, 176ul, 0u, 0u);

MtObject* cpMotionRate::MyDTI::newInstance() const {
    return new (16u) cpMotionRate;
}

