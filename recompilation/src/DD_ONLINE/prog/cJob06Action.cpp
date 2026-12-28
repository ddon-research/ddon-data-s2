// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cJob06Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitNode.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cKeyCustom.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpChantCommand.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpInput.h"
#include "cpJob06.h"
#include "cpKeyCommand.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpStateManager.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "rEffectProvider.h"
#include "rMagicChantParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cJob06ChantClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob06ChantClimbEnemyAttack;
}

void cJob06ChantClimbEnemyAttack::init() {
    cHumanActEnemyClimbBase::init();
    mpModel->getChargeCtrlPtr()->setupChargeStart(1, true, 1);
    f32 chargeTime = mpHuman->getJobAdjustParam(17);
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0366, level, param, 0)) {
        chargeTime -= param;
    }
    mpModel->getChargeCtrlPtr()->setChargeParm(0, chargeTime, 1.0f, 7.0f);
    mpModel->setDDOMotion(nHuman::MOT_JOB06_CLIMEB_CHANT, true, 0, 5.0f, 0.0f, 1.0f);
    mSeqCnt = 0;
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    IsCharge = false;
}

void cJob06ChantClimbEnemyAttack::move() {
    mpModel->mObjStatus |= 0x20;
    cHumanActBase::move();
    if (!IsCharge) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            mpHuman->getChargeCtrlPtr()->requestChargeStart();
            IsCharge = true;
            u32 enchType = nDDOGame::ELEMENT_TYPE_INVALID;
            for (u32 i = 0; i < nDDOGame::ELEMENT_TYPE_ELEMENT_NUM; i++) {
                u32 OcdUID = (nObjCondition::OCD_BANK2_B | i) + 1;
                if (mpHuman->getOcdCtrl()->isOcdActive(OcdUID)) {
                    enchType = sObjCondition::getInstance()->convertOcdToElement(OcdUID);
                    break;
                }
            }
            u32 seNo = 701;
            switch (enchType) {
            case nDDOGame::ELEMENT_TYPE_FIRE:
                seNo = 711;
                break;
            case nDDOGame::ELEMENT_TYPE_ICE:
                seNo = 721;
                break;
            case nDDOGame::ELEMENT_TYPE_THUNDER:
                seNo = 722;
                break;
            case nDDOGame::ELEMENT_TYPE_HOLY:
                seNo = 723;
                break;
            case nDDOGame::ELEMENT_TYPE_DARK:
                seNo = 724;
                break;
            }
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), seNo, mpHuman, mpHuman, -1);
        }
    }
    updateClimbInterpolatePos(*mpHuman);
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
    }
}

void cJob06ChantClimbEnemyAttack::final() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 700u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    mpHuman->getChargeCtrlPtr()->requestChargeStop();
}

MtObject* cJob06PreClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob06PreClimbEnemyAttack;
}

void cJob06PreClimbEnemyAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1065u, true, 0u, 5.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob06PreClimbEnemyAttack::move() {
    mpModel->mObjStatus |= 0x20;
    cHumanActBase::move();
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, nHuman::SEQ_SEQ_CNT0, nHuman::SEQ_PAGE_SEQ_CNT, MOT_BASE)) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB_06_CLIMB_ATTACK);
                endAction();
                return;
            }
        }
    }
    updateClimbInterpolatePos(*mpHuman);
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
    }
}

void cJob06PreClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob06ClimbEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob06ClimbEnemyAttack;
}

void cJob06ClimbEnemyAttack::init() {
    cHumanActEnemyClimbBase::init();
    uModel::Joint* pjoi;
    MtVector3 setpos(MtVector3::Zero);
    pjoi = mpHuman->getJointFromNo(150);
    if (pjoi != nullptr) {
        setpos = pjoi->getWorldPos();
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = setpos;
    uModel::Joint* pMiddleJoint = mpHuman->getJointFromNo(0);
    if (pMiddleJoint != nullptr) {
        info.mDirection = mpHuman->mQuat.getDirection();
        info.mIsUseShotCoordMatrix = true;
        info.mShlMatrix = pMiddleJoint->mWmat;
    } else {
        info.mDirection = mpModel->mQuat.getDirection().normalizeFast();
    }
    info.mShotGroup = 9;
    info.mShotIndex = 0;
    info.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
}

void cJob06ClimbEnemyAttack::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        this->cHumanActBase::move();
        if (mpHuman->mMotion[0].isMotionEnd()) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob06ClimbEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob06ClimbEnemyAttackCancel::MyDTI::newInstance() const {
    return new (16u) cJob06ClimbEnemyAttackCancel;
}

void cJob06ClimbEnemyAttackCancel::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1065u, true, 0u, 10.0f, 40.0f, 1.0f);
}

void cJob06ClimbEnemyAttackCancel::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        this->cHumanActBase::move();
        if (mpHuman->mMotion[0].isMotionEnd()) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob06ClimbEnemyAttackCancel::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob06BackStep::MyDTI::newInstance() const {
    return new (16u) cJob06BackStep;
}

void cJob06BackStep::preInit() {
    this->cAction::preInit();
    uDDOModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    if (t0->isMaster()) {
        if (t0->getInputPtr()->mMoveInfo.type != 0) {
            t0->setFinalDir(t0->getInputPtr()->mMoveInfo.dir, -1.0f);
            cContextInterface::setNetDir(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, t0->getInputPtr()->mMoveInfo.angle + 3.1415927f);
        }
    } else {
        f32 t1 = cContextInterface::getNetDir(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
        t0->setFinalAngleY(t1, -1.0f);
    }
}

void cJob06BackStep::init() {
    cHumanActBase::init();
    mIsNextChant = false;
    mpHuman->setDDOMotion(mpParam->getMotNo0(), true, 1, 10.0f, 0.0f, 1.0f);
    mAbilityRate = 1.0f;
    {
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0113, level, param, 0)) {
            mAbilityRate = static_cast<f32>(param) / 100.0f;
        }
    }
    mSpeed = mpHuman->getJobAdjustParam(6);
    mSpeed *= mAbilityRate;
    s32 ab_lv;
    s32 ab_param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0367, ab_lv, ab_param, 0)) {
        f32 ab_value = static_cast<f32>(ab_param) / 100.0f;
        mpHuman->mStaminaCtrl.setExtDecreaseRate(mpHuman->mStaminaCtrl.mExtDecreaseRate * ab_value);
    }
    mMoveVector = -mpHuman->getFinalQuat().getDirection();
    mpHuman->mVelocity = mMoveVector * mSpeed;
    if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActionNo() == 0x2011) {
        mpHuman->mpChantCommand->setCommandPose(true);
        mIsNextChant = true;
        mBeforeAction = 0;
        cStateMagicChant* pState = nullptr;
        if (mpHuman->getStateActionPtr() != nullptr) {
            pState = static_cast<cStateMagicChant*>(mpHuman->getStateActionPtr()->mpCurrentState);
            if (pState != nullptr) {
                mBeforeAction = pState->getChantAct();
            }
        }
        if (mpHuman->getChargeCtrlPtr() != nullptr) {
            if (mpHuman->mpChantCommand != nullptr && !mpHuman->mpChantCommand->mIsEnd) {
                s32 level;
                s32 param;
                if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0129, level, param, 0)) {
                    mpHuman->getChargeCtrlPtr()->chargeCut(static_cast<f32>(param) / 100.0f);
                    mpHuman->mpChantCommand->successCut(static_cast<f32>(param) / 100.0f);
                }
            }
            mpHuman->getChargeCtrlPtr()->requestChargePose();
        }
        if (mpHuman->getLockOnTargetMgrPtr() != nullptr && mpHuman->getLockOnTargetMgrPtr()->isActive()) {
            mpHuman->getLockOnTargetMgrPtr()->endAll();
        }
        if (mpHuman->isMyPlayer() && mpHuman->getJob() == nHuman::JOB_ID_06) {
            mpHuman->mpJob06->killAimEffect();
        }
    }
    nHumanActUtility::setInvincibleTime(*mpHuman, 0.0f, true);
    mpHuman->setPawnEscapeInvincible();
}

void cJob06BackStep::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x40000000;
    if (mpHuman->getActMgrPtr() != nullptr && mpHuman->getActMgrPtr()->getActionNo() == nHuman::ACT_JOB_06_BACKSTEP_NEXT) {
        u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
        if (mBeforeAction < nHuman::ACT_JOB) {
            mpHuman->mStaminaCtrl.requestStopRecover();
        }
    }
    f32 accel;
    if (mpHuman->getMotionFrame(MOT_BASE) >= mpHuman->getJobAdjustParam(7)) {
        accel = mpHuman->getJobAdjustParam(8);
    } else {
        accel = mpHuman->getJobAdjustParam(9);
    }
    accel *= mAbilityRate;
    mSpeed = nDDOMath::accelerate(mSpeed, accel * mpHuman->getDeltaTime());
    if (mSpeed > 0.0f) {
        mpHuman->mVelocity = mMoveVector * mSpeed;
    } else {
        mpHuman->mVelocity = MtVector3::Zero;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        if (mIsNextChant) {
            mpHuman->getActionRequestPtr()->setEndAction(mBeforeAction);
        }
        endAction();
    }
}

void cJob06BackStep::final() {
    if (mIsNextChant) {
        if (mpHuman->getChargeCtrlPtr() != nullptr) {
            mpHuman->mpChantCommand->mReqCommandPoseFlg = false;
            mpHuman->getChargeCtrlPtr()->mIsPoseCharge = false;
            mpHuman->getLockOnTargetMgrPtr()->setActive(true);
            mpHuman->getLockOnTargetMgrPtr()->init(1u, false, nGUIAim::TARGET_MARKER_TYPE_MAGIC, nDDOModel::TYPE_ATTACK);
        }
    }
    this->cHumanActBase::final();
}

MtObject* cJob06Floating::MyDTI::newInstance() const {
    return new (16u) cJob06Floating;
}

void cJob06Floating::init() {
    cHumanActBase::init();
    mMoveType = mpParam->getParam0() != 0;
    mpModel->mVelocity = MtVector3::Zero;
    mpModel->mAcceleration = MtVector3::AxisY * -10.0f;
    u32 motNo = nHuman::MOT_JOB06_FLOATING_BEGIN;
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 5);
    mpHuman->getActionRequestPtr()->setFallAction(nHuman::ACT_FALL);
    mMaxFloatingTime = mpHuman->getJobAdjustParam(10);
    mMaxFloatingTime = (mMaxFloatingTime != 0.0f) ? mMaxFloatingTime : 0.0f;
    mNowFloatingTime = 0.0f;
    mMovement = mpHuman->getJumpParam()->mSpeedZ;
    if (mpHuman->getJob() == nHuman::JOB_ID_06 && mpHuman->mpJob06 != nullptr) {
        mpHuman->mpJob06->setCanFloating(false);
    }
    mStaminaVal = 0.1f;
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(4, 0);
    if (pProParam != nullptr) {
        param.setParent(mpHuman, pProParam->getJointNo());
    }
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x8000000000000ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 4, 0, param, mpHuman);
    s32 level;
    s32 abiparam;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0143, level, abiparam, 0)) {
        mMaxFloatingTime *= 1.0f + static_cast<f32>(abiparam) / 100.0f;
    }
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0142, level, abiparam, 0)) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 21, level, false);
    }
}

void cJob06Floating::move() {
    mpModel->mObjStatus |= 0x2;
    mpHuman->onLandActJudge();
    cHumanActBase::move();
    mpHuman->mpEffectStatusManager->onSyncFlag(0x8000000000000ULL);
    mJumpParamCtrl.updateParam(mpHuman);
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB06_FLOATING_LOOP, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
    }
    if (mpModel->isMaster()) {
        if (mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE && !mMoveType) {
            mMoveType = true;
        }
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 3, 1, false);
        cContextPlayerInfo* pInfo = mpHuman->getContextPlayerInfo();
        if (pInfo != nullptr && pInfo->isStaminaEmpty()) {
            mpHuman->getActionRequestPtr()->reqFallAction();
            return;
        }
    }
    if (mpHuman->isMaster() && mpHuman->getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        mpHuman->setFinalAngleY(mpHuman->getInputPtr()->mMoveInfo.angle, 0.1f);
    }
    mNowFloatingTime += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
    if (mNowFloatingTime >= mMaxFloatingTime) {
        mpHuman->getActionRequestPtr()->reqFallAction();
    }
    if (mMoveType) {
        mpHuman->mVelocity.x = (mpHuman->mQuat.getDirection().normalizeFast() * mMovement).x;
        mpHuman->mVelocity.z = (mpHuman->mQuat.getDirection().normalizeFast() * mMovement).z;
        if (mMovement > mpHuman->getJumpParam()->mDampingZ) {
            mMovement -= mpHuman->getJumpParam()->mDampingZ * mpModel->getDeltaTime();
        }
    }
    s32 level;
    s32 abiparam;
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0142, level, abiparam, 0)) {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 21, level, false);
        }
    }
}

void cJob06Floating::final() {
    mpHuman->mpEffectStatusManager->mSyncFlag = mpHuman->mpEffectStatusManager->mSyncFlag & 0xFFF7FFFFFFFFFFFFul;
    this->cHumanActBase::final();
}

MtObject* cJob06FireBreath::MyDTI::newInstance() const {
    return new (16u) cJob06FireBreath;
}

void cJob06FireBreath::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->mpJob06->setCS01LastShotRate(pHu->mpChantCommand->getBounusAtkRate());
        }
    }
    cHmMagicChantCustomShot::preInit();
}

MtObject* cJob06FireBreathLv2::MyDTI::newInstance() const {
    return new (16u) cJob06FireBreathLv2;
}

void cJob06FireBreathLv2::preInit() {
    this->cHmMagicChantCustomShot::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mQuat.w);
}

MtObject* cJob06BlackHizePreShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlackHizePreShot;
}

void cJob06BlackHizePreShot::move() {
    cHmMagicChantCustomPreShot::move();
    if (nHumanActUtility::cheakSequence(*mpHuman, 9, 1, MOT_BASE) || mShotTimer >= mpMagChanPar->mShlBornFrame) {
        if (mpHuman->isPlayer()) {
            if (mpMagChanPar->mIsUseAutoRock && mIsUseLockon) {
                mpModel->setTargetPos(MtVector3(0.0f, 0.0f, 0.0f));
                cGeneralPoint* pLock;
                if (mpHuman->isLockOnTarget()) {
                    pLock = mpHuman->getMagicTarget();
                } else {
                    pLock = getLockonTarget(mpMagChanPar->mAutoRockRange, 72.0f);
                }
                if (pLock != nullptr) {
                    mpModel->setTargetPos(pLock->mPos);
                    mIsLockonPos = pLock->mPos;
                    mSetEffPos = getLockOnGroundPos();
                    mpHuman->setCameraExPos(pLock->mPos);
                    if (mpModel->getShlShotCtrlPtr() != nullptr && pLock->getDDOModelOwner() != nullptr) {
                        mpModel->getShlShotCtrlPtr()->setTargetUId(pLock->getDDOModelOwner()->getUnitParam());
                        mpModel->getShlShotCtrlPtr()->setLockOnIndex(pLock->mObjectID);
                    }
                } else if (mpMagChanPar->mIsAimTargetSpot) {
                    mSetEffPos = getDefaultGroundPos();
                }
            }
            mIsUseLockon = false;
        } else {
            mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
        }
    }
}

MtObject* cJob06BlackHizeShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlackHizeShot;
}

void cJob06BlackHizeShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    if (!mpHuman->isMaster() && info != nullptr) {
        if (info->mTargetUId == 0 && info->mLockOnIndex == 0) {
            info->mLockOnIndex = -1;
        }
    }
}

MtObject* cJob06FrameWall::MyDTI::newInstance() const {
    return new (16u) cJob06FrameWall;
}

void cJob06FrameWall::init() {
    this->cHmMagicChantCustomShot::init();
}

void cJob06FrameWall::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    mpHuman->getObjCollisionPtr()->makeSharedUID();
    info->copySharedUID(mpHuman->getObjCollisionPtr());
}

MtObject* cJob06MeteorFallBegin::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallBegin;
}

void cJob06MeteorFallBegin::init() {
    this->cHmMagicChantCustomBegin::init();
    uHuman* t1 = mpHuman;
    cpEffectProvider* t2 = t1->mpEffectProvider;
    rEffectProvider* pEpv = t2->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    rEffectProvider::EffectParam* pProParam = pEpv->mInfo.mEffectInfo.getEffectParam(0, 3);
    if (pProParam != nullptr) {
        s32 t5 = pProParam->getJointNo();
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x20000000000000ul, 1u, 0, 3, t5, MtVector3::Zero);
    } else {
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x20000000000000ul, 1u, 0, 3, -1, MtVector3::Zero);
    }
    mSeTimer = 0.0f;
    mCount = 0;
}

void cJob06MeteorFallBegin::move() {
    this->cHmMagicChantCustomBegin::move();
    mSeTimer = mpHuman->getDeltaTime() + mSeTimer;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    if (mSeTimer > static_cast<float>((mCount * 8) + 93)) {
        mCount = mCount + 1;
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
}

MtObject* cJob06MeteorFallNextBegin::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallNextBegin;
}

void cJob06MeteorFallNextBegin::init() {
    this->cHmMagicChantCustomNextChant::init();
    mSeTimer = 0.0f;
    mCount = 0;
}

void cJob06MeteorFallNextBegin::move() {
    mSeTimer = mpHuman->getDeltaTime() + mSeTimer;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
    this->cHmMagicChantCustomNextChant::move();
    if (mSeTimer > static_cast<float>((mCount * 8) + 8)) {
        mCount = mCount + 1;
        sSound* t0 = sSound::getInstance();
        rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
        static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    }
}

MtObject* cJob06MeteorFallPreShot::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallPreShot;
}

void cJob06MeteorFallPreShot::move() {
    this->cHmMagicChantCustomPreShot::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x20000000000000ul);
}

MtObject* cJob06MeteorFallShot::MyDTI::newInstance() const {
    return new (16u) cJob06MeteorFallShot;
}

void cJob06MeteorFallShot::init() {
    this->cHmMagicChantCustomShot::init();
    mpHuman->getActionRequestPtr()->mEndAction = 15;
}

void cJob06MeteorFallShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    MtVector3 tTarPos = mpModel->getTargetPos();
    if (tTarPos == MtVector3::Zero) {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            info->mShotIndex = 8;
        } else {
            info->mShotIndex = 7;
        }
    }
}

MtObject* cJob06BlackZoneShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlackZoneShot;
}

void cJob06BlackZoneShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    MtVector3 targetPos = mpModel->getTargetPos();
    if (targetPos == MtVector3::Zero) {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            info->mPos.y += mpMagChanPar->mNoneLockOnPosNext.m[3].y;
        } else {
            info->mPos.y += mpMagChanPar->mNoneLockOnPos.m[3].y;
        }
    }
}

MtObject* cJob06BlizzardArrowBegin::MyDTI::newInstance() const {
    return new (16u) cJob06BlizzardArrowBegin;
}

void cJob06BlizzardArrowBegin::init() {
    this->cHmMagicChantCustomBegin::init();
    uHuman* t1 = mpHuman;
    cpEffectProvider* t2 = t1->mpEffectProvider;
    rEffectProvider* pEpv = t2->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    rEffectProvider::EffectParam* pProParam = pEpv->mInfo.mEffectInfo.getEffectParam(0, 1);
    if (pProParam != nullptr) {
        s32 t5 = pProParam->getJointNo();
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x40000000000000ul, 1u, 0, 1, t5, MtVector3::Zero);
    } else {
        uHuman* t6 = mpHuman;
        nHuman::CUSTOM_SKILL_ENUM t7 = mCustomSkillID;
        u32 t8 = t6->getCustomEffectEpvIndex(t7);
        bool t10 = nHumanActUtility::reqSetSynchronizeEffect(t6, t8, 0x40000000000000ul, 1u, 0, 1, -1, MtVector3::Zero);
    }
}

void cJob06BlizzardArrowBegin::move() {
    this->cHmMagicChantCustomBegin::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
}

MtObject* cJob06BlizzardArrowNextBegin::MyDTI::newInstance() const {
    return new (16u) cJob06BlizzardArrowNextBegin;
}

void cJob06BlizzardArrowNextBegin::init() {
    this->cHmMagicChantCustomNextChant::init();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
}

void cJob06BlizzardArrowNextBegin::move() {
    this->cHmMagicChantCustomNextChant::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x40000000000000ul);
}

MtObject* cJob06BlizzardArrowShot::MyDTI::newInstance() const {
    return new (16u) cJob06BlizzardArrowShot;
}

void cJob06BlizzardArrowShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    mpHuman->getObjCollisionPtr()->makeSharedUID();
    info->copySharedUID(mpHuman->getObjCollisionPtr());
}

MtObject* cJob06ProminentSphereBegin::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSphereBegin;
}

void cJob06ProminentSphereBegin::init() {
    this->cHmMagicChantCustomBegin::init();
}

void cJob06ProminentSphereBegin::move() {
    cHmMagicChantCustomBegin::move();
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            mpModel->setDDOMotion(nHuman::MOT_JOB06_PROMINENT_SPHERE_FIRST, true, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 1:
        if (mpHuman->mMotion[0].getFrame() >= 265.0f) {
            mRno0++;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->setDDOMotion(nHuman::MOT_JOB06_PROMINENT_SPHERE_BEGIN, false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 2:
        {
            rEffectProvider* pResource = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            if (pResource != nullptr) {
                sEffectExt::EfcParam param;
                MtVector3 WorldOffset = MtVector3(0.0f, 140.0f, 60.0f).transformCoord(mpHuman->getWorldMatrix(-1));
                param.setParent(mpHuman, -1);
                param.setLocalPos(mpHuman, -1, WorldOffset);
                mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000ULL, sEffectExt::EFC_END_TYPE_NONE, pResource, 6, 0, param, mpHuman);
                mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000ULL);
            }
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(1, 0);
            s32 tjoint = -1;
            if (pProParam != nullptr) {
                tjoint = pProParam->getJointNo();
            }
            nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x10000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, 1, 0, tjoint, MtVector3::Zero);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 0x12d, mpHuman, mpHuman, -1);
            mRno0++;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->setDDOMotion(nHuman::MOT_JOB06_PROMINENT_SPHERE_BEGIN, false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    case 3:
        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ULL);
        if (isActionMotionEnd(MOT_BASE)) {
            mpModel->setDDOMotion(nHuman::MOT_JOB06_PROMINENT_SPHERE_BEGIN, false, 0, -1.0f, 0.0f, 1.0f);
        }
        break;
    default:
        break;
    }
    if (mpHuman->isMaster() && mpHuman->getChargeCtrlPtr() != nullptr) {
        if (mpHuman->getChargeCtrlPtr()->mNowChargeLevel == mpHuman->getChargeCtrlPtr()->mMaxChargeLevel) {
            u32 beforeAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if (beforeAct == 0x2011 || mRno0 <= 1) {
                rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
                rEffectProvider::EffectParam* pProParam = pEpv->getEffectInfo()->getEffectParam(1, 0);
                s32 tjoint = -1;
                if (pProParam != nullptr) {
                    tjoint = pProParam->getJointNo();
                }
                nHumanActUtility::reqSetSynchronizeEffect(mpHuman, mpHuman->getCustomEffectEpvIndex(mCustomSkillID), 0x10000000000000ULL, sEffectExt::EFC_END_TYPE_FINISH, 1, 0, tjoint, MtVector3::Zero);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 0x12d, mpHuman, mpHuman, -1);
                nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ULL);
            }
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB06_CUSTOM12_NEXT_CHANT);
            mpHuman->getActionRequestPtr()->reqEndAction();
        }
    }
}

MtObject* cJob06ProminentSphereNextChant::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSphereNextChant;
}

void cJob06ProminentSphereNextChant::init() {
    this->cHmMagicChantCustomNextChant::init();
    mEffectSpotPos.x = MtVector3::Zero.x;
    mEffectSpotPos.y = MtVector3::Zero.y;
    mEffectSpotPos.z = MtVector3::Zero.z;
    mEffectSpotPos.pad_ = 0.0f;
    if (!mpHuman->isMaster()) {
        return;
    }
    uHuman* t0 = mpHuman;
    u16 work = cContextInterface::getCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter);
    cContextInterface::setCustomWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, work & 61695);
}

void cJob06ProminentSphereNextChant::move() {
    this->cHmMagicChantCustomNextChant::move();
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
}

void cJob06ProminentSphereNextChant::final() {
    if (mpHuman->isPlayer()) {
        if (mIsUseLockon && mIsLockonTargetNow) {
            sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            Param.setCollisionTarget(1, 0x20070101, 1, true);
            sCollision::TriangleInfo HitInfo;
            MtLineSegment sg;
            sg.p0 = sg.p1 = mIsLockonPos + MtVector3(0.0f, 100.0f, 0.0f);
            sg.p1.y -= 1000.0f;
            MtVector3 tpos = sg.p1;
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
                tpos = HitInfo.hit_pos;
            }
            mEffectSpotPos = tpos + MtVector3(0.0f, 200.0f, 0.0f);
        } else if (mpMagChanPar && mpMagChanPar->mIsAimTargetSpot && !mIsUseLockon) {
            if (mpHuman->isMyPlayer()) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(100, mpHuman, false);
            }
            mEffectSpotPos = aimShotCamera() + MtVector3(0.0f, 200.0f, 0.0f);
        } else {
            mEffectSpotPos = getDefaultGroundPos() + MtVector3(0.0f, 200.0f, 0.0f);
        }
    } else {
        mpModel->getShlShotCtrlPtr()->updateTargetFromPawnTarget();
        mEffectSpotPos = getDefaultGroundPos() + MtVector3(0.0f, 200.0f, 0.0f);
        u32 uid = mpModel->getShlShotCtrlPtr()->getTargetUId();
        uBaseModel* pUnit = sSetManager::getInstance()->getLayoutUnit(uid);
        if (pUnit && pUnit->isEnable()) {
            uDDOModel* p_pawntgt = static_cast<uDDOModel*>(pUnit);
            sCollision::Param Param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            Param.setCollisionTarget(1, 0x20070101, 1, true);
            sCollision::TriangleInfo HitInfo;
            MtLineSegment sg;
            sg.p0 = sg.p1 = p_pawntgt->getWorldPos() + MtVector3(0.0f, 100.0f, 0.0f);
            sg.p1.y -= 1000.0f;
            MtVector3 tpos = sg.p1;
            if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &HitInfo, Param)) {
                tpos = HitInfo.hit_pos;
            }
            mEffectSpotPos = tpos + MtVector3(0.0f, 200.0f, 0.0f);
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        mpHuman->mpJob06->setCS12EffectPos(mEffectSpotPos);
    }
    if (mpHuman->getActMgrPtr() && mpHuman->getActMgrPtr()->getRequestActionNo() != 0x2011) {
        mIsUseLockon = false;
    }
    mpLockTarget = nullptr;
    mIsDeletePoint = true;
    mIsLockonTargetNow = false;
    mIsLockonTargetOld = false;
    mpHuman->getLockOnTargetMgrPtr()->setActive(false);
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        mpHuman->mpJob06->killAimEffect();
    }
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->setUseLockOn(mIsUseLockon);
    mpHuman->setIsLockOnTarget(false);
    cHmMagicChantCustomNextChant::final();
}

MtObject* cJob06ProminentSphereControlSphere::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSphereControlSphere;
}

void cJob06ProminentSphereControlSphere::init() {
    mIsUseLockon = false;
    if (mpLockTarget.mRefIdx <= -1) {
        mIsDeletePoint = true;
        mIsLockonTargetNow = false;
        mIsLockonTargetOld = false;
        this->cHmMagicChant<cHumanCustomBase>::init();
        getCustomSkillIDAndLevelFromActNo(4142u);
        mpHuman->setCstmMotionList(mCustomSkillID);
        mpHuman->setCstmCollision(mCustomSkillID);
        mpHuman->setCstmMotionSe(mCustomSkillID);
        cpEffectProvider* t0 = mpHuman->mpEffectProvider;
        t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
        mpModel->setDDOMotion(MOT_BASE, 1214u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getLockOnTargetMgrPtr()->setActive(false);
        uHuman* t1 = mpHuman;
        if (t1->getStateActionPtr() == nullptr) {
            if (mpHuman->mpContextPlayerInfo == nullptr) {
                nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                mSphereControlTimer = 0.0f;
                mMinSize = 0;
                mMaxSize = 100;
                if (static_cast<int>(mSkillLv) <= 5) {
                    mMinSize = 13;
                    mMaxSize = 75;
                }
                if (!mpHuman->uDDOModel::mIsPlayer) {
                    if (mpHuman->uDDOModel::mIsPawn) {
                        mAddSize = 1;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    mAddSize = 4;
                    mIsUseLockon = false;
                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                }
            } else {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (t1->isMaster()) {
                        uDDOModel* t2 = mpModel;
                        t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        cpJob06* t3 = mpHuman->mpJob06;
                        t3->setCS12EffectPos(mpModel->getTargetPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    }
                }
            }
        } else {
            cStateMagicChant* pState = static_cast<cStateMagicChant*>(t1->getStateActionPtr()->mpCurrentState);
            if (pState == nullptr) {
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (t1->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            } else {
                pState->endChantCommand();
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (mpHuman->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            }
        }
    } else {
        mpLockTarget.mpPtr = nullptr;
        mIsDeletePoint = true;
        mIsLockonTargetNow = false;
        mIsLockonTargetOld = false;
        this->cHmMagicChant<cHumanCustomBase>::init();
        getCustomSkillIDAndLevelFromActNo(4142u);
        mpHuman->setCstmMotionList(mCustomSkillID);
        mpHuman->setCstmCollision(mCustomSkillID);
        mpHuman->setCstmMotionSe(mCustomSkillID);
        cpEffectProvider* t0 = mpHuman->mpEffectProvider;
        t0->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(mCustomSkillID)));
        mpModel->setDDOMotion(MOT_BASE, 1214u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getLockOnTargetMgrPtr()->setActive(false);
        uHuman* t1 = mpHuman;
        if (t1->getStateActionPtr() == nullptr) {
            if (mpHuman->mpContextPlayerInfo == nullptr) {
                nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                mSphereControlTimer = 0.0f;
                mMinSize = 0;
                mMaxSize = 100;
                if (static_cast<int>(mSkillLv) <= 5) {
                    mMinSize = 13;
                    mMaxSize = 75;
                }
                if (!mpHuman->uDDOModel::mIsPlayer) {
                    if (mpHuman->uDDOModel::mIsPawn) {
                        mAddSize = 1;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    mAddSize = 4;
                    mIsUseLockon = false;
                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                }
            } else {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (t1->isMaster()) {
                        uDDOModel* t2 = mpModel;
                        t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        cpJob06* t3 = mpHuman->mpJob06;
                        t3->setCS12EffectPos(mpModel->getTargetPos());
                        mNowTimer = 0;
                        mMaxTimer = 38;
                        mNowFov = 0.0f;
                        mTargetFov = 0.0f;
                        cpJob06* t4 = mpHuman->mpJob06;
                        t4->requestCS12Effect(t4->getCS12EffectPos());
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    }
                }
            }
        } else {
            cStateMagicChant* pState = static_cast<cStateMagicChant*>(t1->getStateActionPtr()->mpCurrentState);
            if (pState == nullptr) {
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(t1, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (t1->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            } else {
                pState->endChantCommand();
                if (mpHuman->mpContextPlayerInfo == nullptr) {
                    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                    mSphereControlTimer = 0.0f;
                    mMinSize = 0;
                    mMaxSize = 100;
                    if (static_cast<int>(mSkillLv) <= 5) {
                        mMinSize = 13;
                        mMaxSize = 75;
                    }
                    if (!mpHuman->uDDOModel::mIsPlayer) {
                        if (mpHuman->uDDOModel::mIsPawn) {
                            mAddSize = 1;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        mAddSize = 4;
                        mIsUseLockon = false;
                        f32 t5 = mpHuman->getJobAdjustParam(18u);
                        mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                        mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                        mpHuman->getChargeCtrlPtr()->requestChargeStart();
                    }
                } else {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                        nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                        mSphereControlTimer = 0.0f;
                        mMinSize = 0;
                        mMaxSize = 100;
                        if (static_cast<int>(mSkillLv) <= 5) {
                            mMinSize = 13;
                            mMaxSize = 75;
                        }
                        if (!mpHuman->uDDOModel::mIsPlayer) {
                            if (mpHuman->uDDOModel::mIsPawn) {
                                mAddSize = 1;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            mAddSize = 4;
                            mIsUseLockon = false;
                            f32 t5 = mpHuman->getJobAdjustParam(18u);
                            mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                            mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                            mpHuman->getChargeCtrlPtr()->requestChargeStart();
                        }
                    } else {
                        if (mpHuman->isMaster()) {
                            uDDOModel* t2 = mpModel;
                            t2->setTargetPos(mpHuman->mpJob06->getCS12EffectPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        } else {
                            cpJob06* t3 = mpHuman->mpJob06;
                            t3->setCS12EffectPos(mpModel->getTargetPos());
                            mNowTimer = 0;
                            mMaxTimer = 38;
                            mNowFov = 0.0f;
                            mTargetFov = 0.0f;
                            cpJob06* t4 = mpHuman->mpJob06;
                            t4->requestCS12Effect(t4->getCS12EffectPos());
                            nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
                            mSphereControlTimer = 0.0f;
                            mMinSize = 0;
                            mMaxSize = 100;
                            if (static_cast<int>(mSkillLv) <= 5) {
                                mMinSize = 13;
                                mMaxSize = 75;
                            }
                            if (!mpHuman->uDDOModel::mIsPlayer) {
                                if (mpHuman->uDDOModel::mIsPawn) {
                                    mAddSize = 1;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                } else {
                                    mAddSize = 4;
                                    mIsUseLockon = false;
                                    f32 t5 = mpHuman->getJobAdjustParam(18u);
                                    mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                    mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                    mpHuman->getChargeCtrlPtr()->requestChargeStart();
                                }
                            } else {
                                mAddSize = 4;
                                mIsUseLockon = false;
                                f32 t5 = mpHuman->getJobAdjustParam(18u);
                                mpModel->getChargeCtrlPtr()->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
                                mpModel->getChargeCtrlPtr()->setChargeParm(static_cast<u8>(0), t5, 1.0f, 7.0f);
                                mpHuman->getChargeCtrlPtr()->requestChargeStart();
                            }
                        }
                    }
                }
            }
        }
    }
}

void cJob06ProminentSphereControlSphere::move() {
    mpModel->mObjStatus |= 0x101ul;
    mSphereControlTimer = mpHuman->getDeltaTime() + mSphereControlTimer;
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    cHmMagicChant<cHumanCustomBase>::move();
    const f32 MAX_FOV = 20.0f;
    const f32 MIN_FOV = -20.0f;
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon == nullptr) {
        endAction();
        return;
    }
    mpHuman->getChargeCtrlPtr()->setMgcShortChargeHosei(1.0f);
    mpHuman->getChargeCtrlPtr()->setPysShortChargeHosei(1.0f);
    nHumanActUtility::reqOnSyncFlag(mpHuman, 0x10000000000000ul);
    if (mNowTimer < mMaxTimer) {
        mNowTimer += mAddSize;
        if (mNowTimer > mMaxTimer) {
            mNowTimer = mMaxTimer;
        }
    } else if (mNowTimer > mMaxTimer) {
        mNowTimer -= mAddSize;
        if (mNowTimer < mMaxTimer) {
            mNowTimer = mMaxTimer;
        }
    }
    if (mpHuman->isMyPlayer()) {
        if (mNowTimer > 50) {
            mTargetFov = static_cast<f32>(mNowTimer - 50) * 0.4f;
        } else if (mNowTimer < 50) {
            mTargetFov = static_cast<f32>(50 - mNowTimer) * -0.4f;
        }
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(120u, mpHuman, false);
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            if (static_cast<s32>(mTargetFov) > static_cast<s32>(pCamera->getPhotoFov())) {
                if (pCamera->getPhotoFov() < MAX_FOV) {
                    pCamera->addPhotoFov(1.0f);
                }
            } else if (static_cast<s32>(pCamera->getPhotoFov()) > static_cast<s32>(mTargetFov)) {
                if (pCamera->getPhotoFov() > MIN_FOV) {
                    pCamera->addPhotoFov(-1.0f);
                }
            }
        }
    }
    jobcon->setCS12EffectSize(mNowTimer);
    controlSphere();
    if (mpHuman->getChargeCtrlPtr()->mNowChargeLevel == mpHuman->getChargeCtrlPtr()->mMaxChargeLevel && !jobcon->mIsCanCS12Shot) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
            static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(),
            2u,
            mpHuman,
            mpHuman,
            -1
        );
        jobcon->setIsCanCS12Shot(true);
    }
}

void cJob06ProminentSphereControlSphere::controlSphere() {
    if (mpHuman->isMaster()) {
        if (mpHuman->isMyPlayer() && mpHuman->checkEnableMenuUIAct()) {
            if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                if (mpHuman->getInputPtr()->mMoveInfo.lvLY > 0.0f) {
                    mMaxTimer += mAddSize;
                    if (mMaxTimer > mMaxSize) {
                        mMaxTimer = mMaxSize;
                    }
                } else if (mpHuman->getInputPtr()->mMoveInfo.lvLY < 0.0f) {
                    mMaxTimer -= mAddSize;
                    if (mMaxTimer < mMinSize) {
                        mMaxTimer = mMinSize;
                    }
                }
            }
        }
        cContextInterface& pCon = mpHuman->getContextInterface();
        u16 work = pCon.getCustomWork();
        u16 maskBit = 0x0f00;
        u16 type = mNowTimer;
        if (type != 0) {
            type = type / (mMaxSize / 6);
        }
        type = (type << 8) & maskBit;
        work = (work & ~maskBit) | type;
        pCon.setCustomWork(work);
    } else {
        cContextInterface& pCon = mpHuman->getContextInterface();
        u16 work = pCon.getCustomWork();
        u16 maskBit = 0x0f00;
        u16 type = (work & maskBit) >> 8;
        switch (type) {
        case 0:
            mMaxTimer = mMinSize;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            mMaxTimer = (type + 1) * 12;
            break;
        case 6:
            mMaxTimer = mMaxSize;
            break;
        default:
            mMaxTimer = mMinSize;
            break;
        }
    }
}

void cJob06ProminentSphereControlSphere::moveAfter() {
    this->cAction::moveAfter();
    if (mpHuman->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpHuman->getChargeCtrlPtr()->mMgcShortChargeHosei = 1.0f;
    mpHuman->getChargeCtrlPtr()->mPysShortChargeHosei = 1.0f;
}

void cJob06ProminentSphereControlSphere::final() {
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            if (mpHuman->isMaster()) {
                mpHuman->mpJob06->mShotPrminentSphereSize = mNowTimer;
                mpHuman->mpJob06->mIsCanCS12Shot = false;
                mpHuman->mpJob06->killAimEffect();
            }
        }
    }
    mpHuman->getLockOnTargetMgrPtr()->setActive(true);
    mpHuman->mIsUseLockOn = mIsUseLockon;
    mpHuman->mIsLockOnTarget = false;
    this->cHmMagicChant<cHumanCustomBase>::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06ProminentSpherePreShot::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSpherePreShot;
}

void cJob06ProminentSpherePreShot::init() {
    mIsUseLockon = false;
    if (mpLockTarget.mRefIdx > -1) {
        mpLockTarget.mpPtr = nullptr;
    }
    mIsDeletePoint = true;
    mIsLockonTargetNow = false;
    mIsLockonTargetOld = false;
    this->cHmMagicChantCustomPreShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mpHuman->mpJob06->killAimEffect();
    const MtVector3& t0 = mpHuman->mpJob06->getCS12EffectPos();
    mSetEffPos.x = t0.x;
    mSetEffPos.y = t0.y;
    mSetEffPos.z = t0.z;
    mSetEffPos.pad_ = 0.0f;
}

void cJob06ProminentSpherePreShot::move() {
    this->cHmMagicChantCustomPreShot::move();
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        if (!mpHuman->isMaster()) {
            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                jobcon->setCS12EffectScale(1.0f);
            }
            if (mpHuman->mpContextPlayerInfo != nullptr) {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                    const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                    mSetEffPos.x = t3.x;
                    mSetEffPos.y = t3.y;
                    mSetEffPos.z = t3.z;
                    mSetEffPos.pad_ = 0.0f;
                }
            }
        } else {
            s32 size = jobcon->getPrminentSphereSize();
            nHuman::HM_SKILL_LV t0 = mSkillLv;
            uHuman* t1 = mpHuman;
            if (!t1->isMaster()) {
                jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                    jobcon->setCS12EffectScale(1.0f);
                }
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                        mSetEffPos.x = t3.x;
                        mSetEffPos.y = t3.y;
                        mSetEffPos.z = t3.z;
                        mSetEffPos.pad_ = 0.0f;
                    }
                }
            } else {
                if (!t1->uDDOModel::mIsPlayer) {
                    jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                    if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                        jobcon->setCS12EffectScale(1.0f);
                    }
                    if (mpHuman->mpContextPlayerInfo != nullptr) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                            const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                            mSetEffPos.x = t3.x;
                            mSetEffPos.y = t3.y;
                            mSetEffPos.z = t3.z;
                            mSetEffPos.pad_ = 0.0f;
                        }
                    }
                } else {
                    s32 t2 = jobcon->getCS12SizeLevel(size, static_cast<int>(t0) > 5);
                    switch (static_cast<unsigned int>(t2)) {
                        case 0:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(121u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 1:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(122u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(123u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(124u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 4:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(125u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 5:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(126u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        case 6:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(127u, static_cast<const uDDOModel*>(mpHuman), false);
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            jobcon->setCS12EffectSize(mpHuman->mpJob06->getPrminentSphereSize());
                            if (mShotTimer >= (mpMagChanPar->mShlBornFrame + -10.0f)) {
                                jobcon->setCS12EffectScale(1.0f);
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            } else {
                                if (mpHuman->mpContextPlayerInfo != nullptr) {
                                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                                        const MtVector3& t3 = mpHuman->mpJob06->getCS12EffectPos();
                                        mSetEffPos.x = t3.x;
                                        mSetEffPos.y = t3.y;
                                        mSetEffPos.z = t3.z;
                                        mSetEffPos.pad_ = 0.0f;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }
    } else {
        endAction();
    }
}

MtObject* cJob06ProminentSphereShot::MyDTI::newInstance() const {
    return new (16u) cJob06ProminentSphereShot;
}

void cJob06ProminentSphereShot::preInit() {
    this->cHmMagicChantCustomShot::preInit();
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(t0);
    if (pHm->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (pHm->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    bool t1 = t0->isMaster();
    cpJob06* t2 = pHm->mpJob06;
    if (t1) {
        cContextInterface::setActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter, static_cast<u32>(t2->getPrminentSphereSize()));
    } else {
        t2->mShotPrminentSphereSize = static_cast<s32>(cContextInterface::getActFreeWork(t0->mContextInterface.mpContextInstance, t0->mContextInterface.mpContextCharacter));
    }
}

void cJob06ProminentSphereShot::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mIsUseLockon = false;
    if (mpLockTarget.mRefIdx > -1) {
        mpLockTarget.mpPtr = nullptr;
    }
    mIsDeletePoint = true;
    mIsLockonTargetNow = false;
    mIsLockonTargetOld = false;
    mpHuman->mpJob06->killAimEffect();
}

void cJob06ProminentSphereShot::move() {
    this->cHmMagicChantCustomShot::move();
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        if (mpHuman->isMaster()) {
            s32 size = jobcon->getPrminentSphereSize();
            nHuman::HM_SKILL_LV t0 = mSkillLv;
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    s32 sizelevel = jobcon->getCS12SizeLevel(size, static_cast<int>(t0) > 5);
                    switch (static_cast<unsigned int>(sizelevel)) {
                        case 0:
                        {
                            if (this->cAction::mRno0 != 2) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(121u, static_cast<const uDDOModel*>(mpHuman), false);
                                if (this->cAction::mRno0 == 2) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(128u, static_cast<const uDDOModel*>(mpHuman), false);
                                }
                            } else {
                                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(128u, static_cast<const uDDOModel*>(mpHuman), false);
                            }
                            break;
                        }
                        case 1:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(122u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 2:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(123u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 3:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(124u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 4:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(125u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 5:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(126u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        case 6:
                        {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(127u, static_cast<const uDDOModel*>(mpHuman), false);
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                }
            }
        }
    } else {
        endAction();
    }
}

void cJob06ProminentSphereShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    cpJob06* jobcon = mpHuman->mpJob06;
    if (jobcon != nullptr) {
        s32 size = jobcon->getPrminentSphereSize();
        s32 t0 = jobcon->getCS12SizeLevel(size, static_cast<int>(mSkillLv) > 5);
        switch (static_cast<unsigned int>(t0)) {
            case 0:
            {
                info->mShotIndex = 0;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 1:
            {
                info->mShotIndex = 1;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 2:
            {
                info->mShotIndex = 2;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 3:
            {
                info->mShotIndex = 3;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 4:
            {
                info->mShotIndex = 4;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 5:
            {
                info->mShotIndex = 5;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            case 6:
            {
                info->mShotIndex = 6;
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
            default:
            {
                const MtVector3& t1 = jobcon->getCS12EffectPos();
                info->mPos.x = t1.x;
                info->mPos.y = t1.y;
                info->mPos.z = t1.z;
                info->mPos.pad_ = 0.0f;
                jobcon->killCS12Effect();
                break;
            }
        }
    } else {
        endAction();
    }
}

MtObject* cJob06IceSpearBegin::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearBegin;
}

void cJob06IceSpearBegin::init() {
    cHmMagicChantCustomBegin::init();
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        if (mpModel->isMyPlayer()) {
            cpInput::unBtnInfo mBtnInfo = mpHuman->mpKeyCommand->getCstmBtnInfoTrg();
            if (mBtnInfo.attack2) {
                mpHuman->mpJob06->setIsPressAttack2(true);
            } else {
                mpHuman->mpJob06->setIsPressAttack2(false);
            }
        }
    }
}

MtObject* cJob06IceSpearShot::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearShot;
}

void cJob06IceSpearShot::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->mpJob06->setCS13LastShotRate(pHu->mpChantCommand->getBounusAtkRate());
        }
    }
    cHmMagicChantCustomShot::preInit();
}

void cJob06IceSpearShot::init() {
    this->cHmMagicChantCustomShot::init();
    mpHuman->getActionRequestPtr()->mEndAction = 4151;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mSkillLv > 5) {
        mpHuman->mpJob06->resetIceRemainingBullets(true);
    } else {
        mpHuman->mpJob06->resetIceRemainingBullets(false);
    }
}

void cJob06IceSpearShot::move() {
    mpModel->mObjStatus |= 0x2001;
    cHmMagicChant<cHumanCustomBase>::move();
    if (mpMagChanPar != nullptr) {
        mIsUseLockon = false;
        if (mpHuman->isMyPlayer()) {
            mpHuman->setCameraExPos(mpModel->getContextInterface().getTargetPos());
        }
        switch (mRno0) {
        case 0:
            mTimer -= mpModel->getDeltaTime();
            if (mTimer <= 0.0f) {
                if (!(mpMagChanPar->mEndType & 2) || mpHuman->isShotDead()) {
                    ++mRno0;
                }
            }
            if (mpHuman->isMyPlayer()) {
                if (mpMagChanPar->mShotCameraNumber != 0xffffffff) {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mShotCameraNumber, mpHuman, false);
                }
            }
            break;
        case 1:
            if (mpHuman->isMyPlayer()) {
                if (mpMagChanPar->mEndCameraNumber != 0xffffffff) {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mEndCameraNumber, mpHuman, false);
                }
            }
            mpModel->getChargeCtrlPtr()->endCharge();
            mpModel->setDDOMotion(1219, false, 0, -1.0f, 0.0f, 1.0f);
            ++mRno0;
            break;
        case 2:
            if (mpHuman->isMyPlayer()) {
                if (mpMagChanPar->mEndCameraNumber != 0xffffffff) {
                    static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(mpMagChanPar->mEndCameraNumber, mpHuman, false);
                }
            }
            magicEnd();
            break;
        }
    }
}

MtObject* cJob06IceSpearShotSpearPre::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearShotSpearPre;
}

void cJob06IceSpearShotSpearPre::init() {
    this->cHmMagicChantCustomPreShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() != 4155) {
        return;
    }
    if (mpHuman->mpJob06->mIceRemainingBullets > 1u) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->setMotionBlendRate(1u, 0.0f);
        mpModel->setDDOMotion(MOT_BASE, 1234u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob06IceSpearShotSpearPre::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    this->cHmMagicChantCustomPreShot::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
    if (pCamera == nullptr) {
        return;
    }
    pCamera->mIsNoCtrlReq = true;
}

void cJob06IceSpearShotSpearPre::final() {
    this->cHmMagicChantCustomPreShot::final();
}

MtObject* cJob06IceSpearShotEnd::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearShotEnd;
}

void cJob06IceSpearShotEnd::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4147u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_13);
    mpHuman->setDDOMotion(MOT_BLEND1, 1232u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BASE, 1233u, false, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getActMgrPtr()->getActionNo() != 4157) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mpHuman->mpJob06->killIceBarrett();
}

void cJob06IceSpearShotEnd::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob06IceSpearShotEnd::final() {
    this->cHumanActBase::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06IceSpearChargeShotSpear::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearChargeShotSpear;
}

void cJob06IceSpearChargeShotSpear::preInit() {
    this->cHmMagicChantCustomShot::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mScale.x);
}

void cJob06IceSpearChargeShotSpear::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    info->mShotIndex = 2;
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        u32 tama = mpHuman->mpJob06->getIceRemainingBullets();
        if (static_cast<f32>(tama) >= mpHuman->getJobAdjustParam(44)) {
            info->mShotIndex = 6;
        } else if (static_cast<f32>(tama) >= mpHuman->getJobAdjustParam(45)) {
            info->mShotIndex = 5;
        } else if (tama >= 2) {
            info->mShotIndex = 4;
        }
    }
    MtVector3 tTarPos = mpModel->getTargetPos();
    if (mpHuman->isMaster() && tTarPos == MtVector3::Zero) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            int isEndDir = 0;
            MtVector3 shotdir = pCamera->getTargetPos() - pCamera->getCameraPos();
            if (mpHuman->getObjCollisionPtr() != nullptr) {
                MtLineSegment sg;
                sg.p0 = pCamera->getCameraPos();
                sg.p1 = sg.p0 + shotdir.normalize() * 1500.0f;
                MtVector3 retpos = MtVector3::Zero;
                MtVector3 retnormalpos = MtVector3::Zero;
                MtTypedStorageArray<cpLockOn::cLockOnTarget, 32> around;
                getLockonAroundTarget(1500.0f, &around);
                if (around.length() > 0) {
                for (u32 i = 0; i < around.length(); i++) {
                    if (around[i] != nullptr && around[i]->getDDOModelOwner() != nullptr && around[i]->getDDOModelOwner()->getObjCollisionPtr() != nullptr) {
                        if (around[i]->getDDOModelOwner()->getObjCollisionPtr()->findIntersect(sg, 4, retpos, retnormalpos)) {
                            shotdir = retpos - info->mPos;
                            if (shotdir.length() > 500.0f) {
                                shotdir = shotdir.normalize();
                                info->mDirection = shotdir;
                                isEndDir = true;
                                break;
                            }
                        }
                    }
                }
                }
            }
            if (!isEndDir) {
                shotdir = pCamera->getTargetPos() - pCamera->getCameraPos();
                shotdir = pCamera->getTargetPos() + shotdir.normalize() * 2000.0f - info->mPos;
                if (shotdir.lengthSq() > 0.001f) {
                    shotdir = shotdir.normalize();
                    info->mDirection = shotdir;
                }
            }
        }
    }
}

void cJob06IceSpearChargeShotSpear::init() {
    this->cHmMagicChantCustomShot::init();
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->mpJob06->mIceRemainingBullets == 1) {
        mpModel->setDDOMotion(MOT_BASE, 1206u, false, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1234u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->mpJob06->decreaseIceRemainingBullets(true);
    mpHuman->mpJob06->killIceBarrett();
}

void cJob06IceSpearChargeShotSpear::move() {
    mpModel->mObjStatus |= 1;
    mpModel->mObjStatus |= 0x2000;
    cHmMagicChant<cHumanCustomBase>::move();
    if (mpMagChanPar != nullptr) {
        mIsUseLockon = false;
        if (mpHuman->isMyPlayer()) {
            mpHuman->setCameraExPos(mpModel->getContextInterface().getTargetPos());
        }
        if (mpHuman->isMyPlayer()) {
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(130, mpHuman, false);
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        if (mpModel->isMyPlayer()) {
            uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
            if (pCamera != nullptr) {
                pCamera->setNoCtrl();
            }
        }
    }
}

MtObject* cJob06IceSpearMode::MyDTI::newInstance() const {
    return new (16u) cJob06IceSpearMode;
}

void cJob06IceSpearMode::preInit() {
    this->cAction::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mScale.x);
}

void cJob06IceSpearMode::paramInit() {
    mLockCameraNo = 107;
    mNonLockCameraNo = 130;
    mLockFollowCameraNo = 108;
    mWaitTopMot = 1220;
    mShotTopMot = 1222;
    mWaitBotMot = 1221;
    mWalkF_BotMot = 1228;
    mWalkB_BotMot = 1229;
    mWalkL_BotMot = 1230;
    mWalkR_BotMot = 1231;
    mShotBotMot = 1223;
    mTurnL_BotMot = 1226;
    mTurnR_BotMot = 1227;
    mShotNum = 3;
    mMoveSpd = 4.0f;
    mShotInterval = 7.0f;
    mShotSeTimer = 100.0f;
    mShotSeCallCount = 100;
}

void cJob06IceSpearMode::init() {
    cHmFreeMagic::init();
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        mpHuman->mpJob06->setIsCanShotIceShot(false);
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        mpHuman->mpJob06->setIsCanShotIceShot(true);
        mpHuman->mpJob06->clearReqKillCS13LandEffect();
    }
    mIsCalledSe = false;
    mIsCanShot = true;
    mIsBeginCharge = false;
    mIsCancelYoyaku = false;
    mIsEndReady = false;
    mIsStopReady = false;
    if (mpModel->isMyPlayer()) {
        cpInput::unBtnInfo mBtnInfo = mpHuman->mpKeyCommand->getCstmBtnInfoTrg();
        bool isAt2 = mBtnInfo.attack2;
        if (mpHuman->getActMgrPtr() != nullptr) {
            if (mpHuman->getActMgrPtr()->getActionNoOld() == nHuman::ACT_JOB06_CUSTOM13_SHOT && mpHuman->mpJob06 != nullptr) {
                isAt2 = mpHuman->mpJob06->getIsPressAttack2();
            }
        }
        if (isAt2) {
            static_cast<sGUIExt*>(sGUI::getInstance())->startTextHud(57, nKeyCustom::KEY_CUSTOM_ATTACK2, true);
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->startTextHud(57, nKeyCustom::KEY_CUSTOM_ATTACK1, true);
        }
        cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
        if (pCharge != nullptr) {
            pCharge->endCharge();
        }
    }
    mIsKeySetting = false;
    if (!sInputManager::getInstance()->isKeySettingEmpty(nKeyCustom::KEY_CUSTOM_CS_DERIVE)) {
        mIsKeySetting = true;
    }
}

void cJob06IceSpearMode::move() {
    cHmFreeMagic::move();
    if (mpMagChanPar == nullptr) {
        return;
    }
    if (mpHuman->isMyPlayer() && !mIsCalledSe) {
        if (mpHuman->getChargeCtrlPtr() != nullptr &&
            mpHuman->getChargeCtrlPtr()->mNowChargeLevel == mpHuman->getChargeCtrlPtr()->mMaxChargeLevel) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                mpHuman->mpMotionSe->getRequest(2), 0x66, mpHuman, mpHuman, -1);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                mpHuman->mpMotionSe->getRequest(2), 0x64, mpHuman, mpHuman, -1);
            mIsCalledSe = true;
        }
    }
    if (mpHuman->checkEnableMenuUIAct()) {
        cpInput::unBtnInfo tbtnInfo;
        tbtnInfo = mpHuman->getInputPtr()->mBtnInfo.trg;
        if (nHumanActUtility::cheakSequence(*mpHuman, 3, 1, MOT_BLEND1)) {
            if (mIsEndReady) {
                mpHuman->getActionRequestPtr()->setEndAction(4154);
                endAction();
            }
            if (mIsStopReady) {
                mpHuman->getActionRequestPtr()->setEndAction(4157);
                endAction();
            }
            if (tbtnInfo.jump) {
                mpHuman->getActionRequestPtr()->setEndAction(4154);
                endAction();
            } else if (tbtnInfo.touch) {
                mpHuman->getActionRequestPtr()->setEndAction(4157);
                endAction();
            }
        }
        if (nHumanActUtility::cheakSequence(*mpHuman, 4, 1, MOT_BLEND1)) {
            if (!mIsEndReady && !mIsStopReady) {
                if (tbtnInfo.jump) {
                    mIsEndReady = true;
                } else if (tbtnInfo.touch) {
                    mIsStopReady = true;
                }
            }
        }
    }
    cContextPlayerInfo* pInfo = mpHuman->getContextPlayerInfo();
    if (pInfo != nullptr) {
        if (pInfo->isStaminaEmpty()) {
            mpHuman->getActionRequestPtr()->setEndAction(29);
            endAction();
        }
    }
    mShotSeTimer += sMain::getInstance()->getDeltaTime();
    if (mpHuman->mpJob06 != nullptr && mpHuman->mpJob06->isExistIceBarrett()) {
        MtVector3 sesetpos;
        mpHuman->mpJob06->getIceBarrettPos(&sesetpos);
        if (static_cast<sSoundExt*>(sSound::getInstance())->mprMagicRequest != nullptr) {
            if ((mShotSeTimer > 15.0f && mShotSeCallCount == 0) ||
                (mShotSeTimer > 19.0f && mShotSeCallCount == 1) ||
                (mShotSeTimer > 23.0f && mShotSeCallCount == 2)) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(
                    mpHuman->mpMotionSe->getRequest(2), 0x67, mpHuman, sesetpos);
                mShotSeCallCount++;
            }
        }
    }
}

void cJob06IceSpearMode::final() {
    this->cHmFreeMagic::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
        }
    }
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getChargeCtrlPtr()->endCharge();
    uHuman* t1 = mpHuman;
    if (!t1->isMaster()) {
        return;
    }
    if (!t1->uDDOModel::mIsPlayer) {
        return;
    }
    sSound* t2 = sSound::getInstance();
    rSoundRequest* t3 = mpHuman->mpMotionSe->getRequest(2u);
    static_cast<sSoundExt*>(t2)->requestSeEx(t3, 100u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
}

void cJob06IceSpearMode::initTop_Wait() {
    this->cHmFreeMagic::initTop_Wait();
    mIsCalledSe = false;
    mIsCanShot = true;
    mIsBeginCharge = false;
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    sSound* t1 = sSound::getInstance();
    static_cast<sSoundExt*>(t1)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
}

__attribute__((weak)) void cJob06IceSpearMode::moveTop_Wait() {
    DDON_STUB("cJob06IceSpearMode::moveTop_Wait")
    /* stub */
}

void cJob06IceSpearMode::finalTop_Wait() {
    this->cHmFreeMagic::finalTop_Wait();
    mIsCancelYoyaku = false;
    if (!mIsBeginCharge) {
        return;
    }
    if (mpModel->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getChargeCtrlPtr()->endCharge();
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    sSound* t1 = sSound::getInstance();
    static_cast<sSoundExt*>(t1)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
}

void cJob06IceSpearMode::initTop_Shot() {
    this->cHmFreeMagic::initTop_Shot();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
            mpHuman->mpJob06->decreaseIceRemainingBullets(false);
        }
    }
    mIsBeginCharge = false;
    mIsCanShot = false;
    mShotSeTimer = 0.0f;
    mShotSeCallCount = 0;
}

bool cJob06IceSpearMode::checkTop_PreShot() {
    bool alreadyshot = cHmFreeMagic::checkTop_PreShot();
    if (mpHuman->isMyPlayer()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isEnableMenuUI()) {
            return false;
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_06 && mpHuman->mpJob06->getIsCanShotIceShot() && mIsBeginCharge) {
        if (mpHuman->getChargeCtrlPtr() != nullptr && !mpHuman->getChargeCtrlPtr()->isChargeComplete() && mpHuman->checkEnableMenuUIAct()) {
            cpInput::unBtnInfo BtnInfo = nHumanActUtility::getSpecifiedCustomBtnInfo(mCustomSkillID, mpHuman);
            cpInput::unBtnInfo tbtnInfo;
            tbtnInfo.raw = ~mpHuman->getInputPtr()->mBtnInfo.on.raw;
            if (sInputManager::getInstance()->getInputMode() == 0) {
                if (BtnInfo.attack1) {
                    if (BtnInfo.attack2) {
                        if (tbtnInfo.attack1 && tbtnInfo.attack2 && tbtnInfo.padTrigger) {
                            return true;
                        }
                    } else {
                        if (tbtnInfo.attack1 && tbtnInfo.padTrigger) {
                            return true;
                        }
                    }
                }
                if (BtnInfo.attack2) {
                    if (BtnInfo.attack1) {
                        if (tbtnInfo.attack1 && tbtnInfo.attack2 && tbtnInfo.padTrigger) {
                            return true;
                        }
                    } else {
                        if (tbtnInfo.attack2 && tbtnInfo.padTrigger) {
                            return true;
                        }
                    }
                }
            } else {
                bool keyflg = false;
                if (mIsKeySetting) {
                    keyflg = true;
                    if (BtnInfo.csDerive0 && tbtnInfo.csDerive0) {
                        keyflg = false;
                    }
                    if (BtnInfo.csDerive1 && tbtnInfo.csDerive1) {
                        keyflg = false;
                    }
                    if (BtnInfo.csDerive2 && tbtnInfo.csDerive2) {
                        keyflg = false;
                    }
                    if (BtnInfo.csDerive3 && tbtnInfo.csDerive3) {
                        keyflg = false;
                    }
                }
                if (tbtnInfo.attack1 && tbtnInfo.attack2 && tbtnInfo.padTrigger && !keyflg) {
                    return true;
                }
            }
        }
    }
    if (mIsCancelYoyaku) {
        mIsCanShot = true;
        mIsCancelYoyaku = false;
        return true;
    }
    return false;
}

__attribute__((weak)) void cJob06IceSpearMode::moveTop_Shot() {
    DDON_STUB("cJob06IceSpearMode::moveTop_Shot")
    /* stub */
}

MtObject* cJob06LightningAnchorShot::MyDTI::newInstance() const {
    return new (16u) cJob06LightningAnchorShot;
}

void cJob06LightningAnchorShot::preInit() {
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_06) {
            pHu->mpJob06->setCS14LastShotRate(pHu->mpChantCommand->getBounusAtkRate());
        }
    }
    cHmMagicChantCustomShot::preInit();
}

void cJob06LightningAnchorShot::ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    mpHuman->mpJob06->initCS14Timer(static_cast<u32>(mSkillLv));
}

MtObject* cJob06AnchorDischargeStart::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorDischargeStart;
}

void cJob06AnchorDischargeStart::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB06_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
    mpModel->setDDOMotion(nHuman::MOT_JOB06_LIGHTNING_LOOP, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getJob() == nHuman::JOB_ID_06) {
        uDDOModel* mod = mpHuman->mpJob06->getCS14Anchor();
        if (mod != nullptr) {
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(mod->getWorldPos() - mpModel->getWorldPos(), *mpModel);
            mpModel->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
        }
    }
}

void cJob06AnchorDischargeStart::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
}

void cJob06AnchorDischargeStart::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06AnchorDischarge::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorDischarge;
}

void cJob06AnchorDischarge::preInit() {
    this->cAction::preInit();
    if (!mpModel->mIsHuman) {
        return;
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) == 0) {
        return;
    }
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 13376)) + 40)) != 6) {
        return;
    }
    uHuman* pHu = reinterpret_cast<uHuman*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpModel) + 12128));
    mpModel->setMgcAdjust(pHu->mScale.z);
}

__attribute__((weak)) void cJob06AnchorDischarge::init() {
    DDON_STUB("cJob06AnchorDischarge::init")
    /* stub */
}

void cJob06AnchorDischarge::move() {
    cHumanCustomBase::move();
    this->mpModel->mObjStatus |= 0x2001;
    if (this->mWallFail) {
        this->mpHuman->getActionRequestPtr()->setEndAction(0x1046);
        this->mpHuman->getActionRequestPtr()->reqEndAction();
        return;
    }
    if (this->mSkillLv >= nHuman::HM_SKILL_LV_06) {
        this->mLightBombTimer += sMain::getInstance()->getDeltaTime();
        if (this->mLightBombTimer >= this->mLightBombTimerMax) {
            if (!this->mIsPutBombCol) {
                uDDOModel* mod = this->mpHuman->mpJob06->getCS14Anchor();
                if (mod != nullptr) {
                    cHitNode* lightBombNode = this->mpHuman->getObjCollisionPtr()->createNodeFromIndex(2, 9, false, 0xffffffff);
                    if (lightBombNode != nullptr) {
                        MtMatrix mat;
                        mat.setTranslate(mod->getWorldPos());
                        lightBombNode->mWmat = mat;
                        lightBombNode->setAttackParamFromAttackNo(9);
                        this->mIsPutBombCol = true;
                        this->mLightBombDispCount = 0.0f;
                    }
                }
            } else {
                this->mLightBombDispCount += sMain::getInstance()->getDeltaTime();
                if (this->mLightBombDispCount >= this->mLightBombDispCountMax) {
                    this->mpHuman->getObjCollisionPtr()->killNode(2, 9);
                    this->mLightBombTimer = 0.0f;
                    this->mLightBombDispCount = 0.0f;
                    this->mIsPutBombCol = false;
                }
            }
        }
    }
    if (this->mpHuman->isMyPlayer()) {
        this->mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 19, this->mSkillLv, false);
    }
    if (this->mpHuman->getJob() == nHuman::JOB_ID_06) {
        this->mpHuman->mpJob06->decreaseCS14Timer();
        if (this->mpHuman->mpJob06->getCS14Timer() < 0.0f) {
            this->mpHuman->getActionRequestPtr()->setEndAction(0x1044);
            this->mpHuman->getActionRequestPtr()->reqEndAction();
            this->mpHuman->mpJob06->killCS14Shl();
            return;
        }
        if (!this->mpHuman->mpJob06->isExistAnchor() || !this->mpHuman->mpJob06->isCS14Range()) {
            this->mpHuman->getActionRequestPtr()->setEndAction(0x1044);
            this->mpHuman->getActionRequestPtr()->reqEndAction();
            return;
        }
        this->mpHuman->mpJob06->updateChainLight();
    }
}

void cJob06AnchorDischarge::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
    if (mIsPutCol) {
        mIsPutCol = false;
        if (static_cast<int>(mSkillLv) > 5) {
            mpHuman->getObjCollisionPtr()->killNode(2u, 5u);
        } else {
            mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
        }
    }
    if (static_cast<int>(mSkillLv) > 5) {
        mpHuman->getObjCollisionPtr()->killNode(2u, 7u);
    }
    if (!mIsPutBombCol) {
        mpHuman->getObjCollisionPtr()->killNode(2u, 3u);
        sSound* t0 = sSound::getInstance();
        static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
        if (mpHuman->mpContextPlayerInfo == nullptr) {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                if (t1->mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                }
            }
        } else {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            } else {
                mpHuman->mpJob06->finishChainLight();
                mpHuman->mpJob06->finishAnchorLightning();
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            }
        }
    } else {
        mpHuman->getObjCollisionPtr()->killNode(2u, 9u);
        mpHuman->getObjCollisionPtr()->killNode(2u, 3u);
        sSound* t0 = sSound::getInstance();
        static_cast<sSoundExt*>(t0)->requestSeEx(mpHuman->mpMotionSe->getRequest(2u), 100u, static_cast<MtObject*>(mpHuman));
        if (mpHuman->mpContextPlayerInfo == nullptr) {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                if (t1->mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                }
            }
        } else {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            } else {
                mpHuman->mpJob06->finishChainLight();
                mpHuman->mpJob06->finishAnchorLightning();
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    if (t1->mIsPlayer) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
                    }
                }
            }
        }
    }
}

MtObject* cJob06AnchorDischargeEnd::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorDischargeEnd;
}

void cJob06AnchorDischargeEnd::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4158u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
    mpModel->setDDOMotion(MOT_BASE, 1161u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 6) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() != 4165) {
        return;
    }
    mpHuman->mpJob06->killCS14Shl();
}

void cJob06AnchorDischargeEnd::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob06AnchorDischargeEnd::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

MtObject* cJob06AnchorFailed::MyDTI::newInstance() const {
    return new (16u) cJob06AnchorFailed;
}

void cJob06AnchorFailed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4158u);
    setCstmResource(nHuman::CUSTOM_SKILL_ID_14);
    mpModel->setDDOMotion(MOT_BASE, 1162u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob06AnchorFailed::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob06AnchorFailed::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionList();
}

const MtDTI& cJob06ProminentSphereNextChant::getDTI() const {
    return cJob06ProminentSphereNextChant::DTI;
}

const MtDTI& cJob06ProminentSphereControlSphere::getDTI() const {
    return cJob06ProminentSphereControlSphere::DTI;
}

const MtDTI& cJob06ProminentSpherePreShot::getDTI() const {
    return cJob06ProminentSpherePreShot::DTI;
}

const MtDTI& cJob06IceSpearShotSpearPre::getDTI() const {
    return cJob06IceSpearShotSpearPre::DTI;
}

const MtDTI& cJob06AnchorDischargeStart::getDTI() const {
    return cJob06AnchorDischargeStart::DTI;
}

const MtDTI& cJob06AnchorDischarge::getDTI() const {
    return cJob06AnchorDischarge::DTI;
}

const MtDTI& cJob06AnchorDischargeEnd::getDTI() const {
    return cJob06AnchorDischargeEnd::DTI;
}

const MtDTI& cJob06AnchorFailed::getDTI() const {
    return cJob06AnchorFailed::DTI;
}

const MtDTI& cJob06ChantClimbEnemyAttack::getDTI() const {
    return cJob06ChantClimbEnemyAttack::DTI;
}

const MtDTI& cJob06PreClimbEnemyAttack::getDTI() const {
    return cJob06PreClimbEnemyAttack::DTI;
}

const MtDTI& cJob06ClimbEnemyAttack::getDTI() const {
    return cJob06ClimbEnemyAttack::DTI;
}

const MtDTI& cJob06ClimbEnemyAttackCancel::getDTI() const {
    return cJob06ClimbEnemyAttackCancel::DTI;
}

const MtDTI& cJob06BackStep::getDTI() const {
    return cJob06BackStep::DTI;
}

const MtDTI& cJob06Floating::getDTI() const {
    return cJob06Floating::DTI;
}

const MtDTI& cJob06FireBreath::getDTI() const {
    return cJob06FireBreath::DTI;
}

const MtDTI& cJob06FireBreathLv2::getDTI() const {
    return cJob06FireBreathLv2::DTI;
}

const MtDTI& cJob06BlackHizePreShot::getDTI() const {
    return cJob06BlackHizePreShot::DTI;
}

const MtDTI& cJob06BlackHizeShot::getDTI() const {
    return cJob06BlackHizeShot::DTI;
}

const MtDTI& cJob06FrameWall::getDTI() const {
    return cJob06FrameWall::DTI;
}

const MtDTI& cJob06MeteorFallBegin::getDTI() const {
    return cJob06MeteorFallBegin::DTI;
}

const MtDTI& cJob06MeteorFallNextBegin::getDTI() const {
    return cJob06MeteorFallNextBegin::DTI;
}

const MtDTI& cJob06MeteorFallPreShot::getDTI() const {
    return cJob06MeteorFallPreShot::DTI;
}

const MtDTI& cJob06MeteorFallShot::getDTI() const {
    return cJob06MeteorFallShot::DTI;
}

const MtDTI& cJob06BlackZoneShot::getDTI() const {
    return cJob06BlackZoneShot::DTI;
}

const MtDTI& cJob06BlizzardArrowBegin::getDTI() const {
    return cJob06BlizzardArrowBegin::DTI;
}

const MtDTI& cJob06BlizzardArrowNextBegin::getDTI() const {
    return cJob06BlizzardArrowNextBegin::DTI;
}

const MtDTI& cJob06BlizzardArrowShot::getDTI() const {
    return cJob06BlizzardArrowShot::DTI;
}

const MtDTI& cJob06ProminentSphereBegin::getDTI() const {
    return cJob06ProminentSphereBegin::DTI;
}

const MtDTI& cJob06ProminentSphereShot::getDTI() const {
    return cJob06ProminentSphereShot::DTI;
}

const MtDTI& cJob06IceSpearBegin::getDTI() const {
    return cJob06IceSpearBegin::DTI;
}

const MtDTI& cJob06IceSpearShot::getDTI() const {
    return cJob06IceSpearShot::DTI;
}

const MtDTI& cJob06IceSpearShotEnd::getDTI() const {
    return cJob06IceSpearShotEnd::DTI;
}

const MtDTI& cJob06IceSpearChargeShotSpear::getDTI() const {
    return cJob06IceSpearChargeShotSpear::DTI;
}

const MtDTI& cJob06IceSpearMode::getDTI() const {
    return cJob06IceSpearMode::DTI;
}

const MtDTI& cJob06LightningAnchorShot::getDTI() const {
    return cJob06LightningAnchorShot::DTI;
}

inline cJob06ChantClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ChantClimbEnemyAttack::MyDTI cJob06ChantClimbEnemyAttack::DTI("cJob06ChantClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob06PreClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06PreClimbEnemyAttack::MyDTI cJob06PreClimbEnemyAttack::DTI("cJob06PreClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob06ClimbEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ClimbEnemyAttack::MyDTI cJob06ClimbEnemyAttack::DTI("cJob06ClimbEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob06ClimbEnemyAttackCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ClimbEnemyAttackCancel::MyDTI cJob06ClimbEnemyAttackCancel::DTI("cJob06ClimbEnemyAttackCancel", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob06BackStep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BackStep::MyDTI cJob06BackStep::DTI("cJob06BackStep", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cJob06Floating::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06Floating::MyDTI cJob06Floating::DTI("cJob06Floating", &::cHumanActBase::DTI, 104ul, 0u, 0u);

inline cJob06FireBreath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06FireBreath::MyDTI cJob06FireBreath::DTI("cJob06FireBreath", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06FireBreathLv2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06FireBreathLv2::MyDTI cJob06FireBreathLv2::DTI("cJob06FireBreathLv2", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06BlackHizePreShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlackHizePreShot::MyDTI cJob06BlackHizePreShot::DTI("cJob06BlackHizePreShot", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06BlackHizeShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlackHizeShot::MyDTI cJob06BlackHizeShot::DTI("cJob06BlackHizeShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06FrameWall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06FrameWall::MyDTI cJob06FrameWall::DTI("cJob06FrameWall", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06MeteorFallBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallBegin::MyDTI cJob06MeteorFallBegin::DTI("cJob06MeteorFallBegin", &::cHmMagicChantCustomBegin::DTI, 208ul, 0u, 0u);

inline cJob06MeteorFallNextBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallNextBegin::MyDTI cJob06MeteorFallNextBegin::DTI("cJob06MeteorFallNextBegin", &::cHmMagicChantCustomNextChant::DTI, 208ul, 0u, 0u);

inline cJob06MeteorFallPreShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallPreShot::MyDTI cJob06MeteorFallPreShot::DTI("cJob06MeteorFallPreShot", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06MeteorFallShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06MeteorFallShot::MyDTI cJob06MeteorFallShot::DTI("cJob06MeteorFallShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06BlackZoneShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlackZoneShot::MyDTI cJob06BlackZoneShot::DTI("cJob06BlackZoneShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06BlizzardArrowBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlizzardArrowBegin::MyDTI cJob06BlizzardArrowBegin::DTI("cJob06BlizzardArrowBegin", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob06BlizzardArrowNextBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlizzardArrowNextBegin::MyDTI cJob06BlizzardArrowNextBegin::DTI("cJob06BlizzardArrowNextBegin", &::cHmMagicChantCustomNextChant::DTI, 192ul, 0u, 0u);

inline cJob06BlizzardArrowShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06BlizzardArrowShot::MyDTI cJob06BlizzardArrowShot::DTI("cJob06BlizzardArrowShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06ProminentSphereBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSphereBegin::MyDTI cJob06ProminentSphereBegin::DTI("cJob06ProminentSphereBegin", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob06ProminentSphereNextChant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSphereNextChant::MyDTI cJob06ProminentSphereNextChant::DTI("cJob06ProminentSphereNextChant", &::cHmMagicChantCustomNextChant::DTI, 208ul, 0u, 0u);

inline cJob06ProminentSpherePreShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSpherePreShot::MyDTI cJob06ProminentSpherePreShot::DTI("cJob06ProminentSpherePreShot", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06ProminentSphereShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06ProminentSphereShot::MyDTI cJob06ProminentSphereShot::DTI("cJob06ProminentSphereShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearBegin::MyDTI cJob06IceSpearBegin::DTI("cJob06IceSpearBegin", &::cHmMagicChantCustomBegin::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearShot::MyDTI cJob06IceSpearShot::DTI("cJob06IceSpearShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearShotSpearPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearShotSpearPre::MyDTI cJob06IceSpearShotSpearPre::DTI("cJob06IceSpearShotSpearPre", &::cHmMagicChantCustomPreShot::DTI, 224ul, 0u, 0u);

inline cJob06IceSpearShotEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearShotEnd::MyDTI cJob06IceSpearShotEnd::DTI("cJob06IceSpearShotEnd", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob06IceSpearChargeShotSpear::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearChargeShotSpear::MyDTI cJob06IceSpearChargeShotSpear::DTI("cJob06IceSpearChargeShotSpear", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06IceSpearMode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06IceSpearMode::MyDTI cJob06IceSpearMode::DTI("cJob06IceSpearMode", &::cHmFreeMagic::DTI, 416ul, 0u, 0u);

inline cJob06LightningAnchorShot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06LightningAnchorShot::MyDTI cJob06LightningAnchorShot::DTI("cJob06LightningAnchorShot", &::cHmMagicChantCustomShot::DTI, 192ul, 0u, 0u);

inline cJob06AnchorDischargeStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorDischargeStart::MyDTI cJob06AnchorDischargeStart::DTI("cJob06AnchorDischargeStart", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob06AnchorDischarge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorDischarge::MyDTI cJob06AnchorDischarge::DTI("cJob06AnchorDischarge", &::cHumanCustomBase::DTI, 96ul, 0u, 0u);

inline cJob06AnchorDischargeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorDischargeEnd::MyDTI cJob06AnchorDischargeEnd::DTI("cJob06AnchorDischargeEnd", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob06AnchorFailed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob06AnchorFailed::MyDTI cJob06AnchorFailed::DTI("cJob06AnchorFailed", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

