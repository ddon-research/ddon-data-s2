// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOcdGoodStatusHuman.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cOcdBase.h"
#include "cOcdGoodStatus.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpEquip.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uLantern.h"
#include "uShlCondition.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cOcdGoodStatusHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodStatusHuman;
}

cOcdGoodStatusHuman::~cOcdGoodStatusHuman() {
}

void cOcdGoodStatusHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodStatusHuman::move() {
    cOcdBase::move();
    if (mCountForEffect == 0) {
        sEffectExt::EfcParam param;
        param.setParent(mpModel, 0);
        static_cast<sEffectExt*>(sEffect::getInstance())->setCommonEffect(1, 4, param, nullptr, 0);
    }
    mCountForEffect++;
    if (mCountForEffect > 40) {
        mCountForEffect = 0;
    }
}

void cOcdGoodStatusHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodPhysAtkHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodPhysAtkHuman;
}

void cOcdGoodPhysAtkHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodPhysAtkHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodPhysDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodPhysDefHuman;
}

void cOcdGoodPhysDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodPhysDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodMgcAtkHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodMgcAtkHuman;
}

void cOcdGoodMgcAtkHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodMgcAtkHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodMgcDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodMgcDefHuman;
}

void cOcdGoodMgcDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodMgcDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodPowerHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodPowerHuman;
}

void cOcdGoodPowerHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodPowerHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodEnduranceHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodEnduranceHuman;
}

void cOcdGoodEnduranceHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodEnduranceHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodGutsHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodGutsHuman;
}

void cOcdGoodGutsHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodGutsHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodFireDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodFireDefHuman;
}

void cOcdGoodFireDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodFireDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodIceDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodIceDefHuman;
}

void cOcdGoodIceDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodIceDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodElectricDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodElectricDefHuman;
}

void cOcdGoodElectricDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodElectricDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodHolyDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodHolyDefHuman;
}

void cOcdGoodHolyDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodHolyDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodDarkDefHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodDarkDefHuman;
}

void cOcdGoodDarkDefHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdGoodDarkDefHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodHitPointHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodHitPointHuman;
}

void cOcdGoodHitPointHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 != nullptr) {
        t0->calcStatus(255u);
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->uDDOModel::mIsHuman) {
            if (pHm->isTakeSpa()) {
                sPlayerManager::getInstance()->onOnsenFlag(pHm, nHuman::ONSEN_HP_UP);
            }
        }
    } else {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->uDDOModel::mIsHuman) {
            if (pHm->isTakeSpa()) {
                sPlayerManager::getInstance()->onOnsenFlag(pHm, nHuman::ONSEN_HP_UP);
            }
        }
    }
}

void cOcdGoodHitPointHuman::move() {
    cOcdBase::move();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (sPlayerManager::getInstance()->isOnsenTime(nHuman::ONSEN_HP_UP, pHm)) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            f32 onsenTime = sPlayerManager::getInstance()->getHumanAdjustParam(138) * 1800.0f;
            f32 max = mStatusParam.getActiveTimeMax();
            s32 level = 0, param = 0;
            bool isUseAbility = false;
            f32 useParam = 0.0f;
            if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0232, level, param, 0)) {
                useParam = static_cast<f32>(param) / 100.0f;
                isUseAbility = true;
            }
            s32 level2 = 0, param2 = 0;
            if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0451, level2, param2, 0)) {
                if (level < level2) {
                    useParam = static_cast<f32>(param2) / 100.0f;
                    isUseAbility = true;
                }
            }
            if (isUseAbility) {
                onsenTime *= useParam;
            }
            f32 rate = max / onsenTime;
            setActiveTimerRate(rate);
        } else {
            setActiveTimerRate(1.0f);
        }
    }
}

void cOcdGoodHitPointHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodStaminaHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodStaminaHuman;
}

void cOcdGoodStaminaHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 != nullptr) {
        t0->calcStatus(255u);
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->uDDOModel::mIsHuman) {
            if (pHm->isTakeSpa()) {
                sPlayerManager::getInstance()->onOnsenFlag(pHm, nHuman::ONSEN_ST_UP);
            }
        }
    } else {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (pHm->uDDOModel::mIsHuman) {
            if (pHm->isTakeSpa()) {
                sPlayerManager::getInstance()->onOnsenFlag(pHm, nHuman::ONSEN_ST_UP);
            }
        }
    }
}

void cOcdGoodStaminaHuman::move() {
    cOcdBase::move();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        if (sPlayerManager::getInstance()->isOnsenTime(nHuman::ONSEN_ST_UP, pHm)) {
            uHuman* pHm = static_cast<uHuman*>(mpModel);
            f32 onsenTime = sPlayerManager::getInstance()->getHumanAdjustParam(138) * 1800.0f;
            f32 max = mStatusParam.getActiveTimeMax();
            s32 level = 0, param = 0;
            bool isUseAbility = false;
            f32 useParam = 0.0f;
            if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0232, level, param, 0)) {
                useParam = static_cast<f32>(param) / 100.0f;
                isUseAbility = true;
            }
            s32 level2 = 0, param2 = 0;
            if (pHm->getContextPlayerInfo() != nullptr && pHm->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0451, level2, param2, 0)) {
                if (level < level2) {
                    useParam = static_cast<f32>(param2) / 100.0f;
                    isUseAbility = true;
                }
            }
            if (isUseAbility) {
                onsenTime *= useParam;
            }
            f32 rate = max / onsenTime;
            setActiveTimerRate(rate);
        } else {
            setActiveTimerRate(1.0f);
        }
    }
}

void cOcdGoodStaminaHuman::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdGoodExpLuckHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodExpLuckHuman;
}

void cOcdGoodExpLuckHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
}

void cOcdGoodExpLuckHuman::final() {
    this->cOcdGoodStatusBase::final();
}

MtObject* cOcdGoodMoneyLuckHuman::MyDTI::newInstance() const {
    return new (16u) cOcdGoodMoneyLuckHuman;
}

void cOcdGoodMoneyLuckHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
}

void cOcdGoodMoneyLuckHuman::final() {
    this->cOcdGoodStatusBase::final();
}

MtObject* cOcdLanthanumHuman::MyDTI::newInstance() const {
    return new (16u) cOcdLanthanumHuman;
}

cOcdLanthanumHuman::~cOcdLanthanumHuman() {
}

void cOcdLanthanumHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    uLantern* t0 = new (16u) uLantern(mpModel);
    if ((mpLantern = t0) != nullptr) {
        sUnit::getInstance()->addBottom(LINE_13, static_cast<cUnit*>(t0), sUnitExt::GPT_OBJ2);
    }
    if (!initFlag) {
        return;
    }
    if ((mpModel->mUnitId & 72u) == 0) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 610u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

void cOcdLanthanumHuman::move() {
    this->cOcdBase::move();
    cpEquip* eq = static_cast<cpEquip*>(mpModel->mComponentMgr.getRootComponent()->find(cpEquip::DTI, true, true));
    if (eq == nullptr) {
        return;
    }
    uWeapon* l = eq->getLantern();
    if (l == nullptr) {
        return;
    }
    cpDDMrlMgr* mm = static_cast<cpDDMrlMgr*>(l->mComponentMgr.getRootComponent()->find(cpDDMrlMgr::DTI, true, true));
    if (mm == nullptr) {
        return;
    }
    mm->requestMaterialAnimation(cpDDMrlMgr::ANIM_NAME_TBL[7], 0u, static_cast<MtTypedArray<cpDDMrlMgr::cMaterialAnimationRequestData>*>(nullptr));
}

void cOcdLanthanumHuman::final() {
    this->cOcdGoodStatusBase::final();
    if (mpLantern != nullptr) {
        mpLantern->kill();
        mpLantern = nullptr;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 615u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

MtObject* cOcdExplosiveArrowHuman::MyDTI::newInstance() const {
    return new (16u) cOcdExplosiveArrowHuman;
}

cOcdExplosiveArrowHuman::~cOcdExplosiveArrowHuman() {
}

void cOcdExplosiveArrowHuman::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
}

void cOcdExplosiveArrowHuman::final() {
    this->cOcdGoodStatusBase::final();
}

MtObject* cOcdElementCover::MyDTI::newInstance() const {
    return new (16u) cOcdElementCover;
}

cOcdElementCover::~cOcdElementCover() {
}

void cOcdElementCover::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 != nullptr) {
        t0->calcStatus(255u);
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 915u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

void cOcdElementCover::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdElementCover::callbackHitShlCondition_Catch(const cShlConditionInfo* pShlInfo) {
    this->cOcdBase::callbackHitShlCondition_Catch(pShlInfo);
    if (pShlInfo == nullptr) {
        return;
    }
    uDDOModel* t0 = mpModel;
    if (!t0->mIsHuman) {
        return;
    }
    if (t0 == nullptr) {
        return;
    }
    cContextInterface::setElementCoverType(t0->mContextInterface.mpContextInstance, pShlInfo->mElementType);
    cContextInterface::setElementCoverRate(t0->mContextInterface.mpContextInstance, pShlInfo->mAdjustParam0);
    cContextInterface::setElementCoverDamageRate(t0->mContextInterface.mpContextInstance, pShlInfo->mAdjustParam1);
}

nDDOGame::ELEMENT_TYPE cOcdElementCover::getElemnentType() const {
    if (mpModel->mIsHuman) {
        if (mpModel != nullptr) {
            return cContextInterface::getElementCoverType(mpModel->mContextInterface.mpContextInstance);
        }
    }
    return nDDOGame::ELEMENT_TYPE_START_ELEMENT;
}

f32 cOcdElementCover::getAdjsutRate() const {
    if (mpModel->mIsHuman) {
        if (mpModel != nullptr) {
            return cContextInterface::getElementCoverRate(mpModel->mContextInterface.mpContextInstance);
        }
    }
    return 0.0f;
}

f32 cOcdElementCover::getAdjustDamageRate() const {
    if (mpModel->mIsHuman) {
        if (mpModel != nullptr) {
            return cContextInterface::getElementCoverDamageRate(mpModel->mContextInterface.mpContextInstance);
        }
    }
    return 0.0f;
}

MtObject* cOcdHumanGoldStoneBuff::MyDTI::newInstance() const {
    return new (16u) cOcdHumanGoldStoneBuff;
}

void cOcdHumanGoldStoneBuff::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    mGoldEffTimer = 0.0f;
}

void cOcdHumanGoldStoneBuff::move() {
    cOcdBase::move();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        pHm->addInvType(nObjCollision::INV_TYPE_GOLD_STONE_BUFF);
    }
    mGoldEffTimer -= mpModel->getDeltaTime();
    if (mGoldEffTimer <= 0.0f) {
        mGoldEffTimer = 40.0f;
        rEffectProvider* pEpv = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonEPV(0);
        sEffectExt::EfcParam param;
        param.setParent(mpModel, -1);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 1, 32, param, mpModel);
    }
    mpModel->requestOutline(31);
}

void cOcdHumanGoldStoneBuff::final() {
    this->cOcdBase::final();
}

MtObject* cOcdHumanAttackFeild::MyDTI::newInstance() const {
    return new (16u) cOcdHumanAttackFeild;
}

void cOcdHumanAttackFeild::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 905u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

MtObject* cOcdHumanDefenceFeild::MyDTI::newInstance() const {
    return new (16u) cOcdHumanDefenceFeild;
}

void cOcdHumanDefenceFeild::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 910u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

MtObject* cOcdHumanIronFeild::MyDTI::newInstance() const {
    return new (16u) cOcdHumanIronFeild;
}

void cOcdHumanIronFeild::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 920u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

void cOcdHumanIronFeild::move() {
    this->cOcdBase::move();
    if (!mpModel->mIsHuman) {
        return;
    }
    mpModel->requestOutline(30u);
}

void cOcdHumanIronFeild::final() {
    this->cOcdBase::final();
}

MtObject* cOcdHumanSolaceFeild::MyDTI::newInstance() const {
    return new (16u) cOcdHumanSolaceFeild;
}

void cOcdHumanSolaceFeild::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 != nullptr) {
        t0->calcStatus(255u);
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 920u, static_cast<MtObject*>(mpModel), static_cast<const uCoord*>(mpModel), 2);
}

void cOcdHumanSolaceFeild::move() {
    this->cOcdGoodStatusHuman::move();
    if (!mpModel->mIsHuman) {
        return;
    }
    mpModel->requestOutline(33u);
}

void cOcdHumanSolaceFeild::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

MtObject* cOcdHumanErosionEndurance::MyDTI::newInstance() const {
    return new (16u) cOcdHumanErosionEndurance;
}

void cOcdHumanErosionEndurance::init(bool initFlag) {
    this->cOcdGoodStatusBase::init(initFlag);
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

void cOcdHumanErosionEndurance::move() {
    this->cOcdGoodStatusHuman::move();
}

void cOcdHumanErosionEndurance::final() {
    this->cOcdGoodStatusBase::final();
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(mpModel->mContextInterface.mpContextInstance);
    if (t0 == nullptr) {
        return;
    }
    t0->calcStatus(255u);
}

const MtDTI& cOcdGoodPhysAtkHuman::getDTI() const {
    return cOcdGoodPhysAtkHuman::DTI;
}

const MtDTI& cOcdGoodPhysDefHuman::getDTI() const {
    return cOcdGoodPhysDefHuman::DTI;
}

const MtDTI& cOcdGoodMgcAtkHuman::getDTI() const {
    return cOcdGoodMgcAtkHuman::DTI;
}

const MtDTI& cOcdGoodMgcDefHuman::getDTI() const {
    return cOcdGoodMgcDefHuman::DTI;
}

const MtDTI& cOcdGoodPowerHuman::getDTI() const {
    return cOcdGoodPowerHuman::DTI;
}

const MtDTI& cOcdGoodEnduranceHuman::getDTI() const {
    return cOcdGoodEnduranceHuman::DTI;
}

const MtDTI& cOcdGoodGutsHuman::getDTI() const {
    return cOcdGoodGutsHuman::DTI;
}

const MtDTI& cOcdGoodFireDefHuman::getDTI() const {
    return cOcdGoodFireDefHuman::DTI;
}

const MtDTI& cOcdGoodIceDefHuman::getDTI() const {
    return cOcdGoodIceDefHuman::DTI;
}

const MtDTI& cOcdGoodElectricDefHuman::getDTI() const {
    return cOcdGoodElectricDefHuman::DTI;
}

const MtDTI& cOcdGoodHolyDefHuman::getDTI() const {
    return cOcdGoodHolyDefHuman::DTI;
}

const MtDTI& cOcdGoodDarkDefHuman::getDTI() const {
    return cOcdGoodDarkDefHuman::DTI;
}

const MtDTI& cOcdGoodHitPointHuman::getDTI() const {
    return cOcdGoodHitPointHuman::DTI;
}

const MtDTI& cOcdGoodStaminaHuman::getDTI() const {
    return cOcdGoodStaminaHuman::DTI;
}

const MtDTI& cOcdGoodExpLuckHuman::getDTI() const {
    return cOcdGoodExpLuckHuman::DTI;
}

const MtDTI& cOcdGoodMoneyLuckHuman::getDTI() const {
    return cOcdGoodMoneyLuckHuman::DTI;
}

const MtDTI& cOcdHumanGoldStoneBuff::getDTI() const {
    return cOcdHumanGoldStoneBuff::DTI;
}

const MtDTI& cOcdHumanAttackFeild::getDTI() const {
    return cOcdHumanAttackFeild::DTI;
}

const MtDTI& cOcdHumanDefenceFeild::getDTI() const {
    return cOcdHumanDefenceFeild::DTI;
}

const MtDTI& cOcdHumanIronFeild::getDTI() const {
    return cOcdHumanIronFeild::DTI;
}

const MtDTI& cOcdGoodStatusHuman::getDTI() const {
    return cOcdGoodStatusHuman::DTI;
}

const MtDTI& cOcdHumanSolaceFeild::getDTI() const {
    return cOcdHumanSolaceFeild::DTI;
}

const MtDTI& cOcdHumanErosionEndurance::getDTI() const {
    return cOcdHumanErosionEndurance::DTI;
}

const MtDTI& cOcdLanthanumHuman::getDTI() const {
    return cOcdLanthanumHuman::DTI;
}

const MtDTI& cOcdExplosiveArrowHuman::getDTI() const {
    return cOcdExplosiveArrowHuman::DTI;
}

const MtDTI& cOcdElementCover::getDTI() const {
    return cOcdElementCover::DTI;
}

inline cOcdGoodStatusHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodStatusHuman::MyDTI cOcdGoodStatusHuman::DTI("cOcdGoodStatusHuman", &::cOcdGoodStatusBase::DTI, 488ul, 0u, 0u);

inline cOcdGoodPhysAtkHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodPhysAtkHuman::MyDTI cOcdGoodPhysAtkHuman::DTI("cOcdGoodPhysAtkHuman", &::cOcdGoodPhysAtk::DTI, 480ul, 0u, 0u);

inline cOcdGoodPhysDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodPhysDefHuman::MyDTI cOcdGoodPhysDefHuman::DTI("cOcdGoodPhysDefHuman", &::cOcdGoodPhysDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodMgcAtkHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodMgcAtkHuman::MyDTI cOcdGoodMgcAtkHuman::DTI("cOcdGoodMgcAtkHuman", &::cOcdGoodMgcAtk::DTI, 480ul, 0u, 0u);

inline cOcdGoodMgcDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodMgcDefHuman::MyDTI cOcdGoodMgcDefHuman::DTI("cOcdGoodMgcDefHuman", &::cOcdGoodMgcDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodPowerHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodPowerHuman::MyDTI cOcdGoodPowerHuman::DTI("cOcdGoodPowerHuman", &::cOcdGoodPower::DTI, 480ul, 0u, 0u);

inline cOcdGoodEnduranceHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodEnduranceHuman::MyDTI cOcdGoodEnduranceHuman::DTI("cOcdGoodEnduranceHuman", &::cOcdGoodEndurance::DTI, 480ul, 0u, 0u);

inline cOcdGoodGutsHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodGutsHuman::MyDTI cOcdGoodGutsHuman::DTI("cOcdGoodGutsHuman", &::cOcdGoodGuts::DTI, 480ul, 0u, 0u);

inline cOcdGoodFireDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodFireDefHuman::MyDTI cOcdGoodFireDefHuman::DTI("cOcdGoodFireDefHuman", &::cOcdGoodFireDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodIceDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodIceDefHuman::MyDTI cOcdGoodIceDefHuman::DTI("cOcdGoodIceDefHuman", &::cOcdGoodIceDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodElectricDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodElectricDefHuman::MyDTI cOcdGoodElectricDefHuman::DTI("cOcdGoodElectricDefHuman", &::cOcdGoodElectricDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodHolyDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodHolyDefHuman::MyDTI cOcdGoodHolyDefHuman::DTI("cOcdGoodHolyDefHuman", &::cOcdGoodHolyDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodDarkDefHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodDarkDefHuman::MyDTI cOcdGoodDarkDefHuman::DTI("cOcdGoodDarkDefHuman", &::cOcdGoodDarkDef::DTI, 480ul, 0u, 0u);

inline cOcdGoodHitPointHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodHitPointHuman::MyDTI cOcdGoodHitPointHuman::DTI("cOcdGoodHitPointHuman", &::cOcdGoodHitPoint::DTI, 480ul, 0u, 0u);

inline cOcdGoodStaminaHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodStaminaHuman::MyDTI cOcdGoodStaminaHuman::DTI("cOcdGoodStaminaHuman", &::cOcdGoodStamina::DTI, 480ul, 0u, 0u);

inline cOcdGoodExpLuckHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodExpLuckHuman::MyDTI cOcdGoodExpLuckHuman::DTI("cOcdGoodExpLuckHuman", &::cOcdGoodExpLuck::DTI, 480ul, 0u, 0u);

inline cOcdGoodMoneyLuckHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdGoodMoneyLuckHuman::MyDTI cOcdGoodMoneyLuckHuman::DTI("cOcdGoodMoneyLuckHuman", &::cOcdGoodMoneyLuck::DTI, 480ul, 0u, 0u);

inline cOcdLanthanumHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdLanthanumHuman::MyDTI cOcdLanthanumHuman::DTI("cOcdLanthanumHuman", &::cOcdGoodStatusBase::DTI, 488ul, 0u, 0u);

inline cOcdExplosiveArrowHuman::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdExplosiveArrowHuman::MyDTI cOcdExplosiveArrowHuman::DTI("cOcdExplosiveArrowHuman", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdElementCover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdElementCover::MyDTI cOcdElementCover::DTI("cOcdElementCover", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdHumanGoldStoneBuff::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHumanGoldStoneBuff::MyDTI cOcdHumanGoldStoneBuff::DTI("cOcdHumanGoldStoneBuff", &::cOcdBase::DTI, 488ul, 0u, 0u);

inline cOcdHumanAttackFeild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHumanAttackFeild::MyDTI cOcdHumanAttackFeild::DTI("cOcdHumanAttackFeild", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdHumanDefenceFeild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHumanDefenceFeild::MyDTI cOcdHumanDefenceFeild::DTI("cOcdHumanDefenceFeild", &::cOcdGoodStatusBase::DTI, 480ul, 0u, 0u);

inline cOcdHumanIronFeild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHumanIronFeild::MyDTI cOcdHumanIronFeild::DTI("cOcdHumanIronFeild", &::cOcdBase::DTI, 480ul, 0u, 0u);

inline cOcdHumanSolaceFeild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHumanSolaceFeild::MyDTI cOcdHumanSolaceFeild::DTI("cOcdHumanSolaceFeild", &::cOcdGoodStatusHuman::DTI, 488ul, 0u, 0u);

inline cOcdHumanErosionEndurance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdHumanErosionEndurance::MyDTI cOcdHumanErosionEndurance::DTI("cOcdHumanErosionEndurance", &::cOcdGoodStatusHuman::DTI, 488ul, 0u, 0u);

