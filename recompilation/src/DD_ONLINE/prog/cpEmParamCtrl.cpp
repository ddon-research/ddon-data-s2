// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEmParamCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkInfo.h"
#include "cCharParamEnemy.h"
#include "cContextInterface.h"
#include "cDelegate.h"
#include "cOcdBase.h"
#include "cOcdParamRes.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEmLvUpCtrl.h"
#include "cpHpDamageCtrl.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCalcDamage.h"
#include "rCharParamEnemy.h"
#include "rEmLvUpParam.h"
#include "rNamedParam.h"
#include "rRegionStatusParam.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEmParamCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEmParamCtrl::MyDTI cpEmParamCtrl::DTI("cpEmParamCtrl", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpEmParamCtrl::MyDTI::newInstance() const {
    return new (16u) cpEmParamCtrl;
}

void* cpEmParamCtrl::operator new(size_t sz, u32 align) {
    return cpEmParamCtrl::getAllocator()->memAlloc(sz, align, cpEmParamCtrl::DTI.getID());
}

cpEmParamCtrl::cpEmParamCtrl() {
    mpEnemy = nullptr;
}

cpEmParamCtrl::~cpEmParamCtrl() {
}

void cpEmParamCtrl::setup() {
    this->cpComponent::setup();
    if (mpOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpEmParamCtrl::update, "");
        }
    }
}

void cpEmParamCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpEnemy = static_cast<uEnemy*>(pOwner);
}

void cpEmParamCtrl::update() {
    if (mpEnemy == nullptr) {
        return;
    }
    rCharParamEnemy* pEmParam = mpEnemy->getCharaParamEnemy();
    if (pEmParam == nullptr) {
        return;
    }
    if (mpEnemy->mGuardComponent.mpHpDamageCtrl == nullptr) {
        return;
    }
    const cCharParamEnemy* pCharParamEnemy = pEmParam->getCharParamEnemy();
    if (pCharParamEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isStatusRage()) {
        if (mpEnemy->isReturnTerritoryFlag()) {
            mpEnemy->mGuardComponent.mpHpDamageCtrl->mShakeInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_RAGE, 0.0f);
        } else {
            mpEnemy->mGuardComponent.mpHpDamageCtrl->mShakeInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_RAGE, pCharParamEnemy->mShakeCureRateRage);
        }
    } else {
        mpEnemy->getHpDamageCtrlPtr()->mShakeInfo.setCureSpeedRate(nRegionStatus::ENDURANCE_CURE_RATE_RAGE, 1.0f);
    }
    mpEnemy->mGuardComponent.mpHpDamageCtrl->mShakeInfo.reCalcCureSpeedRate();
}

void cpEmParamCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isEnable()) {
        return;
    }
    mpEnemy = nullptr;
}

__attribute__((weak)) void cpEmParamCtrl::calcSetStatus(cpEmParamCtrl::PARAM_TYPE type, nEnemy::PARAM_RESET_TYPE resetType) {
    DDON_STUB("cpEmParamCtrl::calcSetStatus")
    /* stub */
}

__attribute__((weak)) void cpEmParamCtrl::callCalcFunc(cpEmParamCtrl::PARAM_TYPE type, cpEmParamCtrl::stTempInfoSet tempInfo, nEnemy::PARAM_RESET_TYPE resetType) {
    DDON_STUB("cpEmParamCtrl::callCalcFunc")
    /* stub */
}

void cpEmParamCtrl::calcOcdEnduranceMax(u32 OcdUID, nEnemy::PARAM_RESET_TYPE resetType) {
    // workaround
    alignas(stTempInfoSet) unsigned char t1[sizeof(stTempInfoSet)] = {};
    stTempInfoSet& tempInfo = *reinterpret_cast<stTempInfoSet*>(t1);
    
    if (mpEnemy == nullptr || mpEnemy->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    auto* t2 = mpEnemy->getCharaParamEnemy();
    if (t2 == nullptr) {
        return;
    }
    auto* t3 = t2->getCharParamEnemy();
    if (t3 == nullptr) {
        return;
    }
    auto* t4 = mpEnemy->getOcdCtrlPtr();
    if (t4 == nullptr || mpEnemy->mpEmLvUpCtrl == nullptr) {
        return;
    }
    auto* t5 = mpEnemy->mpEmLvUpCtrl->getLvUpParam();
    if (t5 == nullptr) {
        return;
    }
    
    tempInfo.mpEnemyParam = t3;
    tempInfo.mpOcdCtrl = t4;
    tempInfo.mpLvUpParam = t5;
    bool isReset = resetType != nEnemy::PARAM_RESET_TYPE_OCD;
    calcOcdEnduranceMax(OcdUID, tempInfo, isReset);
}

void cpEmParamCtrl::calcOcdEnduranceMax(u32 OcdUID, cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    const cOcdStatusParamRes* pStatusResData = info.mpOcdCtrl->getOcdStatusParamResData(OcdUID);
    cOcdStatusParam* pStatusParam = info.mpOcdCtrl->getStatusParam(OcdUID);
    cOcdImmuneParam* pImmuneParam = info.mpOcdCtrl->getImmuneParam(OcdUID);
    if (pImmuneParam && pStatusParam && pStatusResData) {
        f32 enduranceMax = pStatusResData->getEndurance() * info.mpLvUpParam->mOcd_Cor;
        f32 namedAdj = 1.0f;
        const cNamedParam* pNamedParam = mpEnemy->getNamedParam();
        if (pNamedParam) {
            namedAdj = static_cast<f32>(pNamedParam->getOcdEndurance()) / 100.0f;
        }
        enduranceMax *= namedAdj;
        u32 immuneNum = pImmuneParam->getImmuneLv();
        f32 rate = 1.0f;
        for (u32 i = 0; i < immuneNum; ++i) {
            rate *= pImmuneParam->getImmuneRate();
        }
        enduranceMax *= rate;
        pStatusParam->setEnduranceMax(enduranceMax);
        if (reset) {
            pStatusParam->setEndurance(enduranceMax);
        }
        if (pStatusParam->getEndurance() > enduranceMax) {
            pStatusParam->setEndurance(enduranceMax);
        }
    }
}

void cpEmParamCtrl::calcHpMax(cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    cContextInterface& context = mpEnemy->getContextInterface();
    rParentRegionStatusParam* pParam = mpEnemy->getHpDamageCtrlPtr()->getResParentRegion();
    if (pParam != nullptr) {
        for (u32 i = 0; i < pParam->getDataNum(); i++) {
            const cParentRegionStatusParam* pData = pParam->getData(i);
            if (pData == nullptr) {
                continue;
            }
            u32 regionNo = pData->mNo;
            if (!mpEnemy->isUsedPRegion(regionNo)) {
                continue;
            }
            f64 HpMax = static_cast<f64>(pData->mHpMax) * info.mpLvUpParam->mHp_Cor[0];
            f32 namedAdj = 1.0f;
            const cNamedParam* pNamedParam = mpEnemy->getNamedParam();
            if (pNamedParam != nullptr) {
                if (regionNo == 0) {
                    namedAdj = pNamedParam->getHpRate() / 100.0f;
                } else {
                    namedAdj = pNamedParam->getHpSub() / 100.0f;
                }
            }
            HpMax *= namedAdj;
            const cDamageSpecialAdj* pSpAdj = sObjCollision::getInstance()->getDamageSpecialAdj(static_cast<nObjCollision::DAMAGE_SPECIAL_ADJ>(info.mpEnemyParam->mDamageSpecialAdjType));
            if (pSpAdj != nullptr) {
                HpMax *= pSpAdj->mDamageRate;
            }
            context.setHpMax(static_cast<HP_DATATYPE>(HpMax), regionNo);
            if (reset) {
                context.setHp(context.getHpMax(regionNo), regionNo);
            }
            if (context.getHp(regionNo) > HpMax) {
                context.setHp(static_cast<HP_DATATYPE>(HpMax), regionNo);
            }
        }
    }
    context.setHpMax_calc(true);
}

void cpEmParamCtrl::calcShpMax(cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    rParentRegionStatusParam* pParam = mpEnemy->getHpDamageCtrlPtr()->getResParentRegion();
    if (pParam == nullptr) {
        return;
    }
    for (u32 i = 0; i < pParam->getDataNum(); i++) {
        const cParentRegionStatusParam* pData = pParam->getData(i);
        if (pData == nullptr) {
            continue;
        }
        u32 regionNo = pData->mNo;
        if (!mpEnemy->isUsedPRegion(regionNo)) {
            continue;
        }
        f32 shPMax = pData->mShPMax * info.mpLvUpParam->mShP_Cor[0];
        f32 adj = calcShrinkBlowAdj(TYPE_SHRINK, regionNo, info);
        shPMax *= adj;
        mpEnemy->getHpDamageCtrlPtr()->setShPMax(shPMax, regionNo);
        if (reset) {
            mpEnemy->getHpDamageCtrlPtr()->setShP(shPMax, regionNo);
        }
        if (mpEnemy->getHpDamageCtrlPtr()->getShP(regionNo) > shPMax) {
            mpEnemy->getHpDamageCtrlPtr()->setShP(shPMax, regionNo);
        }
    }
}

void cpEmParamCtrl::calcBlpMax(cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    rParentRegionStatusParam* pParam = mpEnemy->getHpDamageCtrlPtr()->getResParentRegion();
    if (pParam == nullptr) {
        return;
    }
    for (u32 i = 0; i < pParam->getDataNum(); i++) {
        const cParentRegionStatusParam* pData = pParam->getData(i);
        if (pData == nullptr) {
            continue;
        }
        u32 regionNo = pData->mNo;
        if (!mpEnemy->isUsedPRegion(regionNo)) {
            continue;
        }
        f32 blPMax = pData->mBlPMax * info.mpLvUpParam->mBlP_Cor[0];
        f32 adj = calcShrinkBlowAdj(TYPE_BLOW, regionNo, info);
        blPMax *= adj;
        mpEnemy->getHpDamageCtrlPtr()->setBlPMax(blPMax, regionNo);
        if (reset) {
            mpEnemy->getHpDamageCtrlPtr()->setBlP(blPMax, regionNo);
        }
        if (mpEnemy->getHpDamageCtrlPtr()->getBlP(regionNo) > blPMax) {
            mpEnemy->getHpDamageCtrlPtr()->setBlP(blPMax, regionNo);
        }
    }
}

void cpEmParamCtrl::calcDownMax(cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    rParentRegionStatusParam* pParamRes = mpEnemy->getHpDamageCtrlPtr()->getResParentRegion();
    if (pParamRes == nullptr) {
        return;
    }
    
    const cParentRegionStatusParam* pData = nullptr;
    for (u32 i = 0; i < pParamRes->getDataNum(); i++) {
        const cParentRegionStatusParam* pTempData = pParamRes->getData(i);
        if (pTempData == nullptr) {
            continue;
        }
        u32 regionNo = pTempData->mNo;
        if (!mpEnemy->isUsedPRegion(regionNo)) {
            continue;
        }
        if (pTempData->mNo == 0) {
            pData = pParamRes->getData(i);
            break;
        }
    }
    if (pData == nullptr) {
        return;
    }
    
    cBlowShrinkInfo* pInfo = &mpEnemy->getHpDamageCtrlPtr()->mDownInfo;
    f32 down = pData->mDownPMax * info.mpLvUpParam->mDownP_Cor;
    pInfo->mEnduranceBaseMax = pData->mDownPMax;
    
    f32 namedAdj = 1.0f;
    const cNamedParam* pNamedParam = mpEnemy->getNamedParam();
    if (pNamedParam != nullptr) {
        namedAdj = static_cast<f32>(pNamedParam->getDownEnduranceMain()) / 100.0f;
    }
    down *= namedAdj;
    pInfo->mEnduranceMax = down;
    
    if (!reset && mpEnemy->isSwitchShakeToDown()) {
        cContextInterface& context = mpEnemy->mContextInterface;
        pInfo->mEndurance = context.getShakeEndurance();
        if (pInfo->mEndurance < 0.0f) {
            pInfo->mEndurance = pInfo->mEnduranceMax;
        }
    } else {
        pInfo->mEndurance = down;
    }
    if (pInfo->mEndurance > pInfo->mEnduranceMax) {
        pInfo->mEndurance = pInfo->mEnduranceMax;
    }
}

void cpEmParamCtrl::calcShakeMax(cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    rParentRegionStatusParam* pParamRes = mpEnemy->getHpDamageCtrlPtr()->getResParentRegion();
    if (pParamRes == nullptr) {
        return;
    }
    const cParentRegionStatusParam* pData = nullptr;
    for (u32 i = 0; i < pParamRes->getDataNum(); i++) {
        const cParentRegionStatusParam* pTempData = pParamRes->getData(i);
        if (pTempData == nullptr) {
            continue;
        }
        u32 regionNo = pTempData->mNo;
        if (!mpEnemy->isUsedPRegion(regionNo)) {
            continue;
        }
        if (pTempData->mNo == 0) {
            pData = pParamRes->getData(i);
            break;
        }
    }
    if (pData == nullptr) {
        return;
    }
    cBlowShrinkInfo* pInfo = &mpEnemy->getHpDamageCtrlPtr()->mShakeInfo;
    f32 shake = pData->mShakePMax * info.mpLvUpParam->mShakeP_Cor;
    pInfo->mEnduranceBaseMax = pData->mShakePMax;
    f32 namedAdj = 1.0f;
    const cNamedParam* pNamedParam = mpEnemy->getNamedParam();
    if (pNamedParam != nullptr) {
        namedAdj = static_cast<f32>(pNamedParam->getShakeEnduranceMain()) / 100.0f;
    }
    shake *= namedAdj;
    pInfo->mEnduranceMax = shake;
    if (reset) {
        pInfo->mEndurance = shake;
    } else if (mpEnemy->isSwitchShakeToDown()) {
        pInfo->mEndurance = shake;
    } else {
        cContextInterface& context = mpEnemy->getContextInterface();
        pInfo->mEndurance = context.getShakeEndurance();
        if (pInfo->mEndurance < 0.0f) {
            pInfo->mEndurance = pInfo->mEnduranceMax;
        }
    }
    if (pInfo->mEndurance > pInfo->mEnduranceMax) {
        pInfo->mEndurance = pInfo->mEnduranceMax;
    }
}

void cpEmParamCtrl::calcRageShrinkMax(cpEmParamCtrl::stTempInfoSet& info, bool reset) {
    rParentRegionStatusParam* pParamRes = mpEnemy->getHpDamageCtrlPtr()->getResParentRegion();
    if (pParamRes == nullptr) {
        return;
    }
    const cParentRegionStatusParam* pData = nullptr;
    for (u32 i = 0; i < pParamRes->getDataNum(); i++) {
        const cParentRegionStatusParam* pTempData = pParamRes->getData(i);
        if (pTempData == nullptr) {
            continue;
        }
        u32 regionNo = pTempData->mNo;
        if (!mpEnemy->isUsedPRegion(regionNo)) {
            continue;
        }
        if (pTempData->mNo == 0) {
            pData = pParamRes->getData(i);
            break;
        }
    }
    if (pData == nullptr) {
        return;
    }
    cBlowShrinkInfo* pInfo = mpEnemy->getHpDamageCtrlPtr()->getRageShrinkInfo();
    f32 shake = pData->mRageShrinkMax * info.mpLvUpParam->mBlP_Cor[0];
    f32 adj = calcShrinkBlowAdj(TYPE_RAGE_SHRINK, 0, info);
    shake *= adj;
    pInfo->mEnduranceMax = shake;
    if (reset) {
        pInfo->mEndurance = shake;
    } else {
        cContextInterface& context = mpEnemy->getContextInterface();
        pInfo->mEndurance = context.getRageShrinkEndurance();
        if (pInfo->mEndurance < 0.0f) {
            pInfo->mEndurance = pInfo->mEnduranceMax;
        } else if (pInfo->mEndurance > pInfo->mEnduranceMax) {
            pInfo->mEndurance = pInfo->mEnduranceMax;
        }
    }
}

const MtDTI& cpEmParamCtrl::getDTI() const {
    return cpEmParamCtrl::DTI;
}

