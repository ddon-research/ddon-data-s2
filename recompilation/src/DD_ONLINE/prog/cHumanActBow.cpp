// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "cHumanActBow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cActList.h"
#include "cAction.h"
#include "cCamInterporate.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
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
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpRotateCtrl.h"
#include "cpScrCollision.h"
#include "cpSequenceCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpSlave.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "../../XFramework/nMotion.h"
#include "rEffectProvider.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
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

__attribute__((weak)) void cPlActWpnBow::final() {
    DDON_STUB("cPlActWpnBow::final")
    /* stub */
}

void cPlActWpnBow::updateEfcHandle() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool cPlActWpnBow::checkLow_Walk() {
    DDON_STUB("cPlActWpnBow::checkLow_Walk")
    return {};
}

__attribute__((weak)) bool cPlActWpnBow::checkLow_Turn() {
    DDON_STUB("cPlActWpnBow::checkLow_Turn")
    return {};
}

__attribute__((weak)) bool cPlActWpnBow::checkLow_Run() {
    DDON_STUB("cPlActWpnBow::checkLow_Run")
    return {};
}

__attribute__((weak)) bool cPlActWpnBow::checkLow_Wait() {
    DDON_STUB("cPlActWpnBow::checkLow_Wait")
    return {};
}

__attribute__((weak)) bool cPlActWpnBow::checkLow_Jump() {
    DDON_STUB("cPlActWpnBow::checkLow_Jump")
    return {};
}

bool cPlActWpnBow::checkLow_Fall() {
    // Approximate from the ELF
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
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motTurnR) | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
        mTurnFrame = mpHuman->getMotionFrame(0u);
        MtVector3 frame56(mpHuman->getAngle());
        mTurnNow = frame56.y;
        if (!mpHuman->isMaster()) {
            mpHuman->getSlavePtr()->setInterpolateType(7u);
        }
    } else {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motTurnL) | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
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
    // Approximate from the ELF
    mIdealAccurate = getActParam()->accurateJump;
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motJumpBgn[mJumpType]) | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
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
    // Approximate from the ELF
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motJumpNow[mJumpType]) | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
    mMoveRadian = mJumpInitMoveRad;
    mIsCheckLand = true;
    if (mJumpType == JUMP_TYPE_V) {
        mJumpParamCtrl.initializeY(mpHuman, 0u, 11u);
    } else {
        mJumpParamCtrl.initializeMoveRad(mpHuman, 0u, 11u);
    }
}

void cPlActWpnBow::moveLow_Jump() {
    // Approximate from the ELF
    mJumpParamCtrl.updateParam(mpHuman);
    mJumpParamCtrl.updatePadAdjustPos(mpHuman);
    if (mUpActNo != UP_ACT_END) {
        return;
    }
    if (0.0f >= mpHuman->mVelocity.y) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motFall) | 1024), false, 0u, 10.0f, 0.0f, 1.0f);
    }
}

void cPlActWpnBow::initLow_Fall() {
    // Approximate from the ELF
    f32 accy = mpHuman->getComAdjustParam(0u);
    mpHuman->mAcceleration.x = 0.0f;
    mpHuman->mAcceleration.y = accy;
    mpHuman->mAcceleration.z = 0.0f;
    mpHuman->mAcceleration.pad_ = 0.0f;
    mIsCheckLand = true;
    mIdealAccurate = getActParam()->accurateFall;
    if (mUpActNo != UP_ACT_BGN) {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motFall) | 1024), false, 0u, 10.0f, 0.0f, 1.0f);
    } else {
        mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motJumpNow[1]) | 1024), true, 0u, 10.0f, 5.0f, 1.0f);
    }
    if (!mpHuman->isMaster()) {
        mpHuman->getSlavePtr()->setInterpolateType(4u);
    }
}

__attribute__((weak)) void cPlActWpnBow::moveLow_Fall() {
}

void cPlActWpnBow::initLow_Land() {
    // Approximate from the ELF
    f32 t0 = getMoveSpeed();
    MtVector3 frame56(nDDOMath::calcVelocityXZ(t0, mMoveRadian));
    mpHuman->setDDOMotion(MOT_BASE, static_cast<u32>(static_cast<unsigned long>(getActParam()->motJumpEnd[mJumpType]) | 1024), true, 0u, 10.0f, 0.0f, 1.0f);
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

__attribute__((weak)) void cPlActWpnBow::moveLow_Land() {
    DDON_STUB("cPlActWpnBow::moveLow_Land")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::finalLow_Land() {
}

__attribute__((weak)) void cPlActWpnBow::setLowAction(cPlActWpnBow::LOW_ACT_NO actNo) {
    DDON_STUB("cPlActWpnBow::setLowAction")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveShijimScopeFilter() {
    DDON_STUB("cPlActWpnBow::moveShijimScopeFilter")
    /* stub */
}

void cPlActWpnBow::requestScopeSeBgn() {
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->uDDOModel::mUnitId & 8u) == 0) {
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
    // Approximate from the ELF
    uHuman* t0 = mpHuman;
    if (!t0->isMaster()) {
        return;
    }
    if ((t0->uDDOModel::mUnitId & 8u) == 0) {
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

__attribute__((weak)) bool cPlActWpnBow::checkUp_Change() {
    DDON_STUB("cPlActWpnBow::checkUp_Change")
    return {};
}

__attribute__((weak)) bool cPlActWpnBow::checkUp_End() {
    DDON_STUB("cPlActWpnBow::checkUp_End")
    return {};
}

__attribute__((weak)) bool cPlActWpnBow::checkUp_Reload() {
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

__attribute__((weak)) void cPlActWpnBow::moveCharge() {
    DDON_STUB("cPlActWpnBow::moveCharge")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveUp() {
    DDON_STUB("cPlActWpnBow::moveUp")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::initUp_Bgn() {
}

__attribute__((weak)) void cPlActWpnBow::moveUp_Bgn() {
    DDON_STUB("cPlActWpnBow::moveUp_Bgn")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::initUp_Wait() {
    DDON_STUB("cPlActWpnBow::initUp_Wait")
    /* stub */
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

__attribute__((weak)) void cPlActWpnBow::initup_Change() {
    DDON_STUB("cPlActWpnBow::initup_Change")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveUp_Change() {
    DDON_STUB("cPlActWpnBow::moveUp_Change")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::initUp_End() {
    DDON_STUB("cPlActWpnBow::initUp_End")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveUp_End() {
    DDON_STUB("cPlActWpnBow::moveUp_End")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::initUp_Reload() {
    DDON_STUB("cPlActWpnBow::initUp_Reload")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveUp_Reload() {
}

__attribute__((weak)) void cPlActWpnBow::initUp_CustomSkill() {
    DDON_STUB("cPlActWpnBow::initUp_CustomSkill")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBow::moveUp_CustomSkill() {
}

__attribute__((weak)) void cPlActWpnBow::initUp_ShotSub() {
    DDON_STUB("cPlActWpnBow::initUp_ShotSub")
    /* stub */
}

__attribute__((weak)) cPlActWpnBow::SKILL_TYPE cPlActWpnBow::getTrgForceCancelCustomSkillType() {
    DDON_STUB("cPlActWpnBow::getTrgForceCancelCustomSkillType")
    return {};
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
    // Approximate from the ELF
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

__attribute__((weak)) const nHumanBow::cBowActParam* cPlActWpnBow::searchBowActParam(s32 actIndex) {
    DDON_STUB("cPlActWpnBow::searchBowActParam")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no) {
    DDON_STUB("cPlActWpnBow::setEffect")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no, uDDOModel* pParent) {
    DDON_STUB("cPlActWpnBow::setEffect")
    return nullptr;
}

__attribute__((weak)) cEfcHandle* cPlActWpnBow::setEffect(rEffectProvider* prEpv, s32 index, s32 no, const MtVector3& pos, f32 scale) {
    DDON_STUB("cPlActWpnBow::setEffect")
    return nullptr;
}

__attribute__((weak)) void cPlActWpnBow::setShotEfct() {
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

__attribute__((weak)) bool cPlActWpnBow::canBowActEnd() {
    DDON_STUB("cPlActWpnBow::canBowActEnd")
    return {};
}

__attribute__((weak)) void cPlActWpnBow::setLowerWaitMotion() {
    DDON_STUB("cPlActWpnBow::setLowerWaitMotion")
    /* stub */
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

__attribute__((weak)) void cPlActWpnBow::initChargeEfct() {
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
    // Approximate from the ELF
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

__attribute__((weak)) cPlActWpnBow::SKILL_TYPE cPlActWpnBow::getReserveSkillType() {
    DDON_STUB("cPlActWpnBow::getReserveSkillType")
    return {};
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

__attribute__((weak)) void cPlActWpnBow::explosionReload(MOT_TYPE type) {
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

__attribute__((weak)) MtObject* cPlActWpnBow::MyDTI::newInstance() const {
    DDON_STUB("cPlActWpnBow::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cPlActWpnBowBase::getDTI() const {
    return cPlActWpnBowBase::DTI;
}

__attribute__((weak)) void cPlActWpnBowBase::init() {
    DDON_STUB("cPlActWpnBowBase::init")
    /* stub */
}

__attribute__((weak)) void cPlActWpnBowBase::move() {
    DDON_STUB("cPlActWpnBowBase::move")
    /* stub */
}

void cPlActWpnBowBase::final() {
    this->cHumanActBase::final();
    mpHuman->setDDOMotion(MOT_BLEND1, 0xFFFFu, true, 0u, -1.0f, 0.0f, 1.0f);
    mpHuman->setMotionBlendRate(1u, 0.0f);
    mpHuman->mIsBowAim = false;
}

inline cPlActWpnBowBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPlActWpnBowBase::MyDTI cPlActWpnBowBase::DTI("cPlActWpnBowBase", &::cHumanActBase::DTI, 128ul, 0u, 0u);

MtObject* cPlActWpnBowBase::MyDTI::newInstance() const {
    return new (16u) cPlActWpnBowBase;
}

