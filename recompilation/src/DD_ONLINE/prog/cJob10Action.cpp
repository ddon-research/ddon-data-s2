// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cJob10Action.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cActList.h"
#include "cAction.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cHumanActId.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cStaminaCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpInput.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpRotateCtrl.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpjob10.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sLockOnManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cJob010Custom01AirStrike::getDTI() const {
    return cJob010Custom01AirStrike::DTI;
}

void cJob010Custom01AirStrike::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpModel->getActionRequestPtr()->mEndAction = 25;
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    }
    mIsDispShl = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    mpHuman->mpJob10->setJob10Motion(1129u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mIsOnJumpParam = false;
}

__attribute__((weak)) void cJob010Custom01AirStrike::move() {
    DDON_STUB("cJob010Custom01AirStrike::move")
    /* stub */
}

void cJob010Custom01AirStrike::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob010Custom01AirStrike::MyDTI::newInstance() const {
    return new (16u) cJob010Custom01AirStrike;
}

const MtDTI& cJob010Custom01MoreJump::getDTI() const {
    return cJob010Custom01MoreJump::DTI;
}

void cJob010Custom01MoreJump::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
        mpModel->getActionRequestPtr()->mEndAction = 25;
    }
    mpHuman->mpJob10->setJob10Motion(1130u, false, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mIsOnJumpParam = false;
    mJumpParamCtrl.addInitialize(mpHuman, 1u, 11u, true);
}

void cJob010Custom01MoreJump::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    if (!mIsOnJumpParam) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mLandAction = 4098;
            }
            mIsOnJumpParam = true;
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob010Custom01MoreJump::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob010Custom01MoreJump::MyDTI::newInstance() const {
    return new (16u) cJob010Custom01MoreJump;
}

const MtDTI& cJob10ActCustom01::getDTI() const {
    return cJob10ActCustom01::DTI;
}

void cJob10ActCustom01::init() {
    cHumanActBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM01;
    mCustomSkillID = cHumanActId::getCustomSkillId(ActNo, mpHuman->getJob());
    mSkillLv = mpHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, mpHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
    if (isCustomSKillBuildUp()) {
        mpHuman->setIsCanNextCustmSkillLevel(true);
    }
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    u32 motNo = nHuman::MOT_JOB10_CS01_BEGIN;
    mpHuman->mpJob10->setJob10Motion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    mIsHorming = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
}

void cJob10ActCustom01::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (isActionMotionEnd(MOT_BASE)) {
        mpModel->getActionRequestPtr()->mEndAction = 4097;
        endAction();
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mIsHorming) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        f32 t0 = mpHuman->getJobAdjustParam(44u);
        f32 angle = nHumanActUtility::getAttackAngleY4(*mpHuman, 0.7853982f);
        mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t0);
        mIsHorming = true;
    }
}

void cJob10ActCustom01::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10ActCustom01::MyDTI::newInstance() const {
    return new (16u) cJob10ActCustom01;
}

const MtDTI& cJob10ActCustom01Jump::getDTI() const {
    return cJob10ActCustom01Jump::DTI;
}

void cJob10ActCustom01Jump::init() {
    this->cHumanActBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t4 = mpHuman;
    nHuman::CUSTOM_SKILL_ENUM t5 = mCustomSkillID;
    t4->setCstmMotionListJobBank2(t5);
    uHuman* t6 = mpHuman;
    cpJob10* t7 = t6->mpJob10;
    float t8 = -1.0f;
    float t9 = 1.0f;
    t7->setJob10Motion(1126u, true, 0u, t8, 0.0f, t9);
    uHuman* t11 = mpHuman;
    nHuman::HM_SKILL_LV t12 = mSkillLv;
    if (static_cast<int>(t12) > 5) {
        mJumpParamCtrl.initialize(t11, 1u, 8u, true);
        uDDOModel* t14 = mpModel;
        cpActionRequest* t15 = t14->getActionRequestPtr();
    } else {
        mJumpParamCtrl.initialize(t11, 1u, 5u, true);
        uDDOModel* t14 = mpModel;
        cpActionRequest* t15 = t14->getActionRequestPtr();
    }
    mpModel->getActionRequestPtr()->mEndAction = 25;
    mpModel->getActionRequestPtr()->mLandAction = 4098;
}

void cJob10ActCustom01Jump::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    mpHuman->mIsFallSpeedLimitEnable = false;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10ActCustom01Jump::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10ActCustom01Jump::MyDTI::newInstance() const {
    return new (16u) cJob10ActCustom01Jump;
}

const MtDTI& cJob10ActCustom01Land::getDTI() const {
    return cJob10ActCustom01Land::DTI;
}

void cJob10ActCustom01Land::init() {
    this->cHumanActBase::init();
    getCustomSkillIDAndLevelFromActNo(4096u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    mpHuman->mpJob10->setJob10Motion(1128u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
}

void cJob10ActCustom01Land::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10ActCustom01Land::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10ActCustom01Land::MyDTI::newInstance() const {
    return new (16u) cJob10ActCustom01Land;
}

const MtDTI& cJob10AirAttackL::getDTI() const {
    return cJob10AirAttackL::DTI;
}

void cJob10AirAttackL::init() {
    this->cHumanActBase::init();
    mIsFall = false;
    mIsOnJumpParam = false;
    mpHuman->mpJob10->setJob10Motion(1050u, true, 0u, 5.0f, 0.0f, 1.0f);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob10AirAttackL::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    mpHuman->mIsFallSpeedLimitEnable = false;
    bool t0 = mIsOnJumpParam;
    s32 t1 = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
    if (t0) {
        if (t1 > 1) {
            if (!mIsFall) {
                mJumpParamCtrl.initializeG(mpHuman, 1u, 2u);
                mpHuman->getActionRequestPtr()->mLandAction = 8201;
                mIsFall = true;
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (t1 > 0) {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 1u);
            mIsOnJumpParam = true;
        }
    }
}

void cJob10AirAttackL::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AirAttackL::MyDTI::newInstance() const {
    return new (16u) cJob10AirAttackL;
}

const MtDTI& cJob10AirAttackLLand::getDTI() const {
    return cJob10AirAttackLLand::DTI;
}

__attribute__((weak)) void cJob10AirAttackLLand::init() {
    DDON_STUB("cJob10AirAttackLLand::init")
    /* stub */
}

void cJob10AirAttackLLand::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10AirAttackLLand::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AirAttackLLand::MyDTI::newInstance() const {
    return new (16u) cJob10AirAttackLLand;
}

const MtDTI& cJob10AirAttackS::getDTI() const {
    return cJob10AirAttackS::DTI;
}

void cJob10AirAttackS::init() {
    this->cHumanActBase::init();
    mIsOnJumpParam = false;
    mpHuman->mpJob10->setJob10Motion(1049u, true, 0u, 5.0f, 0.0f, 1.0f);
    mIsCanLand = false;
    mpHuman->getActionRequestPtr()->mEndAction = 25;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 10u);
}

void cJob10AirAttackS::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    if (mIsOnJumpParam) {
        mJumpParamCtrl.updateParam(mpHuman);
    } else {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 0u);
            mIsOnJumpParam = true;
        }
    }
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!mIsCanLand) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
            mIsCanLand = true;
        }
    }
    mpHuman->mIsLandActJudge = true;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10AirAttackS::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AirAttackS::MyDTI::newInstance() const {
    return new (16u) cJob10AirAttackS;
}

const MtDTI& cJob10AirSupportAct::getDTI() const {
    return cJob10AirSupportAct::DTI;
}

void cJob10AirSupportAct::init() {
    this->cJob10NormalAttackBase::init();
    u32 motNo = nHuman::MOT_JOB10_AIR_SUPPORT;
    if (mpHuman->mpJob10 != nullptr) {
        motNo = mpHuman->mpJob10->convertBoostMotNo(motNo);
        mpHuman->mpJob10->SetNSTimer();
    }
    mpModel->setDDOMotion(motNo, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->addShlDeleteBit(2);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpModel->getWorldPos() + nDDOMath::alignVectorXZ(MtVector3(30.0f, 150.0f, 100.0f), mpHuman->mQuat.getDirection());
    info.mDirection = mpModel->mQuat.getDirection();
    info.mShotGroup = 0;
    info.mShotIndex = 0;
    info.mLockOnIndex = 1;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mpHuman->mpJob10->getBoostMode() == cpJob10::BOOST_MODE_SUPPORT) {
            info.mShotIndex = 11;
        }
    }
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    if (mpHuman->isMyPlayer()) {
        nDDOUtility::requestOnTutorialFlg(100);
    }
}

void cJob10AirSupportAct::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    mpHuman->mIsLandActJudge = true;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10AirSupportAct::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AirSupportAct::MyDTI::newInstance() const {
    return new (16u) cJob10AirSupportAct;
}

const MtDTI& cJob10AirSupportActPre::getDTI() const {
    return cJob10AirSupportActPre::DTI;
}

void cJob10AirSupportActPre::init() {
    this->cHumanActBase::init();
    if (mpHuman->mpJob10 != nullptr) {
        u32 t0 = mpHuman->mpJob10->convertBoostMotNo(1040u);
        mpModel->setDDOMotion(MOT_BASE, t0, true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
        }
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 3u);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1040u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
        }
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 3u);
    }
}

void cJob10AirSupportActPre::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        mpHuman->getActionRequestPtr()->mEndAction = 8205;
        mJumpParamCtrl.initializeY(mpHuman, 1u, 4u);
        endAction();
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob10AirSupportActPre::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AirSupportActPre::MyDTI::newInstance() const {
    return new (16u) cJob10AirSupportActPre;
}

const MtDTI& cJob10AttackS::getDTI() const {
    return cJob10AttackS::DTI;
}

void cJob10AttackS::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    uHuman* t1 = mpHuman;
    cpActionManager* t2 = t1->getActMgrPtr();
    if (t2 != nullptr) {
        const cActParam* pActParam = t2->getActParam();
        if (pActParam != nullptr) {
            u32 t4 = pActParam->getParam0();
            uHuman* t5 = mpHuman;
            cpJob10* t6 = t5->mpJob10;
            if (t6 != nullptr) {
                float t7 = -1.0f;
                float t8 = 1.0f;
                t6->setJob10Motion(t4, true, 0u, t7, 0.0f, t8);
            }
        } else {
            uHuman* t5 = mpHuman;
            cpJob10* t6 = t5->mpJob10;
            if (t6 != nullptr) {
                float t7 = -1.0f;
                float t8 = 1.0f;
                t6->setJob10Motion(0u, true, 0u, t7, 0.0f, t8);
            }
        }
    } else {
        uHuman* t5 = mpHuman;
        cpJob10* t6 = t5->mpJob10;
        if (t6 != nullptr) {
            float t7 = -1.0f;
            float t8 = 1.0f;
            t6->setJob10Motion(0u, true, 0u, t7, 0.0f, t8);
        }
    }
}

void cJob10AttackS::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    u32 nowAct = mpActMgr->getActionNo();
    if (mpHuman->isMaster()) {
        if (nowAct == 8192) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 10u, 1u, MOT_BASE)) {
                f32 t0 = mpHuman->getJobAdjustParam(61u);
                f32 angle = nHumanActUtility::getAttackAngleY4(*mpHuman, 0.7853982f);
                mpHuman->mpRotateCtrl->setFinalAngleY(angle, 0.017453294f * t0);
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endActionNoSend();
                }
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    }
}

void cJob10AttackS::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AttackS::MyDTI::newInstance() const {
    return new (16u) cJob10AttackS;
}

const MtDTI& cJob10AttackSFinish::getDTI() const {
    return cJob10AttackSFinish::DTI;
}

void cJob10AttackSFinish::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    uHuman* t1 = mpHuman;
    cpActionManager* t2 = t1->getActMgrPtr();
    if (t2 != nullptr) {
        const cActParam* pActParam = t2->getActParam();
        if (pActParam != nullptr) {
            u32 t4 = pActParam->getParam0();
            uHuman* t5 = mpHuman;
            cpJob10* t6 = t5->mpJob10;
            if (t6 != nullptr) {
                float t7 = -1.0f;
                float t8 = 1.0f;
                t6->setJob10Motion(t4, true, 0u, t7, 0.0f, t8);
            }
        } else {
            uHuman* t5 = mpHuman;
            cpJob10* t6 = t5->mpJob10;
            if (t6 != nullptr) {
                float t7 = -1.0f;
                float t8 = 1.0f;
                t6->setJob10Motion(0u, true, 0u, t7, 0.0f, t8);
            }
        }
    } else {
        uHuman* t5 = mpHuman;
        cpJob10* t6 = t5->mpJob10;
        if (t6 != nullptr) {
            float t7 = -1.0f;
            float t8 = 1.0f;
            t6->setJob10Motion(0u, true, 0u, t7, 0.0f, t8);
        }
    }
}

void cJob10AttackSFinish::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    mpModel->mObjStatus = mpModel->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob10AttackSFinish::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10AttackSFinish::MyDTI::newInstance() const {
    return new (16u) cJob10AttackSFinish;
}

const MtDTI& cJob10ClimbAttack::getDTI() const {
    return cJob10ClimbAttack::DTI;
}

void cJob10ClimbAttack::preInit() {
    this->cAction::preInit();
}

void cJob10ClimbAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpHuman->mpJob10->setJob10Motion(1064u, true, 0u, 5.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 8207;
    mIsReserve = false;
    mMotionSpeed = 1.0f;
}

__attribute__((weak)) void cJob10ClimbAttack::move() {
    DDON_STUB("cJob10ClimbAttack::move")
    /* stub */
}

void cJob10ClimbAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob10ClimbAttack::MyDTI::newInstance() const {
    return new (16u) cJob10ClimbAttack;
}

const MtDTI& cJob10ClimbAttackEnd::getDTI() const {
    return cJob10ClimbAttackEnd::DTI;
}

void cJob10ClimbAttackEnd::init() {
    this->cHumanActEnemyClimbBase::init();
    mpHuman->mpJob10->setJob10Motion(1067u, true, 0u, 5.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
}

void cJob10ClimbAttackEnd::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8224ul;
    if (checkEscape()) {
        return;
    }
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob10ClimbAttackEnd::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob10ClimbAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob10ClimbAttackEnd;
}

const MtDTI& cJob10Custom02::getDTI() const {
    return cJob10Custom02::DTI;
}

void cJob10Custom02::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4101u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    if (isCustomSKillBuildUp()) {
        mpHuman->mpJob10->setJob10Motion(1135u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->mpJob10->setJob10Motion(1134u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (mpModel->getActMgrPtr()->getActionNo() != 4102) {
        return;
    }
    if (!isCustomSKillBuildUp()) {
        return;
    }
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            mpHuman->requestOutline(12u);
            f32 invincibleTime = mpHuman->getJobAdjustParam(46u);
            nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
            f32 stamina_rate = mpHuman->getJobAdjustParam(47u);
            mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
        } else {
            f32 stamina_rate = mpHuman->getJobAdjustParam(47u);
            mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
        }
    } else {
        f32 stamina_rate = mpHuman->getJobAdjustParam(47u);
        mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
    }
}

void cJob10Custom02::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (mpHuman->isMaster()) {
        if (nHumanActUtility::cheakSequence(*mpHuman, 16u, 1u, MOT_BASE)) {
            f32 t0 = nHumanActUtility::getAttackAngleY(*mpHuman, -1.0f);
            f32 rotspeed = mpHuman->getJobAdjustParam(54u);
            mpHuman->mpRotateCtrl->setFinalAngleY(t0, 0.017453294f * rotspeed);
            mIsRotate = true;
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            if (mIsRotate) {
                mpHuman->mpRotateCtrl->mIsBusy = false;
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        if (mIsRotate) {
            mpHuman->mpRotateCtrl->mIsBusy = false;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob10Custom02::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

__attribute__((weak)) MtObject* cJob10Custom02::MyDTI::newInstance() const {
    DDON_STUB("cJob10Custom02::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob10Custom02Air::getDTI() const {
    return cJob10Custom02Air::DTI;
}

void cJob10Custom02Air::init() {
    // Approximate from the ELF
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4101u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    if (isCustomSKillBuildUp()) {
        mpHuman->mpJob10->setJob10Motion(1137u, true, 1u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->mpJob10->setJob10Motion(1136u, true, 1u, -1.0f, 0.0f, 1.0f);
    }
    if (mpModel->getActMgrPtr()->getActionNo() == 4104) {
        if (isCustomSKillBuildUp()) {
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if (t0->uDDOModel::mIsPlayer) {
                    mpHuman->requestOutline(12u);
                    f32 invincibleTime = mpHuman->getJobAdjustParam(46u);
                    nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
                    f32 stamina_rate = mpHuman->getJobAdjustParam(47u);
                    mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
                    uHuman* t1 = mpHuman;
                    if (t1->getActionRequestPtr() != nullptr) {
                        t1->getActionRequestPtr()->mEndAction = 25;
                        t1->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                    }
                    t1->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 17u);
                    mpHuman->mpJob10->useCs02Air();
                } else {
                    f32 stamina_rate = mpHuman->getJobAdjustParam(47u);
                    mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
                    uHuman* t1 = mpHuman;
                    if (t1->getActionRequestPtr() != nullptr) {
                        t1->getActionRequestPtr()->mEndAction = 25;
                        t1->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                    }
                    t1->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 17u);
                    mpHuman->mpJob10->useCs02Air();
                }
            } else {
                f32 stamina_rate = mpHuman->getJobAdjustParam(47u);
                mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + stamina_rate;
                uHuman* t1 = mpHuman;
                if (t1->getActionRequestPtr() != nullptr) {
                    t1->getActionRequestPtr()->mEndAction = 25;
                    t1->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
                t1->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 17u);
                mpHuman->mpJob10->useCs02Air();
            }
        } else {
            uHuman* t1 = mpHuman;
            if (t1->getActionRequestPtr() != nullptr) {
                t1->getActionRequestPtr()->mEndAction = 25;
                t1->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
            }
            t1->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 17u);
            mpHuman->mpJob10->useCs02Air();
        }
    } else {
        uHuman* t1 = mpHuman;
        if (t1->getActionRequestPtr() != nullptr) {
            t1->getActionRequestPtr()->mEndAction = 25;
            t1->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
        }
        t1->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 17u);
        mpHuman->mpJob10->useCs02Air();
    }
}

__attribute__((weak)) void cJob10Custom02Air::move() {
    DDON_STUB("cJob10Custom02Air::move")
    /* stub */
}

void cJob10Custom02Air::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10Custom02Air::MyDTI::newInstance() const {
    return new (16u) cJob10Custom02Air;
}

const MtDTI& cJob10Custom03::getDTI() const {
    return cJob10Custom03::DTI;
}

void cJob10Custom03::init() {
    cHumanCustomBase::init();
    u32 ActNo = 4105;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    mpHuman->mpJob10->setJob10Motion(1139, true, 0, -1.0f, 0.0f, 1.0f);
    mNowLoopCount = 1;
    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    mBtnInfo = nHumanActUtility::getRendaCustomBtnInfo(mCustomSkillID, mpHuman);
    mFirstRenda = false;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mRendaSucceed = false;
    mIsBoostMot = false;
    if (mpHuman->mpJob10->isBoosting() && mpHuman->mpJob10->getBoostMode() == 1) {
        mIsBoostMot = true;
    }
}

__attribute__((weak)) void cJob10Custom03::move() {
    DDON_STUB("cJob10Custom03::move")
    /* stub */
}

void cJob10Custom03::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
    mpHuman->getInputPtr()->endRendaCheck();
}

__attribute__((weak)) MtObject* cJob10Custom03::MyDTI::newInstance() const {
    DDON_STUB("cJob10Custom03::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob10Custom03End::getDTI() const {
    return cJob10Custom03End::DTI;
}

void cJob10Custom03End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4105u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    mpHuman->mpJob10->setJob10Motion(1140u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob10Custom03End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10Custom03End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10Custom03End::MyDTI::newInstance() const {
    return new (16u) cJob10Custom03End;
}

const MtDTI& cJob10Custom03Finish::getDTI() const {
    return cJob10Custom03Finish::DTI;
}

void cJob10Custom03Finish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4105u);
    setCstmResource(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            u32 t0 = pActParam->getParam0();
            mpModel->getActMgrPtr()->getActionNo();
            mpHuman->mpJob10->setJob10Motion(t0, true, 0u, -1.0f, 0.0f, 1.0f);
            mpModel->setMotionSpeed(0u, 1.0f);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        } else {
            mpModel->getActMgrPtr()->getActionNo();
            mpHuman->mpJob10->setJob10Motion(0u, true, 0u, -1.0f, 0.0f, 1.0f);
            mpModel->setMotionSpeed(0u, 1.0f);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        }
    } else {
        mpModel->getActMgrPtr()->getActionNo();
        mpHuman->mpJob10->setJob10Motion(0u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpModel->setMotionSpeed(0u, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    }
    this->cAction::mRno0 = 0;
    this->cAction::mRno1 = 0;
}

__attribute__((weak)) void cJob10Custom03Finish::move() {
    DDON_STUB("cJob10Custom03Finish::move")
    /* stub */
}

void cJob10Custom03Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10Custom03Finish::MyDTI::newInstance() const {
    return new (16u) cJob10Custom03Finish;
}

const MtDTI& cJob10Custom04::getDTI() const {
    return cJob10Custom04::DTI;
}

__attribute__((weak)) void cJob10Custom04::init() {
    DDON_STUB("cJob10Custom04::init")
    /* stub */
}

__attribute__((weak)) void cJob10Custom04::move() {
    DDON_STUB("cJob10Custom04::move")
    /* stub */
}

void cJob10Custom04::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    if (mpModel->getChargeCtrlPtr() != nullptr) {
        mpModel->getChargeCtrlPtr()->endCharge();
    }
    mpHuman->mCnsTurnUpper.mEnable = false;
    mpHuman->mCnsTurnUpper.mRot.x = MtVector3::Zero.x;
    mpHuman->mCnsTurnUpper.mRot.y = MtVector3::Zero.y;
    mpHuman->mCnsTurnUpper.mRot.z = MtVector3::Zero.z;
    mpHuman->mCnsTurnUpper.mRot.pad_ = 0.0f;
    mpHuman->mCnsTurnUpper.mTurnSpeed = -1.0f;
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDDOMotion(MOT_BLEND2, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->setMotionBlendRate(2u, 0.0f);
    mpHuman->mIsDispAimSight = false;
}

void cJob10Custom04::setMotionOrg(cJob10Custom04::SET_MOTION_TYPE type) {
    u32 mot_up = 1146;
    u32 mot_down = 1147;
    switch (type) {
    case SMT_FRONT:
        mot_up = 1154;
        mot_down = 1155;
        break;
    case SMT_BACK:
        mot_up = 1156;
        mot_down = 1157;
        break;
    case SMT_LEFT:
        mot_up = 1158;
        mot_down = 1159;
        break;
    case SMT_RIGHT:
        mot_up = 1160;
        mot_down = 1161;
        break;
    default:
        break;
    }
    if (mpHuman->getMotionNo(MOT_BASE) != mot_down) {
        mpHuman->setDDOMotion(MOT_BASE, mot_down, true, 1, -1.0f, 0.0f, 1.0f);
        mpHuman->setDDOMotion(MOT_BLEND1, mot_up, true, 1, -1.0f, 0.0f, 1.0f);
        if (type != SMT_WAIT) {
            mpHuman->setDDOMotion(MOT_BLEND2, 0xFFFF, true, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->setMotionBlendRate(MOT_BLEND2, 0.0f);
        }
    }
}

__attribute__((weak)) void cJob10Custom04::moveSubTurnUp() {
    DDON_STUB("cJob10Custom04::moveSubTurnUp")
    /* stub */
}

__attribute__((weak)) void cJob10Custom04::moveSubPos() {
    DDON_STUB("cJob10Custom04::moveSubPos")
    /* stub */
}

void cJob10Custom04::moveSubCharge() {
    // Approximate from the ELF
    if (!mpHuman->isMaster()) {
        return;
    }
    cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
    if (pChargeCtrl == nullptr) {
        return;
    }
    if (this->cAction::mRno1 != 1) {
        if (this->cAction::mRno1 == 0) {
            pChargeCtrl->requestChargeStart();
            this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            u8 t0 = pChargeCtrl->mNowChargeLevel;
            if (mNowChageLevel < t0) {
                sSound* t1 = sSound::getInstance();
                rSoundRequest* t2 = mpHuman->mpMotionSe->getRequest(3u);
                static_cast<sSoundExt*>(t1)->requestSeEx(t2, static_cast<u32>((t0 == 1) ? 105 : 106), static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                mNowChageLevel = t0;
            }
        }
    } else {
        u8 t0 = pChargeCtrl->mNowChargeLevel;
        if (mNowChageLevel < t0) {
            sSound* t1 = sSound::getInstance();
            rSoundRequest* t2 = mpHuman->mpMotionSe->getRequest(3u);
            static_cast<sSoundExt*>(t1)->requestSeEx(t2, static_cast<u32>((t0 == 1) ? 105 : 106), static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
            mNowChageLevel = t0;
        }
    }
}

__attribute__((weak)) void cJob10Custom04::moveSubTurnDown() {
    DDON_STUB("cJob10Custom04::moveSubTurnDown")
    /* stub */
}

__attribute__((weak)) MtObject* cJob10Custom04::MyDTI::newInstance() const {
    DDON_STUB("cJob10Custom04::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob10Custom04Atk::getDTI() const {
    return cJob10Custom04Atk::DTI;
}

void cJob10Custom04Atk::preInit() {
    cAction::preInit();
    if (!mpModel->isHuman()) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    if (pHm == nullptr || pHm->mpJob10 == nullptr) {
        return;
    }
    cContextInterface& con = pHm->getContextInterface();
    if (pHm->isMaster()) {
        f32 rot_x = pHm->mpJob10->getCs04RotX() + 3.14159274f;
        con.setActFreeWork(static_cast<u32>(rot_x * 57.2957764f));
    } else {
        f32 rot_x = con.getActFreeWork() * 0.0174532942f - 3.14159274f;
        pHm->mpJob10->mCustom4RotX = rot_x;
    }
}

__attribute__((weak)) void cJob10Custom04Atk::init() {
    DDON_STUB("cJob10Custom04Atk::init")
    /* stub */
}

__attribute__((weak)) void cJob10Custom04Atk::move() {
    DDON_STUB("cJob10Custom04Atk::move")
    /* stub */
}

void cJob10Custom04Atk::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob10Custom04Atk::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

__attribute__((weak)) void cJob10Custom04Atk::calcTargetPos() {
    DDON_STUB("cJob10Custom04Atk::calcTargetPos")
    /* stub */
}

__attribute__((weak)) MtObject* cJob10Custom04Atk::MyDTI::newInstance() const {
    DDON_STUB("cJob10Custom04Atk::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob10Custom05::getDTI() const {
    return cJob10Custom05::DTI;
}

void cJob10Custom05::init() {
    this->cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM05;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB10_CS05_SHOT, false, 0, -1.0f, 0.0f, 1.0f);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpModel->getWorldPos() + nDDOMath::alignVectorXZ(MtVector3(30.0f, 0.0f, 150.0f), mpHuman->mQuat.getDirection());
    info.mDirection = mpHuman->mQuat.getDirection();
    info.mShotGroup = 6;
    info.mShotIndex = 0;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        info.mShotIndex = 25;
    }
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        mpHuman->mpJob10->setInitCS05();
    }
}

void cJob10Custom05::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10Custom05::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom05::MyDTI::newInstance() const {
    return new (16u) cJob10Custom05;
}

const MtDTI& cJob10Custom05Fire::getDTI() const {
    return cJob10Custom05Fire::DTI;
}

void cJob10Custom05Fire::init() {
    this->cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM05;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB10_CS05_FIRE, false, 0, -1.0f, 0.0f, 1.0f);
    bool isLv6 = false;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        isLv6 = true;
    }
    mCallingCam = true;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mpHuman->mpJob10->isExistImpactForce()) {
            MtVector3 pos = mpHuman->mpJob10->getImpactForcePos(false);
            MtVector3 mypos = mpHuman->mPos;
            if (pos == MtVector3::Zero) {
                pos = mpHuman->mpJob10->getImpactForcePos(true);
            }
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pos - mpModel->getWorldPos(), *mpModel);
            mpHuman->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
            MtVector3 mydir = mpModel->mQuat.getDirection();
            uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCam != nullptr) {
                mydir = nDDOMath::normalizeOwnerXZ(pCam->getTargetPos() - pCam->getCameraPos(), *mpModel);
            }
            if (mpHuman->isMyPlayer() && MtMath::absf(nDDOMath::calcAngleSign(dir, mydir, MtVector3::AxisY)) > mpHuman->getJobAdjustParam(75) * 0.0174532942f) {
                mCallingCam = false;
            }
            if (pos != MtVector3::Zero && mpHuman->isMyPlayer()) {
                if (nDDOMath::getLengthXZ(pos, mypos) > mpHuman->getJobAdjustParam(74)) {
                    mCallingCam = false;
                }
            }
        }
        mpHuman->mpJob10->reqCS05Explosion(isLv6);
    }
}

void cJob10Custom05Fire::move() {
    this->cHumanCustomBase::move();
    uHuman* t0 = mpHuman;
    t0->mObjStatus = t0->mObjStatus | 8193ul;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
                if (mCallingCam) {
                    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                    if (pCam != nullptr) {
                        if (pCam->mPresetNo == 3) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(50u, mpModel, false);
                        } else {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(48u, mpModel, false);
                        }
                    } else {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(48u, mpModel, false);
                    }
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                } else {
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob10Custom05Fire::final() {
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
            if (mpHuman->mpJob10->mIsReqDeleteCS05) {
                if (mpHuman->mpJob10->mCS05DleteTimer > 0.0f) {
                    mpHuman->mpJob10->mCS05DleteTimer = 0.0f;
                }
            }
        }
    }
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom05Fire::MyDTI::newInstance() const {
    return new (16u) cJob10Custom05Fire;
}

const MtDTI& cJob10Custom05FireAir::getDTI() const {
    return cJob10Custom05FireAir::DTI;
}

void cJob10Custom05FireAir::init() {
    this->cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM05;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB10_CS05_FIRE_AIR, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mIsjumped = false;
    mCallingCam = true;
    bool isLv6 = false;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        isLv6 = true;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mpHuman->mpJob10->isExistImpactForce()) {
            MtVector3 pos = mpHuman->mpJob10->getImpactForcePos(false);
            MtVector3 mypos = mpHuman->mPos;
            if (pos == MtVector3::Zero) {
                pos = mpHuman->mpJob10->getImpactForcePos(true);
            }
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pos - mpModel->getWorldPos(), *mpModel);
            mpHuman->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
            MtVector3 mydir = mpModel->mQuat.getDirection();
            uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCam != nullptr) {
                mydir = nDDOMath::normalizeOwnerXZ(pCam->getTargetPos() - pCam->getCameraPos(), *mpModel);
            }
            if (mpHuman->isMyPlayer() && MtMath::absf(nDDOMath::calcAngleSign(dir, mydir, MtVector3::AxisY)) > mpHuman->getJobAdjustParam(75) * 0.0174532942f) {
                mCallingCam = false;
            }
            if (pos != MtVector3::Zero && mpHuman->isMyPlayer()) {
                if (nDDOMath::getLengthXZ(pos, mypos) > mpHuman->getJobAdjustParam(74)) {
                    mCallingCam = false;
                }
            }
        }
        mpHuman->mpJob10->reqCS05Explosion(isLv6);
    }
}

void cJob10Custom05FireAir::move() {
    this->cHumanCustomBase::move();
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
                if (mCallingCam) {
                    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                    if (pCam != nullptr) {
                        if (pCam->mPresetNo == 3) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(51u, mpModel, false);
                        } else {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(49u, mpModel, false);
                        }
                    } else {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(49u, mpModel, false);
                    }
                    if (!mIsjumped) {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                            mJumpParamCtrl.initializeY(mpHuman, 1u, 17u);
                            mIsjumped = true;
                            mJumpParamCtrl.updateParam(mpHuman);
                            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                        } else {
                            if (mIsjumped) {
                                mJumpParamCtrl.updateParam(mpHuman);
                                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                            }
                        }
                    } else {
                        mJumpParamCtrl.updateParam(mpHuman);
                        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                    }
                    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
                    mpHuman->mIsLandActJudge = true;
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                } else {
                    if (!mIsjumped) {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                            mJumpParamCtrl.initializeY(mpHuman, 1u, 17u);
                            mIsjumped = true;
                            mJumpParamCtrl.updateParam(mpHuman);
                            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                        } else {
                            if (mIsjumped) {
                                mJumpParamCtrl.updateParam(mpHuman);
                                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                            }
                        }
                    } else {
                        mJumpParamCtrl.updateParam(mpHuman);
                        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                    }
                    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
                    mpHuman->mIsLandActJudge = true;
                    if (isActionMotionEnd(MOT_BASE)) {
                        endAction();
                    }
                }
            } else {
                if (!mIsjumped) {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                        mJumpParamCtrl.initializeY(mpHuman, 1u, 17u);
                        mIsjumped = true;
                        mJumpParamCtrl.updateParam(mpHuman);
                        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                    } else {
                        if (mIsjumped) {
                            mJumpParamCtrl.updateParam(mpHuman);
                            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                        }
                    }
                } else {
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                }
                mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
                mpHuman->mIsLandActJudge = true;
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                }
            }
        } else {
            if (!mIsjumped) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                    mJumpParamCtrl.initializeY(mpHuman, 1u, 17u);
                    mIsjumped = true;
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                } else {
                    if (mIsjumped) {
                        mJumpParamCtrl.updateParam(mpHuman);
                        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                    }
                }
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
            mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
            mpHuman->mIsLandActJudge = true;
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        if (!mIsjumped) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                mJumpParamCtrl.initializeY(mpHuman, 1u, 17u);
                mIsjumped = true;
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                if (mIsjumped) {
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                }
            }
        } else {
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
        mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
        mpHuman->mIsLandActJudge = true;
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

void cJob10Custom05FireAir::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom05FireAir::MyDTI::newInstance() const {
    return new (16u) cJob10Custom05FireAir;
}

const MtDTI& cJob10Custom05FireAirPre::getDTI() const {
    return cJob10Custom05FireAirPre::DTI;
}

void cJob10Custom05FireAirPre::init() {
    this->cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM05;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB10_CS05_FIRE_AIR, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mIsHitMax = false;
    mCallingCam = true;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mpHuman->mpJob10->isExistImpactForce()) {
            MtVector3 pos = mpHuman->mpJob10->getImpactForcePos(false);
            MtVector3 mypos = mpHuman->mPos;
            if (pos == MtVector3::Zero) {
                pos = mpHuman->mpJob10->getImpactForcePos(true);
            }
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pos - mpModel->getWorldPos(), *mpModel);
            mpHuman->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
            MtVector3 mydir = mpModel->mQuat.getDirection();
            uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCam != nullptr) {
                mydir = nDDOMath::normalizeOwnerXZ(pCam->getTargetPos() - pCam->getCameraPos(), *mpModel);
            }
            if (mpHuman->isMyPlayer() && MtMath::absf(nDDOMath::calcAngleSign(dir, mydir, MtVector3::AxisY)) > mpHuman->getJobAdjustParam(75) * 0.0174532942f) {
                mCallingCam = false;
            }
            if (pos != MtVector3::Zero && mpHuman->isMyPlayer()) {
                if (nDDOMath::getLengthXZ(pos, mypos) > mpHuman->getJobAdjustParam(74)) {
                    mCallingCam = false;
                }
            }
        }
        if (mpHuman->mpJob10->isExistImpactForce()) {
            MtVector3 pos;
            mIsHitMax = true;
            pos = mpHuman->mpJob10->getImpactForcePos(true);
            if (pos == MtVector3::Zero) {
                mIsHitMax = false;
            }
        }
    }
    mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 17);
}

void cJob10Custom05FireAirPre::move() {
    this->cHumanCustomBase::move();
    uHuman* t0 = mpHuman;
    t0->mObjStatus = t0->mObjStatus | 8194ul;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
                if (mCallingCam) {
                    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                    if (pCam != nullptr) {
                        if (pCam->mPresetNo == 3) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(51u, mpModel, false);
                        } else {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(49u, mpModel, false);
                        }
                    } else {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(49u, mpModel, false);
                    }
                    if (mpHuman->isMaster()) {
                        if (!mIsHitMax) {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                                setEndAction(4119u);
                                endAction();
                            }
                        } else {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                                setEndAction(4119u);
                                endAction();
                            }
                        }
                    }
                    mpHuman->mIsLandActJudge = true;
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                } else {
                    if (mpHuman->isMaster()) {
                        if (!mIsHitMax) {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                                setEndAction(4119u);
                                endAction();
                            }
                        } else {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                                setEndAction(4119u);
                                endAction();
                            }
                        }
                    }
                    mpHuman->mIsLandActJudge = true;
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                }
            } else {
                if (mpHuman->isMaster()) {
                    if (!mIsHitMax) {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                            setEndAction(4119u);
                            endAction();
                        }
                    } else {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                            setEndAction(4119u);
                            endAction();
                        }
                    }
                }
                mpHuman->mIsLandActJudge = true;
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        } else {
            if (mpHuman->isMaster()) {
                if (!mIsHitMax) {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                        setEndAction(4119u);
                        endAction();
                    }
                } else {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                        setEndAction(4119u);
                        endAction();
                    }
                }
            }
            mpHuman->mIsLandActJudge = true;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
    } else {
        if (mpHuman->isMaster()) {
            if (!mIsHitMax) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                    setEndAction(4119u);
                    endAction();
                }
            } else {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    setEndAction(4119u);
                    endAction();
                }
            }
        }
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cJob10Custom05FireAirPre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom05FireAirPre::MyDTI::newInstance() const {
    return new (16u) cJob10Custom05FireAirPre;
}

const MtDTI& cJob10Custom05FirePre::getDTI() const {
    return cJob10Custom05FirePre::DTI;
}

void cJob10Custom05FirePre::init() {
    this->cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM05;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB10_CS05_FIRE, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mIsHitMax = false;
    mCallingCam = true;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mpHuman->mpJob10->isExistImpactForce()) {
            MtVector3 pos = mpHuman->mpJob10->getImpactForcePos(false);
            MtVector3 mypos = mpHuman->mPos;
            if (pos == MtVector3::Zero) {
                pos = mpHuman->mpJob10->getImpactForcePos(true);
            }
            MtVector3 dir = nDDOMath::normalizeOwnerXZ(pos - mpModel->getWorldPos(), *mpModel);
            mpHuman->mpRotateCtrl->setFinalDir(dir, 0.6981318f);
            MtVector3 mydir = mpModel->mQuat.getDirection();
            uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
            if (pCam != nullptr) {
                mydir = nDDOMath::normalizeOwnerXZ(pCam->getTargetPos() - pCam->getCameraPos(), *mpModel);
            }
            if (mpHuman->isMyPlayer() && MtMath::absf(nDDOMath::calcAngleSign(dir, mydir, MtVector3::AxisY)) > mpHuman->getJobAdjustParam(75) * 0.0174532942f) {
                mCallingCam = false;
            }
            if (pos != MtVector3::Zero && mpHuman->isMyPlayer()) {
                if (nDDOMath::getLengthXZ(pos, mypos) > mpHuman->getJobAdjustParam(74)) {
                    mCallingCam = false;
                }
            }
        }
        if (mpHuman->mpJob10->isExistImpactForce()) {
            MtVector3 pos;
            mIsHitMax = true;
            pos = mpHuman->mpJob10->getImpactForcePos(true);
            if (pos == MtVector3::Zero) {
                mIsHitMax = false;
            }
        }
    }
}

void cJob10Custom05FirePre::move() {
    this->cHumanCustomBase::move();
    uHuman* t0 = mpHuman;
    t0->mObjStatus = t0->mObjStatus | 8193ul;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (nHumanActUtility::cheakSequence(*mpHuman, 17u, 1u, MOT_BASE)) {
                if (mCallingCam) {
                    uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                    if (pCam != nullptr) {
                        if (pCam->mPresetNo == 3) {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(50u, mpModel, false);
                        } else {
                            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(48u, mpModel, false);
                        }
                    } else {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(48u, mpModel, false);
                    }
                    if (mpHuman->isMaster()) {
                        if (!mIsHitMax) {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                                setEndAction(4117u);
                                endAction();
                            }
                        } else {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                                setEndAction(4117u);
                                endAction();
                            }
                        }
                    }
                } else {
                    if (mpHuman->isMaster()) {
                        if (!mIsHitMax) {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                                setEndAction(4117u);
                                endAction();
                            }
                        } else {
                            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                                setEndAction(4117u);
                                endAction();
                            }
                        }
                    }
                }
            } else {
                if (mpHuman->isMaster()) {
                    if (!mIsHitMax) {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                            setEndAction(4117u);
                            endAction();
                        }
                    } else {
                        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                            setEndAction(4117u);
                            endAction();
                        }
                    }
                }
            }
        } else {
            if (mpHuman->isMaster()) {
                if (!mIsHitMax) {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                        setEndAction(4117u);
                        endAction();
                    }
                } else {
                    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                        setEndAction(4117u);
                        endAction();
                    }
                }
            }
        }
    } else {
        if (mpHuman->isMaster()) {
            if (!mIsHitMax) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 1) {
                    setEndAction(4117u);
                    endAction();
                }
            } else {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    setEndAction(4117u);
                    endAction();
                }
            }
        }
    }
}

void cJob10Custom05FirePre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom05FirePre::MyDTI::newInstance() const {
    return new (16u) cJob10Custom05FirePre;
}

const MtDTI& cJob10Custom05Pre::getDTI() const {
    return cJob10Custom05Pre::DTI;
}

void cJob10Custom05Pre::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4115u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1169u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob10Custom05Pre::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        setEndAction(4115u);
        endAction();
    }
}

void cJob10Custom05Pre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom05Pre::MyDTI::newInstance() const {
    return new (16u) cJob10Custom05Pre;
}

const MtDTI& cJob10Custom06::getDTI() const {
    return cJob10Custom06::DTI;
}

void cJob10Custom06::init() {
    this->cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM06;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(nHuman::MOT_JOB10_CS06_SHOT, false, 0, -1.0f, 0.0f, 1.0f);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpModel->getWorldPos() + nDDOMath::alignVectorXZ(MtVector3(30.0f, 0.0f, 100.0f), mpHuman->mQuat.getDirection());
    info.mDirection = mpHuman->mQuat.getDirection();
    info.mShotGroup = 7;
    info.mShotIndex = 0;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
            mpHuman->mpJob10->reqActiveSpritBarrier(true);
            info.mShotIndex = 1;
        } else {
            mpHuman->mpJob10->reqActiveSpritBarrier(false);
        }
    }
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
}

void cJob10Custom06::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10Custom06::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom06::MyDTI::newInstance() const {
    return new (16u) cJob10Custom06;
}

const MtDTI& cJob10Custom06Fire::getDTI() const {
    return cJob10Custom06Fire::DTI;
}

void cJob10Custom06Fire::init() {
    this->cHumanCustomBase::init();
    mIsSuccess = false;
    getCustomSkillIDAndLevelFromActNo(4121u);
    nHuman::CUSTOM_SKILL_ENUM t2 = mCustomSkillID;
    setCstmResource(t2);
    uHuman* t4 = mpHuman;
    nHuman::CUSTOM_SKILL_ENUM t5 = mCustomSkillID;
    t4->setCstmMotionListJobBank2(t5);
    uHuman* t7 = mpHuman;
    cContextPlayerInfo* t8 = t7->mpContextPlayerInfo;
    if (t8 != nullptr) {
        u8 t9 = t8->mCurrentJob_pri;
        if (t9 == 10) {
            cpJob10* t10 = t7->mpJob10;
            bool t11 = t10->isSpritBarrierCharged();
            uHuman* t12 = mpHuman;
            cpJob10* t13 = mpHuman->mpJob10;
            float t14 = -1.0f;
            float t15 = 1.0f;
            t13->setJob10Motion(static_cast<u32>((t11 * 2) + 1175), false, 0u, t14, 0.0f, t15);
            uHuman* t17 = mpHuman;
            cpSequenceCtrl* t18 = t17->getSequenceCtrlPtr();
            t18->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            uHuman* t20 = mpHuman;
            cpSequenceCtrl* t21 = t20->getSequenceCtrlPtr();
            t21->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
            uHuman* t23 = mpHuman;
            cContextPlayerInfo* t24 = t23->mpContextPlayerInfo;
            if (t24 != nullptr) {
                u8 t25 = t24->mCurrentJob_pri;
                if (t25 == 10) {
                    cpJob10* t26 = t23->mpJob10;
                    t26->reqPoseSpritBarrier();
                }
            }
        } else {
            cpJob10* t13 = mpHuman->mpJob10;
            float t14 = -1.0f;
            float t15 = 1.0f;
            t13->setJob10Motion(1175u, false, 0u, t14, 0.0f, t15);
            uHuman* t17 = mpHuman;
            cpSequenceCtrl* t18 = t17->getSequenceCtrlPtr();
            t18->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            uHuman* t20 = mpHuman;
            cpSequenceCtrl* t21 = t20->getSequenceCtrlPtr();
            t21->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
            uHuman* t23 = mpHuman;
            cContextPlayerInfo* t24 = t23->mpContextPlayerInfo;
            if (t24 != nullptr) {
                u8 t25 = t24->mCurrentJob_pri;
                if (t25 == 10) {
                    cpJob10* t26 = t23->mpJob10;
                    t26->reqPoseSpritBarrier();
                }
            }
        }
    } else {
        cpJob10* t13 = mpHuman->mpJob10;
        float t14 = -1.0f;
        float t15 = 1.0f;
        t13->setJob10Motion(1175u, false, 0u, t14, 0.0f, t15);
        uHuman* t17 = mpHuman;
        cpSequenceCtrl* t18 = t17->getSequenceCtrlPtr();
        t18->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        uHuman* t20 = mpHuman;
        cpSequenceCtrl* t21 = t20->getSequenceCtrlPtr();
        t21->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
        uHuman* t23 = mpHuman;
        cContextPlayerInfo* t24 = t23->mpContextPlayerInfo;
        if (t24 != nullptr) {
            u8 t25 = t24->mCurrentJob_pri;
            if (t25 == 10) {
                cpJob10* t26 = t23->mpJob10;
                t26->reqPoseSpritBarrier();
            }
        }
    }
}

void cJob10Custom06Fire::move() {
    this->cHumanCustomBase::move();
    if (!mpHuman->isMaster()) {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 16u;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
        if (this->cAction::mRno1 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                        mpHuman->mpJob10->reqReleaseSpritBarrier();
                    }
                }
                mIsSuccess = true;
                this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            }
        }
        mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (!nHumanActUtility::cheakSequence(*mpHuman, 10u, 1u, MOT_BASE)) {
            if (this->cAction::mRno0 == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 16u;
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
            if (this->cAction::mRno1 == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
                    if (mpHuman->mpContextPlayerInfo != nullptr) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                            mpHuman->mpJob10->reqReleaseSpritBarrier();
                        }
                    }
                    mIsSuccess = true;
                    this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
                }
            }
            mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            f32 t0 = nHumanActUtility::getAttackAngleY(*mpHuman, 90.0f);
            f32 rotspeed = mpHuman->getJobAdjustParam(45u);
            mpHuman->mpRotateCtrl->setFinalAngleY(t0, 0.017453294f * rotspeed);
            if (this->cAction::mRno0 == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 16u;
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
            if (this->cAction::mRno1 == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
                    if (mpHuman->mpContextPlayerInfo != nullptr) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                            mpHuman->mpJob10->reqReleaseSpritBarrier();
                        }
                    }
                    mIsSuccess = true;
                    this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
                }
            }
            mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    }
}

void cJob10Custom06Fire::final() {
    this->cHumanActBase::final();
    if (!mIsSuccess) {
        if (this->cAction::mRno0 != 0) {
            if (mpHuman->mpContextPlayerInfo != nullptr) {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                    mpHuman->mpJob10->reqReleaseSpritBarrier();
                }
            }
        }
    }
    resetCstmResource();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10Custom06Fire::MyDTI::newInstance() const {
    return new (16u) cJob10Custom06Fire;
}

const MtDTI& cJob10Custom06FireClimb::getDTI() const {
    return cJob10Custom06FireClimb::DTI;
}

void cJob10Custom06FireClimb::init() {
    cHumanActEnemyClimbBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    mIsSuccess = false;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        mpHuman->mpJob10->setBarrierPoweruped(false);
    }
    u32 ActNo = nHuman::ACT_JOB10_CUSTOM06;
    mCustomSkillID = cHumanActId::getCustomSkillId(ActNo, mpHuman->getJob());
    mSkillLv = mpHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, mpHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
    if (isCustomSKillBuildUp()) {
        mpHuman->setIsCanNextCustmSkillLevel(true);
    }
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionList(mCustomSkillID);
    mpHuman->setCstmCollision(mCustomSkillID);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mpHuman->setCstmMotionListJobBank2(mCustomSkillID);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    u32 motNo = nHuman::MOT_JOB10_CS06_FIRE_CLIMB;
    if (mpHuman->getJob() == nHuman::JOB_ID_10 && mpHuman->mpJob10->isSpritBarrierCharged()) {
        mpHuman->mpJob10->setBarrierPoweruped(true);
        motNo = nHuman::MOT_JOB10_CS06_FIRE_CLIMB_LV2;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        mpHuman->mpJob10->reqPoseSpritBarrier();
    }
    f32 strtFrm = 0.0f;
    mpHuman->mpJob10->setJob10Motion(motNo, true, 0, -1.0f, strtFrm, 1.0f);
    mRno = 0;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
}

void cJob10Custom06FireClimb::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 32ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (checkEscape()) {
        return;
    }
    updateClimbInterpolatePos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mpHuman->mShlDeleteBit = mpHuman->mShlDeleteBit | 16u;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
        if (this->cAction::mRno1 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                        mpHuman->mpJob10->reqReleaseSpritBarrier();
                    }
                }
                mIsSuccess = true;
                this->cAction::mRno1 = static_cast<unsigned char>(this->cAction::mRno1 + 1);
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob10Custom06FireClimb::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    if (!mIsSuccess) {
        if (this->cAction::mRno0 != 0) {
            if (mpHuman->mpContextPlayerInfo != nullptr) {
                if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                    mpHuman->mpJob10->reqReleaseSpritBarrier();
                }
            }
        }
    }
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
            mpHuman->mpJob10->setBarrierPoweruped(false);
        }
    }
    mpHuman->resetCstmMotionList();
    mpHuman->resetCstmCollision();
    mpHuman->resetCstmMotionSe();
    mpHuman->resetCstmMotionListJobBank2();
}

MtObject* cJob10Custom06FireClimb::MyDTI::newInstance() const {
    return new (16u) cJob10Custom06FireClimb;
}

const MtDTI& cJob10Custom06Pre::getDTI() const {
    return cJob10Custom06Pre::DTI;
}

void cJob10Custom06Pre::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4121u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1174u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob10Custom06Pre::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        setEndAction(4121u);
        endAction();
    }
}

void cJob10Custom06Pre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom06Pre::MyDTI::newInstance() const {
    return new (16u) cJob10Custom06Pre;
}

const MtDTI& cJob10Custom07::getDTI() const {
    return cJob10Custom07::DTI;
}

void cJob10Custom07::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4124u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1184u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob10Custom07::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        setEndAction(4125u);
        endAction();
    }
}

void cJob10Custom07::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom07::MyDTI::newInstance() const {
    return new (16u) cJob10Custom07;
}

const MtDTI& cJob10Custom07Shl::getDTI() const {
    return cJob10Custom07Shl::DTI;
}

__attribute__((weak)) void cJob10Custom07Shl::init() {
    DDON_STUB("cJob10Custom07Shl::init")
    /* stub */
}

void cJob10Custom07Shl::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10Custom07Shl::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom07Shl::MyDTI::newInstance() const {
    return new (16u) cJob10Custom07Shl;
}

const MtDTI& cJob10Custom08::getDTI() const {
    return cJob10Custom08::DTI;
}

void cJob10Custom08::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4126u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1189u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mHasStartedCharge = false;
}

void cJob10Custom08::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    const u32 seqCnt = mpHuman->getSequenceCtrlPtr()->getSequenceCount(0);
    if (seqCnt != 0) {
        if (!mHasStartedCharge) {
            cpChargeCtrl* pChargeCtrl = mpHuman->getChargeCtrlPtr();
            pChargeCtrl->setupChargeStart(static_cast<u8>(1), true, static_cast<u8>(1));
            f32 t0 = mpHuman->mpJob10->getCs08PreShlChargeFrameMax();
            pChargeCtrl->setChargeParm(static_cast<u8>(0), t0, 1.0f, 7.0f);
            pChargeCtrl->requestChargeStart();
            mpHuman->mpJob10->requestCs08Effect();
            mHasStartedCharge = true;
        }
    } else {
        mpHuman->mpJob10->updateCs08Pos();
    }
}

void cJob10Custom08::final() {
    sSound* t0 = sSound::getInstance();
    rSoundRequest* t1 = mpHuman->mpMotionSe->getRequest(2u);
    uHuman* t2 = mpHuman;
    static_cast<sSoundExt*>(t0)->requestSeEx(t1, 101u, static_cast<MtObject*>(t2), t2->mpJob10->getCs08Pos());
    this->cHumanActBase::final();
    resetCstmResource();
    mpHuman->mpJob10->updateChargeRateCache();
    mpHuman->getChargeCtrlPtr()->endCharge();
}

MtObject* cJob10Custom08::MyDTI::newInstance() const {
    return new (16u) cJob10Custom08;
}

const MtDTI& cJob10Custom08End::getDTI() const {
    return cJob10Custom08End::DTI;
}

void cJob10Custom08End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4126u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1191u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob10Custom08End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10Custom08End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom08End::MyDTI::newInstance() const {
    return new (16u) cJob10Custom08End;
}

const MtDTI& cJob10Custom08Shot::getDTI() const {
    return cJob10Custom08Shot::DTI;
}

__attribute__((weak)) void cJob10Custom08Shot::preInit() {
    DDON_STUB("cJob10Custom08Shot::preInit")
    /* stub */
}

__attribute__((weak)) void cJob10Custom08Shot::init() {
    DDON_STUB("cJob10Custom08Shot::init")
    /* stub */
}

void cJob10Custom08Shot::move() {
    static const u32 levelMultiply[11] = {
        0,
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
        8,
        10,
    };
    // Approximate from the ELF
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    const f32 min = mpHuman->getJobAdjustParam(37u);
    const f32 max = mpHuman->getJobAdjustParam(38u);
    const unsigned int t0 = levelMultiply[mSkillLv];
    mLoopTime = mpHuman->getDeltaTime() + mLoopTime;
    mpHuman->mpJob10->generateShlCs08(static_cast<u32>(mSkillLv));
    if (mLoopTime > (min + (((max - min) * static_cast<float>(t0)) / 10.0f))) {
        mpModel->getActionRequestPtr()->mEndAction = 4129;
        endAction();
    }
}

void cJob10Custom08Shot::final() {
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
        }
    }
    this->cHumanActBase::final();
    resetCstmResource();
}

__attribute__((weak)) MtObject* cJob10Custom08Shot::MyDTI::newInstance() const {
    DDON_STUB("cJob10Custom08Shot::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cJob10Custom08ShotPre::getDTI() const {
    return cJob10Custom08ShotPre::DTI;
}

void cJob10Custom08ShotPre::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4126u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1190u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob10Custom08ShotPre::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) != 1) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    mpModel->getActionRequestPtr()->mEndAction = 4128;
    endAction();
}

void cJob10Custom08ShotPre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob10Custom08ShotPre::MyDTI::newInstance() const {
    return new (16u) cJob10Custom08ShotPre;
}

const MtDTI& cJob10CustomAttackBase::getDTI() const {
    return cJob10CustomAttackBase::DTI;
}

void cJob10CustomAttackBase::init() {
    this->cHumanCustomBase::init();
}

void cJob10CustomAttackBase::move() {
    this->cHumanCustomBase::move();
}

void cJob10CustomAttackBase::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10CustomAttackBase::MyDTI::newInstance() const {
    return new (16u) cJob10CustomAttackBase;
}

const MtDTI& cJob10Dodge::getDTI() const {
    return cJob10Dodge::DTI;
}

__attribute__((weak)) void cJob10Dodge::init() {
    DDON_STUB("cJob10Dodge::init")
    /* stub */
}

__attribute__((weak)) void cJob10Dodge::move() {
    DDON_STUB("cJob10Dodge::move")
    /* stub */
}

void cJob10Dodge::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10Dodge::MyDTI::newInstance() const {
    return new (16u) cJob10Dodge;
}

const MtDTI& cJob10ExecuteBoost::getDTI() const {
    return cJob10ExecuteBoost::DTI;
}

void cJob10ExecuteBoost::init() {
    this->cHumanActBase::init();
    mIsStartDecSpirit = false;
    if (mpActMgr != nullptr) {
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                u32 nowAct = mpActMgr->getActionNo();
                if (nowAct == 8208) {
                    mpHuman->mpJob10->reqBoostMode(cpJob10::BOOST_MODE_NUKE);
                    uHuman* t0 = mpHuman;
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            nDDOUtility::requestOnTutorialFlg(102);
                        }
                    }
                    mpModel->setDDOMotion(MOT_BASE, 1055u, true, 0u, -1.0f, 0.0f, 1.0f);
                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                } else {
                    mpHuman->mpJob10->reqBoostMode(cpJob10::BOOST_MODE_SUPPORT);
                    uHuman* t0 = mpHuman;
                    if (t0->isMaster()) {
                        if (t0->uDDOModel::mIsPlayer) {
                            nDDOUtility::requestOnTutorialFlg(102);
                        }
                    }
                    mpModel->setDDOMotion(MOT_BASE, 1056u, true, 0u, -1.0f, 0.0f, 1.0f);
                    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                }
            } else {
                mpModel->setDDOMotion(MOT_BASE, 1055u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
            }
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1055u, true, 0u, -1.0f, 0.0f, 1.0f);
            mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1055u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    }
}

void cJob10ExecuteBoost::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!mIsStartDecSpirit) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mpHuman->mpJob10->callbackFantasticBoost();
            mIsStartDecSpirit = true;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10ExecuteBoost::final() {
    if (!mIsStartDecSpirit) {
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 10) {
                mpHuman->mpJob10->callbackFantasticBoost();
            }
        }
    }
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10ExecuteBoost::MyDTI::newInstance() const {
    return new (16u) cJob10ExecuteBoost;
}

const MtDTI& cJob10NormalAttackBase::getDTI() const {
    return cJob10NormalAttackBase::DTI;
}

void cJob10NormalAttackBase::init() {
    this->cHumanActBase::init();
}

void cJob10NormalAttackBase::move() {
    this->cHumanActBase::move();
}

void cJob10NormalAttackBase::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10NormalAttackBase::MyDTI::newInstance() const {
    return new (16u) cJob10NormalAttackBase;
}

const MtDTI& cJob10SupportAct::getDTI() const {
    return cJob10SupportAct::DTI;
}

void cJob10SupportAct::init() {
    this->cJob10NormalAttackBase::init();
    u32 motNo = nHuman::MOT_JOB10_SUPPORT;
    if (mpHuman->mpJob10 != nullptr) {
        motNo = mpHuman->mpJob10->convertBoostMotNo(motNo);
        mpHuman->mpJob10->SetNSTimer();
    }
    mpHuman->setDDOMotion(motNo, false, 0, 5.0f, 0.0f, 1.0f);
    mpHuman->addShlDeleteBit(2);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mPos = mpModel->getWorldPos() + nDDOMath::alignVectorXZ(MtVector3(30.0f, 110.0f, 100.0f), mpHuman->mQuat.getDirection());
    info.mDirection = mpModel->mQuat.getDirection();
    info.mShotGroup = 0;
    info.mShotIndex = 0;
    info.mLockOnIndex = 1;
    if (mpHuman->getJob() == nHuman::JOB_ID_10) {
        if (mpHuman->mpJob10->getBoostMode() == cpJob10::BOOST_MODE_SUPPORT) {
            info.mShotIndex = 11;
        }
    }
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
    if (mpHuman->isMyPlayer()) {
        nDDOUtility::requestOnTutorialFlg(100);
    }
}

void cJob10SupportAct::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob10SupportAct::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10SupportAct::MyDTI::newInstance() const {
    return new (16u) cJob10SupportAct;
}

const MtDTI& cJob10SupportActPre::getDTI() const {
    return cJob10SupportActPre::DTI;
}

void cJob10SupportActPre::init() {
    this->cHumanActBase::init();
    if (mpHuman->mpJob10 != nullptr) {
        u32 motNo = mpHuman->mpJob10->convertBoostMotNo(1039u);
        mpHuman->setDDOMotion(MOT_BASE, motNo, true, 0u, 5.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1039u, true, 0u, 5.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    }
}

void cJob10SupportActPre::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        mpHuman->getActionRequestPtr()->mEndAction = 8203;
        endAction();
    }
}

void cJob10SupportActPre::final() {
    this->cHumanActBase::final();
    if (mpHuman->mpJob10 == nullptr) {
        return;
    }
    mpHuman->mpJob10->isJob10ActionEnd = true;
}

MtObject* cJob10SupportActPre::MyDTI::newInstance() const {
    return new (16u) cJob10SupportActPre;
}

inline cJob10NormalAttackBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10NormalAttackBase::MyDTI cJob10NormalAttackBase::DTI("cJob10NormalAttackBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob10AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AttackS::MyDTI cJob10AttackS::DTI("cJob10AttackS", &::cJob10NormalAttackBase::DTI, 72ul, 0u, 0u);

inline cJob10AttackSFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AttackSFinish::MyDTI cJob10AttackSFinish::DTI("cJob10AttackSFinish", &::cJob10NormalAttackBase::DTI, 72ul, 0u, 0u);

inline cJob10Dodge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Dodge::MyDTI cJob10Dodge::DTI("cJob10Dodge", &::cJob10NormalAttackBase::DTI, 80ul, 0u, 0u);

inline cJob10AirAttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AirAttackS::MyDTI cJob10AirAttackS::DTI("cJob10AirAttackS", &::cJob10NormalAttackBase::DTI, 88ul, 0u, 0u);

inline cJob10AirAttackL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AirAttackL::MyDTI cJob10AirAttackL::DTI("cJob10AirAttackL", &::cJob10NormalAttackBase::DTI, 88ul, 0u, 0u);

inline cJob10AirAttackLLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AirAttackLLand::MyDTI cJob10AirAttackLLand::DTI("cJob10AirAttackLLand", &::cJob10NormalAttackBase::DTI, 72ul, 0u, 0u);

inline cJob10ClimbAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10ClimbAttack::MyDTI cJob10ClimbAttack::DTI("cJob10ClimbAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob10ClimbAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10ClimbAttackEnd::MyDTI cJob10ClimbAttackEnd::DTI("cJob10ClimbAttackEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob10SupportActPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10SupportActPre::MyDTI cJob10SupportActPre::DTI("cJob10SupportActPre", &::cJob10NormalAttackBase::DTI, 72ul, 0u, 0u);

inline cJob10SupportAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10SupportAct::MyDTI cJob10SupportAct::DTI("cJob10SupportAct", &::cJob10NormalAttackBase::DTI, 72ul, 0u, 0u);

inline cJob10AirSupportActPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AirSupportActPre::MyDTI cJob10AirSupportActPre::DTI("cJob10AirSupportActPre", &::cJob10NormalAttackBase::DTI, 80ul, 0u, 0u);

inline cJob10AirSupportAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10AirSupportAct::MyDTI cJob10AirSupportAct::DTI("cJob10AirSupportAct", &::cJob10NormalAttackBase::DTI, 80ul, 0u, 0u);

inline cJob10ExecuteBoost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10ExecuteBoost::MyDTI cJob10ExecuteBoost::DTI("cJob10ExecuteBoost", &::cJob10NormalAttackBase::DTI, 72ul, 0u, 0u);

inline cJob10CustomAttackBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10CustomAttackBase::MyDTI cJob10CustomAttackBase::DTI("cJob10CustomAttackBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10ActCustom01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10ActCustom01::MyDTI cJob10ActCustom01::DTI("cJob10ActCustom01", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob10ActCustom01Jump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10ActCustom01Jump::MyDTI cJob10ActCustom01Jump::DTI("cJob10ActCustom01Jump", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob10ActCustom01Land::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10ActCustom01Land::MyDTI cJob10ActCustom01Land::DTI("cJob10ActCustom01Land", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob010Custom01AirStrike::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob010Custom01AirStrike::MyDTI cJob010Custom01AirStrike::DTI("cJob010Custom01AirStrike", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob010Custom01MoreJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob010Custom01MoreJump::MyDTI cJob010Custom01MoreJump::DTI("cJob010Custom01MoreJump", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob10Custom02::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom02::MyDTI cJob10Custom02::DTI("cJob10Custom02", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom02Air::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom02Air::MyDTI cJob10Custom02Air::DTI("cJob10Custom02Air", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob10Custom03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom03::MyDTI cJob10Custom03::DTI("cJob10Custom03", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob10Custom03End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom03End::MyDTI cJob10Custom03End::DTI("cJob10Custom03End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom03Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom03Finish::MyDTI cJob10Custom03Finish::DTI("cJob10Custom03Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom04::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom04::MyDTI cJob10Custom04::DTI("cJob10Custom04", &::cHumanCustomBase::DTI, 128ul, 0u, 0u);

inline cJob10Custom04Atk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom04Atk::MyDTI cJob10Custom04Atk::DTI("cJob10Custom04Atk", &::cHumanCustomBase::DTI, 96ul, 0u, 0u);

inline cJob10Custom05Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom05Pre::MyDTI cJob10Custom05Pre::DTI("cJob10Custom05Pre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom05::MyDTI cJob10Custom05::DTI("cJob10Custom05", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom05FirePre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom05FirePre::MyDTI cJob10Custom05FirePre::DTI("cJob10Custom05FirePre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom05Fire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom05Fire::MyDTI cJob10Custom05Fire::DTI("cJob10Custom05Fire", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom05FireAirPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom05FireAirPre::MyDTI cJob10Custom05FireAirPre::DTI("cJob10Custom05FireAirPre", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob10Custom05FireAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom05FireAir::MyDTI cJob10Custom05FireAir::DTI("cJob10Custom05FireAir", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob10Custom06Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom06Pre::MyDTI cJob10Custom06Pre::DTI("cJob10Custom06Pre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom06::MyDTI cJob10Custom06::DTI("cJob10Custom06", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom06Fire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom06Fire::MyDTI cJob10Custom06Fire::DTI("cJob10Custom06Fire", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom06FireClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom06FireClimb::MyDTI cJob10Custom06FireClimb::DTI("cJob10Custom06FireClimb", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob10Custom07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom07::MyDTI cJob10Custom07::DTI("cJob10Custom07", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom07Shl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom07Shl::MyDTI cJob10Custom07Shl::DTI("cJob10Custom07Shl", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom08::MyDTI cJob10Custom08::DTI("cJob10Custom08", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom08ShotPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom08ShotPre::MyDTI cJob10Custom08ShotPre::DTI("cJob10Custom08ShotPre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom08Shot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom08Shot::MyDTI cJob10Custom08Shot::DTI("cJob10Custom08Shot", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob10Custom08End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob10Custom08End::MyDTI cJob10Custom08End::DTI("cJob10Custom08End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

