// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cJumpParamCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "cpActionSelect.h"
#include "cpInput.h"
#include "../../generated/shared/nDDOMath.h"
#include "rJumpParamTbl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJumpParamCtrl::getDTI() const {
    return cJumpParamCtrl::DTI;
}

__attribute__((weak)) void cJumpParamCtrl::operator delete(void* p_addr) {
    cJumpParamCtrl::getAllocator()->memFree(p_addr);
}

__attribute__((weak)) void cJumpParamCtrl::initialize(uHuman* pHuman, u32 bank, u32 jpIndex, bool isCheckLever) {
    DDON_STUB("cJumpParamCtrl::initialize")
    /* stub */
}

void cJumpParamCtrl::initializeY(uHuman* pHuman, u32 bank, u32 jpIndex) {
    if (pHuman == nullptr) {
        return;
    }
    pHuman->setJumpParam(bank, jpIndex);
    pHuman->mVelocity.y = pHuman->mJumpParam.mSpeedY;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    pHuman->mAcceleration.x = pHuman->mJumpParam.mGravity * MtVector3::AxisY.x;
    pHuman->mAcceleration.y = pHuman->mJumpParam.mGravity * t0;
    pHuman->mAcceleration.z = pHuman->mJumpParam.mGravity * t1;
    pHuman->mAcceleration.pad_ = 0.0f;
}

__attribute__((weak)) void cJumpParamCtrl::initializeMoveRad(uHuman* pHuman, u32 bank, u32 jpIndex) {
    DDON_STUB("cJumpParamCtrl::initializeMoveRad")
    /* stub */
}

void cJumpParamCtrl::initializeG(uHuman* pHuman, u32 bank, u32 jpIndex) {
    if (pHuman == nullptr) {
        return;
    }
    pHuman->setJumpParam(bank, jpIndex);
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    pHuman->mAcceleration.x = pHuman->mJumpParam.mGravity * MtVector3::AxisY.x;
    pHuman->mAcceleration.y = pHuman->mJumpParam.mGravity * t0;
    pHuman->mAcceleration.z = pHuman->mJumpParam.mGravity * t1;
    pHuman->mAcceleration.pad_ = 0.0f;
}

__attribute__((weak)) void cJumpParamCtrl::addInitialize(uHuman* pHuman, u32 bank, u32 jpIndex, bool isCheckLever) {
    DDON_STUB("cJumpParamCtrl::addInitialize")
    /* stub */
}

__attribute__((weak)) void cJumpParamCtrl::updateParam(uHuman* pHuman) {
    DDON_STUB("cJumpParamCtrl::updateParam")
    /* stub */
}

void cJumpParamCtrl::updatePadAdjustPos(uHuman* pHuman) {
    if (pHuman == nullptr) {
        return;
    }
    if (pHuman->getInputPtr() == nullptr) {
        return;
    }
    if (pHuman->getInputPtr()->mMoveInfo.type == 0) {
        return;
    }
    f32 t0 = pHuman->getInputPtr()->mMoveInfo.dir.y;
    f32 t1 = pHuman->getInputPtr()->mMoveInfo.dir.z;
    pHuman->mPos.x = pHuman->mPos.x + (pHuman->getDeltaTime() * (pHuman->mJumpParam.mAddMoveSpeedXZ * pHuman->getInputPtr()->mMoveInfo.dir.x));
    pHuman->mPos.y = pHuman->mPos.y + (pHuman->getDeltaTime() * (pHuman->mJumpParam.mAddMoveSpeedXZ * t0));
    pHuman->mPos.z = pHuman->mPos.z + (pHuman->getDeltaTime() * (pHuman->mJumpParam.mAddMoveSpeedXZ * t1));
    pHuman->mPos.pad_ = 0.0f;
}

inline cJumpParamCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJumpParamCtrl::MyDTI cJumpParamCtrl::DTI("cJumpParamCtrl", &::MtObject::DTI, 8ul, 0u, 0u);

__attribute__((weak)) MtObject* cJumpParamCtrl::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cJumpParamCtrl::DTI)->memAlloc(sizeof(cJumpParamCtrl), 16u, cJumpParamCtrl::DTI.getID())) cJumpParamCtrl;
}

