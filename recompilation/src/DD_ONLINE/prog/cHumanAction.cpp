// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cHumanAction.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "cActList.h"
#include "cAction.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cHumanActId.h"
#include "cJumpParamCtrl.h"
#include "cNetBase.h"
#include "cOcdBadStatusHuman.h"
#include "cOcdBase.h"
#include "cPlDeadFlow.h"
#include "cStaminaCtrl.h"
#include "cState.h"
#include "cStateHuman.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpActionSelect.h"
#include "cpAltitudeFallCtrl.h"
#include "cpCatchCtrl.h"
#include "cpCharacterEdit.h"
#include "cpChargeCtrl.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpFsmCtrl.h"
#include "cpFsmItem.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpInvincibleCtrl.h"
#include "cpJob04.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpOmComponent.h"
#include "cpPartnerPawn.h"
#include "cpPawnThink.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "cpStateManager.h"
#include "cpVibration.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "nNpc.h"
#include "nObjCollision.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rEffectProvider.h"
#include "rItemList.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rMotionList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uNpc.h"
#include "uOmModel.h"
#include "uPawn.h"
#include "uPlayer.h"
#include "uShlAlchemyObj.h"
#include "uShlBase.h"
#include "uSoundMotionSe.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnInit(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 actTalkTurnMove(uDDOModel* pNpc, nNpc::tActTurnParam& Param); }
using u32 = unsigned int;
namespace nNpc { u32 getBankFromMotionNo(u32 motionNo); }

nKeyCommand::stKeyCommand HohukuCommand[14] = {
    {351, 350, 10, 1, 0, 1, 0, 65535, 65535, 0, 0, 0, 255, false},
    {297, 291, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {297, 292, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {297, 293, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 255, false},
    {294, 291, 13, 3, 0, 1, 0, 3, 4, 2, 51, 0, 255, false},
    {296, 291, 13, 3, 0, 1, 0, 3, 4, 2, 54, 0, 255, false},
    {295, 291, 13, 3, 0, 1, 0, 3, 4, 2, 52, 0, 255, false},
    {294, 292, 13, 3, 0, 1, 0, 3, 4, 2, 51, 0, 255, false},
    {296, 292, 13, 3, 0, 1, 0, 3, 4, 2, 54, 0, 255, false},
    {295, 292, 13, 3, 0, 1, 0, 3, 4, 2, 52, 0, 255, false},
    {294, 293, 13, 3, 0, 1, 0, 3, 4, 2, 51, 0, 255, false},
    {296, 293, 13, 3, 0, 1, 0, 3, 4, 2, 54, 0, 255, false},
    {295, 293, 13, 3, 0, 1, 0, 3, 4, 2, 52, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand ItemHoldCommand[5] = {
    {190, 4294967295, 19, 1, 0, 1, 0, 0, 65535, 1, 149, 0, 255, false},
    {190, 184, 19, 1, 0, 1, 0, 9, 65535, 1, 149, 0, 255, false},
    {186, 4294967295, 1, 1, 0, 1, 0, 1, 2, 1, 0, 0, 255, false},
    {187, 4294967295, 1, 1, 0, 2, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

const MtDTI& cHumanActAirCatchLadder::getDTI() const {
    return cHumanActAirCatchLadder::DTI;
}

__attribute__((weak)) void cHumanActAirCatchLadder::init() {
    DDON_STUB("cHumanActAirCatchLadder::init")
    /* stub */
}

void cHumanActAirCatchLadder::move() {
    mpHuman->mObjStatus |= 32;
    cHumanActBase::move();
    if (mCnt <= 5.0f) {
        mpModel->mVelocity = mMoveVec;
        mCnt += mpHuman->mDeltaTime;
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActAirCatchLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActAirCatchLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActAirCatchLadder;
}

const MtDTI& cHumanActAltitudeFall::getDTI() const {
    return cHumanActAltitudeFall::DTI;
}

void cHumanActAltitudeFall::init() {
    this->cHumanActBase::init();
    if ((mpHuman->mObjStatusOld & 8ul) != 0) {
        mIsBlow = true;
        mpHuman->mObjStatus = mpHuman->mObjStatus | 10ul;
    } else {
        mIsBlow = false;
        mpHuman->mObjStatus = mpHuman->mObjStatus | 2ul;
    }
    mpModel->setDDOMotion(MOT_BASE, 281u, true, 8u, 13.0f, 0.0f, 1.0f);
    mJumpParamCtrl.initializeG(mpHuman, 0u, 2u);
}

void cHumanActAltitudeFall::move() {
    if (mIsBlow) {
        mpHuman->mObjStatus |= 10;
    } else {
        mpHuman->mObjStatus |= 2;
    }
    cHumanActBase::move();
    isActionMotionEnd(MOT_BASE);
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

MtObject* cHumanActAltitudeFall::MyDTI::newInstance() const {
    return new (16u) cHumanActAltitudeFall;
}

const MtDTI& cHumanActAltitudeFallLand::getDTI() const {
    return cHumanActAltitudeFallLand::DTI;
}

void cHumanActAltitudeFallLand::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    float t1 = -1.0f;
    float t2 = 1.0f;
    t0->setDDOMotion(MOT_BASE, 283u, true, 1u, t1, 0.0f, t2);
    this->cAction::mRno0 = 0;
    uDDOModel* t3 = mpModel;
    float t4 = -10.0f;
    const f32 t5 = MtVector3::AxisY.x;
    const f32 t6 = MtVector3::AxisY.y;
    const f32 t7 = MtVector3::AxisY.z;
    t3->mVelocity.x = t4 * t5;
    t3->mVelocity.y = t4 * t6;
    t3->mVelocity.z = t4 * t7;
    t3->mVelocity.pad_ = 0.0f;
    t3->mAcceleration = MtVector3::Zero;
    cpActionRequest* t11 = t3->getActionRequestPtr();
    t11->mFallAction = 26;
}

void cHumanActAltitudeFallLand::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpHuman->isDead()) {
                mpHuman->setEndDieAction();
            } else {
                setEndAction(148);
            }
            endAction();
        }
    }
}

MtObject* cHumanActAltitudeFallLand::MyDTI::newInstance() const {
    return new (16u) cHumanActAltitudeFallLand;
}

const MtDTI& cHumanActAutoRunBase::getDTI() const {
    return cHumanActAutoRunBase::DTI;
}

void cHumanActAutoRunBase::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    t0->mVelocity = MtVector3::Zero;
    float t4 = -10.0f;
    const f32 t5 = MtVector3::AxisY.x;
    const f32 t6 = MtVector3::AxisY.y;
    const f32 t7 = MtVector3::AxisY.z;
    t0->mAcceleration.x = t4 * t5;
    t0->mAcceleration.y = t4 * t6;
    t0->mAcceleration.z = t4 * t7;
    t0->mAcceleration.pad_ = 0.0f;
}

void cHumanActAutoRunBase::move() {
    cHumanActBase::move();
}

__attribute__((weak)) void cHumanActAutoRunBase::checkMotion() {
    DDON_STUB("cHumanActAutoRunBase::checkMotion")
    /* stub */
}

void cHumanActAutoRunBase::checkMoveSpeed(f32& speed) {
    if (mpHuman == nullptr) {
        return;
    }
    if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
            if (!mpHuman->isSafeZone()) {
                speed = mpHuman->getComAdjustParam(27u);
            } else {
                speed = mpHuman->getComAdjustParam(26u);
            }
        } else {
            if (mpHuman->isSafeZone()) {
                speed = mpHuman->getComAdjustParam(26u);
            } else {
                speed = mpHuman->getComAdjustParam(28u);
            }
        }
    } else {
        speed = mpHuman->getComAdjustParam(26u);
    }
    if (!mpHuman->mIsCanRunOld) {
        if (mpHuman->isCanMove()) {
            speed = mpHuman->getComAdjustParam(29u);
        } else {
            speed = 0.0f;
        }
    }
    if (!mpHuman->isClosePosCheck()) {
        return;
    }
    speed = mpHuman->getComAdjustParam(82u);
}

__attribute__((weak)) void cHumanActAutoRunBase::setWaitMotion() {
    DDON_STUB("cHumanActAutoRunBase::setWaitMotion")
    /* stub */
}

MtObject* cHumanActAutoRunBase::MyDTI::newInstance() const {
    return new (16u) cHumanActAutoRunBase;
}

const MtDTI& cHumanActBaphometEXMWarp::getDTI() const {
    return cHumanActBaphometEXMWarp::DTI;
}

void cHumanActBaphometEXMWarp::preInit() {
    this->cAction::preInit();
}

void cHumanActBaphometEXMWarp::init() {
    this->cHumanActBase::init();
    mIsAir = false;
    this->cAction::mRno0 = 0;
    uDDOModel* t0 = mpModel;
    t0->mVelocity.z = 0.0f;
    t0->mVelocity.pad_ = 0.0f;
    t0->mVelocity.x = 0.0f;
    t0->mVelocity.y = 0.0f;
    t0->mAcceleration.x = MtVector3::Zero.x;
    t0->mAcceleration.y = MtVector3::Zero.y;
    t0->mAcceleration.z = MtVector3::Zero.z;
    t0->mAcceleration.pad_ = 0.0f;
    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mIsAir = true;
    } else {
        this->cAction::mRno0 = 10;
    }
    uHuman* v0_3 = mpHuman;
    mIsAlreadyNoCommand = false;
    uHuman* v1_3;
    if (v0_3->mpKeyCommand == nullptr) {
        v1_3 = v0_3;
    } else {
        if (v0_3->mpKeyCommand->mIsActiveCheckCommand) {
            if (!v0_3->mpKeyCommand->isActive()) {
                v1_3 = v0_3;
            } else {
                v0_3->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_ACT);
                v1_3 = mpHuman;
            }
        } else {
            mIsAlreadyNoCommand = true;
            v1_3 = v0_3;
        }
    }
    cpActionRequest* t1 = v1_3->getActionRequestPtr();
    t1->mFallAction = 0xFFFFFFFF;
    t1->mLandAction = 0xFFFFFFFF;
    mDrawMode = v1_3->mDrawMode;
}

__attribute__((weak)) void cHumanActBaphometEXMWarp::move() {
    DDON_STUB("cHumanActBaphometEXMWarp::move")
    /* stub */
}

void cHumanActBaphometEXMWarp::final() {
    // Approximate from the ELF
    this->cAction::final();
    uHuman* t0 = mpHuman;
    uHuman* v0_0;
    if (t0 == nullptr) {
        v0_0 = nullptr;
    } else {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman == nullptr) {
            v0_0 = nullptr;
        } else {
            mpHuman->mActionWorkFlag = false;
            v0_0 = mpHuman;
        }
    }
    v0_0->mDrawMode = mDrawMode;
    if (v0_0->mpKeyCommand != nullptr) {
        if (v0_0->mpKeyCommand->isActive()) {
            v0_0->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
        }
    }
    mpModel->setMotionSpeed(0u, 1.0f);
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->mRequestActNo != 398) {
            mpHuman->startBaphometWarp();
            return;
        }
    }
}

MtObject* cHumanActBaphometEXMWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActBaphometEXMWarp;
}

const MtDTI& cHumanActBaphometEXMWarpEnd::getDTI() const {
    return cHumanActBaphometEXMWarpEnd::DTI;
}

void cHumanActBaphometEXMWarpEnd::preInit() {
    this->cAction::preInit();
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    if (mpModel != nullptr) {
        t0->notifyDivideWarpPlayer(true, cContextInterface::getPlCharacterId(mpModel->mContextInterface.mpContextInstance));
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm != nullptr) {
            if (pHm->uDDOModel::mIsHuman) {
                pHm->callbackWarpInStage();
            }
        }
    } else {
        t0->notifyDivideWarpPlayer(true, 0u);
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm != nullptr) {
            if (pHm->uDDOModel::mIsHuman) {
                pHm->callbackWarpInStage();
            }
        }
    }
}

void cHumanActBaphometEXMWarpEnd::init() {
    this->cHumanActBase::init();
    if (!mpHuman->isMaster()) {
        mpHuman->reqBaphometWarpEffect(mpHuman->getWorldPos(), false);
    }
    mpHuman->initInstantDeath();
}

void cHumanActBaphometEXMWarpEnd::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    setEndAction(0);
    endActionNoSend();
}

void cHumanActBaphometEXMWarpEnd::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActBaphometEXMWarpEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActBaphometEXMWarpEnd;
}

const MtDTI& cHumanActBase::getDTI() const {
    return cHumanActBase::DTI;
}

void cHumanActBase::init() {
    cAction::init();
    mpHuman = static_cast<uHuman*>(mpModel);
    if (mpActMgr != nullptr) {
        const cActParam* pParam = mpActMgr->getActParam();
        if (pParam != nullptr) {
            mpParam = const_cast<cActParam*>(pParam);
        }
    }
    mpHuman->checkCancellableAction();
    cContextInterface& pCon = mpHuman->getContextInterface();
    mIsBeforeActDrawingSword = mpHuman->isActDrawingSword();
    if (mpModel->isObjStatusOld(1)) {
        mpModel->mVelocity = mpModel->mAcceleration = MtVector3::Zero;
    }
    if (mpHuman->isMaster() && mpParam != nullptr && (mpParam->getBitWork() & nHuman::ACTBIT_HUMAN_BATTLEMODE) != 0) {
        mpHuman->setDrawingSword(true);
    }
    if (pCon.isCustomWork(1)) {
        mpHuman->setIsActDrawingSword(true);
    } else {
        mpHuman->setIsActDrawingSword(false);
    }
    if (checkActParamBit(nHuman::ACTBIT_HUMAN_CLIFF_ACT)) {
        mpHuman->setIsCliffCheckAct(true);
    } else {
        mpHuman->setIsCliffCheckAct(false);
    }
    if (checkActParamBit(nHuman::ACTBIT_HUMAN_CLIFF_NO_FALL)) {
        mpHuman->setIsCliffCheckNoMove(true);
    } else {
        mpHuman->setIsCliffCheckNoMove(false);
    }
    mpHuman->setIsCanNextCustmSkillLevel(false);
    if (mpHuman->mpEquip != nullptr) {
        mpHuman->mpEquip->resetWeaponCtrl();
    }
    mpHuman->setSlipSlope(false);
    clearActionWorkFlag();
}

void cHumanActBase::move() {
    mpHuman->setIsOmTiming(false);
    cAction::move();
    bool iscanemotion = false;
    if (mpHuman->mEmotionTimer <= 0.0f) {
        if (!mpHuman->isEventBusy()) {
            u32 actno = mpHuman->getActMgrPtr()->getActionNo();
            if (actno == 3 || actno == 4 || mpHuman->isFootWork() || actno == 382 || (actno >= 242 && actno <= 372)) {
                iscanemotion = true;
            }
        }
    }
    mpHuman->setIsCanSetEmotion(iscanemotion);
}

void cHumanActBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

bool cHumanActBase::updateFinalQuatAndVelocity(f32 velocityRate, u32 type) {
    bool isUsedHose = false;
    uDDOModel* p_model = mpModel;
    if (p_model != nullptr) {
        cpActionSelect* p_act_sel = p_model->getActionSelectPtr();
        if (p_act_sel != nullptr) {
            if (type & UPDATE_QUAT_CAM_DIR) {
                uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
                if (pCamera != nullptr) {
                    f32 angle = pCamera->getAngleY();
                    p_model->setFinalAngleY(angle, -1.0f);
                }
            } else {
                p_model->setFinalAngleY(p_act_sel->getAngleY(), -1.0f);
            }
            if (type & UPDATE_VELOCITY_UPDATE) {
                f32 spd_rate;
                if (type & UPDATE_VELOCITY_NO_SPD) {
                    spd_rate = 1.0f;
                } else {
                    spd_rate = p_act_sel->getMoveSpeed();
                }
                if (type & UPDATE_VELOCITY_CAM_DIR) {
                    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
                    MtVector3 dir = moveInfo.dir;
                    p_model->mVelocity = dir * velocityRate * spd_rate;
                } else {
                    p_model->mVelocity = p_model->getFinalQuat().getDirection() * velocityRate * spd_rate;
                }
            }
        }
    }
    return isUsedHose;
}

void cHumanActBase::changeJobCommonMotion(u32& motNo) {
    bool isBattleMode = false;
    if (motNo != 0x3b) {
        cContextInterface& pCon = this->mpHuman->getContextInterface();
        isBattleMode = pCon.isCustomWork(1);
        switch (this->mpHuman->getJob()) {
            case nHuman::JOB_ID_ERROR:
            case nHuman::JOB_ID_NONE: {
                return;
            }
            default: {
                break;
            }
        }
        if (isBattleMode) {
            switch (motNo) {
                case 0xfa:
                case 0xfd:
                case 0xfe: {
                    motNo -= 0xfa;
                    break;
                }
            }
            motNo |= 0x300;
        }
    }
}

void cHumanActBase::getCustomSkillIDAndLevelFromActNo(u32 ActionNo) {
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
        nHuman::CUSTOM_SKILL_ENUM t0 = cHumanActId::getCustomSkillId(ActionNo, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
        mCustomSkillID = t0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t1 != 0) {
            if (static_cast<int>(mCustomSkillID) <= 20) {
                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) > 9) {
                    mSkillLv = nHuman::HM_SKILL_LV_NONE;
                } else {
                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                    unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t2) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(t0)) * 4)) + 2376);
                    mSkillLv = static_cast<nHuman::HM_SKILL_LV>(t3);
                    if (t3 != 0) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        } else {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, nHuman::JOB_ID_NONE);
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        }
                    }
                }
            } else {
                mSkillLv = nHuman::HM_SKILL_LV_NONE;
            }
        } else {
            mSkillLv = nHuman::HM_SKILL_LV_NONE;
        }
    } else {
        nHuman::CUSTOM_SKILL_ENUM t0 = cHumanActId::getCustomSkillId(ActionNo, nHuman::JOB_ID_NONE);
        mCustomSkillID = t0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t1 != 0) {
            if (static_cast<int>(mCustomSkillID) <= 20) {
                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)) + 255) > 9) {
                    mSkillLv = nHuman::HM_SKILL_LV_NONE;
                } else {
                    u32 t2 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t1) + 40)));
                    unsigned int t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t1 + (static_cast<unsigned long>(t2) * 80)) + (static_cast<unsigned long>(nHuman::getCustomSkillIdArrayIndex(t0)) * 4)) + 2376);
                    mSkillLv = static_cast<nHuman::HM_SKILL_LV>(t3);
                    if (t3 != 0) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)));
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        } else {
                            nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, nHuman::JOB_ID_NONE);
                            if (static_cast<int>(maxLv) < static_cast<int>(mSkillLv)) {
                                mSkillLv = maxLv;
                            }
                            if (static_cast<int>(mSkillLv) > 5) {
                                mpHuman->mCanNextCustmSkillLevel = true;
                            }
                        }
                    }
                }
            } else {
                mSkillLv = nHuman::HM_SKILL_LV_NONE;
            }
        } else {
            mSkillLv = nHuman::HM_SKILL_LV_NONE;
        }
    }
}

void cHumanActBase::getCustomSkillIDAndLevelFromActNo_PreInit(u32 ActionNo) {
    if (mpModel == nullptr || !mpModel->isHuman()) {
        return;
    }
    uHuman* pHuman = static_cast<uHuman*>(mpModel);
    mCustomSkillID = cHumanActId::getCustomSkillId(ActionNo, pHuman->getJob());
    mSkillLv = pHuman->getCustomSkillLv(mCustomSkillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCustomSkillID, pHuman->getJob());
    if (mSkillLv > maxLv) {
        mSkillLv = maxLv;
    }
}

bool cHumanActBase::isCustomSKillBuildUp() const {
    return mSkillLv > 5;
}

void cHumanActBase::actionWorkFlag_On() {
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = true;
}

void cHumanActBase::setEndActNoSendOcdBadStatus() {
    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4100u)) {
        mpModel->getActionRequestPtr()->mEndAction = 155;
    } else {
        if (mpHuman->getOcdCtrlPtr()->isOcdActive(4108u)) {
            mpModel->getActionRequestPtr()->mEndAction = 159;
        } else {
            if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4106u)) {
                if (mpHuman->getOcdCtrlPtr()->isOcdActive(4107u)) {
                    mpModel->getActionRequestPtr()->mEndAction = 164;
                } else {
                    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                        mpModel->getActionRequestPtr()->mEndAction = 388;
                    }
                }
            } else {
                mpModel->getActionRequestPtr()->mEndAction = 164;
            }
        }
    }
    endActionNoSend();
}

MtObject* cHumanActBase::MyDTI::newInstance() const {
    return new (16u) cHumanActBase;
}

const MtDTI& cHumanActBlow::getDTI() const {
    return cHumanActBlow::DTI;
}

void cHumanActBlow::preInit() {
    mpModel->setDefaultRotateFrame(0.0f);
    mpModel->mpRotateCtrl->mInterMode = cpRotateCtrl::INTER_MODE_GAME_DELTATIME;
}

__attribute__((weak)) void cHumanActBlow::init() {
    DDON_STUB("cHumanActBlow::init")
    /* stub */
}

void cHumanActBlow::move() {
    cHumanActBase::move();
    if (!mIsLandType) {
        mpModel->mObjStatus |= 14;
    } else {
        mpModel->mObjStatus |= 13;
    }
    bool is_sleep = mpHuman->getOcdCtrlPtr()->isOcdActive(4099);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mIsLandType) {
                endAction();
            } else {
                mRno0++;
                mpModel->setDDOMotion(MOT_BASE, mBlowLoopMotNo, true, 0, -1.0f, 0.0f, 1.0f);
            }
        }
    }
}

__attribute__((weak)) void cHumanActBlow::final() {
    DDON_STUB("cHumanActBlow::final")
    /* stub */
}

MtObject* cHumanActBlow::MyDTI::newInstance() const {
    return new (16u) cHumanActBlow;
}

const MtDTI& cHumanActBlowLanding::getDTI() const {
    return cHumanActBlowLanding::DTI;
}

__attribute__((weak)) void cHumanActBlowLanding::init() {
    DDON_STUB("cHumanActBlowLanding::init")
    /* stub */
}

void cHumanActBlowLanding::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x205;
    bool is_sleep = mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SLEEP);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    if (mpHuman->isDead()) {
        mpHuman->setEndDieAction();
    }
    if (isActionMotionEnd(MOT_BASE)) {
        if (mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_FAINT) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_SPREAD) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_ELECTRIC) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_STONE) ||
            mpHuman->getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_GOLD)) {
            if (!mpHuman->isDead()) {
                mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_WAKEUP);
            }
        }
        endAction();
    }
}

void cHumanActBlowLanding::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActBlowLanding::MyDTI::newInstance() const {
    return new (16u) cHumanActBlowLanding;
}

const MtDTI& cHumanActBowAttackBase::getDTI() const {
    return cHumanActBowAttackBase::DTI;
}

MtObject* cHumanActBowAttackBase::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackBase;
}

const MtDTI& cHumanActBowAttackEnd::getDTI() const {
    return cHumanActBowAttackEnd::DTI;
}

void cHumanActBowAttackEnd::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 127u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActBowAttackEnd::move() {
    cHumanActBase::move();
    endAction();
}

MtObject* cHumanActBowAttackEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackEnd;
}

const MtDTI& cHumanActBowAttackMove::getDTI() const {
    return cHumanActBowAttackMove::DTI;
}

void cHumanActBowAttackMove::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 11u, true, 0u, -1.0f, 0.0f, 1.0f);
}

__attribute__((weak)) void cHumanActBowAttackMove::move() {
    DDON_STUB("cHumanActBowAttackMove::move")
    /* stub */
}

MtObject* cHumanActBowAttackMove::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackMove;
}

const MtDTI& cHumanActBowAttackWait::getDTI() const {
    return cHumanActBowAttackWait::DTI;
}

void cHumanActBowAttackWait::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 0u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->setDDOMotion(MOT_BLEND1, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActBowAttackWait::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    if (mRno == 0 && isActionMotionEnd(MOT_BASE)) {
        mRno++;
    }
    uDDOModel* p_model = mpModel;
    if (p_model != nullptr) {
        cpActionSelect* p_act_sel = p_model->getActionSelectPtr();
        if (p_act_sel != nullptr) {
            p_model->setFinalAngleY(p_act_sel->getAngleY(), -1.0f);
        }
    }
}

MtObject* cHumanActBowAttackWait::MyDTI::newInstance() const {
    return new (16u) cHumanActBowAttackWait;
}

const MtDTI& cHumanActCallWaitting::getDTI() const {
    return cHumanActCallWaitting::DTI;
}

void cHumanActCallWaitting::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1754u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->backupCommandTblList();
    uHuman* t0 = mpHuman;
    if (t0->mpKeyCommand != nullptr) {
        t0->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        uHuman* t1 = mpHuman;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
        }
        t1->addInvType(nObjCollision::INV_TYPE_CALL_WAITTING);
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                mpHuman->mpJob04->killAllCircle();
            }
        }
        sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(mpHuman));
    } else {
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
        }
        t0->addInvType(nObjCollision::INV_TYPE_CALL_WAITTING);
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 4) {
                mpHuman->mpJob04->killAllCircle();
            }
        }
        sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(mpHuman));
    }
}

void cHumanActCallWaitting::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->addInvType(nObjCollision::INV_TYPE_CALL_WAITTING);
    switch (mRno) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            u32 setMot = nHuman::MOT_EMOTION_CALL_WAIT_LOOP;
            mpHuman->setDDOMotion(setMot, true, 0, -1.0f, 0.0f, 1.0f);
            mRno++;
        }
        break;
    }
}

void cHumanActCallWaitting::final() {
    cHumanActBase::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cHumanActCallWaitting::MyDTI::newInstance() const {
    return new (16u) cHumanActCallWaitting;
}

const MtDTI& cHumanActCallWaittingEnd::getDTI() const {
    return cHumanActCallWaittingEnd::DTI;
}

void cHumanActCallWaittingEnd::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1720u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActCallWaittingEnd::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActCallWaittingEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActCallWaittingEnd;
}

const MtDTI& cHumanActCatapult::getDTI() const {
    return cHumanActCatapult::DTI;
}

void cHumanActCatapult::init() {
    this->cHumanActBase::init();
    mpHuman->mTouchType = nDDOModel::TOUCH_CATAPULT;
    if (mpHuman->getObjCollisionPtr() != nullptr) {
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(15u, 7, false, 0xFFFFFFFFu);
    }
    mBaseMotNo = 54;
    mpHuman->setDDOMotion(MOT_BASE, 54u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActCatapult::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    u32 nowMotNo = mpHuman->getMotionNo(MOT_BASE);
    if (mBaseMotNo != nowMotNo) {
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(mBaseMotNo, true, 0, -1.0f, 21.0f, 1.0f);
        }
    }
    if (mpHuman->isTrodden()) {
        mpHuman->mpRotateCtrl->setFinalAngleY(mpHuman->getTroddenAngleY(), -1.0f);
        mpHuman->setDDOMotion(nHuman::MOT_CATAPULT_WAIT_REACTION, true, 0, -1.0f, 0.0f, 1.0f);
        mpHuman->setTrodden(false);
    }
}

void cHumanActCatapult::final() {
    cHumanActBase::final();
    if (mpHuman->getObjCollisionPtr() != nullptr) {
        mpHuman->getObjCollisionPtr()->killNode(15, nHuman::COL_PROG_CATAPULT_CHECKED);
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_CATAPULT);
}

MtObject* cHumanActCatapult::MyDTI::newInstance() const {
    return new (16u) cHumanActCatapult;
}

const MtDTI& cHumanActCatapultJump::getDTI() const {
    return cHumanActCatapultJump::DTI;
}

__attribute__((weak)) void cHumanActCatapultJump::init() {
    DDON_STUB("cHumanActCatapultJump::init")
    /* stub */
}

__attribute__((weak)) void cHumanActCatapultJump::move() {
    DDON_STUB("cHumanActCatapultJump::move")
    /* stub */
}

void cHumanActCatapultJump::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
    if (!mIsCollActive) {
        return;
    }
    mpHuman->getObjCollisionPtr()->killNode(15u, 8u);
}

MtObject* cHumanActCatapultJump::MyDTI::newInstance() const {
    return new (16u) cHumanActCatapultJump;
}

const MtDTI& cHumanActCatchBase::getDTI() const {
    return cHumanActCatchBase::DTI;
}

void cHumanActCatchBase::init() {
    this->cHumanActBase::init();
    setFallAction(25u);
}

void cHumanActCatchBase::move() {
    cHumanActBase::move();
}

void cHumanActCatchBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCatchBase::MyDTI::newInstance() const {
    return new (16u) cHumanActCatchBase;
}

const MtDTI& cHumanActCatchLadder::getDTI() const {
    return cHumanActCatchLadder::DTI;
}

__attribute__((weak)) void cHumanActCatchLadder::init() {
    DDON_STUB("cHumanActCatchLadder::init")
    /* stub */
}

__attribute__((weak)) void cHumanActCatchLadder::move() {
    DDON_STUB("cHumanActCatchLadder::move")
    /* stub */
}

void cHumanActCatchLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCatchLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActCatchLadder;
}

const MtDTI& cHumanActCaughtBase::getDTI() const {
    return cHumanActCaughtBase::DTI;
}

void cHumanActCaughtBase::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    t0->mVelocity = MtVector3::Zero;
    t0->mAcceleration = MtVector3::Zero;
}

void cHumanActCaughtBase::move() {
    cHumanActBase::move();
}

void cHumanActCaughtBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCaughtBase::MyDTI::newInstance() const {
    return new (16u) cHumanActCaughtBase;
}

const MtDTI& cHumanActChangeBattleMode::getDTI() const {
    return cHumanActChangeBattleMode::DTI;
}

__attribute__((weak)) void cHumanActChangeBattleMode::init() {
    DDON_STUB("cHumanActChangeBattleMode::init")
    /* stub */
}

__attribute__((weak)) void cHumanActChangeBattleMode::move() {
    DDON_STUB("cHumanActChangeBattleMode::move")
    /* stub */
}

void cHumanActChangeBattleMode::final() {
    cHumanActBase::final();
    mpHuman->cancelBlendMotion();
    mpHuman->setLimitedActInfo(nHuman::ACT_WALK, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_RUN, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD, false);
}

MtObject* cHumanActChangeBattleMode::MyDTI::newInstance() const {
    return new (16u) cHumanActChangeBattleMode;
}

const MtDTI& cHumanActChangeBattleModeAir::getDTI() const {
    return cHumanActChangeBattleModeAir::DTI;
}

void cHumanActChangeBattleModeAir::init() {
    cHumanActBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    const cActParam* pActParam = mpHuman->getActMgrPtr()->getActParam();
    if (pActParam == nullptr) {
        return;
    }
    mBlendEndHokan = 30.0f;
    u32 motNo = mpHuman->getMotionNo(0);
    f32 startframe = mpHuman->getMotionFrame(0);
    bool isSwitchBattleMode = true;
    switch (motNo) {
    case 604:
    case 605:
    case 714:
    case 818:
    case 819:
    case 820:
    case 821:
    case 822:
    case 823:
    case 824:
    case 825:
    case 826:
        isSwitchBattleMode = false;
        break;
    case 788:
        motNo = 11;
        startframe = 15.0f;
        break;
    }
    if (isSwitchBattleMode) {
        if (pActParam->getParam0() == 0) {
            motNo &= ~0x300;
        } else {
            motNo |= 0x300;
        }
    }
    mpModel->setDDOMotion(motNo, false, 1, -1.0f, startframe, 1.0f);
    mpHuman->setBlendMotion(mMotNoTbl[pActParam->getParam0()], false, 0, 5.0f, 0.0f, 1.0f, mBlendEndHokan);
    if (mpHuman->isMaster()) {
        if (pActParam->getParam0() == 0) {
            mpHuman->setDrawingSword(false);
        } else {
            mpHuman->setDrawingSword(true);
        }
    }
    if (pActParam->getParam0() == 0) {
        mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD_AIR, true);
    } else {
        mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD_AIR, true);
    }
    mTransLimitFrame = nHumanActUtility::getSequenceCountFrame(*mpHuman, 1, 16, static_cast<MOT_TYPE>(1), 1);
    mPhase = 0;
}

void cHumanActChangeBattleModeAir::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 2;
    mpHuman->onLandActJudge();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mPhase == 0) {
        f32 nowFrame = mpModel->getMotionFrame(1);
        if (nowFrame >= mTransLimitFrame) {
            mpHuman->setLimitedActInfo(34, false);
            mpHuman->setLimitedActInfo(35, false);
            mPhase++;
        }
    }
}

void cHumanActChangeBattleModeAir::final() {
    cHumanActBase::final();
    mpHuman->cancelBlendMotion();
    mpHuman->setLimitedActInfo(nHuman::ACT_PAY_SWORD_AIR, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_DRAWN_SWORD_AIR, false);
}

MtObject* cHumanActChangeBattleModeAir::MyDTI::newInstance() const {
    return new (16u) cHumanActChangeBattleModeAir;
}

const MtDTI& cHumanActClimbLadder::getDTI() const {
    return cHumanActClimbLadder::DTI;
}

__attribute__((weak)) void cHumanActClimbLadder::init() {
    DDON_STUB("cHumanActClimbLadder::init")
    /* stub */
}

__attribute__((weak)) void cHumanActClimbLadder::move() {
    DDON_STUB("cHumanActClimbLadder::move")
    /* stub */
}

void cHumanActClimbLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActClimbLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActClimbLadder;
}

const MtDTI& cHumanActClutched::getDTI() const {
    return cHumanActClutched::DTI;
}

void cHumanActClutched::init() {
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
    mpModel->setDDOMotion(MOT_BASE, 256u, false, 1u, -1.0f, 0.0f, 1.0f);
}

void cHumanActClutched::move() {
    cHumanActBase::move();
}

MtObject* cHumanActClutched::MyDTI::newInstance() const {
    return new (16u) cHumanActClutched;
}

const MtDTI& cHumanActCommonLand::getDTI() const {
    return cHumanActCommonLand::DTI;
}

void cHumanActCommonLand::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNoOld() == 25) {
            mIsCanDash = mpHuman->isCanDash();
        } else {
            mIsCanDash = false;
        }
    }
    mpHuman->mIsAgainDash = false;
}

__attribute__((weak)) void cHumanActCommonLand::move() {
    DDON_STUB("cHumanActCommonLand::move")
    /* stub */
}

void cHumanActCommonLand::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActCommonLand::MyDTI::newInstance() const {
    return new (16u) cHumanActCommonLand;
}

const MtDTI& cHumanActCustomSkillChange::getDTI() const {
    return cHumanActCustomSkillChange::DTI;
}

void cHumanActCustomSkillChange::preInit() {
    this->cAction::preInit();
}

void cHumanActCustomSkillChange::init() {
    this->cHumanActBase::init();
    mRecoverCommandTbl = true;
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(0, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mRecoverCommandTbl = false;
        this->cAction::mRno0 = 0;
    } else {
        this->cAction::mRno0 = 1;
    }
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
}

__attribute__((weak)) void cHumanActCustomSkillChange::move() {
    DDON_STUB("cHumanActCustomSkillChange::move")
    /* stub */
}

void cHumanActCustomSkillChange::final() {
    cHumanActBase::final();
    if (!mRecoverCommandTbl) {
        mpHuman->recoverCommandTblList();
    }
}

MtObject* cHumanActCustomSkillChange::MyDTI::newInstance() const {
    return new (16u) cHumanActCustomSkillChange;
}

const MtDTI& cHumanActDash::getDTI() const {
    return cHumanActDash::DTI;
}

__attribute__((weak)) void cHumanActDash::init() {
    DDON_STUB("cHumanActDash::init")
    /* stub */
}

__attribute__((weak)) void cHumanActDash::move() {
    DDON_STUB("cHumanActDash::move")
    /* stub */
}

__attribute__((weak)) void cHumanActDash::final() {
    DDON_STUB("cHumanActDash::final")
    /* stub */
}

MtObject* cHumanActDash::MyDTI::newInstance() const {
    return new (16u) cHumanActDash;
}

const MtDTI& cHumanActDashJump::getDTI() const {
    return cHumanActDashJump::DTI;
}

void cHumanActDashJump::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActionRequestPtr() != nullptr) {
        mpHuman->getActionRequestPtr()->mLandAction = mpParam->getUParam2();
    }
    if (mpHuman->getActMgrPtr() != nullptr) {
        if (mpHuman->getActMgrPtr()->getActionNo() == 19) {
            this->cAction::mRno0 = 2;
        }
    }
    mIsCanDash = true;
    mNeutralCount = 0;
    mpHuman->mStaminaCtrl.setJumpSTRecoverSlow();
    mpHuman->setPawnEscapeInvincible();
}

__attribute__((weak)) void cHumanActDashJump::move() {
    DDON_STUB("cHumanActDashJump::move")
    /* stub */
}

void cHumanActDashJump::final() {
    if (mNeutralCount <= 4) {
        mIsCanDash = true;
        this->cAction::final();
        uHuman* t0 = mpHuman;
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        mpHuman->mActionWorkFlag = false;
    } else {
        this->cAction::final();
        uHuman* t0 = mpHuman;
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        mpHuman->mActionWorkFlag = false;
    }
    mpHuman->mIsCanDash = mIsCanDash;
}

MtObject* cHumanActDashJump::MyDTI::newInstance() const {
    return new (16u) cHumanActDashJump;
}

const MtDTI& cHumanActDashLand::getDTI() const {
    return cHumanActDashLand::DTI;
}

__attribute__((weak)) void cHumanActDashLand::init() {
    DDON_STUB("cHumanActDashLand::init")
    /* stub */
}

__attribute__((weak)) void cHumanActDashLand::move() {
    DDON_STUB("cHumanActDashLand::move")
    /* stub */
}

void cHumanActDashLand::final() {
    cHumanActBase::final();
    mpHuman->setLimitedActInfo(nHuman::ACT_WALK, false);
    mpHuman->setLimitedActInfo(nHuman::ACT_RUN, false);
}

MtObject* cHumanActDashLand::MyDTI::newInstance() const {
    return new (16u) cHumanActDashLand;
}

const MtDTI& cHumanActDashStop::getDTI() const {
    return cHumanActDashStop::DTI;
}

void cHumanActDashStop::init() {
    cHumanActBase::init();
    mRno0 = 0;
    mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mpModel->setDDOMotion(nHuman::MOT_DASH_STOP, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->getForwardLeg()) {
        mdir = true;
        mpHuman->setMotion(nHuman::MOT_DASH_STOP, 10.0f, 0.0f, 1.0f, 0);
    } else {
        mdir = false;
        mpHuman->setMotion(nHuman::MOT_DASH_STOP_LEFT, 10.0f, 0.0f, 1.0f, 0);
    }
    mNeedRad = mpHuman->getComAdjustParam(76) * 3.14159274f / 180.0f;
    mIsCanDash = true;
    mpHuman->setIsAgainDash(true);
}

__attribute__((weak)) void cHumanActDashStop::move() {
    DDON_STUB("cHumanActDashStop::move")
    /* stub */
}

void cHumanActDashStop::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDashStop::MyDTI::newInstance() const {
    return new (16u) cHumanActDashStop;
}

const MtDTI& cHumanActDashTurn::getDTI() const {
    return cHumanActDashTurn::DTI;
}

void cHumanActDashTurn::preInit() {
}

__attribute__((weak)) void cHumanActDashTurn::init() {
    DDON_STUB("cHumanActDashTurn::init")
    /* stub */
}

__attribute__((weak)) void cHumanActDashTurn::move() {
    DDON_STUB("cHumanActDashTurn::move")
    /* stub */
}

void cHumanActDashTurn::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDashTurn::MyDTI::newInstance() const {
    return new (16u) cHumanActDashTurn;
}

const MtDTI& cHumanActDead::getDTI() const {
    return cHumanActDead::DTI;
}

__attribute__((weak)) void cHumanActDead::init() {
    DDON_STUB("cHumanActDead::init")
    /* stub */
}

__attribute__((weak)) void cHumanActDead::move() {
    DDON_STUB("cHumanActDead::move")
    /* stub */
}

void cHumanActDead::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mDrawMode = mDrawMode;
}

MtObject* cHumanActDead::MyDTI::newInstance() const {
    return new (16u) cHumanActDead;
}

const MtDTI& cHumanActDeathWarp::getDTI() const {
    return cHumanActDeathWarp::DTI;
}

void cHumanActDeathWarp::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    nowSpeed.x = MtVector3::Zero.x;
    nowSpeed.y = MtVector3::Zero.y;
    nowSpeed.z = MtVector3::Zero.z;
    nowSpeed.pad_ = 0.0f;
    mMode = mpHuman->mDrawMode;
    mpHuman->mDrawMode = 0;
    frameCount = 0;
    if (mpHuman->isMaster()) {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 4u, -1.0f, 0.0f, 0.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getParam0(), true, 4u, -1.0f, 0.0f, 1.0f);
        mpHuman->mPos.x = 0.0f + mpHuman->mPos.x;
        mpHuman->mPos.y = mpHuman->mPos.y + 105.0f;
        mpHuman->mPos.z = 0.0f + mpHuman->mPos.z;
        mpHuman->mPos.pad_ = 0.0f;
        const f32 t0 = MtVector3::AxisY.y;
        const f32 t1 = MtVector3::AxisY.z;
        nowSpeed.x = -0.1f * MtVector3::AxisY.x;
        nowSpeed.y = -0.1f * t0;
        nowSpeed.z = -0.1f * t1;
        nowSpeed.pad_ = 0.0f;
        maxSpeed = -1.0f;
        addSpeed = 0.016f;
        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    }
    uHuman* v0_3 = mpHuman;
    cpActionRequest* t2 = v0_3->getActionRequestPtr();
    t2->mLandAction = 0xFFFFFFFF;
    t2->mFallAction = 0xFFFFFFFF;
    if (v0_3->isMaster()) {
        if (v0_3->uDDOModel::mIsPlayer) {
            if (mpHuman->getOcdCtrlPtr()->isOcdActive(12294u)) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 80u, static_cast<MtObject*>(mpModel));
            }
        }
    }
    if (mpHuman->isMaster()) {
        if (cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(1))) {
            mpHuman->setDrawingSword(false);
            return;
        }
    }
}

__attribute__((weak)) void cHumanActDeathWarp::move() {
    DDON_STUB("cHumanActDeathWarp::move")
    /* stub */
}

void cHumanActDeathWarp::final() {
    cHumanActBase::final();
    mpHuman->setDrawMode(mMode);
    mpHuman->startChangeTrp(1.0f, 15.0f);
}

MtObject* cHumanActDeathWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActDeathWarp;
}

const MtDTI& cHumanActDisconnectRecover::getDTI() const {
    return cHumanActDisconnectRecover::DTI;
}

void cHumanActDisconnectRecover::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 1649u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (mpHuman->isMaster()) {
        mpHuman->setDrawingSword(false);
        if (mpHuman->getCatchCtrlPtr() != nullptr) {
            mpHuman->getCatchCtrlPtr()->forceCancel();
            mpHuman->getCatchCtrlPtr()->disconnectEscape();
        }
    }
    mpHuman->mIsTouchTypeNone = true;
}

void cHumanActDisconnectRecover::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActDisconnectRecover::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsTouchTypeNone = false;
}

MtObject* cHumanActDisconnectRecover::MyDTI::newInstance() const {
    return new (16u) cHumanActDisconnectRecover;
}

const MtDTI& cHumanActDisconnectWait::getDTI() const {
    return cHumanActDisconnectWait::DTI;
}

__attribute__((weak)) void cHumanActDisconnectWait::init() {
    DDON_STUB("cHumanActDisconnectWait::init")
    /* stub */
}

void cHumanActDisconnectWait::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->getActionRequestPtr()->setFallAction(0xffffffff);
}

void cHumanActDisconnectWait::final() {
    cHumanActBase::final();
    mpHuman->setIsObjPushOff(false);
    mpHuman->setIsTouchTypeNone(false);
    mpHuman->checkOcdTouchTypeFromRecoverDC();
}

void cHumanActDisconnectWait::moveAfter() {
    this->cAction::moveAfter();
    if (!mIsOnce) {
        mIsOnce = true;
        mpHuman->requestVanishEffect(false);
    }
}

MtObject* cHumanActDisconnectWait::MyDTI::newInstance() const {
    return new (16u) cHumanActDisconnectWait;
}

const MtDTI& cHumanActDown::getDTI() const {
    return cHumanActDown::DTI;
}

void cHumanActDown::init() {
    this->cHumanActBase::init();
    mTimer = 0.0f;
    mDownTimer = 30.0f;
    mpModel->setDDOMotion(MOT_BASE, 286u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mEndAction = 149;
    mpHuman->getActionRequestPtr()->mFallAction = 26;
    if (mpHuman->isDead()) {
        mpHuman->setEndDieAction();
    }
    mDrawMode = mpHuman->mDrawMode;
    if (mpActMgr->getActionNo() == 179) {
        mpHuman->requestVanishEffect(false);
        mpHuman->mDrawMode = 0;
        if (mpHuman->isMaster()) {
            mpHuman->mIsFixSafePos = true;
        }
    }
    if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4099u)) {
        return;
    }
    mpActMgr->mPrio = nAction::PRIO_DMG_BAD_STATE;
}

void cHumanActDown::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 517;
    bool is_sleep = mpHuman->getOcdCtrlPtr()->isOcdActive(4099);
    if (is_sleep) {
        mpModel->mObjStatus |= 0x10000000;
    }
    if (mRno0 == 0) {
        if (mpActMgr->getActionNo() == 179) {
            if (mTimer >= uHuman::mWarpDrawStartFrame) {
                mRno0 = 1;
                mpHuman->setDrawMode(mDrawMode);
                mpHuman->requestOutline(11);
            }
            mTimer += mpHuman->mDeltaTime;
        }
    }
    if (mpHuman->isMaster()) {
        if (!is_sleep) {
            mDownTimer -= mpModel->mDeltaTime;
        }
        if (mDownTimer <= 0.0f) {
            endAction();
        }
    }
}

void cHumanActDown::final() {
    cHumanActBase::final();
    mpHuman->setDrawMode(mDrawMode);
    if (mpHuman->isMaster()) {
        mpHuman->offFixSafePos();
    }
}

MtObject* cHumanActDown::MyDTI::newInstance() const {
    return new (16u) cHumanActDown;
}

const MtDTI& cHumanActDownDamage::getDTI() const {
    return cHumanActDownDamage::DTI;
}

void cHumanActDownDamage::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 274u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mFallAction = 26;
    cpOcdCtrl* pOcdCtrl = mpHuman->getOcdCtrlPtr();
    if (pOcdCtrl != nullptr) {
        if (!pOcdCtrl->isOcdActive(4100u)) {
            if (!pOcdCtrl->isOcdActive(4108u)) {
                if (!pOcdCtrl->isOcdActive(4106u)) {
                    if (pOcdCtrl->isOcdActive(4107u)) {
                        setEndAction(149u);
                    } else {
                        setEndAction(148u);
                    }
                } else {
                    setEndAction(149u);
                }
            } else {
                setEndAction(149u);
            }
        } else {
            setEndAction(149u);
        }
    } else {
        setEndAction(148u);
    }
}

void cHumanActDownDamage::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 517;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActDownDamage::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActDownDamage::MyDTI::newInstance() const {
    return new (16u) cHumanActDownDamage;
}

const MtDTI& cHumanActEarthQuake::getDTI() const {
    return cHumanActEarthQuake::DTI;
}

void cHumanActEarthQuake::init() {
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
    mpModel->setDDOMotion(MOT_BASE, 280u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActEarthQuake::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 0x200000005;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActEarthQuake::MyDTI::newInstance() const {
    return new (16u) cHumanActEarthQuake;
}

const MtDTI& cHumanActElectric::getDTI() const {
    return cHumanActElectric::DTI;
}

void cHumanActElectric::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 320u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActElectric::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
    if (isActionMotionEnd(MOT_BASE)) {
        mpModel->getActionRequestPtr()->mEndAction = 149;
        endAction();
    }
}

void cHumanActElectric::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActElectric::MyDTI::newInstance() const {
    return new (16u) cHumanActElectric;
}

const MtDTI& cHumanActElectricRecovery::getDTI() const {
    return cHumanActElectricRecovery::DTI;
}

void cHumanActElectricRecovery::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 259u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActElectricRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActElectricRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActElectricRecovery;
}

const MtDTI& cHumanActEmotion::getDTI() const {
    return cHumanActEmotion::DTI;
}

void cHumanActEmotion::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpHuman->backupCommandTblList();
    if (mpHuman->isBattleModel()) {
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        this->cAction::mRno0 = 1;
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 10.0f, 0.0f, 1.0f);
        setEmotionFingerMot();
    }
    if (mpHuman->uDDOModel::mIsPawn) {
        mpHuman->mpMotionSe->mMotionSe.mFilterSeq = mpHuman->mpMotionSe->mMotionSe.mFilterSeq | 0x30000000u;
    }
    mpHuman->mEmotionTimer = 30.0f;
}

void cHumanActEmotion::move() {
    // Approximate from the ELF
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (this->cAction::mRno0 == 1) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            unsigned int t0 = mpHuman->mMotion[0].mSequence[1];
            if (!isActionMotionEnd(MOT_BASE)) {
                if ((mpHuman->mMotion[0].mSequence[1] & 0x20000u) != 0) {
                    mpHuman->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, 10.0f, 0.0f, 1.0f);
                    setEmotionFingerMot();
                    if (mpHuman->isMaster()) {
                        mpHuman->setDrawingSword(false);
                        mpHuman->recoverCommandTblList();
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), true, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
                if (mpHuman->isMaster()) {
                    mpHuman->setDrawingSword(false);
                    mpHuman->recoverCommandTblList();
                }
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cHumanActEmotion::final() {
    if (mpHuman->isPawn()) {
        mpHuman->mpMotionSe->clearSeqFilter();
    }
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotion::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotion;
}

const MtDTI& cHumanActEmotionBase::getDTI() const {
    return cHumanActEmotionBase::DTI;
}

void cHumanActEmotionBase::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
}

void cHumanActEmotionBase::move() {
    cHumanActBase::move();
    if (mpHuman->isMaster()) {
        if (mIntervalTime < 0.0f) {
            mIntervalTime = 60.0f;
            if (mpHuman->getCtrl() != nullptr) {
                mpHuman->getCtrl()->setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION);
            }
        } else {
            mIntervalTime -= mpHuman->getDeltaTime();
        }
        u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
        switch (actNo) {
        case nHuman::ACT_EMOTION_DOGEZA:
        case nHuman::ACT_EMOTION_DOGEZA_LOOP:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_BEGIN:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_WAIT_FAIL:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_S:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_M:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_JUMP_L:
        case nHuman::ACT_EMOTION_RABBIT_JUMP_END:
        case nHuman::ACT_HOHUKU_START:
        case nHuman::ACT_HOHUKU_LOOP:
        case nHuman::ACT_HOHUKU_END:
            mpHuman->setIsPhotoModeDisable(true);
            break;
        }
    }
}

void cHumanActEmotionBase::final() {
    cHumanActBase::final();
    mpHuman->setFingerMotion();
}

void cHumanActEmotionBase::setEmotionFingerMot() {
    u32 emoNo = mpParam->getMotNo0();
    if (getDTI() == cHumanActEmotionLoopEnd::DTI || getDTI() == cHumanActEmotionLoopEndNoIK::DTI) {
        const cActParam* pAct = mpHuman->getActMgrPtr()->getActParam(mpHuman->getActMgrPtr()->getActionNoOld());
        if (pAct != nullptr) {
            emoNo = pAct->getUParam0() + 1;
        }
    }
    u32 fingerMotNo = emoNo & ~0xE00u;
    fingerMotNo |= 0xC00u;
    mpHuman->setDDOMotion(MOT_BLEND3, fingerMotNo, false, 0, -1.0f, 0.0f, 1.0f);
}

MtObject* cHumanActEmotionBase::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionBase;
}

const MtDTI& cHumanActEmotionLoop::getDTI() const {
    return cHumanActEmotionLoop::DTI;
}

void cHumanActEmotionLoop::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    if (mpParam->getMotNo0() == 1610) {
        if (mpHuman->mSex != 0) {
            mpModel->setDDOMotion(MOT_BASE, 1613u, false, 0u, 10.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1610u, false, 0u, 10.0f, 0.0f, 1.0f);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 0u, 10.0f, 0.0f, 1.0f);
    }
    setEmotionFingerMot();
}

void cHumanActEmotionLoop::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (mpActMgr->getActionNo() != 287) {
        return;
    }
    if (mpHuman->mSex == 0) {
        return;
    }
    mpHuman->calcSetSitEmoHandPos();
}

void cHumanActEmotionLoop::final() {
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoop;
}

const MtDTI& cHumanActEmotionLoopBegin::getDTI() const {
    return cHumanActEmotionLoopBegin::DTI;
}

void cHumanActEmotionLoopBegin::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    u32 motNo = mpParam->getMotNo0();
    if (motNo == 1609) {
        if (mpHuman->mSex != 0) {
            mpHuman->backupCommandTblList();
            if (mpHuman->isBattleModel()) {
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 0;
            } else {
                this->cAction::mRno0 = 1;
                mpModel->setDDOMotion(MOT_BASE, 1612u, false, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
            }
        } else {
            mpHuman->backupCommandTblList();
            if (mpHuman->isBattleModel()) {
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 0;
            } else {
                this->cAction::mRno0 = 1;
                mpModel->setDDOMotion(MOT_BASE, 1609u, false, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
            }
        }
    } else {
        mpHuman->backupCommandTblList();
        if (mpHuman->isBattleModel()) {
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
            this->cAction::mRno0 = 0;
        } else {
            this->cAction::mRno0 = 1;
            mpModel->setDDOMotion(MOT_BASE, motNo, false, 0u, 10.0f, 0.0f, 1.0f);
            setEmotionFingerMot();
        }
    }
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mEmotionTimer = 30.0f;
}

void cHumanActEmotionLoopBegin::move() {
    // Approximate from the ELF
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (this->cAction::mRno0 == 1) {
        if (mpActMgr->getActionNo() == 286) {
            if (mpHuman->mSex != 0) {
                mpHuman->calcSetSitEmoHandPos();
            }
        }
        if (isActionMotionEnd(MOT_BASE)) {
            cpActionRequest* t0 = mpHuman->getActionRequestPtr();
            t0->mEndAction = mpHuman->getActMgrPtr()->getActionNo() + 1u;
            endAction();
        }
    } else {
        if (this->cAction::mRno0 == 0) {
            unsigned int t1 = mpHuman->mMotion[0].mSequence[1];
            if (!isActionMotionEnd(MOT_BASE)) {
                if ((mpHuman->mMotion[0].mSequence[1] & 0x20000u) != 0) {
                    u32 motNo = mpParam->getMotNo0();
                    if (motNo == 1609) {
                        if (mpHuman->mSex != 0) {
                            mpHuman->setDDOMotion(MOT_BASE, 1612u, false, 0u, 10.0f, 0.0f, 1.0f);
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 1609u, false, 0u, 10.0f, 0.0f, 1.0f);
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, motNo, false, 0u, 10.0f, 0.0f, 1.0f);
                    }
                    setEmotionFingerMot();
                    if (mpHuman->isMaster()) {
                        mpHuman->setDrawingSword(false);
                        mpHuman->recoverCommandTblList();
                        mpHuman->backupCommandTblList();
                        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            } else {
                u32 motNo = mpParam->getMotNo0();
                if (motNo == 1609) {
                    if (mpHuman->mSex != 0) {
                        mpHuman->setDDOMotion(MOT_BASE, 1612u, false, 0u, 10.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 1609u, false, 0u, 10.0f, 0.0f, 1.0f);
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, motNo, false, 0u, 10.0f, 0.0f, 1.0f);
                }
                setEmotionFingerMot();
                if (mpHuman->isMaster()) {
                    mpHuman->setDrawingSword(false);
                    mpHuman->recoverCommandTblList();
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                }
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cHumanActEmotionLoopBegin::final() {
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionLoopBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopBegin;
}

const MtDTI& cHumanActEmotionLoopEnd::getDTI() const {
    return cHumanActEmotionLoopEnd::DTI;
}

void cHumanActEmotionLoopEnd::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    cpActionManager* t0 = mpHuman->getActMgrPtr();
    const cActParam* pAct = t0->getActParam(t0->getActionNoOld());
    if (pAct == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, pAct->getUParam0() + 1u, true, 0u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
}

void cHumanActEmotionLoopEnd::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionLoopEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopEnd;
}

const MtDTI& cHumanActEmotionLoopEndManual::getDTI() const {
    return cHumanActEmotionLoopEndManual::DTI;
}

void cHumanActEmotionLoopEndManual::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    if (mpParam == nullptr) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
}

void cHumanActEmotionLoopEndManual::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionLoopEndManual::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopEndManual;
}

const MtDTI& cHumanActEmotionLoopEndNoIK::getDTI() const {
    return cHumanActEmotionLoopEndNoIK::DTI;
}

void cHumanActEmotionLoopEndNoIK::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    cpActionManager* t0 = mpHuman->getActMgrPtr();
    const cActParam* pAct = t0->getActParam(t0->getActionNoOld());
    if (pAct == nullptr) {
        return;
    }
    u32 motNo = pAct->getUParam0();
    if (motNo == 1610) {
        if (mpHuman->mSex != 0) {
            mpModel->setDDOMotion(MOT_BASE, 1614u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1611u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, motNo + 1u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    setEmotionFingerMot();
}

void cHumanActEmotionLoopEndNoIK::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (mpHuman->getMotionNo(0u) == 1614) {
        if (mpHuman->mSex != 0) {
            mpHuman->calcSetSitEmoHandPos();
        }
    }
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionLoopEndNoIK::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionLoopEndNoIK;
}

const MtDTI& cHumanActEmotionMoving::getDTI() const {
    return cHumanActEmotionMoving::DTI;
}

void cHumanActEmotionMoving::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->setDDOMotion(MOT_BASE, mpParam->getMotNo0(), false, 1u, 10.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
    mpHuman->backupCommandTblList();
    mIsMove = false;
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    uHuman* t0 = mpHuman;
    t0->setDefaultRotateSpeed(t0->getComAdjustParam(93u));
    if (!mpHuman->isMaster()) {
        mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            f32 setSpeed = mpHuman->getComAdjustParam(92u);
            mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * setSpeed;
            mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * setSpeed;
            mpHuman->mEmotionTimer = 30.0f;
        } else {
            mpHuman->mEmotionTimer = 30.0f;
        }
    } else {
        mpHuman->mEmotionTimer = 30.0f;
    }
}

__attribute__((weak)) void cHumanActEmotionMoving::move() {
    DDON_STUB("cHumanActEmotionMoving::move")
    /* stub */
}

void cHumanActEmotionMoving::final() {
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionMoving::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionMoving;
}

const MtDTI& cHumanActEmotionRabbitJump::getDTI() const {
    return cHumanActEmotionRabbitJump::DTI;
}

void cHumanActEmotionRabbitJump::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->getActMgrPtr() != nullptr) {
        u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
        this->cAction::mRno0 = 1;
        if (nowAct == 291) {
            mpHuman->backupCommandTblList();
            if (mpHuman->isBattleModel()) {
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = 0;
            } else {
                this->cAction::mRno0 = 1;
                mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
                mpModel->setDDOMotion(MOT_BASE, 1617u, false, 0u, 10.0f, 0.0f, 1.0f);
                setEmotionFingerMot();
            }
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        } else {
            mpModel->setDDOMotion(MOT_BASE, 1618u, true, 0u, 7.0f, 0.0f, 1.0f);
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            setEmotionFingerMot();
            this->cAction::mRno0 = 1;
        }
        mISCanJump = false;
        mIsBeginCharge = false;
        mIsCalledSe = false;
        mpHuman->mEmotionTimer = 30.0f;
    } else {
        this->cAction::mRno0 = 1;
        mpModel->setDDOMotion(MOT_BASE, 1618u, true, 0u, 7.0f, 0.0f, 1.0f);
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        setEmotionFingerMot();
        this->cAction::mRno0 = 1;
        mISCanJump = false;
        mIsBeginCharge = false;
        mIsCalledSe = false;
        mpHuman->mEmotionTimer = 30.0f;
    }
}

__attribute__((weak)) void cHumanActEmotionRabbitJump::move() {
    DDON_STUB("cHumanActEmotionRabbitJump::move")
    /* stub */
}

void cHumanActEmotionRabbitJump::final() {
    if (mpModel->getChargeCtrlPtr()->getNowChargeLevel() == mpModel->getChargeCtrlPtr()->getMaxChargeLevel() && !mIsCalledSe) {
        mIsCalledSe = true;
        if (mpHuman->isMyPlayer()) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(0), 290, mpHuman, mpHuman, -1);
        }
    }
    cpChargeCtrl* pCharge = mpModel->getChargeCtrlPtr();
    if (pCharge != nullptr) {
        pCharge->endCharge();
    }
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionRabbitJump::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionRabbitJump;
}

const MtDTI& cHumanActEmotionRabbitJumpEnd::getDTI() const {
    return cHumanActEmotionRabbitJumpEnd::DTI;
}

void cHumanActEmotionRabbitJumpEnd::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->setDDOMotion(MOT_BASE, 1619u, true, 0u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
    mpHuman->mEmotionTimer = 30.0f;
}

void cHumanActEmotionRabbitJumpEnd::move() {
    this->cHumanActEmotionBase::move();
    mpModel->mObjStatus = 1;
    if (!isActionMotionEnd(MOT_BASE)) {
        return;
    }
    endAction();
}

MtObject* cHumanActEmotionRabbitJumpEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionRabbitJumpEnd;
}

const MtDTI& cHumanActEmotionRabbitJumpJump::getDTI() const {
    return cHumanActEmotionRabbitJumpJump::DTI;
}

void cHumanActEmotionRabbitJumpJump::init() {
    this->cHumanActBase::init();
    mIntervalTime = 60.0f;
    mpModel->setDDOMotion(MOT_BASE, 1620u, false, 1u, -1.0f, 0.0f, 1.0f);
    setEmotionFingerMot();
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, HohukuCommand);
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mIsBeginJump = false;
    mIsEndJump = false;
    mIsFailed = false;
    mpHuman->mEmotionTimer = 30.0f;
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
    mpHuman->getSequenceCtrlPtr()->setupSequenceCount(1, true, MOT_BASE, 1u, 17u);
    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    u32 nowAct = mpHuman->getActMgrPtr()->getActionNo();
    if (nowAct == 296) {
        uHuman* t0 = mpHuman;
        if (t0->isMaster()) {
            if (t0->uDDOModel::mIsPlayer) {
                sSound* t1 = sSound::getInstance();
                rSoundRequest* t2 = mpHuman->mpMotionSe->getRequest(0u);
                static_cast<sSoundExt*>(t1)->requestSeEx(t2, 291u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 26u, 1u, false);
            } else {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 26u, 1u, false);
            }
        } else {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 26u, 1u, false);
        }
    } else {
        if (nowAct == 295) {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_CMN, 25u, 1u, false);
        }
    }
}

__attribute__((weak)) void cHumanActEmotionRabbitJumpJump::move() {
    DDON_STUB("cHumanActEmotionRabbitJumpJump::move")
    /* stub */
}

void cHumanActEmotionRabbitJumpJump::final() {
    mpHuman->recoverCommandTblList();
    cHumanActEmotionBase::final();
}

MtObject* cHumanActEmotionRabbitJumpJump::MyDTI::newInstance() const {
    return new (16u) cHumanActEmotionRabbitJumpJump;
}

const MtDTI& cHumanActErosionLost::getDTI() const {
    return cHumanActErosionLost::DTI;
}

void cHumanActErosionLost::init() {
    this->cHumanActBase::init();
    mIsLoadCustomMot = false;
    mIsSetUpMot = false;
    nHuman::CUSTOM_SKILL_ENUM beforeActCustomId = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeActCustomId();
    if (beforeActCustomId == nHuman::CUSTOM_SKILL_ID_NONE) {
        u32 motNo = mpHuman->getMotionNo(0u);
        f32 t0 = mpHuman->getMotionFrame(0u);
        mDrawMode = mpHuman->mDrawMode;
        if (mpActMgr->getActionNo() == 389) {
            mpHuman->requestVanishEffect(false);
            if (!mpHuman->isMaster()) {
                mpHuman->requestVanishEffect(true);
            }
            mpHuman->mDrawMode = 0;
            mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) == 0) {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, (motNo == 0xFFFF) ? 1u : motNo, true, 0u, -1.0f, t0, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) != 0) {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        }
    } else {
        mIsLoadCustomMot = true;
        mpHuman->setCstmMotionList(beforeActCustomId);
        u32 motNo = mpHuman->getMotionNo(0u);
        f32 t0 = mpHuman->getMotionFrame(0u);
        mDrawMode = mpHuman->mDrawMode;
        if (mpActMgr->getActionNo() == 389) {
            mpHuman->requestVanishEffect(false);
            if (!mpHuman->isMaster()) {
                mpHuman->requestVanishEffect(true);
            }
            mpHuman->mDrawMode = 0;
            mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) == 0) {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, (motNo == 0xFFFF) ? 1u : motNo, true, 0u, -1.0f, t0, 1.0f);
            mpModel->setMotionSpeed(0u, 0.0f);
            if ((mpHuman->uDDOModel::mUnitId & 72u) != 0) {
                mpHuman->setDeadEffect();
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            } else {
                mTimer = 0.0f;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_EROSION);
                mpModel->getWorkRatePtr()->reUpdateRate();
                cpActionRequest* t1 = mpModel->getActionRequestPtr();
                t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
                if (mpActMgr->getActionNo() != 389) {
                    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
                        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, true);
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mIsAir = true;
                    }
                }
                if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4126u)) {
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                } else {
                    u32 beforeMot = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMot();
                    f32 beforeMotFrame = static_cast<cOcdBadErosionLvMAX*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4126u))->getBeforeUpMotFrame();
                    if (beforeMot != 0xFFFF) {
                        mIsSetUpMot = true;
                        mpHuman->setDDOMotion(MOT_BLEND1, beforeMot, false, 0u, -1.0f, beforeMotFrame, 1.0f);
                        mpModel->setMotionSpeed(1u, 0.0f);
                    }
                    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
                        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                    mpHuman->getActionRequestPtr()->mFallAction = 0xFFFFFFFF;
                    mpHuman->getActionRequestPtr()->mLandAction = 0xFFFFFFFF;
                }
            }
        }
    }
}

__attribute__((weak)) void cHumanActErosionLost::move() {
    DDON_STUB("cHumanActErosionLost::move")
    /* stub */
}

void cHumanActErosionLost::final() {
    cHumanActBase::final();
    mpHuman->endDeadEffect();
    if (mpActMgr->getActionNo() == nHuman::ACT_EROSION_LOST_WARP) {
        mpHuman->setDrawMode(mDrawMode);
    }
    if (mIsLoadCustomMot) {
        mpHuman->resetCstmMotionList();
    }
    if (mIsSetUpMot) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    }
}

MtObject* cHumanActErosionLost::MyDTI::newInstance() const {
    return new (16u) cHumanActErosionLost;
}

const MtDTI& cHumanActErosionRescue::getDTI() const {
    return cHumanActErosionRescue::DTI;
}

__attribute__((weak)) void cHumanActErosionRescue::init() {
    DDON_STUB("cHumanActErosionRescue::init")
    /* stub */
}

__attribute__((weak)) void cHumanActErosionRescue::move() {
    DDON_STUB("cHumanActErosionRescue::move")
    /* stub */
}

void cHumanActErosionRescue::final() {
    this->cHumanActTouchActBase::final();
    if (mpActMgr->mRequestActNo != 395) {
        if (mpModel->isMaster()) {
            mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
        }
    }
    mpHuman->mIsErosionRescuing = false;
}

__attribute__((weak)) bool cHumanActErosionRescue::checkRescueEnd() {
    DDON_STUB("cHumanActErosionRescue::checkRescueEnd")
    return {};
}

void cHumanActErosionRescue::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mMovePoint.x = offset.x + mMovePoint.x;
    mMovePoint.y = offset.y + mMovePoint.y;
    mMovePoint.z = offset.z + mMovePoint.z;
    StartPoint.x = offset.x + StartPoint.x;
    StartPoint.y = offset.y + StartPoint.y;
    StartPoint.z = offset.z + StartPoint.z;
}

__attribute__((weak)) MtObject* cHumanActErosionRescue::MyDTI::newInstance() const {
    DDON_STUB("cHumanActErosionRescue::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cHumanActFall::getDTI() const {
    return cHumanActFall::DTI;
}

__attribute__((weak)) void cHumanActFall::init() {
    DDON_STUB("cHumanActFall::init")
    /* stub */
}

void cHumanActFall::move() {
    bool isNoPad = false;
    mpModel->mObjStatus = 2;
    mpHuman->mIsCanDash = mIsCanDash;
    cHumanActBase::move();
    mpHuman->onLandActJudge();
    mJumpParamCtrl.updateParam(mpHuman);
    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4108) || mpHuman->getOcdCtrlPtr()->isOcdActive(4100) || mpHuman->getOcdCtrlPtr()->isOcdActive(4106) || mpHuman->getOcdCtrlPtr()->isOcdActive(4107)) {
        isNoPad = true;
    }
    if (!isNoPad) {
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    }
}

void cHumanActFall::final() {
    mpHuman->mIsCanDash = mIsCanDash;
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActFall::MyDTI::newInstance() const {
    return new (16u) cHumanActFall;
}

const MtDTI& cHumanActFallDown::getDTI() const {
    return cHumanActFallDown::DTI;
}

void cHumanActFallDown::init() {
    this->cHumanActBase::init();
    mJumpParamCtrl.initializeG(mpHuman, 0u, 2u);
    mpModel->setDDOMotion(MOT_BASE, 140u, true, 1u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mLandAction = 183;
    if (!mpHuman->isDead()) {
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(0u, 31, false, 0xFFFFFFFFu);
        mpHuman->getObjCollisionPtr()->createNodeFromIndex(0u, 32, false, 0xFFFFFFFFu);
    }
}

void cHumanActFallDown::move() {
    mpModel->mObjStatus |= 2;
    cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
}

void cHumanActFallDown::final() {
    cHumanActBase::final();
    if (!mpHuman->isDead()) {
        mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_COMMON, 31);
        mpHuman->getObjCollisionPtr()->killNode(nHuman::COL_BANK_COMMON, 32);
    }
}

MtObject* cHumanActFallDown::MyDTI::newInstance() const {
    return new (16u) cHumanActFallDown;
}

const MtDTI& cHumanActFastClimb::getDTI() const {
    return cHumanActFastClimb::DTI;
}

__attribute__((weak)) void cHumanActFastClimb::init() {
    DDON_STUB("cHumanActFastClimb::init")
    /* stub */
}

__attribute__((weak)) void cHumanActFastClimb::move() {
    DDON_STUB("cHumanActFastClimb::move")
    /* stub */
}

void cHumanActFastClimb::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActFastClimb::MyDTI::newInstance() const {
    return new (16u) cHumanActFastClimb;
}

const MtDTI& cHumanActFootwork::getDTI() const {
    return cHumanActFootwork::DTI;
}

void cHumanActFootwork::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -2.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -2.0f * t0;
    mpModel->mAcceleration.z = -2.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mpHuman->mIsAgainDash = false;
    mIsRight = false;
    mIsRight = mpHuman->getForwardLeg();
    if (mpModel->getChargeCtrlPtr() != nullptr) {
        if (mpHuman->mpContextPlayerInfo != nullptr) {
            if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri == 6) {
                mpModel->getChargeCtrlPtr()->endCharge();
            }
        }
    }
    mFootWorkTime = 0.0f;
}

__attribute__((weak)) void cHumanActFootwork::move() {
    DDON_STUB("cHumanActFootwork::move")
    /* stub */
}

void cHumanActFootwork::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    if (mpHuman->mTouchType != nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
        return;
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
}

MtObject* cHumanActFootwork::MyDTI::newInstance() const {
    return new (16u) cHumanActFootwork;
}

const MtDTI& cHumanActFreeze::getDTI() const {
    return cHumanActFreeze::DTI;
}

void cHumanActFreeze::init() {
    this->cHumanActBase::init();
    mIsAir = false;
    mIsDown = false;
    mIsSetUpMot = false;
    mIsLoadCustomMot = false;
    if (mpHuman->getOcdCtrlPtr()->isOcdActive(4109u)) {
        nHuman::CUSTOM_SKILL_ENUM t0 = static_cast<cOcdFreezeHuman*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4109u))->getBeforeActCustomId();
        if (mpHuman->isSetCstmMotionList(t0)) {
            if (t0 != nHuman::CUSTOM_SKILL_ID_NONE) {
                mIsLoadCustomMot = true;
                mpHuman->setCstmMotionList(t0);
            }
        }
    }
    if ((mpHuman->mObjStatusOld & 6194ul) != 0) {
        mJumpParamCtrl.initialize(mpHuman, 0u, 2u, false);
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
        mIsAir = true;
    } else {
        if (((mpHuman->mObjStatusOld >> 8) & 2ul) != 0) {
            mpModel->mObjStatus = mpModel->mObjStatus | 512ul;
            mIsDown = true;
        }
    }
    uHuman* v1_0 = mpHuman;
    cpActionRequest* t1 = v1_0->getActionRequestPtr();
    t1->mFallAction = 0xFFFFFFFF;
    t1->mLandAction = 0xFFFFFFFF;
    uHuman* v2_0;
    if (mpParam->mParam0 != 1) {
        v2_0 = v1_0;
    } else {
        v1_0->setDDOMotion(MOT_BASE, 286u, true, 0u, 0.0f, 0.0f, 1.0f);
        v2_0 = mpHuman;
    }
    if (v2_0->getOcdCtrlPtr()->isOcdActive(4109u)) {
        u32 t2 = static_cast<cOcdFreezeHuman*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4109u))->getBeforeUpMot();
        f32 t3 = static_cast<cOcdFreezeHuman*>(mpHuman->getOcdCtrlPtr()->getObjCondition(4109u))->getBeforeUpMotFrame();
        if (t2 != 0xFFFF) {
            mIsSetUpMot = true;
            mpHuman->setDDOMotion(MOT_BLEND1, t2, false, 0u, -1.0f, t3, 1.0f);
            mpModel->setMotionSpeed(1u, 0.0f);
        }
    }
    if (mpHuman->getMotionNo(0u) == 0xFFFF) {
        mpHuman->setDDOMotion(MOT_BASE, 1u, true, 0u, -1.0f, 0.0f, 1.0f);
        return;
    }
}

void cHumanActFreeze::move() {
    cHumanActBase::move();
    if (mIsAir) {
        if (mpModel->getScrCollisionPtr()->isHitLand()) {
            mpModel->mObjStatus |= 1;
            mIsAir = false;
        } else {
            mpModel->mObjStatus |= 2;
        }
    } else {
        mpModel->mObjStatus |= 1;
    }
    if (mIsDown) {
        mpModel->mObjStatus |= 0x200;
    }
    mpModel->mObjStatus |= 4;
    if (mpParam->getParam0() == 1) {
        mpModel->mObjStatus |= 0x200;
    }
    mJumpParamCtrl.updateParam(mpHuman);
}

void cHumanActFreeze::final() {
    cHumanActBase::final();
    if (mIsSetUpMot) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0xffff, true, 0, -1.0f, 0.0f, 1.0f);
    }
    if (mIsLoadCustomMot) {
        mpHuman->resetCstmMotionList();
    }
}

MtObject* cHumanActFreeze::MyDTI::newInstance() const {
    return new (16u) cHumanActFreeze;
}

const MtDTI& cHumanActFreezeRecovery::getDTI() const {
    return cHumanActFreezeRecovery::DTI;
}

void cHumanActFreezeRecovery::init() {
    this->cHumanActBase::init();
    mIsAir = false;
    if (((mpHuman->mObjStatusOld >> 8) & 2ul) != 0) {
        mpModel->setDDOMotion(MOT_BASE, 259u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if ((mpHuman->mObjStatusOld & 2ul) != 0) {
        mpModel->setDDOMotion(MOT_BASE, 342u, true, 0u, -1.0f, 0.0f, 1.0f);
        mIsAir = true;
        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
    } else {
        mpModel->setDDOMotion(MOT_BASE, 341u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActFreezeRecovery::move() {
    cHumanActBase::move();
    if (mIsAir) {
        mpModel->mObjStatus |= 2;
    } else {
        mpModel->mObjStatus |= 1;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        if (mIsAir) {
            requestAction(17);
        } else {
            endActionNoSend();
        }
    }
}

void cHumanActFreezeRecovery::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActFreezeRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActFreezeRecovery;
}

const MtDTI& cHumanActGetOffLadder::getDTI() const {
    return cHumanActGetOffLadder::DTI;
}

void cHumanActGetOffLadder::preInit() {
    this->cAction::preInit();
}

void cHumanActGetOffLadder::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->mJoint[mpHuman->mJointTable[20]].mWmat.m[3].y > mpHuman->mJoint[mpHuman->mJointTable[16]].mWmat.m[3].y) {
        mpHuman->setDDOMotion(MOT_BASE, 119u, true, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, 118u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActGetOffLadder::move() {
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->getActionRequestPtr()->mEndAction = 0;
        endAction();
    }
    mpHuman->mObjStatus |= 1;
    if ((mpHuman->mMotion[0].mSequence[1] & 0x10000) != 0) {
        mpModel->mVelocity = MtVector3::AxisY * -10.0f;
    } else {
        mpModel->mVelocity = MtVector3::Zero;
    }
}

void cHumanActGetOffLadder::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActGetOffLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActGetOffLadder;
}

const MtDTI& cHumanActGetOffLadderSummit::getDTI() const {
    return cHumanActGetOffLadderSummit::DTI;
}

__attribute__((weak)) void cHumanActGetOffLadderSummit::init() {
    DDON_STUB("cHumanActGetOffLadderSummit::init")
    /* stub */
}

__attribute__((weak)) void cHumanActGetOffLadderSummit::move() {
    DDON_STUB("cHumanActGetOffLadderSummit::move")
    /* stub */
}

void cHumanActGetOffLadderSummit::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    if (mIsChangeKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mIsOFFSBC) {
        mpHuman->getScrCollisionPtr()->mIsSleep = false;
        mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    } else {
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    }
}

MtObject* cHumanActGetOffLadderSummit::MyDTI::newInstance() const {
    return new (16u) cHumanActGetOffLadderSummit;
}

const MtDTI& cHumanActGraspedLoop::getDTI() const {
    return cHumanActGraspedLoop::DTI;
}

void cHumanActGraspedLoop::init() {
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
    mpModel->setDDOMotion(MOT_BASE, 304u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActGraspedLoop::move() {
    mpModel->mObjStatus |= 2;
    cHumanActBase::move();
    if (mpModel->isMaster()) {
        if (mpModel->getCatchCtrlPtr() != nullptr && mpModel->isMyPlayer()) {
            if (mpModel->getCatchCtrlPtr()->mCatchType == 7) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(73, mpModel, false);
            }
        }
    }
}

MtObject* cHumanActGraspedLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActGraspedLoop;
}

const MtDTI& cHumanActHomingAutoRun::getDTI() const {
    return cHumanActHomingAutoRun::DTI;
}

void cHumanActHomingAutoRun::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    const f32 t1 = MtVector3::Zero.x;
    t0->mVelocity.x = t1;
    const f32 t2 = MtVector3::Zero.y;
    t0->mVelocity.y = t2;
    const f32 t3 = MtVector3::Zero.z;
    t0->mVelocity.z = t3;
    float t4 = -10.0f;
    const f32 t5 = MtVector3::AxisY.x;
    const f32 t6 = MtVector3::AxisY.y;
    const f32 t7 = MtVector3::AxisY.z;
    t0->mAcceleration.x = t4 * t5;
    t0->mAcceleration.y = t4 * t6;
    t0->mAcceleration.z = t4 * t7;
    t0->mVelocity = MtVector3::Zero;
    const f32 t11 = MtVector3::AxisY.x;
    const f32 t12 = MtVector3::AxisY.y;
    const f32 t13 = MtVector3::AxisY.z;
    t0->mAcceleration.x = t4 * t11;
    t0->mAcceleration.y = t4 * t12;
    t0->mAcceleration.z = t4 * t13;
    t0->mAcceleration.pad_ = 0.0f;
    uHuman* t14 = mpHuman;
    f32 t15 = t14->getComAdjustParam(96u);
    mResumeDistance = t15;
    uHuman* t16 = mpHuman;
    f32 t18 = t16->getComAdjustParam(97u);
    mStopDistance = t18;
    mIsMove = false;
}

__attribute__((weak)) void cHumanActHomingAutoRun::move() {
    DDON_STUB("cHumanActHomingAutoRun::move")
    /* stub */
}

MtObject* cHumanActHomingAutoRun::MyDTI::newInstance() const {
    return new (16u) cHumanActHomingAutoRun;
}

const MtDTI& cHumanActHugeble::getDTI() const {
    return cHumanActHugeble::DTI;
}

void cHumanActHugeble::init() {
    this->cHumanActBase::init();
    uDDOModel* t0 = mpModel;
    const f32 t1 = MtVector3::Zero.x;
    t0->mAcceleration.x = t1;
    const f32 t2 = MtVector3::Zero.y;
    t0->mAcceleration.y = t2;
    const f32 t3 = MtVector3::Zero.z;
    t0->mAcceleration.z = t3;
    t0->mAcceleration.pad_ = 0.0f;
    t0->mVelocity.x = t1;
    t0->mVelocity.y = t2;
    t0->mVelocity.z = t3;
    t0->mVelocity.pad_ = 0.0f;
    const cActParam* t4 = t0->getActMgrPtr()->getActParam();
    t0->setDDOMotion(MOT_BASE, t4->getParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
    mIsHugeble = false;
    if (!mpHuman->isMaster()) {
        return;
    }
    if (!mpHuman->cheackCanReqOcd(4101u)) {
        return;
    }
    mpHuman->getOcdCtrlPtr()->reqOcdApply(4101u, nObjCondition::OCD_REASON_NONE, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
}

void cHumanActHugeble::move() {
    // Approximate from the ELF
    mpHuman->mIsOmTiming = false;
    this->cAction::move();
    if (0.0f >= mpHuman->mEmotionTimer) {
        if (mpHuman->isEventBusy()) {
            mpHuman->mIsCanSetEmotion = false;
            if (this->cAction::mRno0 == 1) {
                if (mpModel->mpHugeble != nullptr) {
                    mpModel->mpHugeble->syncHugebleDeathEff();
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    mIsHugeble = true;
                    if (mpModel->mpHugeble != nullptr) {
                        mpModel->mpHugeble->endHugebleDeathEff();
                    }
                    mpHuman->startHugeble();
                }
            } else {
                if (this->cAction::mRno0 != 0) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        mIsHugeble = true;
                        if (mpModel->mpHugeble != nullptr) {
                            mpModel->mpHugeble->endHugebleDeathEff();
                        }
                        mpHuman->startHugeble();
                    }
                } else {
                    MtVector3 effPos;
                    if (mpModel->mpHugeble != nullptr) {
                        if (mpModel->mpHugeble->getHugebleEffPos(effPos)) {
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                            mpModel->mpHugeble->setHugebleDeathEff(effPos);
                        }
                    }
                    if (isActionMotionEnd(MOT_BASE)) {
                        mIsHugeble = true;
                        if (mpModel->mpHugeble != nullptr) {
                            mpModel->mpHugeble->endHugebleDeathEff();
                        }
                        mpHuman->startHugeble();
                    }
                }
            }
        } else {
            u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
            if ((t0 - 3u) > 1u) {
                if (!mpHuman->isFootWork()) {
                    if (t0 != 382) {
                        if ((t0 - 242u) > 130u) {
                            mpHuman->mIsCanSetEmotion = false;
                        } else {
                            mpHuman->mIsCanSetEmotion = true;
                        }
                    } else {
                        mpHuman->mIsCanSetEmotion = true;
                    }
                } else {
                    mpHuman->mIsCanSetEmotion = true;
                }
                if (this->cAction::mRno0 == 1) {
                    if (mpModel->mpHugeble != nullptr) {
                        mpModel->mpHugeble->syncHugebleDeathEff();
                    }
                    if (isActionMotionEnd(MOT_BASE)) {
                        mIsHugeble = true;
                        if (mpModel->mpHugeble != nullptr) {
                            mpModel->mpHugeble->endHugebleDeathEff();
                        }
                        mpHuman->startHugeble();
                    }
                } else {
                    if (this->cAction::mRno0 != 0) {
                        if (isActionMotionEnd(MOT_BASE)) {
                            mIsHugeble = true;
                            if (mpModel->mpHugeble != nullptr) {
                                mpModel->mpHugeble->endHugebleDeathEff();
                            }
                            mpHuman->startHugeble();
                        }
                    } else {
                        MtVector3 effPos;
                        if (mpModel->mpHugeble != nullptr) {
                            if (mpModel->mpHugeble->getHugebleEffPos(effPos)) {
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                                mpModel->mpHugeble->setHugebleDeathEff(effPos);
                            }
                        }
                        if (isActionMotionEnd(MOT_BASE)) {
                            mIsHugeble = true;
                            if (mpModel->mpHugeble != nullptr) {
                                mpModel->mpHugeble->endHugebleDeathEff();
                            }
                            mpHuman->startHugeble();
                        }
                    }
                }
            } else {
                mpHuman->mIsCanSetEmotion = true;
                if (this->cAction::mRno0 == 1) {
                    if (mpModel->mpHugeble != nullptr) {
                        mpModel->mpHugeble->syncHugebleDeathEff();
                        if (isActionMotionEnd(MOT_BASE)) {
                            mIsHugeble = true;
                            if (mpModel->mpHugeble != nullptr) {
                                mpModel->mpHugeble->endHugebleDeathEff();
                            }
                            mpHuman->startHugeble();
                        }
                    } else {
                        if (isActionMotionEnd(MOT_BASE)) {
                            mIsHugeble = true;
                            if (mpModel->mpHugeble != nullptr) {
                                mpModel->mpHugeble->endHugebleDeathEff();
                            }
                            mpHuman->startHugeble();
                        }
                    }
                } else {
                    if (this->cAction::mRno0 != 0) {
                        if (isActionMotionEnd(MOT_BASE)) {
                            mIsHugeble = true;
                            if (mpModel->mpHugeble != nullptr) {
                                mpModel->mpHugeble->endHugebleDeathEff();
                            }
                            mpHuman->startHugeble();
                        }
                    } else {
                        MtVector3 effPos;
                        if (mpModel->mpHugeble == nullptr) {
                            if (isActionMotionEnd(MOT_BASE)) {
                                mIsHugeble = true;
                                if (mpModel->mpHugeble != nullptr) {
                                    mpModel->mpHugeble->endHugebleDeathEff();
                                }
                                mpHuman->startHugeble();
                            }
                        } else {
                            if (mpModel->mpHugeble->getHugebleEffPos(effPos)) {
                                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                                mpModel->mpHugeble->setHugebleDeathEff(effPos);
                            }
                            if (isActionMotionEnd(MOT_BASE)) {
                                mIsHugeble = true;
                                if (mpModel->mpHugeble != nullptr) {
                                    mpModel->mpHugeble->endHugebleDeathEff();
                                }
                                mpHuman->startHugeble();
                            }
                        }
                    }
                }
            }
        }
    } else {
        mpHuman->mIsCanSetEmotion = false;
        if (this->cAction::mRno0 == 1) {
            if (mpModel->mpHugeble != nullptr) {
                mpModel->mpHugeble->syncHugebleDeathEff();
            }
            if (isActionMotionEnd(MOT_BASE)) {
                mIsHugeble = true;
                if (mpModel->mpHugeble != nullptr) {
                    mpModel->mpHugeble->endHugebleDeathEff();
                }
                mpHuman->startHugeble();
            }
        } else {
            if (this->cAction::mRno0 != 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mIsHugeble = true;
                    if (mpModel->mpHugeble != nullptr) {
                        mpModel->mpHugeble->endHugebleDeathEff();
                    }
                    mpHuman->startHugeble();
                }
            } else {
                MtVector3 effPos;
                if (mpModel->mpHugeble != nullptr) {
                    if (mpModel->mpHugeble->getHugebleEffPos(effPos)) {
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        mpModel->mpHugeble->setHugebleDeathEff(effPos);
                    }
                }
                if (isActionMotionEnd(MOT_BASE)) {
                    mIsHugeble = true;
                    if (mpModel->mpHugeble != nullptr) {
                        mpModel->mpHugeble->endHugebleDeathEff();
                    }
                    mpHuman->startHugeble();
                }
            }
        }
    }
}

void cHumanActHugeble::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 != nullptr) {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman != nullptr) {
            mpHuman->mActionWorkFlag = false;
        }
        if (!mIsHugeble) {
            if (mpModel->mpHugeble != nullptr) {
                mpModel->mpHugeble->endHugebleDeathEff();
            }
            mpHuman = static_cast<uHuman*>(mpModel);
            static_cast<uHuman*>(mpModel)->startHugeble();
        }
    } else {
        if (!mIsHugeble) {
            if (mpModel->mpHugeble != nullptr) {
                mpModel->mpHugeble->endHugebleDeathEff();
            }
            mpHuman = static_cast<uHuman*>(mpModel);
            static_cast<uHuman*>(mpModel)->startHugeble();
        }
    }
}

MtObject* cHumanActHugeble::MyDTI::newInstance() const {
    return new (16u) cHumanActHugeble;
}

const MtDTI& cHumanActHumitodomari::getDTI() const {
    return cHumanActHumitodomari::DTI;
}

void cHumanActHumitodomari::init() {
    this->cHumanActBase::init();
    u32 t0 = mpHuman->convertJobCommonMotion(66u, true);
    mpModel->setDDOMotion(MOT_BASE, t0, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActHumitodomari::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActHumitodomari::MyDTI::newInstance() const {
    return new (16u) cHumanActHumitodomari;
}

const MtDTI& cHumanActInjuredLoop::getDTI() const {
    return cHumanActInjuredLoop::DTI;
}

void cHumanActInjuredLoop::init() {
    this->cHumanActBase::init();
    if (mpModel->mTouchType == nDDOModel::TOUCH_RESCUE_ADD) {
        if (!mpHuman->uDDOModel::mIsNpc) {
            mpModel->mTouchType = nDDOModel::TOUCH_RESCUE;
        }
    }
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 287u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mFallAction = 26;
    if ((mpHuman->uDDOModel::mUnitId & 72u) == 0) {
        return;
    }
    mpHuman->setDeadEffect();
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
}

void cHumanActInjuredLoop::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 65;
    if (mRno0 == 0) {
        if (mpHuman->isMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 288, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
    }
    if ((mpHuman->uDDOModel::mUnitId & 72) != 0) {
        mpHuman->updateDeadEffectPos();
    }
}

void cHumanActInjuredLoop::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActInjuredLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredLoop;
}

const MtDTI& cHumanActInjuredLoopNext::getDTI() const {
    return cHumanActInjuredLoopNext::DTI;
}

void cHumanActInjuredLoopNext::init() {
    this->cHumanActBase::init();
    if (!mpHuman->uDDOModel::mIsNpc) {
        mpModel->mTouchType = nDDOModel::TOUCH_RESCUE_ADD;
    }
    mpModel->setDDOMotion(MOT_BASE, 288u, false, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mFallAction = 26;
}

void cHumanActInjuredLoopNext::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 65;
}

MtObject* cHumanActInjuredLoopNext::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredLoopNext;
}

const MtDTI& cHumanActInjuredRecover::getDTI() const {
    return cHumanActInjuredRecover::DTI;
}

void cHumanActInjuredRecover::preInit() {
    this->cAction::preInit();
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    static_cast<uHuman*>(mpModel)->endDeadEffect();
}

__attribute__((weak)) void cHumanActInjuredRecover::init() {
    DDON_STUB("cHumanActInjuredRecover::init")
    /* stub */
}

__attribute__((weak)) void cHumanActInjuredRecover::move() {
    DDON_STUB("cHumanActInjuredRecover::move")
    /* stub */
}

void cHumanActInjuredRecover::final() {
    cHumanActBase::final();
    if (!mpHuman->isHumanEnemy()) {
        mpHuman->setInvincibleTime(mpHuman->getComAdjustParam(104));
    }
    if (mpHuman->isMaster()) {
        mpHuman->offFixSafePos();
    }
}

MtObject* cHumanActInjuredRecover::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredRecover;
}

const MtDTI& cHumanActInjuredStart::getDTI() const {
    return cHumanActInjuredStart::DTI;
}

void cHumanActInjuredStart::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 287u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpModel->getActionRequestPtr()->mFallAction = 26;
}

void cHumanActInjuredStart::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 65;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            mpHuman->getActionRequestPtr()->mEndAction = 107;
            endAction();
        }
    }
}

MtObject* cHumanActInjuredStart::MyDTI::newInstance() const {
    return new (16u) cHumanActInjuredStart;
}

const MtDTI& cHumanActItemFinish::getDTI() const {
    return cHumanActItemFinish::DTI;
}

void cHumanActItemFinish::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 572u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->releaseItemModel();
    if (!mpHuman->isMaster()) {
        return;
    }
    mpHuman->offItemMode();
}

void cHumanActItemFinish::move() {
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActItemFinish::MyDTI::newInstance() const {
    return new (16u) cHumanActItemFinish;
}

const MtDTI& cHumanActItemPickOut::getDTI() const {
    return cHumanActItemPickOut::DTI;
}

void cHumanActItemPickOut::init() {
    cHumanActBase::init();
    mpHuman->mObjStatus |= 1;
    mpModel->setDDOMotion(84, true, 0, -1.0f, 0.0f, 1.0f);
    if (mpHuman->isMaster()) {
        mpHuman->getContextInterface().setActFreeWork(mpHuman->getThrowItemId());
    } else {
        mpHuman->setThrowItemId(mpHuman->getContextInterface().getActFreeWork());
    }
    mpHuman->createItemOmModel();
    mpHuman->mpKeyCommand->setCommandTbl(3, ItemHoldCommand);
}

void cHumanActItemPickOut::move() {
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActItemPickOut::MyDTI::newInstance() const {
    return new (16u) cHumanActItemPickOut;
}

const MtDTI& cHumanActItemPickOutWait::getDTI() const {
    return cHumanActItemPickOutWait::DTI;
}

void cHumanActItemPickOutWait::init() {
    this->cHumanActBase::init();
    if (mIsBeforeActDrawingSword) {
        this->cAction::mRno0 = 0;
        mpModel->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        if (mpModel->isMaster()) {
            mpHuman->setDrawingSword(false);
            cContextInterface::addCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2));
        }
        mpHuman->actLimitItemMode(true);
    } else {
        this->cAction::mRno0 = 1;
        mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    cContextInterface::addCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2));
    mpHuman->onItemMode();
    mpHuman->changeCommandItemTbl();
    if (this->cAction::mRno0 != 1) {
        return;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    sItemManager::cItemBag* t0 = sItemManager::getInstance()->getEnableUseItemStorage();
    if (t0 == nullptr) {
        return;
    }
    if (t0->sItemManager::cItemBag::checkItemReq<sPlayerManager>(mpHuman->getThrowItemUId(), 1u, &::sPlayerManager::callBackItemThrowCheck, static_cast<void*>(mpHuman)) != nullptr) {
        mpModel->getActionRequestPtr()->mEndAction = 185;
    } else {
        mpModel->getActionRequestPtr()->mEndAction = 190;
        mpHuman->getActionRequestPtr()->mEndActionReq = mpHuman->getActionRequestPtr()->mEndAction;
    }
}

void cHumanActItemPickOutWait::move() {
    // Approximate from the ELF
    mpHuman->mIsOmTiming = false;
    this->cAction::move();
    if (0.0f >= mpHuman->mEmotionTimer) {
        if (mpHuman->isEventBusy()) {
            mpHuman->mIsCanSetEmotion = false;
            mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
            if (this->cAction::mRno0 == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mpHuman->isMaster()) {
                        sItemManager::cItemBag* t1 = sItemManager::getInstance()->getEnableUseItemStorage();
                        if (t1 != nullptr) {
                            if (t1->sItemManager::cItemBag::checkItemReq<sPlayerManager>(mpHuman->getThrowItemUId(), 1u, &::sPlayerManager::callBackItemThrowCheck, static_cast<void*>(mpHuman)) != nullptr) {
                                mpModel->getActionRequestPtr()->mEndAction = 185;
                            } else {
                                mpModel->getActionRequestPtr()->mEndAction = 190;
                                mpHuman->getActionRequestPtr()->mEndActionReq = mpHuman->getActionRequestPtr()->mEndAction;
                            }
                        }
                        mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
                        mpHuman->actLimitItemMode(false);
                    } else {
                        mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
                        mpHuman->actLimitItemMode(false);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
        } else {
            u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
            if ((t0 - 3u) > 1u) {
                if (!mpHuman->isFootWork()) {
                    if (t0 != 382) {
                        if ((t0 - 242u) > 130u) {
                            mpHuman->mIsCanSetEmotion = false;
                        } else {
                            mpHuman->mIsCanSetEmotion = true;
                        }
                    } else {
                        mpHuman->mIsCanSetEmotion = true;
                    }
                } else {
                    mpHuman->mIsCanSetEmotion = true;
                }
            } else {
                mpHuman->mIsCanSetEmotion = true;
            }
            mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
            if (this->cAction::mRno0 == 0) {
                if (isActionMotionEnd(MOT_BASE)) {
                    if (mpHuman->isMaster()) {
                        sItemManager::cItemBag* t1 = sItemManager::getInstance()->getEnableUseItemStorage();
                        if (t1 != nullptr) {
                            if (t1->sItemManager::cItemBag::checkItemReq<sPlayerManager>(mpHuman->getThrowItemUId(), 1u, &::sPlayerManager::callBackItemThrowCheck, static_cast<void*>(mpHuman)) != nullptr) {
                                mpModel->getActionRequestPtr()->mEndAction = 185;
                            } else {
                                mpModel->getActionRequestPtr()->mEndAction = 190;
                                mpHuman->getActionRequestPtr()->mEndActionReq = mpHuman->getActionRequestPtr()->mEndAction;
                            }
                        }
                        mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
                        mpHuman->actLimitItemMode(false);
                    } else {
                        mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
                        mpHuman->actLimitItemMode(false);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                }
            }
        }
    } else {
        mpHuman->mIsCanSetEmotion = false;
        mpHuman->mObjStatus = mpHuman->mObjStatus | 1ul;
        if (this->cAction::mRno0 == 0) {
            if (isActionMotionEnd(MOT_BASE)) {
                if (mpHuman->isMaster()) {
                    sItemManager::cItemBag* t1 = sItemManager::getInstance()->getEnableUseItemStorage();
                    if (t1 != nullptr) {
                        if (t1->sItemManager::cItemBag::checkItemReq<sPlayerManager>(mpHuman->getThrowItemUId(), 1u, &::sPlayerManager::callBackItemThrowCheck, static_cast<void*>(mpHuman)) != nullptr) {
                            mpModel->getActionRequestPtr()->mEndAction = 185;
                        } else {
                            mpModel->getActionRequestPtr()->mEndAction = 190;
                            mpHuman->getActionRequestPtr()->mEndActionReq = mpHuman->getActionRequestPtr()->mEndAction;
                        }
                    }
                    mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
                    mpHuman->actLimitItemMode(false);
                } else {
                    mpModel->setDDOMotion(MOT_BASE, 83u, true, 0u, -1.0f, 0.0f, 1.0f);
                    mpHuman->actLimitItemMode(false);
                }
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    }
}

void cHumanActItemPickOutWait::final() {
    cHumanActBase::final();
    mpHuman->actLimitItemMode(false);
    if (mpHuman->getActMgrPtr()->getRequestActionNo() != nHuman::ACT_ITEM_WHIP_OUT) {
        mpHuman->offItemMode();
    }
}

MtObject* cHumanActItemPickOutWait::MyDTI::newInstance() const {
    return new (16u) cHumanActItemPickOutWait;
}

const MtDTI& cHumanActItemThrow::getDTI() const {
    return cHumanActItemThrow::DTI;
}

__attribute__((weak)) void cHumanActItemThrow::init() {
    DDON_STUB("cHumanActItemThrow::init")
    /* stub */
}

void cHumanActItemThrow::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 8192;
    if (mpActMgr->getActionNo() == 189) {
        mJumpParamCtrl.updateParam(mpHuman);
        mpHuman->mObjStatus |= 2;
    } else {
        mpHuman->mObjStatus |= 1;
    }
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActItemThrow::MyDTI::newInstance() const {
    return new (16u) cHumanActItemThrow;
}

const MtDTI& cHumanActItemThrowPre::getDTI() const {
    return cHumanActItemThrowPre::DTI;
}

void cHumanActItemThrowPre::init() {
    this->cHumanActBase::init();
    if (mpActMgr->getActionNo() == 187) {
        mpModel->setDDOMotion(MOT_BASE, 565u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getActionRequestPtr()->mEndAction = 189;
    } else {
        mpModel->setDDOMotion(MOT_BASE, 563u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->getActionRequestPtr()->mEndAction = 188;
    }
    uHuman* v0_0 = mpHuman;
    v0_0->getSequenceCtrlPtr()->setupSequenceCount(0, true, MOT_BASE, 1u, 16u);
}

void cHumanActItemThrowPre::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 8192;
    if (mpActMgr->getActionNo() == 187) {
        mpHuman->mObjStatus |= 2;
    } else {
        mpHuman->mObjStatus |= 1;
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            endAction();
        }
    }
}

MtObject* cHumanActItemThrowPre::MyDTI::newInstance() const {
    return new (16u) cHumanActItemThrowPre;
}

const MtDTI& cHumanActJob09FrightBoardJump::getDTI() const {
    return cHumanActJob09FrightBoardJump::DTI;
}

__attribute__((weak)) void cHumanActJob09FrightBoardJump::init() {
    DDON_STUB("cHumanActJob09FrightBoardJump::init")
    /* stub */
}

__attribute__((weak)) void cHumanActJob09FrightBoardJump::move() {
    DDON_STUB("cHumanActJob09FrightBoardJump::move")
    /* stub */
}

void cHumanActJob09FrightBoardJump::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    uHuman* v0_0;
    if (t0 == nullptr) {
        v0_0 = nullptr;
    } else {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman == nullptr) {
            v0_0 = nullptr;
        } else {
            mpHuman->mActionWorkFlag = false;
            v0_0 = mpHuman;
        }
    }
    v0_0->mIsCanDash = mIsCanDash;
    v0_0->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
}

MtObject* cHumanActJob09FrightBoardJump::MyDTI::newInstance() const {
    return new (16u) cHumanActJob09FrightBoardJump;
}

const MtDTI& cHumanActJump::getDTI() const {
    return cHumanActJump::DTI;
}

__attribute__((weak)) void cHumanActJump::init() {
    DDON_STUB("cHumanActJump::init")
    /* stub */
}

void cHumanActJump::move() {
    // Approximate from the ELF
    mpHuman->mIsOmTiming = false;
    this->cAction::move();
    if (0.0f >= mpHuman->mEmotionTimer) {
        if (mpHuman->isEventBusy()) {
            mpHuman->mIsCanSetEmotion = false;
            mpHuman->mIsLandActJudge = true;
            if (this->cAction::mRno0 != 0) {
                if (this->cAction::mRno0 == 2) {
                    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                } else {
                    if (this->cAction::mRno0 == 1) {
                        if (isActionMotionEnd(MOT_BASE)) {
                            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                            mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(mLoopMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                            bool t1 = mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP);
                            if (mIsVerticalJump) {
                                mJumpParamCtrl.initializeY(mpHuman, 0u, !t1 ? 0u : 36u);
                            } else {
                                mJumpParamCtrl.initialize(mpHuman, 0u, !t1 ? 0u : 36u, false);
                            }
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        } else {
                            mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
                        }
                    }
                }
            } else {
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                mpModel->setDDOMotion(MOT_BASE, static_cast<u32>(mBeginMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                if (isActionMotionEnd(MOT_BASE)) {
                    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(mLoopMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                    bool t1 = mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP);
                    if (mIsVerticalJump) {
                        mJumpParamCtrl.initializeY(mpHuman, 0u, !t1 ? 0u : 36u);
                    } else {
                        mJumpParamCtrl.initialize(mpHuman, 0u, !t1 ? 0u : 36u, false);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
                }
            }
        } else {
            u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
            if ((t0 - 3u) > 1u) {
                if (!mpHuman->isFootWork()) {
                    if (t0 != 382) {
                        if ((t0 - 242u) > 130u) {
                            mpHuman->mIsCanSetEmotion = false;
                        } else {
                            mpHuman->mIsCanSetEmotion = true;
                        }
                    } else {
                        mpHuman->mIsCanSetEmotion = true;
                    }
                } else {
                    mpHuman->mIsCanSetEmotion = true;
                }
            } else {
                mpHuman->mIsCanSetEmotion = true;
            }
            mpHuman->mIsLandActJudge = true;
            if (this->cAction::mRno0 != 0) {
                if (this->cAction::mRno0 == 2) {
                    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                    mJumpParamCtrl.updateParam(mpHuman);
                    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
                } else {
                    if (this->cAction::mRno0 == 1) {
                        if (isActionMotionEnd(MOT_BASE)) {
                            mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                            mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(mLoopMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                            bool t1 = mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP);
                            if (mIsVerticalJump) {
                                mJumpParamCtrl.initializeY(mpHuman, 0u, !t1 ? 0u : 36u);
                            } else {
                                mJumpParamCtrl.initialize(mpHuman, 0u, !t1 ? 0u : 36u, false);
                            }
                            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                        } else {
                            mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
                        }
                    }
                }
            } else {
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                mpModel->setDDOMotion(MOT_BASE, static_cast<u32>(mBeginMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                if (isActionMotionEnd(MOT_BASE)) {
                    mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(mLoopMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                    bool t1 = mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP);
                    if (mIsVerticalJump) {
                        mJumpParamCtrl.initializeY(mpHuman, 0u, !t1 ? 0u : 36u);
                    } else {
                        mJumpParamCtrl.initialize(mpHuman, 0u, !t1 ? 0u : 36u, false);
                    }
                    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                } else {
                    mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
                }
            }
        }
    } else {
        mpHuman->mIsCanSetEmotion = false;
        mpHuman->mIsLandActJudge = true;
        if (this->cAction::mRno0 != 0) {
            if (this->cAction::mRno0 == 2) {
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mJumpParamCtrl.updateParam(mpHuman);
                mJumpParamCtrl.updatePadAdjustPos(mpHuman);
            } else {
                if (this->cAction::mRno0 == 1) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(mLoopMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                        bool t1 = mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP);
                        if (mIsVerticalJump) {
                            mJumpParamCtrl.initializeY(mpHuman, 0u, !t1 ? 0u : 36u);
                        } else {
                            mJumpParamCtrl.initialize(mpHuman, 0u, !t1 ? 0u : 36u, false);
                        }
                        this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
                    } else {
                        mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
                    }
                }
            }
        } else {
            this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            mpModel->setDDOMotion(MOT_BASE, static_cast<u32>(mBeginMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
            if (isActionMotionEnd(MOT_BASE)) {
                mpModel->mObjStatus = mpModel->mObjStatus | 2ul;
                mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(mLoopMotNo), false, 1u, 0.0f, 0.0f, 1.0f);
                bool t1 = mpHuman->isAwakeningActive(nDDOModel::AWAKE_TYPE_JUMP);
                if (mIsVerticalJump) {
                    mJumpParamCtrl.initializeY(mpHuman, 0u, !t1 ? 0u : 36u);
                } else {
                    mJumpParamCtrl.initialize(mpHuman, 0u, !t1 ? 0u : 36u, false);
                }
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            } else {
                mpModel->mObjStatus = mpModel->mObjStatus | 1ul;
            }
        }
    }
}

void cHumanActJump::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActJump::MyDTI::newInstance() const {
    return new (16u) cHumanActJump;
}

const MtDTI& cHumanActJumpLadder::getDTI() const {
    return cHumanActJumpLadder::DTI;
}

__attribute__((weak)) void cHumanActJumpLadder::init() {
    DDON_STUB("cHumanActJumpLadder::init")
    /* stub */
}

void cHumanActJumpLadder::move() {
    mpHuman->mObjStatus |= 2;
    cHumanActBase::move();
    switch (mRno0) {
    case 0:
        mRno0++;
    case 1:
        mpModel->mVelocity = MtVector3::Zero;
        if (!mpModel->isEnable()) {
            if (mpHuman->isMaster()) {
                mpHuman->getActionRequestPtr()->mEndAction = 25;
                endAction();
            }
        } else if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) > 0) {
            mJumpParamCtrl.initialize(mpHuman, 0, 22, false);
            mRno0++;
        }
        break;
    case 2:
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 17, false, 1, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 3:
        mJumpParamCtrl.updateParam(mpHuman);
        mJumpParamCtrl.updatePadAdjustPos(mpHuman);
        break;
    }
}

void cHumanActJumpLadder::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActJumpLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActJumpLadder;
}

const MtDTI& cHumanActLost::getDTI() const {
    return cHumanActLost::DTI;
}

void cHumanActLost::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mIsNeedChangeMotion = false;
    if (mpModel->mMotion[0].mMotionNo == 265) {
        if (mpModel->mMotion[0].getFrame() > 120.0f) {
            mpModel->setDDOMotion(MOT_BASE, 290u, true, 1u, -1.0f, 0.0f, 1.0f);
        } else {
            mIsNeedChangeMotion = true;
        }
    } else {
        mpModel->setDDOMotion(MOT_BASE, 290u, false, 0u, -1.0f, 0.0f, 1.0f);
    }
    mpHuman->getActionRequestPtr()->mFallAction = 26;
}

void cHumanActLost::move() {
    // Approximate from the ELF
    mpHuman->mIsOmTiming = false;
    this->cAction::move();
    if (0.0f >= mpHuman->mEmotionTimer) {
        if (mpHuman->isEventBusy()) {
            uHuman* t1 = mpHuman;
            t1->mIsCanSetEmotion = false;
            mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
            if ((t1->uDDOModel::mUnitId & 72u) != 0) {
                if (mpModel->mMotion[0].mMotionNo == 290) {
                    if (t1->mpDeadEffect == nullptr) {
                        t1->setDeadEffect();
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                    }
                } else {
                    if (t1->isMaster()) {
                        if (t1->uDDOModel::mIsPlayer) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                        }
                    }
                }
                mpHuman->updateDeadEffectPos();
            }
            if (mIsNeedChangeMotion) {
                if (isActionMotionEnd(MOT_BASE)) {
                    mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                    mIsNeedChangeMotion = false;
                }
            }
        } else {
            u32 t0 = mpHuman->getActMgrPtr()->getActionNo();
            if ((t0 - 3u) > 1u) {
                if (!mpHuman->isFootWork()) {
                    if (t0 != 382) {
                        if ((t0 - 242u) > 130u) {
                            uHuman* t1 = mpHuman;
                            t1->mIsCanSetEmotion = false;
                            mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
                            if ((t1->uDDOModel::mUnitId & 72u) != 0) {
                                if (mpModel->mMotion[0].mMotionNo == 290) {
                                    if (t1->mpDeadEffect == nullptr) {
                                        t1->setDeadEffect();
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                                    }
                                } else {
                                    if (t1->isMaster()) {
                                        if (t1->uDDOModel::mIsPlayer) {
                                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                                        }
                                    }
                                }
                                mpHuman->updateDeadEffectPos();
                            }
                            if (mIsNeedChangeMotion) {
                                if (isActionMotionEnd(MOT_BASE)) {
                                    mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                                    mIsNeedChangeMotion = false;
                                }
                            }
                        } else {
                            uHuman* t1 = mpHuman;
                            t1->mIsCanSetEmotion = true;
                            mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
                            if ((t1->uDDOModel::mUnitId & 72u) != 0) {
                                if (mpModel->mMotion[0].mMotionNo == 290) {
                                    if (t1->mpDeadEffect == nullptr) {
                                        t1->setDeadEffect();
                                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                                    }
                                } else {
                                    if (t1->isMaster()) {
                                        if (t1->uDDOModel::mIsPlayer) {
                                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                                        }
                                    }
                                }
                                mpHuman->updateDeadEffectPos();
                            }
                            if (mIsNeedChangeMotion) {
                                if (isActionMotionEnd(MOT_BASE)) {
                                    mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                                    mIsNeedChangeMotion = false;
                                }
                            }
                        }
                    } else {
                        uHuman* t1 = mpHuman;
                        t1->mIsCanSetEmotion = true;
                        mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
                        if ((t1->uDDOModel::mUnitId & 72u) != 0) {
                            if (mpModel->mMotion[0].mMotionNo == 290) {
                                if (t1->mpDeadEffect == nullptr) {
                                    t1->setDeadEffect();
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                                }
                            } else {
                                if (t1->isMaster()) {
                                    if (t1->uDDOModel::mIsPlayer) {
                                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                                    }
                                }
                            }
                            mpHuman->updateDeadEffectPos();
                        }
                        if (mIsNeedChangeMotion) {
                            if (isActionMotionEnd(MOT_BASE)) {
                                mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                                mIsNeedChangeMotion = false;
                            }
                        }
                    }
                } else {
                    uHuman* t1 = mpHuman;
                    t1->mIsCanSetEmotion = true;
                    mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
                    if ((t1->uDDOModel::mUnitId & 72u) != 0) {
                        if (mpModel->mMotion[0].mMotionNo == 290) {
                            if (t1->mpDeadEffect == nullptr) {
                                t1->setDeadEffect();
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                            }
                        } else {
                            if (t1->isMaster()) {
                                if (t1->uDDOModel::mIsPlayer) {
                                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                                }
                            }
                        }
                        mpHuman->updateDeadEffectPos();
                    }
                    if (mIsNeedChangeMotion) {
                        if (isActionMotionEnd(MOT_BASE)) {
                            mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                            mIsNeedChangeMotion = false;
                        }
                    }
                }
            } else {
                uHuman* t1 = mpHuman;
                t1->mIsCanSetEmotion = true;
                mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
                if ((t1->uDDOModel::mUnitId & 72u) != 0) {
                    if (mpModel->mMotion[0].mMotionNo == 290) {
                        if (t1->mpDeadEffect == nullptr) {
                            t1->setDeadEffect();
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                        }
                    } else {
                        if (t1->isMaster()) {
                            if (t1->uDDOModel::mIsPlayer) {
                                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                            }
                        }
                    }
                    mpHuman->updateDeadEffectPos();
                }
                if (mIsNeedChangeMotion) {
                    if (isActionMotionEnd(MOT_BASE)) {
                        mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                        mIsNeedChangeMotion = false;
                    }
                }
            }
        }
    } else {
        uHuman* t1 = mpHuman;
        t1->mIsCanSetEmotion = false;
        mpModel->mObjStatus = mpModel->mObjStatus | 513ul;
        if ((t1->uDDOModel::mUnitId & 72u) != 0) {
            if (mpModel->mMotion[0].mMotionNo == 290) {
                if (t1->mpDeadEffect == nullptr) {
                    t1->setDeadEffect();
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 600u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
                }
            } else {
                if (t1->isMaster()) {
                    if (t1->uDDOModel::mIsPlayer) {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 168) = 1;
                    }
                }
            }
            mpHuman->updateDeadEffectPos();
        }
        if (mIsNeedChangeMotion) {
            if (isActionMotionEnd(MOT_BASE)) {
                mpModel->setDDOMotion(MOT_BASE, 290u, false, 1u, -1.0f, 0.0f, 1.0f);
                mIsNeedChangeMotion = false;
            }
        }
    }
}

void cHumanActLost::final() {
    cHumanActBase::final();
    mpHuman->endDeadEffect();
}

MtObject* cHumanActLost::MyDTI::newInstance() const {
    return new (16u) cHumanActLost;
}

const MtDTI& cHumanActLostEnd::getDTI() const {
    return cHumanActLostEnd::DTI;
}

__attribute__((weak)) void cHumanActLostEnd::init() {
    DDON_STUB("cHumanActLostEnd::init")
    /* stub */
}

__attribute__((weak)) void cHumanActLostEnd::move() {
    DDON_STUB("cHumanActLostEnd::move")
    /* stub */
}

void cHumanActLostEnd::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 != nullptr) {
        f32 t1 = t0->getComAdjustParam(1u);
        t0->setDefaultRotateSpeed(0.017453294f * t1);
        mpHuman->mIsBeforeAttackHit = false;
        mpHuman->mIsBeforeGuarded = false;
        mpHuman->mIsRecevedDamage = false;
        mpHuman->mCanNextCustmSkillLevel = false;
        if (mpHuman != nullptr) {
            mpHuman->mActionWorkFlag = false;
            cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
            if (mrlmgr != nullptr) {
                mrlmgr->resetMaterialMode();
            }
            mpHuman->startChangeTrp(1.0f, 15.0f);
        } else {
            cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
            if (mrlmgr != nullptr) {
                mrlmgr->resetMaterialMode();
            }
            mpHuman->startChangeTrp(1.0f, 15.0f);
        }
    } else {
        cpDDMrlMgr* mrlmgr = static_cast<cpDDMrlMgr*>(mpModel->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
        if (mrlmgr != nullptr) {
            mrlmgr->resetMaterialMode();
        }
        mpHuman->startChangeTrp(1.0f, 15.0f);
    }
}

MtObject* cHumanActLostEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActLostEnd;
}

const MtDTI& cHumanActMotionPlay::getDTI() const {
    return cHumanActMotionPlay::DTI;
}

void cHumanActMotionPlay::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    u32 MotNo = mpModel->getActMgrPtr()->getActParam()->getParam0();
    if (MotNo == 0) {
        return;
    }
    mpModel->setDDOMotion(MOT_BASE, MotNo, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActMotionPlay::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
    }
}

MtObject* cHumanActMotionPlay::MyDTI::newInstance() const {
    return new (16u) cHumanActMotionPlay;
}

const MtDTI& cHumanActNpcTalk::getDTI() const {
    return cHumanActNpcTalk::DTI;
}

void cHumanActNpcTalk::init() {
    this->cHumanActBase::init();
    this->cAction::mRno0 = 0;
}

void cHumanActNpcTalk::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    switch (mRno0) {
    case 0:
        mRno0 = ::nNpc::actTalkTurnInit(mpModel, mParam);
        break;
    case 1:
        mRno0 = ::nNpc::actTalkTurnMove(mpModel, mParam);
        break;
    case 2:
        if (mpModel != nullptr) {
            uControlNpc* t1 = mpModel->getCtrlNpc();
            if (t1 != nullptr) {
                t1->mIsEnableTalkAct = true;
            }
        }
        break;
    }
}

void cHumanActNpcTalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

__attribute__((weak)) MtObject* cHumanActNpcTalk::MyDTI::newInstance() const {
    DDON_STUB("cHumanActNpcTalk::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cHumanActNpcTurn::getDTI() const {
    return cHumanActNpcTurn::DTI;
}

void cHumanActNpcTurn::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    if (mpModel->mIsNpc) {
        mIsTurnOnly = false;
        if (mpModel->getActMgrPtr()->mActExParam.mUParam[0] != 0) {
            mIsTurnOnly = true;
            mTargetPos = mpModel->getWorldPos();
            mTimer = 4.0f;
        } else {
            mTargetPos.x = mpModel->getActMgrPtr()->mActExParam.mFParam[1];
            mTargetPos.y = mpModel->getActMgrPtr()->mActExParam.mFParam[2];
            mTargetPos.z = mpModel->getActMgrPtr()->mActExParam.mFParam[3];
            mBasePos = mpModel->getWorldPos();
            mTimer = 0.0f;
        }
        mTimeMax = 4.0f;
    } else {
        endActionNoSend();
    }
}

__attribute__((weak)) void cHumanActNpcTurn::move() {
    DDON_STUB("cHumanActNpcTurn::move")
    /* stub */
}

void cHumanActNpcTurn::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActNpcTurn::MyDTI::newInstance() const {
    return new (16u) cHumanActNpcTurn;
}

const MtDTI& cHumanActOcdRescue::getDTI() const {
    return cHumanActOcdRescue::DTI;
}

void cHumanActOcdRescue::preInit() {
    this->cAction::preInit();
    if (mpModel->isMaster()) {
        if (mpModel->mIsHuman) {
            mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
        }
    }
    if (!mpModel->isMaster()) {
        return;
    }
    cContextInterface::setActFreeWork(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, 1u);
}

void cHumanActOcdRescue::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    uDDOModel* pTgt = mpModel->getTarget();
                    if (pTgt != nullptr) {
                        if (pTgt->mIsHuman) {
                            cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                            if (pOcd != nullptr) {
                                if (!pOcd->isOcdActive(4100u)) {
                                    if (pOcd->isOcdActive(4099u)) {
                                        mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    } else {
                                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    }
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                }
                            }
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    uDDOModel* pTgt = mpModel->getTarget();
                    if (pTgt != nullptr) {
                        if (pTgt->mIsHuman) {
                            cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                            if (pOcd != nullptr) {
                                if (!pOcd->isOcdActive(4100u)) {
                                    if (pOcd->isOcdActive(4099u)) {
                                        mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    } else {
                                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                                    }
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                }
                            }
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                uDDOModel* pTgt = mpModel->getTarget();
                if (pTgt != nullptr) {
                    if (pTgt->mIsHuman) {
                        cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                        if (pOcd != nullptr) {
                            if (!pOcd->isOcdActive(4100u)) {
                                if (pOcd->isOcdActive(4099u)) {
                                    mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                                } else {
                                    mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                                }
                            } else {
                                mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                            }
                        }
                    }
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            uDDOModel* pTgt = mpModel->getTarget();
            if (pTgt != nullptr) {
                if (pTgt->mIsHuman) {
                    cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                    if (pOcd != nullptr) {
                        if (!pOcd->isOcdActive(4100u)) {
                            if (pOcd->isOcdActive(4099u)) {
                                mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                            } else {
                                mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                            }
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    }
                }
            } else {
                mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        uDDOModel* pTgt = mpModel->getTarget();
        if (pTgt != nullptr) {
            if (pTgt->mIsHuman) {
                cpOcdCtrl* pOcd = pTgt->getOcdCtrlPtr();
                if (pOcd != nullptr) {
                    if (!pOcd->isOcdActive(4100u)) {
                        if (pOcd->isOcdActive(4099u)) {
                            mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                        } else {
                            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, 126u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                }
            }
        } else {
            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cHumanActOcdRescue::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActOcdRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActOcdRescue;
}

const MtDTI& cHumanActOnsenIn::getDTI() const {
    return cHumanActOnsenIn::DTI;
}

void cHumanActOnsenIn::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    u32 motNo = mpParam->getUParam0();
                    if (mpHuman->mSex != 0) {
                        mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    u32 motNo = mpParam->getUParam0();
                    if (mpHuman->mSex != 0) {
                        mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
                    } else {
                        mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
                    }
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                u32 motNo = mpParam->getUParam0();
                if (mpHuman->mSex != 0) {
                    mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
                } else {
                    mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
                }
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            u32 motNo = mpParam->getUParam0();
            if (mpHuman->mSex != 0) {
                mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
            } else {
                mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
            }
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        u32 motNo = mpParam->getUParam0();
        if (mpHuman->mSex != 0) {
            mpHuman->setDDOMotion(MOT_BASE, motNo + 3u, true, 1u, -1.0f, 0.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, motNo, true, 1u, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cHumanActOnsenIn::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            u32 motNo = mpParam->getUParam0();
            if (mpHuman->mSex != 0) {
                motNo += 4;
            } else {
                motNo += 1;
            }
            mpHuman->setDDOMotion(MOT_BASE, motNo, true, 0, -1.0f, 0.0f, 1.0f);
            if (mpHuman->getStateActionPtr() != nullptr) {
                cStateActSittingChair* pState = static_cast<cStateActSittingChair*>(mpHuman->getStateActionPtr()->mpCurrentState);
                if (pState != nullptr) {
                    pState->setKeyCommad();
                }
            }
            mRno0++;
        }
    }
}

MtObject* cHumanActOnsenIn::MyDTI::newInstance() const {
    return new (16u) cHumanActOnsenIn;
}

const MtDTI& cHumanActPawnFollowWarp::getDTI() const {
    return cHumanActPawnFollowWarp::DTI;
}

void cHumanActPawnFollowWarp::init() {
    this->cHumanActBase::init();
}

void cHumanActPawnFollowWarp::move() {
    // workaround
    extern void recoverAIPawnNoFollowOcd(uDDOModel & target);
    cHumanActBase::move();
    uDDOModel* p_owner = mpModel;
    if (p_owner != nullptr) {
        if (p_owner->isPawn()) {
            uPawn* p_pw(static_cast<uPawn*>(p_owner));
            sAIPawnSys::getInstance()->createPawnWarpEpv(p_pw, p_pw->getWarpBeforeOfsPos());
            sAIPawnSys::getInstance()->createPawnWarpEpv(p_pw, p_pw->getWorldPos());
            recoverAIPawnNoFollowOcd(*p_pw);
        }
    }
    setEndActNoSendOcdBadStatus();
}

MtObject* cHumanActPawnFollowWarp::MyDTI::newInstance() const {
    return new (16u) cHumanActPawnFollowWarp;
}

const MtDTI& cHumanActPawnPartyIn::getDTI() const {
    return cHumanActPawnPartyIn::DTI;
}

void cHumanActPawnPartyIn::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    uHuman* p_hm = mpHuman;
    mVisible = static_cast<bool>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p_hm) + 16)) >> 14) & 1u);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p_hm) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(p_hm) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        p_hm->callbackChangeVisibleTrueToFalse();
    }
    if (!p_hm->uDDOModel::mIsPawn) {
        return;
    }
    cpMotionSe* p_mot_se = p_hm->mpMotionSe;
    if (p_mot_se == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(p_mot_se) + 447) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(p_mot_se) + 447)) | 48;
}

__attribute__((weak)) void cHumanActPawnPartyIn::move() {
    DDON_STUB("cHumanActPawnPartyIn::move")
    /* stub */
}

__attribute__((weak)) void cHumanActPawnPartyIn::final() {
    DDON_STUB("cHumanActPawnPartyIn::final")
    /* stub */
}

MtObject* cHumanActPawnPartyIn::MyDTI::newInstance() const {
    return new (16u) cHumanActPawnPartyIn;
}

const MtDTI& cHumanActPawnTalk::getDTI() const {
    return cHumanActPawnTalk::DTI;
}

void cHumanActPawnTalk::init() {
    this->cHumanActBase::init();
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        mpHuman->setDrawingSword(false);
        this->cAction::mRno0 = 0;
    } else {
        this->cAction::mRno0 = 1;
    }
    if (mpHuman->mpMotionSe == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman->mpMotionSe) + 447) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpHuman->mpMotionSe) + 447)) | 48;
}

__attribute__((weak)) void cHumanActPawnTalk::move() {
    DDON_STUB("cHumanActPawnTalk::move")
    /* stub */
}

void cHumanActPawnTalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mpMotionSe->clearSeqFilter();
}

MtObject* cHumanActPawnTalk::MyDTI::newInstance() const {
    return new (16u) cHumanActPawnTalk;
}

const MtDTI& cHumanActPutLever::getDTI() const {
    return cHumanActPutLever::DTI;
}

__attribute__((weak)) void cHumanActPutLever::init() {
    DDON_STUB("cHumanActPutLever::init")
    /* stub */
}

__attribute__((weak)) void cHumanActPutLever::move() {
    DDON_STUB("cHumanActPutLever::move")
    /* stub */
}

__attribute__((weak)) void cHumanActPutLever::final() {
    DDON_STUB("cHumanActPutLever::final")
    /* stub */
}

MtObject* cHumanActPutLever::MyDTI::newInstance() const {
    return new (16u) cHumanActPutLever;
}

const MtDTI& cHumanActReceiveErosionRescue::getDTI() const {
    return cHumanActReceiveErosionRescue::DTI;
}

void cHumanActReceiveErosionRescue::preInit() {
    this->cAction::preInit();
    uHuman* pHu = static_cast<uHuman*>(mpModel);
    if (pHu == nullptr) {
        return;
    }
    if (!pHu->uDDOModel::mIsHuman) {
        return;
    }
    pHu->mIsReceiveErosionRescue = true;
    pHu->setupErosionRescue();
}

void cHumanActReceiveErosionRescue::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 136u, false, 0u, -1.0f, 0.0f, 1.0f);
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            static_cast<sGUIExt*>(sGUI::getInstance())->startTextHud(60u, 0xFFFFFFFFu);
        }
    }
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
}

__attribute__((weak)) void cHumanActReceiveErosionRescue::move() {
    DDON_STUB("cHumanActReceiveErosionRescue::move")
    /* stub */
}

void cHumanActReceiveErosionRescue::final() {
    cHumanActBase::final();
    mpHuman->recoverCommandTblList();
    if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        if (mpHuman->getTouchType() == nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
            mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
        }
    }
    if (mpModel->isMyPlayer()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->endTextHud();
    }
}

MtObject* cHumanActReceiveErosionRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActReceiveErosionRescue;
}

const MtDTI& cHumanActReceiveErosionRescueEnd::getDTI() const {
    return cHumanActReceiveErosionRescueEnd::DTI;
}

void cHumanActReceiveErosionRescueEnd::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    if (mpActMgr->getActionNo() == 393) {
        mpModel->setDDOMotion(MOT_BASE, 341u, false, 0u, -1.0f, 0.0f, 1.0f);
    } else {
        mpModel->setDDOMotion(MOT_BASE, 48u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    mpHuman->mIsReceiveErosionRescue = false;
}

void cHumanActReceiveErosionRescueEnd::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActReceiveErosionRescueEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActReceiveErosionRescueEnd;
}

const MtDTI& cHumanActRescue::getDTI() const {
    return cHumanActRescue::DTI;
}

__attribute__((weak)) void cHumanActRescue::init() {
    DDON_STUB("cHumanActRescue::init")
    /* stub */
}

__attribute__((weak)) void cHumanActRescue::move() {
    DDON_STUB("cHumanActRescue::move")
    /* stub */
}

void cHumanActRescue::final() {
    cHumanActBase::final();
    u32 actNo = mpActMgr->getRequestActionNo();
    if (actNo != nHuman::ACT_RESCUE && actNo != nHuman::ACT_RESCUE_ADD) {
        mpHuman->setTarget(nullptr);
    }
    mpHuman->setIsRescuing(false);
}

__attribute__((weak)) void cHumanActRescue::progRescueSucceed() {
    DDON_STUB("cHumanActRescue::progRescueSucceed")
    /* stub */
}

MtObject* cHumanActRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActRescue;
}

const MtDTI& cHumanActRescueEnd::getDTI() const {
    return cHumanActRescueEnd::DTI;
}

void cHumanActRescueEnd::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, static_cast<u32>(mpHuman->mMotion[0].mMotionNo + 1), true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActRescueEnd::move() {
    cHumanActBase::move();
    mpModel->mObjStatus = 1;
    mpModel->mVelocity = MtVector3::Zero;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActRescueEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActRescueEnd;
}

const MtDTI& cHumanActRun::getDTI() const {
    return cHumanActRun::DTI;
}

void cHumanActRun::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mIsRight = false;
    mIsRight = mpHuman->getForwardLeg();
    if (!mpHuman->isMaster()) {
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            u32 oldAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if ((oldAct - 3u) > 1u) {
                mpHuman->getSlavePtr()->mIsFirstMove = false;
            }
            if (static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isField()) {
                    f32 t2 = mpHuman->getComAdjustParam(27u);
                    if (mpHuman->isClosePosCheck()) {
                        f32 t3 = mpHuman->getComAdjustParam(82u);
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        mIsOldHura = false;
                    } else {
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
                        mIsOldHura = false;
                    }
                } else {
                    f32 t2 = mpHuman->getComAdjustParam(28u);
                    if (mpHuman->isClosePosCheck()) {
                        f32 t3 = mpHuman->getComAdjustParam(82u);
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                        mIsOldHura = false;
                    } else {
                        mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                        mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
                        mIsOldHura = false;
                    }
                }
            } else {
                f32 t2 = mpHuman->getComAdjustParam(26u);
                if (mpHuman->isClosePosCheck()) {
                    f32 t3 = mpHuman->getComAdjustParam(82u);
                    mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t3;
                    mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t3;
                    mIsOldHura = false;
                } else {
                    mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                    mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
                    mIsOldHura = false;
                }
            }
        } else {
            mIsOldHura = false;
        }
    } else {
        mIsOldHura = false;
    }
}

__attribute__((weak)) void cHumanActRun::move() {
    DDON_STUB("cHumanActRun::move")
    /* stub */
}

void cHumanActRun::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    if (mpHuman->mTouchType != nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
        return;
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
}

MtObject* cHumanActRun::MyDTI::newInstance() const {
    return new (16u) cHumanActRun;
}

const MtDTI& cHumanActSetMotion::getDTI() const {
    return cHumanActSetMotion::DTI;
}

void cHumanActSetMotion::init() {
    this->cHumanActBase::init();
    unsigned int t0 = mpModel->getActMgrPtr()->mActExParam.mUParam[2];
    unsigned int t1 = mpModel->getActMgrPtr()->mActExParam.mUParam[1];
    if (nNpc::getBankFromMotionNo(mpModel->getActMgrPtr()->mActExParam.mUParam[0]) == 3072) {
        mpModel->setDDOMotion(MOT_BLEND3, mpModel->mGuardComponent.mpActMgr->mActExParam.mUParam[0], true, t1 | ((t0 * 4u) & 4u), mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[0], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[1], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[2]);
    } else {
        mpModel->setDDOMotion(MOT_BASE, mpModel->mGuardComponent.mpActMgr->mActExParam.mUParam[0], true, t1 | ((t0 * 4u) & 4u), mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[0], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[1], mpModel->mGuardComponent.mpActMgr->mActExParam.mFParam[2]);
    }
    if (mpModel->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t2 = mpModel->mComponentMgr.getRootComponent()->find(cpFsmCtrl::DTI, true, true);
    if (t2 == nullptr) {
        return;
    }
    cpFsmCtrl* pFsmCtl = static_cast<cpFsmCtrl*>(t2);
    if (pFsmCtl->isUseFingerMotion()) {
        mpModel->setDDOMotion(MOT_BLEND3, pFsmCtl->getFingerMotionNo() + 3072u, true, 0u, pFsmCtl->getFingerHokan(), 0.0f, pFsmCtl->getFingerSpeed());
        pFsmCtl->mIsFingerMotion = false;
        pFsmCtl->mFingerMotNo = 0;
        pFsmCtl->mFingerHokan = 0.0f;
        pFsmCtl->mFingerSpeed = 0.0f;
    }
    if (pFsmCtl->mIsSetVelocity) {
        mpModel->mVelocity.x = pFsmCtl->mVelocity.x;
        mpModel->mVelocity.y = pFsmCtl->mVelocity.y;
        mpModel->mVelocity.z = pFsmCtl->mVelocity.z;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = pFsmCtl->mAcceleration.x;
        mpModel->mAcceleration.y = pFsmCtl->mAcceleration.y;
        mpModel->mAcceleration.z = pFsmCtl->mAcceleration.z;
    } else {
        mpModel->mVelocity.x = MtVector3::Zero.x;
        mpModel->mVelocity.y = MtVector3::Zero.y;
        mpModel->mVelocity.z = MtVector3::Zero.z;
        mpModel->mVelocity.pad_ = 0.0f;
        const f32 t3 = MtVector3::AxisY.y;
        const f32 t4 = MtVector3::AxisY.z;
        mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mAcceleration.y = -10.0f * t3;
        mpModel->mAcceleration.z = -10.0f * t4;
    }
    mpModel->mAcceleration.pad_ = 0.0f;
}

__attribute__((weak)) void cHumanActSetMotion::move() {
    DDON_STUB("cHumanActSetMotion::move")
    /* stub */
}

void cHumanActSetMotion::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSetMotion::MyDTI::newInstance() const {
    return new (16u) cHumanActSetMotion;
}

const MtDTI& cHumanActSetNpcMotMyRoom::getDTI() const {
    return cHumanActSetNpcMotMyRoom::DTI;
}

u32 cHumanActSetNpcMotMyRoom::getEmotion() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[3];
}

void cHumanActSetNpcMotMyRoom::setNextMotion() {
    mIsCancel = true;
}

__attribute__((weak)) void cHumanActSetNpcMotMyRoom::init() {
    DDON_STUB("cHumanActSetNpcMotMyRoom::init")
    /* stub */
}

__attribute__((weak)) void cHumanActSetNpcMotMyRoom::move() {
    DDON_STUB("cHumanActSetNpcMotMyRoom::move")
    /* stub */
}

void cHumanActSetNpcMotMyRoom::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSetNpcMotMyRoom::MyDTI::newInstance() const {
    return new (16u) cHumanActSetNpcMotMyRoom;
}

const MtDTI& cHumanActSetNpcMotion::getDTI() const {
    return cHumanActSetNpcMotion::DTI;
}

u32 cHumanActSetNpcMotion::getCategory() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[0] - 1u;
}

u32 cHumanActSetNpcMotion::getMotionNo() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[1];
}

__attribute__((weak)) void cHumanActSetNpcMotion::init() {
    DDON_STUB("cHumanActSetNpcMotion::init")
    /* stub */
}

__attribute__((weak)) void cHumanActSetNpcMotion::move() {
    DDON_STUB("cHumanActSetNpcMotion::move")
    /* stub */
}

void cHumanActSetNpcMotion::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSetNpcMotion::MyDTI::newInstance() const {
    return new (16u) cHumanActSetNpcMotion;
}

const MtDTI& cHumanActShrink::getDTI() const {
    return cHumanActShrink::DTI;
}

__attribute__((weak)) void cHumanActShrink::init() {
    DDON_STUB("cHumanActShrink::init")
    /* stub */
}

__attribute__((weak)) void cHumanActShrink::move() {
    DDON_STUB("cHumanActShrink::move")
    /* stub */
}

void cHumanActShrink::final() {
    mpHuman->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::STAMINA_GUARD_BREAK);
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
    this->cAction::final();
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    f32 t4 = t3->getComAdjustParam(1u);
    t3->setDefaultRotateSpeed(0.017453294f * t4);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActShrink::MyDTI::newInstance() const {
    return new (16u) cHumanActShrink;
}

const MtDTI& cHumanActShrinkAir::getDTI() const {
    return cHumanActShrinkAir::DTI;
}

__attribute__((weak)) void cHumanActShrinkAir::init() {
    DDON_STUB("cHumanActShrinkAir::init")
    /* stub */
}

void cHumanActShrinkAir::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 14;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
            mpModel->setDDOMotion(MOT_BASE, 266, true, 0, -1.0f, 0.0f, 1.0f);
        }
    }
}

void cHumanActShrinkAir::final() {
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
    this->cAction::final();
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    f32 t4 = t3->getComAdjustParam(1u);
    t3->setDefaultRotateSpeed(0.017453294f * t4);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActShrinkAir::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkAir;
}

const MtDTI& cHumanActShrinkBase::getDTI() const {
    return cHumanActShrinkBase::DTI;
}

void cHumanActShrinkBase::preInit() {
    mpModel->mpRotateCtrl->mInterMode = cpRotateCtrl::INTER_MODE_GAME_DELTATIME;
}

MtObject* cHumanActShrinkBase::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkBase;
}

const MtDTI& cHumanActShrinkLadder::getDTI() const {
    return cHumanActShrinkLadder::DTI;
}

__attribute__((weak)) void cHumanActShrinkLadder::init() {
    DDON_STUB("cHumanActShrinkLadder::init")
    /* stub */
}

void cHumanActShrinkLadder::move() {
    if (mIsClimb) {
        mpModel->mObjStatus |= 32;
    }
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x1000004;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActShrinkLadder::final() {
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
    mpHuman->mPos.x = mLastPos.x;
    mpHuman->mPos.y = mLastPos.y;
    mpHuman->mPos.z = mLastPos.z;
    mpHuman->mPos.pad_ = 0.0f;
    this->cAction::final();
    uHuman* t3 = mpHuman;
    if (t3 == nullptr) {
        return;
    }
    f32 t4 = t3->getComAdjustParam(1u);
    t3->setDefaultRotateSpeed(0.017453294f * t4);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActShrinkLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkLadder;
}

const MtDTI& cHumanActShrinkLanding::getDTI() const {
    return cHumanActShrinkLanding::DTI;
}

__attribute__((weak)) void cHumanActShrinkLanding::init() {
    DDON_STUB("cHumanActShrinkLanding::init")
    /* stub */
}

void cHumanActShrinkLanding::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActShrinkLanding::MyDTI::newInstance() const {
    return new (16u) cHumanActShrinkLanding;
}

const MtDTI& cHumanActSitChairBegin::getDTI() const {
    return cHumanActSitChairBegin::DTI;
}

void cHumanActSitChairBegin::preInit() {
    this->cAction::preInit();
    if (!mpModel->isMaster()) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
}

__attribute__((weak)) void cHumanActSitChairBegin::init() {
    DDON_STUB("cHumanActSitChairBegin::init")
    /* stub */
}

__attribute__((weak)) void cHumanActSitChairBegin::move() {
    DDON_STUB("cHumanActSitChairBegin::move")
    /* stub */
}

void cHumanActSitChairBegin::final() {
    this->cHumanActTouchActBase::final();
    mpHuman->recoverCommandTblList();
    mpHuman->mOldPos.x = mpHuman->mPos.x;
    mpHuman->mOldPos.y = mpHuman->mPos.y + 15.0f;
    mpHuman->mOldPos.z = mpHuman->mPos.z;
    mpHuman->mOldPos.pad_ = 0.0f;
    mpHuman->getScrCollisionPtr()->mIsSleep = false;
    mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
}

MtObject* cHumanActSitChairBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActSitChairBegin;
}

const MtDTI& cHumanActSitChairSuccess::getDTI() const {
    return cHumanActSitChairSuccess::DTI;
}

void cHumanActSitChairSuccess::init() {
    cHumanActTouchAct::init();
    u32 motNo = nHuman::MOT_SIT_CHAIR_BEGIN;
    if (mpHuman->getSex() != 0) {
        motNo = nHuman::MOT_SIT_CHAIR_BEGIN_WO;
    }
    mpHuman->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt != nullptr) {
        mpHuman->setFinalDir(MtVector3(pTgt->getWorldMatrix(-1).m[2].normalize()), -1.0f);
        mSitStartPosY = pTgt->mPos.y;
    } else {
        mSitStartPosY = mpHuman->mPos.y;
    }
    mpHuman->getScrCollisionPtr()->setSleep(true);
    mpHuman->getScrCollisionPtr()->onFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
}

void cHumanActSitChairSuccess::move() {
    this->cHumanActTouchAct::move();
    f32 t0 = mpHuman->mMotion[0].getFrame();
    f32 t1 = mpHuman->mMotion[0].getFrameMax();
    f32 t2 = mpHuman->mPos.x;
    f32 t3 = mpHuman->mPos.z;
    f32 t4 = mpHuman->getHeightScaleRate();
    f32 t5 = mSitStartPosY;
    mpHuman->mPos.x = t2;
    mpHuman->mPos.y = t5 + ((-10.0f * t4) * (!((t0 / (t1 * 0.5f)) > 1.0f) ? (t0 / (t1 * 0.5f)) : 1.0f));
    mpHuman->mPos.z = t3;
    mpHuman->mPos.pad_ = 0.0f;
}

void cHumanActSitChairSuccess::final() {
    this->cHumanActTouchActBase::final();
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mpModItem != nullptr) {
        mpModItem->kill();
        mpModItem = nullptr;
        u32 t0 = mpActMgr->getActionNo();
        uHuman* t1 = mpHuman;
        f32 t2 = t1->mPos.x;
        if ((t0 - 219u) <= 2u) {
            f32 t3 = t1->mPos.z;
            t1->mOldPos.x = t2;
            t1->mOldPos.y = t1->mPos.y + 20.0f;
            t1->mOldPos.z = t3;
            t1->mOldPos.pad_ = 0.0f;
            t1->getScrCollisionPtr()->mIsSleep = false;
            t1->getScrCollisionPtr()->mFlag = t1->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t3;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        } else {
            f32 t4 = t1->mPos.z;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t4;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        }
    } else {
        u32 t0 = mpActMgr->getActionNo();
        uHuman* t1 = mpHuman;
        f32 t2 = t1->mPos.x;
        if ((t0 - 219u) <= 2u) {
            f32 t3 = t1->mPos.z;
            t1->mOldPos.x = t2;
            t1->mOldPos.y = t1->mPos.y + 20.0f;
            t1->mOldPos.z = t3;
            t1->mOldPos.pad_ = 0.0f;
            t1->getScrCollisionPtr()->mIsSleep = false;
            t1->getScrCollisionPtr()->mFlag = t1->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t3;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        } else {
            f32 t4 = t1->mPos.z;
            f32 t5 = t1->getHeightScaleRate();
            f32 t6 = mSitStartPosY;
            mpHuman->mPos.x = t2;
            mpHuman->mPos.y = t6 + (-10.0f * t5);
            mpHuman->mPos.z = t4;
            mpHuman->mPos.pad_ = 0.0f;
            mpHuman->getScrCollisionPtr()->mIsSleep = false;
            mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
        }
    }
}

MtObject* cHumanActSitChairSuccess::MyDTI::newInstance() const {
    return new (16u) cHumanActSitChairSuccess;
}

const MtDTI& cHumanActSleep::getDTI() const {
    return cHumanActSleep::DTI;
}

void cHumanActSleep::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 320u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->getActionRequestPtr()->mFallAction = 26;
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
}

void cHumanActSleep::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 0x10000205;
    if (!mpHuman->getOcdCtrlPtr()->isOcdActive(4099)) {
        endAction();
    }
}

void cHumanActSleep::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSleep::MyDTI::newInstance() const {
    return new (16u) cHumanActSleep;
}

const MtDTI& cHumanActSlideLadder::getDTI() const {
    return cHumanActSlideLadder::DTI;
}

__attribute__((weak)) void cHumanActSlideLadder::init() {
    DDON_STUB("cHumanActSlideLadder::init")
    /* stub */
}

void cHumanActSlideLadder::move() {
    mpHuman->mObjStatus |= 32;
    cHumanActBase::move();
    mJumpParamCtrl.updateParam(mpHuman);
}

void cHumanActSlideLadder::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSlideLadder::MyDTI::newInstance() const {
    return new (16u) cHumanActSlideLadder;
}

const MtDTI& cHumanActSlideLadderEnd::getDTI() const {
    return cHumanActSlideLadderEnd::DTI;
}

void cHumanActSlideLadderEnd::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration = MtVector3::Zero;
    mpHuman->setDDOMotion(MOT_BASE, 121u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActSlideLadderEnd::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        mpHuman->getActionRequestPtr()->mEndAction = 0;
        endAction();
    }
}

void cHumanActSlideLadderEnd::final() {
    mpHuman->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSlideLadderEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActSlideLadderEnd;
}

const MtDTI& cHumanActSlipSlope::getDTI() const {
    return cHumanActSlipSlope::DTI;
}

void cHumanActSlipSlope::init() {
    cHumanActBase::init();
    mpHuman->setIsAgainDash(false);
    mpHuman->setSlipSlope(true);
    if (mpHuman->getScrCollisionPtr() != nullptr) {
        mpHuman->getScrCollisionPtr()->onFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
    }
    u32 paramNo = mpActMgr->getActParam()->getParam0();
    if (paramNo != 0) {
        mAjpSpeedIndex = 87;
        mAjpAccelIndex = 86;
        mAjpSpeedMaxIndex = 88;
        mAjpAdjustMoveIndex = 89;
    } else {
        mAjpSpeedIndex = 40;
        mAjpAccelIndex = 39;
        mAjpSpeedMaxIndex = 41;
        mAjpAdjustMoveIndex = 42;
    }
    mVel = MtVector3::AxisY * mpHuman->getComAdjustParam(mAjpSpeedIndex);
    mAcc = MtVector3::AxisY * mpHuman->getComAdjustParam(mAjpAccelIndex);
    mpHuman->setVelocity(MtVector3::Zero);
    mpHuman->setAcceleration(MtVector3::Zero);
    mDstQuat = mpHuman->getQuat();
    u32 motNo = mpHuman->convertJobCommonMotion(nHuman::MOT_SLIP_SLOPE_START, true);
    mpHuman->setDDOMotion(motNo, true, 1, -1.0f, 0.0f, 1.0f);
    mRno = 0;
    mLowestPosY = mpHuman->getPos().y;
    mLowestPosYCount = 0.0f;
}

__attribute__((weak)) void cHumanActSlipSlope::move() {
    DDON_STUB("cHumanActSlipSlope::move")
    /* stub */
}

void cHumanActSlipSlope::moveAfter() {
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mLowestPosY > mpHuman->mPos.y) {
        mLowestPosY = mpHuman->mPos.y;
        mLowestPosYCount = 0.0f;
    } else {
        mLowestPosYCount = mpHuman->getDeltaTime() + mLowestPosYCount;
        if (mLowestPosYCount >= 30.0f) {
            endAction();
        }
    }
}

void cHumanActSlipSlope::final() {
    cHumanActBase::final();
    mpHuman->setVelocity(mVel);
    if (mpHuman->getScrCollisionPtr() != nullptr) {
        mpHuman->getScrCollisionPtr()->offFlag(cpScrCollision::FLAG_NO_GROUND_ADJUST);
    }
}

MtObject* cHumanActSlipSlope::MyDTI::newInstance() const {
    return new (16u) cHumanActSlipSlope;
}

const MtDTI& cHumanActSlipSlopeEnd::getDTI() const {
    return cHumanActSlipSlopeEnd::DTI;
}

void cHumanActSlipSlopeEnd::init() {
    uDDOModel* t0 = mpModel;
    f32 t1 = t0->mVelocity.x;
    mVel.x = t1;
    f32 t2 = t0->mVelocity.y;
    mVel.y = t2;
    f32 t3 = t0->mVelocity.z;
    mVel.z = t3;
    mVel.pad_ = 0.0f;
    this->cHumanActBase::init();
    cpActionManager* t5 = mpActMgr;
    const cActParam* t6 = t5->getActParam();
    const u32 t8 = t6->mParam0;
    if (t8 != 0) {
        mAjpDamping = 90;
        uHuman* t9 = mpHuman;
        u32 motNo = t9->convertJobCommonMotion(65u, true);
        uHuman* t10 = mpHuman;
        float t11 = -1.0f;
        float t12 = 1.0f;
        t10->setDDOMotion(MOT_BASE, motNo, true, 0u, t11, 0.0f, t12);
        uHuman* t13 = mpHuman;
        f32 t14 = mVel.x;
        t13->mVelocity.x = t14;
        f32 t15 = mVel.y;
        t13->mVelocity.y = t15;
        f32 t16 = mVel.z;
    } else {
        mAjpDamping = 43;
        uHuman* t9 = mpHuman;
        u32 motNo = t9->convertJobCommonMotion(65u, true);
        uHuman* t10 = mpHuman;
        float t11 = -1.0f;
        float t12 = 1.0f;
        t10->setDDOMotion(MOT_BASE, motNo, true, 0u, t11, 0.0f, t12);
        uHuman* t13 = mpHuman;
        f32 t14 = mVel.x;
        t13->mVelocity.x = t14;
        f32 t15 = mVel.y;
        t13->mVelocity.y = t15;
        f32 t16 = mVel.z;
    }
    mpHuman->mVelocity.z = mVel.z;
    mpHuman->mVelocity.pad_ = 0.0f;
}

void cHumanActSlipSlopeEnd::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
    f32 damping = mpHuman->getComAdjustParam(mAjpDamping);
    mpHuman->mVelocity = nDDOMath::accelerateXZ(mpHuman->mVelocity, damping * mpHuman->getDeltaTime());
}

void cHumanActSlipSlopeEnd::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSlipSlopeEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActSlipSlopeEnd;
}

const MtDTI& cHumanActSpread::getDTI() const {
    return cHumanActSpread::DTI;
}

void cHumanActSpread::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno = 0;
}

void cHumanActSpread::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
}

void cHumanActSpread::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActSpread::MyDTI::newInstance() const {
    return new (16u) cHumanActSpread;
}

const MtDTI& cHumanActSpreadRecovery::getDTI() const {
    return cHumanActSpreadRecovery::DTI;
}

void cHumanActSpreadRecovery::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 341u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActSpreadRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActSpreadRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActSpreadRecovery;
}

const MtDTI& cHumanActStaminaOutLand::getDTI() const {
    return cHumanActStaminaOutLand::DTI;
}

void cHumanActStaminaOutLand::init() {
    this->cHumanActBase::init();
    mTime = 0.0f;
    mpModel->setDDOMotion(MOT_BASE, 59u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mStaminaCtrl.mSleepRecover = true;
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 4) {
        return;
    }
    mpHuman->mpJob04->clearAllCircle();
}

void cHumanActStaminaOutLand::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    mpHuman->mStaminaCtrl.requestStopRecover();
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            if (mpHuman->isMaster()) {
                cContextPlayerInfo* pPlInfo = mpHuman->getContextPlayerInfo();
                if (pPlInfo != nullptr) {
                    if (pPlInfo->isStaminaEmpty()) {
                        mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_REFRESH_FROM_FOOTWORK);
                        mpHuman->getActionRequestPtr()->reqEndAction();
                    }
                }
            }
            endAction();
        }
    }
}

void cHumanActStaminaOutLand::final() {
    mpHuman->mStaminaCtrl.mSleepRecover = true;
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStaminaOutLand::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaOutLand;
}

const MtDTI& cHumanActStaminaOutWalk::getDTI() const {
    return cHumanActStaminaOutWalk::DTI;
}

void cHumanActStaminaOutWalk::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mOutTimer = 0.0f;
    uHuman* t2 = mpHuman;
    if (t2->mpContextPlayerInfo != nullptr) {
        if (t2->mpContextPlayerInfo->mCurrentJob_pri == 4) {
            t2->mpJob04->clearAllCircle();
            if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
                f32 t3 = mpHuman->mMotion[0].getFrame();
                u32 t4 = mpHuman->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, t3, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            } else {
                u32 t4 = mpHuman->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, 0.0f, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            }
        } else {
            if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
                f32 t3 = mpHuman->mMotion[0].getFrame();
                u32 t4 = t2->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, t3, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            } else {
                u32 t4 = t2->convertJobCommonMotion(45u, true);
                mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, 0.0f, 1.0f);
                f32 t5 = mpHuman->getComAdjustParam(51u);
                f32 t6 = mpHuman->getComAdjustParam(30u);
                mFinalSpeed = (t5 + t6) / 3.0f;
                mSpeed = mpHuman->getComAdjustParam(51u);
            }
        }
    } else {
        if (mpHuman->mMotion[0].mMotionNo != 0xFFFF) {
            f32 t3 = mpHuman->mMotion[0].getFrame();
            u32 t4 = t2->convertJobCommonMotion(45u, true);
            mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, t3, 1.0f);
            f32 t5 = mpHuman->getComAdjustParam(51u);
            f32 t6 = mpHuman->getComAdjustParam(30u);
            mFinalSpeed = (t5 + t6) / 3.0f;
            mSpeed = mpHuman->getComAdjustParam(51u);
        } else {
            u32 t4 = t2->convertJobCommonMotion(45u, true);
            mpModel->setDDOMotion(MOT_BASE, t4, true, 1u, -1.0f, 0.0f, 1.0f);
            f32 t5 = mpHuman->getComAdjustParam(51u);
            f32 t6 = mpHuman->getComAdjustParam(30u);
            mFinalSpeed = (t5 + t6) / 3.0f;
            mSpeed = mpHuman->getComAdjustParam(51u);
        }
    }
}

__attribute__((weak)) void cHumanActStaminaOutWalk::move() {
    DDON_STUB("cHumanActStaminaOutWalk::move")
    /* stub */
}

void cHumanActStaminaOutWalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStaminaOutWalk::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaOutWalk;
}

const MtDTI& cHumanActStaminaRecover::getDTI() const {
    return cHumanActStaminaRecover::DTI;
}

void cHumanActStaminaRecover::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 48u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->mStaminaCtrl.mSleepRecover = true;
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    const cContextPlayerInfo* pContextInfo = mpHuman->getContextPlayerInfo();
    if (pContextInfo == nullptr) {
        return;
    }
    s32 level;
    s32 param;
    if (!pContextInfo->checkAbility(nAbility::ABILITY_0218, level, param, 1u)) {
        return;
    }
    mpModel->setMotionSpeed(0u, static_cast<float>(param) / 100.0f);
}

void cHumanActStaminaRecover::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

void cHumanActStaminaRecover::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStaminaRecover::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaRecover;
}

const MtDTI& cHumanActStaminaRefresh::getDTI() const {
    return cHumanActStaminaRefresh::DTI;
}

void cHumanActStaminaRefresh::init() {
    cHumanActBase::init();
    mTime = 0.0f;
    mFlgUseStaminaItem = false;
    if (mpHuman != nullptr) {
        u32 motNo = mpHuman->convertJobCommonMotion(mpParam->getMotNo0(), true);
        mpModel->setDDOMotion(motNo, true, 0, -1.0f, 0.0f, 1.0f);
        if (mpHuman->mpKeyCommand != nullptr && mpHuman->mpKeyCommand->isActive()) {
            mpHuman->mpKeyCommand->setActiveCheckCommand(true, cpKeyCommand::CHECK_CMD_PRI_ACT);
        }
        mpHuman->getStaminaCtrl().requestExternalUpdate(1.0f, nStamina::TYPE_REAL, nStamina::TYPE_RECOVERY, nStamina::TYPE_ONE_TIME, 12, cStaminaCtrl::PRIO_MIN);
    }
    if (mpHuman != nullptr) {
        const cContextPlayerInfo* pContextInfo = mpHuman->getContextPlayerInfo();
        if (pContextInfo != nullptr) {
            s32 level;
            s32 param;
            if (pContextInfo->checkAbility(nAbility::ABILITY_0218, level, param, 0)) {
                mTime += param;
            }
        }
    }
    if (mpHuman != nullptr && mpHuman->getJob() == nHuman::JOB_ID_04) {
        mpHuman->mpJob04->clearAllCircle();
    }
}

void cHumanActStaminaRefresh::move() {
    cHumanActBase::move();
    u16 refreshTime = static_cast<u16>(mpHuman->getComAdjustParam(32));
    mpHuman->mObjStatus |= 1;
    if (mpHuman->isStopStaminaRecoverFlg()) {
        mpHuman->setStopStaminaRecoverFlg(false);
    }
    if (!mFlgUseStaminaItem) {
        mFlgUseStaminaItem = mpHuman->isUseStaminaItem();
    }
    switch (mRno0) {
    case 0:
        if (isActionMotionEnd(MOT_BASE)) {
            mRno0++;
        } else if (mpModel->isMaster()) {
            if (mFlgUseStaminaItem) {
                mRno0 = 2;
            }
        }
        break;
    case 1:
        mTime += mpHuman->getDeltaTime();
        if (mTime > refreshTime) {
            mRno0++;
        } else if (mpModel->isMaster()) {
            if (mFlgUseStaminaItem) {
                mRno0 = 2;
            }
        }
        break;
    case 2:
        mRno0++;
        if (mpHuman->getActionRequestPtr() != nullptr) {
            mpHuman->getActionRequestPtr()->setEndAction(nHuman::ACT_STAMINA_REFRESH_RCOVER);
            endAction();
        }
        break;
    }
}

void cHumanActStaminaRefresh::final() {
    if (mpHuman->isStopStaminaRecoverFlg()) {
        mpHuman->mStopStaminaRecoverFlg = false;
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    } else {
        this->cAction::final();
        uHuman* t0 = mpHuman;
        if (t0 != nullptr) {
            f32 t1 = t0->getComAdjustParam(1u);
            t0->setDefaultRotateSpeed(0.017453294f * t1);
            mpHuman->mIsBeforeAttackHit = false;
            mpHuman->mIsBeforeGuarded = false;
            mpHuman->mIsRecevedDamage = false;
            mpHuman->mCanNextCustmSkillLevel = false;
            if (mpHuman != nullptr) {
                mpHuman->mActionWorkFlag = false;
            }
        }
    }
}

MtObject* cHumanActStaminaRefresh::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaRefresh;
}

const MtDTI& cHumanActStaminaRescue::getDTI() const {
    return cHumanActStaminaRescue::DTI;
}

void cHumanActStaminaRescue::preInit() {
    this->cAction::preInit();
    if (mpModel->isMaster()) {
        if (mpModel->mIsHuman) {
            mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
        }
    }
    if (!mpModel->isMaster()) {
        return;
    }
    cContextInterface::setActFreeWork(mpModel->mContextInterface.mpContextInstance, mpModel->mContextInterface.mpContextCharacter, 0u);
}

void cHumanActStaminaRescue::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
            }
            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mpHuman->setDDOMotion(MOT_BASE, 125u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActStaminaRescue::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActStaminaRescue::MyDTI::newInstance() const {
    return new (16u) cHumanActStaminaRescue;
}

const MtDTI& cHumanActStone::getDTI() const {
    return cHumanActStone::DTI;
}

void cHumanActStone::preInit() {
    this->cHumanActBase::init();
    mpHuman->getActMgrPtr()->mReqPrio = nAction::PRIO_DMG_STONE_PL;
}

void cHumanActStone::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActStone::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
}

void cHumanActStone::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStone::MyDTI::newInstance() const {
    return new (16u) cHumanActStone;
}

const MtDTI& cHumanActStoneLost::getDTI() const {
    return cHumanActStoneLost::DTI;
}

void cHumanActStoneLost::init() {
    this->cHumanActBase::init();
    u32 motNo = mpHuman->getMotionNo(0u);
    f32 t0 = mpHuman->getMotionFrame(0u);
    mDrawMode = mpHuman->mDrawMode;
    if (mpActMgr->getActionNo() != 114) {
        if (mpActMgr->getActionNo() == 115) {
            mpHuman->requestVanishEffect(false);
            if (!mpHuman->isMaster()) {
                mpHuman->requestVanishEffect(true);
            }
            mpHuman->mDrawMode = 0;
            mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
        } else {
            mpHuman->setDDOMotion(MOT_BASE, (motNo == 0xFFFF) ? 1u : motNo, true, 0u, -1.0f, t0, 1.0f);
        }
    } else {
        mpHuman->requestVanishEffect(false);
        if (!mpHuman->isMaster()) {
            mpHuman->requestVanishEffect(true);
        }
        mpHuman->mDrawMode = 0;
        mpHuman->setDDOMotion(MOT_BASE, 303u, true, 0u, -1.0f, 30.0f, 1.0f);
    }
    mpModel->setMotionSpeed(0u, 0.0f);
    if ((mpHuman->uDDOModel::mUnitId & 72u) != 0) {
        mpHuman->setDeadEffect();
        mTimer = 0.0f;
        mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
        mpModel->getWorkRatePtr()->reUpdateRate();
        cpActionRequest* t1 = mpModel->getActionRequestPtr();
        t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
    } else {
        mTimer = 0.0f;
        mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
        mpModel->getWorkRatePtr()->reUpdateRate();
        cpActionRequest* t1 = mpModel->getActionRequestPtr();
        t1->mLandAction = mpHuman->getActMgrPtr()->getActionNo();
    }
}

void cHumanActStoneLost::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 513;
    mpHuman->updateDeadEffectPos();
    if (mRno0 == 0) {
        if (mpActMgr->getActionNo() == 114 || mpActMgr->getActionNo() == 115) {
            if (mTimer >= uHuman::mWarpDrawStartFrame) {
                mRno0 = 1;
                mpHuman->setDrawMode(mDrawMode);
                mpHuman->requestOutline(11);
            }
            mTimer += mpHuman->mDeltaTime;
        }
    }
}

void cHumanActStoneLost::final() {
    cHumanActBase::final();
    mpHuman->endDeadEffect();
}

MtObject* cHumanActStoneLost::MyDTI::newInstance() const {
    return new (16u) cHumanActStoneLost;
}

const MtDTI& cHumanActStoneRecovery::getDTI() const {
    return cHumanActStoneRecovery::DTI;
}

void cHumanActStoneRecovery::init() {
    cHumanActBase::init();
    mpModel->setDDOMotion(nHuman::MOT_REMOVE_RESTRICTION, true, 0, -1.0f, 0.0f, 1.0f);
    u32 actNo = mpActMgr->getActionNo();
    switch (actNo) {
    case nHuman::ACT_STONE_RECOVERY: {
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(sEffectExt::COMMON_EPV_TYPE_00);
        sEffectExt::EfcParam param;
        param.setParent(mpModel, -1);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 11, param, mpModel);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 276, mpModel, mpModel, 2);
        break;
    }
    case nHuman::ACT_GOLD_RECOVERY:
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 281, mpModel, mpModel, 2);
        break;
    }
    if (mpModel->mpDDMrlMgr != nullptr) {
        mpModel->mpDDMrlMgr->requestDefaultShader(0);
    }
}

void cHumanActStoneRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

void cHumanActStoneRecovery::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStoneRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActStoneRecovery;
}

const MtDTI& cHumanActStraightAutoRun::getDTI() const {
    return cHumanActStraightAutoRun::DTI;
}

void cHumanActStraightAutoRun::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    uHuman* t2 = mpHuman;
    t2->mVelocity.x = MtVector3::Zero.x;
    t2->mVelocity.y = MtVector3::Zero.y;
    t2->mVelocity.z = MtVector3::Zero.z;
    t2->mVelocity.pad_ = 0.0f;
    const f32 t3 = MtVector3::AxisY.y;
    const f32 t4 = MtVector3::AxisY.z;
    t2->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    t2->mAcceleration.y = -10.0f * t3;
    t2->mAcceleration.z = -10.0f * t4;
    t2->mAcceleration.pad_ = 0.0f;
    t2->setDefaultRotateSpeed(t2->getComAdjustParam(99u));
    if (!mpHuman->mAutoRunInfo.mIsActive) {
        mpHuman->setupStraightAutoRun();
    }
}

__attribute__((weak)) void cHumanActStraightAutoRun::move() {
    DDON_STUB("cHumanActStraightAutoRun::move")
    /* stub */
}

MtObject* cHumanActStraightAutoRun::MyDTI::newInstance() const {
    return new (16u) cHumanActStraightAutoRun;
}

const MtDTI& cHumanActStun::getDTI() const {
    return cHumanActStun::DTI;
}

void cHumanActStun::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 318u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActStun::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 5;
}

void cHumanActStun::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActStun::MyDTI::newInstance() const {
    return new (16u) cHumanActStun;
}

const MtDTI& cHumanActStunRecovery::getDTI() const {
    return cHumanActStunRecovery::DTI;
}

void cHumanActStunRecovery::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 319u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActStunRecovery::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endActionNoSend();
    }
}

MtObject* cHumanActStunRecovery::MyDTI::newInstance() const {
    return new (16u) cHumanActStunRecovery;
}

const MtDTI& cHumanActTouchAct::getDTI() const {
    return cHumanActTouchAct::DTI;
}

__attribute__((weak)) void cHumanActTouchAct::init() {
    DDON_STUB("cHumanActTouchAct::init")
    /* stub */
}

__attribute__((weak)) void cHumanActTouchAct::move() {
    DDON_STUB("cHumanActTouchAct::move")
    /* stub */
}

void cHumanActTouchAct::final() {
    this->cHumanActTouchActBase::final();
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mpModItem != nullptr) {
        mpModItem->kill();
        mpModItem = nullptr;
    }
    if ((mpActMgr->getActionNo() - 219u) <= 2u) {
        mpHuman->mOldPos.x = mpHuman->mPos.x;
        mpHuman->mOldPos.y = mpHuman->mPos.y + 20.0f;
        mpHuman->mOldPos.z = mpHuman->mPos.z;
        mpHuman->mOldPos.pad_ = 0.0f;
        mpHuman->getScrCollisionPtr()->mIsSleep = false;
        mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
    }
}

MtObject* cHumanActTouchAct::MyDTI::newInstance() const {
    return new (16u) cHumanActTouchAct;
}

const MtDTI& cHumanActTouchActBase::getDTI() const {
    return cHumanActTouchActBase::DTI;
}

void cHumanActTouchActBase::preInit() {
    this->cAction::preInit();
    if (!mpModel->isMaster()) {
        return;
    }
    if (!mpModel->mIsHuman) {
        return;
    }
    mpModel->setTarget(static_cast<uHuman*>(mpModel)->getLastTouchTarget());
}

void cHumanActTouchActBase::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 actNo = mpActMgr->getActionNo();
    if ((actNo - 208u) <= 31u) {
        if (((0x80003C03u >> ((actNo - 208u) & 31u)) & 1u) != 0) {
            uHuman* t0 = mpHuman;
            if (t0->isMaster()) {
                if (t0->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                }
            }
        }
    }
}

void cHumanActTouchActBase::final() {
    cHumanActBase::final();
    mpHuman->unLimitAutoRun();
    if (mpModel->isMaster() && mpModel->getTarget() != nullptr) {
        if (mpModel->getActionRequestPtr() != nullptr) {
            u32 nextAct = mpModel->getActMgrPtr()->getRequestActionNo();
            if (nextAct != nHuman::ACT_SIT_CHAIR_BEGIN && nextAct != nHuman::ACT_SIT_CHAIR_BEGIN_SUCCESS) {
                mpModel->setTarget(nullptr);
            }
        }
    }
    if (mpHuman->isMyPlayer()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isTouchActEnableMenu()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->offTouchActEnableMenu();
        }
    }
}

void cHumanActTouchActBase::endItemMode(bool& isRecoverKey) {
    if (!cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(2))) {
        return;
    }
    mIsItemEndMode = true;
    mpHuman->releaseItemModel();
    mpHuman->setDDOMotion(MOT_BASE, 572u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
    if (mpHuman->isMaster()) {
        mpHuman->offItemMode();
    }
    mpHuman->backupCommandTblList();
    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    isRecoverKey = false;
}

MtObject* cHumanActTouchActBase::MyDTI::newInstance() const {
    return new (16u) cHumanActTouchActBase;
}

const MtDTI& cHumanActTouchActLoop::getDTI() const {
    return cHumanActTouchActLoop::DTI;
}

__attribute__((weak)) void cHumanActTouchActLoop::init() {
    DDON_STUB("cHumanActTouchActLoop::init")
    /* stub */
}

void cHumanActTouchActLoop::move() {
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    if (mpHuman->isMyPlayer()) {
        if (mpActMgr->getActionNo() == nHuman::ACT_SIT_CHAIR_LOOP) {
            uPlayer* pPl = static_cast<uPlayer*>(mpHuman);
            pPl->setIsTargetIconOff(true);
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isMyRoomStage()) {
                static_cast<sCameraExt*>(sCamera::getInstance())->requestExGameCameraCmnActResource(117, mpHuman, false);
            }
        }
    }
    switch (mRno0) {
    case 0:
        if (!mIsItemEndMode) {
            if (mpHuman->getMotion(MOT_BASE)->getSequence(nHuman::SEQ_PAGE_SEQ_CNT) & (1 << nHuman::SEQ_SEQ_CNT1) || isActionMotionEnd(MOT_BASE)) {
                mpHuman->setDDOMotion(mpParam->getUParam0(), true, 1, -1.0f, 0.0f, 1.0f);
                mpHuman->setDrawingSword(false);
                mRno0++;
                mpHuman->recoverCommandTblList();
                mIsRecoverKey = true;
            }
        } else {
            if (isActionMotionEnd(MOT_BASE)) {
                mRno0++;
                mpHuman->setDDOMotion(mpParam->getUParam0(), true, 1, -1.0f, 0.0f, 1.0f);
                mpHuman->recoverCommandTblList();
                mIsRecoverKey = true;
            }
        }
        break;
    case 1:
        mpHuman->setIsOmTiming(true);
        mRno0++;
        break;
    }
}

void cHumanActTouchActLoop::final() {
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mpActMgr->getActionNo() == 220) {
        mpHuman->mOldPos.x = mpHuman->mPos.x;
        mpHuman->mOldPos.y = mpHuman->mPos.y + 20.0f;
        mpHuman->mOldPos.z = mpHuman->mPos.z;
        mpHuman->mOldPos.pad_ = 0.0f;
        mpHuman->getScrCollisionPtr()->mIsSleep = false;
        mpHuman->getScrCollisionPtr()->mFlag = mpHuman->getScrCollisionPtr()->mFlag & 0xFFFFFFFDu;
    }
    this->cHumanActTouchActBase::final();
}

MtObject* cHumanActTouchActLoop::MyDTI::newInstance() const {
    return new (16u) cHumanActTouchActLoop;
}

const MtDTI& cHumanActUkemi::getDTI() const {
    return cHumanActUkemi::DTI;
}

void cHumanActUkemi::init() {
    this->cHumanActBase::init();
    if (mpHuman->mpContextPlayerInfo != nullptr) {
        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri <= 10) {
            if (((1154u >> (mpHuman->mpContextPlayerInfo->mCurrentJob_pri & 31)) & 1u) != 0) {
                bool t0 = cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(1));
                if (mpHuman->mpContextPlayerInfo != nullptr) {
                    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 0) {
                        if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 0xFF) {
                            const f32 t1 = MtVector3::Zero.x;
                            mpModel->mAcceleration.x = t1;
                            const f32 t2 = MtVector3::Zero.y;
                            mpModel->mAcceleration.y = t2;
                            const f32 t3 = MtVector3::Zero.z;
                            mpModel->mAcceleration.z = t3;
                            mpModel->mAcceleration.pad_ = 0.0f;
                            mpModel->mVelocity.x = t1;
                            mpModel->mVelocity.y = t2;
                            mpModel->mVelocity.z = t3;
                            mpModel->mVelocity.pad_ = 0.0f;
                            mpModel->setDDOMotion(MOT_BASE, !t0 ? 24u : 792u, true, 0u, -1.0f, 0.0f, 1.0f);
                        } else {
                            const f32 t1 = MtVector3::Zero.x;
                            mpModel->mAcceleration.x = t1;
                            const f32 t2 = MtVector3::Zero.y;
                            mpModel->mAcceleration.y = t2;
                            const f32 t3 = MtVector3::Zero.z;
                            mpModel->mAcceleration.z = t3;
                            mpModel->mAcceleration.pad_ = 0.0f;
                            mpModel->mVelocity.x = t1;
                            mpModel->mVelocity.y = t2;
                            mpModel->mVelocity.z = t3;
                            mpModel->mVelocity.pad_ = 0.0f;
                            mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
                        }
                    } else {
                        const f32 t1 = MtVector3::Zero.x;
                        mpModel->mAcceleration.x = t1;
                        const f32 t2 = MtVector3::Zero.y;
                        mpModel->mAcceleration.y = t2;
                        const f32 t3 = MtVector3::Zero.z;
                        mpModel->mAcceleration.z = t3;
                        mpModel->mAcceleration.pad_ = 0.0f;
                        mpModel->mVelocity.x = t1;
                        mpModel->mVelocity.y = t2;
                        mpModel->mVelocity.z = t3;
                        mpModel->mVelocity.pad_ = 0.0f;
                        mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
                    }
                } else {
                    const f32 t1 = MtVector3::Zero.x;
                    mpModel->mAcceleration.x = t1;
                    const f32 t2 = MtVector3::Zero.y;
                    mpModel->mAcceleration.y = t2;
                    const f32 t3 = MtVector3::Zero.z;
                    mpModel->mAcceleration.z = t3;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mpModel->mVelocity.x = t1;
                    mpModel->mVelocity.y = t2;
                    mpModel->mVelocity.z = t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
                }
            } else {
                const f32 t4 = MtVector3::Zero.x;
                mpModel->mAcceleration.x = t4;
                const f32 t5 = MtVector3::Zero.y;
                mpModel->mAcceleration.y = t5;
                const f32 t6 = MtVector3::Zero.z;
                mpModel->mAcceleration.z = t6;
                mpModel->mAcceleration.pad_ = 0.0f;
                mpModel->mVelocity.x = t4;
                mpModel->mVelocity.y = t5;
                mpModel->mVelocity.z = t6;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
            }
        } else {
            const f32 t4 = MtVector3::Zero.x;
            mpModel->mAcceleration.x = t4;
            const f32 t5 = MtVector3::Zero.y;
            mpModel->mAcceleration.y = t5;
            const f32 t6 = MtVector3::Zero.z;
            mpModel->mAcceleration.z = t6;
            mpModel->mAcceleration.pad_ = 0.0f;
            mpModel->mVelocity.x = t4;
            mpModel->mVelocity.y = t5;
            mpModel->mVelocity.z = t6;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        const f32 t4 = MtVector3::Zero.x;
        mpModel->mAcceleration.x = t4;
        const f32 t5 = MtVector3::Zero.y;
        mpModel->mAcceleration.y = t5;
        const f32 t6 = MtVector3::Zero.z;
        mpModel->mAcceleration.z = t6;
        mpModel->mAcceleration.pad_ = 0.0f;
        mpModel->mVelocity.x = t4;
        mpModel->mVelocity.y = t5;
        mpModel->mVelocity.z = t6;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->setDDOMotion(MOT_BASE, 24u, true, 0u, -1.0f, 0.0f, 1.0f);
    }
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    s32 level;
    s32 param;
    if (!mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0019, level, param, 0u)) {
        return;
    }
    mpHuman->mInvincibleTime = static_cast<float>(param);
}

void cHumanActUkemi::move() {
    cHumanActBase::move();
    mpModel->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActUkemi::MyDTI::newInstance() const {
    return new (16u) cHumanActUkemi;
}

const MtDTI& cHumanActVerticalJump::getDTI() const {
    return cHumanActVerticalJump::DTI;
}

void cHumanActVerticalJump::init() {
    // Approximate from the ELF
    this->cHumanActJump::init();
    mIsVerticalJump = true;
    mBeginMotNo = nHuman::MOT_JUMP_BEGIN_VERTICAL;
    mLoopMotNo = nHuman::MOT_JUMP_LOOP_VERTICAL;
    bool t0 = cContextInterface::isCustomWork(mpHuman->mContextInterface.mpContextInstance, mpHuman->mContextInterface.mpContextCharacter, static_cast<u16>(1));
    uHuman* v0_1 = mpHuman;
    if (v0_1->mpContextPlayerInfo != nullptr) {
        if (v0_1->mpContextPlayerInfo->mCurrentJob_pri != 0) {
            if (v0_1->mpContextPlayerInfo->mCurrentJob_pri != 0xFF) {
                if (t0) {
                    nHuman::MOT_NO t1 = mBeginMotNo;
                    nHuman::MOT_NO v0_0;
                    if (static_cast<unsigned int>(t1 - 250) > 4) {
                        v0_0 = t1;
                    } else {
                        if (((25u >> (static_cast<unsigned int>(t1 - 250) & 31)) & 1u) == 0) {
                            v0_0 = t1;
                        } else {
                            mBeginMotNo = static_cast<nHuman::MOT_NO>(t1 - 250);
                            v0_0 = static_cast<nHuman::MOT_NO>(t1 - 250);
                        }
                    }
                    mBeginMotNo = static_cast<nHuman::MOT_NO>(v0_0 | 768);
                }
            }
        }
    }
    uHuman* v3_1;
    if (mLoopMotNo == nHuman::MOT_CATAPULT_JUMP_END) {
        v3_1 = v0_1;
    } else {
        bool t2 = cContextInterface::isCustomWork(v0_1->mContextInterface.mpContextInstance, v0_1->mContextInterface.mpContextCharacter, static_cast<u16>(1));
        uHuman* v2_1 = mpHuman;
        if (v2_1->mpContextPlayerInfo == nullptr) {
            v3_1 = v2_1;
        } else {
            if (v2_1->mpContextPlayerInfo->mCurrentJob_pri == 0) {
                v3_1 = v2_1;
            } else {
                if (v2_1->mpContextPlayerInfo->mCurrentJob_pri == 0xFF) {
                    v3_1 = v2_1;
                } else {
                    if (!t2) {
                        v3_1 = v2_1;
                    } else {
                        nHuman::MOT_NO t3 = mLoopMotNo;
                        nHuman::MOT_NO v2_0;
                        if (static_cast<unsigned int>(t3 - 250) > 4) {
                            v2_0 = t3;
                        } else {
                            if (((25u >> (static_cast<unsigned int>(t3 - 250) & 31)) & 1u) == 0) {
                                v2_0 = t3;
                            } else {
                                mLoopMotNo = static_cast<nHuman::MOT_NO>(t3 - 250);
                                v2_0 = static_cast<nHuman::MOT_NO>(t3 - 250);
                            }
                        }
                        mLoopMotNo = static_cast<nHuman::MOT_NO>(v2_0 | 768);
                        v3_1 = v2_1;
                    }
                }
            }
        }
    }
    if (v3_1->getActionRequestPtr() != nullptr) {
        v3_1->getActionRequestPtr()->mLandAction = 15;
    }
}

MtObject* cHumanActVerticalJump::MyDTI::newInstance() const {
    return new (16u) cHumanActVerticalJump;
}

const MtDTI& cHumanActWakeUp::getDTI() const {
    return cHumanActWakeUp::DTI;
}

void cHumanActWakeUp::init() {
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
    mpModel->setDDOMotion(MOT_BASE, 259u, true, 0u, -1.0f, 0.0f, 1.0f);
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpActMgr->getActionNoOld() != 179) {
        return;
    }
    mpHuman->mIsFixSafePos = true;
}

void cHumanActWakeUp::move() {
    mpModel->mObjStatus |= 1;
    cHumanActBase::move();
    if (isActionMotionEnd(MOT_BASE)) {
        setEndActNoSendOcdBadStatus();
    }
}

void cHumanActWakeUp::final() {
    cHumanActBase::final();
    if (!mpHuman->isHumanEnemy()) {
        mpHuman->setInvincibleTime(mpHuman->getComAdjustParam(104));
    }
    if (mpHuman->isMaster()) {
        mpHuman->offFixSafePos();
    }
}

MtObject* cHumanActWakeUp::MyDTI::newInstance() const {
    return new (16u) cHumanActWakeUp;
}

const MtDTI& cHumanActWalk::getDTI() const {
    return cHumanActWalk::DTI;
}

void cHumanActWalk::init() {
    this->cHumanActBase::init();
    mpModel->mVelocity.x = MtVector3::Zero.x;
    mpModel->mVelocity.y = MtVector3::Zero.y;
    mpModel->mVelocity.z = MtVector3::Zero.z;
    mpModel->mVelocity.pad_ = 0.0f;
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mAcceleration.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mAcceleration.y = -10.0f * t0;
    mpModel->mAcceleration.z = -10.0f * t1;
    mpModel->mAcceleration.pad_ = 0.0f;
    mIsRight = false;
    mIsRight = mpHuman->getForwardLeg();
    if (!mpHuman->isMaster()) {
        if (mpHuman->mGuardComponent.mpSlave != nullptr) {
            u32 oldAct = mpHuman->getActMgrPtr()->getActionNoOld();
            if ((oldAct - 3u) > 1u) {
                mpHuman->getSlavePtr()->mIsFirstMove = false;
            }
            if (mpHuman->isClosePosCheck()) {
                f32 t2 = mpHuman->getComAdjustParam(81u);
                mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
            } else {
                f32 t2 = mpHuman->getComAdjustParam(29u);
                mpHuman->getSlavePtr()->mMoveMaxSpeed = 1.5f * t2;
                mpHuman->getSlavePtr()->mMoveMinSpeed = 0.5f * t2;
            }
            mIsOldHura = false;
        } else {
            mIsOldHura = false;
        }
    } else {
        mIsOldHura = false;
    }
}

__attribute__((weak)) void cHumanActWalk::move() {
    DDON_STUB("cHumanActWalk::move")
    /* stub */
}

void cHumanActWalk::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    mpHuman->mActionWorkFlag = false;
    mpHuman->mIsDispErosionIcon = false;
    if (sArea::getInstance() == nullptr) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return;
    }
    if (mpHuman->mTouchType != nDDOModel::TOUCH_OCD_RESCUE_EROSION) {
        return;
    }
    mpHuman->clearTouchType(nDDOModel::TOUCH_OCD_RESCUE_EROSION);
}

MtObject* cHumanActWalk::MyDTI::newInstance() const {
    return new (16u) cHumanActWalk;
}

const MtDTI& cHumanActWallStop::getDTI() const {
    return cHumanActWallStop::DTI;
}

void cHumanActWallStop::init() {
    this->cHumanActBase::init();
    mpModel->setDDOMotion(MOT_BASE, 52u, true, 0u, -1.0f, 0.0f, 1.0f);
}

void cHumanActWallStop::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (isActionMotionEnd(MOT_BASE)) {
        endAction();
    }
}

MtObject* cHumanActWallStop::MyDTI::newInstance() const {
    return new (16u) cHumanActWallStop;
}

const MtDTI& cHumanActWarpBegin::getDTI() const {
    return cHumanActWarpBegin::DTI;
}

void cHumanActWarpBegin::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    mIsRecoverKey = true;
    mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    if (mpHuman->isBattleModel()) {
        mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
        this->cAction::mRno0 = 0;
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mIsRecoverKey = false;
    }
    mIsVisi = false;
    mEndTimer = 0;
    sShlManager::getInstance()->deleteShlFromOwner(static_cast<uDDOModel*>(mpHuman));
    mpHuman->mIsCanShlConst = false;
}

__attribute__((weak)) void cHumanActWarpBegin::move() {
    DDON_STUB("cHumanActWarpBegin::move")
    /* stub */
}

void cHumanActWarpBegin::final() {
    cHumanActBase::final();
    if (!mIsRecoverKey) {
        mpHuman->recoverCommandTblList();
    }
    if (mIsVisi) {
        mpHuman->setDrawMode(mMode);
        mpHuman->setIsTouchTypeNone(false);
        mpHuman->onDDOModelFlag(1);
        mpHuman->setIsForceEndTraceAutoRun(false);
    }
    mpHuman->onCanShlConst();
}

MtObject* cHumanActWarpBegin::MyDTI::newInstance() const {
    return new (16u) cHumanActWarpBegin;
}

const MtDTI& cHumanActWarpEnd::getDTI() const {
    return cHumanActWarpEnd::DTI;
}

void cHumanActWarpEnd::init() {
    this->cHumanActBase::init();
    const f32 t0 = MtVector3::AxisY.y;
    const f32 t1 = MtVector3::AxisY.z;
    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
    mpModel->mVelocity.y = -10.0f * t0;
    mpModel->mVelocity.z = -10.0f * t1;
    mpModel->mVelocity.pad_ = 0.0f;
    mpModel->mAcceleration.x = MtVector3::Zero.x;
    mpModel->mAcceleration.y = MtVector3::Zero.y;
    mpModel->mAcceleration.z = MtVector3::Zero.z;
    mpModel->mAcceleration.pad_ = 0.0f;
    const cActParam* pParam = mpModel->getActMgrPtr()->getActParam();
    if (pParam != nullptr) {
        mpModel->setDDOMotion(MOT_BASE, pParam->getParam0(), true, 4u, -1.0f, 0.0f, 1.0f);
    }
    this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
    if (!mpHuman->isBattleModel()) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
    this->cAction::mRno0 = 0;
}

__attribute__((weak)) void cHumanActWarpEnd::move() {
    DDON_STUB("cHumanActWarpEnd::move")
    /* stub */
}

void cHumanActWarpEnd::final() {
    mpModel->setTarget(static_cast<uDDOModel*>(nullptr));
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanActWarpEnd::MyDTI::newInstance() const {
    return new (16u) cHumanActWarpEnd;
}

const MtDTI& cHumanActWeatherForecast::getDTI() const {
    return cHumanActWeatherForecast::DTI;
}

void cHumanActWeatherForecast::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
            }
            mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mpHuman->setDDOMotion(MOT_BASE, mpParam->getUParam0(), true, 0u, -1.0f, 0.0f, 1.0f);
    }
}

void cHumanActWeatherForecast::move() {
    cHumanActBase::move();
    mpHuman->mObjStatus |= 1;
    if (mRno0 == 0) {
        if (isActionMotionEnd(MOT_BASE)) {
            u32 motNo = mpParam->getUParam0() + 1;
            mpHuman->setDDOMotion(MOT_BASE, motNo, true, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->setIsOmTiming(true);
            if (mpHuman->getStateActionPtr() != nullptr) {
                cStateActSittingChair* pState = static_cast<cStateActSittingChair*>(mpHuman->getStateActionPtr()->mpCurrentState);
                if (pState != nullptr) {
                    pState->setKeyCommad();
                }
            }
            mRno0++;
        }
    }
}

MtObject* cHumanActWeatherForecast::MyDTI::newInstance() const {
    return new (16u) cHumanActWeatherForecast;
}

const MtDTI& cHumanBathtubAction::getDTI() const {
    return cHumanBathtubAction::DTI;
}

void cHumanBathtubAction::init() {
    // Approximate from the ELF
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mMovePoint = mpHuman->getWorldPos();
                    mMovePointChap = mpHuman->getWorldPos();
                    mWalkMovePoint = mpHuman->getWorldPos();
                    mNowCount = 0;
                    StartPoint = mpModel->getWorldPos();
                    setFallAction(0xFFFFFFFFu);
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        mMovePoint = pTgt->getWorldPos();
                        mWalkMovePoint = pTgt->getWorldPos();
                        uHuman* t10 = mpHuman;
                        MtVector3 frame56(pTgt->getAngle());
                        t10->setFinalAngleY(frame56.y + 1.5707964f, -1.0f);
                        mIsChapChap = false;
                        mpHuman->backupCommandTblList();
                        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    } else {
                        mIsChapChap = false;
                        mpHuman->backupCommandTblList();
                        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    }
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mMovePoint = mpHuman->getWorldPos();
                    mMovePointChap = mpHuman->getWorldPos();
                    mWalkMovePoint = mpHuman->getWorldPos();
                    mNowCount = 0;
                    StartPoint = mpModel->getWorldPos();
                    setFallAction(0xFFFFFFFFu);
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        mMovePoint = pTgt->getWorldPos();
                        mWalkMovePoint = pTgt->getWorldPos();
                        uHuman* t10 = mpHuman;
                        MtVector3 frame56(pTgt->getAngle());
                        t10->setFinalAngleY(frame56.y + 1.5707964f, -1.0f);
                        mIsChapChap = false;
                        mpHuman->backupCommandTblList();
                        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    } else {
                        mIsChapChap = false;
                        mpHuman->backupCommandTblList();
                        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    }
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                mMovePoint = mpHuman->getWorldPos();
                mMovePointChap = mpHuman->getWorldPos();
                mWalkMovePoint = mpHuman->getWorldPos();
                mNowCount = 0;
                StartPoint = mpModel->getWorldPos();
                setFallAction(0xFFFFFFFFu);
                uDDOModel* pTgt = mpHuman->getTarget();
                if (pTgt != nullptr) {
                    mMovePoint = pTgt->getWorldPos();
                    mWalkMovePoint = pTgt->getWorldPos();
                    uHuman* t10 = mpHuman;
                    MtVector3 frame56(pTgt->getAngle());
                    t10->setFinalAngleY(frame56.y + 1.5707964f, -1.0f);
                    mIsChapChap = false;
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                } else {
                    mIsChapChap = false;
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                }
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mMovePoint = mpHuman->getWorldPos();
            mMovePointChap = mpHuman->getWorldPos();
            mWalkMovePoint = mpHuman->getWorldPos();
            mNowCount = 0;
            StartPoint = mpModel->getWorldPos();
            setFallAction(0xFFFFFFFFu);
            uDDOModel* pTgt = mpHuman->getTarget();
            if (pTgt != nullptr) {
                mMovePoint = pTgt->getWorldPos();
                mWalkMovePoint = pTgt->getWorldPos();
                uHuman* t10 = mpHuman;
                MtVector3 frame56(pTgt->getAngle());
                t10->setFinalAngleY(frame56.y + 1.5707964f, -1.0f);
                mIsChapChap = false;
                mpHuman->backupCommandTblList();
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            } else {
                mIsChapChap = false;
                mpHuman->backupCommandTblList();
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            }
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mMovePoint = mpHuman->getWorldPos();
        mMovePointChap = mpHuman->getWorldPos();
        mWalkMovePoint = mpHuman->getWorldPos();
        mNowCount = 0;
        StartPoint = mpModel->getWorldPos();
        setFallAction(0xFFFFFFFFu);
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt != nullptr) {
            mMovePoint = pTgt->getWorldPos();
            mWalkMovePoint = pTgt->getWorldPos();
            uHuman* t10 = mpHuman;
            MtVector3 frame56(pTgt->getAngle());
            t10->setFinalAngleY(frame56.y + 1.5707964f, -1.0f);
            mIsChapChap = false;
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        } else {
            mIsChapChap = false;
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        }
    }
    mType = 0;
    this->cAction::mRno1 = 2;
}

__attribute__((weak)) void cHumanBathtubAction::move() {
    DDON_STUB("cHumanBathtubAction::move")
    /* stub */
}

void cHumanBathtubAction::final() {
    this->cHumanActTouchActBase::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cHumanBathtubAction::MyDTI::newInstance() const {
    return new (16u) cHumanBathtubAction;
}

const MtDTI& cHumanBedAction::getDTI() const {
    return cHumanBedAction::DTI;
}

void cHumanBedAction::init() {
    this->cHumanActBase::init();
    mIsItemEndMode = false;
    mpHuman->LimitAutoRun();
    u32 t0 = mpActMgr->getActionNo();
    if ((t0 - 208u) <= 31u) {
        if (((0x80003C03u >> ((t0 - 208u) & 31u)) & 1u) != 0) {
            uHuman* t1 = mpHuman;
            if (t1->isMaster()) {
                if (t1->uDDOModel::mIsPlayer) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->mIsTouchActEnableMenu = true;
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mMovePoint = mpHuman->getWorldPos();
                    mWalkMovePoint = mpHuman->getWorldPos();
                    mNowCount = 0;
                    StartPoint = mpModel->getWorldPos();
                    setFallAction(0xFFFFFFFFu);
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        mWalkMovePoint = pTgt->getWorldPos();
                        mMovePoint = pTgt->getWorldPos();
                    }
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                } else {
                    const f32 t2 = MtVector3::AxisY.y;
                    const f32 t3 = MtVector3::AxisY.z;
                    mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                    mpModel->mVelocity.y = -10.0f * t2;
                    mpModel->mVelocity.z = -10.0f * t3;
                    mpModel->mVelocity.pad_ = 0.0f;
                    mpModel->mAcceleration.x = MtVector3::Zero.x;
                    mpModel->mAcceleration.y = MtVector3::Zero.y;
                    mpModel->mAcceleration.z = MtVector3::Zero.z;
                    mpModel->mAcceleration.pad_ = 0.0f;
                    mMovePoint = mpHuman->getWorldPos();
                    mWalkMovePoint = mpHuman->getWorldPos();
                    mNowCount = 0;
                    StartPoint = mpModel->getWorldPos();
                    setFallAction(0xFFFFFFFFu);
                    uDDOModel* pTgt = mpHuman->getTarget();
                    if (pTgt != nullptr) {
                        mWalkMovePoint = pTgt->getWorldPos();
                        mMovePoint = pTgt->getWorldPos();
                    }
                    mpHuman->backupCommandTblList();
                    mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                    mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                }
            } else {
                const f32 t2 = MtVector3::AxisY.y;
                const f32 t3 = MtVector3::AxisY.z;
                mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
                mpModel->mVelocity.y = -10.0f * t2;
                mpModel->mVelocity.z = -10.0f * t3;
                mpModel->mVelocity.pad_ = 0.0f;
                mpModel->mAcceleration.x = MtVector3::Zero.x;
                mpModel->mAcceleration.y = MtVector3::Zero.y;
                mpModel->mAcceleration.z = MtVector3::Zero.z;
                mpModel->mAcceleration.pad_ = 0.0f;
                mMovePoint = mpHuman->getWorldPos();
                mWalkMovePoint = mpHuman->getWorldPos();
                mNowCount = 0;
                StartPoint = mpModel->getWorldPos();
                setFallAction(0xFFFFFFFFu);
                uDDOModel* pTgt = mpHuman->getTarget();
                if (pTgt != nullptr) {
                    mWalkMovePoint = pTgt->getWorldPos();
                    mMovePoint = pTgt->getWorldPos();
                }
                mpHuman->backupCommandTblList();
                mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
                mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            }
        } else {
            const f32 t2 = MtVector3::AxisY.y;
            const f32 t3 = MtVector3::AxisY.z;
            mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
            mpModel->mVelocity.y = -10.0f * t2;
            mpModel->mVelocity.z = -10.0f * t3;
            mpModel->mVelocity.pad_ = 0.0f;
            mpModel->mAcceleration.x = MtVector3::Zero.x;
            mpModel->mAcceleration.y = MtVector3::Zero.y;
            mpModel->mAcceleration.z = MtVector3::Zero.z;
            mpModel->mAcceleration.pad_ = 0.0f;
            mMovePoint = mpHuman->getWorldPos();
            mWalkMovePoint = mpHuman->getWorldPos();
            mNowCount = 0;
            StartPoint = mpModel->getWorldPos();
            setFallAction(0xFFFFFFFFu);
            uDDOModel* pTgt = mpHuman->getTarget();
            if (pTgt != nullptr) {
                mWalkMovePoint = pTgt->getWorldPos();
                mMovePoint = pTgt->getWorldPos();
            }
            mpHuman->backupCommandTblList();
            mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
            mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        }
    } else {
        const f32 t2 = MtVector3::AxisY.y;
        const f32 t3 = MtVector3::AxisY.z;
        mpModel->mVelocity.x = -10.0f * MtVector3::AxisY.x;
        mpModel->mVelocity.y = -10.0f * t2;
        mpModel->mVelocity.z = -10.0f * t3;
        mpModel->mVelocity.pad_ = 0.0f;
        mpModel->mAcceleration.x = MtVector3::Zero.x;
        mpModel->mAcceleration.y = MtVector3::Zero.y;
        mpModel->mAcceleration.z = MtVector3::Zero.z;
        mpModel->mAcceleration.pad_ = 0.0f;
        mMovePoint = mpHuman->getWorldPos();
        mWalkMovePoint = mpHuman->getWorldPos();
        mNowCount = 0;
        StartPoint = mpModel->getWorldPos();
        setFallAction(0xFFFFFFFFu);
        uDDOModel* pTgt = mpHuman->getTarget();
        if (pTgt != nullptr) {
            mWalkMovePoint = pTgt->getWorldPos();
            mMovePoint = pTgt->getWorldPos();
        }
        mpHuman->backupCommandTblList();
        mpHuman->mpKeyCommand->setCommandTbl(1, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(2, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
        mpHuman->mpKeyCommand->setCommandTbl(3, static_cast<nKeyCommand::stKeyCommand*>(nullptr));
    }
    mType = 0;
}

__attribute__((weak)) void cHumanBedAction::move() {
    DDON_STUB("cHumanBedAction::move")
    /* stub */
}

void cHumanBedAction::final() {
    this->cHumanActTouchActBase::final();
    mpHuman->recoverCommandTblList();
}

MtObject* cHumanBedAction::MyDTI::newInstance() const {
    return new (16u) cHumanBedAction;
}

void cHumanCustomBase::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    getCustomSkillIDAndLevelFromActNo(mpHuman->getActMgrPtr()->getActionNo());
}

void cHumanCustomBase::move() {
    cHumanActBase::move();
}

cpInput::unBtnInfo cHumanCustomBase::getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID) {
    return nHumanActUtility::getAllocatedBtnInfo(skillID, mpHuman);
}

cpInput::unBtnInfo cHumanCustomBase::getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID) {
    return nHumanActUtility::getSpecifiedCustomBtnInfo(skillID, mpHuman);
}

void cHumanCustomBase::setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID) {
    uHuman* t0 = mpHuman;
    t0->setCstmMotionList(skillID);
    t0->setCstmCollision(skillID);
    t0->setCstmMotionSe(skillID);
}

void cHumanCustomBase::resetCstmResource() {
    uHuman* t0 = mpHuman;
    t0->resetCstmMotionList();
    t0->resetCstmCollision();
    t0->resetCstmMotionSe();
}

void cHumanCustomBase::staminaRequestExternalUpdate(u32 bank, s32 index, bool isDeltaTime) {
    mpHuman->requestStaminaUpdate(static_cast<nHuman::STMN_TBL_BANK>(bank), static_cast<u32>(index), static_cast<u32>(mSkillLv), isDeltaTime);
}

MtObject* cHumanCustomBase::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& cHumanCustomDodgeAfterBase::getDTI() const {
    return cHumanCustomDodgeAfterBase::DTI;
}

void cHumanCustomDodgeAfterBase::preInit() {
    cAction::preInit();
    if (mpModel->isHuman()) {
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getInputPtr()->mMoveInfo.type == 0) {
            if (pHu->getStateActionPtr()->mpCurrentState != nullptr && pHu->getStateActionPtr()->mpCurrentState->getDTI() == cStateActDodgeAction::DTI) {
                cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(pHu->getStateActionPtr()->mpCurrentState);
                if (pDodgeState->isDodgeSuccess()) {
                    MtVector3 tpos = pDodgeState->getDodgeLockOnTargetPos();
                    if (tpos != MtVector3::Zero) {
                        mpModel->setFinalAimPos(mpModel->getWorldPos(), tpos, 3.0f);
                    }
                }
            }
        }
    }
}

void cHumanCustomDodgeAfterBase::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanCustomDodgeAfterBase::MyDTI::newInstance() const {
    return new (16u) cHumanCustomDodgeAfterBase;
}

const MtDTI& cHumanCustomDodgeBeforeBase::getDTI() const {
    return cHumanCustomDodgeBeforeBase::DTI;
}

void cHumanCustomDodgeBeforeBase::preInit() {
    this->cAction::preInit();
}

void cHumanCustomDodgeBeforeBase::init() {
    this->cHumanActBase::init();
    if (mpHuman->getActMgrPtr() != nullptr) {
        getCustomSkillIDAndLevelFromActNo(mpHuman->getActMgrPtr()->getActionNo());
    }
    uDDOModel* v0_3 = mpModel;
    if (v0_3->getStateActionPtr()->mpCurrentState != nullptr) {
        const MtDTI& t0 = v0_3->getStateActionPtr()->mpCurrentState->getDTI();
        MT_CTSTR v0_1 = cStateActDodgeAction::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                uHuman* pHu = static_cast<uHuman*>(v0_3);
                cGeneralPoint* t1 = pHu->mpKeyCommand->mAttackLockOnTarget.mpPtr;
                cState* t2 = v0_3->getStateActionPtr()->mpCurrentState;
                static_cast<cStateActDodgeAction*>(t2)->resetInfo();
                if (t1 != nullptr) {
                    cStateActDodgeAction* pDodgeState = static_cast<cStateActDodgeAction*>(t2);
                    if (pDodgeState->mDodgeLockOnTarget.mRefIdx > -1) {
                        pDodgeState->mDodgeLockOnTarget.mpPtr = t1;
                    }
                    uDDOModel* t3 = t1->getDDOModelOwner();
                    if (t3 != nullptr) {
                        if (t3->getUnitParam() != 0) {
                            pDodgeState->mDodgeTargetUID = t3->getUnitParam();
                        }
                    }
                }
                return;
            }
        }
    }
}

MtObject* cHumanCustomDodgeBeforeBase::MyDTI::newInstance() const {
    return new (16u) cHumanCustomDodgeBeforeBase;
}

const MtDTI& cHumanPickUp::getDTI() const {
    return cHumanPickUp::DTI;
}

void cHumanPickUp::init() {
    this->cHumanActBase::init();
    mpHuman->setDDOMotion(MOT_BASE, 70u, true, 0u, -1.0f, 0.0f, 1.0f);
    mWaitCount = 0.0f;
    if (!mpHuman->isBattleModel()) {
        return;
    }
    mpHuman->setDDOMotion(MOT_BASE, 1025u, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setDrawingSword(false);
    this->cAction::mRno0 = 2;
}

void cHumanPickUp::move() {
    const f32 endCount = 10.0f;
    mpHuman->mObjStatus |= 1;
    cHumanActBase::move();
    switch (mRno0) {
    case 0:
        mWaitCount += sMain::getInstance()->getDeltaTime();
        if (mWaitCount > endCount) {
            mpHuman->setDDOMotion(MOT_BASE, 71, true, 0, -1.0f, 0.0f, 1.0f);
            mRno0++;
        }
        break;
    case 1:
        if (isActionMotionEnd(MOT_BASE)) {
            endAction();
        }
        break;
    case 2:
        if (isActionMotionEnd(MOT_BASE)) {
            mpHuman->setDDOMotion(MOT_BASE, 70, true, 0, -1.0f, 0.0f, 1.0f);
            if (mpHuman->isMaster()) {
                mRno0 = 0;
            }
        }
        break;
    }
}

void cHumanPickUp::final() {
    this->cAction::final();
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = t0->getComAdjustParam(1u);
    t0->setDefaultRotateSpeed(0.017453294f * t1);
    mpHuman->mIsBeforeAttackHit = false;
    mpHuman->mIsBeforeGuarded = false;
    mpHuman->mIsRecevedDamage = false;
    mpHuman->mCanNextCustmSkillLevel = false;
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->mActionWorkFlag = false;
}

MtObject* cHumanPickUp::MyDTI::newInstance() const {
    return new (16u) cHumanPickUp;
}

u32 nHumanActUtility::getSequenceCountNum(uHuman& human, u32 bit, MOT_TYPE blend, u32 seqPage) {
    const s32 frm = static_cast<s32>(human.getMotion(blend)->getFrameMax());
    u32 seq;
    s32 checkframe;
    u32 count = 0;
    for (checkframe = 0; checkframe < frm; checkframe++) {
        seq = human.getMotion(blend)->calcSequence(seqPage, checkframe, checkframe);
        if (seq & (1 << bit)) {
            count++;
        }
    }
    return count;
}

f32 nHumanActUtility::getAttackAngleY(uHuman& human, f32 range) {
    if (human.getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        return human.getInputPtr()->mMoveInfo.angle;
    }
    f32 dist = human.getComAdjustParam(4u);
    f32 angle = range;
    if (range < 0.0f) {
        angle = human.getComAdjustParam(3u);
    }
    angle *= 0.017453294f;
    cpLockOn::cLockOnTarget* pLock = sLockOnManager::mpInstance->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

f32 nHumanActUtility::getAttackAngleY2(uHuman& human, f32 range) {
    if (human.getInputPtr()->mMoveInfo.type != cpInput::MV_NONE) {
        f32 dist = human.getComAdjustParam(4u);
        f32 angle = range;
        if (range < 0.0f) {
            angle = human.getComAdjustParam(3u);
        }
        angle *= 0.017453294f;
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::mpInstance->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
        }
        return human.getInputPtr()->mMoveInfo.angle;
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

f32 nHumanActUtility::getAttackAngleY3(uHuman& human, f32 range) {
    f32 dist = human.getComAdjustParam(4u);
    f32 angle = range;
    if (range < 0.0f) {
        angle = human.getComAdjustParam(3u);
    }
    angle *= 0.017453294f;
    cpInput* t1 = human.getInputPtr();
    sLockOnManager* t2 = sLockOnManager::mpInstance;
    if (t1->mMoveInfo.type != cpInput::MV_NONE) {
        cpLockOn::cLockOnTarget* pLock = t2->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
        if (pLock != nullptr) {
            return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
        }
        return human.getInputPtr()->mMoveInfo.angle;
    }
    cpLockOn::cLockOnTarget* pLock = t2->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

f32 nHumanActUtility::getAttackAngleY4(uHuman& human, f32 range) {
    f32 dist = human.getComAdjustParam(4);
    f32 angle = range;
    if (range < 0.0f) {
        angle = human.getComAdjustParam(3) * 0.017453294f;
    }
    cpLockOn::cLockOnTarget* pLock = sLockOnManager::mpInstance->searchLockOnTarget(&human, cpLockOn::MODE_NEAREST, dist, angle, 0, 0.0f, nullptr);
    if (pLock != nullptr) {
        return nDDOMath::getTargetRadianY(pLock->mPos, human.mPos);
    }
    return human.mpRotateCtrl->getFinalAngleY();
}

bool nHumanActUtility::reqSetSynchronizeEffect(uHuman* pHuman, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset) {
    bool result = false;
    if (pHuman == nullptr) {
        return false;
    }
    if (pHuman->mpEffectStatusManager == nullptr || pHuman->mpEffectProvider == nullptr) {
        return false;
    }
    rEffectProvider* pEPV = pHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(epvType));
    if (pEPV == nullptr) {
        return false;
    }
    sEffectExt::EfcParam param;
    param.setParent(pHuman, JointNo);
    param.setPos(offset);
    result = pHuman->mpEffectStatusManager->setSynchronizeEffect(syncFlag, static_cast<sEffectExt::EFC_END_TYPE>(endType), pEPV, indexNo, elementNo, param, pHuman);
    if (!result) {
        return false;
    }
    pHuman->mpEffectStatusManager->onSyncFlag(syncFlag);
    return true;
}

bool nHumanActUtility::reqSetSynchronizeEffectToTarget(uHuman* pHuman, uDDOModel* pTarget, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset) {
    bool result = false;
    if (pHuman == nullptr || pTarget == nullptr) {
        return false;
    }
    if (pHuman->mpEffectStatusManager == nullptr || pHuman->mpEffectProvider == nullptr) {
        return false;
    }
    rEffectProvider* pEPV = pHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(epvType));
    if (pEPV == nullptr) {
        return false;
    }
    sEffectExt::EfcParam param;
    param.setParent(pTarget, JointNo);
    param.setPos(offset);
    result = pHuman->mpEffectStatusManager->setSynchronizeEffect(syncFlag, static_cast<sEffectExt::EFC_END_TYPE>(endType), pEPV, indexNo, elementNo, param, pHuman);
    if (!result) {
        return false;
    }
    pHuman->mpEffectStatusManager->onSyncFlag(syncFlag);
    return true;
}

void nHumanActUtility::reqOnSyncFlag(uHuman* pHuman, u64 syncFlag) {
    if (pHuman == nullptr) {
        return;
    }
    if (pHuman->mpEffectStatusManager == nullptr) {
        return;
    }
    pHuman->mpEffectStatusManager->mSyncFlag = syncFlag | pHuman->mpEffectStatusManager->mSyncFlag;
}

void nHumanActUtility::setInvincibleTime(uHuman& human, f32 time, bool isApplyAbility) {
    if (isApplyAbility) {
        s32 level;
        s32 param;
        if (human.getContextPlayerInfo() != nullptr && human.getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0114, level, param, 0)) {
            time += static_cast<f32>(param);
        }
    }
    human.setInvincibleTime(time);
}

__attribute__((weak)) cpInput::unBtnInfo nHumanActUtility::getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    DDON_STUB("nHumanActUtility::getSpecifiedCustomBtnInfo")
    __builtin_unreachable();
}

__attribute__((weak)) cpInput::unBtnInfo nHumanActUtility::getRendaCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    DDON_STUB("nHumanActUtility::getRendaCustomBtnInfo")
    __builtin_unreachable();
}

bool nHumanActUtility::searchMyShlFromShlID(uDDOModel& mod, nShlBase::SHL_ID id) {
    MtTypedArray<uShlBase> shl_array;
    sShlManager::getInstance()->searchShlFromShlId(id, &shl_array, &mod);
    for (u32 i = 0; i < shl_array.length(); i++) {
        if (static_cast<uShlBase*>(shl_array.getBuffer()[i])->getOwner() != nullptr && mod.getUnitParam() == static_cast<uShlBase*>(shl_array.getBuffer()[i])->getOwner()->getUnitParam()) {
            return true;
        }
    }
    return false;
}

bool nHumanActUtility::cheakSequence(uHuman& human, u32 bit, u32 seqPage, MOT_TYPE s) {
    u32 seq = 0;
    uModel::Motion* pMot = human.getMotion(s);
    seq = pMot->getSequence(seqPage);
    return (seq & (1 << bit)) != 0;
}

f32 nHumanActUtility::getSequenceCountFrame(uHuman& human, u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage) {
    const s32 frm = static_cast<s32>(human.getMotion(blend)->getFrameMax());
    u32 seq;
    s32 checkframe;
    u32 count = 0;
    for (checkframe = 0; checkframe < frm; checkframe++) {
        seq = human.getMotion(blend)->calcSequence(seqPage, checkframe, checkframe);
        if (seq & (1 << bit)) {
            count++;
            if (count >= seqCnt) {
                break;
            }
        }
    }
    return static_cast<f32>(checkframe);
}

void nHumanActUtility::setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    pHuman->setCstmMotionList(skillID);
    pHuman->setCstmCollision(skillID);
    pHuman->setCstmMotionSe(skillID);
}

void nHumanActUtility::resetCstmResource(uHuman* pHuman) {
    pHuman->resetCstmMotionList();
    pHuman->resetCstmCollision();
    pHuman->resetCstmMotionSe();
}

u32 nHumanActUtility::getActionNo(uDDOModel& mod) {
    if (mod.getActMgrPtr() != nullptr) {
        return mod.getActMgrPtr()->getActionNo();
    } else {
        return 0xFFFFFFFF;
    }
}

inline cHumanActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBase::MyDTI cHumanActBase::DTI("cHumanActBase", &::cAction::DTI, 72ul, 0u, 0u);

inline cHumanActFootwork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFootwork::MyDTI cHumanActFootwork::DTI("cHumanActFootwork", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActWalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWalk::MyDTI cHumanActWalk::DTI("cHumanActWalk", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActRun::MyDTI cHumanActRun::DTI("cHumanActRun", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActAutoRunBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAutoRunBase::MyDTI cHumanActAutoRunBase::DTI("cHumanActAutoRunBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStraightAutoRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStraightAutoRun::MyDTI cHumanActStraightAutoRun::DTI("cHumanActStraightAutoRun", &::cHumanActAutoRunBase::DTI, 72ul, 0u, 0u);

inline cHumanActHomingAutoRun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActHomingAutoRun::MyDTI cHumanActHomingAutoRun::DTI("cHumanActHomingAutoRun", &::cHumanActAutoRunBase::DTI, 112ul, 0u, 0u);

inline cHumanActDash::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDash::MyDTI cHumanActDash::DTI("cHumanActDash", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActDashStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashStop::MyDTI cHumanActDashStop::DTI("cHumanActDashStop", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActDashTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashTurn::MyDTI cHumanActDashTurn::DTI("cHumanActDashTurn", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActMotionPlay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActMotionPlay::MyDTI cHumanActMotionPlay::DTI("cHumanActMotionPlay", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActJump::MyDTI cHumanActJump::DTI("cHumanActJump", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActVerticalJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActVerticalJump::MyDTI cHumanActVerticalJump::DTI("cHumanActVerticalJump", &::cHumanActJump::DTI, 96ul, 0u, 0u);

inline cHumanActCommonLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCommonLand::MyDTI cHumanActCommonLand::DTI("cHumanActCommonLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDashJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashJump::MyDTI cHumanActDashJump::DTI("cHumanActDashJump", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cHumanActDashLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDashLand::MyDTI cHumanActDashLand::DTI("cHumanActDashLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCatapultJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatapultJump::MyDTI cHumanActCatapultJump::DTI("cHumanActCatapultJump", &::cHumanActBase::DTI, 160ul, 0u, 0u);

inline cHumanActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDead::MyDTI cHumanActDead::DTI("cHumanActDead", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFall::MyDTI cHumanActFall::DTI("cHumanActFall", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cHumanActFallDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFallDown::MyDTI cHumanActFallDown::DTI("cHumanActFallDown", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActCatchBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatchBase::MyDTI cHumanActCatchBase::DTI("cHumanActCatchBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCaughtBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCaughtBase::MyDTI cHumanActCaughtBase::DTI("cHumanActCaughtBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActClutched::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActClutched::MyDTI cHumanActClutched::DTI("cHumanActClutched", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActGraspedLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActGraspedLoop::MyDTI cHumanActGraspedLoop::DTI("cHumanActGraspedLoop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackBase::MyDTI cHumanActBowAttackBase::DTI("cHumanActBowAttackBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackWait::MyDTI cHumanActBowAttackWait::DTI("cHumanActBowAttackWait", &::cHumanActBowAttackBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackMove::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackMove::MyDTI cHumanActBowAttackMove::DTI("cHumanActBowAttackMove", &::cHumanActBowAttackBase::DTI, 72ul, 0u, 0u);

inline cHumanActBowAttackEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBowAttackEnd::MyDTI cHumanActBowAttackEnd::DTI("cHumanActBowAttackEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredStart::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredStart::MyDTI cHumanActInjuredStart::DTI("cHumanActInjuredStart", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredLoop::MyDTI cHumanActInjuredLoop::DTI("cHumanActInjuredLoop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredLoopNext::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredLoopNext::MyDTI cHumanActInjuredLoopNext::DTI("cHumanActInjuredLoopNext", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActInjuredRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActInjuredRecover::MyDTI cHumanActInjuredRecover::DTI("cHumanActInjuredRecover", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActLost::MyDTI cHumanActLost::DTI("cHumanActLost", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActRescue::MyDTI cHumanActRescue::DTI("cHumanActRescue", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActRescueEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActRescueEnd::MyDTI cHumanActRescueEnd::DTI("cHumanActRescueEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrinkBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkBase::MyDTI cHumanActShrinkBase::DTI("cHumanActShrinkBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrink::MyDTI cHumanActShrink::DTI("cHumanActShrink", &::cHumanActShrinkBase::DTI, 112ul, 0u, 0u);

inline cHumanActShrinkAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkAir::MyDTI cHumanActShrinkAir::DTI("cHumanActShrinkAir", &::cHumanActShrinkBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrinkLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkLanding::MyDTI cHumanActShrinkLanding::DTI("cHumanActShrinkLanding", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActUkemi::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActUkemi::MyDTI cHumanActUkemi::DTI("cHumanActUkemi", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBlow::MyDTI cHumanActBlow::DTI("cHumanActBlow", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActEarthQuake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEarthQuake::MyDTI cHumanActEarthQuake::DTI("cHumanActEarthQuake", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBlowLanding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBlowLanding::MyDTI cHumanActBlowLanding::DTI("cHumanActBlowLanding", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDown::MyDTI cHumanActDown::DTI("cHumanActDown", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActDownDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDownDamage::MyDTI cHumanActDownDamage::DTI("cHumanActDownDamage", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSleep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSleep::MyDTI cHumanActSleep::DTI("cHumanActSleep", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStun::MyDTI cHumanActStun::DTI("cHumanActStun", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStunRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStunRecovery::MyDTI cHumanActStunRecovery::DTI("cHumanActStunRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActElectric::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActElectric::MyDTI cHumanActElectric::DTI("cHumanActElectric", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActElectricRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActElectricRecovery::MyDTI cHumanActElectricRecovery::DTI("cHumanActElectricRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSpread::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSpread::MyDTI cHumanActSpread::DTI("cHumanActSpread", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSpreadRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSpreadRecovery::MyDTI cHumanActSpreadRecovery::DTI("cHumanActSpreadRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActFreeze::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFreeze::MyDTI cHumanActFreeze::DTI("cHumanActFreeze", &::cHumanActBase::DTI, 88ul, 0u, 0u);

inline cHumanActFreezeRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFreezeRecovery::MyDTI cHumanActFreezeRecovery::DTI("cHumanActFreezeRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStone::MyDTI cHumanActStone::DTI("cHumanActStone", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStoneRecovery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStoneRecovery::MyDTI cHumanActStoneRecovery::DTI("cHumanActStoneRecovery", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStoneLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStoneLost::MyDTI cHumanActStoneLost::DTI("cHumanActStoneLost", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActErosionLost::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActErosionLost::MyDTI cHumanActErosionLost::DTI("cHumanActErosionLost", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActLostEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActLostEnd::MyDTI cHumanActLostEnd::DTI("cHumanActLostEnd", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActWakeUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWakeUp::MyDTI cHumanActWakeUp::DTI("cHumanActWakeUp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActHugeble::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActHugeble::MyDTI cHumanActHugeble::DTI("cHumanActHugeble", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionBase::MyDTI cHumanActEmotionBase::DTI("cHumanActEmotionBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotion::MyDTI cHumanActEmotion::DTI("cHumanActEmotion", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopBegin::MyDTI cHumanActEmotionLoopBegin::DTI("cHumanActEmotionLoopBegin", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoop::MyDTI cHumanActEmotionLoop::DTI("cHumanActEmotionLoop", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopEnd::MyDTI cHumanActEmotionLoopEnd::DTI("cHumanActEmotionLoopEnd", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopEndManual::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopEndManual::MyDTI cHumanActEmotionLoopEndManual::DTI("cHumanActEmotionLoopEndManual", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionLoopEndNoIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionLoopEndNoIK::MyDTI cHumanActEmotionLoopEndNoIK::DTI("cHumanActEmotionLoopEndNoIK", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActEmotionMoving::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionMoving::MyDTI cHumanActEmotionMoving::DTI("cHumanActEmotionMoving", &::cHumanActEmotionBase::DTI, 80ul, 0u, 0u);

inline cHumanActEmotionRabbitJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionRabbitJump::MyDTI cHumanActEmotionRabbitJump::DTI("cHumanActEmotionRabbitJump", &::cHumanActEmotionBase::DTI, 80ul, 0u, 0u);

inline cHumanActEmotionRabbitJumpJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionRabbitJumpJump::MyDTI cHumanActEmotionRabbitJumpJump::DTI("cHumanActEmotionRabbitJumpJump", &::cHumanActEmotionBase::DTI, 88ul, 0u, 0u);

inline cHumanActEmotionRabbitJumpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActEmotionRabbitJumpEnd::MyDTI cHumanActEmotionRabbitJumpEnd::DTI("cHumanActEmotionRabbitJumpEnd", &::cHumanActEmotionBase::DTI, 72ul, 0u, 0u);

inline cHumanActChangeBattleMode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActChangeBattleMode::MyDTI cHumanActChangeBattleMode::DTI("cHumanActChangeBattleMode", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActChangeBattleModeAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActChangeBattleModeAir::MyDTI cHumanActChangeBattleModeAir::DTI("cHumanActChangeBattleModeAir", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanCustomBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanCustomBase::MyDTI cHumanCustomBase::DTI("cHumanCustomBase", &::cHumanActBase::DTI, 72ul, 0u, 1u);

inline cHumanCustomDodgeBeforeBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanCustomDodgeBeforeBase::MyDTI cHumanCustomDodgeBeforeBase::DTI("cHumanCustomDodgeBeforeBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cHumanCustomDodgeAfterBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanCustomDodgeAfterBase::MyDTI cHumanCustomDodgeAfterBase::DTI("cHumanCustomDodgeAfterBase", &::cHumanCustomBase::DTI, 72ul, 0u, 0u);

inline cHumanActStaminaOutWalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaOutWalk::MyDTI cHumanActStaminaOutWalk::DTI("cHumanActStaminaOutWalk", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActStaminaRefresh::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaRefresh::MyDTI cHumanActStaminaRefresh::DTI("cHumanActStaminaRefresh", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActStaminaRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaRecover::MyDTI cHumanActStaminaRecover::DTI("cHumanActStaminaRecover", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStaminaOutLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaOutLand::MyDTI cHumanActStaminaOutLand::DTI("cHumanActStaminaOutLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActWallStop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWallStop::MyDTI cHumanActWallStop::DTI("cHumanActWallStop", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActHumitodomari::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActHumitodomari::MyDTI cHumanActHumitodomari::DTI("cHumanActHumitodomari", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemPickOutWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemPickOutWait::MyDTI cHumanActItemPickOutWait::DTI("cHumanActItemPickOutWait", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemPickOut::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemPickOut::MyDTI cHumanActItemPickOut::DTI("cHumanActItemPickOut", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemThrowPre::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemThrowPre::MyDTI cHumanActItemThrowPre::DTI("cHumanActItemThrowPre", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActItemThrow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemThrow::MyDTI cHumanActItemThrow::DTI("cHumanActItemThrow", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActItemFinish::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActItemFinish::MyDTI cHumanActItemFinish::DTI("cHumanActItemFinish", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActAltitudeFall::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAltitudeFall::MyDTI cHumanActAltitudeFall::DTI("cHumanActAltitudeFall", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActAltitudeFallLand::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAltitudeFallLand::MyDTI cHumanActAltitudeFallLand::DTI("cHumanActAltitudeFallLand", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSlipSlope::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlipSlope::MyDTI cHumanActSlipSlope::DTI("cHumanActSlipSlope", &::cHumanActBase::DTI, 176ul, 0u, 0u);

inline cHumanActSlipSlopeEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlipSlopeEnd::MyDTI cHumanActSlipSlopeEnd::DTI("cHumanActSlipSlopeEnd", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActCatapult::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatapult::MyDTI cHumanActCatapult::DTI("cHumanActCatapult", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActTouchActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActTouchActBase::MyDTI cHumanActTouchActBase::DTI("cHumanActTouchActBase", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActTouchAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActTouchAct::MyDTI cHumanActTouchAct::DTI("cHumanActTouchAct", &::cHumanActTouchActBase::DTI, 88ul, 0u, 0u);

inline cHumanActTouchActLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActTouchActLoop::MyDTI cHumanActTouchActLoop::DTI("cHumanActTouchActLoop", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActOnsenIn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActOnsenIn::MyDTI cHumanActOnsenIn::DTI("cHumanActOnsenIn", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActWeatherForecast::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWeatherForecast::MyDTI cHumanActWeatherForecast::DTI("cHumanActWeatherForecast", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActStaminaRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActStaminaRescue::MyDTI cHumanActStaminaRescue::DTI("cHumanActStaminaRescue", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActOcdRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActOcdRescue::MyDTI cHumanActOcdRescue::DTI("cHumanActOcdRescue", &::cHumanActTouchActBase::DTI, 72ul, 0u, 0u);

inline cHumanActErosionRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActErosionRescue::MyDTI cHumanActErosionRescue::DTI("cHumanActErosionRescue", &::cHumanActTouchActBase::DTI, 112ul, 0u, 0u);

inline cHumanActReceiveErosionRescue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActReceiveErosionRescue::MyDTI cHumanActReceiveErosionRescue::DTI("cHumanActReceiveErosionRescue", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActReceiveErosionRescueEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActReceiveErosionRescueEnd::MyDTI cHumanActReceiveErosionRescueEnd::DTI("cHumanActReceiveErosionRescueEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActPutLever::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPutLever::MyDTI cHumanActPutLever::DTI("cHumanActPutLever", &::cHumanActTouchActBase::DTI, 112ul, 0u, 0u);

inline cHumanActSitChairBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSitChairBegin::MyDTI cHumanActSitChairBegin::DTI("cHumanActSitChairBegin", &::cHumanActTouchActBase::DTI, 112ul, 0u, 0u);

inline cHumanActSitChairSuccess::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSitChairSuccess::MyDTI cHumanActSitChairSuccess::DTI("cHumanActSitChairSuccess", &::cHumanActTouchAct::DTI, 96ul, 0u, 0u);

inline cHumanActWarpBegin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWarpBegin::MyDTI cHumanActWarpBegin::DTI("cHumanActWarpBegin", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActWarpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActWarpEnd::MyDTI cHumanActWarpEnd::DTI("cHumanActWarpEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDeathWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDeathWarp::MyDTI cHumanActDeathWarp::DTI("cHumanActDeathWarp", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanPickUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanPickUp::MyDTI cHumanPickUp::DTI("cHumanPickUp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSetMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSetMotion::MyDTI cHumanActSetMotion::DTI("cHumanActSetMotion", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActSetNpcMotion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSetNpcMotion::MyDTI cHumanActSetNpcMotion::DTI("cHumanActSetNpcMotion", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActNpcTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActNpcTalk::MyDTI cHumanActNpcTalk::DTI("cHumanActNpcTalk", &::cHumanActBase::DTI, 104ul, 0u, 0u);

inline cHumanActCatchLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCatchLadder::MyDTI cHumanActCatchLadder::DTI("cHumanActCatchLadder", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActGetOffLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActGetOffLadder::MyDTI cHumanActGetOffLadder::DTI("cHumanActGetOffLadder", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActGetOffLadderSummit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActGetOffLadderSummit::MyDTI cHumanActGetOffLadderSummit::DTI("cHumanActGetOffLadderSummit", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActClimbLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActClimbLadder::MyDTI cHumanActClimbLadder::DTI("cHumanActClimbLadder", &::cHumanActBase::DTI, 112ul, 0u, 0u);

inline cHumanActSlideLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlideLadder::MyDTI cHumanActSlideLadder::DTI("cHumanActSlideLadder", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActSlideLadderEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSlideLadderEnd::MyDTI cHumanActSlideLadderEnd::DTI("cHumanActSlideLadderEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActJumpLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActJumpLadder::MyDTI cHumanActJumpLadder::DTI("cHumanActJumpLadder", &::cHumanActBase::DTI, 80ul, 0u, 0u);

inline cHumanActAirCatchLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActAirCatchLadder::MyDTI cHumanActAirCatchLadder::DTI("cHumanActAirCatchLadder", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActFastClimb::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActFastClimb::MyDTI cHumanActFastClimb::DTI("cHumanActFastClimb", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActShrinkLadder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActShrinkLadder::MyDTI cHumanActShrinkLadder::DTI("cHumanActShrinkLadder", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActPawnFollowWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPawnFollowWarp::MyDTI cHumanActPawnFollowWarp::DTI("cHumanActPawnFollowWarp", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActPawnPartyIn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPawnPartyIn::MyDTI cHumanActPawnPartyIn::DTI("cHumanActPawnPartyIn", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActPawnTalk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActPawnTalk::MyDTI cHumanActPawnTalk::DTI("cHumanActPawnTalk", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCallWaitting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCallWaitting::MyDTI cHumanActCallWaitting::DTI("cHumanActCallWaitting", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActCallWaittingEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCallWaittingEnd::MyDTI cHumanActCallWaittingEnd::DTI("cHumanActCallWaittingEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDisconnectWait::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDisconnectWait::MyDTI cHumanActDisconnectWait::DTI("cHumanActDisconnectWait", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActDisconnectRecover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActDisconnectRecover::MyDTI cHumanActDisconnectRecover::DTI("cHumanActDisconnectRecover", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActJob09FrightBoardJump::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActJob09FrightBoardJump::MyDTI cHumanActJob09FrightBoardJump::DTI("cHumanActJob09FrightBoardJump", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActNpcTurn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActNpcTurn::MyDTI cHumanActNpcTurn::DTI("cHumanActNpcTurn", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cHumanActSetNpcMotMyRoom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActSetNpcMotMyRoom::MyDTI cHumanActSetNpcMotMyRoom::DTI("cHumanActSetNpcMotMyRoom", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanBedAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanBedAction::MyDTI cHumanBedAction::DTI("cHumanBedAction", &::cHumanActTouchActBase::DTI, 144ul, 0u, 0u);

inline cHumanBathtubAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanBathtubAction::MyDTI cHumanBathtubAction::DTI("cHumanBathtubAction", &::cHumanActTouchActBase::DTI, 160ul, 0u, 0u);

inline cHumanActCustomSkillChange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActCustomSkillChange::MyDTI cHumanActCustomSkillChange::DTI("cHumanActCustomSkillChange", &::cHumanActBase::DTI, 72ul, 0u, 0u);

inline cHumanActBaphometEXMWarp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBaphometEXMWarp::MyDTI cHumanActBaphometEXMWarp::DTI("cHumanActBaphometEXMWarp", &::cHumanActBase::DTI, 96ul, 0u, 0u);

inline cHumanActBaphometEXMWarpEnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHumanActBaphometEXMWarpEnd::MyDTI cHumanActBaphometEXMWarpEnd::DTI("cHumanActBaphometEXMWarpEnd", &::cHumanActBase::DTI, 72ul, 0u, 0u);

