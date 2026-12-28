// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rJumpParamTbl.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cJumpParamCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJumpParamCtrl::MyDTI cJumpParamCtrl::DTI("cJumpParamCtrl", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cJumpParamCtrl::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cJumpParamCtrl::DTI)->memAlloc(sizeof(cJumpParamCtrl), 16u, cJumpParamCtrl::DTI.getID())) cJumpParamCtrl;
}

void cJumpParamCtrl::operator delete(void* p_addr) {
    cJumpParamCtrl::getAllocator()->memFree(p_addr);
}

void cJumpParamCtrl::initialize(uHuman* pHuman, u32 bank, u32 jpIndex, bool isCheckLever) {
    if (pHuman == nullptr) {
        return;
    }
    cpActionSelect* pActSelect = pHuman->getActionSelectPtr();
    if (pActSelect == nullptr) {
        return;
    }
    setupParam(pHuman, bank, jpIndex);
    cJumpParam* pJumpParam = pHuman->getJumpParam();
    if (isCheckLever) {
        MtVector3 v = nDDOMath::calcVelocityXZ(pJumpParam->mSpeedZ, pActSelect->getAngleY());
        pHuman->mVelocity.x = v.x;
        pHuman->mVelocity.z = v.z;
    } else {
        MtVector3 v = pHuman->getFinalQuat().getDirection() * pJumpParam->mSpeedZ;
        pHuman->mVelocity.x = v.x;
        pHuman->mVelocity.z = v.z;
    }
    pHuman->mVelocity.y = pJumpParam->mSpeedY;
    pHuman->mAcceleration = MtVector3::AxisY * pJumpParam->mGravity;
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

void cJumpParamCtrl::initializeMoveRad(uHuman* pHuman, u32 bank, u32 jpIndex) {
    if (pHuman == nullptr) {
        return;
    }
    setupParam(pHuman, bank, jpIndex);
    cJumpParam* pJumpParam = pHuman->getJumpParam();
    MtVector3 v = pHuman->mMoveVelocity.normalize();
    v.y = 0.0f;
    v = v.normalize();
    pHuman->mVelocity = v * pJumpParam->mSpeedZ;
    pHuman->mVelocity.y = pJumpParam->mSpeedY;
    pHuman->mAcceleration = MtVector3::AxisY * pJumpParam->mGravity;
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

void cJumpParamCtrl::addInitialize(uHuman* pHuman, u32 bank, u32 jpIndex, bool isCheckLever) {
    if (pHuman == nullptr) {
        return;
    }
    cpActionSelect* pActSelect = pHuman->getActionSelectPtr();
    if (pActSelect == nullptr) {
        return;
    }
    setupParam(pHuman, bank, jpIndex);
    cJumpParam* pJumpParam = pHuman->getJumpParam();
    MtVector3 v;
    if (isCheckLever) {
        v = nDDOMath::calcVelocityXZ(pJumpParam->mSpeedZ, pActSelect->getAngleY());
    } else {
        v = pHuman->getFinalQuat().getDirection() * pJumpParam->mSpeedZ;
    }
    v.y = pJumpParam->mSpeedY;
    pHuman->mVelocity += v;
    pHuman->mAcceleration = MtVector3::AxisY * pJumpParam->mGravity;
}

void cJumpParamCtrl::updateParam(uHuman* pHuman) {
    if (pHuman == nullptr) {
        return;
    }
    f32 damping = pHuman->mJumpParam.mDampingZ * pHuman->getDeltaTime();
    if (damping > 1.1920928955078125e-07f) {
        f32 t0 = pHuman->mVelocity.x;
        f32 tmpY = pHuman->mVelocity.y;
        f32 t1 = pHuman->mVelocity.z;
        f32 t2 = sqrtf(((t0 * t0) + 0.0f) + (t1 * t1));
        f32 t3 = 0.0f;
        f32 t4 = 0.0f;
        if (t2 > damping) {
            f32 speed = t2 - damping;
            speed = !(speed <= 1.1920928955078125e-07f) ? speed : 0.0f;
            f32 t5 = speed * (1.0f / t2);
            t3 = t0 * t5;
            t4 = t1 * t5;
        }
        pHuman->mVelocity.x = t3;
        pHuman->mVelocity.y = tmpY;
        pHuman->mVelocity.z = t4;
        pHuman->mVelocity.pad_ = 0.0f;
    }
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

const MtDTI& cJumpParamCtrl::getDTI() const {
    return cJumpParamCtrl::DTI;
}

