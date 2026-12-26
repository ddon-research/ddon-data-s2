// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdBadStatusHuman.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cAction.h"
#include "cBlowShrinkInfo.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cHumanAction.h"
#include "cNetGameServer.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "cOcdInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEffectStatusManager.h"
#include "cpHmHeadCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpHugeble.h"
#include "cpInput.h"
#include "cpJob04.h"
#include "cpKeyCommand.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpShakeCtrl.h"
#include "cpVibration.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOcdBadDarkDefHuman::getDTI() const {
    return cOcdBadDarkDefHuman::DTI;
}

void cOcdBadDarkDefHuman::init(bool initFlag) {
    this->cOcdBadDarkDef::init(initFlag);
}

void cOcdBadDarkDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadDarkDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadDarkDefHuman;
}

const MtDTI& cOcdBadElectricDefHuman::getDTI() const {
    return cOcdBadElectricDefHuman::DTI;
}

void cOcdBadElectricDefHuman::init(bool initFlag) {
    this->cOcdBadElectricDef::init(initFlag);
}

void cOcdBadElectricDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadElectricDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadElectricDefHuman;
}

const MtDTI& cOcdBadErosionBase::getDTI() const {
    return cOcdBadErosionBase::DTI;
}

__attribute__((weak)) void cOcdBadErosionBase::init(bool initFlag) {
    DDON_STUB("cOcdBadErosionBase::init")
    /* stub */
}

void cOcdBadErosionBase::move() {
    this->cOcdSlipDamage::move();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpWorkRate == nullptr) {
        return;
    }
    mStatusParam.getFreeParam0();
    mpModel->isDamageAttrActive(0x10000u);
    mpModel->getWorkRatePtr()->setSpeed(mSlowRate, cpWorkRate::RATE_OCD_EROSION);
    mpModel->getWorkRatePtr()->reUpdateRate();
    uDDOModel* t0 = mpModel;
    t0->mpEffectStatusManager->mSyncFlag = t0->mpEffectStatusManager->mSyncFlag | 16384ul;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 32768ul;
}

__attribute__((weak)) void cOcdBadErosionBase::final() {
    DDON_STUB("cOcdBadErosionBase::final")
    /* stub */
}

__attribute__((weak)) void cOcdBadErosionBase::callSlipDamageEffect() {
    DDON_STUB("cOcdBadErosionBase::callSlipDamageEffect")
    /* stub */
}

f32 cOcdBadErosionBase::getSlowRate() {
    return 1.0f;
}

MtObject* cOcdBadErosionBase::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionBase;
}

const MtDTI& cOcdBadErosionLv1::getDTI() const {
    return cOcdBadErosionLv1::DTI;
}

void cOcdBadErosionLv1::init(bool initFlag) {
    this->cOcdBadErosionBase::init(initFlag);
    if (!mpModel->mIsHuman) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpModel) + 14144) = 0;
}

f32 cOcdBadErosionLv1::getSlowRate() {
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            return static_cast<uHuman*>(mpModel)->getComAdjustParam(146u);
        }
    }
    return 1.0f;
}

__attribute__((weak)) MtObject* cOcdBadErosionLv1::MyDTI::newInstance() const {
    DDON_STUB("cOcdBadErosionLv1::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cOcdBadErosionLv2::getDTI() const {
    return cOcdBadErosionLv2::DTI;
}

f32 cOcdBadErosionLv2::getSlowRate() {
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            return static_cast<uHuman*>(mpModel)->getComAdjustParam(147u);
        }
    }
    return 1.0f;
}

MtObject* cOcdBadErosionLv2::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLv2;
}

const MtDTI& cOcdBadErosionLv3::getDTI() const {
    return cOcdBadErosionLv3::DTI;
}

void cOcdBadErosionLv3::move() {
    this->cOcdBadErosionBase::move();
    if (!mpModel->isMaster()) {
        return;
    }
    if (mpModel->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpModel->getActMgrPtr()->getActionNo() == 392) {
        mActiveTimerRate = 0.0f;
        IsTimerStoped = true;
    } else {
        if (IsTimerStoped) {
            IsTimerStoped = false;
            mActiveTimerRate = 1.0f;
        }
    }
}

f32 cOcdBadErosionLv3::getSlowRate() {
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            return static_cast<uHuman*>(mpModel)->getComAdjustParam(148u);
        }
    }
    return 1.0f;
}

MtObject* cOcdBadErosionLv3::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLv3;
}

const MtDTI& cOcdBadErosionLvMAX::getDTI() const {
    return cOcdBadErosionLvMAX::DTI;
}

__attribute__((weak)) void cOcdBadErosionLvMAX::init(bool initFlag) {
    DDON_STUB("cOcdBadErosionLvMAX::init")
    /* stub */
}

__attribute__((weak)) void cOcdBadErosionLvMAX::move() {
    DDON_STUB("cOcdBadErosionLvMAX::move")
    /* stub */
}

__attribute__((weak)) void cOcdBadErosionLvMAX::final() {
    DDON_STUB("cOcdBadErosionLvMAX::final")
    /* stub */
}

u32 cOcdBadErosionLvMAX::getBeforeUpMot() {
    return mBeforeUpMot;
}

f32 cOcdBadErosionLvMAX::getBeforeUpMotFrame() {
    return mBeforeUpMotFrame;
}

nHuman::CUSTOM_SKILL_ENUM cOcdBadErosionLvMAX::getBeforeActCustomId() {
    return mBeforeActCustomId;
}

MtObject* cOcdBadErosionLvMAX::MyDTI::newInstance() const {
    return new (16u) cOcdBadErosionLvMAX;
}

const MtDTI& cOcdBadFireDefHuman::getDTI() const {
    return cOcdBadFireDefHuman::DTI;
}

void cOcdBadFireDefHuman::init(bool initFlag) {
    this->cOcdBadFireDef::init(initFlag);
}

void cOcdBadFireDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadFireDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadFireDefHuman;
}

const MtDTI& cOcdBadHolyDefHuman::getDTI() const {
    return cOcdBadHolyDefHuman::DTI;
}

void cOcdBadHolyDefHuman::init(bool initFlag) {
    this->cOcdBadHolyDef::init(initFlag);
}

void cOcdBadHolyDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadHolyDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadHolyDefHuman;
}

const MtDTI& cOcdBadIceDefHuman::getDTI() const {
    return cOcdBadIceDefHuman::DTI;
}

void cOcdBadIceDefHuman::init(bool initFlag) {
    this->cOcdBadIceDef::init(initFlag);
}

void cOcdBadIceDefHuman::final() {
    this->cOcdBase::final();
}

MtObject* cOcdBadIceDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadIceDefHuman;
}

const MtDTI& cOcdBadMgcAtkHuman::getDTI() const {
    return cOcdBadMgcAtkHuman::DTI;
}

void cOcdBadMgcAtkHuman::init(bool initFlag) {
    this->cOcdBadMgcAtk::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadMgcAtkHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadMgcAtkHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadMgcAtkHuman;
}

const MtDTI& cOcdBadMgcDefHuman::getDTI() const {
    return cOcdBadMgcDefHuman::DTI;
}

void cOcdBadMgcDefHuman::init(bool initFlag) {
    this->cOcdBadMgcDef::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadMgcDefHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadMgcDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadMgcDefHuman;
}

const MtDTI& cOcdBadOilHuman::getDTI() const {
    return cOcdBadOilHuman::DTI;
}

void cOcdBadOilHuman::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    if (!initFlag) {
        return;
    }
    if (mpOcdCtrl == nullptr) {
        return;
    }
    if (!mpOcdCtrl->isOcdActive(12291u)) {
        return;
    }
    mpOcdCtrl->reqOcdApply(4108u, nObjCondition::OCD_REASON_NONE, -1.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
    mpOcdCtrl->reqOcdCure(12291u);
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4102u);
}

void cOcdBadOilHuman::init(bool initFlag) {
    this->cOcdBadOil::init(initFlag);
    if (initFlag) {
        if (mpOcdCtrl != nullptr) {
            if (mpOcdCtrl->isOcdActive(12291u)) {
                mpOcdCtrl->reqOcdApply(4108u, nObjCondition::OCD_REASON_NONE, -1.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
                mpOcdCtrl->reqOcdCure(12291u);
                uDDOModel* t0 = mpModel;
                if (t0->isMaster()) {
                    if (t0->mIsPlayer) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4102u);
                        cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                        if (t1 != nullptr) {
                            t1->calcStatus(255u);
                        }
                    } else {
                        cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                        if (t1 != nullptr) {
                            t1->calcStatus(255u);
                        }
                    }
                } else {
                    cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                    if (t1 != nullptr) {
                        t1->calcStatus(255u);
                    }
                }
            } else {
                cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
                if (t1 != nullptr) {
                    t1->calcStatus(255u);
                }
            }
        } else {
            cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
            if (t1 != nullptr) {
                t1->calcStatus(255u);
            }
        }
    } else {
        cContextPlayerInfo* t1 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
        if (t1 != nullptr) {
            t1->calcStatus(255u);
        }
    }
}

void cOcdBadOilHuman::final() {
    this->cOcdBadOil::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadOilHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadOilHuman;
}

const MtDTI& cOcdBadPhysAtkHuman::getDTI() const {
    return cOcdBadPhysAtkHuman::DTI;
}

void cOcdBadPhysAtkHuman::init(bool initFlag) {
    this->cOcdBadPhysAtk::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadPhysAtkHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadPhysAtkHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadPhysAtkHuman;
}

const MtDTI& cOcdBadPhysDefHuman::getDTI() const {
    return cOcdBadPhysDefHuman::DTI;
}

void cOcdBadPhysDefHuman::init(bool initFlag) {
    this->cOcdBadPhysDef::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadPhysDefHuman::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadPhysDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBadPhysDefHuman;
}

const MtDTI& cOcdBadWeakening::getDTI() const {
    return cOcdBadWeakening::DTI;
}

void cOcdBadWeakening::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdBadWeakening::move() {
    mpModel->requestOutline(32u);
}

void cOcdBadWeakening::final() {
    this->cOcdBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdBadWeakening::MyDTI::newInstance() const {
    return new (16u) cOcdBadWeakening;
}

const MtDTI& cOcdBlindHuman::getDTI() const {
    return cOcdBlindHuman::DTI;
}

void cOcdBlindHuman::init(bool initFlag) {
    this->cOcdBlind::init(initFlag);
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    rEffectProvider* pEpv = reinterpret_cast<rEffectProvider*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sEffect::getInstance()) + 1032));
    sEffectExt::EfcParam param;
    mpModel->mpEffectStatusManager->setSynchronizeEffect(1024ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 14, param, mpModel);
}

void cOcdBlindHuman::move() {
    this->cOcdBlind::move();
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 1024ul;
}

void cOcdBlindHuman::final() {
    this->cOcdBlind::final();
}

MtObject* cOcdBlindHuman::MyDTI::newInstance() const {
    return new (16u) cOcdBlindHuman;
}

const MtDTI& cOcdCurseHuman::getDTI() const {
    return cOcdCurseHuman::DTI;
}

void cOcdCurseHuman::init(bool initFlag) {
    this->cOcdCurse::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdCurseHuman::final() {
    this->cOcdCurse::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdCurseHuman::MyDTI::newInstance() const {
    return new (16u) cOcdCurseHuman;
}

const MtDTI& cOcdElectricHuman::getDTI() const {
    return cOcdElectricHuman::DTI;
}

void cOcdElectricHuman::init(bool initFlag) {
    this->cOcdElectric::init(initFlag);
    mShlJointNo = 0;
    mShlGroupNo = 1;
    mShlIndexNo = 0;
    if (mpModel->mIsHumanEnemy) {
        mShlGroupNo = 14;
        mShlIndexNo = 0;
    }
    static_cast<uHuman*>(mpModel)->cancelAutoRun();
    mDamageRate = mStatusParam.getFreeParam0();
}

void cOcdElectricHuman::final() {
    this->cOcdElectric::final();
    if (!mpModel->mIsHumanEnemy) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 297u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), -1);
    }
}

void cOcdElectricHuman::shotElectricShl() {
    if (mpModel->mIsHumanEnemy) {
        damageToShrinkEndurance();
    }
    this->cOcdElectric::shotElectricShl();
}

__attribute__((weak)) void cOcdElectricHuman::damageToShrinkEndurance() {
    DDON_STUB("cOcdElectricHuman::damageToShrinkEndurance")
    /* stub */
}

MtObject* cOcdElectricHuman::MyDTI::newInstance() const {
    return new (16u) cOcdElectricHuman;
}

const MtDTI& cOcdFreezeHuman::getDTI() const {
    return cOcdFreezeHuman::DTI;
}

__attribute__((weak)) void cOcdFreezeHuman::init(bool initFlag) {
    DDON_STUB("cOcdFreezeHuman::init")
    /* stub */
}

__attribute__((weak)) void cOcdFreezeHuman::move() {
    DDON_STUB("cOcdFreezeHuman::move")
    /* stub */
}

__attribute__((weak)) void cOcdFreezeHuman::final() {
    DDON_STUB("cOcdFreezeHuman::final")
    /* stub */
}

__attribute__((weak)) void cOcdFreezeHuman::callReleaseEffect() {
    DDON_STUB("cOcdFreezeHuman::callReleaseEffect")
    /* stub */
}

u32 cOcdFreezeHuman::getBeforeUpMot() {
    return mBeforeUpMot;
}

f32 cOcdFreezeHuman::getBeforeUpMotFrame() {
    return mBeforeUpMotFrame;
}

nHuman::CUSTOM_SKILL_ENUM cOcdFreezeHuman::getBeforeActCustomId() {
    return mBeforeActCustomId;
}

MtObject* cOcdFreezeHuman::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cOcdFreezeHuman;
}

const MtDTI& cOcdGoldHuman::getDTI() const {
    return cOcdGoldHuman::DTI;
}

__attribute__((weak)) void cOcdGoldHuman::init(bool initFlag) {
    DDON_STUB("cOcdGoldHuman::init")
    /* stub */
}

__attribute__((weak)) void cOcdGoldHuman::move() {
    DDON_STUB("cOcdGoldHuman::move")
    /* stub */
}

__attribute__((weak)) void cOcdGoldHuman::final() {
    DDON_STUB("cOcdGoldHuman::final")
    /* stub */
}

MtObject* cOcdGoldHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoldHuman;
}

const MtDTI& cOcdPoisonHuman::getDTI() const {
    return cOcdPoisonHuman::DTI;
}

void cOcdPoisonHuman::init(bool initFlag) {
    this->cOcdPoison::init(initFlag);
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    rEffectProvider* pEpv = reinterpret_cast<rEffectProvider*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sEffect::getInstance()) + 1032));
    sEffectExt::EfcParam param;
    mpModel->mpEffectStatusManager->setSynchronizeEffect(4ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1, 13, param, mpModel);
}

void cOcdPoisonHuman::move() {
    this->cOcdPoison::move();
    uDDOModel* t0 = mpModel;
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    mpModel->mpEffectStatusManager->mSyncFlag = mpModel->mpEffectStatusManager->mSyncFlag | 4ul;
}

__attribute__((weak)) void cOcdPoisonHuman::callSlipDamageEffect() {
    DDON_STUB("cOcdPoisonHuman::callSlipDamageEffect")
    /* stub */
}

MtObject* cOcdPoisonHuman::MyDTI::newInstance() const {
    return new (16u) cOcdPoisonHuman;
}

const MtDTI& cOcdSealHuman::getDTI() const {
    return cOcdSealHuman::DTI;
}

void cOcdSealHuman::init(bool initFlag) {
    this->cOcdSeal::init(initFlag);
    if (!mpModel->mIsHuman) {
        return;
    }
    static_cast<uHuman*>(mpModel)->callbackOcdSeal();
}

void cOcdSealHuman::move() {
    this->cOcdSeal::move();
}

void cOcdSealHuman::final() {
    this->cOcdSeal::final();
}

MtObject* cOcdSealHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSealHuman;
}

const MtDTI& cOcdSleepHuman::getDTI() const {
    return cOcdSleepHuman::DTI;
}

void cOcdSleepHuman::init(bool initFlag) {
    this->cOcdSleep::init(initFlag);
    mpNode = nullptr;
    if (((static_cast<unsigned long>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpModel) + 8040)) >> 8) & 4ul) == 0) {
        mpNode = mpModel->getObjCollisionPtr()->createNodeFromIndex(15u, 9, false, 0xFFFFFFFFu);
    }
    unsigned short v0_0 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpModel) + 8040);
    uDDOModel* v0_3 = mpModel;
    if ((v0_0 & 16) != 0) {
        static_cast<uHuman*>(v0_3)->cancelAutoRun();
        uHuman* pHm = static_cast<uHuman*>(v0_3);
        if (pHm->mpKeyCommand != nullptr) {
            if (pHm->mpKeyCommand->isActive()) {
                pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
            }
        }
    }
    if (!mpModel->mIsHumanEnemy) {
        mpModel->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SLEEP;
    }
    mIsFirstEnd = false;
}

__attribute__((weak)) void cOcdSleepHuman::move() {
    DDON_STUB("cOcdSleepHuman::move")
    /* stub */
}

__attribute__((weak)) void cOcdSleepHuman::final() {
    DDON_STUB("cOcdSleepHuman::final")
    /* stub */
}

MtObject* cOcdSleepHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSleepHuman;
}

const MtDTI& cOcdSlowHuman::getDTI() const {
    return cOcdSlowHuman::DTI;
}

void cOcdSlowHuman::init(bool initFlag) {
    this->cOcdSlow::init(initFlag);
}

void cOcdSlowHuman::move() {
    this->cOcdSlow::move();
}

void cOcdSlowHuman::final() {
    this->cOcdSlow::final();
}

MtObject* cOcdSlowHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSlowHuman;
}

const MtDTI& cOcdSoftBodyHuman::getDTI() const {
    return cOcdSoftBodyHuman::DTI;
}

void cOcdSoftBodyHuman::init(bool initFlag) {
    this->cOcdSoftBody::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdSoftBodyHuman::final() {
    this->cOcdSoftBody::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdSoftBodyHuman::MyDTI::newInstance() const {
    return new (16u) cOcdSoftBodyHuman;
}

const MtDTI& cOcdSpreadHuman::getDTI() const {
    return cOcdSpreadHuman::DTI;
}

void cOcdSpreadHuman::init(bool initFlag) {
    // Approximate from the ELF
    this->cOcdSpread::init(initFlag);
    if (mpModel->isMaster()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->uDDOModel::mIsHuman) {
            pHm->cancelAutoRun();
            f32 t0 = pHm->getComAdjustParam(70u);
            if (pHm->mpKeyCommand != nullptr) {
                if (pHm->mpKeyCommand->isActive()) {
                    pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
                    uDDOModel* t1 = mpModel;
                    if (t1->isMaster()) {
                        t1->getInputPtr()->initLeverGacha(static_cast<int>(t0));
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        if (!t2->mIsHumanEnemy) {
                            t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                        }
                        mIsFirstEnd = false;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    } else {
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        if (!t2->mIsHumanEnemy) {
                            t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                        }
                        mIsFirstEnd = false;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    }
                } else {
                    uDDOModel* t1 = mpModel;
                    if (t1->isMaster()) {
                        t1->getInputPtr()->initLeverGacha(static_cast<int>(t0));
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        if (!t2->mIsHumanEnemy) {
                            t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                        }
                        mIsFirstEnd = false;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    } else {
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        if (!t2->mIsHumanEnemy) {
                            t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                        }
                        mIsFirstEnd = false;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    }
                }
            } else {
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    t1->getInputPtr()->initLeverGacha(static_cast<int>(t0));
                    mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                    mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                    mRno = 0;
                    uDDOModel* t2 = mpModel;
                    if (!t2->mIsHumanEnemy) {
                        t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                    }
                    mIsFirstEnd = false;
                    mMotSpeedCtrl.mIsSpeedUp = false;
                    mMotSpeedCtrl.mGachaCount = 0;
                    mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                    mMotSpeedCtrl.mMotSpeed = 1.0f;
                    t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                    t2->getWorkRatePtr()->reUpdateRate();
                } else {
                    mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                    mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                    mRno = 0;
                    uDDOModel* t2 = mpModel;
                    if (!t2->mIsHumanEnemy) {
                        t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                    }
                    mIsFirstEnd = false;
                    mMotSpeedCtrl.mIsSpeedUp = false;
                    mMotSpeedCtrl.mGachaCount = 0;
                    mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                    mMotSpeedCtrl.mMotSpeed = 1.0f;
                    t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                    t2->getWorkRatePtr()->reUpdateRate();
                }
            }
        } else {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                t1->getInputPtr()->initLeverGacha(1);
                mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                mRno = 0;
                uDDOModel* t2 = mpModel;
                if (!t2->mIsHumanEnemy) {
                    t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                }
                mIsFirstEnd = false;
                mMotSpeedCtrl.mIsSpeedUp = false;
                mMotSpeedCtrl.mGachaCount = 0;
                mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                mMotSpeedCtrl.mMotSpeed = 1.0f;
                t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                t2->getWorkRatePtr()->reUpdateRate();
            } else {
                mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdSpreadHuman::callLeverGacha);
                mRno = 0;
                uDDOModel* t2 = mpModel;
                if (!t2->mIsHumanEnemy) {
                    t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
                }
                mIsFirstEnd = false;
                mMotSpeedCtrl.mIsSpeedUp = false;
                mMotSpeedCtrl.mGachaCount = 0;
                mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                mMotSpeedCtrl.mMotSpeed = 1.0f;
                t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                t2->getWorkRatePtr()->reUpdateRate();
            }
        }
    } else {
        mRno = 0;
        uDDOModel* t2 = mpModel;
        if (!t2->mIsHumanEnemy) {
            t2->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_SPREAD;
        }
        mIsFirstEnd = false;
        mMotSpeedCtrl.mIsSpeedUp = false;
        mMotSpeedCtrl.mGachaCount = 0;
        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
        mMotSpeedCtrl.mMotSpeed = 1.0f;
        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
        t2->getWorkRatePtr()->reUpdateRate();
    }
}

__attribute__((weak)) void cOcdSpreadHuman::move() {
    DDON_STUB("cOcdSpreadHuman::move")
    /* stub */
}

__attribute__((weak)) void cOcdSpreadHuman::final() {
    DDON_STUB("cOcdSpreadHuman::final")
    /* stub */
}

void cOcdSpreadHuman::callLeverGacha() {
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    cpActionManager* t2 = t0->getActMgrPtr();
    u32 actNo = t2->getActionNo();
    if (actNo != 159) {
        return;
    }
    uDDOModel* t4 = mpModel;
    s32 t5 = mMotSpeedCtrl.mGachaCount;
    mMotSpeedCtrl.mGachaCount = t5 + 1;
    if (t5 > 1) {
        mMotSpeedCtrl.mIsSpeedUp = true;
        mMotSpeedCtrl.mSpeedUpTimer = 30.0f;
        f32 t6 = mMotSpeedCtrl.mMotSpeed;
        float t7 = 0.1f;
        mMotSpeedCtrl.mMotSpeed = t6 + t7;
        if (t4->mIsHuman) {
            f32 t10 = static_cast<uHuman*>(t4)->getComAdjustParam(94u);
            f32 t11 = mMotSpeedCtrl.mMotSpeed;
            if (t11 >= t10) {
                mMotSpeedCtrl.mMotSpeed = t10;
            }
        } else {
            float t12 = 5.0f;
            if (mMotSpeedCtrl.mMotSpeed >= t12) {
                mMotSpeedCtrl.mMotSpeed = t12;
            }
        }
    }
}

__attribute__((weak)) MtObject* cOcdSpreadHuman::MyDTI::newInstance() const {
    DDON_STUB("cOcdSpreadHuman::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cOcdStoneHuman::getDTI() const {
    return cOcdStoneHuman::DTI;
}

__attribute__((weak)) void cOcdStoneHuman::init(bool initFlag) {
    DDON_STUB("cOcdStoneHuman::init")
    /* stub */
}

__attribute__((weak)) void cOcdStoneHuman::move() {
    DDON_STUB("cOcdStoneHuman::move")
    /* stub */
}

__attribute__((weak)) void cOcdStoneHuman::final() {
    DDON_STUB("cOcdStoneHuman::final")
    /* stub */
}

MtObject* cOcdStoneHuman::MyDTI::newInstance() const {
    return new (16u) cOcdStoneHuman;
}

const MtDTI& cOcdStunHuman::getDTI() const {
    return cOcdStunHuman::DTI;
}

void cOcdStunHuman::init(bool initFlag) {
    // Approximate from the ELF
    this->cOcdStun::init(initFlag);
    if (!mpModel->mIsHumanEnemy) {
        mpModel->mTouchType = nDDOModel::TOUCH_OCD_RESCUE_STUN;
    }
    if (mpModel->isMaster()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->uDDOModel::mIsHuman) {
            pHm->cancelAutoRun();
            f32 t0 = pHm->getComAdjustParam(69u);
            if (pHm->mpKeyCommand != nullptr) {
                if (pHm->mpKeyCommand->isActive()) {
                    pHm->mpKeyCommand->setActiveCheckCommand(false, cpKeyCommand::CHECK_CMD_PRI_OCD);
                    uDDOModel* t1 = mpModel;
                    if (t1->isMaster()) {
                        t1->getInputPtr()->initLeverGacha(static_cast<int>(t0));
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    } else {
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    }
                } else {
                    uDDOModel* t1 = mpModel;
                    if (t1->isMaster()) {
                        t1->getInputPtr()->initLeverGacha(static_cast<int>(t0));
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    } else {
                        mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                        mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                        mRno = 0;
                        uDDOModel* t2 = mpModel;
                        mMotSpeedCtrl.mIsSpeedUp = false;
                        mMotSpeedCtrl.mGachaCount = 0;
                        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                        mMotSpeedCtrl.mMotSpeed = 1.0f;
                        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                        t2->getWorkRatePtr()->reUpdateRate();
                    }
                }
            } else {
                uDDOModel* t1 = mpModel;
                if (t1->isMaster()) {
                    t1->getInputPtr()->initLeverGacha(static_cast<int>(t0));
                    mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                    mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                    mRno = 0;
                    uDDOModel* t2 = mpModel;
                    mMotSpeedCtrl.mIsSpeedUp = false;
                    mMotSpeedCtrl.mGachaCount = 0;
                    mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                    mMotSpeedCtrl.mMotSpeed = 1.0f;
                    t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                    t2->getWorkRatePtr()->reUpdateRate();
                } else {
                    mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                    mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                    mRno = 0;
                    uDDOModel* t2 = mpModel;
                    mMotSpeedCtrl.mIsSpeedUp = false;
                    mMotSpeedCtrl.mGachaCount = 0;
                    mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                    mMotSpeedCtrl.mMotSpeed = 1.0f;
                    t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                    t2->getWorkRatePtr()->reUpdateRate();
                }
            }
        } else {
            uDDOModel* t1 = mpModel;
            if (t1->isMaster()) {
                t1->getInputPtr()->initLeverGacha(1);
                mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                mRno = 0;
                uDDOModel* t2 = mpModel;
                mMotSpeedCtrl.mIsSpeedUp = false;
                mMotSpeedCtrl.mGachaCount = 0;
                mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                mMotSpeedCtrl.mMotSpeed = 1.0f;
                t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                t2->getWorkRatePtr()->reUpdateRate();
            } else {
                mLeverGachaChecker.mpCallbackOwner = static_cast<MtObject*>(this);
                mLeverGachaChecker.mpCallback = static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(&::cOcdStunHuman::callLeverGacha);
                mRno = 0;
                uDDOModel* t2 = mpModel;
                mMotSpeedCtrl.mIsSpeedUp = false;
                mMotSpeedCtrl.mGachaCount = 0;
                mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
                mMotSpeedCtrl.mMotSpeed = 1.0f;
                t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
                t2->getWorkRatePtr()->reUpdateRate();
            }
        }
    } else {
        mRno = 0;
        uDDOModel* t2 = mpModel;
        mMotSpeedCtrl.mIsSpeedUp = false;
        mMotSpeedCtrl.mGachaCount = 0;
        mMotSpeedCtrl.mSpeedUpTimer = 0.0f;
        mMotSpeedCtrl.mMotSpeed = 1.0f;
        t2->getWorkRatePtr()->setSpeed(1.0f, cpWorkRate::RATE_OCD_SLOW);
        t2->getWorkRatePtr()->reUpdateRate();
    }
    mIsFirstEnd = false;
}

__attribute__((weak)) void cOcdStunHuman::move() {
    DDON_STUB("cOcdStunHuman::move")
    /* stub */
}

__attribute__((weak)) void cOcdStunHuman::final() {
    DDON_STUB("cOcdStunHuman::final")
    /* stub */
}

void cOcdStunHuman::callLeverGacha() {
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    cpActionManager* t2 = t0->getActMgrPtr();
    u32 actNo = t2->getActionNo();
    if (actNo != 155) {
        return;
    }
    uDDOModel* t4 = mpModel;
    s32 t5 = mMotSpeedCtrl.mGachaCount;
    mMotSpeedCtrl.mGachaCount = t5 + 1;
    if (t5 > 1) {
        mMotSpeedCtrl.mIsSpeedUp = true;
        mMotSpeedCtrl.mSpeedUpTimer = 30.0f;
        f32 t6 = mMotSpeedCtrl.mMotSpeed;
        float t7 = 0.1f;
        mMotSpeedCtrl.mMotSpeed = t6 + t7;
        if (t4->mIsHuman) {
            f32 t10 = static_cast<uHuman*>(t4)->getComAdjustParam(94u);
            f32 t11 = mMotSpeedCtrl.mMotSpeed;
            if (t11 >= t10) {
                mMotSpeedCtrl.mMotSpeed = t10;
            }
        } else {
            float t12 = 5.0f;
            if (mMotSpeedCtrl.mMotSpeed >= t12) {
                mMotSpeedCtrl.mMotSpeed = t12;
            }
        }
    }
}

MtObject* cOcdStunHuman::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cOcdStunHuman;
}

const MtDTI& cOcdWetHuman::getDTI() const {
    return cOcdWetHuman::DTI;
}

void cOcdWetHuman::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
    if (!initFlag) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (t0->isMaster()) {
        if (t0->mIsPlayer) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4101u);
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        } else {
            if (mpModel->isMaster()) {
                mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
            }
        }
    } else {
        if (mpModel->isMaster()) {
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        }
    }
}

void cOcdWetHuman::init(bool initFlag) {
    this->cOcdWet::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 != nullptr) {
        t0->calcStatus(255u);
    }
    if (!initFlag) {
        return;
    }
    uDDOModel* t1 = mpModel;
    if (t1->isMaster()) {
        if (t1->mIsPlayer) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendBadStatusNotice(4101u);
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        } else {
            if (mpModel->isMaster()) {
                mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
            }
        }
    } else {
        if (mpModel->isMaster()) {
            mpModel->getOcdCtrlPtr()->reqOcdCure(12291u);
        }
    }
}

void cOcdWetHuman::final() {
    this->cOcdWet::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdWetHuman::MyDTI::newInstance() const {
    return new (16u) cOcdWetHuman;
}

void nOcdHumanUtil::cLeverGachaChecker::startupLeverGacha(s32 count, uDDOModel& Owner) {
    if (!Owner.isMaster()) {
        return;
    }
    Owner.getInputPtr()->initLeverGacha(count);
}

bool nOcdHumanUtil::cLeverGachaChecker::checkSuccess(uDDOModel& Owner) {
    if (Owner.isMaster()) {
        if (Owner.getInputPtr()->checkLeverGacha()) {
            if (mpCallbackOwner != nullptr) {
                if (mpCallback != static_cast<nOcdHumanUtil::cLeverGachaChecker::LEVER_GACHA_NOTICE>(0)) {
                    (mpCallbackOwner->*mpCallback)();
                }
            }
        }
        return Owner.getInputPtr()->isLeverGachaSuccess();
    } else {
        return false;
    }
}

inline cOcdStunHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStunHuman::MyDTI cOcdStunHuman::DTI("cOcdStunHuman", &::cOcdStun::DTI, 536ul, 0u, 0u);

inline cOcdSlowHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSlowHuman::MyDTI cOcdSlowHuman::DTI("cOcdSlowHuman", &::cOcdSlow::DTI, 480ul, 0u, 0u);

inline cOcdSleepHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSleepHuman::MyDTI cOcdSleepHuman::DTI("cOcdSleepHuman", &::cOcdSleep::DTI, 504ul, 0u, 0u);

inline cOcdWetHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdWetHuman::MyDTI cOcdWetHuman::DTI("cOcdWetHuman", &::cOcdWet::DTI, 480ul, 0u, 0u);

inline cOcdBadOilHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadOilHuman::MyDTI cOcdBadOilHuman::DTI("cOcdBadOilHuman", &::cOcdBadOil::DTI, 480ul, 0u, 0u);

inline cOcdSealHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSealHuman::MyDTI cOcdSealHuman::DTI("cOcdSealHuman", &::cOcdSeal::DTI, 480ul, 0u, 0u);

inline cOcdCurseHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdCurseHuman::MyDTI cOcdCurseHuman::DTI("cOcdCurseHuman", &::cOcdCurse::DTI, 480ul, 0u, 0u);

inline cOcdSoftBodyHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSoftBodyHuman::MyDTI cOcdSoftBodyHuman::DTI("cOcdSoftBodyHuman", &::cOcdSoftBody::DTI, 480ul, 0u, 0u);

inline cOcdPoisonHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdPoisonHuman::MyDTI cOcdPoisonHuman::DTI("cOcdPoisonHuman", &::cOcdPoison::DTI, 488ul, 0u, 0u);

inline cOcdSpreadHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdSpreadHuman::MyDTI cOcdSpreadHuman::DTI("cOcdSpreadHuman", &::cOcdSpread::DTI, 544ul, 0u, 0u);

inline cOcdStoneHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdStoneHuman::MyDTI cOcdStoneHuman::DTI("cOcdStoneHuman", &::cOcdStone::DTI, 504ul, 0u, 0u);

inline cOcdGoldHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoldHuman::MyDTI cOcdGoldHuman::DTI("cOcdGoldHuman", &::cOcdGold::DTI, 504ul, 0u, 0u);

inline cOcdFreezeHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdFreezeHuman::MyDTI cOcdFreezeHuman::DTI("cOcdFreezeHuman", &::cOcdFreeze::DTI, 536ul, 0u, 0u);

inline cOcdElectricHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdElectricHuman::MyDTI cOcdElectricHuman::DTI("cOcdElectricHuman", &::cOcdElectric::DTI, 512ul, 0u, 0u);

inline cOcdBlindHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBlindHuman::MyDTI cOcdBlindHuman::DTI("cOcdBlindHuman", &::cOcdBlind::DTI, 480ul, 0u, 0u);

inline cOcdBadFireDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadFireDefHuman::MyDTI cOcdBadFireDefHuman::DTI("cOcdBadFireDefHuman", &::cOcdBadFireDef::DTI, 480ul, 0u, 0u);

inline cOcdBadIceDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadIceDefHuman::MyDTI cOcdBadIceDefHuman::DTI("cOcdBadIceDefHuman", &::cOcdBadIceDef::DTI, 480ul, 0u, 0u);

inline cOcdBadElectricDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadElectricDefHuman::MyDTI cOcdBadElectricDefHuman::DTI("cOcdBadElectricDefHuman", &::cOcdBadElectricDef::DTI, 480ul, 0u, 0u);

inline cOcdBadHolyDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadHolyDefHuman::MyDTI cOcdBadHolyDefHuman::DTI("cOcdBadHolyDefHuman", &::cOcdBadHolyDef::DTI, 480ul, 0u, 0u);

inline cOcdBadDarkDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadDarkDefHuman::MyDTI cOcdBadDarkDefHuman::DTI("cOcdBadDarkDefHuman", &::cOcdBadDarkDef::DTI, 480ul, 0u, 0u);

inline cOcdBadPhysAtkHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadPhysAtkHuman::MyDTI cOcdBadPhysAtkHuman::DTI("cOcdBadPhysAtkHuman", &::cOcdBadPhysAtk::DTI, 480ul, 0u, 0u);

inline cOcdBadPhysDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadPhysDefHuman::MyDTI cOcdBadPhysDefHuman::DTI("cOcdBadPhysDefHuman", &::cOcdBadPhysDef::DTI, 480ul, 0u, 0u);

inline cOcdBadMgcAtkHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadMgcAtkHuman::MyDTI cOcdBadMgcAtkHuman::DTI("cOcdBadMgcAtkHuman", &::cOcdBadMgcAtk::DTI, 480ul, 0u, 0u);

inline cOcdBadMgcDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadMgcDefHuman::MyDTI cOcdBadMgcDefHuman::DTI("cOcdBadMgcDefHuman", &::cOcdBadMgcDef::DTI, 480ul, 0u, 0u);

inline cOcdBadWeakening::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadWeakening::MyDTI cOcdBadWeakening::DTI("cOcdBadWeakening", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdBadErosionBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionBase::MyDTI cOcdBadErosionBase::DTI("cOcdBadErosionBase", &::cOcdSlipDamage::DTI, 504ul, 0u, 0u);

inline cOcdBadErosionLv1::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLv1::MyDTI cOcdBadErosionLv1::DTI("cOcdBadErosionLv1", &::cOcdBadErosionBase::DTI, 504ul, 0u, 0u);

inline cOcdBadErosionLv2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLv2::MyDTI cOcdBadErosionLv2::DTI("cOcdBadErosionLv2", &::cOcdBadErosionBase::DTI, 504ul, 0u, 0u);

inline cOcdBadErosionLv3::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLv3::MyDTI cOcdBadErosionLv3::DTI("cOcdBadErosionLv3", &::cOcdBadErosionBase::DTI, 512ul, 0u, 0u);

inline cOcdBadErosionLvMAX::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdBadErosionLvMAX::MyDTI cOcdBadErosionLvMAX::DTI("cOcdBadErosionLvMAX", &::cOcdBase::DTI, 512ul, 0u, 0u);

