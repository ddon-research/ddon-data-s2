// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cJob02Action.h"
#include "../../MT/MtAllocator.h"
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
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpInput.h"
#include "cpJob02.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpVibration.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollGeom.h"
#include "rCollNode.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uJobEquip.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cJob02AttackS::MyDTI::newInstance() const {
    return new (16u) cJob02AttackS;
}

void cJob02AttackS::init() {
    cHumanActBase::init();
    u32 param = 0;
    if (mpHuman->getActMgrPtr() != nullptr) {
        const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
        if (pActParam != nullptr) {
            param = pActParam->getParam0();
        }
    }
    mpHuman->setDDOMotion(param, true, 0, -1.0f, 0.0f, 1.0f);
}

void cJob02AttackS::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02AttackS::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02AttackDelayCombo::MyDTI::newInstance() const {
    return new (16u) cJob02AttackDelayCombo;
}

void cJob02AttackDelayCombo::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, mpParam->getUParam0(), false, 0u, 5.0f, 1.0f, 1.0f);
}

void cJob02AttackDelayCombo::move() {
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    this->cHumanActBase::move();
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endActionNoSend();
}

void cJob02AttackDelayCombo::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02AttackL::MyDTI::newInstance() const {
    return new (16u) cJob02AttackL;
}

void cJob02AttackL::init() {
    cHumanActBase::init();
    mRno = 0;
    mSeqCnt = 0;
    mIsGrowUp = false;
    mSkillLv = mpHuman->getNormalSkillLv(static_cast<nHuman::GROW_NORMAL_SKILL_ENUM>(2));
    if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
        mIsGrowUp = true;
    }
    if (mIsGrowUp) {
        mLoopMax = mpHuman->getJobAdjustParam(7);
    } else {
        mLoopMax = mpHuman->getJobAdjustParam(0);
    }
    mMotSpeed = mpHuman->getJobAdjustParam(1);
    mLoopCount = 0;
    mLoopType = 0;
    mIsSpeedUp = false;
}

__attribute__((weak)) void cJob02AttackL::move() {
    DDON_STUB("cJob02AttackL::move")
    /* stub */
}

void cJob02AttackL::final() {
    this->cHumanActBase::final();
    if (!mpModel->isMaster()) {
        return;
    }
    mpHuman->getInputPtr()->endRendaCheck();
}

MtObject* cJob02AttackLEnd::MyDTI::newInstance() const {
    return new (16u) cJob02AttackLEnd;
}

void cJob02AttackLEnd::init() {
    this->cHumanActBase::init();
    this->cAction::mRno = 0;
}

void cJob02AttackLEnd::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (this->cAction::mRno == 1) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (this->cAction::mRno == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1042u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpHuman->mVelocity.x = MtVector3::Zero.x;
                mpHuman->mVelocity.y = MtVector3::Zero.y;
                mpHuman->mVelocity.z = MtVector3::Zero.z;
                mpHuman->mVelocity.pad_ = 0.0f;
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        }
    }
}

void cJob02AttackLEnd::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02AttackAirS00::MyDTI::newInstance() const {
    return new (16u) cJob02AttackAirS00;
}

void cJob02AttackAirS00::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1049u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->mParam0 != 0) {
        mJumpParamCtrl.initialize(mpHuman, 1u, 6u, true);
    } else {
        mJumpParamCtrl.addInitialize(mpHuman, 1u, 0u, true);
    }
}

void cJob02AttackAirS00::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    mpHuman->onLandActJudge();
}

void cJob02AttackAirS00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02AttackAirS01::MyDTI::newInstance() const {
    return new (16u) cJob02AttackAirS01;
}

void cJob02AttackAirS01::init() {
    this->cHumanActBase::init();
    this->cAction::mRno = 0;
}

void cJob02AttackAirS01::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    mpHuman->mIsLandActJudge = true;
    if (this->cAction::mRno == 0) {
        mJumpParamCtrl.initializeY(mpHuman, 1u, 1u);
        mpHuman->setDDOMotion(MOT_BASE, 1050u, true, 0u, -1.0f, 0.0f, 1.0f);
        this->cAction::mRno = this->cAction::mRno + 1u;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno == 1) {
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        }
    }
}

void cJob02AttackAirS01::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02WallJumpPre::MyDTI::newInstance() const {
    return new (16u) cJob02WallJumpPre;
}

void cJob02WallJumpPre::preInit() {
    cAction::preInit();
    if (mpModel->isHuman()) {
        mpHuman = static_cast<uHuman*>(mpModel);
        if (mpHuman != nullptr) {
            if (mpHuman->isMaster()) {
                MtVector3 wallDir = mpHuman->mWallJumpInfo.mTriInfo.hit_plane.normal;
                mpHuman->setFinalDir(-wallDir, 3.141593f);
            }
        }
    }
}

void cJob02WallJumpPre::init() {
    this->cHumanActBase::init();
    this->cAction::mRno = 0;
    mpHuman->setDDOMotion(MOT_BASE, mpParam->getParam1(), true, 1u, 0.0f, 0.0f, 1.0f);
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
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->mWallJumpInfo.mIsJumped = true;
}

void cJob02WallJumpPre::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpHuman->mIsLandActJudge = true;
    if (this->cAction::mRno != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        if (mpParam->mParam0 != 0) {
            requestAction(8244u);
        } else {
            requestAction(8243u);
        }
        this->cAction::mRno = this->cAction::mRno + 1u;
    }
}

void cJob02WallJumpPre::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02WallJump::MyDTI::newInstance() const {
    return new (16u) cJob02WallJump;
}

void cJob02WallJump::preInit() {
    cAction::preInit();
    if (mpModel->isMaster()) {
        if (mpModel->isHuman()) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            if (pHm != nullptr) {
                pHm->setFinalDirByFrame(pHm->mWallJumpInfo.mMoveDir, 6.0f);
            }
        }
    }
}

void cJob02WallJump::init() {
    this->cHumanActBase::init();
    if (!mpHuman->isMaster()) {
        f32 angle = cContextInterface::getMoveAngle(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter);
        mpHuman->setFinalAngleYByFrame(angle, 6.0f);
        if (mpParam->mParam0 != 0) {
            mJumpParamCtrl.initialize(mpHuman, 1u, 19u, false);
        } else {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 19u);
        }
    } else {
        if (mpParam->mParam0 != 0) {
            mJumpParamCtrl.initialize(mpHuman, 1u, 19u, false);
        } else {
            mJumpParamCtrl.initializeY(mpHuman, 1u, 19u);
        }
    }
}

void cJob02WallJump::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    mpHuman->mIsLandActJudge = true;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    requestAction(25u);
}

void cJob02WallJump::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02SecondJump::MyDTI::newInstance() const {
    return new (16u) cJob02SecondJump;
}

void cJob02SecondJump::init() {
    cHumanActBase::init();
    mpHuman->setDDOMotion(nHuman::MOT_JOB02_SECOND_JUMP, true, 0, -1.0f, 0.0f, 1.0f);
    u32 JPIndex = 12;
    s32 level, param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0104, level, param, 0)) {
        switch (level) {
        case 1:
            JPIndex = 13;
            break;
        case 2:
            JPIndex = 14;
            break;
        case 3:
            JPIndex = 15;
            break;
        case 4:
            JPIndex = 16;
            break;
        case 5:
            JPIndex = 17;
            break;
        case 6:
            JPIndex = 18;
            break;
        }
    }
    if (mpParam->getParam0() == 0) {
        mpHuman->mVelocity = MtVector3::Zero;
        mJumpParamCtrl.initializeY(mpHuman, 1, JPIndex);
    } else {
        mJumpParamCtrl.initialize(mpHuman, 1, JPIndex, false);
    }
    mSeqCancelReserve = nHuman::SEQ_C_SPECIAL_0;
    mSeqCancel = nHuman::SEQ_C_SPECIAL_1;
    mChangeBattoleModeReserve = false;
    mpHuman->mpJob02->countupSecondJump();
}

void cJob02SecondJump::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 2;
    mpHuman->onLandActJudge();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mpHuman->isMaster()) {
        if (mpHuman->getInputPtr()->mBtnInfo.trg.dash || mChangeBattoleModeReserve) {
            if (nHumanActUtility::cheakSequence(*mpHuman, mSeqCancelReserve, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
                mChangeBattoleModeReserve = true;
            } else if (nHumanActUtility::cheakSequence(*mpHuman, mSeqCancel, nHuman::SEQ_PAGE_CANCEL_SEQ, MOT_BASE)) {
                if (mpHuman->isBattleModel()) {
                    requestAction(nHuman::ACT_PAY_SWORD_AIR);
                } else {
                    requestAction(nHuman::ACT_DRAWN_SWORD_AIR);
                }
            }
        }
    }
}

void cJob02SecondJump::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02FallFromCS06::MyDTI::newInstance() const {
    return new (16u) cJob02FallFromCS06;
}

void cJob02FallFromCS06::init() {
    cHumanActBase::init();
    u32 motNo = nHuman::MOT_JUMP_LOOP_FORWARD;
    motNo = mpParam->getParam0();
    changeJobCommonMotion(motNo);
    mpHuman->setDDOMotion(motNo, false, 1, -1.0f, 5.0f, 1.0f);
    mJumpParamCtrl.initializeG(mpHuman, 1, 54);
}

void cJob02FallFromCS06::move() {
    this->cHumanActBase::move();
    uHuman* t1 = mpHuman;
    u64 t2 = t1->mObjStatus;
    t1->mObjStatus = t2 | 2ul;
    t1->onLandActJudge();
    mJumpParamCtrl.updateParam(t1);
    uHuman* t4 = mpHuman;
    mJumpParamCtrl.updatePadAdjustPos(t4);
}

MtObject* cJob02WireReady::MyDTI::newInstance() const {
    return new (16u) cJob02WireReady;
}

void cJob02WireReady::init() {
    cJob02WireBase::init();
    mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_WIRE_READY_BOTTOM, true, 0, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_WIRE_READY_TOP, true, 0, -1.0f, 0.0f, 1.0f);
    mIsConstHand = false;
    if (mpModel->isMaster() && mpModel->isPlayer()) {
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        MtVector3 cameraVec = pCamera->getTargetPos() - pCamera->getCameraPos();
        cameraVec.y = 0.0f;
        cameraVec = cameraVec.normalizeFast();
        if (cameraVec.length() >= 0.001f) {
            mpModel->mpRotateCtrl->setFinalDir(cameraVec, 0.436332345f);
        }
    }
}

void cJob02WireReady::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (mpHuman->getWireModel() != nullptr) {
        f32 t0 = mpModel->getMotionFrame(0u);
        if (t0 >= 10.0f) {
            uJobEquip* pMod = mpHuman->getWireModel();
            if (pMod != nullptr) {
                pMod->mPartsDisp[0] = (pMod->mPartsDisp[0] & 0xFFFFFFF9u) | 4u;
            }
            mIsConstHand = true;
            if (mpModel->isMaster()) {
                f32 t1 = mpModel->getMotionFrame(0u);
                if (t1 >= 25.0f) {
                    endAction();
                }
            }
        } else {
            if (mpModel->isMaster()) {
                f32 t1 = mpModel->getMotionFrame(0u);
                if (t1 >= 25.0f) {
                    endAction();
                }
            }
        }
    } else {
        endAction();
    }
}

void cJob02WireReady::moveAfter() {
    this->cAction::moveAfter();
    if (!mIsConstHand) {
        return;
    }
    setWireJointPos(false, MtVector3::Zero);
}

void cJob02WireReady::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

MtObject* cJob02WireWait::MyDTI::newInstance() const {
    return new (16u) cJob02WireWait;
}

void cJob02WireWait::init() {
    this->cHumanActBase::init();
    f32 frame = mpModel->getMotionFrame(0u);
    mpModel->setDDOMotion(MOT_BASE, 1075u, true, 0u, -1.0f, frame, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1074u, true, 0u, -1.0f, frame, 1.0f);
}

void cJob02WireWait::move() {
    cHumanActBase::move();
    if (!checkWireModel()) {
        endAction();
        return;
    }
    setWireJointPos(false, MtVector3::Zero);
    if (mpModel->isMaster() && mpModel->isPlayer()) {
        uCameraGame* pCam = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCam != nullptr) {
            MtVector3 tagVec = (pCam->getTargetPos() - pCam->getCameraPos()).normalizeFast();
            MtVector3 tagPos = pCam->getCameraPos() + tagVec * 1000.0f;
            mpModel->getContextInterface().setTargetPos(tagPos);
        }
    }
    mpHuman->mObjStatus |= 1;
}

void cJob02WireWait::moveAfter() {
    this->cAction::moveAfter();
    setWireJointPos(false, MtVector3::Zero);
}

void cJob02WireWait::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

MtObject* cJob02WireWaitAir::MyDTI::newInstance() const {
    return new (16u) cJob02WireWaitAir;
}

void cJob02WireWaitAir::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1034u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob02WireWaitAir::move() {
    this->cHumanActBase::move();
    if (mpHuman->getWireModel() != nullptr) {
        mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    } else {
        endAction();
    }
}

void cJob02WireWaitAir::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

MtObject* cJob02WireThrow::MyDTI::newInstance() const {
    return new (16u) cJob02WireThrow;
}

void cJob02WireThrow::init() {
    this->cJob02WireThrowBase::init();
    createTargetPos(true, false, -1.0f, -1.0f);
    mThrowDir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(mThrowDir, 0.3490659f);
    mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_WIRE_THROW_BOTTOM, false, 0, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_WIRE_THROW_TOP, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
}

void cJob02WireThrow::move() {
    this->cJob02WireThrowBase::move();
    mpHuman->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsThrowMove) {
            MtVector3 TmpTargetPos = mWireTargetPos;
            createTargetPos(true, false, -1.0f, -1.0f);
            MtVector3 Dir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
            f32 dot = Dir.innerProduct(mThrowDir);
            if (dot < 0.70710671f) {
                mWireTargetPos = TmpTargetPos;
            }
            mIsThrowMove = true;
            getHandJointPos(mWireTsumePos);
            mOldColPos = mWireTsumePos;
            mRno0++;
        }
        break;
    case 1:
        {
            uJobEquip* pWire = mpHuman->getWireModel();
            if (pWire != nullptr) {
                uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
                uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
                if (pJntWire != nullptr && pJntPl != nullptr) {
                    mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
                }
                moveWire(true);
                mpHuman->getObjCollisionPtr()->killNode(15, nHuman::COL_PROG_WIRE);
                if ((mIsThrowMove && !mIsReverse) || mIsWireScrHitNow) {
                    cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(15, nHuman::COL_PROG_WIRE, false, 0xffffffff);
                    if (pNode != nullptr) {
                        pNode->mWmat = MtMatrix::Identity;
                        const cCollNode* pColNode = pNode->getCollNode();
                        cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                        f32 length;
                        pGeom->mOffset0 = mOldColPos;
                        pGeom->mOffset1 = mWireTsumePos;
                        mOldColPos = pGeom->mOffset1;
                    }
                }
            }
            if (mIsCatch) {
                mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_WIRE_THROW_BACK_BOTTOM, false, 0, -1.0f, 13.0f, 1.0f);
                mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_WIRE_THROW_BACK_TOP, false, 0, -1.0f, 13.0f, 1.0f);
                mRno0++;
            }
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob02WireThrow::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02WireThrow::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
}

MtObject* cJob02WireThrowAir::MyDTI::newInstance() const {
    return new (16u) cJob02WireThrowAir;
}

void cJob02WireThrowAir::init() {
    this->cJob02WireThrowBase::init();
    createTargetPos(true, false, -1.0f, -1.0f);
    MtVector3 dir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(dir, 0.3490659f);
    mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_WIRE_THROW_AIR_BOTTOM, false, 0, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_WIRE_THROW_AIR_TOP, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mpHuman->getActionRequestPtr()->setLandAction(-1);
    mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_FALL);
}

void cJob02WireThrowAir::move() {
    this->cJob02WireThrowBase::move();
    mpHuman->mObjStatus |= 2;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsThrowMove) {
            createTargetPos(true, false, -1.0f, -1.0f);
            mpHuman->onLandActJudge();
            mIsThrowMove = true;
            getHandJointPos(mWireTsumePos);
            mOldColPos = mWireTsumePos;
            mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 11);
            mRno0++;
        }
        break;
    case 1:
        {
            uJobEquip* pWire = mpHuman->getWireModel();
            if (pWire != nullptr) {
                uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
                uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
                if (pJntWire != nullptr && pJntPl != nullptr) {
                    mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
                }
                moveWire(true);
                mpHuman->getObjCollisionPtr()->killNode(15, nHuman::COL_PROG_WIRE);
                if ((mIsThrowMove && !mIsReverse) || mIsWireScrHitNow) {
                    cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(15, nHuman::COL_PROG_WIRE, false, 0xffffffff);
                    if (pNode != nullptr) {
                        pNode->mWmat = MtMatrix::Identity;
                        const cCollNode* pColNode = pNode->getCollNode();
                        cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                        f32 length;
                        pGeom->mOffset0 = mOldColPos;
                        pGeom->mOffset1 = mWireTsumePos;
                        mOldColPos = pGeom->mOffset1;
                    }
                }
            }
            if (mIsCatch) {
                mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_WIRE_THROW_BACK_AIR_BOTTOM, false, 0, -1.0f, 13.0f, 1.0f);
                mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_WIRE_THROW_BACK_AIR_TOP, false, 0, -1.0f, 13.0f, 1.0f);
                mRno0++;
            }
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob02WireThrowAir::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02WireThrowAir::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
}

MtObject* cJob02WireJumpBase::MyDTI::newInstance() const {
    return new (16u) cJob02WireJumpBase;
}

void cJob02WireJumpBase::init() {
    cJob02WireBase::init();
    
    mSpeed = mpHuman->getJobAdjustParam(0x28);
    
    cContextInterface& pInterface = mpHuman->getContextInterface();
    if (mpModel->isMaster()) {
        pInterface.setTargetPos(mpHuman->mpJob02->getWireHitPos());
    }
    mTargetPos = pInterface.getTargetPos();
    
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    MtVector3 effPos(mTargetPos);
    effPos.y += 50.0f;
    param.setPos(effPos);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 0, param, mpHuman);
    
    if (mpHuman->getActionRequestPtr()) {
        mpHuman->getActionRequestPtr()->setLandAction(-1);
    }
    
    MtVector3 dir = (mTargetPos - mpModel->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(dir, 3.141593f);
    
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    
    mWireJumpTime = 0.0f;
}

void cJob02WireJumpBase::move() {
    cHumanActBase::move();
    switch (mRno0) {
    case 0: {
        mpHuman->mObjStatus |= mPreMoveStatus;
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 || isActionMotionEnd(MOT_BASE)) {
            mpHuman->mObjStatus = 2;
            mpModel->setDDOMotion(MOT_BASE, mMoveMotNoBottom, true, 0, -1.0f, 0.0f, 1.0f);
            mpModel->setDDOMotion(MOT_BLEND1, mMoveMotNoTop, true, 0, -1.0f, 0.0f, 1.0f);
            if (!nDDOMath::isFront(mpModel->getWorldPos(), mTargetPos, mpModel->getAngle().y, 1.0471977f)) {
                requestAction(nHuman::ACT_DASH_LAND);
            } else {
                MtVector3 vec = (mTargetPos - mpModel->getWorldPos()).normalize();
                mpModel->mVelocity = vec * mSpeed;
                mRno0++;
            }
        }
        break;
    }
    case 1: {
        mpHuman->mObjStatus |= 2;
        if (mpHuman->isMaster()) {
            if (!nDDOMath::isFront(mpModel->getWorldPos(), mTargetPos, mpModel->getAngle().y, 1.57079649f)) {
                sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
                sCollision::TriangleInfo tri;
                f32 UnderLength = mpHuman->getJobAdjustParam(0x29) + 200.0f;
                param.setCollisionTarget(1, mpHuman->getScrCollisionPtr()->getFilter(), 1, true);
                MtLineSegment sg;
                sg.p0 = mpHuman->getWorldPos() + MtVector3::AxisY * 100.0f;
                sg.p1 = mpHuman->getWorldPos() - MtVector3::AxisY * UnderLength;
                u32 hit = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(sg, false, &tri, param);
                if (hit != 0) {
                    f32 axixYLength = mpHuman->mWmat.m[3].y - tri.hit_pos.y;
                    f32 checkheight = mpHuman->getJobAdjustParam(0x29);
                    if (axixYLength >= checkheight) {
                        mpHuman->getActionRequestPtr()->requestAction(8222);
                    } else {
                        mpHuman->getActionRequestPtr()->requestAction(8219);
                    }
                } else {
                    mpHuman->getActionRequestPtr()->requestAction(8222);
                }
            }
        }
        mWireJumpTime += mpHuman->getDeltaTime();
        if (mWireJumpTime >= 150.0f) {
            mpHuman->getActionRequestPtr()->requestAction(8222);
        }
        break;
    }
    }
}

void cJob02WireJumpBase::moveAfter() {
    this->cAction::moveAfter();
    MtVector3 wirePos;
    wirePos.x = mTargetPos.x;
    wirePos.y = mTargetPos.y + 50.0f;
    wirePos.z = mTargetPos.z;
    setWireJointPos(true, wirePos);
}

void cJob02WireJumpBase::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob02WireJumpBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mTargetPos.x = offset.x + mTargetPos.x;
    mTargetPos.y = offset.y + mTargetPos.y;
    mTargetPos.z = offset.z + mTargetPos.z;
}

MtObject* cJob02WireJump::MyDTI::newInstance() const {
    return new (16u) cJob02WireJump;
}

void cJob02WireJump::init() {
    this->cJob02WireJumpBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1083u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1082u, true, 0u, -1.0f, 0.0f, 1.0f);
    mMoveMotNoBottom = 1085;
    mMoveMotNoTop = 1084;
    mPreMoveStatus = 1;
}

MtObject* cJob02WireJumpAir::MyDTI::newInstance() const {
    return new (16u) cJob02WireJumpAir;
}

void cJob02WireJumpAir::init() {
    this->cJob02WireJumpBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1103u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1102u, true, 0u, -1.0f, 0.0f, 1.0f);
    mMoveMotNoBottom = 1105;
    mMoveMotNoTop = 1104;
    mPreMoveStatus = 2;
}

MtObject* cJob02WireJumpHitKick::MyDTI::newInstance() const {
    return new (16u) cJob02WireJumpHitKick;
}

void cJob02WireJumpHitKick::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::Zero.x;
    mpModel->mAcceleration.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mpModel->mAcceleration.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mpModel->mAcceleration.z = t2;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->mVelocity.x = t0;
    mpModel->mVelocity.y = t1;
    mpModel->mVelocity.z = t2;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 1112u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mEndAction = 25;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02WireJumpHitKick::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8194ul;
    if (this->cAction::mRno0 == 1) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            requestAction(25u);
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mJumpParamCtrl.initialize(mpHuman, 1u, 4u, false);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob02WireJumpHitKick::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02WireJumpHitLand::MyDTI::newInstance() const {
    return new (16u) cJob02WireJumpHitLand;
}

void cJob02WireJumpHitLand::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1110u, true, 1u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    }
    mJumpParamCtrl.initializeY(mpHuman, 1u, 5u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02WireJumpHitLand::move() {
    this->cHumanActBase::move();
    u64 t0 = mpModel->mObjStatus;
    mpModel->mObjStatus = t0 | 8192ul;
    if (this->cAction::mRno0 == 1) {
        mpModel->mObjStatus = t0 | 8193ul;
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            mpModel->mObjStatus = t0 | 8194ul;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mpHuman->mVelocity.x = 0.0f;
                mpHuman->mVelocity.z = 0.0f;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
            if (mpHuman->getScrCollisionPtr()->isHitLand()) {
                mpHuman->mVelocity.x = 0.0f;
                mpHuman->mVelocity.z = 0.0f;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob02WireJumpHitLand::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02WireReadyEnd::MyDTI::newInstance() const {
    return new (16u) cJob02WireReadyEnd;
}

void cJob02WireReadyEnd::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1077u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1076u, true, 0u, -1.0f, 0.0f, 1.0f);
    mIsHandConst = true;
}

void cJob02WireReadyEnd::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (mpHuman->getWireModel() != nullptr) {
        f32 t0 = mpModel->getMotionFrame(0u);
        if (t0 >= 4.0f) {
            uJobEquip* pMod = mpHuman->getWireModel();
            if (pMod != nullptr) {
                pMod->mPartsDisp[0] = (pMod->mPartsDisp[0] & 0xFFFFFFF9u) | 2u;
            }
            mIsHandConst = false;
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                endAction();
            }
        }
    } else {
        endAction();
    }
}

void cJob02WireReadyEnd::moveAfter() {
    this->cAction::moveAfter();
    if (!mIsHandConst) {
        return;
    }
    setWireJointPos(false, MtVector3::Zero);
}

void cJob02WireReadyEnd::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    uJobEquip* pMod = mpHuman->getWireModel();
    if (pMod == nullptr) {
        return;
    }
    pMod->mPartsDisp[0] = (pMod->mPartsDisp[0] & 0xFFFFFFF9u) | 2u;
}

MtObject* cJob02WireLand::MyDTI::newInstance() const {
    return new (16u) cJob02WireLand;
}

void cJob02WireLand::init() {
    this->cHumanActBase::init();
}

void cJob02WireLand::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
    if (mpHuman->getWireModel() != nullptr) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        endAction();
    }
}

void cJob02WireLand::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

MtObject* cJob02WireJumpFall::MyDTI::newInstance() const {
    return new (16u) cJob02WireJumpFall;
}

void cJob02WireJumpFall::init() {
    this->cHumanActBase::init();
    mJumpParamCtrl.initializeG(mpHuman, 1u, 9u);
    mpModel->setDDOMotion(MOT_BASE, 1113u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob02WireJumpFall::move() {
    this->cHumanActBase::move();
    mpModel->mObjStatus = 2;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

MtObject* cJob02WireJumpThroughLand::MyDTI::newInstance() const {
    return new (16u) cJob02WireJumpThroughLand;
}

void cJob02WireJumpThroughLand::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 1111u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    }
    mJumpParamCtrl.initializeY(mpHuman, 1u, 5u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02WireJumpThroughLand::move() {
    this->cHumanActBase::move();
    if (this->cAction::mRno0 == 1) {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mpHuman->mVelocity.x = 0.0f;
                mpHuman->mVelocity.z = 0.0f;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
            if (mpHuman->getScrCollisionPtr()->isHitLand()) {
                mpHuman->mVelocity.x = 0.0f;
                mpHuman->mVelocity.z = 0.0f;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob02WireJumpThroughLand::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02AttackAirL00::MyDTI::newInstance() const {
    return new (16u) cJob02AttackAirL00;
}

void cJob02AttackAirL00::init() {
    this->cHumanActBase::init();
    this->cAction::mRno = 0;
    mpHuman->setDDOMotion(MOT_BASE, 1052u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpParam->mParam0 != 0) {
        mJumpParamCtrl.initialize(mpHuman, 1u, 7u, true);
    } else {
        mJumpParamCtrl.initializeY(mpHuman, 1u, 2u);
    }
    if (mpHuman->getActionRequestPtr() == nullptr) {
        return;
    }
    mpHuman->getActionRequestPtr()->mLandAction = 8200;
}

void cJob02AttackAirL00::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    if (this->cAction::mRno == 1) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, 1053u, true, 0u, -1.0f, 0.0f, 1.0f);
                if (mpParam->mParam0 != 0) {
                    mJumpParamCtrl.addInitialize(mpHuman, 1u, 8u, true);
                } else {
                    mJumpParamCtrl.addInitialize(mpHuman, 1u, 3u, true);
                }
                this->cAction::mRno = this->cAction::mRno + 1u;
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
        }
    }
}

void cJob02AttackAirL00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02AttackAirLLand00::MyDTI::newInstance() const {
    return new (16u) cJob02AttackAirLLand00;
}

void cJob02AttackAirLLand00::init() {
    this->cHumanActBase::init();
    f32 t0 = mpHuman->getJobAdjustParam(69u);
    f32 t2 = mpHuman->getJobAdjustParam(70u);
    if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t0)) {
        mpHuman->setDDOMotion(MOT_BASE, 1054u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t2)) {
            mpHuman->setDDOMotion(MOT_BASE, 1055u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 1056u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
}

void cJob02AttackAirLLand00::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02AttackAirLLand00::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02Evasion00::MyDTI::newInstance() const {
    return new (16u) cJob02Evasion00;
}

void cJob02Evasion00::init() {
    cHumanActBase::init();
    u32 motNo = nHuman::MOT_EVASION;
    changeJobCommonMotion(motNo);
    mpHuman->setDDOMotion(motNo, true, 1, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mSpeed = mpHuman->getJobAdjustParam(0xb);
    f32 invincibleTime = mpHuman->getJobAdjustParam(0x12);
    nHumanActUtility::setInvincibleTime(*mpHuman, invincibleTime, true);
    mAbilityRate = 1.0f;
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        if (mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0113, level, param, 0)) {
            mAbilityRate = static_cast<f32>(param) / 100.0f;
        }
    }
    mSpeed *= mAbilityRate;
    mpHuman->mVelocity = mpHuman->getFinalQuat().getDirection() * mSpeed;
    setFallAction(nHuman::ACT_JOB_02_BASE_EVASION_FALL);
    mIsEvaCol = false;
    if (motNo == nHuman::MOT_EVASION) {
        mIsEvaCol = true;
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 0x6d, false, 0xffffffff);
    }
    mIsRotManual = false;
    mpHuman->setPawnEscapeInvincible();
}

void cJob02Evasion00::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 0x40000001;
    s32 ab_lv;
    s32 ab_param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0355, ab_lv, ab_param, 0)) {
        f32 ab_value = static_cast<f32>(ab_param) / 100.0f;
        mpHuman->mStaminaCtrl.setExtDecreaseRate(ab_value * mpHuman->mStaminaCtrl.mExtDecreaseRate);
    }
    if (mpHuman->isMaster()) {
        if (mIsRotManual) {
            f32 rotSpeed = getRotSpeed();
            f32 angle;
            if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                angle = mpHuman->getInputPtr()->mMoveInfo.angle;
            } else {
                angle = mpHuman->mpRotateCtrl->getFinalAngleY();
            }
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, rotSpeed * 0.0174532942f);
        } else {
            if (!mpHuman->mpRotateCtrl->mIsBusy) {
                mIsRotManual = true;
            }
        }
    }
    f32 accel;
    if (mpHuman->getMotionFrame(MOT_BASE) >= mpHuman->getJobAdjustParam(13)) {
        accel = mpHuman->getJobAdjustParam(14);
    } else {
        accel = mpHuman->getJobAdjustParam(12);
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
    accel *= mAbilityRate;
    mSpeed = nDDOMath::accelerate(mSpeed, accel * mpHuman->mDeltaTime);
    f32 tmpY = mpHuman->mVelocity.y;
    if (mSpeed > 0.0f) {
        mpHuman->mVelocity = mpHuman->mQuat.getDirection() * mSpeed;
        mpHuman->mVelocity.y = tmpY;
    } else {
        mpHuman->mVelocity = MtVector3::Zero;
        mpHuman->mVelocity.y = tmpY;
    }
    if (mIsEvaCol && mpHuman->mInvincibleTime <= 0.0f) {
        mpHuman->getObjCollisionPtr()->killNode(1, 109);
        mIsEvaCol = false;
    }
}

void cJob02Evasion00::final() {
    this->cHumanActBase::final();
    if (!mIsEvaCol) {
        return;
    }
    mpHuman->getObjCollisionPtr()->killNode(1u, 109u);
}

MtObject* cJob02EvasionFall::MyDTI::newInstance() const {
    return new (16u) cJob02EvasionFall;
}

void cJob02EvasionFall::init() {
    f32 t0 = mpModel->mVelocity.x;
    f32 t1 = mpModel->mVelocity.y;
    f32 t2 = mpModel->mVelocity.z;
    this->cHumanActBase::init();
    mpHuman->mVelocity.x = t0;
    mpHuman->mVelocity.y = t1;
    mpHuman->mVelocity.z = t2;
    mpHuman->mVelocity.pad_ = 0.0f;
    mJumpParamCtrl.initializeG(mpHuman, 1u, 55u);
    this->cAction::mRno = 0;
}

void cJob02EvasionFall::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40000002ul;
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (this->cAction::mRno != 0) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        u32 motNo = 17;
        changeJobCommonMotion(motNo);
        mpHuman->setDDOMotion(MOT_BASE, motNo, true, 0u, -1.0f, 0.0f, 1.0f);
        this->cAction::mRno = this->cAction::mRno + 1u;
    }
}

void cJob02EvasionFall::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02ClimeEnemyAttack::MyDTI::newInstance() const {
    return new (16u) cJob02ClimeEnemyAttack;
}

void cJob02ClimeEnemyAttack::init() {
    cHumanActEnemyClimbBase::init();
    mRno = 0;
    mSeqCnt = 0;
    mIsSpeedUp = false;
    mIsGrowUp = false;
    mSkillLv = mpHuman->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02);
    if (mSkillLv > nHuman::HM_SKILL_LV_NONE) {
        mIsGrowUp = true;
    }
    if (mIsGrowUp) {
        mLoopMax = static_cast<u32>(mpHuman->getJobAdjustParam(9));
    } else {
        mLoopMax = static_cast<u32>(mpHuman->getJobAdjustParam(4));
    }
    mMotSpeed = mpHuman->getJobAdjustParam(5);
    mLoopCount = 0;
    mpHuman->setDDOMotion(nHuman::MOT_JOB02_CLIMB_ENEMY_ATTACK_START, true, 0, -1.0f, 0.0f, 1.0f);
    setInterpolatePos4AtkAct(*mpHuman, 20.0f);
    nDDOUtility::requestOnTutorialFlg(51);
    mActTime = 0.0f;
    mpHuman->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
}

void cJob02ClimeEnemyAttack::move() {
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
        if (mpHuman->getActionRequestPtr()) {
            mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_FALL);
        }
        return;
    }
    if (mIsGrowUp && !mIsSpeedUp) {
        u32 border = static_cast<u32>(mpHuman->getJobAdjustParam(72));
        if (mLoopCount >= border) {
            mMotSpeed = mpHuman->getJobAdjustParam(8);
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            sEffectExt::EfcParam param;
            param.setParent(mpHuman, -1);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 1, param, mpHuman);
            mpHuman->requestOutline(sEffectExt::OUTLINE_CHARGE_CMP);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 110, mpHuman, mpHuman, 2);
            mIsSpeedUp = true;
        }
    }
    if (mActTime >= 15.0f) {
        mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
    }
    mActTime += mpHuman->getDeltaTime();
    switch (mRno) {
    case 0:
        if (!isActionMotionEnd(MOT_BASE)) {
            break;
        }
        ++mRno;
    case 1: {
        mpHuman->setDDOMotion(nHuman::MOT_JOB02_CLIMB_ENEMY_ATTACK_LOOP, false, 0, -1.0f, 0.0f, mMotSpeed);
        uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
        cpInput::unBtnInfo btnInfo;
        btnInfo.raw = 1;
        if (mpModel->isMaster()) {
            mpHuman->getInputPtr()->startRendaCheck(pMot->getFrameMax() - 2.0f, 2, btnInfo, mMotSpeed);
        }
        ++mRno;
    }
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            ++mLoopCount;
            if (mLoopCount < mLoopMax) {
                uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
                pMot->setSpeed(mMotSpeed);
                cpInput::unBtnInfo btnInfo;
                btnInfo.raw = 1;
                if (mpModel->isMaster()) {
                    mpHuman->getInputPtr()->startRendaCheck(pMot->getFrameMax() - 2.0f, 2, btnInfo, mMotSpeed);
                }
            } else {
                mpHuman->setDDOMotion(nHuman::MOT_JOB02_CLIMB_ENEMY_ATTACK_END, true, 0, -1.0f, 0.0f, 1.0f);
                updateFinalQuatAndVelocity(0.0f, cHumanActBase::UPDATE_VELOCITY_NONE);
                mpHuman->setVelocity(MtVector3::Zero);
                ++mRno;
            }
        }
        break;
    case 3:
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        break;
    }
}

void cJob02ClimeEnemyAttack::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
    mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
}

MtObject* cJob02ClimeEnemyAttackEnd::MyDTI::newInstance() const {
    return new (16u) cJob02ClimeEnemyAttackEnd;
}

void cJob02ClimeEnemyAttackEnd::init() {
    this->cHumanActEnemyClimbBase::init();
    this->cAction::mRno = 0;
}

void cJob02ClimeEnemyAttackEnd::move() {
    this->cHumanActBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 32ul;
    debugDispTargetPos(*mpHuman);
    followCapsule(&mpHuman->mEnemyClimbInfo, mpHuman);
    if (findClimbCapsuleError()) {
        if (this->cAction::mRno == 1) {
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            if (this->cAction::mRno == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpHuman->setDDOMotion(MOT_BASE, 1067u, true, 0u, -1.0f, 0.0f, 1.0f);
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
            }
        }
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mRequestActionReq = 25;
        }
    }
}

void cJob02ClimeEnemyAttackEnd::final() {
    this->cHumanActEnemyClimbBase::final();
    mpHuman->setPivotActive(false);
}

MtObject* cJob02Custom01Base::MyDTI::newInstance() const {
    return new (16u) cJob02Custom01Base;
}

MtObject* cJob02Custom01::MyDTI::newInstance() const {
    return new (16u) cJob02Custom01;
}

void cJob02Custom01::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    cState* t0 = mpHuman->getActionState();
    if (t0 != nullptr) {
        if (isCustomSKillBuildUp()) {
            f32 t1 = mpHuman->getJobAdjustParam(28u);
            cStateJob02_CS01* pState = static_cast<cStateJob02_CS01*>(t0);
            pState->mLoopNum = static_cast<int>(t1) + 1;
            pState->mLoopNumMax = static_cast<int>(t1) + 1;
            mpHuman->mVelocity.x = 0.0f;
            mpHuman->mVelocity.z = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, 1124u, true, 1u, -1.0f, 0.0f, 1.0f);
            mMoveSpeed = 0.0f;
            mMoveAcc = 0.0f;
            mDashDistance = 0.0f;
            mDashDistanceMax = 0.0f;
            if (isCustomSKillBuildUp()) {
                mDashDistanceMax = mpHuman->getJobAdjustParam(20u);
                mMoveSpeed = mpHuman->getJobAdjustParam(22u);
                mMoveAcc = mpHuman->getJobAdjustParam(24u);
            } else {
                mDashDistanceMax = mpHuman->getJobAdjustParam(19u);
                mMoveSpeed = mpHuman->getJobAdjustParam(21u);
                mMoveAcc = mpHuman->getJobAdjustParam(23u);
            }
        } else {
            f32 t1 = mpHuman->getJobAdjustParam(27u);
            cStateJob02_CS01* pState = static_cast<cStateJob02_CS01*>(t0);
            pState->mLoopNum = static_cast<int>(t1) + 1;
            pState->mLoopNumMax = static_cast<int>(t1) + 1;
            mpHuman->mVelocity.x = 0.0f;
            mpHuman->mVelocity.z = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, 1124u, true, 1u, -1.0f, 0.0f, 1.0f);
            mMoveSpeed = 0.0f;
            mMoveAcc = 0.0f;
            mDashDistance = 0.0f;
            mDashDistanceMax = 0.0f;
            if (isCustomSKillBuildUp()) {
                mDashDistanceMax = mpHuman->getJobAdjustParam(20u);
                mMoveSpeed = mpHuman->getJobAdjustParam(22u);
                mMoveAcc = mpHuman->getJobAdjustParam(24u);
            } else {
                mDashDistanceMax = mpHuman->getJobAdjustParam(19u);
                mMoveSpeed = mpHuman->getJobAdjustParam(21u);
                mMoveAcc = mpHuman->getJobAdjustParam(23u);
            }
        }
    } else {
        mpHuman->mVelocity.x = 0.0f;
        mpHuman->mVelocity.z = 0.0f;
        mpHuman->setDDOMotion(MOT_BASE, 1124u, true, 1u, -1.0f, 0.0f, 1.0f);
        mMoveSpeed = 0.0f;
        mMoveAcc = 0.0f;
        mDashDistance = 0.0f;
        mDashDistanceMax = 0.0f;
        if (isCustomSKillBuildUp()) {
            mDashDistanceMax = mpHuman->getJobAdjustParam(20u);
            mMoveSpeed = mpHuman->getJobAdjustParam(22u);
            mMoveAcc = mpHuman->getJobAdjustParam(24u);
        } else {
            mDashDistanceMax = mpHuman->getJobAdjustParam(19u);
            mMoveSpeed = mpHuman->getJobAdjustParam(21u);
            mMoveAcc = mpHuman->getJobAdjustParam(23u);
        }
    }
    mIsAttack = false;
    mIsHoming = false;
}

void cJob02Custom01::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    if (mRno == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_LOOP, true, 1, 5.0f, 0.0f, 1.0f);
            mRno++;
        }
    }
    mMoveDir = mpHuman->getWorldMatrix(-1).m[2];
    updateMoveAndPos();
    f32 dis = mpHuman->mMoveVelocity.length() * mpHuman->getDeltaTime();
    mDashDistance += dis;
    if (mDashDistance > mDashDistanceMax) {
        mIsAttack = true;
    }
    if (mpHuman->isAttackTestHit(0x1ffff8f)) {
        mIsAttack = true;
    }
    if (mpHuman->isMaster()) {
        if (!mIsHoming) {
            if (!mpHuman->mpRotateCtrl->mIsBusy) {
                mIsHoming = true;
            }
        } else {
            f32 speed = mpHuman->getJobAdjustParam(29);
            f32 angle = nHumanActUtility::getAttackAngleY3(*mpHuman, -1.0f);
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, speed * 0.017453294f);
        }
    }
    if (mIsAttack) {
        mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB02_CUSTOM01_ATTACK1);
        mpHuman->getActionRequestPtr()->setRequestActionNoSend(true);
    }
}

void cJob02Custom01::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom01_attack01::MyDTI::newInstance() const {
    return new (16u) cJob02Custom01_attack01;
}

void cJob02Custom01_attack01::init() {
    cHumanCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM01;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mIsAttackHit = false;
    mIsRightAttack = false;
    mIsFinish = true;
    mIsCorrectAngle = false;
    mIsMotionTransOn = false;
    cStateJob02_CS01* pState = getCurrentStateCS01();
    if (pState != nullptr) {
        mIsRightAttack = pState->getRightFlag();
        s32 num = pState->getLoopNum();
        if (num >= 2) {
            mIsFinish = false;
        }
    }
    if (isCustomSKillBuildUp()) {
        f32 speed = mpHuman->getJobAdjustParam(22);
        mpModel->mVelocity = mpHuman->getQuat().getDirection() * speed;
    } else {
        f32 speed = mpHuman->getJobAdjustParam(21);
        mpModel->mVelocity = mpHuman->getQuat().getDirection() * speed;
    }
    if (mIsFinish) {
        if (mIsRightAttack) {
            mTurnMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_TURN_R;
            mAttackMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_CUT_R_FIN;
        } else {
            mTurnMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_TURN_L;
            mAttackMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_CUT_L_FIN;
        }
    } else {
        if (mIsRightAttack) {
            mTurnMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_TURN_R;
            mAttackMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_CUT_R;
        } else {
            mTurnMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_TURN_L;
            mAttackMotionNo = nHuman::MOT_JOB02_CUSTOM02_KAMAITACHI_CUT_L;
        }
    }
    mIsAttackTargetExist = false;
    mAttackTargetPos = MtVector3::Zero;
}

void cJob02Custom01_attack01::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    switch (this->cAction::mRno) {
        case 0:
        {
            if (turnCheck()) {
                this->cAction::mRno = 1;
                mStartFrame = 3.0f;
                goto region_286127;
            } else {
                this->cAction::mRno = 2;
                mStartFrame = 0.0f;
                goto region_286127;
            }
            break;
        }
        case 1:
        {
            if (!isActionMotionEnd(MOT_BASE)) {
                goto region_286127;
            } else {
                this->cAction::mRno = 2;
                goto region_285ea9;
            }
            break;
        }
        case 2:
        {
            goto region_285ea9;
        }
        case 3:
        {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
                if (!mIsCorrectAngle) {
                    mJumpParamCtrl.initialize(mpHuman, 1u, 10u, false);
                    correctAngle();
                    mIsCorrectAngle = true;
                }
            } else {
                if (!mIsCorrectAngle) {
                    goto region_286030;
                }
            }
            break;
        }
        default:
        {
            goto region_286127;
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    region_286030:;
    if (mpHuman->isAttackHit(0x1FFFF8Fu)) {
        mIsAttackHit = true;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        if (mIsAttackHit) {
            if (!mIsFinish) {
                cState* t0 = mpHuman->getActionState();
                if (t0 != nullptr) {
                    mpHuman->getActionRequestPtr()->mRequestActionReq = 4098;
                    mpHuman->getActionRequestPtr()->mRequestActionNoSend = true;
                    cStateJob02_CS01* pState = static_cast<cStateJob02_CS01*>(t0);
                    pState->mIsRight = !pState->mIsRight;
                    pState->mLoopNum = pState->mLoopNum - 1;
                }
                goto region_286127;
            }
        }
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 1) {
        if (!mIsMotionTransOn) {
            mpHuman->mVelocity.x = MtVector3::Zero.x;
            mpHuman->mVelocity.y = MtVector3::Zero.y;
            mpHuman->mVelocity.z = MtVector3::Zero.z;
            mpHuman->mVelocity.pad_ = 0.0f;
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 4624) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman) + 4624)) & 254;
            mIsMotionTransOn = true;
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
        return;
    } else {
        goto region_286127;
    }
    region_285ea9:;
    if (mIsAttackTargetExist) {
        f32 v6_10;
        f32 v6_11;
        f32 v6_12;
        if (1.1920929e-7f > __builtin_sqrtf((((mAttackTargetPos.x - mpHuman->mPos.x) * (mAttackTargetPos.x - mpHuman->mPos.x)) + ((mAttackTargetPos.y - mpHuman->mPos.y) * (mAttackTargetPos.y - mpHuman->mPos.y))) + ((mAttackTargetPos.z - mpHuman->mPos.z) * (mAttackTargetPos.z - mpHuman->mPos.z)))) {
            v6_10 = mAttackTargetPos.x - mpHuman->mPos.x;
            v6_11 = mAttackTargetPos.y - mpHuman->mPos.y;
            v6_12 = mAttackTargetPos.z - mpHuman->mPos.z;
        } else {
            v6_10 = (mAttackTargetPos.x - mpHuman->mPos.x) * (1.0f / __builtin_sqrtf((((mAttackTargetPos.x - mpHuman->mPos.x) * (mAttackTargetPos.x - mpHuman->mPos.x)) + ((mAttackTargetPos.y - mpHuman->mPos.y) * (mAttackTargetPos.y - mpHuman->mPos.y))) + ((mAttackTargetPos.z - mpHuman->mPos.z) * (mAttackTargetPos.z - mpHuman->mPos.z))));
            v6_11 = (mAttackTargetPos.y - mpHuman->mPos.y) * (1.0f / __builtin_sqrtf((((mAttackTargetPos.x - mpHuman->mPos.x) * (mAttackTargetPos.x - mpHuman->mPos.x)) + ((mAttackTargetPos.y - mpHuman->mPos.y) * (mAttackTargetPos.y - mpHuman->mPos.y))) + ((mAttackTargetPos.z - mpHuman->mPos.z) * (mAttackTargetPos.z - mpHuman->mPos.z))));
            v6_12 = (mAttackTargetPos.z - mpHuman->mPos.z) * (1.0f / __builtin_sqrtf((((mAttackTargetPos.x - mpHuman->mPos.x) * (mAttackTargetPos.x - mpHuman->mPos.x)) + ((mAttackTargetPos.y - mpHuman->mPos.y) * (mAttackTargetPos.y - mpHuman->mPos.y))) + ((mAttackTargetPos.z - mpHuman->mPos.z) * (mAttackTargetPos.z - mpHuman->mPos.z))));
        }
        MtVector3 targetDir;
        targetDir.x = v6_10;
        targetDir.y = v6_11;
        targetDir.z = v6_12;
        mpModel->setFinalDir(targetDir, 180.0f);
    }
    mpHuman->setDDOMotion(MOT_BASE, mAttackMotionNo, true, 1u, -1.0f, mStartFrame, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    this->cAction::mRno = 3;
    region_286127:;
}

bool cJob02Custom01_attack01::turnCheck() {
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return false;
    }
    if (pActParam->getParam0() == 0) {
        return false;
    }
    cGeneralPoint* gPtr = getAttackTargetPtr();
    if (gPtr == nullptr) {
        return false;
    }
    mIsAttackTargetExist = true;
    mAttackTargetPos = gPtr->mPos;
    const MtVector3& curDir = MtVector3(mpHuman->getWorldMatrix(-1).m[2]);
    MtVector3 targetDir = gPtr->mPos - mpHuman->mPos;
    f32 diffRad = nDDOMath::calcAngle(curDir, targetDir);
    f32 limitRad = mpHuman->getJobAdjustParam(26);
    limitRad *= (3.141593f / 180.0f);
    if (fabsf(limitRad) < fabsf(diffRad)) {
        f32 rot = 180.0f;
        MtMatrix mat;
        mat.setRotateY(rot * (3.141593f / 180.0f));
        MtVector3 curDir = MtVector3(mpHuman->getWorldMatrix(-1).m[2]);
        curDir = curDir.transformNormal(mat);
        mpHuman->setFinalDirByFrame(curDir, 3.0f);
        mpHuman->setDDOMotion(mTurnMotionNo, true, 1, -1.0f, 0.0f, 1.0f);
        return true;
    }
    return false;
}

void cJob02Custom01_attack01::correctAngle() {
    f32 rot = mpHuman->getJobAdjustParam(25);
    if (mIsRightAttack) {
        rot = -rot;
    }
    MtMatrix mat;
    mat.setRotateY(rot * 0.0174532942f);
    MtVector3 curDir = mpHuman->getWorldMatrix(-1).m[2];
    curDir = curDir.transformNormal(mat);
    mpHuman->setFinalDirByFrame(curDir, -1.0f);
    MtVector3 vel = mpHuman->mVelocity;
    vel = vel.transformNormal(mat);
    mpHuman->mVelocity = vel;
}

void cJob02Custom01_attack01::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob02Custom01_attack01::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mAttackTargetPos.x = offset.x + mAttackTargetPos.x;
    mAttackTargetPos.y = offset.y + mAttackTargetPos.y;
    mAttackTargetPos.z = offset.z + mAttackTargetPos.z;
}

MtObject* cJob02Custom02Begin::MyDTI::newInstance() const {
    return new (16u) cJob02Custom02Begin;
}

void cJob02Custom02Begin::init() {
    cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mBtnInfo = getSpecifiedCustomBtnInfo(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1134, true, 0, -1.0f, 0.0f, 1.0f);
}

void cJob02Custom02Begin::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    if (mpModel->isMaster()) {
        if ((mpHuman->isBeforeAttackHit() || mpHuman->isBeforeGuarded()) && mpHuman->checkEnableMenuUIAct()) {
            if (mBtnInfo.raw & mpHuman->getInputPtr()->mBtnInfo.trg.raw) {
                mpHuman->getActionRequestPtr()->requestAction(mpActMgr->getActionNo() + 1);
            }
        }
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob02Custom02Begin::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom02Finish::MyDTI::newInstance() const {
    return new (16u) cJob02Custom02Finish;
}

void cJob02Custom02Finish::init() {
    cHumanCustomBase::init();
    u32 ActNo = 0x1003;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    mpHuman->setCstmMotionList(mCustomSkillID);
    setCstmResource(mCustomSkillID);
    if (mSkillLv <= nHuman::HM_SKILL_LV_05) {
        mpModel->setDDOMotion(0x46f, true, 0, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(0x470, true, 0, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 0x10);
    if (mpHuman->isMaster()) {
        MtVector3 targetPos(MtVector3::AxisZ);
        const cGeneralPoint* pGp = mpHuman->mpKeyCommand->getAttackLockOnTarget().get();
        if (pGp != nullptr) {
            targetPos = pGp->mPos;
        } else {
            targetPos = mpHuman->getWorldPos() + mpHuman->getWorldMatrix(-1).m[2].normalizeFast() * 100.0f;
        }
        mpHuman->setTargetPos(targetPos);
        MtVector3 pos = mpHuman->getWorldPos();
        targetPos.y = 0.0f;
        pos.y = 0.0f;
        MtVector3 dir = (targetPos - pos).normalizeFast();
        mpHuman->mpRotateCtrl->setFinalDirByFrame(dir, 3.0f);
    }
    mIsShlSet = false;
}

void cJob02Custom02Finish::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 0x2001;
    if (!mIsShlSet && mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
        const s32 SHL_NO_LV1 = 0;
        const s32 SHL_NO_LV2 = 1;
        s32 shlNo = SHL_NO_LV1;
        if (mSkillLv > nHuman::HM_SKILL_LV_05) {
            shlNo = SHL_NO_LV2;
        }
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mPos = mpHuman->getWorldPos();
        info.mDirection = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
        info.mShotGroup = 0;
        info.mShotIndex = shlNo;
        mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
        mIsShlSet = true;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cJob02Custom02Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom03::MyDTI::newInstance() const {
    return new (16u) cJob02Custom03;
}

void cJob02Custom03::init() {
    this->cHumanCustomDodgeBeforeBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1139u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->mpJob02 == nullptr) {
        return;
    }
    mpHuman->mpJob02->mIsAvoid_CS03 = false;
}

void cJob02Custom03::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40002000ul;
    if (this->cAction::mRno == 0) {
        if (mpHuman->mpJob02 != nullptr) {
            if (mpHuman->mpJob02->checkCndSuccessAttackAvoid()) {
                rSoundRequest* pRes = mpHuman->getCstmMotionSe(mCustomSkillID);
                if (pRes != nullptr) {
                    if (isCustomSKillBuildUp()) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 111u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                    } else {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 101u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                    }
                }
                this->cAction::mRno = this->cAction::mRno + 1u;
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mpHuman->mpJob02->checkCndSuccessAttackAvoid()) {
                        mpHuman->getActionRequestPtr()->mEndAction = 4103;
                    } else {
                        mpHuman->getActionRequestPtr()->mEndAction = 4102;
                    }
                    endAction();
                }
            } else {
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mpHuman->mpJob02->checkCndSuccessAttackAvoid()) {
                        mpHuman->getActionRequestPtr()->mEndAction = 4103;
                    } else {
                        mpHuman->getActionRequestPtr()->mEndAction = 4102;
                    }
                    endAction();
                }
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpHuman->mpJob02->checkCndSuccessAttackAvoid()) {
                    mpHuman->getActionRequestPtr()->mEndAction = 4103;
                } else {
                    mpHuman->getActionRequestPtr()->mEndAction = 4102;
                }
                endAction();
            }
        }
    } else {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpHuman->mpJob02->checkCndSuccessAttackAvoid()) {
                mpHuman->getActionRequestPtr()->mEndAction = 4103;
            } else {
                mpHuman->getActionRequestPtr()->mEndAction = 4102;
            }
            endAction();
        }
    }
}

void cJob02Custom03::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    if (mpHuman->mpJob02 == nullptr) {
        return;
    }
    mpHuman->mpJob02->mIsAvoid_CS03 = false;
}

MtObject* cJob02Custom03_Attack::MyDTI::newInstance() const {
    return new (16u) cJob02Custom03_Attack;
}

void cJob02Custom03_Attack::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4101u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    if (isCustomSKillBuildUp()) {
        f32 t0 = mpHuman->getJobAdjustParam(92u);
        nHumanActUtility::setInvincibleTime(*mpHuman, t0, true);
        mpHuman->setDDOMotion(MOT_BASE, 1141u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        f32 t1 = mpHuman->getJobAdjustParam(91u);
        nHumanActUtility::setInvincibleTime(*mpHuman, t1, true);
        mpHuman->setDDOMotion(MOT_BASE, 1140u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob02Custom03_Attack::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40002000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom03_Attack::final() {
    this->cHumanCustomDodgeAfterBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom03_AvoidAttack::MyDTI::newInstance() const {
    return new (16u) cJob02Custom03_AvoidAttack;
}

void cJob02Custom03_AvoidAttack::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4101u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    if (isCustomSKillBuildUp()) {
        f32 t0 = mpHuman->getJobAdjustParam(93u);
        nHumanActUtility::setInvincibleTime(*mpHuman, t0, true);
        mpHuman->setDDOMotion(MOT_BASE, 1142u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        f32 t1 = mpHuman->getJobAdjustParam(92u);
        nHumanActUtility::setInvincibleTime(*mpHuman, t1, true);
        mpHuman->setDDOMotion(MOT_BASE, 1141u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob02Custom03_AvoidAttack::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 0x40002000ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom03_AvoidAttack::final() {
    this->cHumanCustomDodgeAfterBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom04WireThrow::MyDTI::newInstance() const {
    return new (16u) cJob02Custom04WireThrow;
}

void cJob02Custom04WireThrow::init() {
    this->cJob02WireThrowCustomBase::init();
    setCstmResource(mCustomSkillID);
    mCollType = COLL_TYPE_LV1;
    mIsWideLock = true;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.speed > 0.2f) {
            mIsWideLock = false;
        }
    }
    createTargetPos(false, mIsWideLock, -1.0f, -1.0f);
    MtVector3 dir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(dir, 0.3490659f);
    mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM04_THROW, true, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mpHuman->mpJob02->clearPullUpInfo();
    mWireHitWaitTime = 0.0f;
}

void cJob02Custom04WireThrow::move() {
    this->cJob02WireThrowCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsThrowMove) {
            createTargetPos(false, mIsWideLock, -1.0f, -1.0f);
            mIsThrowMove = true;
            getHandJointPos(mWireTsumePos);
            MtVector3 Offset = mpHuman->mQuat.getDirection().normalizeFast();
            Offset.setLength(50.0f);
            Offset.y += 100.0f;
            mOldColPos = mpHuman->getWorldPos() + Offset;
            if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
                u32 pevType = mpHuman->getCustomEffectEpvIndex(mCustomSkillID);
                rEffectProvider* pResource = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(pevType));
                sEffectExt::EfcParam param;
                param.setParent(mpHuman->getWireModel(), -1);
                mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x1000000000000, sEffectExt::EFC_END_TYPE_NONE, pResource, 1, 0, param, mpHuman);
                mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000);
            }
            mRno0++;
        }
        break;
    case 1:
        {
            if (mpHuman->mpJob02->getCHeckPhase() == 1) {
                mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, mCollType);
                cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, COLL_TYPE_CHECK, false, 0xffffffff);
                if (pNode != nullptr) {
                    pNode->mWmat = MtMatrix::Identity;
                    const cCollNode* pColNode = pNode->getCollNode();
                    cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                    pGeom->mOffset0 = mpHuman->mpJob02->getPullUpInfo().mInfoArray.elems[0].mHitPos;
                }
                mRno0++;
            } else {
                uJobEquip* pWire = mpHuman->getWireModel();
                if (pWire != nullptr) {
                    uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
                    uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
                    if (pJntWire != nullptr && pJntPl != nullptr) {
                        mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
                    }
                    moveWire(true);
                    mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, mCollType);
                    if ((mIsThrowMove && !mIsReverse && !mIsCatch) || mIsWireScrHitNow) {
                        cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, mCollType, false, 0xffffffff);
                        if (pNode != nullptr) {
                            pNode->mWmat = MtMatrix::Identity;
                            const cCollNode* pColNode = pNode->getCollNode();
                            cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                            f32 length;
                            pGeom->mOffset0 = mOldColPos;
                            pGeom->mOffset1 = mWireTsumePos;
                            mOldColPos = pGeom->mOffset1;
                        }
                    }
                    if (mIsCatch) {
                        mRno0++;
                    }
                }
            }
        }
        break;
    }
    switch (mRno1) {
    case 0:
        mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000);
        if (mIsReverse) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM04_THROW_RELEASE, true, 0, -1.0f, 0.0f, 1.0f);
            mRno1++;
        } else if (mpHuman->mpJob02->getCHeckPhase() != 0) {
            mWireHitWaitTime += mpHuman->getDeltaTime();
            if (mWireHitWaitTime > 5.0f) {
                mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM04_THROW_RELEASE, true, 0, -1.0f, 0.0f, 1.0f);
                endAction();
            }
        }
        break;
    case 1:
        if (mIsCatch) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM04_THROW_END, true, 0, -1.0f, 0.0f, 1.0f);
            mRno1++;
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob02Custom04WireThrow::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02Custom04WireThrow::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, static_cast<u32>(mCollType));
    mpHuman->getObjCollisionPtr()->killNode(2u, 3u);
    resetCstmResource();
}

MtObject* cJob02Custom04PullUp::MyDTI::newInstance() const {
    return new (16u) cJob02Custom04PullUp;
}

void cJob02Custom04PullUp::init() {
    cJob02WireThrowCustomBase::init();
    u32 ActNo = 4104u;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    cContextInterface& pInterface = mpHuman->getContextInterface();
    if (mpModel->isMaster()) {
        MtVector3 hitpos(mpHuman->mpJob02->getPullUpInfo().mInfoArray.elems[0].mHitPos);
        pInterface.setTargetPos(hitpos);
    }
    mWireTsumePos = pInterface.getTargetPos();
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setPos(mWireTsumePos);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 0, param, mpHuman);
    mIsThrowMove = true;
    mIsReverse = true;
    mpHuman->setDDOMotion(1175u, true, 0u, -1.0f, 0.0f, 1.0f);
    setWireJointPos(true, mWireTsumePos);
    if (mpHuman->isMaster()) {
        createBlowShell();
    }
}

__attribute__((weak)) void cJob02Custom04PullUp::createBlowShell() {
    DDON_STUB("cJob02Custom04PullUp::createBlowShell")
    /* stub */
}

void cJob02Custom04PullUp::move() {
    cJob02WireThrowCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    uJobEquip* pWire = mpHuman->getWireModel();
    if (pWire != nullptr) {
        uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
        uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
        if (pJntWire != nullptr && pJntPl != nullptr) {
            mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
        }
        moveWire(true);
    }
    switch (mRno0) {
    case 0:
        mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000);
        if (mIsCatch) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM04_THROW_END, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob02Custom04PullUp::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02Custom04PullUp::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom05WireThrowBase::MyDTI::newInstance() const {
    return new (16u) cJob02Custom05WireThrowBase;
}

void cJob02Custom05WireThrowBase::init() {
    this->cHumanCustomBase::init();
    mIsThrowMove = false;
    mIsReverse = false;
    mIsCatch = false;
    mIsWireScrHitNow = false;
    mWireTsumePos.x = MtVector3::Zero.x;
    mWireTsumePos.y = MtVector3::Zero.y;
    mWireTsumePos.z = MtVector3::Zero.z;
    mWireTsumePos.pad_ = 0.0f;
    mOldColPos.x = mWireTsumePos.x;
    mOldColPos.y = mWireTsumePos.y;
    mOldColPos.z = mWireTsumePos.z;
    mOldColPos.pad_ = 0.0f;
    mWireMaxLength = mpHuman->mpJob02->getWireLookAtLength();
    mWireSpeed = mpHuman->getJobAdjustParam(34u);
    mWireWaitTime = 2.0f;
    mWireTargetPos.x = MtVector3::Zero.x;
    mWireTargetPos.y = MtVector3::Zero.y;
    mWireTargetPos.z = MtVector3::Zero.z;
    mWireTargetPos.pad_ = 0.0f;
    mWireLength = 0.0f;
    mWireTargetOffset.x = MtVector3::Zero.x;
    mWireTargetOffset.y = MtVector3::Zero.y;
    mWireTargetOffset.z = MtVector3::Zero.z;
    mWireTargetOffset.pad_ = 0.0f;
    mFrontCheckTime = 0.0f;
    setCstmResource(mCustomSkillID);
    mWirePhase = 0;
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
}

void cJob02Custom05WireThrowBase::move() {
    this->cHumanCustomBase::move();
    mIsWireScrHitNow = false;
    if (mpHuman->getWireModel() == nullptr) {
        endAction();
    }
}

void cJob02Custom05WireThrowBase::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02Custom05WireThrowBase::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
    resetCstmResource();
}

__attribute__((weak)) void cJob02Custom05WireThrowBase::throwWire() {
    DDON_STUB("cJob02Custom05WireThrowBase::throwWire")
    /* stub */
}

void cJob02Custom05WireThrowBase::callbackScrHit(u32 contact, const sCollision::TriangleInfo& info) {
    f32 reverceMin = mpHuman->getJobAdjustParam(0x26);
    mWireTargetPos = info.hit_pos;
    mWireTsumePos = info.hit_pos;
    mWireSpeed = reverceMin;
    mIsReverse = true;
    mIsWireScrHitNow = true;
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setPos(mWireTsumePos);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 0, param, mpHuman);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 0x66, mpHuman, mWireTsumePos);
    if (mpHuman->isMaster()) {
        mpHuman->mpJob02->setWireHitPos(mWireTsumePos);
        requestAction(nHuman::ACT_JOB02_CUSTOM05_DROP_ATTACK);
    }
}

MtObject* cJob02Custom05JumpWire::MyDTI::newInstance() const {
    return new (16u) cJob02Custom05JumpWire;
}

void cJob02Custom05JumpWire::init() {
    mBackupVelocity.x = mpModel->mVelocity.x;
    mBackupVelocity.y = mpModel->mVelocity.y;
    mBackupVelocity.z = mpModel->mVelocity.z;
    mBackupVelocity.pad_ = 0.0f;
    this->cHumanCustomBase::init();
    mIsThrowMove = false;
    mIsReverse = false;
    mIsCatch = false;
    mIsWireScrHitNow = false;
    mWireTsumePos.x = MtVector3::Zero.x;
    mWireTsumePos.y = MtVector3::Zero.y;
    mWireTsumePos.z = MtVector3::Zero.z;
    mWireTsumePos.pad_ = 0.0f;
    mOldColPos.x = mWireTsumePos.x;
    mOldColPos.y = mWireTsumePos.y;
    mOldColPos.z = mWireTsumePos.z;
    mOldColPos.pad_ = 0.0f;
    mWireMaxLength = mpHuman->mpJob02->getWireLookAtLength();
    mWireSpeed = mpHuman->getJobAdjustParam(34u);
    mWireWaitTime = 2.0f;
    mWireTargetPos.x = MtVector3::Zero.x;
    mWireTargetPos.y = MtVector3::Zero.y;
    mWireTargetPos.z = MtVector3::Zero.z;
    mWireTargetPos.pad_ = 0.0f;
    mWireLength = 0.0f;
    mWireTargetOffset.x = MtVector3::Zero.x;
    mWireTargetOffset.y = MtVector3::Zero.y;
    mWireTargetOffset.z = MtVector3::Zero.z;
    mWireTargetOffset.pad_ = 0.0f;
    mFrontCheckTime = 0.0f;
    setCstmResource(mCustomSkillID);
    mWirePhase = 0;
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    setCstmResource(mCustomSkillID);
    if (mSkillLv > 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1192u, true, 1u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1184u, true, 1u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob02Custom05JumpWire::move() {
    this->cHumanCustomBase::move();
    mIsWireScrHitNow = false;
    if (mpHuman->getWireModel() == nullptr) {
        endAction();
        u64 t0 = mpHuman->mObjStatus;
        mpHuman->mObjStatus = t0 | 8192ul;
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) != 2) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) == 1) {
                mpHuman->mObjStatus = t0 | 8194ul;
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                if (mIsCatch) {
                    mpHuman->setDDOMotion(MOT_BASE, 1186u, true, 1u, -1.0f, 0.0f, 1.0f);
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32) = static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) + 1);
                }
            } else {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) == 0) {
                    mpHuman->mObjStatus = t0 | 8193ul;
                    if (isActionMotionEnd(MOT_BASE)) {
                        mpHuman->mObjStatus = (mpHuman->mObjStatus & 0xFFFFFFFFFFFFFFFCul) | 2ul;
                        mpHuman->setDDOMotion(MOT_BASE, 1185u, true, 1u, -1.0f, 0.0f, 1.0f);
                        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        if (static_cast<int>(mSkillLv) > 5) {
                            mJumpParamCtrl.initializeY(mpHuman, 1u, 46u);
                        } else {
                            mJumpParamCtrl.initializeY(mpHuman, 1u, 44u);
                        }
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32) = static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) + 1);
                    }
                }
            }
        } else {
            mpHuman->mObjStatus = t0 | 8194ul;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            if (isActionMotionEnd(MOT_BASE)) {
                requestAction(25u);
            }
        }
        throwWire();
    } else {
        u64 t0 = mpHuman->mObjStatus;
        mpHuman->mObjStatus = t0 | 8192ul;
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) != 2) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) == 1) {
                mpHuman->mObjStatus = t0 | 8194ul;
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                if (mIsCatch) {
                    mpHuman->setDDOMotion(MOT_BASE, 1186u, true, 1u, -1.0f, 0.0f, 1.0f);
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32) = static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) + 1);
                }
            } else {
                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) == 0) {
                    mpHuman->mObjStatus = t0 | 8193ul;
                    if (isActionMotionEnd(MOT_BASE)) {
                        mpHuman->mObjStatus = (mpHuman->mObjStatus & 0xFFFFFFFFFFFFFFFCul) | 2ul;
                        mpHuman->setDDOMotion(MOT_BASE, 1185u, true, 1u, -1.0f, 0.0f, 1.0f);
                        mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                        if (static_cast<int>(mSkillLv) > 5) {
                            mJumpParamCtrl.initializeY(mpHuman, 1u, 46u);
                        } else {
                            mJumpParamCtrl.initializeY(mpHuman, 1u, 44u);
                        }
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32) = static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) + 1);
                    }
                }
            }
        } else {
            mpHuman->mObjStatus = t0 | 8194ul;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            if (isActionMotionEnd(MOT_BASE)) {
                requestAction(25u);
            }
        }
        throwWire();
    }
}

void cJob02Custom05JumpWire::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02Custom05JumpWire::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
    resetCstmResource();
    resetCstmResource();
}

MtObject* cJob02Custom05JumpWireAir::MyDTI::newInstance() const {
    return new (16u) cJob02Custom05JumpWireAir;
}

void cJob02Custom05JumpWireAir::init() {
    this->cHumanCustomBase::init();
    mIsThrowMove = false;
    mIsReverse = false;
    mIsCatch = false;
    mIsWireScrHitNow = false;
    mWireTsumePos.x = MtVector3::Zero.x;
    mWireTsumePos.y = MtVector3::Zero.y;
    mWireTsumePos.z = MtVector3::Zero.z;
    mWireTsumePos.pad_ = 0.0f;
    mOldColPos.x = mWireTsumePos.x;
    mOldColPos.y = mWireTsumePos.y;
    mOldColPos.z = mWireTsumePos.z;
    mOldColPos.pad_ = 0.0f;
    mWireMaxLength = mpHuman->mpJob02->getWireLookAtLength();
    mWireSpeed = mpHuman->getJobAdjustParam(34u);
    mWireWaitTime = 2.0f;
    mWireTargetPos.x = MtVector3::Zero.x;
    mWireTargetPos.y = MtVector3::Zero.y;
    mWireTargetPos.z = MtVector3::Zero.z;
    mWireTargetPos.pad_ = 0.0f;
    mWireLength = 0.0f;
    mWireTargetOffset.x = MtVector3::Zero.x;
    mWireTargetOffset.y = MtVector3::Zero.y;
    mWireTargetOffset.z = MtVector3::Zero.z;
    mWireTargetOffset.pad_ = 0.0f;
    mFrontCheckTime = 0.0f;
    setCstmResource(mCustomSkillID);
    mWirePhase = 0;
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    getCustomSkillIDAndLevelFromActNo(4106u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1189u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    if (mSkillLv > 5) {
        mJumpParamCtrl.initializeY(mpHuman, 1u, 47u);
    } else {
        mJumpParamCtrl.initializeY(mpHuman, 1u, 45u);
    }
}

void cJob02Custom05JumpWireAir::move() {
    this->cHumanCustomBase::move();
    mIsWireScrHitNow = false;
    if (mpHuman->getWireModel() == nullptr) {
        endAction();
    }
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) == 1) {
        if (isActionMotionEnd(MOT_BASE)) {
            requestAction(25u);
        }
    } else {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) == 0) {
            if (mIsCatch) {
                mpHuman->setDDOMotion(MOT_BASE, 1190u, true, 1u, -1.0f, 0.0f, 1.0f);
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32) = static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 32)) + 1);
            }
        }
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    throwWire();
}

void cJob02Custom05JumpWireAir::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02Custom05JumpWireAir::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
    resetCstmResource();
    resetCstmResource();
}

MtObject* cJob02Custom05DropAttack::MyDTI::newInstance() const {
    return new (16u) cJob02Custom05DropAttack;
}

void cJob02Custom05DropAttack::init() {
    cJob02WireThrowCustomBase::init();
    
    const u32 ActNo = 4106;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    
    cContextInterface& pInterface = mpHuman->getContextInterface();
    if (mpHuman->isMaster()) {
        mWireTsumePos = mpHuman->mpJob02->getWireHitPos();
        pInterface.setTargetPos(mWireTsumePos);
    }
    
    mWireTsumePos = pInterface.getTargetPos();
    
    mpHuman->mVelocity = mpHuman->mAcceleration = MtVector3::Zero;
    
    mIsThrowMove = true;
    mIsReverse = true;
    
    setWireJointPos(true, mWireTsumePos);
    
    mpHuman->setDDOMotion(1186, true, 1, -1.0f, 0.0f, 1.0f);
    
    mSpeed = mpHuman->getJobAdjustParam(0x3a);
    
    mDir = mWireTsumePos - mpHuman->getWorldPos();
    mDir = mDir.normalize();
    
    if (mDir.y >= 0.0f) {
        mDir = MtVector3(0.0f, -1.0f, 0.0f);
    }
    if (fabsf(mDir.y) < 0.9f) {
        mDir = MtVector3(0.0f, -1.0f, 0.0f);
    }
    
    setLandAction(4109);
}

void cJob02Custom05DropAttack::move() {
    cJob02WireThrowCustomBase::move();
    mpHuman->mObjStatus |= 2;
    mpHuman->mObjStatus |= 0x2000;
    mpHuman->setIsFallSpeedLimitEnable(false);
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_DROP, true, 1, -1.0f, 0.0f, 1.0f);
            mpHuman->mVelocity = mDir * mSpeed;
            mRno0++;
        }
        break;
    case 1: {
        uJobEquip* pWire = mpHuman->getWireModel();
        if (pWire != nullptr) {
            uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
            uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
            if (pJntWire != nullptr && pJntPl != nullptr) {
                mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
            }
            moveWire(true);
        }
        break;
    }
    }
}

void cJob02Custom05DropAttack::moveAfter() {
    this->cAction::moveAfter();
    if (mIsThrowMove) {
        setWireJointPos(true, mWireTsumePos);
    } else {
        setWireJointPos(false, MtVector3::Zero);
    }
}

void cJob02Custom05DropAttack::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom05Land::MyDTI::newInstance() const {
    return new (16u) cJob02Custom05Land;
}

void cJob02Custom05Land::init() {
    cHumanCustomBase::init();
    mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM05;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    f32 low = -mpHuman->getJobAdjustParam(69);
    f32 middle = -mpHuman->getJobAdjustParam(70);
    s8 HeightLevel = mpHuman->mpAltitudeFallCtrl->getLastHeigthLevel(low, middle);
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        if (HeightLevel == cpAltitudeFallCtrl::HEIGHT_LEVEL_3) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_LAND_L_HIGH, true, 0, -1.0f, 0.0f, 1.0f);
        } else if (HeightLevel == cpAltitudeFallCtrl::HEIGHT_LEVEL_2) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_LAND_L_MIDDLE, true, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_LAND_L, true, 0, -1.0f, 0.0f, 1.0f);
        }
    } else {
        if (HeightLevel == cpAltitudeFallCtrl::HEIGHT_LEVEL_3) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_LAND_HIGH, true, 0, -1.0f, 0.0f, 1.0f);
        } else if (HeightLevel == cpAltitudeFallCtrl::HEIGHT_LEVEL_2) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_LAND_MIDDLE, true, 0, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM05_LAND, true, 0, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob02Custom05Land::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom05Land::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom06::MyDTI::newInstance() const {
    return new (16u) cJob02Custom06;
}

void cJob02Custom06::init() {
    cHumanCustomBase::init();
    
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM06;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    
    setCstmResource(mCustomSkillID);
    
    mpHuman->mpJob02->setCS06WaitTimer(mSkillLv);
    
    const cActParam* pActParam = mpActMgr->getActParam();
    if (pActParam != nullptr) {
        switch (pActParam->getParam0()) {
        case eActTypeOther:
            ReduceStamina(eStaminaOther, mSkillLv);
            break;
        case eActTypeAttack:
            ReduceStamina(eStaminaAttack, mSkillLv);
            break;
        case eActTypeDamage:
            ReduceStamina(eStaminaDamage, mSkillLv);
            break;
        default:
            break;
        }
    }
    
    u32 motNo;
    if (mpHuman->isObjStatusOld(2)) {
        mIsAir = true;
        motNo = nHuman::MOT_FALL;
        mpHuman->mpJob02->addAirKamaeNaoshiCnt();
    } else {
        motNo = nHuman::MOT_WAIT;
        mIsAir = false;
    }
    
    changeJobCommonMotion(motNo);
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    
    u32 EpvType = mpHuman->getCustomEffectEpvIndex(mCustomSkillID);
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(EpvType));
    sEffectExt::EfcParam param;
    param.setParent(mpHuman, -1);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 0, param, mpHuman);
    
    rSoundRequest* pRes = mpHuman->getCstmMotionSe(mCustomSkillID);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 101, mpHuman, mpHuman, 1);
    
    if (mpHuman->isMyPlayer() && static_cast<sCameraExt*>(sCamera::getInstance())->mDefaultPreset != 3) {
        static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraJobResource(41, mpHuman, false);
    }
}

void cJob02Custom06::move() {
    this->cHumanCustomBase::move();
    if (!mIsAir) {
        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
        endAction();
        return;
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        if (__builtin_sqrtf((0.0f + (mpHuman->mVelocity.x * mpHuman->mVelocity.x)) + (mpHuman->mVelocity.z * mpHuman->mVelocity.z)) >= 0.001f) {
            requestAction(8206u);
        } else {
            requestAction(8205u);
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (mpHuman->mpJob02->getAirKamaeNaoshiCnt() != 0) {
            u32 v0_3 = mpHuman->mpJob02->getAirKamaeNaoshiCnt();
            for (uHuman* v0_4 = mpHuman;;) {
                mJumpParamCtrl.addInitialize(v0_4, 1u, 57u, true);
                if ((v0_3 - 1u) == 0) {
                    break;
                } else {
                    v0_3 += 0xFFFFFFFFu;
                    v0_4 = mpHuman;
                }
            }
        }
    }
}

void cJob02Custom06::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom07::MyDTI::newInstance() const {
    return new (16u) cJob02Custom07;
}

void cJob02Custom07::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4113u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1144u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setLandAction(4115u);
}

void cJob02Custom07::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno != 2) {
        if (this->cAction::mRno == 1) {
            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
            mJumpParamCtrl.updateParam(mpHuman);
            if (mpHuman->isMaster()) {
                if (mpHuman->isAttackHit(0x1FFFF8Fu)) {
                    setEndAction(4114u);
                    endAction();
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
            }
        } else {
            if (this->cAction::mRno == 0) {
                mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    bool t0 = isCustomSKillBuildUp();
                    mJumpParamCtrl.initialize(mpHuman, 1u, static_cast<u32>(static_cast<unsigned long>(t0) | 20), true);
                    mpHuman->mMotion[0].mAttr = mpHuman->mMotion[0].mAttr | 1u;
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
            }
        }
    } else {
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        endAction();
    }
}

void cJob02Custom07::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom07_Jump::MyDTI::newInstance() const {
    return new (16u) cJob02Custom07_Jump;
}

void cJob02Custom07_Jump::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4113u);
    setCstmResource(mCustomSkillID);
    mBeginMotNo = 1145;
    mLoopMotNo = 11;
    changeJobCommonMotion(mLoopMotNo);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, mBeginMotNo, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    if (mpHuman->getActionRequestPtr() == nullptr) {
        return;
    }
    mpHuman->getActionRequestPtr()->mLandAction = 15;
}

void cJob02Custom07_Jump::move() {
    this->cHumanCustomBase::move();
    mpHuman->mIsLandActJudge = true;
    u64 t0 = mpModel->mObjStatus;
    mpModel->mObjStatus = t0 | 2ul;
    if (this->cAction::mRno != 2) {
        if (this->cAction::mRno == 1) {
            if (isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(MOT_BASE, mLoopMotNo, false, 1u, 0.0f, 0.0f, 1.0f);
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        } else {
            if (this->cAction::mRno == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    mJumpParamCtrl.initialize(mpHuman, 1u, static_cast<u32>(mSkillLv + 21), true);
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
            }
        }
    } else {
        mpModel->mObjStatus = t0 | 2ul;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cJob02Custom07_Jump::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom07_Failed::MyDTI::newInstance() const {
    return new (16u) cJob02Custom07_Failed;
}

void cJob02Custom07_Failed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4113u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1146u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02Custom07_Failed::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno == 1) {
        mJumpParamCtrl.updateParam(mpHuman);
    } else {
        if (this->cAction::mRno == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mJumpParamCtrl.addInitialize(mpHuman, 1u, 32u, false);
                mJumpParamCtrl.updateParam(mpHuman);
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom07_Failed::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom07Air::MyDTI::newInstance() const {
    return new (16u) cJob02Custom07Air;
}

void cJob02Custom07Air::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4113u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1150u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setLandAction(0xFFFFFFFFu);
}

void cJob02Custom07Air::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno != 2) {
        if (this->cAction::mRno == 1) {
            mpHuman->mIsLandActJudge = true;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            if (mpHuman->isMaster()) {
                if (mpHuman->isAttackHit(0x1FFFF8Fu)) {
                    setEndAction(4117u);
                    endAction();
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
                if (mpHuman->mMotion[0].isMotionEnd()) {
                    setEndAction(4118u);
                    endAction();
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
            }
        } else {
            if (this->cAction::mRno == 0) {
                if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                    mJumpParamCtrl.addInitialize(mpHuman, 1u, 33u, false);
                    mJumpParamCtrl.initializeY(mpHuman, 1u, 33u);
                    this->cAction::mRno = this->cAction::mRno + 1u;
                }
            }
        }
    } else {
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        endAction();
    }
}

void cJob02Custom07Air::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom07Air_Jump::MyDTI::newInstance() const {
    return new (16u) cJob02Custom07Air_Jump;
}

void cJob02Custom07Air_Jump::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4113u);
    setCstmResource(mCustomSkillID);
    mBeginMotNo = 1151;
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1151u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02Custom07Air_Jump::move() {
    this->cHumanCustomBase::move();
    mpHuman->mIsLandActJudge = true;
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    if (this->cAction::mRno == 1) {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno == 0) {
            mpHuman->mVelocity.x = MtVector3::Zero.x;
            mpHuman->mVelocity.y = MtVector3::Zero.y;
            mpHuman->mVelocity.z = MtVector3::Zero.z;
            mpHuman->mVelocity.pad_ = 0.0f;
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mpHuman->mMotion[0].mAttr = mpHuman->mMotion[0].mAttr | 1u;
                mJumpParamCtrl.initialize(mpHuman, 1u, static_cast<u32>(mSkillLv + 33), true);
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        }
    }
}

void cJob02Custom07Air_Jump::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom07Air_Failed::MyDTI::newInstance() const {
    return new (16u) cJob02Custom07Air_Failed;
}

void cJob02Custom07Air_Failed::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4113u);
    setCstmResource(mCustomSkillID);
    u32 motNo = 17;
    changeJobCommonMotion(motNo);
    mpModel->setDDOMotion(MOT_BASE, motNo, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob02Custom07Air_Failed::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = 2;
    mpHuman->onLandActJudge();
}

void cJob02Custom07Air_Failed::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom08::MyDTI::newInstance() const {
    return new (16u) cJob02Custom08;
}

void cJob02Custom08::init() {
    this->cHumanCustomBase::init();
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    f32 t0 = mpHuman->getJobAdjustParam(static_cast<u32>(mSkillLv + 41));
    mpHuman->setDDOMotion(MOT_BASE, 1154u, true, 0u, -1.0f, 0.0f, t0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02Custom08::move() {
    cHumanCustomBase::move();
    this->mpModel->mObjStatus |= 0x1;
    this->mpHuman->mObjStatus |= 0x2000;
    if (this->mRno == 0) {
        if (this->mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (this->mpHuman->isMaster()) {
                cpShlShotCtrl::cShlShotReqInfo info;
                MtVector3 offset(-5.0f, 0.0f, 65.0f);
                info.mPos = this->mpHuman->mPos + offset.transformNormal(this->mpHuman->getWorldMatrix(-1));
                info.mShotGroup = 1;
                info.mShotIndex = 0;
                info.setShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
                this->mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
            }
            this->mRno++;
        }
    }
    if (this->isActionMotionEnd(MOT_BASE)) {
        if (this->mpModel->isMaster()) {
            this->endAction();
        }
    }
}

void cJob02Custom08::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom08_Ignite_Pre::MyDTI::newInstance() const {
    return new (16u) cJob02Custom08_Ignite_Pre;
}

void cJob02Custom08_Ignite_Pre::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4119u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1155u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02Custom08_Ignite_Pre::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpModel->isMaster()) {
                setEndAction(4121u);
                endAction();
            }
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob02Custom08_Ignite_Pre::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom08_Ignite::MyDTI::newInstance() const {
    return new (16u) cJob02Custom08_Ignite;
}

void cJob02Custom08_Ignite::preInit() {
    this->cAction::preInit();
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    if (!pHuman->uDDOModel::mIsHuman) {
        return;
    }
    cpJob02* pCp = static_cast<cpJob02*>(pHuman->getJobComponent());
    if (pCp == nullptr) {
        return;
    }
    pCp->igniteBakuensenShl();
}

void cJob02Custom08_Ignite::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4119u);
    setCstmResource(mCustomSkillID);
    mpHuman->mVelocity.x = 0.0f;
    mpHuman->mVelocity.z = 0.0f;
    mpHuman->setDDOMotion(MOT_BASE, 1155u, false, 0u, -1.0f, 0.0f, 1.0f);
    uHuman* t0 = mpHuman;
    t0->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    f32 initFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1u, 16u, MOT_BASE, 1u);
    if (initFrame > t0->mMotion[0].mFrame) {
        t0->mMotion[0].mFrame = initFrame;
        t0->mMotion[0].mPrevFrame = initFrame;
    }
}

void cJob02Custom08_Ignite::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    endAction();
}

void cJob02Custom08_Ignite::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom09::MyDTI::newInstance() const {
    return new (16u) cJob02Custom09;
}

void cJob02Custom09::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4122u);
    setCstmResource(mCustomSkillID);
    mpHuman->getActionRequestPtr()->mLandAction = 4123;
    this->cAction::mRno = 0;
    mMotSpdTimer = 0.0f;
    mIsHoming = false;
    if (mSkillLv > 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1213u, false, 0u, -1.0f, 0.0f, 1.0f);
        mAdjustAngle = mpHuman->getJobAdjustParam(82u);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1209u, false, 0u, -1.0f, 0.0f, 1.0f);
        mAdjustAngle = mpHuman->getJobAdjustParam(81u);
    }
}

void cJob02Custom09::move() {
    cHumanCustomBase::move();
    
    mpHuman->mObjStatus |= 0x2000;
    
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            f32 motspeed = 1.0f;
            u32 motNo = nHuman::MOT_WAIT;
            if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
                mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 0x32, true);
                motspeed = mpHuman->getJobAdjustParam(0x4a);
                motNo = nHuman::MOT_JOB02_CUSTOM09_JUMP_LOOP2;
            } else {
                mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, 0x31, true);
                motspeed = mpHuman->getJobAdjustParam(0x49);
                motNo = nHuman::MOT_JOB02_CUSTOM09_JUMP_LOOP;
            }
            mpHuman->setDDOMotion(motNo, false, 1, -1.0f, 0.0f, motspeed);
            mRno++;
        } else {
            mpHuman->mObjStatus |= 0x1;
            break;
        }
    case 1:
        mpHuman->mObjStatus |= 0x2;
        if (mpHuman->isMaster()) {
            if (!mIsHoming) {
                if (!mpHuman->mpRotateCtrl->isBusy()) {
                    mIsHoming = true;
                }
            } else {
                f32 range = mpHuman->getJobAdjustParam(0x55);
                f32 angle = nHumanActUtility::getAttackAngleY2(*mpHuman, range);
                mpHuman->mpRotateCtrl->setFinalAngleY(angle, mAdjustAngle * 0.0174532942f);
    
                MtVector3 velocity = mpHuman->getVelocity();
                f32 tmpY = velocity.y;
                velocity.y = 0.0f;
                f32 speed = velocity.length();
                if (speed > 0.001f) {
                    MtVector3 dir = mpHuman->mQuat.getDirection();
                    angle = nDDOMath::calcAngleSign(velocity.normalize(), dir, MtVector3::AxisY);
                    MtMatrix mat;
                    mat.setRotateY(angle);
                    velocity = velocity.transformNormal(mat);
                    velocity.setLength(speed);
                    velocity.y = tmpY;
                    mpHuman->mVelocity = velocity;
                }
            }
        }
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        break;
    default:
        break;
    }
}

void cJob02Custom09::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom09Land::MyDTI::newInstance() const {
    return new (16u) cJob02Custom09Land;
}

void cJob02Custom09Land::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4122u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
    mDistance = 0.0f;
    mIsHoming = false;
    if (mSkillLv > 5) {
        mSpeed = mpHuman->getJobAdjustParam(80u);
        mMotSpeed = mpHuman->getJobAdjustParam(76u);
        mpHuman->setDDOMotion(MOT_BASE, 1215u, false, 1u, -1.0f, 0.0f, 1.0f);
    } else {
        mSpeed = mpHuman->getJobAdjustParam(79u);
        mMotSpeed = mpHuman->getJobAdjustParam(75u);
        mpHuman->setDDOMotion(MOT_BASE, 1211u, false, 1u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02Custom09Land::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    f32 maxDistance;
    f32 adjustAngle;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        maxDistance = mpHuman->getJobAdjustParam(78);
        adjustAngle = mpHuman->getJobAdjustParam(84);
    } else {
        maxDistance = mpHuman->getJobAdjustParam(77);
        adjustAngle = mpHuman->getJobAdjustParam(83);
    }
    if (mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mpHuman->setMotionSpeed(MOT_BASE, mMotSpeed);
            mRno++;
        }
    }
    if (mpHuman->isMaster()) {
        if (!mIsHoming) {
            if (!mpHuman->mpRotateCtrl->isBusy()) {
                mIsHoming = true;
            }
        } else {
            f32 range = mpHuman->getJobAdjustParam(85);
            f32 angle = nHumanActUtility::getAttackAngleY2(*mpHuman, range);
            mpHuman->mpRotateCtrl->setFinalAngleY(angle, adjustAngle * 0.0174532942f);
        }
    }
    mpHuman->mVelocity = mpHuman->getQuat().getDirection() * mSpeed;
    mDistance += mSpeed * mpHuman->getDeltaTime();
    if (mDistance >= maxDistance) {
        requestAction(nHuman::ACT_JOB02_CUSTOM09_FINISH);
    }
}

void cJob02Custom09Land::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom09Finish::MyDTI::newInstance() const {
    return new (16u) cJob02Custom09Finish;
}

void cJob02Custom09Finish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4122u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
    if (mSkillLv > 5) {
        mpHuman->setDDOMotion(MOT_BASE, 1216u, false, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 1212u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cJob02Custom09Finish::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom09Finish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom10::MyDTI::newInstance() const {
    return new (16u) cJob02Custom10;
}

void cJob02Custom10::init() {
    this->cJob02WireThrowCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM10;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mIsWideLock = true;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.speed > 0.2f) {
            mIsWideLock = false;
        }
    }
    createTargetPos(false, mIsWideLock, -1.0f, -1.0f);
    MtVector3 dir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(dir, 0.3490659f);
    mRno0 = 0;
    mRno1 = 0;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM10_START_LV2, false, 0, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM10_START, false, 0, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
}

void cJob02Custom10::move() {
    this->cJob02WireThrowCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsThrowMove) {
            createTargetPos(false, mIsWideLock, -1.0f, -1.0f);
            mIsThrowMove = true;
            getHandJointPos(mWireTsumePos);
            MtVector3 Offset = mpHuman->mQuat.getDirection().normalizeFast();
            Offset.setLength(50.0f);
            Offset.y += 100.0f;
            mOldColPos = mpHuman->getWorldPos() + Offset;
            mRno0++;
        }
        break;
    case 1:
        {
            uJobEquip* pWire = mpHuman->getWireModel();
            if (pWire != nullptr) {
                uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
                uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
                if (pJntWire != nullptr && pJntPl != nullptr) {
                    mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
                }
                moveWire(true);
                mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, 1);
                if ((mIsThrowMove && !mIsReverse && !mIsCatch) || mIsWireScrHitNow) {
                    cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, 1, false, 0xffffffff);
                    if (pNode != nullptr) {
                        pNode->mWmat = MtMatrix::Identity;
                        const cCollNode* pColNode = pNode->getCollNode();
                        cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                        f32 length;
                        pGeom->mOffset0 = mOldColPos;
                        pGeom->mOffset1 = mWireTsumePos;
                        mOldColPos = pGeom->mOffset1;
                    }
                }
                if (mIsCatch) {
                    mRno0++;
                }
            }
        }
        break;
    }
    switch (mRno1) {
    case 0:
        if (mIsCatch) {
            mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM10_FAILED, true, 0, -1.0f, 13.0f, 1.0f);
            mRno1++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob02Custom10::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
    resetCstmResource();
}

void cJob02Custom10::callbackScrHit(u32 contact, const sCollision::TriangleInfo& info) {
    if (contact & 6) {
        f32 reverceMin = mpHuman->getJobAdjustParam(0x26);
        mWireTargetPos = info.hit_pos;
        mWireTsumePos = info.hit_pos;
        mWireSpeed = reverceMin;
        mIsReverse = true;
        mIsWireScrHitNow = true;
    
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setPos(mWireTsumePos);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 0, param, mpHuman);
    
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 0x78, mpHuman, mWireTsumePos);
    
        if (mpHuman->isMaster()) {
            mpHuman->mpJob02->setWireHitPos(mWireTsumePos);
            requestAction(nHuman::ACT_JOB02_CUSTOM10_SLIDE);
        }
    } else {
        cJob02WireThrowCustomBase::callbackScrHit(contact, info);
    }
}

MtObject* cJob02Custom10Slide::MyDTI::newInstance() const {
    return new (16u) cJob02Custom10Slide;
}

void cJob02Custom10Slide::init() {
    cJob02WireThrowCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM10;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    cContextInterface& pInterface = mpHuman->getContextInterface();
    if (mpModel->isMaster()) {
        pInterface.setTargetPos(mpHuman->mpJob02->getWireHitPos());
    }
    mWireTsumePos = pInterface.getTargetPos();
    MtVector3 Dir = mWireTsumePos - mpModel->getWorldPos();
    Dir.y = 0.0f;
    Dir = Dir.normalize();
    mpHuman->mpRotateCtrl->setFinalDir(Dir, 3.141593f);
    mRno0 = 0;
    mRno1 = 0;
    mDistance = 0.0f;
    mIsThrowMove = true;
    mIsReverse = true;
    mIsUpdateWire = false;
    u32 motNo;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        mMaxDist = mpHuman->getJobAdjustParam(87);
        mCollType = eCollTypeAttackLv2;
        motNo = nHuman::MOT_JOB02_CUSTOM10_SLIDE_START_LV2;
        mLoopMotNo = nHuman::MOT_JOB02_CUSTOM10_SLIDE_LOOP_LV2;
    } else {
        mMaxDist = mpHuman->getJobAdjustParam(86);
        mCollType = eCollTypeAttackLv1;
        motNo = nHuman::MOT_JOB02_CUSTOM10_SLIDE_START;
        mLoopMotNo = nHuman::MOT_JOB02_CUSTOM10_SLIDE_LOOP;
    }
    mSpeed = mpHuman->getJobAdjustParam(88);
    setWireJointPos(true, mWireTsumePos);
    mpHuman->setDDOMotion(motNo, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    setFallAction(nHuman::ACT_JOB02_CUSTOM10_FALL);
    mIsCameraOnce = false;
}

void cJob02Custom10Slide::move() {
    cJob02WireThrowCustomBase::move();
    
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    
    if (mpHuman->isMyPlayer()) {
        if (!mIsCameraOnce && mpHuman->isBeforeAttackHit()) {
            mIsCameraOnce = true;
            mpHuman->mpJob02->onCs10HitCamera();
        }
    }
    
    if (mRno2 == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
            mIsUpdateWire = true;
            ++mRno2;
        }
    }
    
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mRno1 = eTransTypeProgSetup;
        }
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(mLoopMotNo, false, uModel::Motion::A_NULL_TRANS_OFF, -1.0f, 0.0f, 1.0f);
            ++mRno0;
        }
        break;
    case 1: {
        sCollision::TriangleInfo info;
        u32 contact = 0;
        sCollision::Param ParamScr(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
        ParamScr.setCollisionTarget(1, mpHuman->getScrFilter(), 1, true);
        MtLineSegment ls;
        ls.p0 = mpHuman->getPos();
        ls.p0.y = 60.0f;
        ls.p1 = ls.p0 + mpHuman->mVelocity * 1.5f;
        contact = sCollision::getInstance()->findIntersection(ls, false, &info, ParamScr);
        bool hitScr = false;
        if (contact) {
            u32 attr = info.getAttribute();
            if (!(attr & 0x10000000)) {
                hitScr = true;
            }
        }
        if (mDistance >= mMaxDist || hitScr) {
            mRno1 = eTransTypeMotUpdate;
            mpHuman->setDDOMotion(1202, false, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->mpRotateCtrl->setFinalQuat(mpHuman->getQuat(), -1.0f);
            ++mRno0;
            mJumpParamCtrl.addInitialize(mpHuman, 1, 56, true);
        }
        mDistance += mpHuman->mMoveVelocity.length() * mpHuman->getDeltaTime();
        break;
    }
    case 2:
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            endActionNoSend();
        }
        break;
    }
    
    if (mIsUpdateWire) {
        moveWire(true);
    }
    
    switch (mRno1) {
    case eTransTypeMotSetup:
        mpHuman->setVelocity(MtVector3::Zero);
        mRno1 = eTransTypeMotUpdate;
        break;
    case eTransTypeProgSetup: {
        uModel::Motion* pMot = mpHuman->getMotion(MOT_BASE);
        u32 attr = pMot->getAttr();
        attr |= uModel::Motion::A_NULL_TRANS_OFF;
        pMot->setAttr(attr);
        mRno1 = eTransTypeProgUpdate;
    }
    case eTransTypeProgUpdate:
        if (mpHuman->isMyPlayer()) {
            if (mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                f32 spd = mpHuman->getJobAdjustParam(89);
                f32 angle = mpHuman->getInputPtr()->mMoveInfo.angle;
                mpHuman->mpRotateCtrl->setFinalAngleY(angle, spd * 0.0174532942f);
            }
        }
        if (mRno0 <= 1) {
            mpHuman->setVelocity(mpHuman->getQuat().getDirection() * mSpeed);
        }
        break;
    }
}

void cJob02Custom10Slide::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom10Fall::MyDTI::newInstance() const {
    return new (16u) cJob02Custom10Fall;
}

void cJob02Custom10Fall::init() {
    f32 fallSpeed = mpModel->mVelocity.y;
    cHumanActBase::init();
    mJumpParamCtrl.initializeG(mpHuman, 1, 51);
    f32 SpdMax = mpHuman->getComAdjustParam(91);
    MtVector3 Velocity = mpHuman->mMoveVelocity;
    Velocity.y = 0.0f;
    if (Velocity.length() > SpdMax) {
        Velocity.setLength(SpdMax);
    }
    Velocity.y = fallSpeed;
    mpHuman->mVelocity = Velocity;
    u32 motNo = nHuman::MOT_FALL;
    changeJobCommonMotion(motNo);
    mpModel->setDDOMotion(motNo, true, 0, 60.0f, 0.0f, 1.0f);
}

void cJob02Custom10Fall::move() {
    this->cHumanActBase::move();
    uDDOModel* t1 = mpModel;
    u64 t2 = t1->mObjStatus;
    t1->mObjStatus = t2 | 2ul;
    uHuman* t3 = mpHuman;
    t3->onLandActJudge();
    mJumpParamCtrl.updateParam(t3);
    uHuman* t5 = mpHuman;
    mJumpParamCtrl.updatePadAdjustPos(t5);
}

void cJob02Custom10Fall::final() {
    this->cHumanActBase::final();
}

MtObject* cJob02Custom11::MyDTI::newInstance() const {
    return new (16u) cJob02Custom11;
}

void cJob02Custom11::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4128u);
    setCstmResource(mCustomSkillID);
    mpModel->setDDOMotion(MOT_BASE, 1159u, true, 0u, -1.0f, 0.0f, 1.0f);
    f32 chargeTime = mpHuman->getJobAdjustParam(95u);
    if (mSkillLv > 5) {
        f32 t0 = mpHuman->getJobAdjustParam(96u);
        cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
        pCharge->setupChargeStart(static_cast<u8>(1), false, static_cast<u8>(0));
        pCharge->setChargeParm(static_cast<u8>(0), t0, 1.0f, 7.0f);
        pCharge->requestChargeStart();
    } else {
        cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
        pCharge->setupChargeStart(static_cast<u8>(1), false, static_cast<u8>(0));
        pCharge->setChargeParm(static_cast<u8>(0), chargeTime, 1.0f, 7.0f);
        pCharge->requestChargeStart();
    }
    this->cAction::mRno = 0;
}

void cJob02Custom11::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (this->cAction::mRno == 1) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            requestAction(4129u);
        }
    } else {
        if (this->cAction::mRno == 0) {
            if (mpHuman->getChargeCtrlPtr()->mMaxChargeLevel == mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                mpHuman->setDDOMotion(MOT_BASE, 1160u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
                this->cAction::mRno = this->cAction::mRno + 1u;
            }
        }
    }
}

void cJob02Custom11::final() {
    this->cHumanActBase::final();
    resetCstmResource();
    if (mpHuman->getChargeCtrlPtr() == nullptr) {
        return;
    }
    mpHuman->getChargeCtrlPtr()->endCharge();
}

MtObject* cJob02Custom11Start::MyDTI::newInstance() const {
    return new (16u) cJob02Custom11Start;
}

void cJob02Custom11Start::preInit() {
    this->cAction::preInit();
    mpHuman = static_cast<uHuman*>(mpModel);
    getCustomSkillIDAndLevelFromActNo(4128u);
    setCstmResource(mCustomSkillID);
    setup();
}

void cJob02Custom11Start::setup() {
    f32 dration = mpHuman->getJobAdjustParam(97);
    if (static_cast<s32>(mSkillLv) >= nHuman::HM_SKILL_LV_06) {
        dration = mpHuman->getJobAdjustParam(98);
    }
    dration *= 30.0f;
    mpHuman->mpJob02->setupKaenKoromo(dration, mSkillLv);
    
    cpShlShotCtrl::cShlShotReqInfo shellinfo;
    shellinfo.mShotGroup = 3;
    shellinfo.mShotIndex = 0;
    shellinfo.mpTarget = mpModel;
    shellinfo.mPos = mpModel->getWorldPos();
    shellinfo.mDirection = mpModel->mQuat.getDirection();
    shellinfo.addShotSts(cpShlShotCtrl::SHL_NET_FILTER_DIR);
    mpModel->getShlShotCtrlPtr()->requestShotShell(shellinfo, false);
    
    u32 index = static_cast<u32>(mSkillLv) + 111;
    f32 rate = mpHuman->getJobAdjustParam(index);
    f32 ocdDamage = mpHuman->getJobAdjustParam(101);
    
    cContextInterface& pInterface = mpHuman->getContextInterface();
    s32 level = 0;
    s32 value = 0;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0419, level, value, 0)) {
        rate += static_cast<f32>(value) / 100.0f - 1.0f;
    }
    pInterface.setEnchantRate(rate);
    
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0421, level, value, 0)) {
        ocdDamage *= static_cast<f32>(value) / 100.0f;
    }
    pInterface.setAilmentDamage(ocdDamage);
}

void cJob02Custom11Start::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4128u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
}

void cJob02Custom11Start::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom11Start::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom11End::MyDTI::newInstance() const {
    return new (16u) cJob02Custom11End;
}

void cJob02Custom11End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4128u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
    mpModel->setDDOMotion(MOT_BASE, 1161u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cJob02Custom11End::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 8193ul;
    if (this->cAction::mRno == 0) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mpHuman->mpJob02->clearKaenKoromo();
            this->cAction::mRno = this->cAction::mRno + 1u;
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom11End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom12::MyDTI::newInstance() const {
    return new (16u) cJob02Custom12;
}

void cJob02Custom12::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    this->cAction::mRno = 0;
    if (mpParam->mParam0 == 1) {
        mIsForce = true;
    }
    mReceptionTimer = mpHuman->getJobAdjustParam(123u);
    if (static_cast<int>(mSkillLv) > 5) {
        mReceptionTimer = mpHuman->getJobAdjustParam(124u);
    }
    if (mIsForce) {
        f32 staminaRate = mpHuman->getJobAdjustParam(122u);
        mpHuman->mStaminaCtrl.mExtDecreaseRate = mpHuman->mStaminaCtrl.mExtDecreaseRate + staminaRate;
        mReceptionTimer = mpHuman->getJobAdjustParam(125u);
        if (mpHuman->uDDOModel::mIsPawn) {
            f32 t0 = sAIPawnSys::getInstance()->getPawnPrmF32("JOB02_CS12_ADD_TIME", 5.0f);
            mReceptionTimer = mReceptionTimer + t0;
            mpHuman->setDDOMotion(MOT_BASE, 1165u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 1165u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        if (mpHuman->uDDOModel::mIsPawn) {
            f32 t0 = sAIPawnSys::getInstance()->getPawnPrmF32("JOB02_CS12_ADD_TIME", 5.0f);
            mReceptionTimer = mReceptionTimer + t0;
            mpHuman->setDDOMotion(MOT_BASE, 1164u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 1164u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
    mpHuman->mpJob02->mCS12CounterType = cpJob02::eCs12CounterInvalid;
    mpHuman->mpJob02->mIsCaounterWait = true;
    nHumanActUtility::setInvincibleTime(*mpHuman, 0.0f, false);
}

void cJob02Custom12::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    if (mRno == 0) {
        if (mReceptionTimer <= 0.0f) {
            mpHuman->mpJob02->setCounterWait(false);
            requestAction(nHuman::ACT_JOB02_CUSTOM12_END);
            mRno++;
        }
        mReceptionTimer -= mpHuman->getDeltaTime();
    }
    if (mpHuman->mpJob02->isCS12CounterSmall()) {
        requestAction(nHuman::ACT_JOB02_CUSTOM12_SUCCESS);
    } else if (mpHuman->mpJob02->isCS12CounterLarge()) {
        requestAction(nHuman::ACT_JOB02_CUSTOM12_SUCCESS_L);
    } else if (isActionMotionEnd(MOT_BASE)) {
        requestAction(nHuman::ACT_JOB02_CUSTOM12_END);
    }
}

void cJob02Custom12::final() {
    this->cHumanActBase::final();
    mpHuman->mpJob02->mIsCaounterWait = false;
    resetCstmResource();
}

MtObject* cJob02Custom12End::MyDTI::newInstance() const {
    return new (16u) cJob02Custom12End;
}

void cJob02Custom12End::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1168u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cJob02Custom12End::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom12End::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom12SuccessBase::MyDTI::newInstance() const {
    return nullptr;
}

void cJob02Custom12SuccessBase::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4131u);
    setCstmResource(mCustomSkillID);
    mOrgQuat = mpHuman->mQuat;
    mOrgPos.x = mpHuman->mPos.x;
    mOrgPos.y = mpHuman->mPos.y;
    mOrgPos.z = mpHuman->mPos.z;
    mOrgPos.pad_ = 0.0f;
    this->cAction::mRno0 = 0;
    this->cAction::mRno1 = 0;
    setLandAction(0xFFFFFFFFu);
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    mpHuman->requestOutline(29u);
}

void cJob02Custom12SuccessBase::move() {
    cHumanCustomBase::move();
    mpHuman->mObjStatus |= 0x2002;
    switch (mRno0) {
    case 0: {
        uDDOModel* pModel = mpHuman->getClimbEnemy();
        if (pModel && pModel->isEnable()) {
            MtQuaternion targetQuat;
            MtVector3 targetPos;
            createTargetPosQuat(targetPos, targetQuat, *pModel);
            mTimer += mpHuman->getDeltaTime();
            if (mTimer > 8.0f) {
                mTimer = 8.0f;
            }
            f32 rate = mTimer * 0.125f;
            targetQuat = MtQuaternion::lerp(mOrgQuat, targetQuat, rate);
            targetPos = MtVector3::lerp(mOrgPos, targetPos, rate);
            mpHuman->setQuat(targetQuat);
            mpHuman->setPos(targetPos);
        } else {
            requestAction(nHuman::ACT_FALL);
        }
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mJumpParamCtrl.initialize(mpHuman, nHuman::JPTB_BANK_JOB, mJumpIndex, false);
            if (mpHuman->isMyPlayer() && mSkillLv >= nHuman::HM_SKILL_LV_06) {
                mpHuman->mpVibration->reqVibration(0, 2, 255);
            }
            ++mRno0;
        }
        break;
    }
    case 1: {
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (mpHuman->getVelocity().y <= 0.0f) {
            setLandAction(nHuman::ACT_LAND);
            mpHuman->onLandActJudge();
        }
        break;
    }
    }
    if (mRno1 == 0 && mpHuman->getSequenceCtrlPtr()->getSequenceCount(1) > 0) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mIsConst = true;
        info.mConstUId = mpHuman->getClimbEnemyUId();
        info.mConstJoint = mConstJointNo;
        info.mShotGroup = 4;
        info.mShotIndex = mShotIndex;
        uShlBase* pShell = mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
        if (pShell) {
            pShell->getObjCollisionPtr()->mGripAttackOnly.add(mpHuman->getClimbEnemy());
        }
        ++mRno1;
    }
}

void cJob02Custom12SuccessBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOrgPos.x = offset.x + mOrgPos.x;
    mOrgPos.y = offset.y + mOrgPos.y;
    mOrgPos.z = offset.z + mOrgPos.z;
}

MtObject* cJob02Custom12Success::MyDTI::newInstance() const {
    return new (16u) cJob02Custom12Success;
}

void cJob02Custom12Success::init() {
    this->cJob02Custom12SuccessBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1166u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    mJumpIndex = 52;
    if (mSkillLv <= 5) {
        mShotIndex = 0;
    } else {
        mShotIndex = 2;
    }
}

void cJob02Custom12Success::move() {
    this->cJob02Custom12SuccessBase::move();
}

void cJob02Custom12Success::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob02Custom12Success::createTargetPosQuat(MtVector3& targetPos, MtQuaternion& targetQuat, const uDDOModel& target) {
    MtMatrix jmat;
    u32 jointIndex = target.getJointIndexFromNo(4);
    if (jointIndex != 255) {
        jmat = target.getWorldMatrix(4);
        mConstJointNo = 4;
    } else {
        jointIndex = target.getJointIndexFromNo(0);
        if (jointIndex != 255) {
            jmat = target.getWorldMatrix(0);
            mConstJointNo = 0;
        } else {
            jmat = target.getWorldMatrix(-1);
        }
    }
    MtMatrix mat = target.getWorldMatrix(-1);
    nDDOMath::calcRotateVectorYZPos(mat, mat.m[1], -mat.m[2], jmat.m[3]);
    targetQuat.setRotationMatrix(mat);
    targetPos = MtVector3(mat.m[3]);
}

MtObject* cJob02Custom12SuccessLarge::MyDTI::newInstance() const {
    return new (16u) cJob02Custom12SuccessLarge;
}

void cJob02Custom12SuccessLarge::init() {
    cJob02Custom12SuccessBase::init();
    mpHuman->setDDOMotion(nHuman::MOT_JOB02_CUSTOM12_SUCCESS_L, true, 1, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT1);
    mJumpIndex = 53;
    mShotIndex = mSkillLv >= nHuman::HM_SKILL_LV_06 ? 3 : 1;
    uDDOModel* pModel = mpHuman->getClimbEnemy();
    if (pModel != nullptr) {
        f32 targetAngle = pModel->getAngle().y;
        if (nDDOMath::isFront(pModel->getPos(), mpHuman->getPos(), targetAngle, 0.785398245f)) {
            mAngleType = 1;
        } else if (nDDOMath::isFront(pModel->getPos(), mpHuman->getPos(), targetAngle + 1.57079649f, 0.785398245f)) {
            mAngleType = 3;
        } else if (nDDOMath::isFront(pModel->getPos(), mpHuman->getPos(), targetAngle + -1.57079649f, 0.785398245f)) {
            mAngleType = 4;
        } else {
            mAngleType = 2;
        }
    }
}

void cJob02Custom12SuccessLarge::move() {
    this->cJob02Custom12SuccessBase::move();
}

void cJob02Custom12SuccessLarge::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

void cJob02Custom12SuccessLarge::createTargetPosQuat(MtVector3& targetPos, MtQuaternion& targetQuat, const uDDOModel& target) {
    MtMatrix jmat;
    jmat = target.getWorldMatrix(mpHuman->getClimbJointNo());
    mConstJointNo = mpHuman->getClimbJointNo();
    MtVector3 climbOffset(mpHuman->getClimbJointOffset());
    climbOffset = climbOffset.transformCoord(jmat);
    MtMatrix mat(target.getWorldMatrix(-1));
    nDDOMath::calcRotateVectorYZPos(mat, MtVector3(mat.m[1]), MtVector3(-mat.m[2]), MtVector3(jmat.m[3]));
    targetQuat.setRotationMatrix(mat);
    MtQuaternion modQuat;
    if (mAngleType == 2) {
        modQuat.setRotationRollPitchYaw(0.0f, 3.14159298f, 0.0f);
        targetQuat *= modQuat;
    } else if (mAngleType == 3) {
        modQuat.setRotationRollPitchYaw(0.0f, 1.57079649f, 0.0f);
        targetQuat *= modQuat;
    } else if (mAngleType == 4) {
        modQuat.setRotationRollPitchYaw(0.0f, -1.57079649f, 0.0f);
        targetQuat *= modQuat;
    }
    targetPos = climbOffset;
}

MtObject* cJob02Custom13::MyDTI::newInstance() const {
    return new (16u) cJob02Custom13;
}

void cJob02Custom13::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4136u);
    setCstmResource(mCustomSkillID);
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>((t0 * 2) + 1218), true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
}

void cJob02Custom13::move() {
    cHumanCustomBase::move();
    mpModel->mObjStatus |= 0x1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            if (mpHuman->isMaster()) {
                cpShlShotCtrl::cShlShotReqInfo info;
                info.mPos = mpHuman->mPos;
                info.mDirection = mpHuman->getWorldMatrix(-1).m[2].normalizeFast();
                info.mShotGroup = 5;
                info.mShotIndex = 0;
                if (isCustomSKillBuildUp()) {
                    info.mShotIndex = 1;
                }
                info.setShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
                info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
                mpHuman->getShlShotCtrlPtr()->requestShotShell(info, false);
            }
            mRno0++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    default:
        break;
    }
}

void cJob02Custom13::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom13_Air::MyDTI::newInstance() const {
    return new (16u) cJob02Custom13_Air;
}

void cJob02Custom13_Air::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4136u);
    setCstmResource(mCustomSkillID);
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>((t0 * 2) + 1219), true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    this->cAction::mRno0 = 0;
    this->cAction::mRno1 = 0;
    mIsJunpEnd = false;
    mIsShlEnd = false;
    setFallAction(0xFFFFFFFFu);
    setLandAction(0xFFFFFFFFu);
    mpHuman->mpJob02->countupAirCS13();
}

__attribute__((weak)) void cJob02Custom13_Air::move() {
    DDON_STUB("cJob02Custom13_Air::move")
    /* stub */
}

void cJob02Custom13_Air::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom13_Air2::MyDTI::newInstance() const {
    return new (16u) cJob02Custom13_Air2;
}

void cJob02Custom13_Air2::preInit() {
    cAction::preInit();
    mpHuman = static_cast<uHuman*>(mpModel);
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM13;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    if (mpModel->isMaster()) {
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mPos = mpModel->mPos;
        info.mShotGroup = 5;
        info.mShotIndex = 0;
        if (isCustomSKillBuildUp()) {
            info.mShotIndex = 1;
        }
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_POS);
        info.addShotSts(cpShlShotCtrl::SHL_NET_STS_NO_ACTION);
        mpModel->getShlShotCtrlPtr()->requestShotShell(info, false);
    }
}

void cJob02Custom13_Air2::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4136u);
    setCstmResource(mCustomSkillID);
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>((t0 * 2) + 1219), true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    this->cAction::mRno0 = 0;
    setFallAction(25u);
}

void cJob02Custom13_Air2::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    switch (this->cAction::mRno0) {
        case 0:
        {
            mJumpParamCtrl.initialize(mpHuman, 1u, 59u, true);
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            break;
        }
        case 1:
        {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            }
            break;
        }
        case 2:
        {
            mpHuman->mIsLandActJudge = true;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            if (mpHuman->isMaster()) {
                if (isActionMotionEnd(MOT_BASE)) {
                    endAction();
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
            break;
        }
        case 3:
        {
            mpHuman->mIsLandActJudge = true;
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            endAction();
            break;
        }
        default:
        {
            break;
        }
    }
}

void cJob02Custom13_Air2::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom14::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14;
}

void cJob02Custom14::init() {
    this->cJob02WireThrowCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mIsWideLock = true;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.speed > 0.2f) {
            mIsWideLock = false;
        }
    }
    mCreateTargetAngle = mpHuman->getJobAdjustParam(138);
    mCreateTargetRange = mpHuman->getJobAdjustParam(139);
    createTargetPos(false, mIsWideLock, mCreateTargetAngle, mCreateTargetRange);
    MtVector3 dir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(dir, 0.3490659f);
    mRno0 = 0;
    mRno1 = 0;
    mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_CUSTOM14_WIRE_THROW_BOTTOM, false, 0, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_CUSTOM14_WIRE_THROW_TOP, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mRno0 = 0;
}

void cJob02Custom14::move() {
    this->cJob02WireThrowCustomBase::move();
    mpModel->mObjStatus |= 1;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsThrowMove) {
            createTargetPos(false, mIsWideLock, mCreateTargetAngle, mCreateTargetRange);
            mIsThrowMove = true;
            getHandJointPos(mWireTsumePos);
            MtVector3 Offset = mpHuman->mQuat.getDirection().normalizeFast();
            Offset.setLength(50.0f);
            Offset.y += 100.0f;
            mOldColPos = mpHuman->getWorldPos() + Offset;
            mRno0++;
        }
        break;
    case 1:
        {
            uJobEquip* pWire = mpHuman->getWireModel();
            if (pWire != nullptr) {
                uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
                uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
                if (pJntWire != nullptr && pJntPl != nullptr) {
                    mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
                }
                moveWire(true);
                mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, WIRE_NODE_INDEX);
                if (isCreateWireNode()) {
                    cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, WIRE_NODE_INDEX, false, 0xffffffff);
                    if (pNode != nullptr) {
                        pNode->mWmat = MtMatrix::Identity;
                        const cCollNode* pColNode = pNode->getCollNode();
                        cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                        f32 length;
                        pGeom->mOffset0 = mOldColPos;
                        pGeom->mOffset1 = mWireTsumePos;
                        mOldColPos = pGeom->mOffset1;
                    }
                }
                if (mIsCatch) {
                    mRno0++;
                }
            }
        }
        break;
    }
    switch (mRno1) {
    case 0:
        if (mIsCatch) {
            mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_CUSTOM14_WIRE_THROW_BACK_BOTTOM, false, 0, -1.0f, 13.0f, 1.0f);
            mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_CUSTOM14_WIRE_THROW_BACK_TOP, false, 0, -1.0f, 13.0f, 1.0f);
            mRno1++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
}

void cJob02Custom14::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
    resetCstmResource();
}

MtObject* cJob02Custom14_Air::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Air;
}

void cJob02Custom14_Air::init() {
    this->cJob02WireThrowCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    mIsWideLock = true;
    if (mpHuman->isMyPlayer()) {
        if (mpHuman->getInputPtr()->mMoveInfo.speed > 0.2f) {
            mIsWideLock = false;
        }
    }
    mCreateTargetAngle = mpHuman->getJobAdjustParam(138);
    mCreateTargetRange = mpHuman->getJobAdjustParam(139);
    createTargetPos(false, mIsWideLock, mCreateTargetAngle, mCreateTargetRange);
    MtVector3 dir = (mWireTargetPos - mpHuman->getWorldPos()).normalizeFast();
    mpHuman->mpRotateCtrl->setFinalDir(dir, 0.3490659f);
    mRno0 = 0;
    mRno1 = 0;
    mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_CUSTOM14_WIRE_THROW_AIR_BOTTOM, false, 0, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_CUSTOM14_WIRE_THROW_AIR_TOP, false, 0, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1, 16);
    mpHuman->getActionRequestPtr()->setLandAction(-1);
}

void cJob02Custom14_Air::move() {
    this->cJob02WireThrowCustomBase::move();
    mpModel->mObjStatus |= 2;
    mpHuman->mObjStatus |= 0x2000;
    switch (mRno0) {
    case 0:
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0 && !mIsThrowMove) {
            createTargetPos(false, mIsWideLock, mCreateTargetAngle, mCreateTargetRange);
            mpHuman->onLandActJudge();
            mIsThrowMove = true;
            getHandJointPos(mWireTsumePos);
            mOldColPos = mWireTsumePos;
            mJumpParamCtrl.initializeY(mpHuman, nHuman::JPTB_BANK_JOB, 11);
            mRno0++;
        }
        break;
    case 1:
        {
            uJobEquip* pWire = mpHuman->getWireModel();
            if (pWire != nullptr) {
                uModel::Joint* pJntWire = pWire->getJointFromNo(mJntNoThrowWire);
                uModel::Joint* pJntPl = pWire->getJointFromNo(mJntNoHandWire);
                if (pJntWire != nullptr && pJntPl != nullptr) {
                    mWireLength = (pJntWire->getWorldPos() - pJntPl->getWorldPos()).length();
                }
                moveWire(true);
                mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_CUSTOM, WIRE_NODE_INDEX);
                if (isCreateWireNode()) {
                    cHitNode* pNode = mpHuman->getObjCollisionPtr()->createNodeFromIndex(nHuman::COL_BANK_CUSTOM, WIRE_NODE_INDEX, false, 0xffffffff);
                    if (pNode != nullptr) {
                        pNode->mWmat = MtMatrix::Identity;
                        const cCollNode* pColNode = pNode->getCollNode();
                        cCollGeom* pGeom = pColNode->mpCollGeom->getData(0);
                        f32 length;
                        pGeom->mOffset0 = mOldColPos;
                        pGeom->mOffset1 = mWireTsumePos;
                        mOldColPos = pGeom->mOffset1;
                    }
                }
                if (mIsCatch) {
                    mRno0++;
                }
            }
        }
        break;
    }
    switch (mRno1) {
    case 0:
        if (mIsCatch) {
            mpModel->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_CUSTOM14_WIRE_BACK_AIR_TOP, false, 0, -1.0f, 13.0f, 1.0f);
            mpModel->setDDOMotion(MOT_BLEND1, nHuman::MOT_JOB02_CUSTOM14_WIRE_BACK_AIR_BOTTOM, false, 0, -1.0f, 13.0f, 1.0f);
            mRno1++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    }
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cJob02Custom14_Air::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    mpHuman->getObjCollisionPtr()->killNode(2u, 1u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuBase::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuBase;
}

void cJob02Custom14_ZentyuBase::init() {
    cJob02WireThrowCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM14;
    mSpeed = mpHuman->getJobAdjustParam(128);
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    cContextInterface& pInterface = mpHuman->getContextInterface();
    if (mpModel->isMaster()) {
        pInterface.setTargetPos(mpHuman->mpJob02->getWireHitPos());
    }
    mWireTsumePos = pInterface.getTargetPos();
    MtVector3 Dir = mWireTsumePos - mpModel->getWorldPos();
    Dir.y = 0.0f;
    Dir = Dir.normalize();
    mpHuman->mpRotateCtrl->setFinalDir(Dir, 3.141593f);
    mRno0 = 0;
    mRno1 = 0;
    mIsThrowMove = true;
    mIsReverse = true;
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->setLandAction(0xffffffff);
    }
    if (mIsLand) {
        s32 motNo = nHuman::MOT_JOB02_CUSTOM14_ZENTYU;
        if (isCustomSKillBuildUp()) {
            motNo = nHuman::MOT_JOB02_CUSTOM14_ZENTYU_EX;
        }
        mpHuman->setDDOMotion(MOT_BASE, motNo, false, 0, -1.0f, 0.0f, 1.0f);
    } else {
        s32 motNo = nHuman::MOT_JOB02_CUSTOM14_ZENTYU_AIR;
        if (isCustomSKillBuildUp()) {
            motNo = nHuman::MOT_JOB02_CUSTOM14_ZENTYU_AIR_EX;
        }
        mpHuman->setDDOMotion(MOT_BASE, motNo, false, 0, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, nHuman::SEQ_PAGE_SEQ_CNT, nHuman::SEQ_SEQ_CNT0);
}

void cJob02Custom14_ZentyuBase::move() {
    this->cHumanCustomBase::move();
    mIsWireScrHitNow = false;
    if (mpHuman->getWireModel() == nullptr) {
        endAction();
    }
    switch (this->cAction::mRno0) {
        case 0:
        {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) <= 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    u32 index = mJumpParamNo;
                    mJumpParamCtrl.initialize(mpHuman, 1u, index, true);
                    mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
                    mpHuman->mpJob02->mAirCountCS14 = mpHuman->mpJob02->mAirCountCS14 + 1u;
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    mpHuman->mObjStatus = mPreOst | mpHuman->mObjStatus;
                }
            } else {
                u32 index = mJumpParamNo;
                mJumpParamCtrl.initialize(mpHuman, 1u, index, true);
                mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
                mpHuman->mpJob02->mAirCountCS14 = mpHuman->mpJob02->mAirCountCS14 + 1u;
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
            break;
        }
        case 1:
        {
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            moveWire(true);
            mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
            if (isActionMotionEnd(MOT_BASE)) {
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
            break;
        }
        case 2:
        {
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
            moveWire(true);
            if (mpHuman->getActionRequestPtr() != nullptr) {
                mpHuman->getActionRequestPtr()->mLandAction = 4153;
                bool t0 = isCustomSKillBuildUp();
                mpHuman->setDDOMotion(MOT_BASE, !t0 ? 1226u : 1236u, false, 0u, -1.0f, 0.0f, 1.0f);
            } else {
                bool t0 = isCustomSKillBuildUp();
                mpHuman->setDDOMotion(MOT_BASE, !t0 ? 1226u : 1236u, false, 0u, -1.0f, 0.0f, 1.0f);
            }
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            break;
        }
        case 3:
        {
            moveWire(true);
            mJumpParamCtrl.updateParam(mpHuman);
            mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            mpHuman->mObjStatus = mpHuman->mObjStatus | 8194ul;
            mFrontCheckTime = mpHuman->getDeltaTime() + mFrontCheckTime;
            if (mFrontCheckTime >= 150.0f) {
                mpHuman->getActionRequestPtr()->mRequestActionReq = 8222;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void cJob02Custom14_ZentyuBase::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_Zentyu_UPUP::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Zentyu_UPUP;
}

MtObject* cJob02Custom14_Zentyu_UP::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Zentyu_UP;
}

MtObject* cJob02Custom14_Zentyu_Mid::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Zentyu_Mid;
}

MtObject* cJob02Custom14_Zentyu_Down::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Zentyu_Down;
}

MtObject* cJob02Custom14_Zentyu_DownDown::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Zentyu_DownDown;
}

MtObject* cJob02Custom14_ZentyuAir_UPUP::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuAir_UPUP;
}

void cJob02Custom14_ZentyuAir_UPUP::init() {
    this->cJob02Custom14_ZentyuBase::init();
}

void cJob02Custom14_ZentyuAir_UPUP::move() {
    this->cJob02Custom14_ZentyuBase::move();
}

void cJob02Custom14_ZentyuAir_UPUP::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuAir_UP::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuAir_UP;
}

void cJob02Custom14_ZentyuAir_UP::init() {
    this->cJob02Custom14_ZentyuBase::init();
}

void cJob02Custom14_ZentyuAir_UP::move() {
    this->cJob02Custom14_ZentyuBase::move();
}

void cJob02Custom14_ZentyuAir_UP::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuAir_Mid::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuAir_Mid;
}

void cJob02Custom14_ZentyuAir_Mid::init() {
    this->cJob02Custom14_ZentyuBase::init();
}

void cJob02Custom14_ZentyuAir_Mid::move() {
    this->cJob02Custom14_ZentyuBase::move();
}

void cJob02Custom14_ZentyuAir_Mid::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuAir_Down::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuAir_Down;
}

void cJob02Custom14_ZentyuAir_Down::init() {
    this->cJob02Custom14_ZentyuBase::init();
}

void cJob02Custom14_ZentyuAir_Down::move() {
    this->cJob02Custom14_ZentyuBase::move();
}

void cJob02Custom14_ZentyuAir_Down::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuAir_DownDown::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuAir_DownDown;
}

void cJob02Custom14_ZentyuAir_DownDown::init() {
    this->cJob02Custom14_ZentyuBase::init();
}

void cJob02Custom14_ZentyuAir_DownDown::move() {
    this->cJob02Custom14_ZentyuBase::move();
}

void cJob02Custom14_ZentyuAir_DownDown::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuLoop::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuLoop;
}

void cJob02Custom14_ZentyuLoop::init() {
    cJob02WireThrowCustomBase::init();
    u32 ActNo = nHuman::ACT_JOB02_CUSTOM14;
    getCustomSkillIDAndLevelFromActNo(ActNo);
    setCstmResource(mCustomSkillID);
    cContextInterface& pInterface = mpHuman->getContextInterface();
    if (mpModel->isMaster()) {
        pInterface.setTargetPos(mpHuman->mpJob02->getWireHitPos());
    }
    mWireTsumePos = pInterface.getTargetPos();
    mIsThrowMove = true;
    mIsReverse = true;
    mRno0 = 0;
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->setLandAction(nHuman::ACT_JOB_02_BASE_AIR_L_LAND_00);
    }
    mpHuman->setDDOMotion(MOT_BASE, nHuman::MOT_JOB02_CUSTOM14_ZENTYU_LOOP, false, 0, -1.0f, 0.0f, 1.0f);
}

void cJob02Custom14_ZentyuLoop::move() {
    this->cHumanCustomBase::move();
    mIsWireScrHitNow = false;
    if (mpHuman->getWireModel() == nullptr) {
        endAction();
    }
    mpHuman->mIsLandActJudge = true;
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    moveWire(true);
    if (!mpHuman->isMaster()) {
        return;
    }
    mFrontCheckTime = mpHuman->getDeltaTime() + mFrontCheckTime;
    if (mFrontCheckTime >= 150.0f) {
        mpHuman->getActionRequestPtr()->mRequestActionReq = 8222;
    }
}

void cJob02Custom14_ZentyuLoop::final() {
    this->cHumanActBase::final();
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getObjCollisionPtr()->killNode(15u, 4u);
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuLand::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuLand;
}

void cJob02Custom14_ZentyuLand::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4139u);
    setCstmResource(mCustomSkillID);
    f32 t0 = mpHuman->getJobAdjustParam(69u);
    f32 t2 = mpHuman->getJobAdjustParam(70u);
    if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t0)) {
        mpHuman->mVelocity.x = MtVector3::Zero.x;
        mpHuman->mVelocity.y = MtVector3::Zero.y;
        mpHuman->mVelocity.z = MtVector3::Zero.z;
        mpHuman->mVelocity.pad_ = 0.0f;
        mpHuman->mAcceleration.x = MtVector3::Zero.x;
        mpHuman->mAcceleration.y = MtVector3::Zero.y;
        mpHuman->mAcceleration.z = MtVector3::Zero.z;
        mpHuman->mAcceleration.pad_ = 0.0f;
        mpHuman->setDDOMotion(MOT_BASE, 1230u, false, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > (-t2)) {
            mpHuman->mVelocity.x = MtVector3::Zero.x;
            mpHuman->mVelocity.y = MtVector3::Zero.y;
            mpHuman->mVelocity.z = MtVector3::Zero.z;
            mpHuman->mVelocity.pad_ = 0.0f;
            mpHuman->mAcceleration.x = MtVector3::Zero.x;
            mpHuman->mAcceleration.y = MtVector3::Zero.y;
            mpHuman->mAcceleration.z = MtVector3::Zero.z;
            mpHuman->mAcceleration.pad_ = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, 1231u, false, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->mVelocity.x = MtVector3::Zero.x;
            mpHuman->mVelocity.y = MtVector3::Zero.y;
            mpHuman->mVelocity.z = MtVector3::Zero.z;
            mpHuman->mVelocity.pad_ = 0.0f;
            mpHuman->mAcceleration.x = MtVector3::Zero.x;
            mpHuman->mAcceleration.y = MtVector3::Zero.y;
            mpHuman->mAcceleration.z = MtVector3::Zero.z;
            mpHuman->mAcceleration.pad_ = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, 1232u, false, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cJob02Custom14_ZentyuLand::move() {
    this->cHumanCustomBase::move();
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8193ul;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

void cJob02Custom14_ZentyuLand::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom14_UpperCut::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_UpperCut;
}

void cJob02Custom14_UpperCut::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4139u);
    setCstmResource(mCustomSkillID);
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, !t0 ? 1228u : 1238u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setFallAction(25u);
    setLandAction(0xFFFFFFFFu);
}

void cJob02Custom14_UpperCut::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno0 == 1) {
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                nHuman::HM_SKILL_LV t0 = mSkillLv;
                mJumpParamCtrl.addInitialize(mpHuman, 1u, static_cast<u32>(t0 + 61), false);
                mJumpParamCtrl.initializeY(mpHuman, 1u, static_cast<u32>(t0 + 61));
                setLandAction(14u);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob02Custom14_UpperCut::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom14_Stop::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_Stop;
}

void cJob02Custom14_Stop::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4139u);
    setCstmResource(mCustomSkillID);
    mpHuman->setDDOMotion(MOT_BASE, 1227u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setFallAction(25u);
    setLandAction(0xFFFFFFFFu);
}

void cJob02Custom14_Stop::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno0 == 1) {
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            setEndAction(25u);
            endAction();
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                nHuman::HM_SKILL_LV t0 = mSkillLv;
                mJumpParamCtrl.addInitialize(mpHuman, 1u, static_cast<u32>(t0 + 71), false);
                mJumpParamCtrl.initializeY(mpHuman, 1u, static_cast<u32>(t0 + 71));
                setLandAction(14u);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob02Custom14_Stop::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

MtObject* cJob02Custom14_ZentyuLandFnish::MyDTI::newInstance() const {
    return new (16u) cJob02Custom14_ZentyuLandFnish;
}

void cJob02Custom14_ZentyuLandFnish::init() {
    this->cHumanCustomBase::init();
    getCustomSkillIDAndLevelFromActNo(4139u);
    setCstmResource(mCustomSkillID);
    bool t0 = isCustomSKillBuildUp();
    mpHuman->setDDOMotion(MOT_BASE, !t0 ? 1229u : 1239u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    setFallAction(25u);
    setLandAction(0xFFFFFFFFu);
}

void cJob02Custom14_ZentyuLandFnish::move() {
    this->cHumanCustomBase::move();
    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    mpHuman->mObjStatus = mpHuman->mObjStatus | 8192ul;
    if (this->cAction::mRno0 == 1) {
        mpHuman->mIsLandActJudge = true;
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    } else {
        if (this->cAction::mRno0 == 0) {
            if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
                mJumpParamCtrl.addInitialize(mpHuman, 1u, 92u, false);
                mJumpParamCtrl.initializeY(mpHuman, 1u, 92u);
                setLandAction(14u);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cJob02Custom14_ZentyuLandFnish::final() {
    this->cHumanActBase::final();
    resetCstmResource();
}

const MtDTI& cJob02AttackS::getDTI() const {
    return cJob02AttackS::DTI;
}

const MtDTI& cJob02AttackDelayCombo::getDTI() const {
    return cJob02AttackDelayCombo::DTI;
}

const MtDTI& cJob02AttackL::getDTI() const {
    return cJob02AttackL::DTI;
}

const MtDTI& cJob02AttackLEnd::getDTI() const {
    return cJob02AttackLEnd::DTI;
}

const MtDTI& cJob02AttackAirS00::getDTI() const {
    return cJob02AttackAirS00::DTI;
}

const MtDTI& cJob02AttackAirS01::getDTI() const {
    return cJob02AttackAirS01::DTI;
}

const MtDTI& cJob02WallJumpPre::getDTI() const {
    return cJob02WallJumpPre::DTI;
}

const MtDTI& cJob02WallJump::getDTI() const {
    return cJob02WallJump::DTI;
}

const MtDTI& cJob02SecondJump::getDTI() const {
    return cJob02SecondJump::DTI;
}

const MtDTI& cJob02FallFromCS06::getDTI() const {
    return cJob02FallFromCS06::DTI;
}

const MtDTI& cJob02WireReady::getDTI() const {
    return cJob02WireReady::DTI;
}

const MtDTI& cJob02WireWait::getDTI() const {
    return cJob02WireWait::DTI;
}

const MtDTI& cJob02WireWaitAir::getDTI() const {
    return cJob02WireWaitAir::DTI;
}

const MtDTI& cJob02WireThrow::getDTI() const {
    return cJob02WireThrow::DTI;
}

const MtDTI& cJob02WireThrowAir::getDTI() const {
    return cJob02WireThrowAir::DTI;
}

const MtDTI& cJob02WireJumpBase::getDTI() const {
    return cJob02WireJumpBase::DTI;
}

const MtDTI& cJob02WireJump::getDTI() const {
    return cJob02WireJump::DTI;
}

const MtDTI& cJob02WireJumpAir::getDTI() const {
    return cJob02WireJumpAir::DTI;
}

const MtDTI& cJob02WireJumpHitKick::getDTI() const {
    return cJob02WireJumpHitKick::DTI;
}

const MtDTI& cJob02WireJumpHitLand::getDTI() const {
    return cJob02WireJumpHitLand::DTI;
}

const MtDTI& cJob02WireReadyEnd::getDTI() const {
    return cJob02WireReadyEnd::DTI;
}

const MtDTI& cJob02WireLand::getDTI() const {
    return cJob02WireLand::DTI;
}

const MtDTI& cJob02WireJumpFall::getDTI() const {
    return cJob02WireJumpFall::DTI;
}

const MtDTI& cJob02WireJumpThroughLand::getDTI() const {
    return cJob02WireJumpThroughLand::DTI;
}

const MtDTI& cJob02AttackAirL00::getDTI() const {
    return cJob02AttackAirL00::DTI;
}

const MtDTI& cJob02AttackAirLLand00::getDTI() const {
    return cJob02AttackAirLLand00::DTI;
}

const MtDTI& cJob02Evasion00::getDTI() const {
    return cJob02Evasion00::DTI;
}

const MtDTI& cJob02EvasionFall::getDTI() const {
    return cJob02EvasionFall::DTI;
}

const MtDTI& cJob02ClimeEnemyAttack::getDTI() const {
    return cJob02ClimeEnemyAttack::DTI;
}

const MtDTI& cJob02ClimeEnemyAttackEnd::getDTI() const {
    return cJob02ClimeEnemyAttackEnd::DTI;
}

const MtDTI& cJob02Custom01::getDTI() const {
    return cJob02Custom01::DTI;
}

const MtDTI& cJob02Custom01_attack01::getDTI() const {
    return cJob02Custom01_attack01::DTI;
}

const MtDTI& cJob02Custom02Begin::getDTI() const {
    return cJob02Custom02Begin::DTI;
}

const MtDTI& cJob02Custom02Finish::getDTI() const {
    return cJob02Custom02Finish::DTI;
}

const MtDTI& cJob02Custom03::getDTI() const {
    return cJob02Custom03::DTI;
}

const MtDTI& cJob02Custom03_Attack::getDTI() const {
    return cJob02Custom03_Attack::DTI;
}

const MtDTI& cJob02Custom03_AvoidAttack::getDTI() const {
    return cJob02Custom03_AvoidAttack::DTI;
}

const MtDTI& cJob02Custom04WireThrow::getDTI() const {
    return cJob02Custom04WireThrow::DTI;
}

const MtDTI& cJob02Custom04PullUp::getDTI() const {
    return cJob02Custom04PullUp::DTI;
}

const MtDTI& cJob02Custom05WireThrowBase::getDTI() const {
    return cJob02Custom05WireThrowBase::DTI;
}

const MtDTI& cJob02Custom05JumpWire::getDTI() const {
    return cJob02Custom05JumpWire::DTI;
}

const MtDTI& cJob02Custom05JumpWireAir::getDTI() const {
    return cJob02Custom05JumpWireAir::DTI;
}

const MtDTI& cJob02Custom05DropAttack::getDTI() const {
    return cJob02Custom05DropAttack::DTI;
}

const MtDTI& cJob02Custom05Land::getDTI() const {
    return cJob02Custom05Land::DTI;
}

const MtDTI& cJob02Custom06::getDTI() const {
    return cJob02Custom06::DTI;
}

const MtDTI& cJob02Custom07::getDTI() const {
    return cJob02Custom07::DTI;
}

const MtDTI& cJob02Custom07_Jump::getDTI() const {
    return cJob02Custom07_Jump::DTI;
}

const MtDTI& cJob02Custom07_Failed::getDTI() const {
    return cJob02Custom07_Failed::DTI;
}

const MtDTI& cJob02Custom07Air::getDTI() const {
    return cJob02Custom07Air::DTI;
}

const MtDTI& cJob02Custom07Air_Jump::getDTI() const {
    return cJob02Custom07Air_Jump::DTI;
}

const MtDTI& cJob02Custom07Air_Failed::getDTI() const {
    return cJob02Custom07Air_Failed::DTI;
}

const MtDTI& cJob02Custom08::getDTI() const {
    return cJob02Custom08::DTI;
}

const MtDTI& cJob02Custom08_Ignite_Pre::getDTI() const {
    return cJob02Custom08_Ignite_Pre::DTI;
}

const MtDTI& cJob02Custom08_Ignite::getDTI() const {
    return cJob02Custom08_Ignite::DTI;
}

const MtDTI& cJob02Custom09::getDTI() const {
    return cJob02Custom09::DTI;
}

const MtDTI& cJob02Custom09Land::getDTI() const {
    return cJob02Custom09Land::DTI;
}

const MtDTI& cJob02Custom09Finish::getDTI() const {
    return cJob02Custom09Finish::DTI;
}

const MtDTI& cJob02Custom10::getDTI() const {
    return cJob02Custom10::DTI;
}

const MtDTI& cJob02Custom10Slide::getDTI() const {
    return cJob02Custom10Slide::DTI;
}

const MtDTI& cJob02Custom10Fall::getDTI() const {
    return cJob02Custom10Fall::DTI;
}

const MtDTI& cJob02Custom11::getDTI() const {
    return cJob02Custom11::DTI;
}

const MtDTI& cJob02Custom11Start::getDTI() const {
    return cJob02Custom11Start::DTI;
}

const MtDTI& cJob02Custom11End::getDTI() const {
    return cJob02Custom11End::DTI;
}

const MtDTI& cJob02Custom12::getDTI() const {
    return cJob02Custom12::DTI;
}

const MtDTI& cJob02Custom12End::getDTI() const {
    return cJob02Custom12End::DTI;
}

const MtDTI& cJob02Custom12Success::getDTI() const {
    return cJob02Custom12Success::DTI;
}

const MtDTI& cJob02Custom12SuccessLarge::getDTI() const {
    return cJob02Custom12SuccessLarge::DTI;
}

const MtDTI& cJob02Custom13::getDTI() const {
    return cJob02Custom13::DTI;
}

const MtDTI& cJob02Custom13_Air::getDTI() const {
    return cJob02Custom13_Air::DTI;
}

const MtDTI& cJob02Custom13_Air2::getDTI() const {
    return cJob02Custom13_Air2::DTI;
}

const MtDTI& cJob02Custom14::getDTI() const {
    return cJob02Custom14::DTI;
}

const MtDTI& cJob02Custom14_Air::getDTI() const {
    return cJob02Custom14_Air::DTI;
}

const MtDTI& cJob02Custom14_ZentyuBase::getDTI() const {
    return cJob02Custom14_ZentyuBase::DTI;
}

const MtDTI& cJob02Custom14_ZentyuAir_UPUP::getDTI() const {
    return cJob02Custom14_ZentyuAir_UPUP::DTI;
}

const MtDTI& cJob02Custom14_ZentyuAir_UP::getDTI() const {
    return cJob02Custom14_ZentyuAir_UP::DTI;
}

const MtDTI& cJob02Custom14_ZentyuAir_Mid::getDTI() const {
    return cJob02Custom14_ZentyuAir_Mid::DTI;
}

const MtDTI& cJob02Custom14_ZentyuAir_Down::getDTI() const {
    return cJob02Custom14_ZentyuAir_Down::DTI;
}

const MtDTI& cJob02Custom14_ZentyuAir_DownDown::getDTI() const {
    return cJob02Custom14_ZentyuAir_DownDown::DTI;
}

const MtDTI& cJob02Custom14_ZentyuLoop::getDTI() const {
    return cJob02Custom14_ZentyuLoop::DTI;
}

const MtDTI& cJob02Custom14_ZentyuLand::getDTI() const {
    return cJob02Custom14_ZentyuLand::DTI;
}

const MtDTI& cJob02Custom14_UpperCut::getDTI() const {
    return cJob02Custom14_UpperCut::DTI;
}

const MtDTI& cJob02Custom14_Stop::getDTI() const {
    return cJob02Custom14_Stop::DTI;
}

const MtDTI& cJob02Custom14_ZentyuLandFnish::getDTI() const {
    return cJob02Custom14_ZentyuLandFnish::DTI;
}

const MtDTI& cJob02Custom14_Zentyu_UPUP::getDTI() const {
    return cJob02Custom14_Zentyu_UPUP::DTI;
}

const MtDTI& cJob02Custom14_Zentyu_UP::getDTI() const {
    return cJob02Custom14_Zentyu_UP::DTI;
}

const MtDTI& cJob02Custom14_Zentyu_Mid::getDTI() const {
    return cJob02Custom14_Zentyu_Mid::DTI;
}

const MtDTI& cJob02Custom14_Zentyu_Down::getDTI() const {
    return cJob02Custom14_Zentyu_Down::DTI;
}

const MtDTI& cJob02Custom14_Zentyu_DownDown::getDTI() const {
    return cJob02Custom14_Zentyu_DownDown::DTI;
}

const MtDTI& cJob02Custom01Base::getDTI() const {
    return cJob02Custom01Base::DTI;
}

inline cJob02AttackS::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackS::MyDTI cJob02AttackS::DTI("cJob02AttackS", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob02AttackDelayCombo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackDelayCombo::MyDTI cJob02AttackDelayCombo::DTI("cJob02AttackDelayCombo", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob02AttackL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackL::MyDTI cJob02AttackL::DTI("cJob02AttackL", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cJob02AttackLEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackLEnd::MyDTI cJob02AttackLEnd::DTI("cJob02AttackLEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob02AttackAirS00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackAirS00::MyDTI cJob02AttackAirS00::DTI("cJob02AttackAirS00", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02AttackAirS01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackAirS01::MyDTI cJob02AttackAirS01::DTI("cJob02AttackAirS01", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02WallJumpPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02WallJumpPre::MyDTI cJob02WallJumpPre::DTI("cJob02WallJumpPre", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02WallJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02WallJump::MyDTI cJob02WallJump::DTI("cJob02WallJump", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02SecondJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02SecondJump::MyDTI cJob02SecondJump::DTI("cJob02SecondJump", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cJob02FallFromCS06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02FallFromCS06::MyDTI cJob02FallFromCS06::DTI("cJob02FallFromCS06", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02WireJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02WireJump::MyDTI cJob02WireJump::DTI("cJob02WireJump", &::cJob02WireJumpBase::DTI, 128ul, 0u, 0u);

inline cJob02WireJumpAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02WireJumpAir::MyDTI cJob02WireJumpAir::DTI("cJob02WireJumpAir", &::cJob02WireJumpBase::DTI, 128ul, 0u, 0u);

inline cJob02WireJumpFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02WireJumpFall::MyDTI cJob02WireJumpFall::DTI("cJob02WireJumpFall", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02AttackAirL00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackAirL00::MyDTI cJob02AttackAirL00::DTI("cJob02AttackAirL00", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02AttackAirLLand00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02AttackAirLLand00::MyDTI cJob02AttackAirLLand00::DTI("cJob02AttackAirLLand00", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cJob02Evasion00::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Evasion00::MyDTI cJob02Evasion00::DTI("cJob02Evasion00", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cJob02EvasionFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02EvasionFall::MyDTI cJob02EvasionFall::DTI("cJob02EvasionFall", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02ClimeEnemyAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02ClimeEnemyAttack::MyDTI cJob02ClimeEnemyAttack::DTI("cJob02ClimeEnemyAttack", &::cHumanActEnemyClimbBase::DTI, 224ul, 0u, 0u);

inline cJob02ClimeEnemyAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02ClimeEnemyAttackEnd::MyDTI cJob02ClimeEnemyAttackEnd::DTI("cJob02ClimeEnemyAttackEnd", &::cHumanActEnemyClimbBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom01Base::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom01Base::MyDTI cJob02Custom01Base::DTI("cJob02Custom01Base", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom01::MyDTI cJob02Custom01::DTI("cJob02Custom01", &::cHumanCustomBase::DTI, 128ul, 0u, 0u);

inline cJob02Custom01_attack01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom01_attack01::MyDTI cJob02Custom01_attack01::DTI("cJob02Custom01_attack01", &::cHumanCustomBase::DTI, 128ul, 0u, 0u);

inline cJob02Custom02Begin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom02Begin::MyDTI cJob02Custom02Begin::DTI("cJob02Custom02Begin", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom02Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom02Finish::MyDTI cJob02Custom02Finish::DTI("cJob02Custom02Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom03::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom03::MyDTI cJob02Custom03::DTI("cJob02Custom03", &::cHumanCustomDodgeBeforeBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom03_Attack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom03_Attack::MyDTI cJob02Custom03_Attack::DTI("cJob02Custom03_Attack", &::cHumanCustomDodgeAfterBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom03_AvoidAttack::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom03_AvoidAttack::MyDTI cJob02Custom03_AvoidAttack::DTI("cJob02Custom03_AvoidAttack", &::cHumanCustomDodgeAfterBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom05JumpWire::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom05JumpWire::MyDTI cJob02Custom05JumpWire::DTI("cJob02Custom05JumpWire", &::cJob02Custom05WireThrowBase::DTI, 208ul, 0u, 0u);

inline cJob02Custom05JumpWireAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom05JumpWireAir::MyDTI cJob02Custom05JumpWireAir::DTI("cJob02Custom05JumpWireAir", &::cJob02Custom05WireThrowBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom05Land::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom05Land::MyDTI cJob02Custom05Land::DTI("cJob02Custom05Land", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom06::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom06::MyDTI cJob02Custom06::DTI("cJob02Custom06", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom07::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom07::MyDTI cJob02Custom07::DTI("cJob02Custom07", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom07_Jump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom07_Jump::MyDTI cJob02Custom07_Jump::DTI("cJob02Custom07_Jump", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob02Custom07_Failed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom07_Failed::MyDTI cJob02Custom07_Failed::DTI("cJob02Custom07_Failed", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom07Air::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom07Air::MyDTI cJob02Custom07Air::DTI("cJob02Custom07Air", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom07Air_Jump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom07Air_Jump::MyDTI cJob02Custom07Air_Jump::DTI("cJob02Custom07Air_Jump", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom07Air_Failed::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom07Air_Failed::MyDTI cJob02Custom07Air_Failed::DTI("cJob02Custom07Air_Failed", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom08::MyDTI cJob02Custom08::DTI("cJob02Custom08", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom08_Ignite_Pre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom08_Ignite_Pre::MyDTI cJob02Custom08_Ignite_Pre::DTI("cJob02Custom08_Ignite_Pre", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom08_Ignite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom08_Ignite::MyDTI cJob02Custom08_Ignite::DTI("cJob02Custom08_Ignite", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom09::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom09::MyDTI cJob02Custom09::DTI("cJob02Custom09", &::cHumanCustomBase::DTI, 96ul, 0u, 0u);

inline cJob02Custom09Land::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom09Land::MyDTI cJob02Custom09Land::DTI("cJob02Custom09Land", &::cHumanCustomBase::DTI, 88ul, 0u, 0u);

inline cJob02Custom09Finish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom09Finish::MyDTI cJob02Custom09Finish::DTI("cJob02Custom09Finish", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom10Fall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom10Fall::MyDTI cJob02Custom10Fall::DTI("cJob02Custom10Fall", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom11::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom11::MyDTI cJob02Custom11::DTI("cJob02Custom11", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom11Start::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom11Start::MyDTI cJob02Custom11Start::DTI("cJob02Custom11Start", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom11End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom11End::MyDTI cJob02Custom11End::DTI("cJob02Custom11End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom12::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom12::MyDTI cJob02Custom12::DTI("cJob02Custom12", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom12End::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom12End::MyDTI cJob02Custom12End::DTI("cJob02Custom12End", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom12SuccessBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom12SuccessBase::MyDTI cJob02Custom12SuccessBase::DTI("cJob02Custom12SuccessBase", &::cHumanCustomBase::DTI, 128ul, 0u, 1u);

inline cJob02Custom12Success::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom12Success::MyDTI cJob02Custom12Success::DTI("cJob02Custom12Success", &::cJob02Custom12SuccessBase::DTI, 128ul, 0u, 0u);

inline cJob02Custom12SuccessLarge::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom12SuccessLarge::MyDTI cJob02Custom12SuccessLarge::DTI("cJob02Custom12SuccessLarge", &::cJob02Custom12SuccessBase::DTI, 144ul, 0u, 0u);

inline cJob02Custom13::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom13::MyDTI cJob02Custom13::DTI("cJob02Custom13", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom13_Air::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom13_Air::MyDTI cJob02Custom13_Air::DTI("cJob02Custom13_Air", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom13_Air2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom13_Air2::MyDTI cJob02Custom13_Air2::DTI("cJob02Custom13_Air2", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom14_Zentyu_UPUP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_Zentyu_UPUP::MyDTI cJob02Custom14_Zentyu_UPUP::DTI("cJob02Custom14_Zentyu_UPUP", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_Zentyu_UP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_Zentyu_UP::MyDTI cJob02Custom14_Zentyu_UP::DTI("cJob02Custom14_Zentyu_UP", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_Zentyu_Mid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_Zentyu_Mid::MyDTI cJob02Custom14_Zentyu_Mid::DTI("cJob02Custom14_Zentyu_Mid", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_Zentyu_Down::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_Zentyu_Down::MyDTI cJob02Custom14_Zentyu_Down::DTI("cJob02Custom14_Zentyu_Down", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_Zentyu_DownDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_Zentyu_DownDown::MyDTI cJob02Custom14_Zentyu_DownDown::DTI("cJob02Custom14_Zentyu_DownDown", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_ZentyuAir_UPUP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuAir_UPUP::MyDTI cJob02Custom14_ZentyuAir_UPUP::DTI("cJob02Custom14_ZentyuAir_UPUP", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_ZentyuAir_UP::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuAir_UP::MyDTI cJob02Custom14_ZentyuAir_UP::DTI("cJob02Custom14_ZentyuAir_UP", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_ZentyuAir_Mid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuAir_Mid::MyDTI cJob02Custom14_ZentyuAir_Mid::DTI("cJob02Custom14_ZentyuAir_Mid", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_ZentyuAir_Down::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuAir_Down::MyDTI cJob02Custom14_ZentyuAir_Down::DTI("cJob02Custom14_ZentyuAir_Down", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_ZentyuAir_DownDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuAir_DownDown::MyDTI cJob02Custom14_ZentyuAir_DownDown::DTI("cJob02Custom14_ZentyuAir_DownDown", &::cJob02Custom14_ZentyuBase::DTI, 192ul, 0u, 0u);

inline cJob02Custom14_ZentyuLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuLand::MyDTI cJob02Custom14_ZentyuLand::DTI("cJob02Custom14_ZentyuLand", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cJob02Custom14_UpperCut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_UpperCut::MyDTI cJob02Custom14_UpperCut::DTI("cJob02Custom14_UpperCut", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom14_Stop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_Stop::MyDTI cJob02Custom14_Stop::DTI("cJob02Custom14_Stop", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

inline cJob02Custom14_ZentyuLandFnish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cJob02Custom14_ZentyuLandFnish::MyDTI cJob02Custom14_ZentyuLandFnish::DTI("cJob02Custom14_ZentyuLandFnish", &::cHumanCustomBase::DTI, 80ul, 0u, 0u);

template const MtDTI& cJob02WireTemplate<cHumanCustomBase>::getDTI() const;

template const MtDTI& cJob02WireTemplate<cHumanActBase>::getDTI() const;

template <typename ParentClass>
void cJob02WireTemplate<ParentClass>::init() {
    this->ParentClass::init();
}

template void cJob02WireTemplate<cHumanActBase>::init();

template void cJob02WireTemplate<cHumanCustomBase>::init();

template <typename ParentClass>
void cJob02WireTemplate<ParentClass>::setWireJointPos(bool single, const MtVector3& throwTarget) {
    uJobEquip* pModel = this->mpHuman->getWireModel();
    if (pModel != nullptr) {
        MtVector3 pos;
        getHandJointPos(pos);
        uModel::Joint* pjnt = pModel->getJointFromNo(1);
        if (pjnt != nullptr) {
            pjnt->setWorldPos(pos);
        }
        pjnt = pModel->getJointFromNo(2);
        if (pjnt != nullptr) {
            if (!single) {
                MtMatrix newMat;
                uModel::Joint* pHand = this->mpModel->getJointFromNo(nHuman::JOINT_RIGHT_HAND);
                MtVector3 dir = pHand->getWorldMat().m[2].normalizeFast();
                MtVector3 up = pHand->getWorldMat().m[0].normalizeFast();
                nDDOMath::calcRotateVectorZYPos(newMat, dir, up, pos);
                pjnt->setWorldMat(newMat);
            } else {
                MtVector3 dir = throwTarget - pos;
                MtMatrix newMat;
                nDDOMath::calcRotateVectorZYPos(newMat, dir, MtVector3::AxisY, throwTarget);
                pjnt->setWorldMat(newMat);
            }
        }
        pModel->updateBoundaryOnry();
    }
}

template void cJob02WireTemplate<cHumanActBase>::setWireJointPos(bool, const MtVector3&);

template void cJob02WireTemplate<cHumanCustomBase>::setWireJointPos(bool, const MtVector3&);

template <typename ParentClass>
MtObject* cJob02WireTemplate<ParentClass>::MyDTI::newInstance() const {
    return new (16u) ::cJob02WireTemplate<ParentClass>;
}

template MtObject* cJob02WireTemplate<cHumanActBase>::MyDTI::newInstance() const;

template MtObject* cJob02WireTemplate<cHumanCustomBase>::MyDTI::newInstance() const;

template const MtDTI& cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::getDTI() const;

template const MtDTI& cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::getDTI() const;

template <typename ParentClass>
void cJob02WireThrowTemplate<ParentClass>::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->mWireTsumePos.x = offset.x + this->mWireTsumePos.x;
    this->mWireTsumePos.y = offset.y + this->mWireTsumePos.y;
    this->mWireTsumePos.z = offset.z + this->mWireTsumePos.z;
    this->mWireTargetPos.x = offset.x + this->mWireTargetPos.x;
    this->mWireTargetPos.y = offset.y + this->mWireTargetPos.y;
    this->mWireTargetPos.z = offset.z + this->mWireTargetPos.z;
    this->mOldColPos.x = offset.x + this->mOldColPos.x;
    this->mOldColPos.y = offset.y + this->mOldColPos.y;
    this->mOldColPos.z = offset.z + this->mOldColPos.z;
}

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::applyWorldOffset(const MtVector3&, const MtVector3&);

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::applyWorldOffset(const MtVector3&, const MtVector3&);

template <typename ParentClass>
void cJob02WireThrowTemplate<ParentClass>::callbackScrHit(u32 contact, const sCollision::TriangleInfo& info) {
    f32 reverceMin = this->mpHuman->getJobAdjustParam(38);
    mWireTargetPos = info.hit_pos;
    mWireSpeed = reverceMin;
    mIsReverse = true;
    mIsWireScrHitNow = true;
    rEffectProvider* pEpv = this->mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
    sEffectExt::EfcParam param;
    param.setPos(mWireTargetPos);
    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 0, param, this->mpHuman);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(this->mpHuman->mpMotionSe->getRequest(3), 102, this->mpHuman, mWireTargetPos);
}

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::callbackScrHit(unsigned int, const sCollision::TriangleInfo&);

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::callbackScrHit(unsigned int, const sCollision::TriangleInfo&);

template <typename ParentClass>
void cJob02WireThrowTemplate<ParentClass>::final() {
    this->::cHumanActBase::final();
    this->::cAction::mpModel->::uDDOModel::setDDOMotion(static_cast<MOT_TYPE>(1), 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    this->::cHumanActBase::mpHuman->::uDDOModel::getObjCollisionPtr()->::cpObjCollisionBase::killNode(15u, 4u);
}

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::final();

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::final();

template <typename ParentClass>
void cJob02WireThrowTemplate<ParentClass>::init() {
    this->ParentClass::init();
    mIsThrowMove = false;
    mIsReverse = false;
    mIsCatch = false;
    mIsWireScrHitNow = false;
    mWireTsumePos = MtVector3::Zero;
    mOldColPos = mWireTsumePos;
    mWireMaxLength = this->mpHuman->mpJob02->getWireLookAtLength();
    mWireSpeed = this->mpHuman->getJobAdjustParam(34);
    mWireWaitTime = 2.0f;
    mWireTargetPos = MtVector3::Zero;
    mWireLength = 0.0f;
    mWireTargetOffset = MtVector3::Zero;
    mFrontCheckTime = 0.0f;
}

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::init();

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::init();

template <typename ParentClass>
void cJob02WireThrowTemplate<ParentClass>::move() {
    this->ParentClass::move();
    mIsWireScrHitNow = false;
    if (!this->checkWireModel()) {
        this->endAction();
    }
}

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::move();

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::move();

template <typename ParentClass>
void cJob02WireThrowTemplate<ParentClass>::moveAfter() {
    this->::cAction::moveAfter();
    if (this->mIsThrowMove) {
        this->ParentClass::setWireJointPos(true, this->mWireTsumePos);
    } else {
        this->ParentClass::setWireJointPos(false, ::MtVector3::Zero);
    }
}

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::moveAfter();

template void cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::moveAfter();

template <typename ParentClass>
MtObject* cJob02WireThrowTemplate<ParentClass>::MyDTI::newInstance() const {
    return new (16u) cJob02WireThrowTemplate;
}

template MtObject* cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >::MyDTI::newInstance() const;

template MtObject* cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >::MyDTI::newInstance() const;

