// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cJob08Action.h"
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
#include "cGeneralPoint.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJob08.h"
#include "cpPawnThink.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sShlManager.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlHoming.h"
#include "uShlPadCtrl.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cJob08MyHeal::MyDTI::newInstance() const {
    return new (16u) cJob08MyHeal;
}

void cJob08MyHeal::init() {
    this->cHumanActBase::init();
    if (mpParam->mParam0 != 0) {
        mpModel->setDDOMotion(MOT_BASE, 1041u, true, 1u, -1.0f, 0.0f, 1.0f);
        mJumpParamCtrl.initializeY(mpHuman, 1u, 0u);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        uHuman* t0 = mpHuman;
        t0->addHealHate(t0->getJobAdjustParam(38u));
    } else {
        mpModel->setDDOMotion(MOT_BASE, 1040u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
        uHuman* t0 = mpHuman;
        t0->addHealHate(t0->getJobAdjustParam(38u));
    }
    mIsOnce = false;
}

void cJob08MyHeal::move() {
    this->cHumanActBase::move();
    if (mpParam->mParam0 == 0) {
        mpModel->mObjStatus |= 1;
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        mpModel->mObjStatus |= 2;
        switch (mRno0) {
        case 0:
            mpHuman->getActionRequestPtr()->setLandAction(static_cast<u32>(-1));
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mJumpParamCtrl.initialize(mpHuman, 1u, 1u, true);
                if (mpHuman->mpJob08->getAirHealCnt() > 0) {
                    for (u32 i = 0; i < mpHuman->mpJob08->getAirHealCnt(); i++) {
                        mJumpParamCtrl.addInitialize(mpHuman, 1u, 4u, true);
                    }
                }
                mpHuman->mpJob08->addAirHealCnt();
                mRno0++;
            }
            break;
        case 1:
            mpHuman->onLandActJudge();
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
            break;
        default:
            break;
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
    if (!mIsOnce && mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        mIsOnce = true;
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mPos = mpHuman->getJointFromNo(0u)->getWorldPos();
        info.mShotGroup = 2;
        info.mShotIndex = 0;
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo() != nullptr &&
            mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0157, level, param, 0u)) {
            info.mShotIndex += level;
        }
        mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        if (mpHuman->isMyPlayer()) {
            nDDOUtility::requestOnTutorialFlg(69);
        }
    }
}

MtObject* cJob08ClimbAttack::MyDTI::newInstance() const {
    return new (16u) cJob08ClimbAttack;
}

void cJob08ClimbAttack::init() {
    this->cHumanActEnemyClimbBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1064u, true, 0u, -1.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    mpHuman->getActionRequestPtr()->mEndAction = 38;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            nDDOUtility::requestOnTutorialFlg(49);
        }
    }
    mIsOnce = false;
}

void cJob08ClimbAttack::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 0x2020;
    if (checkEscape()) {
        return;
    }
    debugDispTargetPos(*mpHuman);
    updateClimbInterpolatePos(*mpHuman);
    uHuman::cEnemyClimbInfo* climbInfo = mpHuman->getEnemyClimbInfo();
    followCapsule(climbInfo, mpHuman);
    if (!findClimbCapsuleError()) {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->requestAction(25);
        }
        return;
    }
    if (!mIsOnce && mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        mIsOnce = true;
        if (mpHuman->isMaster()) {
            cpShlShotCtrl::cShlShotReqInfo info;
            info.mPos = mpHuman->getJointFromNo(12)->getWorldPos();
            info.mShotGroup = 3;
            info.mShotIndex = 0;
            mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob08ClimbAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob08Custom12::MyDTI::newInstance() const {
    return new (16u) cJob08Custom12;
}

void cJob08Custom12::updatePtr() {
    if (mpShl == nullptr) {
        return;
    }
    if (mpShl->isEnable()) {
        return;
    }
    mpShl = nullptr;
}

void cJob08Custom12::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        f32 cs12Stamina = static_cast<f32>(pHm->getContextInterface().getActFreeWork());
        pHm->mpJob08->setCs12Stamina(cs12Stamina);
    }
}

void cJob08Custom12::init() {
    cHumanCustomBase::init();
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1147, true, 0, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1146, true, 0, -1.0f, 0.0f, 1.0f);
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 15;
    bool isUpper = mpHuman->getCustomSkillLv(mCustomSkillID) > nHuman::HM_SKILL_LV_05;
    if (mpHuman->isPlayer()) {
        if (isUpper) {
            info.mShotIndex = 8;
        } else {
            info.mShotIndex = 0;
        }
    } else {
        if (isUpper) {
            info.mShotIndex = 17;
        } else {
            info.mShotIndex = 16;
        }
    }
    if (mpHuman->isPlayer()) {
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER);
        if (!mpHuman->isMaster()) {
            info.mShlUId = mpHuman->getContextInterface().getShlUniqueId(0);
        }
    } else {
        if (mpHuman->isMaster()) {
            const cGeneralPoint* pGen = mpHuman->getPawnThinkPtr()->getTargetGeneralPoint(0);
            if (pGen != nullptr && pGen->mpOwner != nullptr) {
                uDDOModel* pLockTag = static_cast<uDDOModel*>(pGen->mpOwner->cast(uDDOModel::DTI));
                if (pLockTag != nullptr) {
                    info.mTargetUId = pLockTag->getUnitParam();
                    info.mLockOnIndex = pGen->mObjectID;
                }
            }
        } else {
            info.mTargetUId = mpHuman->getContextInterface().getShlTargetUId(0);
            info.mLockOnIndex = mpHuman->getContextInterface().getShlLockOnId(0);
        }
    }
    uDDOModel* pMod = mpHuman->mpEquip->getWeapon(cpEquip::WEAPON_MAIN);
    if (pMod != nullptr) {
        info.mPos = pMod->getJointFromNo(1)->getWorldPos();
        info.mDirection = pMod->getJointFromNo(1)->mWmat.m[0].normalizeFast();
        info.mDirection *= -1.0f;
    } else {
        info.mPos = mpHuman->getWorldPos();
        info.mDirection = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    }
    mpShl = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
    if (mpHuman->isMaster() && mpHuman->getContextPlayerInfo() != nullptr) {
        f32 cs12stamina = mpHuman->getContextPlayerInfo()->getStamina();
        mpHuman->getContextInterface().setActFreeWork(static_cast<u32>(cs12stamina));
        mpHuman->mpJob08->setCs12Stamina(cs12stamina);
        mpHuman->getContextPlayerInfo()->setStamina(0.0f);
    }
    mpHuman->setBowUpperEnable(true);
    mpHuman->setTargetPos(info.mPos);
    mIsEnd = false;
    mTimer = 10.0f;
    mEndWait = 10.0f;
    mBowVec = mpHuman->mCnsBowUpper.mDir;
    mResultVec = mBowVec;
    mBowUpperTime = 0.0f;
    mpHuman->getInputPtr()->clearBowTggle();
}

void cJob08Custom12::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    MtVector3 vecZ = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
    MtVector3 addVec = vecZ - mBowVec;
    if (mBowUpperTime < 30.0f) {
        mResultVec.x += addVec.x / 30.0f * mpHuman->getDeltaTime();
        mResultVec.y += addVec.y / 30.0f * mpHuman->getDeltaTime();
        mResultVec.z += addVec.z / 30.0f * mpHuman->getDeltaTime();
    } else {
        mResultVec = vecZ;
    }
    mBowUpperTime += mpHuman->getDeltaTime();
    mpHuman->setBowUpperDir(mResultVec);
    if (mpHuman->getContextPlayerInfo() != nullptr && !(0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri)) {
        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB08_CUSTOM12_END);
    } else {
        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_JOB08_CUSTOM12_END_OUT);
    }
    if (mpHuman->isMaster() && mIsEnd) {
        if (mpHuman->isMyPlayer()) {
            static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(0x70u, mpHuman, false);
        }
        MtTypedArray<uShlBase> ar;
        sShlManager::getInstance()->searchShlFromShlId(nShlBase::SHL_ID_JOB08_CS12, &ar, mpHuman);
        if (ar.length() == 0) {
            mEndWait -= mpHuman->getDeltaTime();
            if (mEndWait <= 0.0f) {
                endAction();
            }
        }
    }
    if (mpHuman->isPlayer()) {
        if (mRno0 == 0) {
            uShlPadCtrl* pPadShl = static_cast<uShlPadCtrl*>(mpShl);
            if (pPadShl != nullptr) {
                if (mpHuman->isMyPlayer()) {
                    if (!pPadShl->mIsCtrlEnd) {
                        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(0x6cu, mpShl, false);
                    }
                }
                if (mpHuman->isMaster()) {
                    MtVector3 pos = pPadShl->mPos;
                    pos += pPadShl->getWorldMatrix(-1).m[2].normalizeFast() * 500.0f;
                    mpHuman->setTargetPos(pos);
                }
                if (mpHuman->isPlayer()) {
                    mTimer -= mpHuman->getDeltaTime();
                    if (mTimer <= 0.0f) {
                        mTimer = 10.0f;
                        mpModel->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_TARGET);
                    }
                }
            } else {
                mIsEnd = true;
            }
        }
    } else {
        uShlJob08CS12Npc* pHomShl = static_cast<uShlJob08CS12Npc*>(mpShl);
        if (pHomShl == nullptr) {
            mIsEnd = true;
        }
    }
}

void cJob08Custom12::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mCnsBowUpper.mEnable = false;
}

MtObject* cJob08Custom12End::MyDTI::newInstance() const {
    return new (16u) cJob08Custom12End;
}

void cJob08Custom12End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4107u);
    mpHuman->setCstmMotionSe(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1149u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1148u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpActMgr->getActionNo() != 4108) {
        return;
    }
    mpHuman->getActionRequestPtr()->mEndAction = 29;
}

void cJob08Custom12End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
        } else {
            mpHuman->getActionRequestPtr()->mEndAction = 0;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob08Custom12End::final() {
    this->cHumanActBase::final();
    mpHuman->resetCstmMotionSe();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

const MtDTI& cJob08MyHeal::getDTI() const {
    return cJob08MyHeal::DTI;
}

const MtDTI& cJob08ClimbAttack::getDTI() const {
    return cJob08ClimbAttack::DTI;
}

const MtDTI& cJob08Custom12::getDTI() const {
    return cJob08Custom12::DTI;
}

const MtDTI& cJob08Custom12End::getDTI() const {
    return cJob08Custom12End::DTI;
}

inline cJob08MyHeal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08MyHeal::MyDTI cJob08MyHeal::DTI("cJob08MyHeal", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob08ClimbAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08ClimbAttack::MyDTI cJob08ClimbAttack::DTI("cJob08ClimbAttack", &::cHumanActEnemyClimbBase::DTI, 208ul, 0u, 0u);

inline cJob08Custom12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08Custom12::MyDTI cJob08Custom12::DTI("cJob08Custom12", &::cHumanCustomBase::DTI, 144ul, 0u, 0u);

inline cJob08Custom12End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob08Custom12End::MyDTI cJob08Custom12End::DTI("cJob08Custom12End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

