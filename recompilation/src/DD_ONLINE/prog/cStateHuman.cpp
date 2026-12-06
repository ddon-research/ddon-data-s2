// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cStateHuman.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEvaluation.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cState.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpIKCtrl.h"
#include "cpKeyCommand.h"
#include "cpObjCollision.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "nKeyCommand.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nKeyCommand::stKeyCommand EnemyClimbCommand[11] = {
    {46, 4294967295, 17, 2, 0, 32, 0, 7, 65535, 1, 37, 0, 255, false},
    {47, 46, 17, 4, 0, 32, 0, 65535, 65535, 1, 45, 0, 255, true},
    {49, 48, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {48, 4294967295, 34, 1, 0, 32, 0, 1, 65535, 1, 34, 0, 255, false},
    {53, 52, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {52, 4294967295, 34, 1, 0, 32, 0, 1, 65535, 1, 35, 0, 255, false},
    {51, 50, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {50, 4294967295, 34, 1, 0, 32, 0, 1, 65535, 1, 36, 0, 255, false},
    {40, 4294967295, 22, 1, 0, 32, 0, 7, 8, 1, 0, 0, 255, false},
    {38, 4294967295, 0, 0, 4, 32, 0, 0, 65535, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand WallClimbCommand[10] = {
    {63, 63, 0, 0, 3, 32768, 0, 0, 65535, 0, 20, 0, 255, true},
    {63, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 20, 0, 255, true},
    {64, 64, 0, 0, 3, 32768, 0, 0, 65535, 0, 21, 0, 255, true},
    {64, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 21, 0, 255, true},
    {66, 66, 0, 0, 3, 32768, 0, 0, 65535, 0, 22, 0, 255, true},
    {66, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 22, 0, 255, true},
    {65, 65, 0, 0, 3, 32768, 0, 0, 65535, 0, 23, 0, 255, true},
    {65, 4294967295, 9, 2, 0, 32768, 0, 0, 65535, 0, 23, 0, 255, true},
    {61, 4294967295, 22, 1, 0, 32768, 0, 3, 4, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

const MtDTI& cStateActCliff::getDTI() const {
    return cStateActCliff::DTI;
}

__attribute__((weak)) void cStateActCliff::init() {
    DDON_STUB("cStateActCliff::init")
    /* stub */
}

void cStateActCliff::final() {
    // Approximate from the ELF
    this->cState::final();
    mpHuman->mIsObjPushOff = false;
    if (mpModel->getScrCollisionPtr() == nullptr) {
        return;
    }
    const f32 t0 = uHuman::mScrCapsuleRad;
    const f32 t1 = uHuman::mScrCapsuleUnder.y;
    const f32 t2 = uHuman::mScrCapsuleUnder.z;
    const f32 t3 = uHuman::mScrCapsuleTop.x;
    const f32 t4 = uHuman::mScrCapsuleTop.y;
    const f32 t5 = uHuman::mScrCapsuleTop.z;
    mpModel->getScrCollisionPtr()->mCap.p0.x = uHuman::mScrCapsuleUnder.x;
    mpModel->getScrCollisionPtr()->mCap.p0.y = t1;
    mpModel->getScrCollisionPtr()->mCap.p0.z = t2;
    mpModel->getScrCollisionPtr()->mCap.p0.pad_ = 0.0f;
    mpModel->getScrCollisionPtr()->mCap.p1.x = t3;
    mpModel->getScrCollisionPtr()->mCap.p1.y = t4;
    mpModel->getScrCollisionPtr()->mCap.p1.z = t5;
    mpModel->getScrCollisionPtr()->mCap.p1.pad_ = 0.0f;
    mpModel->getScrCollisionPtr()->mCap.r = t0;
}

__attribute__((weak)) void cStateActCliff::updateIK() {
    DDON_STUB("cStateActCliff::updateIK")
    /* stub */
}

__attribute__((weak)) void cStateActCliff::calcIKPos() {
    DDON_STUB("cStateActCliff::calcIKPos")
    /* stub */
}

inline cStateActCliff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActCliff::MyDTI cStateActCliff::DTI("cStateActCliff", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

MtObject* cStateActCliff::MyDTI::newInstance() const {
    return new (16u) cStateActCliff;
}

const MtDTI& cStateActDodgeAction::getDTI() const {
    return cStateActDodgeAction::DTI;
}

cStateActDodgeAction::~cStateActDodgeAction() {
    // Approximate from the ELF
}

void cStateActDodgeAction::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    mDodgeTargetUID = 0;
    mIsDodgeSuccess = false;
    if (mDodgeLockOnTarget.mRefIdx > -1) {
        mDodgeLockOnTarget.mpPtr = nullptr;
    }
}

void cStateActDodgeAction::move() {
    this->cState::move();
}

void cStateActDodgeAction::final() {
    this->cState::final();
}

void cStateActDodgeAction::resetInfo() {
    mDodgeTargetUID = 0;
    mIsDodgeSuccess = false;
    if (mDodgeLockOnTarget.mRefIdx > -1) {
        mDodgeLockOnTarget.mpPtr = nullptr;
    }
}

MtVector3 cStateActDodgeAction::getDodgeLockOnTargetPos() {
    if (mDodgeLockOnTarget.mpPtr != nullptr) {
        return mDodgeLockOnTarget.mpPtr->mPos;
    } else {
        return MtVector3::Zero;
    }
}

inline cStateActDodgeAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActDodgeAction::MyDTI cStateActDodgeAction::DTI("cStateActDodgeAction", &::cStateHumanBase::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* cStateActDodgeAction::MyDTI::newInstance() const {
    DDON_STUB("cStateActDodgeAction::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cStateActEnemyClimb::getDTI() const {
    return cStateActEnemyClimb::DTI;
}

__attribute__((weak)) void cStateActEnemyClimb::init() {
    DDON_STUB("cStateActEnemyClimb::init")
    /* stub */
}

__attribute__((weak)) void cStateActEnemyClimb::move() {
    DDON_STUB("cStateActEnemyClimb::move")
    /* stub */
}

void cStateActEnemyClimb::final() {
    // Approximate from the ELF
    this->cState::final();
    uDDOModel* pMod = mpHuman->getClimbEnemy();
    if (pMod != nullptr) {
        if (pMod->isEnable()) {
            pMod->mGuardComponent.mpObjCollision->mHangedList.remove(static_cast<uDDOModel*>(mpHuman));
        }
    }
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = false;
        MtVector3 frame56(mpHuman->getAngle());
        f32 angleY = frame56.y;
        MtQuaternion frame72(nDDOMath::calcQuaternionFromRotationY(angleY));
        uDDOModel* t4 = mpModel;
        t4->mQuat.x = frame72.x;
        t4->mQuat.y = frame72.y;
        t4->mQuat.z = frame72.z;
        t4->mQuat.w = frame72.w;
        t4->setFinalAngleY(angleY, 3.1415927f);
        u32 actNo = mpModel->getActMgrPtr()->getActionNo();
        if ((actNo - 39u) > 2u) {
            mpModel->updateLocalMatrix();
            mpModel->updateWorldMatrix();
        }
    } else {
        mpModel->getScrCollisionPtr()->mIsNoAngleCapsule = false;
        MtVector3 frame56(mpHuman->getAngle());
        f32 angleY = frame56.y;
        MtQuaternion frame72(nDDOMath::calcQuaternionFromRotationY(angleY));
        uDDOModel* t4 = mpModel;
        t4->mQuat.x = frame72.x;
        t4->mQuat.y = frame72.y;
        t4->mQuat.z = frame72.z;
        t4->mQuat.w = frame72.w;
        t4->setFinalAngleY(angleY, 3.1415927f);
        u32 actNo = mpModel->getActMgrPtr()->getActionNo();
        if ((actNo - 39u) > 2u) {
            mpModel->updateLocalMatrix();
            mpModel->updateWorldMatrix();
        }
    }
}

__attribute__((weak)) void cStateActEnemyClimb::updateIK() {
}

void cStateActEnemyClimb::checkShakeDamage() {
    // Approximate from the ELF
    f32 t0 = mpHuman->mPos.x;
    f32 t1 = mpHuman->mPos.y;
    f32 t2 = mpHuman->mOldPos.x;
    f32 t3 = mpHuman->mOldPos.y;
    f32 t4 = mpHuman->mPos.z;
    f32 t5 = mpHuman->mOldPos.z;
    f32 length = mpHuman->getComAdjustParam(66u);
    if (((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5))) >= (length * length)) {
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->mGuardComponent.mpActionRequest != nullptr) {
                u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
                if ((actNo - 36u) <= 30u) {
                    if (((0x78000003ul >> static_cast<unsigned long>((actNo - 36u) & 31u)) & 1ul) == 0) {
                        if (mpHuman->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, static_cast<cHitInfoAfter*>(nullptr), false)) {
                            if (mpHuman->getActMgrPtr()->getActionNo() != 151) {
                                mpHuman->getActionRequestPtr()->mDamageAction = 151;
                                mpHuman->getActionRequestPtr()->mDamageActionReq = 151;
                            }
                        }
                    }
                } else {
                    if (mpHuman->getActMgrPtr()->checkPriority(nAction::PRIO_DMG_SHRINK, static_cast<cHitInfoAfter*>(nullptr), false)) {
                        if (mpHuman->getActMgrPtr()->getActionNo() != 151) {
                            mpHuman->getActionRequestPtr()->mDamageAction = 151;
                            mpHuman->getActionRequestPtr()->mDamageActionReq = 151;
                        }
                    }
                }
            }
        }
    }
}

inline cStateActEnemyClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateActEnemyClimb::MyDTI cStateActEnemyClimb::DTI("cStateActEnemyClimb", &::cStateHumanBase::DTI, 128ul, 0u, 0u);

MtObject* cStateActEnemyClimb::MyDTI::newInstance() const {
    return new (16u) cStateActEnemyClimb;
}

const MtDTI& cStateHumanBase::getDTI() const {
    return cStateHumanBase::DTI;
}

void cStateHumanBase::init() {
    this->cState::init();
    mpHuman = static_cast<uHuman*>(mpModel);
}

inline cStateHumanBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateHumanBase::MyDTI cStateHumanBase::DTI("cStateHumanBase", &::cStateAction::DTI, 56ul, 0u, 0u);

MtObject* cStateHumanBase::MyDTI::newInstance() const {
    return new (16u) cStateHumanBase;
}

const MtDTI& cStateWallClimb::getDTI() const {
    return cStateWallClimb::DTI;
}

__attribute__((weak)) void cStateWallClimb::init() {
    DDON_STUB("cStateWallClimb::init")
    /* stub */
}

void cStateWallClimb::final() {
    this->cState::final();
    if (mpKeyCommand != nullptr) {
        mpKeyCommand->setCommandTbl(0, mCommandTblList.elems[0]);
        mpKeyCommand->setCommandTbl(1, mCommandTblList.elems[1]);
        mpKeyCommand->setCommandTbl(2, mCommandTblList.elems[2]);
        mpKeyCommand->setCommandTbl(3, mCommandTblList.elems[3]);
    }
    mpHuman->setPivotActive(false);
    mpHuman->setPivotOffset(MtVector3::Zero);
}

__attribute__((weak)) void cStateWallClimb::updateIK() {
}

inline cStateWallClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateWallClimb::MyDTI cStateWallClimb::DTI("cStateWallClimb", &::cStateHumanBase::DTI, 96ul, 0u, 0u);

MtObject* cStateWallClimb::MyDTI::newInstance() const {
    return new (16u) cStateWallClimb;
}

