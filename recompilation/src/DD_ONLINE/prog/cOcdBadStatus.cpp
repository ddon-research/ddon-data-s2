// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <system_error>
#include "cOcdBadStatus.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkInfo.h"
#include "cContextInterface.h"
#include "cHitInfoAfter.h"
#include "cOcdBase.h"
#include "cOcdDamageInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cUnit.h"
#include "cpEffectStatusManager.h"
#include "cpHpDamageCtrl.h"
#include "cpInvincibleCtrl.h"
#include "cpOcdCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "nObjCondition.h"
#include "nOcdMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cOcdStun::MyDTI::newInstance() const {
    return new (16u) cOcdStun;
}

cOcdStun::cOcdStun() {
}

cOcdStun::~cOcdStun() {
}

void cOcdStun::setup() {
    this->cOcdBase::setup();
}

void cOcdStun::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0266);
}

void cOcdStun::move() {
    this->cOcdBase::move();
}

void cOcdStun::final() {
    this->cOcdBase::final();
}

void cOcdStun::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
}

bool cOcdStun::isEnableInit() const {
    return static_cast<const cOcdBase*>(this)->cOcdBase::isEnableInit();
}

bool cOcdStun::isEnableMultiInit() const {
    return static_cast<const cOcdBase*>(this)->cOcdBase::isEnableMultiInit();
}

void cOcdStun::update() {
    this->cOcdBase::update();
}

void cOcdStun::updatePtr() {
    this->cOcdBase::updatePtr();
}

void cOcdStun::callbackDamage(cHitInfoAfter* pHitInfo) {
    this->cOcdBase::callbackDamage(pHitInfo);
}

void cOcdStun::addOcdDamage(f32 damage, nObjCondition::OCD_REASON reason, f32 cacheTime, bool isAddAccumulation, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType) {
    this->cOcdBase::addOcdDamage(damage, reason, cacheTime, isAddAccumulation, invThroughType);
}

void cOcdStun::createProperty(MtPropertyList& s) {
    this->cOcdBase::createProperty(s);
}

void cOcdStun::resetParam() {
    this->cOcdBase::resetParam();
}

void cOcdStun::callbackSetCaught() {
    if (!mpModel->isMaster()) {
        return;
    }
    if (!isActive()) {
        return;
    }
    requestCure(mOcdUID);
}

MtObject* cOcdSlow::MyDTI::newInstance() const {
    return new (16u) cOcdSlow;
}

void cOcdSlow::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpWorkRate == nullptr) {
        return;
    }
    f32 rate = mStatusParam.getFreeParam0();
    mpModel->getWorkRatePtr()->setSpeed(rate, cpWorkRate::RATE_OCD_SLOW);
    mpModel->getWorkRatePtr()->reUpdateRate();
    setActiveTimerRateByAbility(nAbility::ABILITY_0264);
    if (!mpModel->isMaster()) {
        return;
    }
    mpModel->getCtrl()->mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION;
}

void cOcdSlow::move() {
    this->cOcdBase::move();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpWorkRate == nullptr) {
        return;
    }
    f32 t0 = mStatusParam.getFreeParam0();
    if (!mpModel->isDamageAttrActive(0x10000u)) {
        mpModel->getWorkRatePtr()->setSpeed(t0, cpWorkRate::RATE_OCD_SLOW);
    } else {
        mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
    }
    mpModel->getWorkRatePtr()->reUpdateRate();
}

void cOcdSlow::final() {
    this->cOcdBase::final();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getWorkRatePtr() == nullptr) {
        return;
    }
    mpModel->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
    mpModel->getWorkRatePtr()->reUpdateRate();
    if (!mpModel->isMaster()) {
        return;
    }
    mpModel->getCtrl()->mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION;
}

MtObject* cOcdSleep::MyDTI::newInstance() const {
    return new (16u) cOcdSleep;
}

cOcdSleep::cOcdSleep() {
    mNonInitOST = mNonInitOST | 0x480020000ul;
}

void cOcdSleep::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0265);
    mRoutineNo = ROUTINE_NO_NOT_WAKEABLE;
    mIsEffect = false;
}

void cOcdSleep::move() {
    this->cOcdBase::move();
    if (mRoutineNo == ROUTINE_NO_NOT_WAKEABLE) {
        if (mpModel != nullptr) {
            if ((mpModel->mObjStatus & 0x10000000ul) != 0) {
                callOcdEffectInit();
                mRoutineNo = ROUTINE_NO_WAKEABLE;
                mIsEffect = true;
            }
        }
    }
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (mpOcdCtrl->isUseSleepChangeTime()) {
        if (mpModel != nullptr) {
            if (mpModel->getInvincibleCtrlPtr() != nullptr) {
                mpModel->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_SLEEP_CHANCE_DOWN);
            }
        }
    }
    if (!mpOcdCtrl->isOcdActive(4122u)) {
        return;
    }
    resetActiveTimer();
}

void cOcdSleep::final() {
    this->cOcdBase::final();
    if (!mIsEffect) {
        return;
    }
    callOcdEffectFinal();
}

void cOcdSleep::callbackDamage(cHitInfoAfter* pHitInfo) {
    cOcdBase::callbackDamage(pHitInfo);
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (!mpModel->isMaster() || !isActive()) {
        return;
    }
    if (mpOcdCtrl->isUseSleepChangeTime()) {
        startChangeTimeMode(pHitInfo);
    } else {
        bool isWakeUp = true;
        if (!(mpModel->mObjStatus & nDDOModel::SEQ_OST_FREE04) && !(mpModel->mObjStatusOld & nDDOModel::SEQ_OST_FREE04)) {
            isWakeUp = false;
        }
        if (pHitInfo->mHpDamageInfo.mIsRelustNoDamage) {
            isWakeUp = false;
        }
        if (isWakeUp) {
            mpOcdCtrl->reqOcdCure(mOcdUID);
        }
    }
}

void cOcdSleep::callbackSetCaught() {
    if (mpModel->isMaster()) {
        if (isActive()) {
            if ((mpModel->mObjStatus & 0x10000000ul) == 0) {
                if ((mpModel->mObjStatusOld & 0x10000000ul) == 0) {
                    return;
                }
            }
            requestCure(mOcdUID);
            return;
        }
    }
}

MtObject* cOcdSleepChanceTime::MyDTI::newInstance() const {
    return new (16u) cOcdSleepChanceTime;
}

void cOcdSleepChanceTime::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    if (initFlag) {
        mpModel->getCtrl()->mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION;
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(static_cast<sGUIExt*>(sGUI::getInstance())->getSndReqCmn(), 513u, reinterpret_cast<uintptr>(mpModel), static_cast<const uCoord*>(mpModel), -1, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    }
    mSendNetTimer = 3.0f;
    mSendNetSpan = 60.0f;
}

void cOcdSleepChanceTime::move() {
    this->cOcdBase::move();
    f32 t0 = sWorkRate::getInstance()->calc(3u);
    mSendNetTimer = mSendNetTimer - t0;
    if (0.0f > mSendNetTimer) {
        mSendNetTimer = mSendNetSpan;
        mpModel->getCtrl()->mForcePeriodic = nNetMsgData::nCtrl::NET_MSG_ID_PERIODIC_CONDITION;
    }
    uDDOModel* v0_0 = mpModel;
    if (v0_0->getInvincibleCtrlPtr() != nullptr) {
        v0_0->getInvincibleCtrlPtr()->addInvType(nObjCollision::INV_TYPE_SLEEP_CHANCE_DOWN);
    }
    if (!mpOcdCtrl->isOcdActive(4099u)) {
        requestCure(mOcdUID);
    }
    mpModel->requestOutline(33u);
}

void cOcdSleepChanceTime::final() {
    this->cOcdBase::final();
    requestCure(4099u);
}

MtObject* cOcdWet::MyDTI::newInstance() const {
    return new (16u) cOcdWet;
}

void cOcdWet::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0267);
}

void cOcdWet::move() {
    this->cOcdBase::move();
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isDamageAttrActive(0x10000u)) {
        return;
    }
    if ((mpModel->mUnitId & 72u) == 0) {
        return;
    }
    cOcdStatusParam* pParamElect = mpOcdCtrl->getStatusParam(4110u);
    if (pParamElect != nullptr) {
        pParamElect->setEndurance(0.0f);
        cOcdStatusParam* pParamFreeze = mpOcdCtrl->getStatusParam(4109u);
        if (pParamFreeze != nullptr) {
            pParamFreeze->setEndurance(0.0f);
        }
    } else {
        cOcdStatusParam* pParamFreeze = mpOcdCtrl->getStatusParam(4109u);
        if (pParamFreeze != nullptr) {
            pParamFreeze->setEndurance(0.0f);
        }
    }
}

void cOcdWet::final() {
    this->cOcdBase::final();
    if (mpModel == nullptr) {
        return;
    }
    if ((mpModel->mUnitId & 72u) == 0) {
        return;
    }
    cOcdStatusParam* pParamElect = mpOcdCtrl->getStatusParam(4110u);
    if (pParamElect != nullptr) {
        pParamElect->setEndurance(pParamElect->getEnduranceMax());
        cOcdStatusParam* pParamFreeze = mpOcdCtrl->getStatusParam(4109u);
        if (pParamFreeze != nullptr) {
            pParamFreeze->setEndurance(pParamFreeze->getEnduranceMax());
        }
    } else {
        cOcdStatusParam* pParamFreeze = mpOcdCtrl->getStatusParam(4109u);
        if (pParamFreeze != nullptr) {
            pParamFreeze->setEndurance(pParamFreeze->getEnduranceMax());
        }
    }
}

void cOcdWet::callbackDamage(cHitInfoAfter* pHitInfo) {
    this->cOcdBase::callbackDamage(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    cpOcdCtrl* t2 = mpOcdCtrl;
    if (t2 == nullptr) {
        return;
    }
    uDDOModel* t3 = mpModel;
    if (t3 == nullptr) {
        return;
    }
    bool t4 = t3->isDamageAttrActive(0x10000u);
    if (t4) {
        return;
    }
    uDDOModel* t6 = mpModel;
    if (t6 == nullptr) {
        return;
    }
    bool t7 = t6->isMaster();
    if (!t7) {
        return;
    }
    bool t9 = isActive();
    if (!t9) {
        return;
    }
    uDDOModel* t11 = mpModel;
    unsigned short t12 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(t11) + 8040);
    nDDOGame::ELEMENT_TYPE type = pHitInfo->mOcdDamageInfo.mElementResultType;
    if (type == nDDOGame::ELEMENT_TYPE_THUNDER) {
        if ((t12 & 72) != 0) {
            cOcdDamageInfo::stDamageData* t13 = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(nDDOGame::ELEMENT_TYPE_THUNDER);
            float t14 = 1.1920929e-7f;
            f32 t15 = t13->mDamage;
            if (t14 > t15) {
            } else {
                cpOcdCtrl* t16 = mpOcdCtrl;
                float t17 = 60.0f;
                t16->reqOcdApply(4110u, nObjCondition::OCD_REASON_HIT, t17, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
            }
        }
    } else {
        if (type == nDDOGame::ELEMENT_TYPE_ICE) {
            if ((t12 & 72) != 0) {
                cOcdDamageInfo::stDamageData* t18 = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(nDDOGame::ELEMENT_TYPE_ICE);
                float t19 = 1.1920929e-7f;
                f32 t20 = t18->mDamage;
                if (t19 > t20) {
                } else {
                    cpOcdCtrl* t21 = mpOcdCtrl;
                    float t22 = 60.0f;
                    t21->reqOcdApply(4109u, nObjCondition::OCD_REASON_HIT, t22, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
                }
            }
        }
    }
}

MtObject* cOcdBadOil::MyDTI::newInstance() const {
    return new (16u) cOcdBadOil;
}

void cOcdBadOil::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0268);
}

void cOcdBadOil::move() {
    this->cOcdBase::move();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isDamageAttrActive(0x10000u)) {
        return;
    }
    if ((mpModel->mUnitId & 72u) == 0) {
        return;
    }
    cOcdStatusParam* pParamSpread = mpOcdCtrl->getStatusParam(4108u);
    if (pParamSpread == nullptr) {
        return;
    }
    pParamSpread->setEndurance(0.0f);
}

void cOcdBadOil::final() {
    this->cOcdBase::final();
    if (mpModel == nullptr) {
        return;
    }
    if ((mpModel->mUnitId & 72u) == 0) {
        return;
    }
    cOcdStatusParam* pParamSpread = mpOcdCtrl->getStatusParam(4108u);
    if (pParamSpread == nullptr) {
        return;
    }
    pParamSpread->setEndurance(pParamSpread->getEnduranceMax());
}

void cOcdBadOil::callbackDamage(cHitInfoAfter* pHitInfo) {
    cOcdBase::callbackDamage(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (mpModel == nullptr || mpModel->isDamageAttrActive(cpInvincibleCtrl::DAMAGE_ATTR_NO_OCD_EFFECT)) {
        return;
    }
    if (mpModel == nullptr || !mpModel->isMaster() || !isActive()) {
        return;
    }
    bool isStartOnce = false;
    if (mpModel->isPlayer() || mpModel->mIsPawn) {
        isStartOnce = true;
    }
    nDDOGame::ELEMENT_TYPE type = nDDOGame::ELEMENT_TYPE_FIRE;
    if (pHitInfo->mOcdDamageInfo.mElementResultType != type || !isStartOnce) {
        return;
    }
    const cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(type);
    if (pData->mDamage < FLT_EPSILON) {
        return;
    }
    mpOcdCtrl->reqOcdApply(0x100c, nObjCondition::OCD_REASON_HIT, 60.0f, 0, nObjCollision::INV_THROUGH_TYPE_NONE);
}

MtObject* cOcdSeal::MyDTI::newInstance() const {
    return new (16u) cOcdSeal;
}

void cOcdSeal::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0269);
}

void cOcdSeal::move() {
    this->cOcdBase::move();
}

void cOcdSeal::final() {
    this->cOcdBase::final();
}

MtObject* cOcdCurse::MyDTI::newInstance() const {
    return new (16u) cOcdCurse;
}

void cOcdCurse::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
}

void cOcdCurse::move() {
    this->cOcdBase::move();
}

void cOcdCurse::final() {
    this->cOcdBase::final();
}

MtObject* cOcdSoftBody::MyDTI::newInstance() const {
    return new (16u) cOcdSoftBody;
}

void cOcdSoftBody::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0270);
}

void cOcdSoftBody::move() {
    this->cOcdBase::move();
}

void cOcdSoftBody::final() {
    this->cOcdBase::final();
}

MtObject* cOcdSlipDamage::MyDTI::newInstance() const {
    return new (16u) cOcdSlipDamage;
}

void cOcdSlipDamage::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    mSlipTimerMax = mStatusParam.getFreeParam0();
    mSlipTimer = mSlipTimerMax;
}

__attribute__((weak)) void cOcdSlipDamage::move() {
    DDON_STUB("cOcdSlipDamage::move")
    /* stub */
}

void cOcdSlipDamage::final() {
    this->cOcdBase::final();
    mSlipTimerMax = 0.0f;
    mSlipTimer = 0.0f;
}

MtObject* cOcdPoison::MyDTI::newInstance() const {
    return new (16u) cOcdPoison;
}

void cOcdPoison::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    mSlipTimerMax = mStatusParam.getFreeParam0();
    mSlipTimer = mSlipTimerMax;
    setActiveTimerRateByAbility(nAbility::ABILITY_0263);
}

void cOcdPoison::move() {
    this->cOcdSlipDamage::move();
}

void cOcdPoison::callSlipDamageEffect() {
    s32 offset = getOcdSeOffset();
    s32 t0 = getCenterJointNo();
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), static_cast<u32>(offset + 230), static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), t0);
}

MtObject* cOcdSpread::MyDTI::newInstance() const {
    return new (16u) cOcdSpread;
}

void cOcdSpread::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    mSlipTimerMax = mStatusParam.getFreeParam0();
    mSlipTimer = mSlipTimerMax;
    setActiveTimerRateByAbility(nAbility::ABILITY_0273);
}

void cOcdSpread::move() {
    this->cOcdSlipDamage::move();
}

void cOcdSpread::final() {
    this->cOcdBase::final();
    mSlipTimerMax = 0.0f;
    mSlipTimer = 0.0f;
}

MtObject* cOcdStone::MyDTI::newInstance() const {
    return new (16u) cOcdStone;
}

void cOcdStone::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
}

void cOcdStone::move() {
    this->cOcdBase::move();
    if (mpModel != nullptr) {
        if (mpModel->isEnable()) {
            mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 128ul;
        }
    }
    if (mpOcdCtrl == nullptr) {
        return;
    }
    mpOcdCtrl->notifyMoveFreeze();
}

void cOcdStone::final() {
    this->cOcdBase::final();
}

MtObject* cOcdGold::MyDTI::newInstance() const {
    return new (16u) cOcdGold;
}

void cOcdGold::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
}

void cOcdGold::move() {
    this->cOcdBase::move();
    if (mpOcdCtrl == nullptr) {
        return;
    }
    mpOcdCtrl->notifyMoveFreeze();
}

void cOcdGold::final() {
    this->cOcdBase::final();
}

MtObject* cOcdFreeze::MyDTI::newInstance() const {
    return new (16u) cOcdFreeze;
}

cOcdFreeze::cOcdFreeze() {
}

void cOcdFreeze::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0274);
}

void cOcdFreeze::move() {
    this->cOcdBase::move();
    if (mpOcdCtrl == nullptr) {
        return;
    }
    mpOcdCtrl->notifyMoveFreeze();
}

void cOcdFreeze::final() {
    this->cOcdBase::final();
}

MtObject* cOcdElectric::MyDTI::newInstance() const {
    return new (16u) cOcdElectric;
}

void cOcdElectric::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    mTimer = mStatusParam.getFreeParam1();
    mTimerMax = mTimer;
    mRoNo = ROUTINE_WAIT;
    mShlJointNo = 0;
    mShlGroupNo = 1;
    mShlIndexNo = 0;
}

void cOcdElectric::move() {
    this->cOcdBase::move();
    if (mRoNo == ROUTINE_DAMAGE) {
        mTimer = mTimerMax + mTimer;
        mRoNo = ROUTINE_WAIT;
        shotElectricShl();
        if (mpModel->getHpDamageCtrlPtr() != nullptr) {
            cParentRegionStatus* t1 = mpModel->getHpDamageCtrlPtr()->findParentRegionFromNo(0u);
            if (t1 != nullptr) {
                t1->mShrinkInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_ELECT, 0.0f);
                t1->mShrinkInfo.reCalcCureSpeedRate();
            }
        }
    } else {
        if (mRoNo == ROUTINE_WAIT) {
            f32 t0 = sWorkRate::getInstance()->calc(3u);
            mTimer = mTimer - t0;
            if (0.0f > mTimer) {
                mRoNo = ROUTINE_DAMAGE;
            }
            if (mpModel->getHpDamageCtrlPtr() != nullptr) {
                cParentRegionStatus* t1 = mpModel->getHpDamageCtrlPtr()->findParentRegionFromNo(0u);
                if (t1 != nullptr) {
                    t1->mShrinkInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_ELECT, 0.0f);
                    t1->mShrinkInfo.reCalcCureSpeedRate();
                }
            }
        } else {
            if (mpModel->getHpDamageCtrlPtr() != nullptr) {
                cParentRegionStatus* t1 = mpModel->getHpDamageCtrlPtr()->findParentRegionFromNo(0u);
                if (t1 != nullptr) {
                    t1->mShrinkInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_ELECT, 0.0f);
                    t1->mShrinkInfo.reCalcCureSpeedRate();
                }
            }
        }
    }
}

void cOcdElectric::final() {
    this->cOcdBase::final();
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    cParentRegionStatus* t0 = mpModel->getHpDamageCtrlPtr()->findParentRegionFromNo(0u);
    if (t0 == nullptr) {
        return;
    }
    t0->mShrinkInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_ELECT, 1.0f);
    t0->mShrinkInfo.reCalcCureSpeedRate();
}

void cOcdElectric::shotElectricShl() {
    if (mpModel->getShlShotCtrlPtr() == nullptr) {
        return;
    }
    if (!mpModel->isMaster()) {
        return;
    }
    cpShlShotCtrl::cShlShotReqInfo info;
    MtMatrix wMat;
    uModel::Joint* pJoint = mpModel->getJointFromNo(mShlJointNo);
    if (pJoint != nullptr) {
        wMat = pJoint->getWorldMat();
    } else {
        wMat = mpModel->getWorldMatrix(-1);
    }
    info.mPos = wMat.m[2] * static_cast<f32>(SHL_OFFSET_LEN) + wMat.m[3];
    info.mDirection = wMat.m[2] * -1.0f;
    info.mShotGroup = mShlGroupNo;
    info.mShotIndex = mShlIndexNo;
    s32 state = cpShlShotCtrl::SHL_NET_STS_NO_ACTION | cpShlShotCtrl::SHL_NET_STS_COMMON_SHL;
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(state | cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    mpModel->getShlShotCtrlPtr()->requestShotShell(info, false);
}

void cOcdElectric::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    if (!isCustomRequest()) {
        mStatusParam.setActiveTime(mActiveTimeMax);
    }
}

MtObject* cOcdBlind::MyDTI::newInstance() const {
    return new (16u) cOcdBlind;
}

void cOcdBlind::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0275);
}

void cOcdBlind::move() {
    this->cOcdBase::move();
}

void cOcdBlind::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadFireDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadFireDef;
}

void cOcdBadFireDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0276);
}

MtObject* cOcdBadIceDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadIceDef;
}

void cOcdBadIceDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0277);
}

MtObject* cOcdBadElectricDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadElectricDef;
}

void cOcdBadElectricDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0278);
}

MtObject* cOcdBadHolyDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadHolyDef;
}

void cOcdBadHolyDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0279);
}

MtObject* cOcdBadDarkDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadDarkDef;
}

void cOcdBadDarkDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0280);
}

MtObject* cOcdBadPhysAtk::MyDTI::newInstance() const {
    return new (16u) cOcdBadPhysAtk;
}

void cOcdBadPhysAtk::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0281);
}

MtObject* cOcdBadPhysDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadPhysDef;
}

void cOcdBadPhysDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0282);
}

MtObject* cOcdBadMgcAtk::MyDTI::newInstance() const {
    return new (16u) cOcdBadMgcAtk;
}

void cOcdBadMgcAtk::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0283);
}

MtObject* cOcdBadMgcDef::MyDTI::newInstance() const {
    return new (16u) cOcdBadMgcDef;
}

void cOcdBadMgcDef::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    setActiveTimerRateByAbility(nAbility::ABILITY_0284);
}

MtObject* cOcdHolyAbsorp::MyDTI::newInstance() const {
    return new (16u) cOcdHolyAbsorp;
}

void cOcdHolyAbsorp::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
}

void cOcdHolyAbsorp::move() {
    this->cOcdBase::move();
}

void cOcdHolyAbsorp::final() {
    this->cOcdBase::final();
}

void cOcdHolyAbsorp::update() {
    this->cOcdBase::update();
}

void cOcdHolyAbsorp::callbackDamage(cHitInfoAfter* pHitInfo) {
    this->cOcdBase::callbackDamage(pHitInfo);
    checkHolyAbsorp(pHitInfo);
}

void cOcdHolyAbsorp::checkHolyAbsorp(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAtkModel = pHitInfo->mCommonInfo.getAttckerPtr();
    uDDOModel* pDfdModel = pHitInfo->mCommonInfo.mpDfdModel;
    if (pAtkModel == nullptr || pDfdModel == nullptr || pDfdModel->getOcdCtrlPtr() == nullptr) {
        return;
    }
    if (!pDfdModel->isMaster()) {
        return;
    }
    if (!pDfdModel->getOcdCtrlPtr()->isOcdActive(nObjCondition::OCD_BAD_HOLY_ABSORP)) {
        return;
    }
    if (!pAtkModel->isCharacter() || (!pAtkModel->isPlayer() && !pAtkModel->isPawn())) {
        return;
    }
    nObjCondition::stHolyAbsorpReqMsg reqMsg;
    bool result = createAbsorpReqMsg(reqMsg, pHitInfo);
    if (!result) {
        return;
    }
    if (pAtkModel->isMaster()) {
        pDfdModel->registAbsorpReqMsg(reqMsg);
    } else {
        cContextInterface& context = pDfdModel->getContextInterface();
        context.registAbsorpReqMsg(reqMsg);
        context.absorpNetFlagOn();
    }
}

bool cOcdHolyAbsorp::isHpAbsorpAble(uDDOModel* pModel) {
    return pModel != nullptr && (pModel->isPlayer() || pModel->isPawn());
}

bool cOcdHolyAbsorp::isWhiteHpDamage(uDDOModel* pModel) {
    return pModel != nullptr && (pModel->isPlayer() || pModel->isPawn());
}

const MtDTI& cOcdSlow::getDTI() const {
    return cOcdSlow::DTI;
}

const MtDTI& cOcdWet::getDTI() const {
    return cOcdWet::DTI;
}

const MtDTI& cOcdBadOil::getDTI() const {
    return cOcdBadOil::DTI;
}

const MtDTI& cOcdSeal::getDTI() const {
    return cOcdSeal::DTI;
}

const MtDTI& cOcdCurse::getDTI() const {
    return cOcdCurse::DTI;
}

const MtDTI& cOcdSoftBody::getDTI() const {
    return cOcdSoftBody::DTI;
}

const MtDTI& cOcdSlipDamage::getDTI() const {
    return cOcdSlipDamage::DTI;
}

const MtDTI& cOcdPoison::getDTI() const {
    return cOcdPoison::DTI;
}

const MtDTI& cOcdSpread::getDTI() const {
    return cOcdSpread::DTI;
}

const MtDTI& cOcdStone::getDTI() const {
    return cOcdStone::DTI;
}

const MtDTI& cOcdGold::getDTI() const {
    return cOcdGold::DTI;
}

const MtDTI& cOcdElectric::getDTI() const {
    return cOcdElectric::DTI;
}

const MtDTI& cOcdHolyAbsorp::getDTI() const {
    return cOcdHolyAbsorp::DTI;
}

const MtDTI& cOcdBlind::getDTI() const {
    return cOcdBlind::DTI;
}

const MtDTI& cOcdBadFireDef::getDTI() const {
    return cOcdBadFireDef::DTI;
}

const MtDTI& cOcdBadIceDef::getDTI() const {
    return cOcdBadIceDef::DTI;
}

const MtDTI& cOcdBadElectricDef::getDTI() const {
    return cOcdBadElectricDef::DTI;
}

const MtDTI& cOcdBadHolyDef::getDTI() const {
    return cOcdBadHolyDef::DTI;
}

const MtDTI& cOcdBadDarkDef::getDTI() const {
    return cOcdBadDarkDef::DTI;
}

const MtDTI& cOcdBadPhysAtk::getDTI() const {
    return cOcdBadPhysAtk::DTI;
}

const MtDTI& cOcdBadPhysDef::getDTI() const {
    return cOcdBadPhysDef::DTI;
}

const MtDTI& cOcdBadMgcAtk::getDTI() const {
    return cOcdBadMgcAtk::DTI;
}

const MtDTI& cOcdBadMgcDef::getDTI() const {
    return cOcdBadMgcDef::DTI;
}

const MtDTI& cOcdStun::getDTI() const {
    return cOcdStun::DTI;
}

bool cOcdStun::isEnableMove() const {
    return true;
}

bool cOcdStun::isEnableFinal() const {
    return true;
}

bool cOcdStun::isEnableMoveAfter() const {
    return true;
}

bool cOcdStun::isEnableEndAction() const {
    return mIsEndReaction;
}

const MtDTI& cOcdSleep::getDTI() const {
    return cOcdSleep::DTI;
}

const MtDTI& cOcdSleepChanceTime::getDTI() const {
    return cOcdSleepChanceTime::DTI;
}

const MtDTI& cOcdFreeze::getDTI() const {
    return cOcdFreeze::DTI;
}

inline cOcdStun::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStun::MyDTI cOcdStun::DTI("cOcdStun", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdSlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSlow::MyDTI cOcdSlow::DTI("cOcdSlow", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdSleep::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSleep::MyDTI cOcdSleep::DTI("cOcdSleep", &::cOcdBase::DTI, 488ul, 0u, 0u);

inline cOcdSleepChanceTime::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSleepChanceTime::MyDTI cOcdSleepChanceTime::DTI("cOcdSleepChanceTime", &::cOcdBase::DTI, 488ul, 0u, 0u);

inline cOcdWet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdWet::MyDTI cOcdWet::DTI("cOcdWet", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadOil::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadOil::MyDTI cOcdBadOil::DTI("cOcdBadOil", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdSeal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSeal::MyDTI cOcdSeal::DTI("cOcdSeal", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdCurse::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdCurse::MyDTI cOcdCurse::DTI("cOcdCurse", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdSoftBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSoftBody::MyDTI cOcdSoftBody::DTI("cOcdSoftBody", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdSlipDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSlipDamage::MyDTI cOcdSlipDamage::DTI("cOcdSlipDamage", &::cOcdBase::DTI, 488ul, 0u, 0u);

inline cOcdPoison::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdPoison::MyDTI cOcdPoison::DTI("cOcdPoison", &::cOcdSlipDamage::DTI, 488ul, 0u, 0u);

inline cOcdSpread::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSpread::MyDTI cOcdSpread::DTI("cOcdSpread", &::cOcdSlipDamage::DTI, 488ul, 0u, 0u);

inline cOcdStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStone::MyDTI cOcdStone::DTI("cOcdStone", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdGold::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGold::MyDTI cOcdGold::DTI("cOcdGold", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdFreeze::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdFreeze::MyDTI cOcdFreeze::DTI("cOcdFreeze", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdElectric::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdElectric::MyDTI cOcdElectric::DTI("cOcdElectric", &::cOcdBase::DTI, 512ul, 0u, 0u);

inline cOcdBlind::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBlind::MyDTI cOcdBlind::DTI("cOcdBlind", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadFireDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadFireDef::MyDTI cOcdBadFireDef::DTI("cOcdBadFireDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadIceDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadIceDef::MyDTI cOcdBadIceDef::DTI("cOcdBadIceDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadElectricDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadElectricDef::MyDTI cOcdBadElectricDef::DTI("cOcdBadElectricDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadHolyDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadHolyDef::MyDTI cOcdBadHolyDef::DTI("cOcdBadHolyDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadDarkDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadDarkDef::MyDTI cOcdBadDarkDef::DTI("cOcdBadDarkDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadPhysAtk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadPhysAtk::MyDTI cOcdBadPhysAtk::DTI("cOcdBadPhysAtk", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadPhysDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadPhysDef::MyDTI cOcdBadPhysDef::DTI("cOcdBadPhysDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadMgcAtk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadMgcAtk::MyDTI cOcdBadMgcAtk::DTI("cOcdBadMgcAtk", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadMgcDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadMgcDef::MyDTI cOcdBadMgcDef::DTI("cOcdBadMgcDef", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdHolyAbsorp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHolyAbsorp::MyDTI cOcdHolyAbsorp::DTI("cOcdHolyAbsorp", &::cOcdBase::DTI, 480ul, 0u, 0u);

