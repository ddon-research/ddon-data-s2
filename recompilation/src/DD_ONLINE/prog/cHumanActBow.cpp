// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cHumanActBow.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cCamInterporate.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cGeneralPoint.h"
#include "cGeneralPointPtr.h"
#include "cHitGeom.h"
#include "cHitNode.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "cStaminaCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpChargeCtrl.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJob03.h"
#include "cpJob08.h"
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpLockOn.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "ctl_storageArray.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "../../XFramework/nMotion.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sLockOnManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "sWorkRate.h"
#include "uAimCheck.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uCorePointSearch.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uShlArrowRainCtrl.h"
#include "uShlBase.h"
#include "uShlDividedCalled.h"
#include "uShlGenerator.h"
#include "uShlMgcArrow.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHumanBow {
extern const nHumanBow::stBowActParamIndex shortbowActParamIndexTbl[32] = {
    {0, -1, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {1, -2, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {2, -3, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {2, -4, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {4, 1, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {5, 2, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {6, 3, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {7, 4, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {8, 5, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {9, 6, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {10, 7, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {11, 8, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {12, 9, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {13, 10, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {14, 11, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {15, 12, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {16, 13, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {17, 14, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {18, 1, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {19, 2, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {20, 3, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {21, 4, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {22, 5, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {23, 6, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {24, 7, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {25, 8, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {26, 9, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {27, 10, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {28, 11, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {29, 12, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {30, 13, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {31, 14, static_cast<nHumanBow::SKILL_USE_LV>(2)},
};
}

namespace nHumanBow {
extern const nHumanBow::stBowActParamIndex magicbowActParamIndexTbl[32] = {
    {0, -1, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {1, -2, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {2, -3, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {3, -4, static_cast<nHumanBow::SKILL_USE_LV>(0)},
    {4, 1, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {5, 2, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {6, 3, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {7, 4, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {8, 5, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {9, 6, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {10, 7, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {11, 8, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {12, 9, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {13, 10, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {14, 11, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {15, 12, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {16, 13, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {17, 14, static_cast<nHumanBow::SKILL_USE_LV>(1)},
    {18, 1, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {19, 2, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {20, 3, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {21, 4, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {22, 5, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {23, 6, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {24, 7, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {25, 8, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {26, 9, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {27, 10, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {28, 11, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {29, 12, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {30, 13, static_cast<nHumanBow::SKILL_USE_LV>(2)},
    {31, 14, static_cast<nHumanBow::SKILL_USE_LV>(2)},
};
}

namespace nHumanBow {
u32 job03NoArrowWait = 1104;
}

namespace nHumanBow {
u32 job03NoArrowWalkMotNo[4] = {
    1106,
    1107,
    1108,
    1108,
};
}

namespace nHumanBow {
u32 job03NoArrowRunMotNo[4] = {
    1110,
    1111,
    1112,
    1112,
};
}

const MtDTI& cPlActWpnBow::getDTI() const {
    return cPlActWpnBow::DTI;
}

__attribute__((weak)) void cPlActWpnBow::init() {
    DDON_STUB("cPlActWpnBow::init")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::move() {
    DDON_STUB("cPlActWpnBow::move")
    /* stub */
}

void cPlActWpnBow::final() {
    mpHuman->resetCstmMotionSe();
    if (mpAimCheck != nullptr) {
        mpAimCheck->kill();
        mpAimCheck = nullptr;
    }
    mpHuman->mpJob03->setAimCheckUnit(nullptr);
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    if (mpEfcHandleLandMark != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleLandMark, 4);
        mpEfcHandleLandMark = nullptr;
    }
    if (mpEfcHandleFilter != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleFilter, 2);
        mpEfcHandleFilter = nullptr;
    }
    if (mpEfcSpecial != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
        mpEfcSpecial = nullptr;
    }
    stopMgcBowKamaeSe();
    if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
        requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    } else {
        requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    }
    switch (getActParam()->seType) {
        case nHumanBow::cBowActParam::SE_SKILL:
            requestSkillSE(getActParam()->seNoChargeEnd, mpHuman, 2);
            break;
        case nHumanBow::cBowActParam::SE_CMN:
            requestCmnSE(getActParam()->seNoChargeEnd, mpHuman, 2);
            break;
        default:
            break;
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        if (getActParam()->customId == 2) {
            mpHuman->getObjCollisionPtr()->killNode(1, 34);
        } else {
            mpHuman->getObjCollisionPtr()->killNode(1, 31);
        }
    }
    requestScopeSeEnd();
    endCharge();
    mpHuman->setBowUpperEnable(false);
    mpHuman->popBowUpNetData();
    mpHuman->popBowLowNetData();
    mpHuman->popBowPeriodNetData();
    mpHuman->setIsPawnCanShot(false);
    mpHuman->setBowCustomId(255);
    if (mpCoreSearch != nullptr) {
        mpCoreSearch->kill();
        mpCoreSearch = nullptr;
    }
    cPlActWpnBowBase::final();
}

void cPlActWpnBow::updateEfcHandle() {
    if (mpEfcHandleCharge != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleCharge)) {
            mpEfcHandleCharge->mpOwner = nullptr;
            mpEfcHandleCharge = nullptr;
        }
    }
    if (mpEfcHandleChargeSkill != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleChargeSkill)) {
            mpEfcHandleChargeSkill->mpOwner = nullptr;
            mpEfcHandleChargeSkill = nullptr;
        }
    }
    if (mpEfcHandleLandMark != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleLandMark)) {
            mpEfcHandleLandMark->mpOwner = nullptr;
            mpEfcHandleLandMark = nullptr;
        }
    }
    if (mpEfcHandleFilter != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcHandleFilter)) {
            mpEfcHandleFilter->mpOwner = nullptr;
            mpEfcHandleFilter = nullptr;
        }
    }
    if (mpEfcKamaeHandle != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcKamaeHandle)) {
            mpEfcKamaeHandle->mpOwner = nullptr;
            mpEfcKamaeHandle = nullptr;
        }
    }
    if (mpEfcSpecial != nullptr) {
        if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcSpecial)) {
            mpEfcSpecial->mpOwner = nullptr;
            mpEfcSpecial = nullptr;
        }
    }
}

void cPlActWpnBow::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uHuman* t0 = mpHuman;
    const MtVector3& t1 = t0->getBowNetAimPos();
    const f32 t2 = t1.x;
    const f32 t3 = t1.y;
    const f32 t4 = offset.x;
    const f32 t5 = offset.y;
    const f32 t6 = t1.z;
    const f32 t7 = offset.z;
    MtVector3 frame56;
    frame56.x = t2 + t4;
    frame56.y = t3 + t5;
    frame56.z = t6 + t7;
    frame56.pad_ = 0.0f;
    t0->setBowNetAimPos(frame56);
}

__attribute__((weak)) void cPlActWpnBow::checkLow() {
    DDON_STUB("cPlActWpnBow::checkLow")
    /* stub */
}

bool cPlActWpnBow::checkLow_Walk() {
    if (!canMove()) {
        return false;
    }
    if (!getActParam()->isWalk) {
        return false;
    }
    u32 moveType = mpHuman->getInputPtr()->mMoveInfo.type;
    if (getActParam()->isRun) {
        if (mpHuman->isMaster()) {
            if (moveType != 1) {
                return false;
            }
        } else {
            if (mNetPosLengthSq > 22500.0f || mNetPosLengthSq < 400.0f) {
                return false;
            }
        }
    } else {
        if (mpHuman->isMaster()) {
            if (moveType == 0) {
                return false;
            }
        } else {
            if (mNetPosLengthSq < 2500.0f) {
                return false;
            }
        }
    }
    return true;
}

bool cPlActWpnBow::checkLow_Turn() {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    f32 angle;
    if (mpHuman->isMyPlayer()) {
        angle = pCamera->getAngleY();
    } else {
        MtVector3 vec(mpHuman->mCnsBowUpper.mDir);
        angle = nDDOMath::clampRadian(atan2f(vec.x, vec.z));
    }
    const f32 dif = nDDOMath::getRadianDifference(mpHuman->getAngle().y, angle);
    if (dif >= 0.0f) {
        if (__builtin_fabsf(dif) > 0.654498518f) {
            mTurnType = static_cast<TURN_TYPE>(1);
            return true;
        }
    } else {
        if (__builtin_fabsf(dif) > 0.785398245f) {
            mTurnType = static_cast<TURN_TYPE>(0);
            return true;
        }
    }
    return false;
}

bool cPlActWpnBow::checkLow_Run() {
    if (!canMove()) {
        return false;
    }
    if (!getActParam()->isRun) {
        return false;
    }
    if (mpHuman->isMaster()) {
        u32 moveType = mpHuman->getInputPtr()->mMoveInfo.type;
        if (moveType != 2) {
            return false;
        }
    } else {
        MtVector3 netPos = mpHuman->getContextInterface().getNetPos();
        MtVector3 pos = mpHuman->getWorldPos();
        if ((netPos - pos).lengthSq() <= 22500.0f) {
            return false;
        }
    }
    return true;
}

bool cPlActWpnBow::checkLow_Wait() {
    if (mLowActNo == LOW_ACT_WALK || mLowActNo == LOW_ACT_RUN) {
        if (mpHuman->isMaster()) {
            if (canMove() && mpHuman->getInputPtr()->mMoveInfo.type != 0) {
                return false;
            }
        } else {
            if (canMove() && mNetPosLengthSq >= 400.0f) {
                return false;
            }
        }
        return true;
    }
    return isLowActEnd();
}

__attribute__((weak)) bool cPlActWpnBow::checkLow_Jump() {
    DDON_STUB("cPlActWpnBow::checkLow_Jump")
    return {};
}

bool cPlActWpnBow::checkLow_Fall() {
    if ((static_cast<unsigned int>(mLowActNo - 5) > 1) && !mpHuman->getScrCollisionPtr()->isHitLand()) {
        return true;
    }
    return false;
}

bool cPlActWpnBow::checkLow_Land() {
    if (mIsCheckLand) {
        return mpHuman->getScrCollisionPtr()->isHitLand();
    } else {
        return false;
    }
}

void cPlActWpnBow::initLow_Wait() {
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
}

void cPlActWpnBow::moveLow_Wait() {
    mIdealAccurate = getActParam()->accurateWait;
    setLowerWaitMotion();
    explosionReload(MOT_TYPE());
    if (!getActParam()->isVJump) {
        if (getActParam()->isMovingJump) {
            mpHuman->mIsBowJumpEnable = true;
        }
    } else {
        mpHuman->mIsBowJumpEnable = true;
    }
}

void cPlActWpnBow::initLow_Turn() {
    // Approximate from the ELF
    if (mTurnType != TURN_LEFT) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motTurnR | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
        mTurnFrame = mpHuman->getMotionFrame(0u);
        MtVector3 frame56(mpHuman->getAngle());
        mTurnNow = frame56.y;
        if (!mpHuman->isMaster()) {
            mpHuman->getSlavePtr()->setInterpolateType(7u);
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motTurnL | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
        mTurnFrame = mpHuman->getMotionFrame(0u);
        MtVector3 frame56(mpHuman->getAngle());
        mTurnNow = frame56.y;
        if (!mpHuman->isMaster()) {
            mpHuman->getSlavePtr()->setInterpolateType(7u);
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::moveLow_Turn() {
    DDON_STUB("cPlActWpnBow::moveLow_Turn")
    /* stub */
}

void cPlActWpnBow::initLow_Walk() {
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
}

void cPlActWpnBow::moveLow_Walk() {
    setLowerMotion(&getActParam()->motWalk_Low[0], 10.0f, false, false);
    mIdealAccurate = getActParam()->accurateWalk;
    if (!getActParam()->isVJump) {
        if (getActParam()->isMovingJump) {
            mpHuman->mIsBowJumpEnable = true;
        }
    } else {
        mpHuman->mIsBowJumpEnable = true;
    }
}

void cPlActWpnBow::initLow_Run() {
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
}

void cPlActWpnBow::moveLow_Run() {
    setLowerMotion(&getActParam()->motRun_Low[0], 10.0f, false, false);
    mIdealAccurate = getActParam()->accurateRun;
    if (!getActParam()->isVJump) {
        if (getActParam()->isMovingJump) {
            mpHuman->mIsBowJumpEnable = true;
        }
    } else {
        mpHuman->mIsBowJumpEnable = true;
    }
}

void cPlActWpnBow::initLow_JumpBgn() {
    mIdealAccurate = getActParam()->accurateJump;
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpBgn[mJumpType] | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->getSlavePtr()->setInterpolateType(2u);
}

void cPlActWpnBow::moveLow_JumpBgn() {
    if (!mpHuman->checkSeqCntMotionEnd(0u)) {
        return;
    }
    mIsLowActReq = true;
    mLowActReqNo = LOW_ACT_JUMP;
}

void cPlActWpnBow::initLow_Jump() {
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpNow[mJumpType] | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mMoveRadian = mJumpInitMoveRad;
    mIsCheckLand = true;
    if (mJumpType == JUMP_TYPE_V) {
        mJumpParamCtrl.initializeY(mpHuman, 0u, 11u);
    } else {
        mJumpParamCtrl.initializeMoveRad(mpHuman, 0u, 11u);
    }
}

void cPlActWpnBow::moveLow_Jump() {
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mUpActNo != UP_ACT_END) {
        return;
    }
    if (0.0f >= mpHuman->mVelocity.y) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motFall | 1024), false, 0u, 10.0f, 0.0f, 1.0f);
    }
}

void cPlActWpnBow::initLow_Fall() {
    f32 accy = mpHuman->getComAdjustParam(0u);
    mpHuman->mAcceleration.x = 0.0f;
    mpHuman->mAcceleration.y = accy;
    mpHuman->mAcceleration.z = 0.0f;
    mpHuman->mAcceleration.pad_ = 0.0f;
    mIsCheckLand = true;
    mIdealAccurate = getActParam()->accurateFall;
    if (mUpActNo != UP_ACT_BGN) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motFall | 1024), false, 0u, 10.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpNow[1] | 1024), true, 0u, 10.0f, 5.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(4u);
    }
}

void cPlActWpnBow::moveLow_Fall() {
}

void cPlActWpnBow::initLow_Land() {
    f32 t0 = getMoveSpeed();
    MtVector3 frame56(nDDOMath::calcVelocityXZ(t0, mMoveRadian));
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(getActParam()->motJumpEnd[mJumpType] | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mpHuman->mVelocity.x = MtVector3::Zero.x;
    mpHuman->mVelocity.y = MtVector3::Zero.y;
    mpHuman->mVelocity.z = MtVector3::Zero.z;
    mpHuman->mVelocity.pad_ = 0.0f;
    mpHuman->mAcceleration.x = MtVector3::Zero.x;
    mpHuman->mAcceleration.y = MtVector3::Zero.y;
    mpHuman->mAcceleration.z = MtVector3::Zero.z;
    mpHuman->mAcceleration.pad_ = 0.0f;
    mIdealAccurate = getActParam()->accurateRun;
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(7u);
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    if (mpHuman->getContextPlayerInfo() == nullptr) {
        return;
    }
    if (0.0f >= mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri) {
        mpHuman->getActionRequestPtr()->mRequestActionReq = 28;
    }
}

void cPlActWpnBow::moveLow_Land() {
    if (getActParam()->isMovingShot || (mpHuman->mMotion[1].mSequence[1] & 1) != 0) {
        MtVector3 vel;
        vel = nDDOMath::calcVelocityXZ(getMoveSpeed(), mMoveRadian);
        mpHuman->setVelocity(vel);
    }
    if (mpHuman->checkSeqCntMotionEnd(0)) {
        setLowActEnd();
    }
}

void cPlActWpnBow::finalLow_Land() {
}

__attribute__((weak)) void cPlActWpnBow::setLowAction(cPlActWpnBow::LOW_ACT_NO actNo) {
    DDON_STUB("cPlActWpnBow::setLowAction")
    /* stub */
}

void cPlActWpnBow::moveShijimScopeFilter() {
    if (!mpHuman->isMyPlayer()) {
        return;
    }
    if (getActParam()->epvNoScope >= 0) {
        bool isEnable = false;
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        if (pCamera != nullptr) {
            u32 shijimaCamNo = getActParam()->cameraNoA;
            if (shijimaCamNo == pCamera->getCamImp()->getParam()->mCameraParamListIndex) {
                isEnable = true;
            } else {
                shijimaCamNo = getActParam()->cameraNoB;
                isEnable = shijimaCamNo == pCamera->getCamImp()->getParam()->mCameraParamListIndex;
            }
        }
        if (mpHuman->getJob() == nHuman::JOB_ID_03) {
            if (mpHuman->mpJob03->mArrowNum_Gi == 0) {
                isEnable = false;
            }
        }
        if (pCamera != nullptr &&
            ((mpHuman->getJob() == nHuman::JOB_ID_03 && mSelectedSkillType == SKILL_TYPE_SHIJIMA) ||
             (mpHuman->getJob() == nHuman::JOB_ID_08 && getActParam()->customId == 11))) {
            bool isSame = false;
            s32 nowCameraNo = pCamera->getCamImp()->getParam()->mCameraParamListIndex;
            if (nowCameraNo == getActParam()->cameraNoA) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraNoB) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraShotA) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraShotB) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->cameraNoCharge) {
                isSame = true;
            }
            if (nowCameraNo == getActParam()->camShotEndFrame) {
                isSame = true;
            }
            if (!isSame) {
                isEnable = false;
            }
        }
        if (isEnable) {
            switch (mUpActNo) {
                case UP_ACT_BGN:
                case UP_ACT_SHOT: {
                    bool ck = false;
                    bool isNoCheck = false;
                    if (mpHuman->getJob() == nHuman::JOB_ID_03 && mSelectedSkillType == SKILL_TYPE_SHIJIMA) {
                        if (mUpActNo == UP_ACT_SHOT) {
                            isNoCheck = true;
                        }
                    }
                    if (mpHuman->getJob() == nHuman::JOB_ID_08 && getActParam()->customId == 11) {
                        if (mUpActNo == UP_ACT_SHOT) {
                            isNoCheck = true;
                        }
                    }
                    if (isNoCheck) {
                        ck = true;
                    } else {
                        uModel::Motion* pMot = &mpHuman->mMotion[1];
                        u32 seq = pMot->mSequence[1];
                        if ((seq & 2) != 0) {
                            ck = true;
                        }
                    }
                    if (!ck) {
                        break;
                    }
                }
                case UP_ACT_WAIT:
                case UP_ACT_CHANGE:
                    if (!mIsShijimaEff) {
                        mIsShijimaEff = true;
                        requestScopeSeBgn();
                        u32 epvCtrlIndex;
                        u32 effIndex;
                        if ((getActParam()->efOption & 0x10) != 0) {
                            epvCtrlIndex = 1;
                            effIndex = getActParam()->epvIndex;
                        } else {
                            epvCtrlIndex = mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
                            effIndex = getActParam()->epvIndexSkill;
                        }
                        nHumanActUtility::reqSetSynchronizeEffect(mpHuman, epvCtrlIndex, 0x1000000000000ul, 2, effIndex, getActParam()->epvNoScope, -1, MtVector3::Zero);
                    }
                    mpHuman->mpEffectStatusManager->onSyncFlag(0x1000000000000ul);
                    return;
                default:
                    return;
            }
        }
        requestScopeSeEnd();
    }
    mIsShijimaEff = false;
}

void cPlActWpnBow::requestScopeSeBgn() {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    const s16 t1 = getActParam()->seNoScopeBgn;
    if (getActParam()->seType != nHumanBow::cBowActParam::SE_SKILL) {
        if (t1 > -1) {
            rSoundRequest* t2 = mpHuman->getCommonShlSe();
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    } else {
        if (t1 > -1) {
            rSoundRequest* t3 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    }
}

void cPlActWpnBow::requestScopeSeEnd() {
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    const s16 t1 = getActParam()->seNoScopeEnd;
    if (getActParam()->seType != nHumanBow::cBowActParam::SE_SKILL) {
        if (t1 > -1) {
            rSoundRequest* t2 = mpHuman->getCommonShlSe();
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    } else {
        if (t1 > -1) {
            rSoundRequest* t3 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t3, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::checkUp() {
    DDON_STUB("cPlActWpnBow::checkUp")
    /* stub */
}

bool cPlActWpnBow::checkUp_Wait() {
    return mIsUpActEnd;
}

__attribute__((weak)) bool cPlActWpnBow::checkUp_Shot() {
    DDON_STUB("cPlActWpnBow::checkUp_Shot")
    return {};
}

bool cPlActWpnBow::checkUp_Change() {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    if (t0->isMaster()) {
        if (t0->uDDOModel::mIsPlayer) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
                return false;
            }
        }
    }
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) != 0) {
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376)) + 40)) == 3) {
            if (mpHuman->mpJob03->mArrowNum_Gi == 0) {
                return false;
            }
        }
    }
    uHuman* v2_0;
    unsigned long v2_1;
    if (!reserveSkillChange(false)) {
        return false;
    } else {
        v2_0 = mpHuman;
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) == 0) {
            goto region_2254b4;
        } else {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 40)) != 3) {
                goto region_2254b4;
            } else {
                if (static_cast<unsigned int>(mRsvSkillType - 2) <= 1) {
                    if ((mRsvSkillType - 2) == -1) {
                        goto region_2254b4;
                    } else {
                        if ((mRsvSkillType - 2) > 1) {
                            goto region_2254b4;
                        } else {
                            if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 3608)) == -1) {
                                goto region_2254b4;
                            } else {
                                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 3608)) > 1) {
                                    goto region_2254b4;
                                } else {
                                    v2_1 = (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + (static_cast<long>(static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 3608))) * 4)) + (static_cast<long>(mRsvSkillType - 2) * 8)) + 3576ul;
                                }
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned int>(mRsvSkillType) > 1) {
                        goto region_2254b4;
                    } else {
                        if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 3608)) == -1) {
                            goto region_2254b4;
                        } else {
                            if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 3608)) > 1) {
                                goto region_2254b4;
                            } else {
                                v2_1 = (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + (static_cast<long>(static_cast<int>(mRsvSkillType)) * 8)) + (static_cast<long>(static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v2_0) + 13376)) + 3608))) * 4)) + 3592ul;
                            }
                        }
                    }
                }
            }
        }
    }
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 0)) <= 14u) {
        if (((25216u >> ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_1) + 0)) & 31u)) & 1u) != 0) {
            mRsvSkillType = SKILL_TYPE_NONE;
            return false;
        }
    }
    region_2254b4:;
    SKILL_TYPE v5_2;
    if (mUpActNo == UP_ACT_SHOT) {
        if (getActParam()->isShotRetNml) {
            v5_2 = mRsvSkillType;
            goto region_225500;
        }
    }
    SKILL_TYPE v6_1;
    if (mRsvSkillType != mSelectedSkillType) {
        v5_2 = mRsvSkillType;
    } else {
        mSelectedSkillType = SKILL_TYPE_NONE;
        v6_1 = SKILL_TYPE_NONE;
        goto region_225535;
    }
    region_225500:;
    mSelectedSkillType = v5_2;
    const nHumanBow::cBowActParam* * v7_1;
    if (v5_2 != SKILL_TYPE_SHIJIMA) {
        if (v5_2 == SKILL_TYPE_NORMAL_CHANGE) {
            v7_1 = &mpNmlActParam;
        } else {
            if (v5_2 != SKILL_TYPE_NORMAL_2) {
                v6_1 = v5_2;
                goto region_225535;
            }
            v7_1 = &mpNml2ActParam;
        }
    } else {
        v7_1 = &mpShijimaParam;
    }
    goto region_225548;
    region_225535:;
    v7_1 = &mCSActParamPtrs.elems[static_cast<unsigned int>((static_cast<unsigned int>(v6_1) <= 3) ? v6_1 : SKILL_TYPE_0)];
    region_225548:;
    if ((*v7_1) == nullptr) {
        goto region_225573;
    } else {
        if (!(*v7_1)->isNoAir) {
            goto region_225573;
        } else {
            u64 v8_0;
            if ((v2_0->mObjStatusOld & 2ul) != 0) {
                v8_0 = v2_0->mObjStatusOld;
            } else {
                if (static_cast<unsigned int>(mLowActNo - 4) <= 2) {
                    v8_0 = static_cast<unsigned int>(mLowActNo - 4);
                } else {
                    goto region_225573;
                }
            }
        }
    }
    mRsvSkillType = SKILL_TYPE_NONE;
    mSelectedSkillType = SKILL_TYPE_NONE;
    return false;
    region_225573:;
    setupSkillChange(true, false);
    return true;
}

bool cPlActWpnBow::checkUp_End() {
    if (mpAimCheck == nullptr && mpHuman->isMaster()) {
        return true;
    }
    switch (mUpActNo) {
    case UP_ACT_BGN:
    case UP_ACT_SHOT:
    case UP_ACT_CHANGE: {
        uModel::Motion* pMot = &mpHuman->mMotion[1];
        u32 seq = pMot->mSequence[1];
        if ((seq & 0x80) == 0) {
            return false;
        }
        break;
    }
    default:
        break;
    }
    if (mpHuman->isMyPlayer()) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mIsEnableMenuUI) {
            return true;
        }
    }
    if (mIsShotRsv) {
        return false;
    }
    if (mRsvSkillType != SKILL_TYPE_NONE) {
        return false;
    }
    switch (mSelectedSkillType) {
    case SKILL_TYPE_NONE:
    case SKILL_TYPE_0:
    case SKILL_TYPE_1:
    case SKILL_TYPE_2:
    case SKILL_TYPE_3:
    case SKILL_TYPE_SHIJIMA:
        if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon || mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
            return false;
        }
        break;
    case SKILL_TYPE_NORMAL_2:
        if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
            return false;
        }
        break;
    default:
        if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
            return false;
        }
        if (mpHuman->getJob() == nHuman::JOB_ID_03 && mpHuman->mpJob03->mArrowNum_Gi == 0 && mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
            return false;
        }
        break;
    }
    return true;
}

bool cPlActWpnBow::checkUp_Reload() {
    uHuman* t1 = mpHuman;
    if (t1->getContextPlayerInfo() == nullptr) {
        return false;
    }
    if (t1->getContextPlayerInfo()->mCurrentJob_pri != nHuman::JOB_ID_03) {
        return false;
    }
    if (t1->isMaster() && t1->mIsPlayer) {
        if (*reinterpret_cast<const bool*>(reinterpret_cast<const char*>(sGUI::getInstance()) + 0x2244)) {
            return false;
        }
    }
    if (mLowActNo == LOW_ACT_JUMP || mLowActNo == LOW_ACT_FALL) {
        return false;
    }
    do {
        if (mUpActNo == UP_ACT_SHOT) {
            if (mpHuman->getContextPlayerInfo() != nullptr) {
                if (mpHuman->getContextPlayerInfo()->mBaseInfo.mStamina_pri <= 0.0f) {
                    return false;
                }
            }
            if (getActParam()->isShotRetNml) {
                break;
            }
        }
        if (mChargeLv < getActParam()->usableLv) {
            return false;
        }
    } while (false);
    bool ck = true;
    if (mUpActNo == UP_ACT_BGN || mUpActNo == UP_ACT_SHOT) {
        uModel::Motion* pMot = &mpHuman->mMotion[MOT_BLEND1];
        u32 seq = *reinterpret_cast<const u32*>(reinterpret_cast<const char*>(pMot) + 0x144);
        if ((seq & 0x400u) != 0) {
            if ((mpHuman->getInputPtr()->mBtnInfo.trg.special0 | mpHuman->getInputPtr()->mBtnInfo.trg.special1) != 0) {
                mIsReloadRsv = true;
            }
        }
        ck = (seq & 0x200u) != 0;
    }
    if (!ck) {
        return false;
    }
    if ((mpHuman->getInputPtr()->mBtnInfo.trg.special0 | mpHuman->getInputPtr()->mBtnInfo.trg.special1) != 0 || mIsReloadRsv) {
        mIsReloadRsv = false;
        return true;
    }
    return false;
}

__attribute__((weak)) bool cPlActWpnBow::checkUp_CustomSkill() {
    DDON_STUB("cPlActWpnBow::checkUp_CustomSkill")
    return {};
}

void cPlActWpnBow::moveCharge() {
    // Approximate from the ELF
    if (!mIsChargeReset) {
        if ((mUpActNo | 2) != 6) {
            if (getActParam()->maxChargeLv != 0) {
                if (mpHuman->isMaster()) {
                    if (mChargeLv < getActParam()->maxChargeLv) {
                        if (mChargeLv < mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            mChargeLv = mChargeLv + 1u;
                            setChargeCompEfct();
                            if ((getActParam()->efOption & 1u) != 0) {
                                if (mChargeLv == getActParam()->maxChargeLv) {
                                    if (mpEfcHandleCharge != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2u);
                                        mpEfcHandleCharge = nullptr;
                                    }
                                    if (mpEfcHandleChargeSkill != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2u);
                                        mpEfcHandleChargeSkill = nullptr;
                                    }
                                }
                            }
                            if (getActParam()->seType == nHumanBow::cBowActParam::SE_CMN) {
                                const short t1 = getActParam()->seNoChargeCmp[0];
                                if (t1 > -1) {
                                    rSoundRequest* t2 = mpHuman->getCommonShlSe();
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                }
                            } else {
                                if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
                                    if (mChargeLv != 0) {
                                        if (mChargeLv <= 5u) {
                                            short t3 = getActParam()->seNoChargeCmp[mChargeLv - 1u];
                                            if (t3 > -1) {
                                                rSoundRequest* t4 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t4, t3, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mShlSetLv < getActParam()->maxChargeLv) {
                        if (mChargeLv < mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            mChargeLv = mChargeLv + 1u;
                            setChargeCompEfct();
                            if ((getActParam()->efOption & 1u) != 0) {
                                if (mChargeLv == getActParam()->maxChargeLv) {
                                    if (mpEfcHandleCharge != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2u);
                                        mpEfcHandleCharge = nullptr;
                                    }
                                    if (mpEfcHandleChargeSkill != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2u);
                                        mpEfcHandleChargeSkill = nullptr;
                                    }
                                }
                            }
                            if (getActParam()->seType == nHumanBow::cBowActParam::SE_CMN) {
                                const short t1 = getActParam()->seNoChargeCmp[0];
                                if (t1 > -1) {
                                    rSoundRequest* t2 = mpHuman->getCommonShlSe();
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                }
                            } else {
                                if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
                                    if (mChargeLv != 0) {
                                        if (mChargeLv <= 5u) {
                                            short t3 = getActParam()->seNoChargeCmp[mChargeLv - 1u];
                                            if (t3 > -1) {
                                                rSoundRequest* t4 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t4, t3, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        cpChargeCtrl* t0 = mpHuman->getChargeCtrlPtr();
        t0->mNowChargeLevel = 0;
        t0->mCharge_Gi[4] = 0.0f;
        t0->mCharge_Gi[2] = 0.0f;
        t0->mCharge_Gi[3] = 0.0f;
        t0->mCharge_Gi[0] = 0.0f;
        t0->mCharge_Gi[1] = 0.0f;
        mChargeLv = 0;
        mIsChargeReset = false;
        if ((mUpActNo | 2) != 6) {
            if (getActParam()->maxChargeLv != 0) {
                if (mpHuman->isMaster()) {
                    if (mChargeLv < getActParam()->maxChargeLv) {
                        if (mChargeLv < mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            mChargeLv = mChargeLv + 1u;
                            setChargeCompEfct();
                            if ((getActParam()->efOption & 1u) != 0) {
                                if (mChargeLv == getActParam()->maxChargeLv) {
                                    if (mpEfcHandleCharge != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2u);
                                        mpEfcHandleCharge = nullptr;
                                    }
                                    if (mpEfcHandleChargeSkill != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2u);
                                        mpEfcHandleChargeSkill = nullptr;
                                    }
                                }
                            }
                            if (getActParam()->seType == nHumanBow::cBowActParam::SE_CMN) {
                                const short t1 = getActParam()->seNoChargeCmp[0];
                                if (t1 > -1) {
                                    rSoundRequest* t2 = mpHuman->getCommonShlSe();
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                }
                            } else {
                                if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
                                    if (mChargeLv != 0) {
                                        if (mChargeLv <= 5u) {
                                            short t3 = getActParam()->seNoChargeCmp[mChargeLv - 1u];
                                            if (t3 > -1) {
                                                rSoundRequest* t4 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t4, t3, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (mShlSetLv < getActParam()->maxChargeLv) {
                        if (mChargeLv < mpHuman->getChargeCtrlPtr()->mNowChargeLevel) {
                            mChargeLv = mChargeLv + 1u;
                            setChargeCompEfct();
                            if ((getActParam()->efOption & 1u) != 0) {
                                if (mChargeLv == getActParam()->maxChargeLv) {
                                    if (mpEfcHandleCharge != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2u);
                                        mpEfcHandleCharge = nullptr;
                                    }
                                    if (mpEfcHandleChargeSkill != nullptr) {
                                        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2u);
                                        mpEfcHandleChargeSkill = nullptr;
                                    }
                                }
                            }
                            if (getActParam()->seType == nHumanBow::cBowActParam::SE_CMN) {
                                const short t1 = getActParam()->seNoChargeCmp[0];
                                if (t1 > -1) {
                                    rSoundRequest* t2 = mpHuman->getCommonShlSe();
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t2, t1, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                }
                            } else {
                                if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
                                    if (mChargeLv != 0) {
                                        if (mChargeLv <= 5u) {
                                            short t3 = getActParam()->seNoChargeCmp[mChargeLv - 1u];
                                            if (t3 > -1) {
                                                rSoundRequest* t4 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
                                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(t4, t3, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 2);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::moveUp() {
    DDON_STUB("cPlActWpnBow::moveUp")
    /* stub */
}

void cPlActWpnBow::initUp_Bgn() {
}

__attribute__((weak)) void cPlActWpnBow::moveUp_Bgn() {
    DDON_STUB("cPlActWpnBow::moveUp_Bgn")
    /* stub */
}

void cPlActWpnBow::initUp_Wait() {
    if (mpHuman->isMaster() && getActParam()->isCoreSearch) {
        // workaround
        mpCoreSearch = static_cast<uCorePointSearch*>(sUnitManager::newDDOModel(uCorePointSearch::DTI, nullptr).mpUnit);
        if (mpCoreSearch != nullptr) {
            mpCoreSearch->setOwner(mpHuman);
            sUnit::getInstance()->addBottom(LINE_13, mpCoreSearch, sUnitExt::GPT_SHELL1);
            uCorePointSearch::cCoreSearchInfo info;
            info.mprColRes = mpHuman->getObjCollisionPtr()->getResource(1);
            info.mIndex = getActParam()->coreSearchNodeNo;
            info.mRadius = getActParam()->coreSearchRadius;
            info.mOffset0 = MtVector3(0.0f, 0.0f, 500.0f);
            info.mOffset1 = MtVector3(0.0f, 0.0f, getActParam()->checkLength);
            mpCoreSearch->initCoreSearch(info);
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == 11) {
        mJob03Cs11ShotNum = 0;
        mJob03Cs11ShotAddMotSpeed = 0.0f;
        if (mpEfcSpecial != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
            mpEfcSpecial = nullptr;
        }
    }
}

void cPlActWpnBow::moveUp_Wait() {
    mpHuman->mIsBowAimUpWait = true;
    setUpperWaitMotion();
}

void cPlActWpnBow::finalUp_Wait() {
    if (mpCoreSearch == nullptr) {
        return;
    }
    mpCoreSearch->kill();
    mpCoreSearch = nullptr;
}

__attribute__((weak)) void cPlActWpnBow::initUp_Shot() {
    DDON_STUB("cPlActWpnBow::initUp_Shot")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveUp_Shot() {
    DDON_STUB("cPlActWpnBow::moveUp_Shot")
    /* stub */
}

void cPlActWpnBow::finalUp_Shot() {
    mIsFinishShot = false;
    if (mpHuman->mpContextPlayerInfo == nullptr) {
        return;
    }
    if (mpHuman->mpContextPlayerInfo->mCurrentJob_pri != 3) {
        return;
    }
    if (getActParam()->customId == 2) {
        mpHuman->getObjCollisionPtr()->killNode(1u, 34u);
    } else {
        mpHuman->getObjCollisionPtr()->killNode(1u, 31u);
    }
}

void cPlActWpnBow::initup_Change() {
    if (getActParam()->customId != 0) {
        mpHuman->setCstmMotionSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
    }
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    if (mpEfcSpecial != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
        mpEfcSpecial = nullptr;
    }
    stopMgcBowKamaeSe();
    mJob03Cs11ShotNum = 0;
    mJob03Cs11ShotAddMotSpeed = 0.0f;
    if (mpHuman->isMyPlayer()) {
        uCamera* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
        if (pCamera != nullptr) {
            MtVector3 vec = pCamera->getTargetPos() - pCamera->getCameraPos();
            vec.setLength(getActParam()->checkLength);
            MtVector3 aimPos = pCamera->getCameraPos() + vec;
            mpHuman->setBowNetAimPos(aimPos);
        }
    }
    shlSetEnd();
}

void cPlActWpnBow::moveUp_Change() {
    if (mUpRoutine2 != 0) {
        if (mUpRoutine2 == 1) {
            if (mpHuman->mMotion[1].mFrame > getActParam()->chargeBgnFrameChange) {
                initChargeEfct();
                mUpRoutine2 = 2;
            }
        } else {
            if (mUpRoutine2 != 2) {
                return;
            }
        }
    } else {
        const nHumanBow::cBowActParam* v2_0 = getActParam();
        mpActParamTemp = v2_0;
        const u8* v2_1;
        if (mLowActNo != LOW_ACT_WAIT) {
            v2_1 = &v2_0->motChange_Up[mMoveDir];
        } else {
            v2_1 = &v2_0->motChange_UpWait;
        }
        f32 v3_2 = v2_0->changeSpeed;
        const u8* v3_1;
        if (!mIsFinishShot) {
            v3_1 = v2_1;
        } else {
            v3_1 = &v2_0->motFinishShot_Up;
        }
        mpHuman->setDDOMotion(MOT_BLEND1, static_cast<u32>((*v3_1) | 1024), true, 0u, 3.0f, 0.0f, v3_2);
        mIsLowerMotReset = true;
        mUpRoutine2 = 1;
        return;
    }
    setUpperChangeMotion(true, false);
    if (mpHuman->mMotion[1].isMotionNextEnd()) {
        mIsUpActEnd = true;
    }
}

void cPlActWpnBow::initUp_End() {
    evEnd();
    if (mpEfcHandleCharge != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, 2);
        mpEfcHandleCharge = nullptr;
    }
    if (mpEfcHandleChargeSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, 2);
        mpEfcHandleChargeSkill = nullptr;
    }
    if (mpEfcHandleLandMark != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleLandMark, 4);
        mpEfcHandleLandMark = nullptr;
    }
    if (mpEfcHandleFilter != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleFilter, 2);
        mpEfcHandleFilter = nullptr;
    }
    if (mpEfcKamaeHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcKamaeHandle, 4);
        mpEfcKamaeHandle = nullptr;
    }
    if (mpEfcSpecial != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcSpecial, 4);
        mpEfcSpecial = nullptr;
    }
    stopMgcBowKamaeSe();
    if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
        requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    } else {
        requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
    }
    requestScopeSeEnd();
    if (mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == 12) {
        mIsEndMotion = true;
        mEndMotUp = getActParam()->motEnd_Up;
        mEndMotLow = getActParam()->motEnd_Low;
    }
    mSelectedSkillType = SKILL_TYPE_NONE;
    setupSkillChange(false, false);
    mIsFallEnd = true;
    if (mpHuman->isObjStatusOld(0x10000)) {
        mpHuman->setDDOMotion(MOT_BLEND1, 0x301, false, 0, 10.0f, 0.0f, 1.0f);
    }
    endCharge();
    mUpActNo = UP_ACT_END;
    clearReserve();
}

void cPlActWpnBow::moveUp_End() {
    if (mIsEndMotion) {
        if (this->cAction::mRno0 == 1) {
            if ((mpHuman->mMotion[0].mSequence[1] & 1u) != 0) {
                endActionNoSend();
            }
            if (isActionMotionEnd(MOT_BASE)) {
                endActionNoSend();
            }
        } else {
            if (this->cAction::mRno0 == 0) {
                mpHuman->setDDOMotion(MOT_BASE, mEndMotLow | 1024u, true, 0u, -1.0f, 0.0f, 1.0f);
                mpHuman->setDDOMotion(MOT_BLEND1, mEndMotUp | 1024u, true, 0u, -1.0f, 0.0f, 1.0f);
                this->cAction::mRno0 = static_cast<unsigned char>(this->cAction::mRno0 + 1);
            }
        }
    } else {
        if ((mpHuman->mObjStatusOld & 1ul) != 0) {
            if (static_cast<unsigned int>(mLowActNo) <= 3) {
                endActionNoSend();
            }
        } else {
            if (mIsFallEnd) {
                if (0.0f > mpHuman->mVelocity.y) {
                    mpHuman->getActionRequestPtr()->mFallAction = 25;
                    mpHuman->getActionRequestPtr()->mFallActionReq = 25;
                }
            }
        }
    }
}

void cPlActWpnBow::initUp_Reload() {
    setUpperShotMotion(false, true, nullptr);
    endCharge();
    if (getActParam()->isShotRetNml) {
        if (getActParam()->seType == nHumanBow::cBowActParam::SE_SKILL) {
            requestSkillSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        } else {
            requestCmnSE(getActParam()->seNoSkillEnd, mpHuman->getWorldPos());
        }
    }
    requestScopeSeEnd();
    mpHuman->getActionRequestPtr()->requestAction(8200);
    if (!getActParam()->isShotRetNml) {
        if (mpHuman->mpJob03 != nullptr) {
            switch (mSelectedSkillType) {
                case SKILL_TYPE_0:
                case SKILL_TYPE_1:
                case SKILL_TYPE_2:
                case SKILL_TYPE_3:
                    mpHuman->mpJob03->setReserveCustomSkill(mSelectedSkillType);
                    break;
                default:
                    break;
            }
        }
    }
}

void cPlActWpnBow::moveUp_Reload() {
}

__attribute__((weak)) void cPlActWpnBow::initUp_CustomSkill() {
    DDON_STUB("cPlActWpnBow::initUp_CustomSkill")
    /* stub */
}

void cPlActWpnBow::moveUp_CustomSkill() {
}

__attribute__((weak)) void cPlActWpnBow::initUp_ShotSub() {
    DDON_STUB("cPlActWpnBow::initUp_ShotSub")
    /* stub */
}

cPlActWpnBow::SKILL_TYPE cPlActWpnBow::getTrgForceCancelCustomSkillType() {
    if (mpHuman->getJob() != nHuman::JOB_ID_03) {
        return SKILL_TYPE_NONE;
    }
    SKILL_TYPE type = SKILL_TYPE_NONE;
    nHuman::CUSTOM_SKILL_PALLET skillPalletNo = nHuman::CUSTOM_SKILL_PALLET_NONE;
    bool isRightPallet = false;
    bool isFind = mpHuman->getCustomSkillPalletFromSkillID(nHuman::CUSTOM_SKILL_ID_09, skillPalletNo, isRightPallet);
    if (isFind) {
        SKILL_TYPE cs09Type = SKILL_TYPE_NONE;
        if (isRightPallet) {
            if (skillPalletNo == nHuman::CUSTOM_SKILL_PALLET_1) {
                cs09Type = SKILL_TYPE_0;
            } else {
                cs09Type = SKILL_TYPE_1;
            }
        } else {
            if (skillPalletNo == nHuman::CUSTOM_SKILL_PALLET_1) {
                cs09Type = SKILL_TYPE_2;
            } else {
                cs09Type = SKILL_TYPE_3;
            }
        }
        switch (cs09Type) {
        case SKILL_TYPE_0:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill0) {
                type = SKILL_TYPE_0;
            }
            break;
        case SKILL_TYPE_1:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill1) {
                type = SKILL_TYPE_1;
            }
            break;
        case SKILL_TYPE_2:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill2) {
                type = SKILL_TYPE_2;
            }
            break;
        case SKILL_TYPE_3:
            if (mpHuman->getInputPtr()->mBtnInfo.trg.customSkill3) {
                type = SKILL_TYPE_3;
            }
            break;
        default:
            break;
        }
    }
    return type;
}

__attribute__((weak)) void cPlActWpnBow::calcTargetPos() {
    DDON_STUB("cPlActWpnBow::calcTargetPos")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::setShl(s32 group, s32 no, f32 degX, f32 degY, f32 wait) {
    DDON_STUB("cPlActWpnBow::setShl")
    /* stub */
}

bool cPlActWpnBow::canSetShl() {
    return mUpActNo != UP_ACT_END;
}

void cPlActWpnBow::setShlSubAfter(uShlBase* pShl) {
    if (pShl != nullptr) {
        const MtDTI& t0 = pShl->getDTI();
        MT_CTSTR v0_1 = uShlArrowRainCtrl::DTI.mName;
        const MtDTI* v0_0 = &t0;
        const MtDTI* v1_0;
        for (;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    const MtDTI& t1 = pShl->getDTI();
                    MT_CTSTR v1_1 = uShlGenerator::DTI.mName;
                    v1_0 = &t1;
                    for (;;) {
                        if (v1_1 != v1_0->mName) {
                            if (v1_0->mpParent != nullptr) {
                                v1_0 = v1_0->mpParent;
                            } else {
                                goto loop_22a2ca_end;
                            }
                        } else {
                            uShlGenerator* pShlGen = static_cast<uShlGenerator*>(pShl);
                            pShlGen->mShlSetLimit = mUseArrowNum;
                            goto loop_22a2ca_end;
                        }
                    }
                    break;
                }
            } else {
                uShlArrowRainCtrl* pArrowRainCtrl = static_cast<uShlArrowRainCtrl*>(pShl);
                pArrowRainCtrl->mUseArrowNum = mUseArrowNum;
                break;
            }
        }
        loop_22a2ca_end:;
        if (getActParam()->customId == 11) {
            const MtDTI& t2 = pShl->getDTI();
            MT_CTSTR v3_1 = uShlDividedCalled::DTI.mName;
            for (const MtDTI* v3_0 = &t2;;) {
                if (v3_1 != v3_0->mName) {
                    if (v3_0->mpParent != nullptr) {
                        v3_0 = v3_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    uShlDividedCalled* pShlDiv = static_cast<uShlDividedCalled*>(pShl);
                    pShlDiv->mDivideValue = static_cast<u32>(mBowNetBit & 240);
                    return;
                }
            }
        }
    }
}

const nHumanBow::cBowActParam* cPlActWpnBow::searchBowActParam(s32 actIndex) {
    const nHumanBow::stBowActParamIndex* pTbl;
    u32 tblNum = 0;
    u32 job = mpHuman->getJob();
    switch (job) {
    default:
        endAction();
        return nullptr;
    case nHuman::JOB_ID_03:
        pTbl = ::nHumanBow::shortbowActParamIndexTbl;
        tblNum = 32;
        switch (actIndex) {
        case -1:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 0);
        case -2:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 1);
        case -3:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 2);
        case -4:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 3);
        }
        break;
    case nHuman::JOB_ID_08:
        pTbl = ::nHumanBow::magicbowActParamIndexTbl;
        tblNum = 32;
        switch (actIndex) {
        case -1:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 0);
        case -2:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 1);
        case -3:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 2);
        case -4:
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), 3);
        }
        break;
    }
    s32 lv = mpHuman->getCustomSkillLv(static_cast<nHuman::CUSTOM_SKILL_ENUM>(actIndex));
    nHumanBow::SKILL_USE_LV useLv = nHumanBow::SKILL_USE_LV_NO_SKILL;
    if (lv < nHuman::HM_SKILL_LV_06) {
        useLv = nHumanBow::SKILL_USE_LV_1;
    } else {
        useLv = nHumanBow::SKILL_USE_LV_2;
    }
    for (u32 i = 1; i < tblNum; i++) {
        if (pTbl[i].actId == actIndex && pTbl[i].useLv == useLv) {
            return sPlayerManager::getInstance()->getBowActParam(static_cast<nHumanBow::BOW_ACT_KIND>(mpParam->getParam0()), pTbl[i].paramIndex);
        }
    }
    return mpNmlActParam;
}

__attribute__((weak)) cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no) {
    DDON_STUB("cPlActWpnBow::setEffect")
    return nullptr;
}

cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no, uDDOModel* pParent) {
    if (no < 0) {
        return nullptr;
    }
    sEffectExt::EfcParam param;
    param.setParent(pParent, -1);
    param.setMaterialFlag(getElementMaterialFlag());
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(prEpv, index, no, param, mpHuman);
}

cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no, const MtVector3& pos, f32 scale) {
    if (no < 0) {
        return nullptr;
    }
    sEffectExt::EfcParam param;
    param.setPos(pos);
    param.setScale(scale);
    param.setMaterialFlag(getElementMaterialFlag());
    return static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(prEpv, index, no, param, mpHuman);
}

void cPlActWpnBow::setShotEfct() {
    u32 isPlConst = getActParam()->efOption & nHumanBow::cBowActParam::EO_CMN_SHOT_CONST_PL;
    if (mChargeLv == 0 && getActParam()->epvNoShot >= 0) {
        if (isPlConst) {
            setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoShot, mpHuman);
        } else {
            setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoShot);
        }
    }
    
    if (mChargeLv != 0 && mChargeLv <= nHumanBow::cBowActParam::CHARGE_LV_NUM) {
        bool isJust = getActParam()->epvNoJustShot >= 0 && (mpHuman->isMaster()
            ? mpHuman->getChargeCtrlPtr()->cheackJust()
            : (mBowNetBit & nHumanBow::stNetData::BOW_BIT_CHARGE_JUST) != 0);
        if (!isJust) {
            if (getActParam()->epvNoChargeShotCs[mChargeLv - 1u] >= 0) {
                if (isPlConst) {
                    setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeShotCs[mChargeLv - 1u], mpHuman);
                } else {
                    setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeShotCs[mChargeLv - 1u]);
                }
            }
        } else {
            if (isPlConst) {
                setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoJustShot, mpHuman);
            } else {
                setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoJustShot);
            }
        }
    }
}

bool cPlActWpnBow::canBowActEnd() {
    if (mUpActNo == UP_ACT_BGN) {
        return false;
    }
    if (mUpActNo == UP_ACT_SHOT) {
        if ((mpHuman->mMotion[1].mSequence[0] & 0x4000000) == 0) {
            return false;
        }
    } else if (mUpActNo == UP_ACT_END) {
        return false;
    }
    return (mpHuman->getInputPtr()->mBtnInfo.on.raw & 8) == 0;
}

void cPlActWpnBow::setLowerWaitMotion() {
    if (mIsEndMotion) {
        return;
    }
    bool isForceSet = false;
    if (mIsLowerMotReset) {
        mIsLowerMotReset = false;
        isForceSet = true;
    }
    switch (mUpActNo) {
    case UP_ACT_BGN: {
        f32 frm = mpHuman->mMotion[1].getFrame();
        f32 nextMax;
        nMotion::MOTION_INFO* pMi = mpHuman->getMotionInfo(getActParam()->motBgn_Low | 1024);
        if (pMi != nullptr) {
            nextMax = static_cast<f32>(pMi->frame_num - 1);
            if (frm >= nextMax) {
                frm = 0.0f;
            }
        }
        if (!mIsUpActEnd) {
            setMotion(0, getActParam()->motBgn_Low, isForceSet, 0, 10.0f, frm, 1.0f);
        }
        return;
    }
    case UP_ACT_SHOT: {
        u32 motNo_up;
        bool isJob03Cs12 = mpHuman->getJob() == nHuman::JOB_ID_03 && getActParam()->customId == nHuman::CUSTOM_SKILL_ID_12;
        motNo_up = getActParam()->motWaitShot_Up;
        f32 frm = getMotionFrame(1, motNo_up);
        u32 motNo_low = mIsFinishShot ? getActParam()->motFinishShot_Low : getActParam()->motWaitShot_Low;
        if (isJob03Cs12) {
            if (mIsMissShot) {
                motNo_low = 1165;
            }
        }
        setMotion(0, motNo_low, isForceSet, 0, 10.0f, frm, 1.0f);
        return;
    }
    case UP_ACT_CHANGE: {
        f32 frm = getMotionFrame(1, getActParam()->motChange_UpWait);
        setMotion(0, getActParam()->motChange_Low, isForceSet, 0, 10.0f, frm, 1.0f);
        return;
    }
    case UP_ACT_END: {
        f32 frm = getMotionFrame(1, getActParam()->motEnd_Up);
        setMotion(0, getActParam()->motEnd_Low, isForceSet, 0, 10.0f, frm, 1.0f);
        return;
    }
    default:
        break;
    }
    setMotion(0, getActParam()->motWait_Low, isForceSet, 0, 10.0f, 0.0f, 1.0f);
}

__attribute__((weak)) void cPlActWpnBow::setUpperWaitMotion() {
    DDON_STUB("cPlActWpnBow::setUpperWaitMotion")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::setUpperShotMotion(bool isFrameContinue, bool forcible, const nHumanBow::cBowActParam* pActParam) {
    DDON_STUB("cPlActWpnBow::setUpperShotMotion")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::setUpperChangeMotion(bool isFrameContinue, bool forcible) {
    DDON_STUB("cPlActWpnBow::setUpperChangeMotion")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::setLowerMotion(const u8* motTbl, f32 hokan, bool forcible, bool baseSet) {
    DDON_STUB("cPlActWpnBow::setLowerMotion")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::shlSetReq() {
    DDON_STUB("cPlActWpnBow::shlSetReq")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::shlSetMove() {
    DDON_STUB("cPlActWpnBow::shlSetMove")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::initCharge() {
    DDON_STUB("cPlActWpnBow::initCharge")
    /* stub */
}

void cPlActWpnBow::initChargeEfct() {
    if (mpEfcHandleCharge != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleCharge, sEffectExt::EFC_END_TYPE_KILL);
        mpEfcHandleCharge = nullptr;
    }
    if (mpEfcHandleChargeSkill != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandleChargeSkill, sEffectExt::EFC_END_TYPE_KILL);
        mpEfcHandleChargeSkill = nullptr;
    }
    if ((getActParam()->efOption & nHumanBow::cBowActParam::EO_CHARGE_EF_WPN) != 0) {
        if (getActParam()->epvNoCharge >= 0) {
            mpEfcHandleCharge = setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoCharge);
        } else if (getActParam()->epvNoChargeStart >= 0) {
            mpEfcHandleChargeSkill = setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeStart);
        }
    } else {
        if (getActParam()->epvNoCharge >= 0) {
            mpEfcHandleCharge = setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoCharge, mpHuman);
        } else if (getActParam()->epvNoChargeStart >= 0) {
            mpEfcHandleChargeSkill = setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeStart, mpHuman);
        }
    }
    switch (getActParam()->seType) {
    case nHumanBow::cBowActParam::SE_SKILL: {
        s32 t1 = getActParam()->seNoChargeBgn;
        if (t1 >= 0) {
            rSoundRequest* t2 = mpHuman->getCstmShlSe(static_cast<nHuman::CUSTOM_SKILL_ENUM>(getActParam()->customId));
            static_cast<sSoundExt*>(sSound::mpInstance)->requestSeEx(t2, t1, mpHuman, mpHuman, 2);
        }
        break;
    }
    case nHumanBow::cBowActParam::SE_CMN: {
        s32 t3 = getActParam()->seNoChargeBgn;
        if (t3 >= 0) {
            rSoundRequest* t4 = mpHuman->getCommonShlSe();
            static_cast<sSoundExt*>(sSound::mpInstance)->requestSeEx(t4, t3, mpHuman, mpHuman, 2);
        }
        break;
    }
    }
}

f32 cPlActWpnBow::getChargeFrame() const {
    return getActParam()->chargeFrames[mChargeLv];
}

void cPlActWpnBow::setChargeCompEfct() {
    // Approximate from the ELF
    uDDOModel* pParent = mpHuman;
    if ((getActParam()->efOption & 2u) != 0) {
        if (pParent->mpEquip != nullptr) {
            uWeapon* t0 = pParent->mpEquip->getWeapon(0u);
            if (mChargeLv == 1) {
                setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoChargeComp, static_cast<uDDOModel*>(t0));
            }
            if (mChargeLv != 0) {
                if (mChargeLv <= 5u) {
                    setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeCompCs[mChargeLv - 1u], static_cast<uDDOModel*>(t0));
                }
            }
        } else {
            if (mChargeLv == 1) {
                setEffect(mprEpvCmn, getActParam()->epvIndex, getActParam()->epvNoChargeComp, static_cast<uDDOModel*>(nullptr));
            }
            if (mChargeLv != 0) {
                if (mChargeLv <= 5u) {
                    setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeCompCs[mChargeLv - 1u], static_cast<uDDOModel*>(nullptr));
                }
            }
        }
    } else {
        if (mChargeLv != 0) {
            if (mChargeLv <= 5u) {
                setEffect(mprEpvSkill, getActParam()->epvIndexSkill, getActParam()->epvNoChargeCompCs[mChargeLv - 1u], pParent);
            }
        }
    }
}

f32 cPlActWpnBow::getAccurateAdd() {
    return 0.0f;
}

__attribute__((weak)) void cPlActWpnBow::calcShootVec(MtVector3& vec, f32 degX, f32 degY) {
    DDON_STUB("cPlActWpnBow::calcShootVec")
    /* stub */
}

__attribute__((weak)) f32 cPlActWpnBow::getMoveSpeed() {
    DDON_STUB("cPlActWpnBow::getMoveSpeed")
    return {};
}

u32 cPlActWpnBow::getShlElement() {
    return 0;
}

__attribute__((weak)) void cPlActWpnBow::checkCriticalRange() {
    DDON_STUB("cPlActWpnBow::checkCriticalRange")
    /* stub */
}

void cPlActWpnBow::requestMgcBowKamaeSe() {
    static_cast<sSoundExt*>(sSound::mpInstance)->requestSeEx(static_cast<sSoundExt*>(sSound::mpInstance)->getMagicResource(), 500u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), -1);
    if (getActParam()->customId != 0) {
        switch (static_cast<unsigned int>(getActParam()->castType - 1)) {
            case 0:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 501u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 1:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 511u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 2:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 521u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 3:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 531u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 4:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 541u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 5:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 551u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        switch (static_cast<unsigned int>(getActParam()->castType - 1)) {
            case 0:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 501u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                if (mpHuman->getOcdCtrlPtr()->isOcdActive(8193u)) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 601u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                } else {
                    if (mpHuman->getOcdCtrlPtr()->isOcdActive(8194u)) {
                        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 602u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                    } else {
                        if (mpHuman->getOcdCtrlPtr()->isOcdActive(8195u)) {
                            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 603u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                        } else {
                            if (mpHuman->getOcdCtrlPtr()->isOcdActive(8196u)) {
                                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 604u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                            } else {
                                if (mpHuman->getOcdCtrlPtr()->isOcdActive(8197u)) {
                                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 605u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 1:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 511u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 2:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 521u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 3:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 531u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 4:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 541u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            case 5:
            {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getMagicResource(), 551u, static_cast<MtObject*>(mpHuman), static_cast<const uCoord*>(mpHuman), 12);
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

__attribute__((weak)) void cPlActWpnBow::setupSkillChange(bool isChAction, bool isNoEffect) {
    DDON_STUB("cPlActWpnBow::setupSkillChange")
    /* stub */
}

__attribute__((weak)) bool cPlActWpnBow::reserveSkillChange(bool forceCheck) {
    DDON_STUB("cPlActWpnBow::reserveSkillChange")
    return {};
}

cPlActWpnBow::SKILL_TYPE cPlActWpnBow::getReserveSkillType() {
    SKILL_TYPE type = SKILL_TYPE_NONE;
    if (mSelectedSkillType == SKILL_TYPE_SHIJIMA) {
        bool isTrg;
        if (sInputManager::getInstance()->getInputMode() == 0) {
            isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.camReset;
        } else {
            isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.chgMode;
        }
        if (isTrg) {
            if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
                return SKILL_TYPE_NORMAL_CHANGE;
            }
            if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
                return SKILL_TYPE_NORMAL_2;
            }
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        type = getTrgForceCancelCustomSkillType();
        if (type != SKILL_TYPE_NONE) {
            return type;
        }
    }
    cpInput* pInput = mpHuman->getInputPtr();
    if (pInput->mBtnInfo.trg.customSkill0) {
        if (getCustomSkillId(SKILL_TYPE_0) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_0;
        }
    }
    if (pInput->mBtnInfo.trg.customSkill1 && type == SKILL_TYPE_NONE) {
        if (getCustomSkillId(SKILL_TYPE_1) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_1;
        }
    }
    if (pInput->mBtnInfo.trg.customSkill2 && type == SKILL_TYPE_NONE) {
        if (getCustomSkillId(SKILL_TYPE_2) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_2;
        }
    }
    if (pInput->mBtnInfo.trg.customSkill3 && type == SKILL_TYPE_NONE) {
        if (getCustomSkillId(SKILL_TYPE_3) != nHuman::CUSTOM_SKILL_ID_NONE) {
            type = SKILL_TYPE_3;
        }
    }
    if (mpHuman->getJob() == nHuman::JOB_ID_03) {
        if (mpHuman->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_03) != nHuman::HM_SKILL_LV_NONE && type == SKILL_TYPE_NONE) {
            bool isTrg;
            if (sInputManager::getInstance()->getInputMode() == 0) {
                isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.camReset;
            } else {
                isTrg = mpHuman->getInputPtr()->mBtnInfo.trg.chgMode;
            }
            if (isTrg && mpHuman->isObjStatusOld(1)) {
                type = SKILL_TYPE_SHIJIMA;
            }
        }
    }
    if (type == SKILL_TYPE_NONE) {
        if (mSelectedSkillType > SKILL_CUSTOM_END || mSelectedSkillType == SKILL_TYPE_NONE) {
            if (sInputManager::getInstance()->getInputMode() == 0) {
                if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon && mpHuman->getInputPtr()->mBtnInfo.trg.mainWeapon) {
                    type = SKILL_TYPE_NORMAL_2;
                } else if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon && mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon) {
                    type = SKILL_TYPE_NORMAL_CHANGE;
                }
            } else {
                if (mpHuman->getInputPtr()->mBtnInfo.trg.mainWeapon) {
                    type = SKILL_TYPE_NORMAL_2;
                } else if (mSelectedSkillType != SKILL_TYPE_NONE && mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon) {
                    type = SKILL_TYPE_NORMAL_CHANGE;
                }
            }
        }
    }
    switch (type) {
        case SKILL_TYPE_0:
        case SKILL_TYPE_1:
            if (mpHuman->getCustomSkillPalletR(static_cast<nHuman::CUSTOM_SKILL_PALLET>(type), nHuman::CSUTOM_SKILL_GROUP_CURRENT) == nHuman::CUSTOM_SKILL_ID_NONE) {
                type = SKILL_TYPE_NONE;
            }
            break;
        case SKILL_TYPE_2:
        case SKILL_TYPE_3:
            if (mpHuman->getCustomSkillPalletL(static_cast<nHuman::CUSTOM_SKILL_PALLET>(type - 2), nHuman::CSUTOM_SKILL_GROUP_CURRENT) == nHuman::CUSTOM_SKILL_ID_NONE) {
                type = SKILL_TYPE_NONE;
            }
            break;
        default:
            break;
    }
    if (type <= SKILL_CUSTOM_END && type != SKILL_TYPE_NONE) {
        if (mpNmlActParam == mCSActParamPtrs[type]) {
            type = SKILL_TYPE_NONE;
        }
    }
    if (mUpActNo != UP_ACT_SHOT || !getActParam()->isShotRetNml) {
        if (type == mSelectedSkillType) {
            type = SKILL_TYPE_NONE;
        }
    }
    return type;
}

__attribute__((weak)) void cPlActWpnBow::dispAimSight() {
    DDON_STUB("cPlActWpnBow::dispAimSight")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::checkJob03CS05Scale() {
    DDON_STUB("cPlActWpnBow::checkJob03CS05Scale")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::requestBowCamera() {
    DDON_STUB("cPlActWpnBow::requestBowCamera")
    /* stub */
}

void cPlActWpnBow::explosionReload(MOT_TYPE type) {
    // Approximate from the ELF
    if (mUpActNo != UP_ACT_SHOT) {
        return;
    }
    if (!getActParam()->isFastExplosionReload) {
        return;
    }
    if (mpHuman->getSequenceCtrlPtr()->getSequenceCount(0) == 1) {
        f32 motSpeed = mpHuman->getJobAdjustParam(27u);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                mpHuman->setMotionSpeed(1u, motSpeed);
            } else {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(nHuman::GROW_NORMAL_SKILL_ID_02)) * 4)) + 3176)) > 0) {
                    f32 t2 = mpHuman->getJobAdjustParam(28u);
                    mpHuman->setMotionSpeed(1u, t2);
                } else {
                    mpHuman->setMotionSpeed(1u, motSpeed);
                }
            }
        } else {
            mpHuman->setMotionSpeed(1u, motSpeed);
        }
    } else {
        mpHuman->setMotionSpeed(1u, 1.0f);
    }
}

MtObject* cPlActWpnBow::MyDTI::newInstance() const {
    return new (16u) cPlActWpnBow;
}

const MtDTI& cPlActWpnBowBase::getDTI() const {
    return cPlActWpnBowBase::DTI;
}

__attribute__((weak)) void cPlActWpnBowBase::init() {
    DDON_STUB("cPlActWpnBowBase::init")
    /* stub */
}

void cPlActWpnBowBase::move() {
    cHumanActBase::move();
    if (!mpHuman->isMaster()) {
        MtVector3 netPos = mpHuman->mContextInterface.getNetPos();
        mNetPosLengthSq = nDDOMath::getLengthSqXZ(netPos, mpHuman->getWorldPos());
    }
    mSkillTime += mpHuman->getDeltaTime();
}

void cPlActWpnBowBase::final() {
    this->cHumanActBase::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->mIsBowAim = false;
}

MtObject* cPlActWpnBowBase::MyDTI::newInstance() const {
    return new (16u) cPlActWpnBowBase;
}

const MtDTI& cPlActWpnMagicBow::getDTI() const {
    return cPlActWpnMagicBow::DTI;
}

__attribute__((weak)) void cPlActWpnMagicBow::init() {
    DDON_STUB("cPlActWpnMagicBow::init")
    /* stub */
}

__attribute__((weak)) void cPlActWpnMagicBow::move() {
    DDON_STUB("cPlActWpnMagicBow::move")
    /* stub */
}

void cPlActWpnMagicBow::final() {
    this->cPlActWpnBow::final();
    mpHuman->getLockOnTargetMgrPtr()->endAll();
    mpHuman->mpJob08->mIsLockChargeFinish = false;
}

void cPlActWpnMagicBow::updatePtr() {
}

bool cPlActWpnMagicBow::canSetShl() {
    if (!cPlActWpnBow::canSetShl()) {
        return false;
    }
    if (!mpHuman->isMaster() && getActParam()->isNetWorkShl) {
        u8 receiveNum = mSlaveShotNum;
        return mShlSetNum < receiveNum;
    }
    if (mpHuman->getLockOnTargetMgrPtr()->getLockNum() == 0) {
        if (getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_NO_LOCK_SHOT_ONE) {
            if (mShlSetNum == 0) {
                return true;
            }
        }
    }
    if (getActParam()->lockOnFlag & nHumanBow::cBowActParam::LOCKON_SHL_SET_SL_NUM) {
        if (mShlSetNum >= mpHuman->getLockOnTargetMgrPtr()->mMaxNum) {
            return false;
        }
        if (mpHuman->getLockOnTargetMgrPtr()->getPtr(mShlSetNum) == nullptr) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) void cPlActWpnMagicBow::setShlSub(uShlBase* pShl, const MtVector3& shootVec, cpShlShotCtrl::cShlShotReqInfo& shotInfo) {
    DDON_STUB("cPlActWpnMagicBow::setShlSub")
    /* stub */
}

__attribute__((weak)) void cPlActWpnMagicBow::setShlSubAfter(uShlBase* pShl) {
    DDON_STUB("cPlActWpnMagicBow::setShlSubAfter")
    /* stub */
}

f32 cPlActWpnMagicBow::getAccurateAdd() {
    return 0.0f;
}

f32 cPlActWpnMagicBow::getChargeFrame() const {
    return getActParam()->chargeFrames[mChargeLv];
}

u32 cPlActWpnMagicBow::getShlElement() {
    return 0;
}

__attribute__((weak)) void cPlActWpnMagicBow::updateLockOn() {
    DDON_STUB("cPlActWpnMagicBow::updateLockOn")
    /* stub */
}

__attribute__((weak)) void cPlActWpnMagicBow::initUp_ShotSub() {
    DDON_STUB("cPlActWpnMagicBow::initUp_ShotSub")
    /* stub */
}

__attribute__((weak)) void cPlActWpnMagicBow::checkCriticalRange() {
    DDON_STUB("cPlActWpnMagicBow::checkCriticalRange")
    /* stub */
}

void cPlActWpnMagicBow::evEnd() {
    mpHuman->getLockOnTargetMgrPtr()->endAll();
}

__attribute__((weak)) void cPlActWpnMagicBow::evSkillChanged() {
    DDON_STUB("cPlActWpnMagicBow::evSkillChanged")
    /* stub */
}

void cPlActWpnMagicBow::evShlSetEnd() {
    mpLockOnTarget = nullptr;
}

void cPlActWpnMagicBow::moveUpSub() {
    updateLockOn();
}

MtObject* cPlActWpnMagicBow::MyDTI::newInstance() const {
    return new (16u) cPlActWpnMagicBow;
}

inline cPlActWpnBowBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnBowBase::MyDTI cPlActWpnBowBase::DTI("cPlActWpnBowBase", &::cHumanActBase::DTI, 128ul, 0u, 0u);

inline cPlActWpnBow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnBow::MyDTI cPlActWpnBow::DTI("cPlActWpnBow", &::cPlActWpnBowBase::DTI, 720ul, 0u, 0u);

inline cPlActWpnMagicBow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnMagicBow::MyDTI cPlActWpnMagicBow::DTI("cPlActWpnMagicBow", &::cPlActWpnBow::DTI, 768ul, 0u, 0u);

