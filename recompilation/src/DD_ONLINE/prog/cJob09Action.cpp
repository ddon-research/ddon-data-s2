// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cJob09Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpJob09.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "cpRotateCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rJumpParamTbl.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlAlchemyObj.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cJob09AttackS::MyDTI::newInstance() const {
    return new (16u) cJob09AttackS;
}

void cJob09AttackS::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->getParam0();
            mIndex = pActParam->getParam1();
            mpModel->setDDOMotion(MOT_BASE, param, true, 0u, -1.0f, 0.0f, 1.0f);
            mpHuman->mpJob09->resetEffectCtrlData();
            mpHuman->mpJob09->setAlchemyCoreEffectData(5, 0, 10u);
            mpHuman->mpJob09->setAlchemyCoreEffectFinishData(5, 1, 11u, false);
            mpHuman->mpJob09->setAlchemyCoreSe(102, -1, 101, false);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            mpHuman->mpJob09->resetEffectCtrlData();
            mpHuman->mpJob09->setAlchemyCoreEffectData(5, 0, 10u);
            mpHuman->mpJob09->setAlchemyCoreEffectFinishData(5, 1, 11u, false);
            mpHuman->mpJob09->setAlchemyCoreSe(102, -1, 101, false);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->mpJob09->resetEffectCtrlData();
        mpHuman->mpJob09->setAlchemyCoreEffectData(5, 0, 10u);
        mpHuman->mpJob09->setAlchemyCoreEffectFinishData(5, 1, 11u, false);
        mpHuman->mpJob09->setAlchemyCoreSe(102, -1, 101, false);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    }
    mAttackIndex = 0;
}

void cJob09AttackS::move() {
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    cHumanActBase::move();
    if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_09_ATTACK_S_1) {
        uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
        if (pMot->getFrame() >= mpHuman->getJobAdjustParam(40)) {
            u32 attr = pMot->getAttr();
            attr &= ~1u;
            pMot->setAttr(attr);
        } else {
            f32 range = mpHuman->getComAdjustParam(3) * 0.0174532942f;
            f32 dist = mpHuman->getComAdjustParam(4);
            cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpHuman, cpLockOn::MODE_NEAREST, dist, range, 0, 0.0f, nullptr);
            if (pLock != nullptr) {
                MtVector3 tmp = pLock->mPos - mpHuman->mPos;
                tmp.y = 0.0f;
                f32 tar_dist_sq = tmp.lengthSq();
                if (tar_dist_sq < nDDOMath::Sq(mpHuman->getJobAdjustParam(39))) {
                    u32 attr = pMot->getAttr();
                    attr |= 1;
                    pMot->setAttr(attr);
                }
            }
        }
    }
    if (mAttackIndex != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
        createShl();
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackS::createShl() {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 0;
    switch (mIndex) {
    case 1:
        info.mShotIndex = mAttackIndex;
        break;
    case 2:
        info.mShotIndex = mAttackIndex + 1;
        break;
    case 3:
        info.mShotIndex = mAttackIndex + 2;
        break;
    default:
        return;
    }
    mAttackIndex++;
    
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->getQuat().getDirection();
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
}

MtObject* cJob09DelayAttack::MyDTI::newInstance() const {
    return new (16u) cJob09DelayAttack;
}

void cJob09DelayAttack::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->getParam0();
            mIndex = pActParam->getParam1();
            mpModel->setDDOMotion(MOT_BASE, param, true, 0u, -1.0f, 0.0f, 1.0f);
            mIsHoming = false;
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            mIsHoming = false;
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        mIsHoming = false;
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    }
    mAttackIndex = 0;
}

void cJob09DelayAttack::move() {
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    cHumanActBase::move();
    if (mAttackIndex != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
        createShl();
    }
    if (mpHuman->isMaster() && mIndex == 2) {
        if (mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
                if (!mIsHoming) {
                    if (!mpHuman->mpRotateCtrl->isBusy()) {
                        mIsHoming = true;
                    }
                } else {
                    f32 speed = mpHuman->getJobAdjustParam(19);
                    f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
                    mpHuman->mpRotateCtrl->setFinalAngleY(angle, speed * 0.0174532942f);
                }
            } else {
                mpHuman->mpRotateCtrl->setFinalAngleY(mpHuman->getAngle().y, -1.0f);
                mRno0++;
            }
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09DelayAttack::createShl() {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 1;
    switch (mIndex) {
    case 1:
        info.mShotIndex = mAttackIndex;
        break;
    case 2:
        info.mShotIndex = mAttackIndex + 1;
        break;
    case 3:
        info.mShotIndex = mAttackIndex + 4;
        break;
    default:
        return;
    }
    mAttackIndex++;
    
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->getQuat().getDirection();
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
}

void cJob09DelayAttack::final() {
    this->cHumanActBase::final();
}

MtObject* cJob09ReleaseAlchemyPre::MyDTI::newInstance() const {
    return new (16u) cJob09ReleaseAlchemyPre;
}

void cJob09ReleaseAlchemyPre::init() {
    cHumanActBase::init();
    mFlgAir = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgAir = pActParam->getParam1() == 1;
        }
    }
    f32 motion_speed = 1.0f;
    s32 level, param;
    f32 abilityrate;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0204, level, param, 0)) {
        abilityrate = static_cast<f32>(param) / 100.0f;
        motion_speed *= abilityrate;
    }
    if (mFlgAir) {
        mpModel->setDDOMotion(nHuman::MOT_JOB09_RELEASE_ALCHEMY_AIR, true, 0, 5.0f, 0.0f, motion_speed);
    } else {
        mpModel->setDDOMotion(nHuman::MOT_JOB09_RELEASE_ALCHEMY, true, 0, 5.0f, 0.0f, motion_speed);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    if (mFlgAir) {
        mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 14);
        setLandAction(-1);
        if (mpHuman->mpJob09 != nullptr) {
            mpHuman->mpJob09->addAirAlchemyReleaseCount();
        }
    }
}

void cJob09ReleaseAlchemyPre::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (mFlgAir) {
        if (this->cAction::mRno1 == 0) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 15u);
                this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        if (mFlgAir) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 8198;
        } else {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 8196;
        }
        endAction();
    }
}

MtObject* cJob09ReleaseAlchemy::MyDTI::newInstance() const {
    return new (16u) cJob09ReleaseAlchemy;
}

void cJob09ReleaseAlchemy::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->mpJob09->entryExplosionShl();
    }
}

void cJob09ReleaseAlchemy::init() {
    cHumanActBase::init();
    mFlgAir = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgAir = pActParam->getParam1() == 1;
        }
    }
    u32 motNo = mpHuman->getMotionNo(MOT_BASE);
    mpHuman->setMotionSpeed(MOT_BASE, 1.0f);
    if (!mFlgAir) {
        if (motNo != nHuman::MOT_JOB09_RELEASE_ALCHEMY) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB09_RELEASE_ALCHEMY, true, 0, -1.0f, 15.0f, 1.0f);
        }
    } else {
        if (motNo != nHuman::MOT_JOB09_RELEASE_ALCHEMY_AIR) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB09_RELEASE_ALCHEMY_AIR, true, 0, -1.0f, 15.0f, 1.0f);
        }
    }
    cContextInterface& con = mpHuman->getContextInterface();
    if (mpHuman->mpJob09 != nullptr) {
        if (!mpHuman->isMaster()) {
            u32 medal_id = con.getActFreeWork();
            mpHuman->mpJob09->setMedalItemId(medal_id);
        }
    }
    if (mFlgAir) {
        setLandAction(-1);
    }
    mpHuman->mpJob09->setContextCS03ValueMax(false);
}

void cJob09ReleaseAlchemy::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (mFlgAir) {
        if (this->cAction::mRno1 == 0) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 18u, 1u, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 15u);
                this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            }
        }
        if (0.0f > mpHuman->mVelocity.y) {
            mpHuman->mIsLandActJudge = true;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

MtObject* cJob09AvoidAlchemy::MyDTI::newInstance() const {
    return new (16u) cJob09AvoidAlchemy;
}

void cJob09AvoidAlchemy::init() {
    cHumanActBase::init();
    
    mSpeed = 0.0f;
    
    u32 param = 0;
    bool lever = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
            lever = (pActParam->getParam1() == 1);
        }
    }
    
    mpHuman->setDDOMotion(param, true, 1, 10.0f, 0.0f, 1.0f);
    
    mSpeed = mpHuman->getJobAdjustParam(1);
    
    mAbilityRate = 1.0f;
    s32 ab_level;
    s32 ab_param;
    if (mpHuman->getContextPlayerInfo() != nullptr &&
        mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0113, ab_level, ab_param, 0)) {
        mAbilityRate = static_cast<f32>(ab_param) / 100.0f;
    }
    
    mSpeed *= mAbilityRate;
    
    mpHuman->mVelocity = mMoveVector * mSpeed;
    
    if (lever) {
        mMoveVector = -mpHuman->getFinalQuat().getDirection();
        mpHuman->setFinalDir(-mMoveVector, -1.0f);
    } else {
        mMoveVector = -mpHuman->mQuat.getDirection();
        mpHuman->setFinalDir(-mMoveVector, -1.0f);
    }
    
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1, 17);
    mRno0 = 0;
    
    f32 invincibleTime = mpHuman->getJobAdjustParam(32);
    nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
    mpHuman->setPawnEscapeInvincible();
}

void cJob09AvoidAlchemy::move() {
    mpHuman->mObjStatus |= 0x40000001;
    
    cHumanActBase::move();
    
    if (mRno0 == 0) {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (count != 0) {
            mRno0++;
    
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 5;
            info.mShotIndex = 0;
    
            const uModel::Joint* pJoint = mpHuman->getJointFromNo(2);
            info.mPos = pJoint != nullptr ? pJoint->getWorldPos() : mpModel->getWorldPos() + MtVector3(0.0f, 100.0f, 0.0f);
            info.mDirection = mpHuman->mpRotateCtrl->getFinalQuat().getDirection();
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    
            uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
            if (pShl != nullptr) {
                s32 level;
                s32 param;
                if (mpHuman->getContextPlayerInfo() != nullptr &&
                    mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0203, level, param, 0)) {
                    pShl->addExtendDieTime(static_cast<f32>(param));
                }
            }
        }
    }
    
    if (mRno1 == 0) {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count != 0) {
            mpHuman->mVelocity = MtVector3::Zero;
    
            uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
            u32 attr = pMot->getAttr();
            attr &= ~1u;
            pMot->setAttr(attr);
    
            mRno1++;
        } else {
            f32 delta = mpHuman->getJobAdjustParam(2);
            delta *= mAbilityRate;
    
            mSpeed = nDDOMath::accelerate(mSpeed, delta * mpHuman->getDeltaTime());
            if (mSpeed > 0.0f) {
                mpHuman->mVelocity = mMoveVector * mSpeed;
            } else {
                mpHuman->mVelocity = MtVector3::Zero;
            }
        }
    }
    
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cJob09AttackLClimbBase::MyDTI::newInstance() const {
    return new (16u) cJob09AttackLClimbBase;
}

void cJob09AttackLClimbBase::init() {
    this->cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob09AttackLClimbBase::move() {
    this->cHumanActBase::move();
    if (checkEscape()) {
        this->cAction::mRno3 = 1;
    } else {
        debugDispTargetPos(*mpHuman);
        updateClimbInterpolatePos(*mpHuman);
        followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
        if (!findClimbCapsuleError()) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
            }
        }
    }
}

void cJob09AttackLClimbBase::final() {
    this->cHumanActEnemyClimbBase::final();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->setPivotActive(false);
}

MtObject* cJob09AttackLStartBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStartBase<cHumanActBase>;
}

MtObject* cJob09AttackLStartBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStartBase<cJob09AttackLClimbBase>;
}

MtObject* cJob09AttackLLoopBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLLoopBase<cHumanActBase>;
}

MtObject* cJob09AttackLLoopBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLLoopBase<cJob09AttackLClimbBase>;
}

MtObject* cJob09AttackLFinishBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLFinishBase<cHumanActBase>;
}

MtObject* cJob09AttackLFinishBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLFinishBase<cJob09AttackLClimbBase>;
}

MtObject* cJob09AttackLStopBase<cHumanActBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStopBase<cHumanActBase>;
}

MtObject* cJob09AttackLStopBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09AttackLStopBase<cJob09AttackLClimbBase>;
}

MtObject* cJob09AirAttackS::MyDTI::newInstance() const {
    return new (16u) cJob09AirAttackS;
}

void cJob09AirAttackS::init() {
    cHumanActBase::init();
    u32 mot_no = 0;
    mIsForward = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mot_no = pActParam->getParam0();
            mIsForward = pActParam->getParam1() == 1;
        }
    }
    mpHuman->setDDOMotion(mot_no, true, 0, 10.0f, 0.0f, 1.0f);
    if (!mIsForward) {
        setLandAction(0xffffffffu);
    }
    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FALL);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
}

void cJob09AirAttackS::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x2;
    mpHuman->mObjStatus |= 0x2000;
    if (mIsForward) {
        mpHuman->onLandActJudge();
    } else {
        switch (mRno0) {
        case 0:
            if (nHumanActUtility::cheakSequence(*mpHuman, 0x12, 1, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, 1, 2);
                mRno0++;
            } else {
                break;
            }
        case 1:
            if (mpHuman->mVelocity.y > 0.0f) {
                break;
            }
            mpHuman->onLandActJudge();
            mRno0++;
            break;
        case 2:
            mpHuman->onLandActJudge();
            break;
        }
    }
    if (mRno1 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) != 0) {
            createShl();
            mRno1++;
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09AirAttackS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob09SecondJump::MyDTI::newInstance() const {
    return new (16u) cJob09SecondJump;
}

void cJob09SecondJump::init() {
    this->cHumanActBase::init();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, 788u, true, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 25;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setLandAction(0xFFFFFFFFu);
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    mpHuman->mpJob09->mCountSecondJump = mpHuman->mpJob09->mCountSecondJump + 1u;
}

void cJob09SecondJump::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 2;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 0) {
            break;
        }
        mFlgUpdateJumpMove = true;
        mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 20, false);
        ++mRno0;
    case 1:
        if (!(mpHuman->mVelocity.y > 0.0f)) {
            setLandAction(nHuman::ACT_LAND);
            ++mRno0;
        }
        break;
    }
    if (mRno1 == 0) {
        f32 frame = mpHuman->getMotionFrame(MOT_BASE);
        if (!(2.0f > frame)) {
            sEffectExt::EfcParam param;
            MtMatrix mat;
            mat.setRotateQuaternion(mpHuman->getFinalQuat());
            MtVector3 offset(0.0f, 30.0f, -40.0f);
            offset = offset.transformNormal(mat);
            MtVector3 vec = mat.eulerAngleZXY();
            vec = vec * 57.2957764f;
            param.setPos(offset + mpHuman->getWorldPos());
            param.setAngle(vec);
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            if (pEpv) {
                static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, 6, param, mpHuman);
            }
            ++mRno1;
        }
    }
    if (mFlgUpdateJumpMove) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09SecondJump::final() {
    this->cHumanActBase::final();
}

MtObject* cJob09Custom01::MyDTI::newInstance() const {
    return new (16u) cJob09Custom01;
}

void cJob09Custom01::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1124u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom01::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno0 != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) == 0) {
        return;
    }
    setEndAction(4097u);
    endAction();
}

void cJob09Custom01::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom01Attack::MyDTI::newInstance() const {
    return new (16u) cJob09Custom01Attack;
}

void cJob09Custom01Attack::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    setCstmResource(mCustomSkillID);
    if (mpModel->getMotionNo(0u) != 1124) {
        mpModel->setDDOMotion(MOT_BASE, 1124u, true, 0u, 5.0f, 25.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
    this->cAction::mRno1 = 0;
    mCameraTime = 0.0f;
}

void cJob09Custom01Attack::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno1) {
    case 0:
        if (mpHuman->isMyPlayer()) {
            f32 frame = mpHuman->getMotionFrame(MOT_BASE);
            if (frame < 34.0f) {
                break;
            }
            mCameraTime = 0.0f;
            mRno1++;
        } else {
            break;
        }
    case 1:
        if (mCameraTime < 25.0f) {
            mCameraTime += mpHuman->mDeltaTime;
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(31, mpHuman, false);
        } else {
            mRno1++;
        }
        break;
    }
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            createShell();
            mRno0++;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 5;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 5;
        }
        break;
    case 5:
        mpModel->setDDOMotion(nHuman::MOT_JOB09_CS01_END, true, 0, -1.0f, 0.0f, 1.0f);
        mRno0++;
        break;
    case 6:
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        break;
    }
}

void cJob09Custom01Attack::createShell() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    u32 shell_index = 0;
    if (mSkillLv > nHuman::HM_SKILL_LV_05) {
        shell_index = 1;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 7;
    info.mShotIndex = shell_index;
    info.mDirection = mpHuman->mpRotateCtrl->getFinalQuat().getDirection();
    info.mPos = mpHuman->getWorldPos();
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    mpHuman->mpJob09->flgOnCurrentCreateCSShl();
}

void cJob09Custom01Attack::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom02::MyDTI::newInstance() const {
    return new (16u) cJob09Custom02;
}

void cJob09Custom02::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1128u, true, 0u, 5.0f, 0.0f, 1.0f);
}

void cJob09Custom02::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    setEndAction(4100u);
    endActionNoSend();
}

void cJob09Custom02::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom02AirStart::MyDTI::newInstance() const {
    return new (16u) cJob09Custom02AirStart;
}

void cJob09Custom02AirStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4098u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1129u, true, 0u, 5.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeY(mpHuman, 1u, 0u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setLandAction(4101u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom02AirStart::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    mpHuman->mIsFallSpeedLimitEnable = false;
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 1u);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom02AirStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom02Finish::MyDTI::newInstance() const {
    return new (16u) cJob09Custom02Finish;
}

void cJob09Custom02Finish::init() {
    this->cHumanCustomBase::init();
    mPillarShiNo = 0;
    mFlgStep2 = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgStep2 = pActParam->mParam2 == 1;
        }
        getCustomSkillIDAndLevelFromActNo(4098u);
        setCstmResource(mCustomSkillID);
        if (mFlgStep2) {
            if (mpHuman->getMotionNo(0u) != 1132) {
                uHuman* t0 = mpHuman;
                f32 t1 = t0->getJobAdjustParam(29u);
                t0->setDDOMotion(MOT_BASE, 1132u, true, 0u, 0.0f, t1, 1.0f);
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            } else {
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            }
        } else {
            if (static_cast<int>(mSkillLv) > 5) {
                mpHuman->setDDOMotion(MOT_BASE, 1132u, true, 0u, 5.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1130u, true, 0u, 5.0f, 0.0f, 1.0f);
            }
            setPillarShlNo();
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpModel->mVelocity.x = 0.0f;
            mpModel->mVelocity.z = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
        }
    } else {
        getCustomSkillIDAndLevelFromActNo(4098u);
        setCstmResource(mCustomSkillID);
        if (mFlgStep2) {
            if (mpHuman->getMotionNo(0u) != 1132) {
                uHuman* t0 = mpHuman;
                f32 t1 = t0->getJobAdjustParam(29u);
                t0->setDDOMotion(MOT_BASE, 1132u, true, 0u, 0.0f, t1, 1.0f);
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            } else {
                setPillarShlNo();
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                mpModel->mVelocity.x = 0.0f;
                mpModel->mVelocity.z = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
            }
        } else {
            if (static_cast<int>(mSkillLv) > 5) {
                mpHuman->setDDOMotion(MOT_BASE, 1132u, true, 0u, 5.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 1130u, true, 0u, 5.0f, 0.0f, 1.0f);
            }
            setPillarShlNo();
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpModel->mVelocity.x = 0.0f;
            mpModel->mVelocity.z = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
        }
    }
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    this->cAction::mRno0 = 0;
}

void cJob09Custom02Finish::setPillarShlNo() {
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    nHuman::HM_SKILL_LV t0 = mSkillLv;
    if (pActParam->mParam1 == 1) {
        f32 t1 = mpHuman->getJobAdjustParam(26u);
        f32 middle = mpHuman->getJobAdjustParam(27u);
        if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t1)) {
            if (mFlgStep2) {
                mPillarShiNo = 5;
            } else {
                mPillarShiNo = static_cast<u32>((static_cast<int>(t0) <= 5) ? 3 : 4);
            }
        } else {
            if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-middle)) {
                if (mFlgStep2) {
                    mPillarShiNo = 8;
                } else {
                    mPillarShiNo = static_cast<u32>(static_cast<unsigned long>(static_cast<int>(t0) > 5) | 6);
                }
            } else {
                if (mFlgStep2) {
                    mPillarShiNo = 11;
                } else {
                    mPillarShiNo = static_cast<u32>((static_cast<int>(t0) <= 5) ? 9 : 10);
                }
            }
        }
    } else {
        if (mFlgStep2) {
            mPillarShiNo = 2;
        } else {
            mPillarShiNo = static_cast<u32>(static_cast<int>(t0) > 5);
        }
    }
}

void cJob09Custom02Finish::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            createShell();
            mRno0++;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 5;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0 = 5;
        }
        break;
    case 5:
        mpModel->setDDOMotion(nHuman::MOT_JOB09_CS02_FINISH, true, 0, 3.0f, 0.0f, 1.0f);
        mRno0++;
        break;
    case 6:
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        break;
    }
    if (!mFlgStep2 && mSkillLv >= nHuman::HM_SKILL_LV_06) {
        f32 end_frame = mpHuman->getJobAdjustParam(29);
        if (mpHuman->getMotionFrame(MOT_BASE) >= end_frame) {
            if (mpHuman->isMaster()) {
                bool isAir = false;
                if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActParam() != nullptr) {
                    isAir = mpHuman->getActMgrPtr()->getActParam()->getParam1() == 1;
                }
                if (isAir) {
                    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB09_CUSTOM02_AIR_FINISH_STEP2);
                } else {
                    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB09_CUSTOM02_FINISH_STEP2);
                }
                endAction();
            } else {
                mpHuman->setMotionFrame(MOT_BASE, end_frame);
            }
        }
    }
}

void cJob09Custom02Finish::createShell() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    u32 shell_index = 0;
    if (mPillarShiNo != 0xffffffff) {
        shell_index = mPillarShiNo;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 8;
    info.mShotIndex = shell_index;
    info.mDirection = mpHuman->getQuat().getDirection();
    info.mPos = mpHuman->getWorldPos();
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    mpHuman->mpJob09->flgOnCurrentCreateCSShl();
}

void cJob09Custom02Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom03::MyDTI::newInstance() const {
    return new (16u) cJob09Custom03;
}

void cJob09Custom03::init() {
    cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS03_START_RUN, true, 1, 5.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS03_START, true, 1, 5.0f, 0.0f, 1.0f);
    }
    mIsAngleHoming = false;
    mMoveVector = mpHuman->getFinalQuat().getDirection();
    mMoveLength = 0.0f;
    mSpeed = mpHuman->getJobAdjustParam(13);
    mpHuman->mVelocity = mMoveVector * mSpeed;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mMaxMoveLength = mpHuman->getJobAdjustParam(15);
    } else {
        mMaxMoveLength = mpHuman->getJobAdjustParam(14);
    }
    mRno0 = 0;
    mpHuman->mpJob09->clearCS03StoredTarget();
}

void cJob09Custom03::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x2000;
    f32 delta_time = mpModel->getDeltaTime();
    if (mpHuman->isMaster()) {
        if (!mIsAngleHoming) {
            if (!mpHuman->mpRotateCtrl->isBusy()) {
                mIsAngleHoming = true;
            }
        } else {
            f32 speed = mpHuman->getJobAdjustParam(21);
            f32 angle = nHumanActUtility::getAttackAngleY3(*mpHuman, -1.0f);
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, speed * 0.0174532942f);
            mMoveVector = mpHuman->mQuat.getDirection();
            mpHuman->mVelocity = mMoveVector * mSpeed;
        }
    }
    mMoveLength += mSpeed * delta_time;
    bool flg_finish = mMoveLength >= mMaxMoveLength || mpHuman->isAttackTestHit(nObjCollision::HIT_GROUP_OPPONENT_B);
    if (flg_finish) {
        setEndAction(nHuman::ACT_JOB09_CUSTOM03_ATTACK);
        if (mpHuman->isMaster()) {
            mpHuman->mpRotateCtrl->setFinalQuat(mpHuman->getQuat(), -1.0f);
        }
        endAction();
    }
}

void cJob09Custom03::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom03Attack::MyDTI::newInstance() const {
    return new (16u) cJob09Custom03Attack;
}

void cJob09Custom03Attack::init() {
    cHumanCustomBase::init();
    
    const u32 ActNo = 4104u;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    
    setCstmResource(mCustomSkillID);
    
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mpHuman->setDDOMotion(1136u, true, 0u, 0.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(1135u, true, 0u, 3.0f, 0.0f, 1.0f);
    }
    
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    
    uDDOModel* pTarget = mpHuman->mpJob09->getCS03StoredTarget(0u);
    if (pTarget != nullptr) {
        f32 angle = nDDOMath::getAngleFromVector(pTarget->getWorldPos() - mpHuman->getWorldPos());
        mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.5f);
    }
    
    mpHuman->mpJob09->clearCS03StoredTarget();
    
    mRno0 = 0;
    mRno1 = 0;
    mAttackIndexNormal = 0;
    mAttackIndexSp = 0;
    mStopCheckCount = 0u;
    mSpeed = mpHuman->getJobAdjustParam(16u);
    mMoveVector = mpHuman->getFinalQuat().getDirection();
    mIsAngleHoming = false;
    mTargetNear = false;
}

void cJob09Custom03Attack::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 0x2001;
    if (mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1, MOT_BASE) & 0x40000) {
        u32 num = mStopCheckCount++;
        if (mpHuman->mpJob09->getCS03StoredTargetNum() == 0) {
            if (num == 0) {
                setEndAction(nHuman::ACT_JOB09_CUSTOM03_STOP);
            } else {
                setEndAction(nHuman::ACT_JOB09_CUSTOM03_STOP_2);
            }
            endAction();
            return;
        }
    }
    if (mpHuman->isMaster()) {
        if (!mIsAngleHoming) {
            if (!mpHuman->mpRotateCtrl->isBusy()) {
                mIsAngleHoming = true;
            }
        } else if (mAttackIndexNormal + mAttackIndexSp == 0) {
            f32 range = mpHuman->getJobAdjustParam(0x21) * 0.0174532942f;
            f32 dist = mpHuman->getJobAdjustParam(0x22);
            cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpHuman, cpLockOn::MODE_NEAREST, dist, range, 0, 0.0f, nullptr);
            if (pLock) {
                f32 angle = nDDOMath::getTargetRadianY(pLock->mPos, mpHuman->getPos());
                f32 speed = mpHuman->getJobAdjustParam(0x23);
                mpHuman->mpRotateCtrl->setFinalAngleY(angle, speed * 0.0174532942f);
                mMoveVector = mpHuman->getQuat().getDirection();
                if (!mTargetNear) {
                    MtVector3 tmp = pLock->mPos - mpHuman->getPos();
                    tmp.y = 0.0f;
                    f32 tar_dist_sq = tmp.lengthSq();
                    if (nDDOMath::Sq(mpHuman->getJobAdjustParam(0x24)) > tar_dist_sq) {
                        mTargetNear = true;
                        uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
                        u32 attr = pMot->getAttr() | uModel::Motion::A_NULL_TRANS_OFF;
                        pMot->setAttr(attr);
                    }
                }
            }
        } else {
            mpHuman->mpRotateCtrl->setFinalAngleY(mpHuman->getAngle().y, -1.0f);
        }
    }
    uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
    if (pMot->getFrame() >= mpHuman->getJobAdjustParam(0x26)) {
        u32 attr = pMot->getAttr() & ~uModel::Motion::A_NULL_TRANS_OFF;
        pMot->setAttr(attr);
    }
    switch (mRno1) {
    case 0:
        ++mRno1;
        break;
    case 1: {
        f32 delta_time = mpModel->getDeltaTime();
        f32 rate = mpHuman->getJobAdjustParam(0x11);
        mSpeed = nDDOMath::accelerate(mSpeed, delta_time * rate);
        if (mSpeed < 0.0f) {
            mSpeed = 0.0f;
            ++mRno1;
        }
        break;
    }
    }
    f32 speed = mSpeed;
    if (mTargetNear) {
        speed *= mpHuman->getJobAdjustParam(0x25);
    }
    if (speed > 0.0f) {
        mpHuman->setVelocity(mMoveVector * speed);
    } else {
        mpHuman->setVelocity(MtVector3::Zero);
    }
    if (mAttackIndexNormal != mpHuman->getSequenceCtrlPtr()->getSequenceCount(0)) {
        createShl(false);
    }
    if (mAttackIndexSp != mpHuman->getSequenceCtrlPtr()->getSequenceCount(1)) {
        createShl(true);
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09Custom03Attack::createShl(bool flg_sp) {
    if (!mpHuman) {
        return;
    }
    if (!mpHuman->mpJob09) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 9;
    if (mSkillLv > nHuman::HM_SKILL_LV_05) {
        info.mShotIndex = mAttackIndexNormal + 13 + mAttackIndexSp;
    } else {
        info.mShotIndex = mAttackIndexNormal + 10 + mAttackIndexSp;
    }
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (flg_sp) {
        mAttackIndexSp++;
        if (pShl && pShl->getObjCollisionPtr()) {
            u32 num = mpHuman->mpJob09->getCS03StoredTargetNum();
            for (u32 i = 0; i < num; i++) {
                pShl->getObjCollisionPtr()->mGripAttackOnly.add(mpHuman->mpJob09->getCS03StoredTarget(i));
            }
            if (mStopCheckCount <= 1u) {
                mpHuman->mpJob09->clearCS03StoredTarget();
            }
        }
    } else {
        mAttackIndexNormal++;
    }
}

void cJob09Custom03Attack::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom03Stop::MyDTI::newInstance() const {
    return new (16u) cJob09Custom03Stop;
}

void cJob09Custom03Stop::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM03;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    u32 param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
        }
    }
    mpHuman->setDDOMotion(param, true, 0, 3.0f, 0.0f, 1.0f);
}

void cJob09Custom03Stop::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanCustomBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom03Stop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom04::MyDTI::newInstance() const {
    return new (16u) cJob09Custom04;
}

void cJob09Custom04::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1139u, true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom04::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            createShl();
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom04::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 10;
    info.mShotIndex = mSkillLv - 1;
    MtVector3 pos(0.0f, 100.0f, 150.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_04);
    }
}

void cJob09Custom04::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom05::MyDTI::newInstance() const {
    return new (16u) cJob09Custom05;
}

void cJob09Custom05::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1144u, true, 0u, 10.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
}

void cJob09Custom05::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
}

void cJob09Custom05::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom05Finish::MyDTI::newInstance() const {
    return new (16u) cJob09Custom05Finish;
}

void cJob09Custom05Finish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4109u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1145u, true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom05Finish::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            createShl();
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom05Finish::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 11;
    nDDOGame::ELEMENT_TYPE type = mpHuman->mpJob09->getElementType();
    switch (type) {
    case nDDOGame::ELEMENT_TYPE_FIRE:
        info.mShotIndex = 0;
        break;
    case nDDOGame::ELEMENT_TYPE_ICE:
        info.mShotIndex = 1;
        break;
    case nDDOGame::ELEMENT_TYPE_THUNDER:
        info.mShotIndex = 2;
        break;
    case nDDOGame::ELEMENT_TYPE_HOLY:
        info.mShotIndex = 3;
        break;
    case nDDOGame::ELEMENT_TYPE_DARK:
        info.mShotIndex = 4;
        break;
    default:
        info.mShotIndex = 0;
        break;
    }
    MtVector3 pos(0.0f, 100.0f, 100.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        f32 extend_time = mpHuman->getJobAdjustParam(18);
        u32 add_lv = 0;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            add_lv = mSkillLv - 2;
        } else if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
            add_lv = mSkillLv - 1;
        }
        pShl->addExtendDieTime(extend_time * add_lv);
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_05);
    }
    mpHuman->mpJob09->flgOnCurrentCreateCSShl();
}

void cJob09Custom05Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom06::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06;
}

void cJob09Custom06::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4111u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1119u, true, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mShlUniqId = 0;
    mSlaveCreatedShl = false;
}

void cJob09Custom06::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 != 2) {
        if (this->cAction::mRno0 == 1) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                createShl();
                mSlaveCreatedShl = true;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    requestShlSe();
                    if (mpHuman->isMaster()) {
                        if (mpModel->getInputPtr()->mMoveInfo.type != 0) {
                            setEndAction(4113u);
                        } else {
                            setEndAction(4112u);
                        }
                        endAction();
                    }
                }
            }
        } else {
            if (this->cAction::mRno0 == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpHuman->setDDOMotion(MOT_BASE, 1149u, true, 0u, 5.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            requestShlSe();
            if (mpHuman->isMaster()) {
                if (mpModel->getInputPtr()->mMoveInfo.type != 0) {
                    setEndAction(4113u);
                } else {
                    setEndAction(4112u);
                }
                endAction();
            }
        }
    }
}

void cJob09Custom06::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 12;
    info.mShotIndex = 0;
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        f32 extend_time = mpHuman->getJobAdjustParam(30);
        u32 add_lv = 0;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            add_lv = mSkillLv - 2;
        } else if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
            add_lv = mSkillLv - 1;
        }
        pShl->addExtendDieTime(extend_time * add_lv);
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_06_LAND);
        mShlUniqId = pShl->getUnitParam();
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

void cJob09Custom06::requestShlSe() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    MtTypedArray<uShlBase> shl_array;
    mpHuman->mpJob09->getJob09ShlArray(cpJob09::J09ST_CS_06_LAND, &shl_array);
    if (shl_array.length() == 0) {
        return;
    }
    for (u32 i = 0; i < shl_array.length(); i++) {
        uShlBase* pShl = shl_array.at(i);
        if (pShl == nullptr) {
            continue;
        }
        if (pShl->getUnitParam() != mShlUniqId) {
            continue;
        }
        if (!pShl->isKindOf(uShlAlchemyObj::DTI)) {
            continue;
        }
        uShlAlchemyObj* pAlchemuObj = static_cast<uShlAlchemyObj*>(pShl);
        pAlchemuObj->requestActiveSe(mpHuman);
    }
}

void cJob09Custom06::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    if (mpHuman->isMaster()) {
        return;
    }
    if (mSlaveCreatedShl) {
        return;
    }
    if ((mpActMgr->mRequestActNo & 0xFFFFFFFEu) != 4112) {
        return;
    }
    createShl();
}

MtObject* cJob09Custom06Jump::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06Jump;
}

void cJob09Custom06Jump::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM06;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS06_JUMP, true, 1, 10.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FALL);
    mRno0 = 0;
    mRno1 = 0;
    bool lever = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            lever = pActParam->getParam0() == 1;
        }
    }
    if (lever) {
        f32 speed = mpHuman->getJobAdjustParam(22);
        f32 range = mpHuman->getJobAdjustParam(23);
        f32 angle = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
        f32 angle_now = mpHuman->getAngle().y;
        f32 delta_ang = nDDOMath::getRadianDifference(angle, angle_now);
        f32 ab_delta_ang = fabsf(delta_ang);
        if (ab_delta_ang > range * 0.0174532942f) {
            delta_ang = range * 0.0174532942f * (delta_ang * (1.0f / ab_delta_ang));
        }
        angle = angle_now + delta_ang;
        mpHuman->mpRotateCtrl->setFinalAngleY(angle, speed * 0.0174532942f);
    }
    mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 16, false);
    cJumpParam* pJumpParam = mpHuman->getJumpParam();
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = pJumpParam->mSpeedZ;
}

void cJob09Custom06Jump::move() {
    mpModel->mObjStatus |= 2;
    cHumanCustomBase::move();
    mpHuman->onLandActJudge();
    mJumpParamCtrl.updateParam(mpHuman);
    cJumpParam* pJumpParam = mpHuman->getJumpParam();
    MtVector3 v = mpHuman->mQuat.getDirection() * pJumpParam->mSpeedZ;
    mpHuman->mVelocity.x = v.x;
    mpHuman->mVelocity.z = v.z;
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom06Jump::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom06AirPre::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06AirPre;
}

void cJob09Custom06AirPre::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4111u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t3 = mpHuman;
    float t4 = 10.0f;
    float t5 = 1.0f;
    t3->setDDOMotion(MOT_BASE, 1151u, true, 1u, t4, 0.0f, t5);
    uHuman* t7 = mpHuman;
    mJumpParamCtrl.initializeY(t7, 1u, 17u);
    uHuman* t9 = mpHuman;
    cpSequenceCtrl* t10 = t9->getSequenceCtrlPtr();
    t10->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    uHuman* t12 = mpHuman;
    cpJob09* t13 = t12->mpJob09;
    t13->addAirCS06();
    t12->countupJob09FrightBoardAir();
    setLandAction(0xFFFFFFFFu);
}

void cJob09Custom06AirPre::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno1 == 0) {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count != 0) {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 18u);
            this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            f32 t0 = mpHuman->getMotionFrame(0u);
            if (t0 >= mpHuman->getJobAdjustParam(28u)) {
                mpHuman->getActionRequestPtr()->mEndAction = 4115;
                endActionNoSend();
            }
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        } else {
            f32 t0 = mpHuman->getMotionFrame(0u);
            if (t0 >= mpHuman->getJobAdjustParam(28u)) {
                mpHuman->getActionRequestPtr()->mEndAction = 4115;
                endActionNoSend();
            }
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
    } else {
        f32 t0 = mpHuman->getMotionFrame(0u);
        if (t0 >= mpHuman->getJobAdjustParam(28u)) {
            mpHuman->getActionRequestPtr()->mEndAction = 4115;
            endActionNoSend();
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cJob09Custom06AirPre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom06Air::MyDTI::newInstance() const {
    return new (16u) cJob09Custom06Air;
}

void cJob09Custom06Air::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4111u);
    setCstmResource(mCustomSkillID);
    if (mpHuman->getMotionNo(0u) != 1151) {
        f32 start_frame = mpHuman->getJobAdjustParam(28u);
        mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 1u, 0.0f, start_frame, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        setLandAction(0xFFFFFFFFu);
        setEndAction(25u);
    } else {
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        setLandAction(0xFFFFFFFFu);
        setEndAction(25u);
    }
    mShlUniqId = 0;
}

void cJob09Custom06Air::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 == 1) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 1) {
            mJumpParamCtrl.initialize(mpHuman, 1u, 19u, false);
            requestShlSe();
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                createShl();
                const f32 t0 = MtVector3::Zero.x;
                mpHuman->mAcceleration.x = t0;
                const f32 t1 = MtVector3::Zero.y;
                mpHuman->mAcceleration.y = t1;
                const f32 t2 = MtVector3::Zero.z;
                mpHuman->mAcceleration.z = t2;
                mpHuman->mAcceleration.pad_ = 0.0f;
                mpHuman->mVelocity.x = t0;
                mpHuman->mVelocity.y = t1;
                mpHuman->mVelocity.z = t2;
                mpHuman->mVelocity.pad_ = 0.0f;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            setLandAction(14u);
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
    }
}

void cJob09Custom06Air::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 12;
    info.mShotIndex = 1;
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->getFinalQuat().getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr) {
        f32 extend_time = mpHuman->getJobAdjustParam(30);
        u32 add_lv = 0;
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            add_lv = mSkillLv - 2;
        } else if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
            add_lv = mSkillLv - 1;
        }
        pShl->addExtendDieTime(extend_time * add_lv);
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_06_AIR);
        mShlUniqId = pShl->getUnitParam();
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

void cJob09Custom06Air::requestShlSe() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    MtTypedArray<uShlBase> shl_array;
    mpHuman->mpJob09->getJob09ShlArray(cpJob09::J09ST_CS_06_AIR, &shl_array);
    if (shl_array.length() == 0) {
        return;
    }
    for (u32 i = 0; i < shl_array.length(); i++) {
        uShlBase* pShl = shl_array.at(i);
        if (pShl == nullptr) {
            continue;
        }
        if (pShl->getUnitParam() != mShlUniqId) {
            continue;
        }
        if (!pShl->isKindOf(uShlAlchemyObj::DTI)) {
            continue;
        }
        uShlAlchemyObj* pAlchemuObj = static_cast<uShlAlchemyObj*>(pShl);
        pAlchemuObj->requestActiveSe(mpHuman);
    }
}

void cJob09Custom06Air::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom07::MyDTI::newInstance() const {
    return new (16u) cJob09Custom07;
}

void cJob09Custom07::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1120u, true, 0u, 5.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob09Custom07::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    this->cHumanCustomBase::move();
    if (this->cAction::mRno0 != 2) {
        if (this->cAction::mRno0 == 1) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
                createShl();
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            if (this->cAction::mRno0 == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpHuman->setDDOMotion(MOT_BASE, 1154u, true, 0u, 5.0f, 0.0f, 1.0f);
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

void cJob09Custom07::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 13;
    nHuman::HM_SKILL_LV lv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_07);
    info.mShotIndex = 0;
    if (lv >= nHuman::HM_SKILL_LV_06) {
        info.mShotIndex = 1;
    }
    MtVector3 pos(0.0f, 100.0f, 200.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr && mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_07);
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

void cJob09Custom07::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom08::MyDTI::newInstance() const {
    return new (16u) cJob09Custom08;
}

void cJob09Custom08::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM08;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mFlgAir = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgAir = (pActParam->getParam0() == 1);
        }
    }
    setCstmResource(mCustomSkillID);
    if (mFlgAir) {
        mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS08_AIR_START, true, 0, 10.0f, 0.0f, 1.0f);
        setLandAction(0x1017);
        mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 0x15);
    } else {
        if (mpHuman->getMotionNo(MOT_BASE) == 0x489) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS08_AIR_TO_LAND, true, 0, 10.0f, 15.0f, 1.0f);
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 0xe;
            f32 low = mpHuman->getJobAdjustParam(0x1a);
            f32 middle = mpHuman->getJobAdjustParam(0x1b);
            u8 height_level = mpHuman->mpAltitudeFallCtrl->getLastHeigthLevel(-low, -middle);
            switch (height_level) {
            case cpAltitudeFallCtrl::HEIGHT_LEVEL_1:
                info.mShotIndex = 1;
                break;
            case cpAltitudeFallCtrl::HEIGHT_LEVEL_2:
                info.mShotIndex = 2;
                break;
            default:
                info.mShotIndex = 3;
                break;
            }
            info.mPos = mpHuman->getWorldPos();
            info.mDirection = mpHuman->mQuat.getDirection();
            info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        } else {
            mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS08_START, true, 0, 10.0f, 0.0f, 1.0f);
        }
        mpHuman->mVelocity.x = 0.0f;
        mpHuman->mVelocity.z = 0.0f;
        mpHuman->mAcceleration = MtVector3::Zero;
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, nHuman::SEQ_SEQ_CNT0);
}

void cJob09Custom08::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    this->cHumanCustomBase::move();
    if (!mFlgAir) {
        return;
    }
    mpHuman->mIsFallSpeedLimitEnable = false;
    if (this->cAction::mRno0 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            mJumpParamCtrl.initializeG(mpHuman, 1u, 22u);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom08::final() {
    if ((mpHuman->getActMgrPtr()->mRequestActNo - 4117u) > 2u) {
        mpHuman->mpJob09->endGoldBody();
    }
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom08Finish::MyDTI::newInstance() const {
    return new (16u) cJob09Custom08Finish;
}

void cJob09Custom08Finish::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM08;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mFlgAir = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mFlgAir = pActParam->getParam0() == 1;
        }
    }
    if (mFlgAir) {
        mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS08_AIR_END, true, 0, 10.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 23);
    } else {
        mpHuman->setDDOMotion(nHuman::MOT_JOB09_CS08_END, true, 0, 10.0f, 0.0f, 1.0f);
    }
}

void cJob09Custom08Finish::move() {
    if (mFlgAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    }
    this->cHumanCustomBase::move();
    if (mFlgAir) {
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom08Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom09Base<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09Base<cHumanCustomBase>;
}

MtObject* cJob09Custom09Base<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09Base<cJob09AttackLClimbBase>;
}

MtObject* cJob09Custom09FinishBase<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09FinishBase<cHumanCustomBase>;
}

MtObject* cJob09Custom09FinishBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09FinishBase<cJob09AttackLClimbBase>;
}

MtObject* cJob09Custom09ReleaseBase<cHumanCustomBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09ReleaseBase<cHumanCustomBase>;
}

MtObject* cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::MyDTI::newInstance() const {
    return new (16u) ::cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>;
}

MtObject* cJob09Custom10LandStart::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10LandStart;
}

void cJob09Custom10LandStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1169u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
}

void cJob09Custom10LandStart::move() {
    this->cHumanCustomBase::move();
    if (this->cAction::mRno != 0) {
        if (this->cAction::mRno != 1) {
            if (this->cAction::mRno == 2) {
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
                if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        setEndAction(4133u);
                        endActionNoSend();
                    }
                } else {
                    setEndAction(4133u);
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, 0.0f, 0.0f, 1.0f);
                f32 invincibleTime = mpHuman->getJobAdjustParam(62u);
                nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
                this->cAction::mRno = 2;
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
                if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        setEndAction(4133u);
                        endActionNoSend();
                    }
                } else {
                    setEndAction(4133u);
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 1170u, true, 1u, 0.0f, 0.0f, 1.0f);
            mJumpParamCtrl.initialize(mpHuman, 1u, 24u, true);
            setLandAction(0xFFFFFFFFu);
            this->cAction::mRno = 1;
            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, 0.0f, 0.0f, 1.0f);
                f32 invincibleTime = mpHuman->getJobAdjustParam(62u);
                nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
                this->cAction::mRno = 2;
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000000ul;
                if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        setEndAction(4133u);
                        endActionNoSend();
                    }
                } else {
                    setEndAction(4133u);
                    endActionNoSend();
                }
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
        }
    }
}

void cJob09Custom10LandStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom10AirStart::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10AirStart;
}

void cJob09Custom10AirStart::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, -1.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeY(mpHuman, 1u, 25u);
    setLandAction(0xFFFFFFFFu);
    f32 t0 = mpHuman->getJobAdjustParam(62u);
    nHumanActUtility::setInvincibleTime(*mpHuman, t0, true);
    this->cAction::mRno = 0;
}

void cJob09Custom10AirStart::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    uHuman* t0 = mpHuman;
    t0->mObjStatus = t0->mObjStatus | 0x40000000ul;
    if (this->cAction::mRno == 0) {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        if ((t0->getSequenceCtrlPtr()->getSequenceTrg(1u, MOT_BASE) & 0x10000u) == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                setEndAction(4134u);
                endActionNoSend();
            }
        } else {
            setEndAction(4134u);
            endActionNoSend();
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob09Custom10AirStart::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom10ComAction::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10ComAction;
}

void cJob09Custom10ComAction::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    if (mpHuman->getMotionNo(0u) != 1171) {
        mpHuman->setDDOMotion(MOT_BASE, 1171u, true, 1u, -1.0f, 0.0f, 1.0f);
    }
    mIsAirAction = false;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            mIsAirAction = pActParam->mParam0 == 1;
        }
        setLandAction(0xFFFFFFFFu);
    } else {
        setLandAction(0xFFFFFFFFu);
    }
    mpHuman->mpJob09->mCountCS10 = mpHuman->mpJob09->mCountCS10 + 1u;
    this->cAction::mRno = 0;
}

void cJob09Custom10ComAction::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 2;
    mpHuman->mObjStatus |= 0x40000000;
    bool update_jump_param = false;
    switch (mRno) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceTrg(nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE) & (1 << nHuman::SEQ_SEQ_CNT1)) {
            createShl();
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, nHuman::JPRM_JOB09_FRIGHT_BOARD_LAND3, false);
            setLandAction(nHuman::ACT_JOB09_CUSTOM10_COM_LAND);
            mRno = 2;
        }
        update_jump_param = true;
        break;
    case 2:
        update_jump_param = true;
        break;
    }
    if (update_jump_param) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cJob09Custom10ComAction::createShl() {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 16;
    nHuman::HM_SKILL_LV lv = mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_10);
    info.mShotIndex = 0;
    if (lv >= nHuman::HM_SKILL_LV_06) {
        info.mShotIndex = 1;
    }
    MtVector3 pos(0.0f, 80.0f, 80.0f);
    MtMatrix mat;
    mat.setRotateY(mpHuman->getAngle().y);
    pos = pos.transformCoord(mat);
    info.mPos = pos + mpHuman->getWorldPos();
    info.mDirection = mpHuman->mQuat.getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    uShlBase* pShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (pShl != nullptr && mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->addShl(pShl, cpJob09::J09ST_CS_10);
        mpHuman->mpJob09->flgOnCurrentCreateCSShl();
    }
}

void cJob09Custom10ComAction::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob09Custom10ComLand::MyDTI::newInstance() const {
    return new (16u) cJob09Custom10ComLand;
}

void cJob09Custom10ComLand::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t3 = mpHuman;
    t3->mVelocity = MtVector3::Zero;
    const f32 t7 = MtVector3::Zero.x;
    t3->mAcceleration.x = t7;
    const f32 t8 = MtVector3::Zero.y;
    t3->mAcceleration.y = t8;
    const f32 t9 = MtVector3::Zero.z;
    t3->mAcceleration.z = t9;
    t3->mAcceleration.pad_ = 0.0f;
    float t10 = -1.0f;
    float t11 = 1.0f;
    t3->setDDOMotion(MOT_BASE, 1173u, true, 0u, t10, 0.0f, t11);
}

void cJob09Custom10ComLand::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob09Custom10ComLand::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

const MtDTI& cJob09AttackS::getDTI() const {
    return cJob09AttackS::DTI;
}

const MtDTI& cJob09ReleaseAlchemyPre::getDTI() const {
    return cJob09ReleaseAlchemyPre::DTI;
}

const MtDTI& cJob09ReleaseAlchemy::getDTI() const {
    return cJob09ReleaseAlchemy::DTI;
}

const MtDTI& cJob09SecondJump::getDTI() const {
    return cJob09SecondJump::DTI;
}

const MtDTI& cJob09Custom01Attack::getDTI() const {
    return cJob09Custom01Attack::DTI;
}

const MtDTI& cJob09Custom02Finish::getDTI() const {
    return cJob09Custom02Finish::DTI;
}

const MtDTI& cJob09Custom06::getDTI() const {
    return cJob09Custom06::DTI;
}

const MtDTI& cJob09Custom06Air::getDTI() const {
    return cJob09Custom06Air::DTI;
}

const MtDTI& cJob09Custom08::getDTI() const {
    return cJob09Custom08::DTI;
}

const MtDTI& cJob09Custom08Finish::getDTI() const {
    return cJob09Custom08Finish::DTI;
}

const MtDTI& cJob09Custom10ComAction::getDTI() const {
    return cJob09Custom10ComAction::DTI;
}

const MtDTI& cJob09DelayAttack::getDTI() const {
    return cJob09DelayAttack::DTI;
}

const MtDTI& cJob09AvoidAlchemy::getDTI() const {
    return cJob09AvoidAlchemy::DTI;
}

const MtDTI& cJob09AttackLClimbBase::getDTI() const {
    return cJob09AttackLClimbBase::DTI;
}

const MtDTI& cJob09AirAttackS::getDTI() const {
    return cJob09AirAttackS::DTI;
}

const MtDTI& cJob09Custom01::getDTI() const {
    return cJob09Custom01::DTI;
}

const MtDTI& cJob09Custom02::getDTI() const {
    return cJob09Custom02::DTI;
}

const MtDTI& cJob09Custom02AirStart::getDTI() const {
    return cJob09Custom02AirStart::DTI;
}

const MtDTI& cJob09Custom03::getDTI() const {
    return cJob09Custom03::DTI;
}

const MtDTI& cJob09Custom03Attack::getDTI() const {
    return cJob09Custom03Attack::DTI;
}

const MtDTI& cJob09Custom03Stop::getDTI() const {
    return cJob09Custom03Stop::DTI;
}

const MtDTI& cJob09Custom04::getDTI() const {
    return cJob09Custom04::DTI;
}

const MtDTI& cJob09Custom05::getDTI() const {
    return cJob09Custom05::DTI;
}

const MtDTI& cJob09Custom05Finish::getDTI() const {
    return cJob09Custom05Finish::DTI;
}

const MtDTI& cJob09Custom06Jump::getDTI() const {
    return cJob09Custom06Jump::DTI;
}

const MtDTI& cJob09Custom06AirPre::getDTI() const {
    return cJob09Custom06AirPre::DTI;
}

const MtDTI& cJob09Custom07::getDTI() const {
    return cJob09Custom07::DTI;
}

const MtDTI& cJob09Custom10LandStart::getDTI() const {
    return cJob09Custom10LandStart::DTI;
}

const MtDTI& cJob09Custom10AirStart::getDTI() const {
    return cJob09Custom10AirStart::DTI;
}

const MtDTI& cJob09Custom10ComLand::getDTI() const {
    return cJob09Custom10ComLand::DTI;
}

const MtDTI& cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->mpJob09->entryExplosionShlCS09();
    }
}

void cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::init() {
    cJob09AttackLClimbBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    u32 motNo = nHuman::MOT_JOB09_CS09_FINISH;
    u32 state_param = 0;
    f32 start_frame = 0.0f;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            state_param = pActParam->getParam2();
            start_frame = pActParam->getFParam0();
        }
    }
    switch (state_param) {
    case 0:
        mActionState = cpJob09::STAT_LAND;
        break;
    case 1:
        mActionState = cpJob09::STAT_CLIMB;
        break;
    }
    if (mpHuman->getMotionNo(MOT_BASE) != motNo) {
        mpHuman->setDDOMotion(motNo, true, 0, -1.0f, start_frame, 1.0f);
    }
    cContextInterface& con = mpHuman->getContextInterface();
    if (mpHuman->mpJob09 != nullptr) {
        if (!mpHuman->isMaster()) {
            u32 medal_id = con.getActFreeWork();
            mpHuman->mpJob09->setMedalItemId(medal_id);
        }
    }
}

void cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::move() {
    cJob09AttackLClimbBase::move();
    if (mActionState == cpJob09::STAT_LAND) {
        mpModel->mObjStatus |= 1;
    } else if (mActionState == cpJob09::STAT_CLIMB) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x2000;
    if (mActionState == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman != nullptr) {
        this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
        ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    } else {
        ::nHumanActUtility::resetCstmResource(static_cast<uHuman*>(nullptr));
    }
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(false, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
}

const MtDTI& cJob09Custom09ReleaseBase<cHumanCustomBase>::getDTI() const {
    return cJob09Custom09ReleaseBase<cHumanCustomBase>::DTI;
}

void cJob09Custom09ReleaseBase<cHumanCustomBase>::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->mpJob09->entryExplosionShlCS09();
    }
}

void cJob09Custom09ReleaseBase<cHumanCustomBase>::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    u32 motNo = nHuman::MOT_JOB09_CS09_FINISH;
    u32 state_param = 0;
    f32 start_frame = 0.0f;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            state_param = pActParam->getParam2();
            start_frame = pActParam->getFParam0();
        }
    }
    switch (state_param) {
    case 0:
        mActionState = cpJob09::STAT_LAND;
        break;
    case 1:
        mActionState = cpJob09::STAT_CLIMB;
        break;
    }
    if (mpHuman->getMotionNo(MOT_BASE) != motNo) {
        mpHuman->setDDOMotion(motNo, true, 0, -1.0f, start_frame, 1.0f);
    }
    cContextInterface& con = mpHuman->getContextInterface();
    if (mpHuman->mpJob09 != nullptr) {
        if (!mpHuman->isMaster()) {
            u32 medal_id = con.getActFreeWork();
            mpHuman->mpJob09->setMedalItemId(medal_id);
        }
    }
}

void cJob09Custom09ReleaseBase<cHumanCustomBase>::move() {
    cHumanCustomBase::move();
    if (mActionState == cpJob09::STAT_LAND) {
        mpModel->mObjStatus |= 1;
    } else if (mActionState == cpJob09::STAT_CLIMB) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x2000;
    if (mActionState == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09Custom09ReleaseBase<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(false, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
}

const MtDTI& cJob09Custom09FinishBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09Custom09FinishBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09Custom09FinishBase<cJob09AttackLClimbBase>::init() {
    cJob09AttackLClimbBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    u32 motNo = nHuman::MOT_JOB09_CS09_FINISH;
    u32 state_param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            mFlgAlchemyRelease = pActParam->getParam1() == 1;
            state_param = pActParam->getParam2();
        }
    }
    switch (state_param) {
    case 0:
        mActionState = cpJob09::STAT_LAND;
        break;
    case 1:
        mActionState = cpJob09::STAT_CLIMB;
        break;
    }
    if (mActionState == cpJob09::STAT_LAND && mpHuman->isMaster()) {
        uDDOModel* pTarget = mpHuman->mpJob09->getBurstShl();
        if (pTarget != nullptr) {
            f32 angle = nDDOMath::getAngleFromVector(pTarget->getWorldPos() - mpHuman->getWorldPos());
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.5f);
        }
    }
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRno1 = 0;
}

void cJob09Custom09FinishBase<cJob09AttackLClimbBase>::move() {
    cJob09AttackLClimbBase::move();
    if (mActionState == cpJob09::STAT_LAND) {
        mpModel->mObjStatus |= 1;
    } else if (mActionState == cpJob09::STAT_CLIMB) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x2000;
    if (mActionState == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
        u32 end_action = 0;
        switch (mActionState) {
        case cpJob09::STAT_LAND:
            end_action = nHuman::ACT_JOB09_CUSTOM09_RELEASE;
            break;
        case cpJob09::STAT_CLIMB:
            end_action = nHuman::ACT_JOB09_CUSTOM09_CLIMB_RELEASE;
            break;
        }
        if (end_action != 0) {
            setEndAction(end_action);
            endAction();
        }
    }
    f32 frame = mpHuman->getMotionFrame(MOT_BASE);
    switch (mRno1) {
    case 0:
        if (frame < 10.0f) {
            break;
        }
        mpHuman->mpJob09->requestStickInEffectSe(101);
        mRno1++;
        break;
    case 1:
        if (frame < 30.0f) {
            break;
        }
        mpHuman->mpJob09->requestStickInEffectSe(102);
        mRno1++;
        break;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09Custom09FinishBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman != nullptr) {
        this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
        ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    } else {
        ::nHumanActUtility::resetCstmResource(static_cast<uHuman*>(nullptr));
    }
    if (!this->mFlgAlchemyRelease) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() == 4126) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() != 4130) {
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
    }
}

const MtDTI& cJob09Custom09FinishBase<cHumanCustomBase>::getDTI() const {
    return cJob09Custom09FinishBase<cHumanCustomBase>::DTI;
}

void cJob09Custom09FinishBase<cHumanCustomBase>::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    u32 motNo = nHuman::MOT_JOB09_CS09_FINISH;
    u32 state_param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            mFlgAlchemyRelease = pActParam->getParam1() == 1;
            state_param = pActParam->getParam2();
        }
    }
    switch (state_param) {
    case 0:
        mActionState = cpJob09::STAT_LAND;
        break;
    case 1:
        mActionState = cpJob09::STAT_CLIMB;
        break;
    }
    if (mActionState == cpJob09::STAT_LAND && mpHuman->isMaster()) {
        uDDOModel* pTarget = mpHuman->mpJob09->getBurstShl();
        if (pTarget != nullptr) {
            f32 angle = nDDOMath::getAngleFromVector(pTarget->getWorldPos() - mpHuman->getWorldPos());
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.5f);
        }
    }
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mRno1 = 0;
}

void cJob09Custom09FinishBase<cHumanCustomBase>::move() {
    cHumanCustomBase::move();
    if (mActionState == cpJob09::STAT_LAND) {
        mpModel->mObjStatus |= 1;
    } else if (mActionState == cpJob09::STAT_CLIMB) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x2000;
    if (mActionState == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
        u32 end_action = 0;
        switch (mActionState) {
        case cpJob09::STAT_LAND:
            end_action = nHuman::ACT_JOB09_CUSTOM09_RELEASE;
            break;
        case cpJob09::STAT_CLIMB:
            end_action = nHuman::ACT_JOB09_CUSTOM09_CLIMB_RELEASE;
            break;
        }
        if (end_action != 0) {
            setEndAction(end_action);
            endAction();
        }
    }
    f32 frame = mpHuman->getMotionFrame(MOT_BASE);
    switch (mRno1) {
    case 0:
        if (frame < 10.0f) {
            break;
        }
        mpHuman->mpJob09->requestStickInEffectSe(101);
        mRno1++;
        break;
    case 1:
        if (frame < 30.0f) {
            break;
        }
        mpHuman->mpJob09->requestStickInEffectSe(102);
        mRno1++;
        break;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09Custom09FinishBase<cHumanCustomBase>::final() {
    this->::cHumanActBase::final();
    ::nHumanActUtility::resetCstmResource(this->::cHumanActBase::mpHuman);
    if (!this->mFlgAlchemyRelease) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() == 4126) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getRequestActionNo() != 4130) {
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::finishStickInEffect(true, this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2));
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::clearBurstShl();
    }
}

const MtDTI& cJob09Custom09Base<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09Custom09Base<cJob09AttackLClimbBase>::DTI;
}

void cJob09Custom09Base<cJob09AttackLClimbBase>::init() {
    cJob09AttackLClimbBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    u32 motNo = nHuman::MOT_JOB09_CS09_START_LOOP;
    u32 state_param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            mLandContinue = pActParam->getParam1() != 0;
            state_param = pActParam->getParam2();
        }
    }
    switch (state_param) {
    case 0:
        mActionState = cpJob09::STAT_LAND;
        break;
    case 1:
        mActionState = cpJob09::STAT_CLIMB;
        break;
    }
    if (mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->resetBurstInfo();
        mpHuman->mpJob09->clearBurstShl();
    }
    bool setMotion = true;
    if (mActionState == cpJob09::STAT_LAND && mLandContinue && mpHuman->getMotionNo(MOT_BASE) == motNo) {
        setMotion = false;
    }
    if (setMotion) {
        mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mRno0 = 0;
}

void cJob09Custom09Base<cJob09AttackLClimbBase>::move() {
    cJob09AttackLClimbBase::move();
    if (mActionState == cpJob09::STAT_LAND) {
        mpModel->mObjStatus |= 1;
    } else if (mActionState == cpJob09::STAT_CLIMB) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x2000;
    if (mActionState == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            mpHuman->mpJob09->requestStickInEffect(mActionState == cpJob09::STAT_CLIMB);
            mRno0++;
        }
        break;
    }
    if (mActionState == cpJob09::STAT_LAND) {
        if (!mLandContinue) {
            if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE) & (1 << nHuman::SEQ_SEQ_CNT1)) != 0) {
                setEndAction(nHuman::ACT_JOB09_CUSTOM09_ATK);
                endAction();
            }
        }
    }
    progEnd();
}

void cJob09Custom09Base<cJob09AttackLClimbBase>::final() {
    cJob09AttackLClimbBase::final();
    nHumanActUtility::resetCstmResource(mpHuman);
    u32 act_no = mpHuman->getActMgrPtr()->getRequestActionNo();
    if (act_no != nHuman::ACT_JOB09_CUSTOM09_ATK && act_no != nHuman::ACT_JOB09_CUSTOM09_FINISH && act_no != nHuman::ACT_JOB09_CUSTOM09_CLIMB_FINISH) {
        mpHuman->mpJob09->finishStickInEffect(true, mActionState == cpJob09::STAT_CLIMB);
        mpHuman->mpJob09->clearBurstShl();
    }
}

void cJob09Custom09Base<cJob09AttackLClimbBase>::progEnd() {
    if (!this->::cHumanActBase::mpHuman->::uDDOModel::isMaster()) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (!this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
        if (this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::getSequenceCount(0) != 0) {
            bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
            } else {
                if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                    this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
                } else {
                    this->::cAction::setEndAction(4125u);
                }
            }
            this->::cAction::endAction();
        }
    } else {
        bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
        if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
            this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
        } else {
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
            } else {
                this->::cAction::setEndAction(4125u);
            }
        }
        this->::cAction::endAction();
    }
}

const MtDTI& cJob09Custom09Base<cHumanCustomBase>::getDTI() const {
    return cJob09Custom09Base<cHumanCustomBase>::DTI;
}

void cJob09Custom09Base<cHumanCustomBase>::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB09_CUSTOM09;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    nHumanActUtility::setCstmResource(mCustomSkillID, mpHuman);
    u32 motNo = nHuman::MOT_JOB09_CS09_START_LOOP;
    u32 state_param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            mLandContinue = pActParam->getParam1() != 0;
            state_param = pActParam->getParam2();
        }
    }
    switch (state_param) {
    case 0:
        mActionState = cpJob09::STAT_LAND;
        break;
    case 1:
        mActionState = cpJob09::STAT_CLIMB;
        break;
    }
    if (mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->resetBurstInfo();
        mpHuman->mpJob09->clearBurstShl();
    }
    bool setMotion = true;
    if (mActionState == cpJob09::STAT_LAND && mLandContinue && mpHuman->getMotionNo(MOT_BASE) == motNo) {
        setMotion = false;
    }
    if (setMotion) {
        mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mRno0 = 0;
}

void cJob09Custom09Base<cHumanCustomBase>::move() {
    cHumanCustomBase::move();
    if (mActionState == cpJob09::STAT_LAND) {
        mpModel->mObjStatus |= 1;
    } else if (mActionState == cpJob09::STAT_CLIMB) {
        mpModel->mObjStatus |= 0x20;
    }
    mpModel->mObjStatus |= 0x2000;
    if (mActionState == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 0) {
            mpHuman->mpJob09->requestStickInEffect(mActionState == cpJob09::STAT_CLIMB);
            mRno0++;
        }
        break;
    }
    if (mActionState == cpJob09::STAT_LAND) {
        if (!mLandContinue) {
            if ((mpHuman->getSequenceCtrlPtr()->getSequenceTrg(nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE) & (1 << nHuman::SEQ_SEQ_CNT1)) != 0) {
                setEndAction(nHuman::ACT_JOB09_CUSTOM09_ATK);
                endAction();
            }
        }
    }
    progEnd();
}

void cJob09Custom09Base<cHumanCustomBase>::final() {
    cHumanActBase::final();
    nHumanActUtility::resetCstmResource(mpHuman);
    u32 act_no = mpHuman->getActMgrPtr()->getRequestActionNo();
    if (act_no != nHuman::ACT_JOB09_CUSTOM09_ATK && act_no != nHuman::ACT_JOB09_CUSTOM09_FINISH && act_no != nHuman::ACT_JOB09_CUSTOM09_CLIMB_FINISH) {
        mpHuman->mpJob09->finishStickInEffect(true, mActionState == cpJob09::STAT_CLIMB);
        mpHuman->mpJob09->clearBurstShl();
    }
}

void cJob09Custom09Base<cHumanCustomBase>::progEnd() {
    if (!this->::cHumanActBase::mpHuman->::uDDOModel::isMaster()) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (!this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
        if (this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::getSequenceCount(0) != 0) {
            bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
            } else {
                if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                    this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
                } else {
                    this->::cAction::setEndAction(4125u);
                }
            }
            this->::cAction::endAction();
        }
    } else {
        bool t0 = this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::isExistShlBurst();
        if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
            this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4128));
        } else {
            if (this->mActionState == static_cast<cpJob09::SP_ALCHEMY_STAT>(0)) {
                this->::cAction::setEndAction(static_cast<u32>(static_cast<unsigned long>(t0) | 4124));
            } else {
                this->::cAction::setEndAction(4125u);
            }
        }
        this->::cAction::endAction();
    }
}

const MtDTI& cJob09AttackLStopBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLStopBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLStopBase<cJob09AttackLClimbBase>::init() {
    cJob09AttackLClimbBase::init();
    u32 param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
            switch (pActParam->getParam2()) {
            case 0:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            case 1:
                mSpAlchemyStat = cpJob09::STAT_AIR;
                break;
            case 2:
                mSpAlchemyStat = cpJob09::STAT_CLIMB;
                break;
            default:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            }
        }
    }
    if (mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->endSpAlchemy();
    }
    mRno3 = 0;
    mpModel->setDDOMotion(param, true, 0, -1.0f, 0.0f, 1.0f);
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        setEndAction(nHuman::ACT_FALL);
        setLandAction(nHuman::ACT_VERTICAL_LAND);
    }
}

void cJob09AttackLStopBase<cJob09AttackLClimbBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        mpModel->mObjStatus |= 2;
        break;
    case cpJob09::STAT_CLIMB:
        mpModel->mObjStatus |= 0x20;
        break;
    default:
        mpModel->mObjStatus |= 1;
        break;
    }
    cJob09AttackLClimbBase::move();
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_CLIMB:
        if (mRno3 != 0) {
            return;
        }
        break;
    case cpJob09::STAT_AIR:
        mpHuman->onLandActJudge();
        break;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLStopBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

const MtDTI& cJob09AttackLStopBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLStopBase<cHumanActBase>::DTI;
}

void cJob09AttackLStopBase<cHumanActBase>::init() {
    cHumanActBase::init();
    u32 param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
            switch (pActParam->getParam2()) {
            case 0:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            case 1:
                mSpAlchemyStat = cpJob09::STAT_AIR;
                break;
            case 2:
                mSpAlchemyStat = cpJob09::STAT_CLIMB;
                break;
            default:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            }
        }
    }
    if (mpHuman->mpJob09 != nullptr) {
        mpHuman->mpJob09->endSpAlchemy();
    }
    mRno3 = 0;
    mpModel->setDDOMotion(param, true, 0, -1.0f, 0.0f, 1.0f);
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        setEndAction(nHuman::ACT_FALL);
        setLandAction(nHuman::ACT_VERTICAL_LAND);
    }
}

void cJob09AttackLStopBase<cHumanActBase>::move() {
    if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
        this->::cAction::mpModel->mObjStatus = this->::cAction::mpModel->mObjStatus | 32ul;
    } else {
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->::cAction::mpModel->mObjStatus = this->::cAction::mpModel->mObjStatus | 2ul;
        } else {
            this->::cAction::mpModel->mObjStatus = this->::cAction::mpModel->mObjStatus | 1ul;
        }
    }
    this->::cHumanActBase::move();
    if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman) + 13681) = 1;
        if (this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
            this->::cAction::endActionNoSend();
        }
    } else {
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(2)) {
            if (this->::cAction::mRno3 == 0) {
                if (this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
                    this->::cAction::endActionNoSend();
                }
            }
        } else {
            if (this->::cAction::isActionMotionEnd(static_cast<MOT_TYPE>(0))) {
                this->::cAction::endActionNoSend();
            }
        }
    }
}

void cJob09AttackLStopBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

const MtDTI& cJob09AttackLFinishBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLFinishBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLFinishBase<cJob09AttackLClimbBase>::init() {
    cJob09AttackLClimbBase::init();
    if (mpHuman == nullptr || mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            switch (pActParam->getParam2()) {
            case 0:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            case 1:
                mSpAlchemyStat = cpJob09::STAT_AIR;
                break;
            case 2:
                mSpAlchemyStat = cpJob09::STAT_CLIMB;
                break;
            default:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            }
        }
    }
    u32 now_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
    if (now_lv > 9) {
        now_lv = 9;
    }
    u32 mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH;
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        if (now_lv == 9) {
            mot = nHuman::MOT_JOB09_AIR_SP_ALCHEMY_FINISH_3;
        } else if (now_lv > 5) {
            mot = nHuman::MOT_JOB09_AIR_SP_ALCHEMY_FINISH_2;
        } else {
            mot = nHuman::MOT_JOB09_AIR_SP_ALCHEMY_FINISH;
        }
        break;
    case cpJob09::STAT_CLIMB:
        if (now_lv == 9) {
            mot = nHuman::MOT_JOB09_CLIMB_SP_ALCHEMY_FINISH_3;
        } else if (now_lv > 5) {
            mot = nHuman::MOT_JOB09_CLIMB_SP_ALCHEMY_FINISH_2;
        } else {
            mot = nHuman::MOT_JOB09_CLIMB_SP_ALCHEMY_FINISH;
        }
        break;
    default:
        if (now_lv == 9) {
            mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH_3;
        } else if (now_lv > 5) {
            mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH_2;
        } else {
            mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH;
        }
        break;
    }
    mpModel->setDDOMotion(mot, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->isMaster()) {
        u32 lv = mpHuman->mpJob09->getSpAlchemyJustCount();
        mpHuman->getContextInterface().setActFreeWork(lv);
    } else {
        u32 lv = mpHuman->getContextInterface().getActFreeWork();
        mpHuman->mpJob09->setSpAlchemyJustCount(lv);
    }
    mpHuman->mpJob09->endSpAlchemy();
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        setEndAction(nHuman::ACT_FALL);
        setLandAction(-1);
    }
    mRno0 = 0;
    mRno3 = 0;
    mpHuman->mpJob09->resetEffectCtrlData();
    u32 finish_ef_no = 10;
    switch (now_lv) {
    case 6:
    case 7:
    case 8:
        finish_ef_no = 11;
        break;
    case 9:
        finish_ef_no = 12;
        break;
    }
    mpHuman->mpJob09->getSpAlchemyCorePos(mShlConstJoint, mShlOffset, mSpAlchemyStat);
    mpHuman->mpJob09->setAlchemyCoreEffectFinishData(6, finish_ef_no, 11, true);
    mpHuman->mpJob09->setAlchemyCoreEffectPosCtrlParam(mShlConstJoint, mShlOffset, false);
    mpHuman->mpJob09->setAlchemyCoreSe(-1, -1, -1, true);
}

void cJob09AttackLFinishBase<cJob09AttackLClimbBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        mpModel->mObjStatus |= 2;
        break;
    case cpJob09::STAT_CLIMB:
        mpModel->mObjStatus |= 0x20;
        break;
    default:
        mpModel->mObjStatus |= 1;
        break;
    }
    mpHuman->mObjStatus |= 0x2000;
    cJob09AttackLClimbBase::move();
    if (mSpAlchemyStat == cpJob09::STAT_CLIMB) {
        if (mRno3 != 0) {
            return;
        }
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    switch (mRno0) {
    case 0: {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (count != 0) {
            mRno0++;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 6;
            u32 now_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
            u32 add = 0;
            if (now_lv == 9) {
                add = 2;
            } else if (now_lv > 5) {
                add = 1;
            }
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                info.mShotIndex = 30 + add;
                break;
            case cpJob09::STAT_CLIMB:
                info.mShotIndex = 33 + add;
                break;
            default:
                info.mShotIndex = 27 + add;
                break;
            }
            info.mDirection = mpModel->mQuat.getDirection();
            uModel::Joint* pJoint = nullptr;
            if (mShlConstJoint != -1) {
                pJoint = mpHuman->getJointFromNo(mShlConstJoint);
            }
            if (pJoint != nullptr) {
                info.mPos = pJoint->getWorldPos();
            } else {
                info.mPos = mpHuman->getWorldPos();
            }
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
        break;
    }
    }
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        switch (mRno1) {
        case 0:
            if (!nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_JOB_GENERAL, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
                break;
            }
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 13, true);
            mRno1++;
        case 1:
            if (mpHuman->mVelocity.y >= 0.0f) {
                break;
            }
            mRno1++;
        case 2:
            mpHuman->onLandActJudge();
            break;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLFinishBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

const MtDTI& cJob09AttackLFinishBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLFinishBase<cHumanActBase>::DTI;
}

void cJob09AttackLFinishBase<cHumanActBase>::init() {
    cHumanActBase::init();
    if (mpHuman == nullptr || mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            switch (pActParam->getParam2()) {
            case 0:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            case 1:
                mSpAlchemyStat = cpJob09::STAT_AIR;
                break;
            case 2:
                mSpAlchemyStat = cpJob09::STAT_CLIMB;
                break;
            default:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            }
        }
    }
    u32 now_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
    if (now_lv > 9) {
        now_lv = 9;
    }
    u32 mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH;
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        if (now_lv == 9) {
            mot = nHuman::MOT_JOB09_AIR_SP_ALCHEMY_FINISH_3;
        } else if (now_lv > 5) {
            mot = nHuman::MOT_JOB09_AIR_SP_ALCHEMY_FINISH_2;
        } else {
            mot = nHuman::MOT_JOB09_AIR_SP_ALCHEMY_FINISH;
        }
        break;
    case cpJob09::STAT_CLIMB:
        if (now_lv == 9) {
            mot = nHuman::MOT_JOB09_CLIMB_SP_ALCHEMY_FINISH_3;
        } else if (now_lv > 5) {
            mot = nHuman::MOT_JOB09_CLIMB_SP_ALCHEMY_FINISH_2;
        } else {
            mot = nHuman::MOT_JOB09_CLIMB_SP_ALCHEMY_FINISH;
        }
        break;
    default:
        if (now_lv == 9) {
            mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH_3;
        } else if (now_lv > 5) {
            mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH_2;
        } else {
            mot = nHuman::MOT_JOB09_SP_ALCHEMY_FINISH;
        }
        break;
    }
    mpModel->setDDOMotion(mot, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->isMaster()) {
        u32 lv = mpHuman->mpJob09->getSpAlchemyJustCount();
        mpHuman->getContextInterface().setActFreeWork(lv);
    } else {
        u32 lv = mpHuman->getContextInterface().getActFreeWork();
        mpHuman->mpJob09->setSpAlchemyJustCount(lv);
    }
    mpHuman->mpJob09->endSpAlchemy();
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        setEndAction(nHuman::ACT_FALL);
        setLandAction(-1);
    }
    mRno0 = 0;
    mRno3 = 0;
    mpHuman->mpJob09->resetEffectCtrlData();
    u32 finish_ef_no = 10;
    switch (now_lv) {
    case 6:
    case 7:
    case 8:
        finish_ef_no = 11;
        break;
    case 9:
        finish_ef_no = 12;
        break;
    }
    mpHuman->mpJob09->getSpAlchemyCorePos(mShlConstJoint, mShlOffset, mSpAlchemyStat);
    mpHuman->mpJob09->setAlchemyCoreEffectFinishData(6, finish_ef_no, 11, true);
    mpHuman->mpJob09->setAlchemyCoreEffectPosCtrlParam(mShlConstJoint, mShlOffset, false);
    mpHuman->mpJob09->setAlchemyCoreSe(-1, -1, -1, true);
}

void cJob09AttackLFinishBase<cHumanActBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        mpModel->mObjStatus |= 2;
        break;
    case cpJob09::STAT_CLIMB:
        mpModel->mObjStatus |= 0x20;
        break;
    default:
        mpModel->mObjStatus |= 1;
        break;
    }
    mpHuman->mObjStatus |= 0x2000;
    cHumanActBase::move();
    if (mSpAlchemyStat == cpJob09::STAT_CLIMB) {
        if (mRno3 != 0) {
            return;
        }
    }
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    switch (mRno0) {
    case 0: {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (count != 0) {
            mRno0++;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 6;
            u32 now_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
            u32 add = 0;
            if (now_lv == 9) {
                add = 2;
            } else if (now_lv > 5) {
                add = 1;
            }
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                info.mShotIndex = 30 + add;
                break;
            case cpJob09::STAT_CLIMB:
                info.mShotIndex = 33 + add;
                break;
            default:
                info.mShotIndex = 27 + add;
                break;
            }
            info.mDirection = mpModel->mQuat.getDirection();
            uModel::Joint* pJoint = nullptr;
            if (mShlConstJoint != -1) {
                pJoint = mpHuman->getJointFromNo(mShlConstJoint);
            }
            if (pJoint != nullptr) {
                info.mPos = pJoint->getWorldPos();
            } else {
                info.mPos = mpHuman->getWorldPos();
            }
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
        break;
    }
    }
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        switch (mRno1) {
        case 0:
            if (!nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_JOB_GENERAL, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
                break;
            }
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 13, true);
            mRno1++;
        case 1:
            if (mpHuman->mVelocity.y >= 0.0f) {
                break;
            }
            mRno1++;
        case 2:
            mpHuman->onLandActJudge();
            break;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLFinishBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
}

const MtDTI& cJob09AttackLLoopBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLLoopBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLLoopBase<cJob09AttackLClimbBase>::init() {
    cHumanActEnemyClimbBase::init();
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    if (mpHuman == nullptr || mpHuman->mpJob09 == nullptr) {
        return;
    }
    u32 motNo = 0;
    u32 last_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
    u32 now_lv = last_lv + 1;
    if (now_lv < 2) {
        now_lv = 2;
    }
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            switch (pActParam->getParam2()) {
            case 0:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            case 1:
                mSpAlchemyStat = cpJob09::STAT_AIR;
                break;
            case 2:
                mSpAlchemyStat = cpJob09::STAT_CLIMB;
                break;
            default:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            }
        }
    }
    u32 index = now_lv + 1;
    if (index > 11) {
        index = 11;
    }
    f32 speed = mpHuman->getJobAdjustParam(index);
    mpModel->setDDOMotion(motNo, true, 0, 5.0f, 0.0f, speed);
    mpHuman->mpJob09->resetSpAlchemyInputStat();
    mpHuman->mpJob09->setSpAlchemyCurrentLevel(now_lv);
    cpJob09::SPAlCHEMY_INPUT_TYPE type = mSpAlchemyStat == cpJob09::STAT_CLIMB ? cpJob09::SPAlCHEMY_INPUT_TYPE_ATTACK1 : cpJob09::SPAlCHEMY_INPUT_TYPE_ATTACK2;
    mpHuman->mpJob09->startSpAlchemy(type);
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        setLandAction(-1);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mRno0 = 0;
    mRno3 = 0;
    if ((now_lv & 1) != 0) {
        mpHuman->mpJob09->finishAlchemyCoreEffec(false);
    }
    mpHuman->mpJob09->resetEffectCtrlData();
    u32 ef_no = 2;
    u32 finish_ef_no = 6;
    switch (now_lv) {
    case 1:
    case 2:
        ef_no = 0;
        finish_ef_no = 1;
        break;
    case 3:
    case 4:
        ef_no = 2;
        finish_ef_no = 6;
        break;
    case 5:
    case 6:
        ef_no = 3;
        finish_ef_no = 7;
        break;
    case 7:
    case 8:
        ef_no = 4;
        finish_ef_no = 8;
        break;
    case 9:
        ef_no = 5;
        finish_ef_no = 9;
        break;
    }
    mpHuman->mpJob09->getSpAlchemyCorePos(mShlConstJoint, mShlOffset, mSpAlchemyStat);
    mpHuman->mpJob09->setAlchemyCoreEffectData(6, ef_no, 10);
    mpHuman->mpJob09->setAlchemyCoreEffectFinishData(6, finish_ef_no, 11, false);
    mpHuman->mpJob09->setAlchemyCoreEffectPosCtrlParam(mShlConstJoint, mShlOffset, false);
    mpHuman->mpJob09->setAlchemyCoreSe(-1, 103, -1, false);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, mShlConstJoint);
    param.setPos(mShlOffset);
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    if (pEpv != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 6, 13, param, mpHuman);
    }
}

void cJob09AttackLLoopBase<cJob09AttackLClimbBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_CLIMB: {
        mpModel->mObjStatus |= 0x20;
        break;
    }
    case cpJob09::STAT_AIR: {
        mpModel->mObjStatus |= 0x2;
        break;
    }
    default: {
        mpModel->mObjStatus |= 0x1;
        break;
    }
    }
    mpHuman->mObjStatus |= 0x2000;
    cJob09AttackLClimbBase::move();
    if (!mpHuman->mpJob09) {
        return;
    }
    if (mSpAlchemyStat == cpJob09::STAT_CLIMB && mRno3) {
        return;
    }
    if (!mRno0) {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count) {
            ++mRno0;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 6;
            u32 shl_start;
            if (mSpAlchemyStat == cpJob09::STAT_AIR) {
                shl_start = 10;
            } else if (mSpAlchemyStat == cpJob09::STAT_CLIMB) {
                shl_start = 19;
            } else {
                shl_start = 1;
            }
            u32 lv_add = mpHuman->mpJob09->getSpAlchemyCurrentLevel() - 2;
            if (lv_add > 7) {
                lv_add = 7;
            }
            info.mShotIndex = shl_start + lv_add;
            info.mDirection = mpModel->getQuat().getDirection();
            uModel::Joint* pJoint = nullptr;
            if (mShlConstJoint != -1) {
                pJoint = mpHuman->getJointFromNo(mShlConstJoint);
            }
            if (pJoint) {
                info.mPos = pJoint->getWorldPos();
            } else {
                info.mPos = mpHuman->getWorldPos();
            }
            info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
    }
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        if (mpHuman->getActionRequestPtr()) {
            mpHuman->getActionRequestPtr()->reqLandActionNoSend(false);
        }
        if (mpHuman->isMaster()) {
            u32 count0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
            if (count0 == 3) {
                mpHuman->onLandActJudge();
            }
        }
        if (!mRno1 && nHumanActUtility::cheakSequence(*mpHuman, 18, 1, MOT_BASE)) {
            u32 lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
            u32 index = lv + 3;
            if (index > 12) {
                index = 12;
            }
            mJumpParamCtrl.initializeY(mpHuman, 1, index);
            ++mRno1;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mpHuman->isMaster()) {
        u32 now_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
        if (now_lv < mpHuman->mpJob09->getSpAlchemyEndLevel() && nHumanActUtility::cheakSequence(*mpHuman, 9, 1, MOT_BASE)) {
            if (mSpAlchemyStat == cpJob09::STAT_CLIMB) {
                setEndAction(0x2012);
            } else if (mSpAlchemyStat == cpJob09::STAT_AIR) {
                setEndAction(0x200e);
            } else {
                setEndAction(0x200a);
            }
            endActionNoSend();
        }
    } else if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLLoopBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

const MtDTI& cJob09AttackLLoopBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLLoopBase<cHumanActBase>::DTI;
}

void cJob09AttackLLoopBase<cHumanActBase>::init() {
    cHumanActBase::init();
    if (mpHuman == nullptr || mpHuman->mpJob09 == nullptr) {
        return;
    }
    u32 motNo = 0;
    u32 last_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
    u32 now_lv = last_lv + 1;
    if (now_lv < 2) {
        now_lv = 2;
    }
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            motNo = pActParam->getParam0();
            switch (pActParam->getParam2()) {
            case 0:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            case 1:
                mSpAlchemyStat = cpJob09::STAT_AIR;
                break;
            case 2:
                mSpAlchemyStat = cpJob09::STAT_CLIMB;
                break;
            default:
                mSpAlchemyStat = cpJob09::STAT_LAND;
                break;
            }
        }
    }
    u32 index = now_lv + 1;
    if (index > 11) {
        index = 11;
    }
    f32 speed = mpHuman->getJobAdjustParam(index);
    mpModel->setDDOMotion(motNo, true, 0, 5.0f, 0.0f, speed);
    mpHuman->mpJob09->resetSpAlchemyInputStat();
    mpHuman->mpJob09->setSpAlchemyCurrentLevel(now_lv);
    cpJob09::SPAlCHEMY_INPUT_TYPE type = mSpAlchemyStat == cpJob09::STAT_CLIMB ? cpJob09::SPAlCHEMY_INPUT_TYPE_ATTACK1 : cpJob09::SPAlCHEMY_INPUT_TYPE_ATTACK2;
    mpHuman->mpJob09->startSpAlchemy(type);
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        setLandAction(-1);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mRno0 = 0;
    mRno3 = 0;
    if ((now_lv & 1) != 0) {
        mpHuman->mpJob09->finishAlchemyCoreEffec(false);
    }
    mpHuman->mpJob09->resetEffectCtrlData();
    u32 ef_no = 2;
    u32 finish_ef_no = 6;
    switch (now_lv) {
    case 1:
    case 2:
        ef_no = 0;
        finish_ef_no = 1;
        break;
    case 3:
    case 4:
        ef_no = 2;
        finish_ef_no = 6;
        break;
    case 5:
    case 6:
        ef_no = 3;
        finish_ef_no = 7;
        break;
    case 7:
    case 8:
        ef_no = 4;
        finish_ef_no = 8;
        break;
    case 9:
        ef_no = 5;
        finish_ef_no = 9;
        break;
    }
    mpHuman->mpJob09->getSpAlchemyCorePos(mShlConstJoint, mShlOffset, mSpAlchemyStat);
    mpHuman->mpJob09->setAlchemyCoreEffectData(6, ef_no, 10);
    mpHuman->mpJob09->setAlchemyCoreEffectFinishData(6, finish_ef_no, 11, false);
    mpHuman->mpJob09->setAlchemyCoreEffectPosCtrlParam(mShlConstJoint, mShlOffset, false);
    mpHuman->mpJob09->setAlchemyCoreSe(-1, 103, -1, false);
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, mShlConstJoint);
    param.setPos(mShlOffset);
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    if (pEpv != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 6, 13, param, mpHuman);
    }
}

void cJob09AttackLLoopBase<cHumanActBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        mpModel->mObjStatus |= 2;
        break;
    case cpJob09::STAT_CLIMB:
        mpModel->mObjStatus |= 0x20;
        break;
    default:
        mpModel->mObjStatus |= 1;
        break;
    }
    mpHuman->mObjStatus |= 0x2000;
    cHumanActBase::move();
    if (mpHuman->mpJob09 == nullptr) {
        return;
    }
    if (mSpAlchemyStat == cpJob09::STAT_CLIMB) {
        if (mRno3 != 0) {
            return;
        }
    }
    switch (mRno0) {
    case 0: {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count != 0) {
            mRno0++;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 6;
            u32 shl_start;
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                shl_start = 10;
                break;
            case cpJob09::STAT_CLIMB:
                shl_start = 19;
                break;
            default:
                shl_start = 1;
                break;
            }
            u32 lv_add = mpHuman->mpJob09->getSpAlchemyCurrentLevel() - 2;
            if (lv_add > 7) {
                lv_add = 7;
            }
            info.mShotIndex = shl_start + lv_add;
            info.mDirection = mpModel->mQuat.getDirection();
            uModel::Joint* pJoint = nullptr;
            if (mShlConstJoint != -1) {
                pJoint = mpHuman->getJointFromNo(mShlConstJoint);
            }
            if (pJoint != nullptr) {
                info.mPos = pJoint->getWorldPos();
            } else {
                info.mPos = mpHuman->getWorldPos();
            }
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
        break;
    }
    }
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->reqLandActionNoSend(false);
        }
        if (mpHuman->isMaster()) {
            u32 count0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
            if (count0 == 3) {
                mpHuman->onLandActJudge();
            }
        }
        switch (mRno1) {
        case 0:
            if (!nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_JOB_GENERAL, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
                break;
            }
            {
                u32 lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
                u32 index = lv + 3;
                if (index > 12) {
                    index = 12;
                }
                mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, index);
                mRno1++;
            }
            break;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mpHuman->isMaster()) {
        u32 now_lv = mpHuman->mpJob09->getSpAlchemyCurrentLevel();
        if (now_lv < mpHuman->mpJob09->getSpAlchemyEndLevel()) {
            if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
                switch (mSpAlchemyStat) {
                case cpJob09::STAT_CLIMB:
                    setEndAction(0x2012);
                    break;
                case cpJob09::STAT_AIR:
                    setEndAction(0x200e);
                    break;
                default:
                    setEndAction(0x200a);
                    break;
                }
                endActionNoSend();
            }
        }
    } else if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLLoopBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

const MtDTI& cJob09AttackLStartBase<cJob09AttackLClimbBase>::getDTI() const {
    return cJob09AttackLStartBase<cJob09AttackLClimbBase>::DTI;
}

void cJob09AttackLStartBase<cJob09AttackLClimbBase>::init() {
    this->::cHumanActEnemyClimbBase::init();
    this->::cHumanActEnemyClimbBase::setInterpolatePos4AtkAct(*this->::cHumanActBase::mpHuman, 20.0f);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 444) = 1;
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->::cActParam::getParam0();
            if (pActParam->::cActParam::getParam2() != 2) {
                if (pActParam->::cActParam::getParam2() == 1) {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(1);
                } else {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            } else {
                this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            }
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), param, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        } else {
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        }
    } else {
        this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
            this->::cAction::setLandAction(0xFFFFFFFFu);
        }
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
        this->::cAction::mRno0 = 0;
        this->::cAction::mRno1 = 0;
        this->::cAction::mRno3 = 0;
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
    }
}

void cJob09AttackLStartBase<cJob09AttackLClimbBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        mpModel->mObjStatus |= 2;
        break;
    case cpJob09::STAT_CLIMB:
        mpModel->mObjStatus |= 0x20;
        break;
    default:
        mpModel->mObjStatus |= 1;
        break;
    }
    mpHuman->mObjStatus |= 0x2000;
    cJob09AttackLClimbBase::move();
    if (mSpAlchemyStat == cpJob09::STAT_CLIMB && mRno3 != 0) {
        return;
    }
    if (mRno0 == 0) {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count != 0) {
            ++mRno0;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 6;
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                info.mShotIndex = 9;
                break;
            case cpJob09::STAT_CLIMB:
                info.mShotIndex = 18;
                break;
            default:
                info.mShotIndex = 0;
                break;
            }
            info.mDirection = mpModel->getQuat().getDirection();
            uModel::Joint* pJoint = nullptr;
            if (mShlConstJoint != -1) {
                pJoint = mpHuman->getJointFromNo(mShlConstJoint);
            }
            if (pJoint != nullptr) {
                info.mPos = pJoint->getWorldPos();
            } else {
                info.mPos = mpHuman->getWorldPos();
            }
            info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
    }
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->reqLandActionNoSend(false);
        }
        u32 count0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (count0 == 3) {
            mpHuman->onLandActJudge();
        }
        if (mRno1 == 0) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 18, 1, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, 1, 4);
                ++mRno1;
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 9, 1, MOT_BASE)) {
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                setEndAction(0x200e);
                break;
            case cpJob09::STAT_CLIMB:
                setEndAction(0x2012);
                break;
            default:
                setEndAction(0x200a);
                break;
            }
            endActionNoSend();
        }
    } else if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLStartBase<cJob09AttackLClimbBase>::final() {
    this->::cHumanActEnemyClimbBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->::uDDOModel::setPivotActive(false);
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

const MtDTI& cJob09AttackLStartBase<cHumanActBase>::getDTI() const {
    return cJob09AttackLStartBase<cHumanActBase>::DTI;
}

void cJob09AttackLStartBase<cHumanActBase>::init() {
    this->::cHumanActBase::init();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetSpAlchemyLevel();
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 452) = 0;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 444) = 1;
    if (this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr() != nullptr) {
        const cActParam* pActParam = this->::cHumanActBase::mpHuman->::uDDOModel::getActMgrPtr()->::cpActionManager::getActParam();
        if (pActParam != nullptr) {
            u32 param = pActParam->::cActParam::getParam0();
            if (pActParam->::cActParam::getParam2() != 2) {
                if (pActParam->::cActParam::getParam2() == 1) {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(1);
                } else {
                    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
                }
            } else {
                this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(2);
            }
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), param, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        } else {
            this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
            if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
                this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
                this->::cAction::setLandAction(0xFFFFFFFFu);
            }
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
            this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
            this->::cAction::mRno0 = 0;
            this->::cAction::mRno1 = 0;
            this->::cAction::mRno3 = 0;
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
            this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
        }
    } else {
        this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(0), 0u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (this->mSpAlchemyStat == static_cast<cpJob09::SP_ALCHEMY_STAT>(1)) {
            this->mJumpParamCtrl.::cJumpParamCtrl::initializeY(this->::cHumanActBase::mpHuman, 1u, 3u);
            this->::cAction::setLandAction(0xFFFFFFFFu);
        }
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::getSpAlchemyCorePos(this->mShlConstJoint, this->mShlOffset, this->mSpAlchemyStat);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(0, true, static_cast<MOT_TYPE>(0), 1u, 16u);
        this->::cHumanActBase::mpHuman->::uDDOModel::getSequenceCtrlPtr()->::cpSequenceCtrl::setupSequenceCount(1, true, static_cast<MOT_TYPE>(0), 1u, 17u);
        this->::cAction::mRno0 = 0;
        this->::cAction::mRno1 = 0;
        this->::cAction::mRno3 = 0;
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::resetEffectCtrlData();
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectData(6, 0, 10u);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectFinishData(6, 1, 11u, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreEffectPosCtrlParam(this->mShlConstJoint, this->mShlOffset, false);
        this->::cHumanActBase::mpHuman->mpJob09->::cpJob09::setAlchemyCoreSe(102, -1, 101, false);
    }
}

void cJob09AttackLStartBase<cHumanActBase>::move() {
    switch (mSpAlchemyStat) {
    case cpJob09::STAT_AIR:
        mpModel->mObjStatus |= 2;
        break;
    case cpJob09::STAT_CLIMB:
        mpModel->mObjStatus |= 0x20;
        break;
    default:
        mpModel->mObjStatus |= 1;
        break;
    }
    mpHuman->mObjStatus |= 0x2000;
    cHumanActBase::move();
    if (mSpAlchemyStat == cpJob09::STAT_CLIMB) {
        if (mRno3 != 0) {
            return;
        }
    }
    switch (mRno0) {
    case 0: {
        u32 count = mpHuman->getSequenceCtrlPtr()->getSequenceCount(1);
        if (count != 0) {
            mRno0++;
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mShotGroup = 6;
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                info.mShotIndex = 9;
                break;
            case cpJob09::STAT_CLIMB:
                info.mShotIndex = 18;
                break;
            default:
                info.mShotIndex = 0;
                break;
            }
            info.mDirection = mpModel->mQuat.getDirection();
            uModel::Joint* pJoint = nullptr;
            if (mShlConstJoint != -1) {
                pJoint = mpHuman->getJointFromNo(mShlConstJoint);
            }
            if (pJoint != nullptr) {
                info.mPos = pJoint->getWorldPos();
            } else {
                info.mPos = mpHuman->getWorldPos();
            }
            info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        }
        break;
    }
    }
    if (mSpAlchemyStat == cpJob09::STAT_AIR) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->reqLandActionNoSend(false);
        }
        u32 count0 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
        if (count0 == 3) {
            mpHuman->onLandActJudge();
        }
        if (mRno1 == 0) {
            if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_JOB_GENERAL, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
                mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 4);
                mRno1++;
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_C_SPECIAL_0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            switch (mSpAlchemyStat) {
            case cpJob09::STAT_AIR:
                setEndAction(0x200e);
                break;
            case cpJob09::STAT_CLIMB:
                setEndAction(0x2012);
                break;
            default:
                setEndAction(0x200a);
                break;
            }
            endActionNoSend();
        }
    } else if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob09AttackLStartBase<cHumanActBase>::final() {
    this->::cHumanActBase::final();
    if (this->::cHumanActBase::mpHuman == nullptr) {
        return;
    }
    if (this->::cHumanActBase::mpHuman->mpJob09 == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this->::cHumanActBase::mpHuman->mpJob09) + 456) = 0;
}

inline cJob09AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AttackS::MyDTI cJob09AttackS::DTI("cJob09AttackS", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09DelayAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09DelayAttack::MyDTI cJob09DelayAttack::DTI("cJob09DelayAttack", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09ReleaseAlchemyPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09ReleaseAlchemyPre::MyDTI cJob09ReleaseAlchemyPre::DTI("cJob09ReleaseAlchemyPre", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09ReleaseAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09ReleaseAlchemy::MyDTI cJob09ReleaseAlchemy::DTI("cJob09ReleaseAlchemy", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob09AvoidAlchemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AvoidAlchemy::MyDTI cJob09AvoidAlchemy::DTI("cJob09AvoidAlchemy", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cJob09AttackLClimbBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AttackLClimbBase::MyDTI cJob09AttackLClimbBase::DTI("cJob09AttackLClimbBase", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob09AirAttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09AirAttackS::MyDTI cJob09AirAttackS::DTI("cJob09AirAttackS", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob09SecondJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09SecondJump::MyDTI cJob09SecondJump::DTI("cJob09SecondJump", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob09Custom01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom01::MyDTI cJob09Custom01::DTI("cJob09Custom01", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom01Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom01Attack::MyDTI cJob09Custom01Attack::DTI("cJob09Custom01Attack", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom02::MyDTI cJob09Custom02::DTI("cJob09Custom02", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom02AirStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom02AirStart::MyDTI cJob09Custom02AirStart::DTI("cJob09Custom02AirStart", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom02Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom02Finish::MyDTI cJob09Custom02Finish::DTI("cJob09Custom02Finish", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom03::MyDTI cJob09Custom03::DTI("cJob09Custom03", &::cHumanCustomBase::DTI, 112ul, 0u, 0u);

inline cJob09Custom03Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom03Attack::MyDTI cJob09Custom03Attack::DTI("cJob09Custom03Attack", &::cHumanCustomBase::DTI, 112ul, 0u, 0u);

inline cJob09Custom03Stop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom03Stop::MyDTI cJob09Custom03Stop::DTI("cJob09Custom03Stop", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom04::MyDTI cJob09Custom04::DTI("cJob09Custom04", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom05::MyDTI cJob09Custom05::DTI("cJob09Custom05", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom05Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom05Finish::MyDTI cJob09Custom05Finish::DTI("cJob09Custom05Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06::MyDTI cJob09Custom06::DTI("cJob09Custom06", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom06Jump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06Jump::MyDTI cJob09Custom06Jump::DTI("cJob09Custom06Jump", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom06AirPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06AirPre::MyDTI cJob09Custom06AirPre::DTI("cJob09Custom06AirPre", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom06Air::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom06Air::MyDTI cJob09Custom06Air::DTI("cJob09Custom06Air", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob09Custom07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom07::MyDTI cJob09Custom07::DTI("cJob09Custom07", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob09Custom08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom08::MyDTI cJob09Custom08::DTI("cJob09Custom08", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom08Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom08Finish::MyDTI cJob09Custom08Finish::DTI("cJob09Custom08Finish", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom10LandStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10LandStart::MyDTI cJob09Custom10LandStart::DTI("cJob09Custom10LandStart", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom10AirStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10AirStart::MyDTI cJob09Custom10AirStart::DTI("cJob09Custom10AirStart", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob09Custom10ComAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10ComAction::MyDTI cJob09Custom10ComAction::DTI("cJob09Custom10ComAction", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob09Custom10ComLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob09Custom10ComLand::MyDTI cJob09Custom10ComLand::DTI("cJob09Custom10ComLand", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

