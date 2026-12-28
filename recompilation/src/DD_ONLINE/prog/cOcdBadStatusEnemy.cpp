// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdBadStatusEnemy.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cBlowShrinkInfo.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "cOcdCommonEnemy.h"
#include "cpEffectProvider.h"
#include "cpInvincibleCtrl.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cOcdGoldEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdGoldEnemy;
}

void cOcdGoldEnemy::init(bool initFlag) {
    this->cOcdGold::init(initFlag);
}

void cOcdGoldEnemy::final() {
    this->cOcdGold::final();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getWorkRatePtr() == nullptr) {
        return;
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_STOP);
    mpModel->getWorkRatePtr()->reUpdateRate();
}

MtObject* cOcdStoneEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdStoneEnemy;
}

void cOcdStoneEnemy::init(bool initFlag) {
    this->cOcdStone::init(initFlag);
}

void cOcdStoneEnemy::final() {
    this->cOcdStone::final();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getWorkRatePtr() == nullptr) {
        return;
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_STOP);
    mpModel->getWorkRatePtr()->reUpdateRate();
}

MtObject* cOcdFreezeEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdFreezeEnemy;
}

void cOcdFreezeEnemy::init(bool initFlag) {
    this->cOcdFreeze::init(initFlag);
}

void cOcdFreezeEnemy::final() {
    this->cOcdFreeze::final();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getWorkRatePtr() == nullptr) {
        return;
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_STOP);
    mpModel->getWorkRatePtr()->reUpdateRate();
}

MtObject* cOcdElectricEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdElectricEnemy;
}

void cOcdElectricEnemy::init(bool initFlag) {
    this->cOcdElectric::init(initFlag);
    mShlJointNo = 0;
    mShlGroupNo = 14;
    mShlIndexNo = 0;
    mDamageRate = mStatusParam.getFreeParam0();
    mIsUseShrinkShl = false;
    if (mpModel->mGuardComponent.mpHpDamageCtrl == nullptr) {
        return;
    }
    mIsUseShrinkShl = true;
    mBlowShrinkInfo.mIsActive = false;
    mBlowShrinkInfo.mEndurance = 1000.0f;
    mBlowShrinkInfo.mEnduranceBaseMax = 1000.0f;
    mBlowShrinkInfo.mEnduranceMax = 1000.0f;
    mBlowShrinkInfo.mIsTimerActive = false;
    mBlowShrinkInfo.mResetTimer = 0.0f;
    mBlowShrinkInfo.mResetTimerMax = 0.0f;
    mBlowShrinkInfo.mCureSpeed = 0.0f;
    mBlowShrinkInfo.mCureSpeedRateResult = 0.0f;
}

void cOcdElectricEnemy::shotElectricShl() {
    if (!mIsUseShrinkShl) {
        return;
    }
    mBlowShrinkInfo.addRateDamage(mDamageRate, true);
    if (mBlowShrinkInfo.mIsActive) {
        mShlIndexNo = 1;
        mBlowShrinkInfo.mIsActive = false;
        mBlowShrinkInfo.reset();
    } else {
        mShlIndexNo = 0;
    }
    this->cOcdElectric::shotElectricShl();
}

MtObject* cOcdStunEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdStunEnemy;
}

void cOcdStunEnemy::setup() {
    this->cOcdStun::setup();
    uEnemy* pEm = static_cast<uEnemy*>(mpModel);
    if (!pEm->uDDOModel::mIsEnemy) {
        return;
    }
    if (!pEm->isBigEnemy()) {
        return;
    }
    if (pEm->isFlyEnemy()) {
        return;
    }
    mNonInitOST = mNonInitOST | 2ul;
}

void cOcdStunEnemy::init(bool initFlag) {
    this->cOcdStun::init(initFlag);
    if (sPlayerManager::getInstance()->isEnableNewBattleFlow()) {
        if (initFlag) {
            if (mpModel->mIsEnemy) {
                if (static_cast<uEnemy*>(mpModel)->isRageNow()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 513u, reinterpret_cast<uintptr>(mpModel), static_cast<const uCoord*>(mpModel), -1, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            }
        }
    }
}

MtObject* cOcdSleepEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdSleepEnemy;
}

void cOcdSleepEnemy::setup() {
    this->cOcdBase::setup();
    uEnemy* pEm = static_cast<uEnemy*>(mpModel);
    if (!pEm->uDDOModel::mIsEnemy) {
        return;
    }
    if (!pEm->isBigEnemy()) {
        return;
    }
    if (pEm->isFlyEnemy()) {
        return;
    }
    mNonInitOST = mNonInitOST | 2ul;
}

MtObject* cOcdParamChangeSoftEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdParamChangeSoftEnemy;
}

void cOcdParamChangeSoftEnemy::init(bool initFlag) {
    this->cOcdParamChangeEnemy::init(initFlag);
    if (sPlayerManager::getInstance()->isEnableNewBattleFlow()) {
        if (initFlag) {
            if (mpModel->mIsEnemy) {
                if (static_cast<uEnemy*>(mpModel)->isRageNow()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 513u, reinterpret_cast<uintptr>(mpModel), static_cast<const uCoord*>(mpModel), -1, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            }
        }
    }
}

MtObject* cOcdBlindEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdBlindEnemy;
}

void cOcdBlindEnemy::init(bool initFlag) {
    this->cOcdBlind::init(initFlag);
    if (sPlayerManager::getInstance()->isEnableNewBattleFlow()) {
        if (initFlag) {
            if (mpModel->mIsEnemy) {
                if (static_cast<uEnemy*>(mpModel)->isRageNow()) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 513u, reinterpret_cast<uintptr>(mpModel), static_cast<const uCoord*>(mpModel), -1, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            }
        }
    }
}

MtObject* cOcdRageShrinkAfterChance::MyDTI::newInstance() const {
    return new (16u) cOcdRageShrinkAfterChance;
}

void cOcdRageShrinkAfterChance::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    initCommon(initFlag);
}

void cOcdRageShrinkAfterChance::initCommon(bool initFlag) {
    if (initFlag) {
        mpModel->requestOutline(36);
        rSoundRequest* pRes = static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn();
        s32 jointNo = getCenterJointNo();
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 505, mpModel, mpModel, jointNo);
        mRno = ROUTINE_OUTLINE_INIT;
        mSlowRateMin = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_SHRINK_RAGE_SLOWRATE);
        mOutlineFlame = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_SHRINK_RAGE_SLOWTIME);
        mInterFrame = sEnemyManager::getInstance()->getEmAdjustParam(nEnemy::EM_ADJUST_SHRINK_RAGE_INTERFRAME);
        f32 diffRate = 1.0f - mSlowRateMin;
        if (mInterFrame > 1.1920929e-07f && diffRate > 1.1920929e-07f) {
            mInterSpeed = diffRate / mInterFrame;
        }
        if (isUseCameraQuake()) {
            static_cast<sCameraExt*>(sCamera::getInstance())->setQuake(CAMERA_RES_NO, 6);
            rEffectProvider* pEPV = mpModel->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
            sEffectExt::EfcParam param;
            param.setParent(mpModel, 0);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEPV, 1, 1, param, mpModel);
        }
    } else {
        mRno = ROUTINE_NONE;
    }
}

void cOcdRageShrinkAfterChance::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    initCommon(initFlag);
}

void cOcdRageShrinkAfterChance::move() {
    this->cOcdBase::move();
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    if (pEnemy == nullptr) {
        return;
    }
    if (pEnemy->uDDOModel::mIsEnemy) {
        if (!pEnemy->isSwitchShakeToDown()) {
            pEnemy->activateShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE_SHRINK);
        }
        if (mpModel->getInvincibleCtrlPtr() != nullptr) {
            mpModel->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_AFTER_SHRINK_RAGE);
        }
        if (!pEnemy->isActiveRageShrink()) {
            requestCure(mOcdUID);
        }
        if ((pEnemy->mObjStatus & 0x80020000ul) != 0) {
            requestCure(mOcdUID);
        }
    }
    if (mRno == ROUTINE_OUTLINE_END) {
        if (mpModel->mIsEnemy) {
            f32 t1 = mInterSpeed;
            f32 t2 = sWorkRate::getInstance()->calc(3u);
            f32 t3 = mSlowRate;
            mSlowRate = t3 + (t1 * t2);
            if (mSlowRate > 1.0f) {
                mSlowRate = 1.0f;
                mRno = ROUTINE_NONE;
                mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_RAGE_SHRINK);
            } else {
                mpModel->getWorkRatePtr()->setSpeed(t3 + (t1 * t2), cpWorkRate::RATE_RAGE_SHRINK);
            }
        }
    } else {
        if (mRno == ROUTINE_OUTLINE_LOOP) {
            f32 t0 = sWorkRate::getInstance()->calc(3u);
            mOutlineFlame = mOutlineFlame - t0;
            if (0.0f > mOutlineFlame) {
                mOutlineFlame = 0.0f;
                if (mpModel->mIsEnemy) {
                    mRno = ROUTINE_OUTLINE_END;
                    mSlowRate = mSlowRateMin;
                }
            } else {
                mSlowRate = mSlowRateMin;
            }
        } else {
            if (mRno == ROUTINE_OUTLINE_INIT) {
                if (mpModel->mIsEnemy) {
                    mpModel->getWorkRatePtr()->setSpeed(mSlowRateMin, cpWorkRate::RATE_RAGE_SHRINK);
                    mRno = ROUTINE_OUTLINE_LOOP;
                }
            }
        }
    }
}

void cOcdRageShrinkAfterChance::final() {
    this->cOcdBase::final();
    if (!mpModel->mIsEnemy) {
        return;
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_RAGE_SHRINK);
}

const MtDTI& cOcdGoldEnemy::getDTI() const {
    return cOcdGoldEnemy::DTI;
}

const MtDTI& cOcdStoneEnemy::getDTI() const {
    return cOcdStoneEnemy::DTI;
}

const MtDTI& cOcdFreezeEnemy::getDTI() const {
    return cOcdFreezeEnemy::DTI;
}

const MtDTI& cOcdElectricEnemy::getDTI() const {
    return cOcdElectricEnemy::DTI;
}

const MtDTI& cOcdStunEnemy::getDTI() const {
    return cOcdStunEnemy::DTI;
}

const MtDTI& cOcdSleepEnemy::getDTI() const {
    return cOcdSleepEnemy::DTI;
}

const MtDTI& cOcdParamChangeSoftEnemy::getDTI() const {
    return cOcdParamChangeSoftEnemy::DTI;
}

const MtDTI& cOcdBlindEnemy::getDTI() const {
    return cOcdBlindEnemy::DTI;
}

const MtDTI& cOcdRageShrinkAfterChance::getDTI() const {
    return cOcdRageShrinkAfterChance::DTI;
}

inline cOcdGoldEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoldEnemy::MyDTI cOcdGoldEnemy::DTI("cOcdGoldEnemy", &::cOcdGold::DTI, 496ul, 0u, 0u);

inline cOcdStoneEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStoneEnemy::MyDTI cOcdStoneEnemy::DTI("cOcdStoneEnemy", &::cOcdStone::DTI, 480ul, 0u, 0u);

inline cOcdFreezeEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdFreezeEnemy::MyDTI cOcdFreezeEnemy::DTI("cOcdFreezeEnemy", &::cOcdFreeze::DTI, 480ul, 0u, 0u);

inline cOcdElectricEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdElectricEnemy::MyDTI cOcdElectricEnemy::DTI("cOcdElectricEnemy", &::cOcdElectric::DTI, 576ul, 0u, 0u);

inline cOcdStunEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStunEnemy::MyDTI cOcdStunEnemy::DTI("cOcdStunEnemy", &::cOcdStun::DTI, 480ul, 0u, 0u);

inline cOcdSleepEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSleepEnemy::MyDTI cOcdSleepEnemy::DTI("cOcdSleepEnemy", &::cOcdSleep::DTI, 488ul, 0u, 0u);

inline cOcdParamChangeSoftEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdParamChangeSoftEnemy::MyDTI cOcdParamChangeSoftEnemy::DTI("cOcdParamChangeSoftEnemy", &::cOcdParamChangeEnemy::DTI, 480ul, 0u, 0u);

inline cOcdBlindEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBlindEnemy::MyDTI cOcdBlindEnemy::DTI("cOcdBlindEnemy", &::cOcdBlind::DTI, 480ul, 0u, 0u);

inline cOcdRageShrinkAfterChance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdRageShrinkAfterChance::MyDTI cOcdRageShrinkAfterChance::DTI("cOcdRageShrinkAfterChance", &::cOcdBase::DTI, 504ul, 0u, 0u);

