// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmActDamage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cBlowShrinkInfo.h"
#include "cDDMaterialCtrl.h"
#include "cEmRandomCtrl.h"
#include "cEnemyAction.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpDDMrlMgr.h"
#include "cpEmDmgTimer.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "cpTransparencyCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sPlayerManager.h"
#include "sWorkRate.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEmOm.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEmActShrink::MyDTI::newInstance() const {
    return new (16u) cEmActShrink;
}

void cEmActShrink::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, 1u)) {
            setRotInterFrameZero();
        }
    }
    if (mpModel->isDead()) {
        return;
    }
    mpModel->getActMgrPtr()->mReqPrio = nAction::PRIO_DMG_SHRINK;
}

void cEmActShrink::init() {
    this->cEmActDamageBase::init();
    mIsUseDmColParam = true;
    mDamping = 0.0f;
    if (mpParam == nullptr) {
        return;
    }
    if (!setShrinkVelocity()) {
        mpEnemy->mVelocity.x = MtVector3::Zero.x;
        mpEnemy->mVelocity.y = MtVector3::Zero.y;
        mpEnemy->mVelocity.z = MtVector3::Zero.z;
        mpEnemy->mVelocity.pad_ = 0.0f;
        mpEnemy->mAcceleration.x = MtVector3::Zero.x;
        mpEnemy->mAcceleration.y = MtVector3::Zero.y;
        mpEnemy->mAcceleration.z = MtVector3::Zero.z;
        mpEnemy->mAcceleration.pad_ = 0.0f;
        mDamping = 0.0f;
        setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
    } else {
        setMotion(mpParam->getMotNo0(), true, 1u, 0.0f, 0.0f, 1.0f);
    }
}

void cEmActShrink::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x1000004ul;
    MtVector3 frame56(nDDOMath::accelerateXZ(mpEnemy->mVelocity, mDamping * mpEnemy->mDeltaTime));
    mpEnemy->mVelocity.x = frame56.x;
    mpEnemy->mVelocity.y = frame56.y;
    mpEnemy->mVelocity.z = frame56.z;
    mpEnemy->mVelocity.pad_ = 0.0f;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActShrink::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAirShrink::MyDTI::newInstance() const {
    return new (16u) cEmActAirShrink;
}

void cEmActAirShrink::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, 1u)) {
            setRotInterFrameZero();
        }
    }
}

void cEmActAirShrink::init() {
    this->cEmActDamageBase::init();
    mIsUseDmColParam = true;
    mDamping = 0.0f;
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActAirShrink::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x1000804ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActAirShrink::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAirShrinkBlow::MyDTI::newInstance() const {
    return new (16u) cEmActAirShrinkBlow;
}

void cEmActAirShrinkBlow::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, 1u)) {
            setRotInterFrameZero();
        }
    }
}

void cEmActAirShrinkBlow::init() {
    const cActParam* j0;
    this->cEmActDamageBase::init();
    mIsUseDmColParam = true;
    mDamping = 0.0f;
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
    setShrinkVelocity();
    const cActParam* t0 = mpParam;
    if (t0->getNextAction() != 0xFFFFFFFFu) {
        setLandAction(t0->getNextAction());
        j0 = mpParam;
    } else {
        j0 = t0;
    }
    setDownTimer(static_cast<nEnemy::DMG_TIMER_TYPE>(j0->getUParam1()));
}

void cEmActAirShrinkBlow::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
    MtVector3 frame56(nDDOMath::accelerateXZ(mpEnemy->mVelocity, mDamping * mpEnemy->mDeltaTime));
    mpEnemy->mVelocity.x = frame56.x;
    mpEnemy->mVelocity.y = frame56.y;
    mpEnemy->mVelocity.z = frame56.z;
    mpEnemy->mVelocity.pad_ = 0.0f;
}

void cEmActAirShrinkBlow::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActSwayed::MyDTI::newInstance() const {
    return new (16u) cEmActSwayed;
}

void cEmActSwayed::preInit() {
    uDDOModel* j0;
    this->cEmActDamageBase::preInit();
    uDDOModel* t1 = mpModel;
    if (t1 == nullptr) {
        return;
    }
    cpActionManager* t2 = t1->mGuardComponent.mpActMgr;
    if (t2 == nullptr) {
        return;
    }
    cpActionManager* t3 = mpActMgr;
    if (t3 != nullptr) {
        t3->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
        uDDOModel* t5 = mpModel;
        j0 = t5;
    } else {
        j0 = t1;
    }
    cpHpDamageCtrl* t6 = j0->getHpDamageCtrlPtr();
    if (t6 == nullptr) {
        return;
    }
    t6->resetEndurance_ActShake();
}

void cEmActSwayed::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 10.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    setSwayTimer(nEnemy::DTT_FROM_SWAYED);
    mpEnemy->callSwayedSuccessSe();
    if ((mpEnemy->mObjStatusOld & 0x20000ul) == 0) {
        return;
    }
    mIsContinueShake = true;
}

void cEmActSwayed::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x4ul;
    if (mIsContinueShake) {
        u32 seq = mpModel->getMotion(MOT_BASE)->getSequence(2);
        u32 bit = 0;
        bit |= 0x20000000;
        bit |= 0x40000000;
        bit |= 0x80000000;
        mpModel->getMotion(MOT_BASE)->setSequence(2, seq & ~bit);
    }
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    if (isActionMotionEnd(MOT_BASE)) {
        mRno0 = 1;
    }
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (mRno0 != 0) {
        if (isFreeze) {
            u32 num = mpModel->getBlendNum();
            for (u32 i = 0; i < num; i++) {
                mpModel->setMotionSpeed(i, 0.0f);
            }
        } else {
            u32 num = mpModel->getBlendNum();
            for (u32 i = 0; i < num; i++) {
                mpModel->setMotionSpeed(i, 1.0f);
            }
        }
    }
    if (mpEnemy->mpEmDmgTimer->isEndActiveSwayTimer()) {
        if (mpEnemy->isMaster() && !isFreeze) {
            endDamageAction();
        }
    }
}

void cEmActSwayed::final() {
    this->cEmActDamageBase::final();
    if (mpEnemy->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    mpEnemy->getHpDamageCtrlPtr()->mDownInfo.reset();
}

MtObject* cEmActSwayedEnd::MyDTI::newInstance() const {
    return new (16u) cEmActSwayedEnd;
}

void cEmActSwayedEnd::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActSwayedEnd::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActSwayedEnd::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActJumpSwayed::MyDTI::newInstance() const {
    return new (16u) cEmActJumpSwayed;
}

void cEmActJumpSwayed::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_BLOW, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_BLOW, 3u)) {
            setRotInterFrameZero();
        }
    }
    if (mpActMgr != nullptr) {
        mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
    }
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getHpDamageCtrlPtr()->resetEndurance_ActShake();
}

void cEmActJumpSwayed::init() {
    cEmActDamageBase::init();
    setSwayTimer(nEnemy::DTT_FROM_SWAYED);
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    mpEnemy->callSwayedSuccessSe();
}

void cEmActJumpSwayed::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x2000Cul;
}

void cEmActJumpSwayed::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActJumpSwayedLanding::MyDTI::newInstance() const {
    return new (16u) cEmActJumpSwayedLanding;
}

void cEmActJumpSwayedLanding::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActJumpSwayedLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActJumpSwayedLanding::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x20004;
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpEnemy->isMaster() && !isFreeze) {
            endDamageAction();
        }
    }
}

void cEmActJumpSwayedLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActJumpSwayedGetup::MyDTI::newInstance() const {
    return new (16u) cEmActJumpSwayedGetup;
}

void cEmActJumpSwayedGetup::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActJumpSwayedGetup::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActJumpSwayedGetup::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x20004ul;
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    mpModel->mMotion[0].mSequence[1] = mpModel->mMotion[0].mSequence[1] & 0xFFFFDFFFu;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (0.0f >= mpEnemy->mpEmDmgTimer->mSwayTimer) {
        setEndAction(17u);
        endDamageAction();
    } else {
        endAction();
    }
}

void cEmActJumpSwayedGetup::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAirSwayed::MyDTI::newInstance() const {
    return new (16u) cEmActAirSwayed;
}

void cEmActAirSwayed::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_SHAKE, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_SHAKE, 1u)) {
            setRotInterFrameZero();
        }
    }
    if (mpActMgr != nullptr) {
        mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
    }
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getHpDamageCtrlPtr()->resetEndurance_ActShake();
}

void cEmActAirSwayed::init() {
    cEmActDamageBase::init();
    setSwayTimer(nEnemy::DTT_FROM_SWAYED);
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    mpEnemy->callSwayedSuccessSe();
}

void cEmActAirSwayed::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x2000Cul;
}

void cEmActAirSwayed::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAirSwayedLanding::MyDTI::newInstance() const {
    return new (16u) cEmActAirSwayedLanding;
}

void cEmActAirSwayedLanding::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActAirSwayedLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActAirSwayedLanding::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x20004;
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpEnemy->isMaster() && !isFreeze) {
            endDamageAction();
        }
    }
}

void cEmActAirSwayedLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAirSwayedGetup::MyDTI::newInstance() const {
    return new (16u) cEmActAirSwayedGetup;
}

void cEmActAirSwayedGetup::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActAirSwayedGetup::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActAirSwayedGetup::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x20004ul;
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    mpModel->mMotion[0].mSequence[1] = mpModel->mMotion[0].mSequence[1] & 0xFFFFDFFFu;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (0.0f >= mpEnemy->mpEmDmgTimer->mSwayTimer) {
        setEndAction(17u);
        endDamageAction();
    } else {
        endAction();
    }
}

void cEmActAirSwayedGetup::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActFallSwayed::MyDTI::newInstance() const {
    return new (16u) cEmActFallSwayed;
}

void cEmActFallSwayed::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_BLOW, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_BLOW, 3u)) {
            setRotInterFrameZero();
        }
    }
    if (mpActMgr != nullptr) {
        mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
    }
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getHpDamageCtrlPtr()->resetEndurance_ActShake();
}

void cEmActFallSwayed::init() {
    cEmActDamageBase::init();
    setSwayTimer(nEnemy::DTT_FROM_SWAYED);
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    mpEnemy->callSwayedSuccessSe();
}

void cEmActFallSwayed::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x2000Cul;
}

void cEmActFallSwayed::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActFallSwayedLanding::MyDTI::newInstance() const {
    return new (16u) cEmActFallSwayedLanding;
}

void cEmActFallSwayedLanding::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_SHAKE, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActFallSwayedLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActFallSwayedLanding::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x20004;
    mpEnemy->mpEmDmgTimer->updateSwayTimer();
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpEnemy->isMaster() && !isFreeze) {
            if (mpEnemy->mpEmDmgTimer->isEndActiveSwayTimer()) {
                setEndAction(17);
            }
            endDamageAction();
        }
    }
}

void cEmActFallSwayedLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActBlow::MyDTI::newInstance() const {
    return new (16u) cEmActBlow;
}

void cEmActBlow::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    u32 detailType = 1;
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        detailType = pActParam->getDmDetailType();
    }
    if (detailType == 6) {
        detailType = 1;
    }
    if (isAdjustDmDir(nObjCollision::REACTION_BLOW, detailType)) {
        setRotInterFrameZero();
    }
}

void cEmActBlow::init() {
    this->cEmActDamageBase::init();
    mIsUseDmColParam = true;
    mDamping = 0.0f;
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
        setBlowVelocity();
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    setDownTimer(nEnemy::DTT_FROM_BLOW);
}

void cEmActBlow::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
    MtVector3 frame56(nDDOMath::accelerateXZ(mpEnemy->mVelocity, mDamping * mpEnemy->mDeltaTime));
    mpEnemy->mVelocity.x = frame56.x;
    mpEnemy->mVelocity.y = frame56.y;
    mpEnemy->mVelocity.z = frame56.z;
    mpEnemy->mVelocity.pad_ = 0.0f;
}

void cEmActBlow::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActBlowLanding::MyDTI::newInstance() const {
    return new (16u) cEmActBlowLanding;
}

void cEmActBlowLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActBlowLanding::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActBlowLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActCrush::MyDTI::newInstance() const {
    return new (16u) cEmActCrush;
}

void cEmActCrush::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        if (isAdjustDmDir(nObjCollision::REACTION_BLOW, static_cast<unsigned int>(static_cast<long>(pActParam->mParam4)))) {
            setRotInterFrameZero();
        }
    } else {
        if (isAdjustDmDir(nObjCollision::REACTION_BLOW, 1u)) {
            setRotInterFrameZero();
        }
    }
}

void cEmActCrush::init() {
    cEmActDamageBase::init();
    mIsUseDmColParam = true;
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getDmDetailType() == 3) {
            setBlowVelocity();
        }
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    setDownTimer(nEnemy::DTT_FROM_CRUSH);
}

void cEmActCrush::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
}

void cEmActCrush::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActCrushLanding::MyDTI::newInstance() const {
    return new (16u) cEmActCrushLanding;
}

void cEmActCrushLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActCrushLanding::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActCrushLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActCrushLandingToDown::MyDTI::newInstance() const {
    return new (16u) cEmActCrushLandingToDown;
}

void cEmActCrushLandingToDown::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(nAction::PRIO_DMG_DOWN, static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActCrushLandingToDown::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    setDownTimer(nEnemy::DTT_FROM_TAKE_DOWN);
}

void cEmActCrushLandingToDown::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 0x80000004;
    u32 ActNo = 0xFFFFFFFF;
    switch (mpEnemy->getDownDir()) {
    case nEnemy::DOWN_DIR_UTSUBUSE:
        ActNo = 8276u;
        break;
    case nEnemy::DOWN_DIR_AOMUKE:
    default:
        ActNo = 8277u;
        break;
    case nEnemy::DOWN_DIR_RIGHT:
        ActNo = 8278u;
        break;
    case nEnemy::DOWN_DIR_LEFT:
        ActNo = 8279u;
        break;
    }
    setEndAction(ActNo);
    if (isActionMotionEnd(MOT_BASE)) {
        endDamageAction();
    }
}

void cEmActCrushLandingToDown::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActDmgToFall::MyDTI::newInstance() const {
    return new (16u) cEmActDmgToFall;
}

void cEmActDmgToFall::init() {
    u32 keepLandAction = 0xFFFFFFFFu;
    cpActionRequest* pReq = mpModel->getActionRequestPtr();
    if (pReq != nullptr) {
        keepLandAction = pReq->getLandAction();
    }
    cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        setLandAction(keepLandAction);
    }
}

void cEmActDmgToFall::move() {
    mpModel->mObjStatus |= 4;
    if (mpModel->getActionRequestPtr() != nullptr) {
        u32 actNo = mpModel->getActionRequestPtr()->getLandAction();
        switch (actNo) {
        case 8202u:
        case 8205u:
        case 8206u:
        case 8208u:
        case 8209u:
            mpModel->mObjStatus |= 0x20000;
            break;
        case 8230u:
        case 8231u:
        case 8232u:
        case 8233u:
        case 8276u:
        case 8277u:
        case 8278u:
        case 8279u:
            mpModel->mObjStatus |= 0x80000000;
            break;
        }
    }
    cEmActDamageBase::move();
}

void cEmActDmgToFall::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAltitudeFall::MyDTI::newInstance() const {
    return new (16u) cEmActAltitudeFall;
}

void cEmActAltitudeFall::init() {
    f32 t0 = mpModel->mVelocity.x;
    f32 t1 = mpModel->mVelocity.y;
    f32 t2 = mpModel->mVelocity.z;
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), false, 0u, 0.0f, 0.0f, 1.0f);
        uEnemy* t3 = mpEnemy;
        t3->mVelocity.x = t0;
        t3->mVelocity.y = t1;
        t3->mVelocity.z = t2;
        t3->mVelocity.pad_ = 0.0f;
        t3->mAcceleration.x = 0.0f;
        t3->mAcceleration.y = -3.0f;
        t3->mAcceleration.z = 0.0f;
        t3->mAcceleration.pad_ = 0.0f;
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
        setDownTimer(nEnemy::DTT_FROM_BLOW);
    } else {
        setDownTimer(nEnemy::DTT_FROM_BLOW);
    }
}

void cEmActAltitudeFall::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
}

void cEmActAltitudeFall::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActAltitudeLanding::MyDTI::newInstance() const {
    return new (16u) cEmActAltitudeLanding;
}

void cEmActAltitudeLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActAltitudeLanding::move() {
    u32 ActNo = 0xFFFFFFFF;
    switch (mpEnemy->getDownDir()) {
    case nEnemy::DOWN_DIR_UTSUBUSE:
        ActNo = 8234u;
        break;
    case nEnemy::DOWN_DIR_AOMUKE:
    default:
        ActNo = 8235u;
        break;
    case nEnemy::DOWN_DIR_RIGHT:
        ActNo = 8236u;
        break;
    case nEnemy::DOWN_DIR_LEFT:
        ActNo = 8237u;
        break;
    }
    setEndAction(ActNo);
    cEmActBlowLanding::move();
}

void cEmActAltitudeLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActToDown::MyDTI::newInstance() const {
    return new (16u) cEmActToDown;
}

void cEmActToDown::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpModel->isEnemy()) {
        static_cast<uEnemy*>(mpModel)->callbackChanceDown();
    }
}

void cEmActToDown::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    setDownTimer(nEnemy::DTT_FROM_TAKE_DOWN);
}

void cEmActToDown::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x80000004ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActToDown::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActCrushToDown::MyDTI::newInstance() const {
    return new (16u) cEmActCrushToDown;
}

void cEmActCrushToDown::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    u32 detailType = 1;
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        detailType = pActParam->getDmDetailType();
    }
    if (isAdjustDmDir(nObjCollision::REACTION_BLOW, detailType)) {
        setRotInterFrameZero();
    }
    if (mpModel->isEnemy()) {
        static_cast<uEnemy*>(mpModel)->callbackChanceDown();
    }
}

void cEmActCrushToDown::init() {
    cEmActDamageBase::init();
    mIsUseDmColParam = true;
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, 0.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getDmDetailType() == 3) {
            setBlowVelocity();
        }
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    setDownTimer(nEnemy::DTT_FROM_CRUSH);
}

void cEmActCrushToDown::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
}

void cEmActCrushToDown::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActFallToDown::MyDTI::newInstance() const {
    return new (16u) cEmActFallToDown;
}

void cEmActFallToDown::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    u32 detailType = 1;
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        detailType = pActParam->getDmDetailType();
    }
    if (isAdjustDmDir(nObjCollision::REACTION_BLOW, detailType)) {
        setRotInterFrameZero();
    }
    if (mpModel->isEnemy()) {
        static_cast<uEnemy*>(mpModel)->callbackChanceDown();
    }
}

void cEmActFallToDown::init() {
    cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0, -1.0f, 0.0f, 1.0f);
        mpEnemy->mVelocity = nDDOMath::calcVelocityXZ(mpParam->getFParam0(), mpEnemy->getAngle().y);
        mpEnemy->mVelocity.y = mpParam->getFParam1();
        mpEnemy->mAcceleration = MtVector3(0.0f, mpParam->getFParam2(), 0.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
}

void cEmActFallToDown::move() {
    this->cEmActDamageBase::move();
}

void cEmActFallToDown::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActChanceDown::MyDTI::newInstance() const {
    return new (16u) cEmActChanceDown;
}

void cEmActChanceDown::preInit() {
    cEmActDown::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpActMgr != nullptr) {
        mpActMgr->checkPriority(nAction::PRIO_DMG_DOWN, nullptr, false);
    }
}

void cEmActDown::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->mReqPrio = nAction::PRIO_DMG_LOWEST;
}

void cEmActChanceDown::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActDown::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActChanceDown::move() {
    cEmActDown::move();
    mpModel->mObjStatus |= 0x80000000;
    bool is_sleep = mpEnemy->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SLEEP);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    bool isSleep = mpModel->isAbnormalConditionActive(nObjCondition::OCD_BAD_SLEEP);
    bool isFaint = mpModel->isAbnormalConditionActive(nObjCondition::OCD_BAD_FAINT);
    bool isFreeze = mpEnemy->isMoveFreeze();
    if (isFreeze) {
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 0.0f);
        }
    } else {
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 1.0f);
        }
    }
    if (mpEnemy->mpEmDmgTimer->isEndActiveDownTimer()) {
        if (mpEnemy->isMaster() && !isSleep && !isFaint && !isFreeze) {
            mpEnemy->getActMgrPtr()->clearActReqPrio();
            endDamageAction();
        }
    }
}

void cEmActDown::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    bool is_sleep = mpEnemy->getOcdCtrlPtr()->isOcdActive(4099u);
    if (is_sleep) {
        mpModel->mObjStatus = mpModel->mObjStatus | 0x10000000ul;
    }
    mpEnemy->mpEmDmgTimer->updateDownTimer();
    if (0.0f >= mpEnemy->mpEmDmgTimer->mDownTimer) {
        if (mpEnemy->isMaster()) {
            bool t0 = mpModel->isAbnormalConditionActive(4099u);
            bool t1 = mpEnemy->isMoveFreeze();
            if (!t0) {
                if (!t1) {
                    endDamageAction();
                }
            }
        }
    }
}

MtObject* cEmActDown::MyDTI::newInstance() const {
    return new (16u) cEmActDown;
}

void cEmActDown::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActDmgDown::MyDTI::newInstance() const {
    return new (16u) cEmActDmgDown;
}

void cEmActDmgDown::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActDmgDown::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActDmgDown::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActGetup::MyDTI::newInstance() const {
    return new (16u) cEmActGetup;
}

void cEmActGetup::preInit() {
    this->cEmActDamageBase::preInit();
}

void cEmActGetup::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActGetup::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActGetup::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActGetupFromChanceDown::MyDTI::newInstance() const {
    return new (16u) cEmActGetupFromChanceDown;
}

void cEmActGetupFromChanceDown::preInit() {
    this->cEmActDamageBase::preInit();
    if (!mpModel->mIsEnemy) {
        return;
    }
    static_cast<uEnemy*>(mpModel)->callbackGetUpFromChanceDown();
}

MtObject* cEmActDead::MyDTI::newInstance() const {
    return new (16u) cEmActDead;
}

void cEmActDead::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
        if (pEnemy->isBloodEnemy()) {
            const MtVector3 centerPos = pEnemy->getBoundingBox().getPos();
            uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
            if (pPl != nullptr && pPl->isEnable()) {
                pPl->setShellBloodOrb(centerPos);
            }
        }
    }
    if (!mpModel->isObjStatus(0x200)) {
        u32 detailType = 1;
        const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
        if (pActParam != nullptr) {
            detailType = pActParam->getDmDetailType();
        }
        if (isAdjustDmDir(nObjCollision::REACTION_SHRINK, detailType)) {
            setRotInterFrameZero();
        }
    }
}

void cEmActDead::init() {
    this->cEmActDeadBase::init();
    mCallEffectTimer = 20.0f;
    mEraseTimer = (cDDMaterialCtrl::cShaderDataDead::ALL_USE_FRAME) + 1.0f;
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
    }
    uEnemy* t0 = mpEnemy;
    t0->mVelocity.x = MtVector3::Zero.x;
    t0->mVelocity.y = MtVector3::Zero.y;
    t0->mVelocity.z = MtVector3::Zero.z;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8892) = 0;
    t0->mAcceleration.y = -0.5f;
    t0->mAcceleration.z = 0.0f;
    t0->mAcceleration.pad_ = 0.0f;
    const MtDTI& t1 = t0->getDTI();
    MT_CTSTR v0_1 = uEmOm::DTI.mName;
    for (const MtDTI* v0_0 = &t1;;) {
        if (v0_1 == v0_0->mName) {
            mpEnemy->mAcceleration.x = MtVector3::Zero.x;
            mpEnemy->mAcceleration.y = MtVector3::Zero.y;
            mpEnemy->mAcceleration.z = MtVector3::Zero.z;
            mpEnemy->mAcceleration.pad_ = 0.0f;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

void cEmActDead::move() {
    cEmActDeadBase::move();
    mpModel->mObjStatus |= 4;
    cpDDMrlMgr* mrlmgr = mpEnemy->mpDDMrlMgr;
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno++;
            mrlmgr->requestDeadShader();
            mpEnemy->setDrawMode(mpEnemy->getDrawMode() & ~(nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST));
            cpTransparencyCtrl* pTransparency = mpEnemy->mpTransparencyCtrl;
            if (pTransparency != nullptr) {
                pTransparency->setActive(false);
            }
            if (mpEnemy->getOcdCtrlPtr() != nullptr) {
                mpEnemy->getOcdCtrlPtr()->addOcdSystemFlag(nObjCondition::SYSTEM_FLAG_SE_OFF | nObjCondition::SYSTEM_FLAG_EFF_OFF | nObjCondition::SYSTEM_FLAG_UI_OFF);
            }
        }
        break;
    case 1:
        mCallEffectTimer -= mpEnemy->getDeltaTime();
        if (mCallEffectTimer <= 0.0f) {
            mRno++;
            static_cast<sEffectExt*>(sEffect::getInstance())->setDeadEffect(mpEnemy, nullptr);
            static_cast<sEffectExt*>(sEffect::getInstance())->requestVisibleArrow(mpEnemy, false);
        }
        break;
    case 2:
        mEraseTimer -= mpEnemy->getDeltaTime();
        if (mrlmgr->isEndDeadShader() || mEraseTimer <= 0.0f) {
            mRno++;
            sEnemyManager::getInstance()->releaseUnit(mpEnemy);
        }
        break;
    }
}

void cEmActDead::final() {
    this->cEmActDeadBase::final();
}

MtObject* cEmActDeadSelf::MyDTI::newInstance() const {
    return new (16u) cEmActDeadSelf;
}

void cEmActDeadSelf::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr != nullptr) {
        mpActMgr->checkPriority(nAction::PRIO_DIE_MYSELF, static_cast<cHitInfoAfter*>(nullptr), false);
    }
    if (!mpModel->isMaster()) {
        return;
    }
    mpModel->requestDie(true);
}

void cEmActDeadSelf::init() {
    this->cEmActDeadBase::init();
    mCallEffectTimer = 20.0f;
    mEraseTimer = (cDDMaterialCtrl::cShaderDataDead::ALL_USE_FRAME) + 1.0f;
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActDeadSelf::move() {
    cEmActDeadBase::move();
    mpModel->mObjStatus |= 4;
    cpDDMrlMgr* mrlmgr = mpEnemy->mpDDMrlMgr;
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno++;
            mrlmgr->requestDeadShader();
            mpEnemy->setDrawMode(mpEnemy->getDrawMode() & ~(nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST));
            cpTransparencyCtrl* pTransparency = mpEnemy->mpTransparencyCtrl;
            if (pTransparency != nullptr) {
                pTransparency->setActive(false);
            }
        }
        break;
    case 1:
        mCallEffectTimer -= mpEnemy->getDeltaTime();
        if (mCallEffectTimer <= 0.0f) {
            mRno++;
            static_cast<sEffectExt*>(sEffect::getInstance())->setDeadEffect(mpEnemy, nullptr);
        }
        break;
    case 2:
        mEraseTimer -= mpEnemy->getDeltaTime();
        if (mrlmgr->isEndDeadShader() || mEraseTimer <= 0.0f) {
            mRno++;
            sEnemyManager::getInstance()->releaseUnit(mpEnemy);
        }
        break;
    }
}

void cEmActDeadSelf::final() {
    this->cEmActDeadBase::final();
}

MtObject* cEmActSpBlow::MyDTI::newInstance() const {
    return new (16u) cEmActSpBlow;
}

void cEmActSpBlow::preInit() {
    cEmActDamageBase::preInit();
    if (mpModel == nullptr || mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    u32 detailType = 1;
    const cActParam* pActParam = mpModel->getActMgrPtr()->getActParam_PreInit();
    if (pActParam != nullptr) {
        detailType = pActParam->getDmDetailType();
    }
    if (detailType == 6) {
        detailType = 1;
    }
    if (isAdjustDmDir(nObjCollision::REACTION_BLOW, detailType)) {
        setRotInterFrameZero();
    }
}

void cEmActSpBlow::init() {
    this->cEmActDamageBase::init();
    mIsUseDmColParam = true;
    mDamping = 0.0f;
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
        setBlowVelocity();
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setLandAction(mpParam->getNextAction());
        }
    }
    setDownTimer(nEnemy::DTT_FROM_TAKE_DOWN);
}

void cEmActSpBlow::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
    MtVector3 frame56(nDDOMath::accelerateXZ(mpEnemy->mVelocity, mDamping * mpEnemy->mDeltaTime));
    mpEnemy->mVelocity.x = frame56.x;
    mpEnemy->mVelocity.y = frame56.y;
    mpEnemy->mVelocity.z = frame56.z;
    mpEnemy->mVelocity.pad_ = 0.0f;
}

void cEmActSpBlow::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActStun::MyDTI::newInstance() const {
    return new (16u) cEmActStun;
}

void cEmActStun::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActStun::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
}

void cEmActStun::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActStunEnd::MyDTI::newInstance() const {
    return new (16u) cEmActStunEnd;
}

void cEmActStunEnd::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActStunEnd::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActStunEnd::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActSleepStart::MyDTI::newInstance() const {
    return new (16u) cEmActSleepStart;
}

void cEmActSleepStart::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActSleepStart::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cEmActSleepStart::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActSleepLoop::MyDTI::newInstance() const {
    return new (16u) cEmActSleepLoop;
}

void cEmActSleepLoop::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActSleepLoop::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x10000004ul;
    if (!mpEnemy->isMaster()) {
        return;
    }
    if (mpEnemy->getOcdCtrlPtr() == nullptr) {
        return;
    }
    if (!mpEnemy->getOcdCtrlPtr()->isOcdActive(4099u)) {
        endDamageAction();
    }
}

void cEmActSleepLoop::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActBind::MyDTI::newInstance() const {
    return new (16u) cEmActBind;
}

void cEmActBind::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActBind::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActBind::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActWind::MyDTI::newInstance() const {
    return new (16u) cEmActWind;
}

void cEmActWind::preInit() {
    this->cEmActDamageBase::preInit();
    if (!isAdjustDmDir(nObjCollision::REACTION_STORM, 0u)) {
        return;
    }
    setRotInterFrameZero();
}

void cEmActWind::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
        mIsUseDmColParam = true;
        mDamping = 0.0f;
        if (mpParam != nullptr) {
            setVelocityFromDamageVec(nObjCollision::REACTION_STORM, 0u);
        }
    } else {
        mIsUseDmColParam = true;
        mDamping = 0.0f;
    }
}

void cEmActWind::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x200000004ul;
    MtVector3 frame56(nDDOMath::accelerateXZ(mpEnemy->mVelocity, mDamping * mpEnemy->mDeltaTime));
    mpEnemy->mVelocity.x = frame56.x;
    mpEnemy->mVelocity.y = frame56.y;
    mpEnemy->mVelocity.z = frame56.z;
    mpEnemy->mVelocity.pad_ = 0.0f;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActWind::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActQuake::MyDTI::newInstance() const {
    return new (16u) cEmActQuake;
}

void cEmActQuake::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActQuake::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 0x200000004ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActQuake::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActGuardHit::MyDTI::newInstance() const {
    return new (16u) cEmActGuardHit;
}

void cEmActGuardHit::preInit() {
    this->cEmActDamageBase::preInit();
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    if (pEnemy == nullptr) {
        return;
    }
    pEnemy->mContinuousGuardCnt = pEnemy->mContinuousGuardCnt + 1u;
    pEnemy->mContinuousGuardTimer = 90.0f;
}

void cEmActGuardHit::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActGuardHit::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActGuardHit::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActGuardBreak::MyDTI::newInstance() const {
    return new (16u) cEmActGuardBreak;
}

void cEmActGuardBreak::preInit() {
    this->cEmActDamageBase::preInit();
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    if (pEnemy == nullptr) {
        return;
    }
    pEnemy->mContinuousGuardCnt = 0;
    pEnemy->mContinuousGuardTimer = 0.0f;
}

void cEmActGuardBreak::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
}

void cEmActGuardBreak::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 128ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActGuardBreak::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActRigid::MyDTI::newInstance() const {
    return new (16u) cEmActRigid;
}

void cEmActRigid::init() {
    cEmActDamageBase::init();
    if (mpParam != nullptr) {
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 0.0f);
        }
        mpEnemy->mVelocity = MtVector3::Zero;
        mpEnemy->mAcceleration = MtVector3::Zero;
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
}

void cEmActRigid::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 4;
    u32 seq = mpModel->mMotion[MOT_BASE].getSequence(1);
    seq &= ~(1u << uEnemy::SEQ_NO_ROTATE_0);
    seq &= ~(1u << uEnemy::SEQ_NO_ROTATE_1);
    seq &= ~(1u << uEnemy::SEQ_NO_LENGTH_0);
    seq &= ~(1u << uEnemy::SEQ_NO_LENGTH_1);
    mpModel->mMotion[MOT_BASE].setSequence(1, seq);
    cpOcdCtrl* pOcd = mpEnemy->getOcdCtrl();
    u32 ocdUID = mpParam != nullptr ? static_cast<u32>(mpParam->mParam5) : 0;
    if (pOcd != nullptr && !pOcd->isOcdActive(ocdUID)) {
        endDamageAction();
    }
}

void cEmActRigid::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActRigidAir::MyDTI::newInstance() const {
    return new (16u) cEmActRigidAir;
}

void cEmActRigidAir::init() {
    cEmActDamageBase::init();
    if (mpParam != nullptr) {
        if (mpParam->getMotNo0() != 0xFFFF) {
            setMotion(mpParam->getMotNo0(), true, 0, 5.0f, 1.0f, 0.0f);
        }
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 0.0f);
        }
        mpEnemy->mVelocity = MtVector3::Zero;
        mpEnemy->mAcceleration = MtVector3(0.0f, -2.0f, 0.0f);
        setLandAction(0xFFFFFFFFu);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
}

void cEmActRigidAir::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 4;
    u32 seq = mpModel->mMotion[MOT_BASE].getSequence(1);
    seq &= ~(1u << uEnemy::SEQ_NO_ROTATE_0);
    seq &= ~(1u << uEnemy::SEQ_NO_ROTATE_1);
    seq &= ~(1u << uEnemy::SEQ_NO_LENGTH_0);
    seq &= ~(1u << uEnemy::SEQ_NO_LENGTH_1);
    mpModel->mMotion[MOT_BASE].setSequence(1, seq);
    cpOcdCtrl* pOcd = mpEnemy->getOcdCtrl();
    u32 ocdUID = mpParam != nullptr ? static_cast<u32>(mpParam->mParam5) : 0;
    if (pOcd != nullptr && !pOcd->isOcdActive(ocdUID)) {
        endDamageAction();
    }
}

void cEmActRigidAir::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActRigidFly::MyDTI::newInstance() const {
    return new (16u) cEmActRigidFly;
}

void cEmActRigidFly::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, 0.0f, 0.0f, 1.0f);
    uEnemy* t0 = mpEnemy;
    t0->mVelocity.x = MtVector3::Zero.x;
    t0->mVelocity.y = MtVector3::Zero.y;
    t0->mVelocity.z = MtVector3::Zero.z;
    t0->mVelocity.pad_ = 0.0f;
    t0->mAcceleration.x = 0.0f;
    t0->mAcceleration.y = -2.0f;
    t0->mAcceleration.z = 0.0f;
    t0->mAcceleration.pad_ = 0.0f;
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setLandAction(mpParam->getNextAction());
}

void cEmActRigidFly::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 12ul;
}

void cEmActRigidFly::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActRigidLanding::MyDTI::newInstance() const {
    return new (16u) cEmActRigidLanding;
}

void cEmActRigidLanding::preInit() {
    this->cEmActDamageBase::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpActMgr == nullptr) {
        return;
    }
    if (mpActMgr == nullptr) {
        return;
    }
    mpActMgr->checkPriority(mpActMgr->getActPrio(), static_cast<cHitInfoAfter*>(nullptr), false);
}

void cEmActRigidLanding::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    setMotion(mpParam->getMotNo0(), true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->getNextAction() == 0xFFFFFFFFu) {
        return;
    }
    setEndAction(mpParam->getNextAction());
}

void cEmActRigidLanding::move() {
    cEmActDamageBase::move();
    mpModel->mObjStatus |= 4;
    u32 seq = mpModel->mMotion[MOT_BASE].getSequence(1);
    seq &= ~(1u << uEnemy::SEQ_NO_ROTATE_0);
    seq &= ~(1u << uEnemy::SEQ_NO_ROTATE_1);
    mpModel->mMotion[MOT_BASE].setSequence(1, seq);
    cpOcdCtrl* pOcd = mpEnemy->getOcdCtrl();
    u32 ocdUID = mpParam != nullptr ? static_cast<u32>(mpParam->mParam5) : 0;
    if (pOcd != nullptr && !pOcd->isOcdActive(ocdUID)) {
        endDamageAction();
    }
}

void cEmActRigidLanding::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActRigidEnd::MyDTI::newInstance() const {
    return new (16u) cEmActRigidEnd;
}

void cEmActRigidEnd::init() {
    this->cEmActDamageBase::init();
    if (mpParam == nullptr) {
        return;
    }
    if (mpEnemy->isFloatEnemy()) {
        setMotion(mpParam->getMotNo1(), true, 0u, 5.0f, 1.0f, 1.0f);
    } else {
        setMotion(mpParam->getMotNo0(), true, 0u, 5.0f, 1.0f, 1.0f);
    }
}

void cEmActRigidEnd::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endDamageAction();
}

void cEmActRigidEnd::final() {
    this->cEmActDamageBase::final();
}

MtObject* cEmActMoveFreezeDie::MyDTI::newInstance() const {
    return new (16u) cEmActMoveFreezeDie;
}

void cEmActMoveFreezeDie::init() {
    cEmActDamageBase::init();
    mStopTime = 45.0f;
    if (mpParam != nullptr) {
        u32 num = mpModel->getBlendNum();
        for (u32 i = 0; i < num; i++) {
            mpModel->setMotionSpeed(i, 0.0f);
        }
        mpEnemy->mVelocity = MtVector3::Zero;
        mpEnemy->mAcceleration = MtVector3::Zero;
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
}

void cEmActMoveFreezeDie::move() {
    this->cEmActDamageBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 4ul;
    if (this->cAction::mRno != 0) {
        return;
    }
    f32 t0 = sWorkRate::getInstance()->calc(3u);
    mStopTime = mStopTime - t0;
    if (!mpEnemy->isAbnormalConditionActive(4107u)) {
        if (mpEnemy->isAbnormalConditionActive(4106u)) {
            if (0.0f > mStopTime) {
                mStopTime = 0.0f;
                if (mpEnemy->isAbnormalConditionActive(4107u)) {
                    mpEnemy->recoverAbnormalCondition(4107u);
                } else {
                    if (mpEnemy->isAbnormalConditionActive(4106u)) {
                        mpEnemy->recoverAbnormalCondition(4106u);
                    }
                }
                endAction();
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        } else {
            this->cAction::mRno = this->cAction::mRno + 1u;
            endAction();
        }
    } else {
        if (0.0f > mStopTime) {
            mStopTime = 0.0f;
            if (mpEnemy->isAbnormalConditionActive(4107u)) {
                mpEnemy->recoverAbnormalCondition(4107u);
            } else {
                if (mpEnemy->isAbnormalConditionActive(4106u)) {
                    mpEnemy->recoverAbnormalCondition(4106u);
                }
            }
            endAction();
            this->cAction::mRno = this->cAction::mRno + 1u;
        }
    }
}

void cEmActMoveFreezeDie::final() {
    this->cEmActDamageBase::final();
}

const MtDTI& cEmActSwayed::getDTI() const {
    return cEmActSwayed::DTI;
}

const MtDTI& cEmActDead::getDTI() const {
    return cEmActDead::DTI;
}

const MtDTI& cEmActShrink::getDTI() const {
    return cEmActShrink::DTI;
}

const MtDTI& cEmActAirShrink::getDTI() const {
    return cEmActAirShrink::DTI;
}

const MtDTI& cEmActAirShrinkBlow::getDTI() const {
    return cEmActAirShrinkBlow::DTI;
}

const MtDTI& cEmActSwayedEnd::getDTI() const {
    return cEmActSwayedEnd::DTI;
}

const MtDTI& cEmActJumpSwayed::getDTI() const {
    return cEmActJumpSwayed::DTI;
}

const MtDTI& cEmActJumpSwayedLanding::getDTI() const {
    return cEmActJumpSwayedLanding::DTI;
}

const MtDTI& cEmActJumpSwayedGetup::getDTI() const {
    return cEmActJumpSwayedGetup::DTI;
}

const MtDTI& cEmActAirSwayed::getDTI() const {
    return cEmActAirSwayed::DTI;
}

const MtDTI& cEmActAirSwayedLanding::getDTI() const {
    return cEmActAirSwayedLanding::DTI;
}

const MtDTI& cEmActAirSwayedGetup::getDTI() const {
    return cEmActAirSwayedGetup::DTI;
}

const MtDTI& cEmActFallSwayed::getDTI() const {
    return cEmActFallSwayed::DTI;
}

const MtDTI& cEmActFallSwayedLanding::getDTI() const {
    return cEmActFallSwayedLanding::DTI;
}

const MtDTI& cEmActBlow::getDTI() const {
    return cEmActBlow::DTI;
}

const MtDTI& cEmActBlowLanding::getDTI() const {
    return cEmActBlowLanding::DTI;
}

const MtDTI& cEmActCrush::getDTI() const {
    return cEmActCrush::DTI;
}

const MtDTI& cEmActCrushLanding::getDTI() const {
    return cEmActCrushLanding::DTI;
}

const MtDTI& cEmActCrushLandingToDown::getDTI() const {
    return cEmActCrushLandingToDown::DTI;
}

const MtDTI& cEmActDmgToFall::getDTI() const {
    return cEmActDmgToFall::DTI;
}

const MtDTI& cEmActAltitudeFall::getDTI() const {
    return cEmActAltitudeFall::DTI;
}

const MtDTI& cEmActAltitudeLanding::getDTI() const {
    return cEmActAltitudeLanding::DTI;
}

const MtDTI& cEmActToDown::getDTI() const {
    return cEmActToDown::DTI;
}

const MtDTI& cEmActCrushToDown::getDTI() const {
    return cEmActCrushToDown::DTI;
}

const MtDTI& cEmActFallToDown::getDTI() const {
    return cEmActFallToDown::DTI;
}

const MtDTI& cEmActDown::getDTI() const {
    return cEmActDown::DTI;
}

const MtDTI& cEmActChanceDown::getDTI() const {
    return cEmActChanceDown::DTI;
}

const MtDTI& cEmActDmgDown::getDTI() const {
    return cEmActDmgDown::DTI;
}

const MtDTI& cEmActGetup::getDTI() const {
    return cEmActGetup::DTI;
}

const MtDTI& cEmActGetupFromChanceDown::getDTI() const {
    return cEmActGetupFromChanceDown::DTI;
}

const MtDTI& cEmActDeadSelf::getDTI() const {
    return cEmActDeadSelf::DTI;
}

const MtDTI& cEmActSpBlow::getDTI() const {
    return cEmActSpBlow::DTI;
}

const MtDTI& cEmActStun::getDTI() const {
    return cEmActStun::DTI;
}

const MtDTI& cEmActStunEnd::getDTI() const {
    return cEmActStunEnd::DTI;
}

const MtDTI& cEmActSleepStart::getDTI() const {
    return cEmActSleepStart::DTI;
}

const MtDTI& cEmActSleepLoop::getDTI() const {
    return cEmActSleepLoop::DTI;
}

const MtDTI& cEmActBind::getDTI() const {
    return cEmActBind::DTI;
}

const MtDTI& cEmActWind::getDTI() const {
    return cEmActWind::DTI;
}

const MtDTI& cEmActQuake::getDTI() const {
    return cEmActQuake::DTI;
}

const MtDTI& cEmActGuardHit::getDTI() const {
    return cEmActGuardHit::DTI;
}

const MtDTI& cEmActGuardBreak::getDTI() const {
    return cEmActGuardBreak::DTI;
}

const MtDTI& cEmActRigid::getDTI() const {
    return cEmActRigid::DTI;
}

const MtDTI& cEmActRigidAir::getDTI() const {
    return cEmActRigidAir::DTI;
}

const MtDTI& cEmActRigidFly::getDTI() const {
    return cEmActRigidFly::DTI;
}

const MtDTI& cEmActRigidLanding::getDTI() const {
    return cEmActRigidLanding::DTI;
}

const MtDTI& cEmActRigidEnd::getDTI() const {
    return cEmActRigidEnd::DTI;
}

const MtDTI& cEmActMoveFreezeDie::getDTI() const {
    return cEmActMoveFreezeDie::DTI;
}

inline cEmActShrink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActShrink::MyDTI cEmActShrink::DTI("cEmActShrink", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAirShrink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirShrink::MyDTI cEmActAirShrink::DTI("cEmActAirShrink", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAirShrinkBlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirShrinkBlow::MyDTI cEmActAirShrinkBlow::DTI("cEmActAirShrinkBlow", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActSwayed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActSwayed::MyDTI cEmActSwayed::DTI("cEmActSwayed", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActSwayedEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActSwayedEnd::MyDTI cEmActSwayedEnd::DTI("cEmActSwayedEnd", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActJumpSwayed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActJumpSwayed::MyDTI cEmActJumpSwayed::DTI("cEmActJumpSwayed", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActJumpSwayedLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActJumpSwayedLanding::MyDTI cEmActJumpSwayedLanding::DTI("cEmActJumpSwayedLanding", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActJumpSwayedGetup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActJumpSwayedGetup::MyDTI cEmActJumpSwayedGetup::DTI("cEmActJumpSwayedGetup", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAirSwayed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirSwayed::MyDTI cEmActAirSwayed::DTI("cEmActAirSwayed", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAirSwayedLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirSwayedLanding::MyDTI cEmActAirSwayedLanding::DTI("cEmActAirSwayedLanding", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAirSwayedGetup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAirSwayedGetup::MyDTI cEmActAirSwayedGetup::DTI("cEmActAirSwayedGetup", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActFallSwayed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFallSwayed::MyDTI cEmActFallSwayed::DTI("cEmActFallSwayed", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActFallSwayedLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFallSwayedLanding::MyDTI cEmActFallSwayedLanding::DTI("cEmActFallSwayedLanding", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActBlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBlow::MyDTI cEmActBlow::DTI("cEmActBlow", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActBlowLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBlowLanding::MyDTI cEmActBlowLanding::DTI("cEmActBlowLanding", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActCrush::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCrush::MyDTI cEmActCrush::DTI("cEmActCrush", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActCrushLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCrushLanding::MyDTI cEmActCrushLanding::DTI("cEmActCrushLanding", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActCrushLandingToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCrushLandingToDown::MyDTI cEmActCrushLandingToDown::DTI("cEmActCrushLandingToDown", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActDmgToFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDmgToFall::MyDTI cEmActDmgToFall::DTI("cEmActDmgToFall", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAltitudeFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAltitudeFall::MyDTI cEmActAltitudeFall::DTI("cEmActAltitudeFall", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActAltitudeLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAltitudeLanding::MyDTI cEmActAltitudeLanding::DTI("cEmActAltitudeLanding", &::cEmActBlowLanding::DTI, 112ul, 0u, 0u);

inline cEmActToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActToDown::MyDTI cEmActToDown::DTI("cEmActToDown", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActCrushToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCrushToDown::MyDTI cEmActCrushToDown::DTI("cEmActCrushToDown", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActFallToDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFallToDown::MyDTI cEmActFallToDown::DTI("cEmActFallToDown", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActChanceDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActChanceDown::MyDTI cEmActChanceDown::DTI("cEmActChanceDown", &::cEmActDown::DTI, 112ul, 0u, 0u);

inline cEmActDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDown::MyDTI cEmActDown::DTI("cEmActDown", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActDmgDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDmgDown::MyDTI cEmActDmgDown::DTI("cEmActDmgDown", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActGetup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGetup::MyDTI cEmActGetup::DTI("cEmActGetup", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActGetupFromChanceDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGetupFromChanceDown::MyDTI cEmActGetupFromChanceDown::DTI("cEmActGetupFromChanceDown", &::cEmActGetup::DTI, 112ul, 0u, 0u);

inline cEmActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDead::MyDTI cEmActDead::DTI("cEmActDead", &::cEmActDeadBase::DTI, 112ul, 0u, 0u);

inline cEmActDeadSelf::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDeadSelf::MyDTI cEmActDeadSelf::DTI("cEmActDeadSelf", &::cEmActDeadBase::DTI, 112ul, 0u, 0u);

inline cEmActSpBlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActSpBlow::MyDTI cEmActSpBlow::DTI("cEmActSpBlow", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActStun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActStun::MyDTI cEmActStun::DTI("cEmActStun", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActStunEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActStunEnd::MyDTI cEmActStunEnd::DTI("cEmActStunEnd", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActSleepStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActSleepStart::MyDTI cEmActSleepStart::DTI("cEmActSleepStart", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActSleepLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActSleepLoop::MyDTI cEmActSleepLoop::DTI("cEmActSleepLoop", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActBind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBind::MyDTI cEmActBind::DTI("cEmActBind", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActWind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActWind::MyDTI cEmActWind::DTI("cEmActWind", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActQuake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActQuake::MyDTI cEmActQuake::DTI("cEmActQuake", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActGuardHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGuardHit::MyDTI cEmActGuardHit::DTI("cEmActGuardHit", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActGuardBreak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActGuardBreak::MyDTI cEmActGuardBreak::DTI("cEmActGuardBreak", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActRigid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRigid::MyDTI cEmActRigid::DTI("cEmActRigid", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActRigidAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRigidAir::MyDTI cEmActRigidAir::DTI("cEmActRigidAir", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActRigidFly::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRigidFly::MyDTI cEmActRigidFly::DTI("cEmActRigidFly", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActRigidLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRigidLanding::MyDTI cEmActRigidLanding::DTI("cEmActRigidLanding", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActRigidEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActRigidEnd::MyDTI cEmActRigidEnd::DTI("cEmActRigidEnd", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActMoveFreezeDie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActMoveFreezeDie::MyDTI cEmActMoveFreezeDie::DTI("cEmActMoveFreezeDie", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

