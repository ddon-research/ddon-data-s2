// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include "cpOcdCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEffectCycleCtrl.h"
#include "cHitInfoAfter.h"
#include "cOcdBadStatus.h"
#include "cOcdBase.h"
#include "cOcdCache.h"
#include "cOcdCustomReqInfo.h"
#include "cOcdDamageInfo.h"
#include "cOcdInfo.h"
#include "cOcdMsgCtrl2.h"
#include "cOcdParamRes.h"
#include "cOcdPriority.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cUnitDieInfo.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpHpDamageCtrl.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nAction.h"
#include "../../generated/shared/nDDOShader.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "nObjCondition.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rOcdElectricParam.h"
#include "rOcdIrAdj.h"
#include "rOcdParam.h"
#include "rOutlineParamList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uShlCondition.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpOcdCtrl::getDTI() const {
    return cpOcdCtrl::DTI;
}

void* cpOcdCtrl::operator new(size_t sz, u32 align) {
    return cpOcdCtrl::getAllocator()->memAlloc(sz, align, cpOcdCtrl::DTI.getID());
}

cpOcdCtrl::cpOcdCtrl() : mpModel(nullptr), mpOcdElectricParam(nullptr) {
    for (u32 i = 0; i < 7; ++i) {
        mOcdList[i].erase();
        mOcdList[i].setAutoDelete(true);
    }
    mpOcdStatusCommonParamRes = nullptr;
    mpOcdStatusParamRes = nullptr;
    mpOcdImmuneParamRes = nullptr;
    mMainActionNo = static_cast<u32>(-1);
    mMainActPriority = static_cast<nAction::ACT_PRIO>(4);
    mReactionStartTiming = 1;
    mTimerStartTiming = 0;
    for (u32 i = 0; i < 7; ++i) {
        mOcdActiveBit[i] = 0;
        mOcdActiveBitOld[i] = 0;
    }
    mOcdSystemFlag = 0;
    resetOcdShaderInfo();
    mIsInvalid = false;
    mIsCallKill = false;
    mIsMoveFreeze = false;
    mIsMoveFreezeOld = false;
    mIsOCDapplyContinue = false;
}

cpOcdCtrl::~cpOcdCtrl() {
    if (mpOcdStatusCommonParamRes != nullptr) {
        mpOcdStatusCommonParamRes->release();
        mpOcdStatusCommonParamRes = nullptr;
    }
    if (mpOcdStatusParamRes != nullptr) {
        mpOcdStatusParamRes->release();
        mpOcdStatusParamRes = nullptr;
    }
    if (mpOcdImmuneParamRes != nullptr) {
        mpOcdImmuneParamRes->release();
        mpOcdImmuneParamRes = nullptr;
    }
    if (mpOcdElectricParam == nullptr) {
        return;
    }
    mpOcdElectricParam->release();
    mpOcdElectricParam = nullptr;
}

void cpOcdCtrl::setup() {
    this->cpComponent::setup();
    if (mIsInvalid) {
        return;
    }
    if (mpOwner != nullptr) {
        if (mpOwner->isKindOf(uDDOModel::DTI)) {
            uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
            if (pModel != nullptr) {
                pModel->before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpOcdCtrl::before, "");
                pModel->update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpOcdCtrl::update, "");
            }
        }
    }
    setupOcdCycleEffect();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getHpDamageCtrlPtr() == nullptr) {
        return;
    }
    mpModel->getHpDamageCtrlPtr()->callbackDie.cDelegateCore<void, void (MtObject::*)(cUnitDieInfo &)>::add(static_cast<MtObject*>(this), &::cpOcdCtrl::callbackDie, "");
}

__attribute__((weak)) void cpOcdCtrl::before() {
    DDON_STUB("cpOcdCtrl::before")
    /* stub */
}

void cpOcdCtrl::update() {
    if (mIsInvalid) {
        return;
    }
    checkBadOcdEndEffect();
    checkMoveFreeze();
}

void cpOcdCtrl::updatePtr() {
    if (mIsInvalid) {
        return;
    }
    cpComponent::updatePtr();
    if (mpModel != nullptr && !mpModel->isEnable()) {
        mpModel = nullptr;
    }
    for (u32 bank = 0; bank < 7; bank++) {
        for (u32 index = 0; index < mOcdList[bank].length(); index++) {
            cOcdInfo* t0 = mOcdList[bank][index];
            if (t0 != nullptr && t0->mpObjCondition != nullptr) {
                t0->mpObjCondition->updatePtr();
            }
        }
    }
    mEffectCycleCtrl.updatePtr();
    mOcdMsgCtrl2.updatePtr();
}

void cpOcdCtrl::updateEfcHandle() {
    if (mIsInvalid) {
        return;
    }
    nDDOUtility::updateUnitPtr(&mpModel);
    for (u32 bank = 0; bank < 7; bank++) {
        for (u32 index = 0; index < mOcdList[bank].length(); index++) {
            cOcdInfo* t0 = mOcdList[bank][index];
            if (t0 != nullptr && t0->mpObjCondition != nullptr) {
                t0->mpObjCondition->updateEfcHandle();
            }
        }
    }
    mEffectCycleCtrl.updateEfcHandle();
}

void cpOcdCtrl::kill() {
    mIsCallKill = true;
    if (mIsInvalid) {
        return;
    }
    checkOcdRequest(false);
    mEffectCycleCtrl.kill();
    mOcdMsgCtrl2.updateMsgData();
    for (u32 bank = 0; bank < 7; ++bank) {
        for (u32 index = 0; index < mOcdList[bank].length(); ++index) {
            if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
                continue;
            }
            if (mOcdList[bank][index]->isActive()) {
                callFinal(mOcdList[bank][index]);
            }
        }
    }
}

void cpOcdCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
    mOcdMsgCtrl2.setOwner(this, static_cast<uDDOModel*>(pOwner));
}

void cpOcdCtrl::callbackDie(cUnitDieInfo& dieInfo) {
}

void cpOcdCtrl::callbackDamageAfter_make(cHitInfoAfter* pHitInfo) {
    if (isInvalid()) {
        return;
    }
    if (pHitInfo == nullptr) {
        return;
    }
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker == nullptr) {
        return;
    }
    uDDOModel* t0 = pHitInfo->mCommonInfo.mpDfdModel;
    if (t0 == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mIsAttackerShl) {
        pAttacker->makeOcdAttackInfoShl(pHitInfo);
    } else {
        pAttacker->makeOcdAttackInfo(pHitInfo);
    }
    t0->makeOcdDefenceInfo(pHitInfo);
}

void cpOcdCtrl::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (isInvalid()) {
        return;
    }
    if (pHitInfo == nullptr) {
        return;
    }
    if (!pHitInfo->isCalcOcd()) {
        return;
    }
    calcOcdDamage(pHitInfo);
}

void cpOcdCtrl::callbackDamageAfter_apply(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (!isInvalid()) {
        if (pHitInfo != nullptr) {
            if (pHitInfo->isCalcOcd()) {
                if (!pHitInfo->checkAttackParamFlag(0x40000000ul)) {
                    if (mOcdList[1].mLength != 0) {
                        for (unsigned int i0_3 = 0;;) {
                            if (mOcdList[1].getBuffer()[static_cast<int>(i0_3)] != nullptr) {
                                if (static_cast<cOcdInfo*>(mOcdList[1].getBuffer()[static_cast<int>(i0_3)])->mpObjCondition != nullptr) {
                                    if (pHitInfo->mOcdDamageInfo.getOcdDataFromIndex(i0_3) != nullptr) {
                                        static_cast<cOcdInfo*>(mOcdList[1].getBuffer()[static_cast<int>(i0_3)])->mpObjCondition->callbackDamage(pHitInfo);
                                    }
                                }
                            }
                            if ((i0_3 + 1u) < mOcdList[1].mLength) {
                                i0_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
                const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
                if (pAttackParam != nullptr) {
                    if (pAttackParam->mAttackID == 60) {
                        reqOcdApply(16385u, nObjCondition::OCD_REASON_HIT, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
                        return;
                    } else {
                        if (pAttackParam->mAttackID == 14) {
                            if (!mIsInvalid) {
                                u32 v3_12 = pAttackParam->mGoodStatusFlag;
                                for (unsigned int i3_3 = 1; i3_3 != 28; i3_3 += 1u) {
                                    if (((v3_12 >> ((i3_3 - 1u) & 31u)) & 1u) != 0) {
                                        reqOcdCure(i3_3);
                                    }
                                }
                                u64 v6_11 = pAttackParam->mBadStatusFlag2;
                                for (unsigned int i6_3 = 0; i6_3 != 31; i6_3 = i6_3 + 1u) {
                                    if (((v6_11 >> (i6_3 & 63u)) & 1ul) != 0) {
                                        reqOcdCure(i6_3 + 4097u);
                                    }
                                }
                            }
                        } else {
                            if (pAttackParam->mAttackID == 13) {
                                if (!mIsInvalid) {
                                    u32 v9_12 = pAttackParam->mGoodStatusFlag;
                                    for (unsigned int i9_3 = 1; i9_3 != 28; i9_3 += 1u) {
                                        if (((v9_12 >> ((i9_3 - 1u) & 31u)) & 1u) != 0) {
                                            reqOcdApply(i9_3, nObjCondition::OCD_REASON_HIT, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
                                        }
                                    }
                                    u64 v12_11 = pAttackParam->mBadStatusFlag2;
                                    for (unsigned int i12_3 = 0; i12_3 != 31; i12_3 = i12_3 + 1u) {
                                        if (((v12_11 >> (i12_3 & 63u)) & 1ul) != 0) {
                                            reqOcdApply(i12_3 + 4097u, nObjCondition::OCD_REASON_HIT, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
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

void cpOcdCtrl::addOcdDamage(u32 OcdUID, f32 damage, nObjCondition::OCD_REASON reason, f32 cacheTime) {
    if (mIsInvalid) {
        return;
    }
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & ~0xf000u) - 1;
    if (bank >= 7) {
        return;
    }
    if (mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return;
    }
    if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
        return;
    }
    mOcdList[bank][index]->mpObjCondition->addOcdDamage(damage, reason, cacheTime, false, nObjCollision::INV_THROUGH_TYPE_NONE);
}

void cpOcdCtrl::callbackApplyDamageVisual(cHitInfoAfter* pHitInfo) {
    if (isInvalid()) {
        return;
    }
    if (pHitInfo == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    uDDOModel* t0 = pHitInfo->mCommonInfo.getAttckerPtr();
    if (t0 == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    if (!pHitInfo->mCommonInfo.mpDfdModel->isAbnormalConditionActive(4111u)) {
        return;
    }
    if (!t0->mIsCharacter) {
        return;
    }
    if (!cOcdHolyAbsorp::isHpAbsorpAble(t0)) {
        return;
    }
    t0->requestOutline(1u);
}

void cpOcdCtrl::callbackHitShlCondition_Catch(u32 OcdUID, const cShlConditionInfo* pInfo) {
    if (mIsInvalid) {
        return;
    }
    const u32 bank = (OcdUID >> 12) & 0xf;
    if (bank >= 7) {
        return;
    }
    if (mOcdList[bank].length() == 0) {
        return;
    }
    const u32 index = (OcdUID & 0xffff0fff) - 1;
    if (mOcdList[bank].length() <= index) {
        return;
    }
    cOcdInfo* t0 = mOcdList[bank][index];
    if (t0 != nullptr && t0->mpObjCondition != nullptr) {
        t0->mpObjCondition->callbackHitShlCondition_Catch(pInfo);
    }
}

void cpOcdCtrl::callbackAltitudeFall() {
    if (mIsInvalid) {
        return;
    }
    cOcdBase* pOcd = getObjCondition(4099);
    if (pOcd != nullptr) {
        pOcd->callbackAltitudeFall();
    }
    pOcd = getObjCondition(4100);
    if (pOcd != nullptr) {
        pOcd->callbackAltitudeFall();
    }
}

void cpOcdCtrl::callbackSetCaught() {
    if (mIsInvalid) {
        return;
    }
    if (mpModel->isEnemy() || mpModel->mIsHumanEnemy) {
        return;
    }
    cOcdBase* pOcd = getObjCondition(4099);
    if (pOcd != nullptr) {
        pOcd->callbackSetCaught();
    }
    pOcd = getObjCondition(4100);
    if (pOcd != nullptr) {
        pOcd->callbackSetCaught();
    }
}

void cpOcdCtrl::callbackChecked(cHitInfo* pHitInfo) {
}

__attribute__((weak)) void cpOcdCtrl::setOcdList(u32 bank, cOcdInfo* pList, u32 length) {
    DDON_STUB("cpOcdCtrl::setOcdList")
    /* stub */
}

void cpOcdCtrl::setStatusCommonParamRes(rOcdStatusParamRes* pRes) {
    if (isInvalid()) {
        return;
    }
    if (pRes == nullptr) {
        return;
    }
    if (pRes == mpOcdStatusCommonParamRes) {
        return;
    }
    if (mpOcdStatusCommonParamRes != nullptr) {
        mpOcdStatusCommonParamRes->release();
        mpOcdStatusCommonParamRes = nullptr;
    }
    mpOcdStatusCommonParamRes = pRes;
    pRes->addRef();
}

const cOcdStatusParamRes* cpOcdCtrl::getOcdStatusParamResData(u32 OcdUID) {
    if (mIsInvalid) {
        return nullptr;
    }
    const u32 bank = (OcdUID >> 12) & 0xf;
    if (bank >= 7) {
        return nullptr;
    }
    if (mOcdList[bank].length() == 0) {
        return nullptr;
    }
    const u32 index = (OcdUID & 0xffff0fff) - 1;
    if (mOcdList[bank].length() <= index) {
        return nullptr;
    }
    cOcdInfo* t0 = mOcdList[bank][index];
    if (t0 == nullptr) {
        return nullptr;
    }
    return t0->mpObjCondition != nullptr ? t0->mpObjCondition->getOcdStatusParamRes() : nullptr;
}

void cpOcdCtrl::setStatusParamRes(rOcdStatusParamRes* pRes) {
    if (isInvalid()) {
        return;
    }
    if (pRes == nullptr) {
        return;
    }
    if (pRes == mpOcdStatusParamRes) {
        return;
    }
    if (mpOcdStatusParamRes != nullptr) {
        mpOcdStatusParamRes->release();
        mpOcdStatusParamRes = nullptr;
    }
    mpOcdStatusParamRes = pRes;
    pRes->addRef();
    setupStatusParam();
}

void cpOcdCtrl::setImmuneParamRes(rOcdImmuneParamRes* pRes) {
    if (isInvalid()) {
        return;
    }
    if (pRes == nullptr) {
        return;
    }
    if (pRes == mpOcdImmuneParamRes) {
        return;
    }
    if (mpOcdImmuneParamRes != nullptr) {
        mpOcdImmuneParamRes->release();
        mpOcdImmuneParamRes = nullptr;
    }
    mpOcdImmuneParamRes = pRes;
    pRes->addRef();
    const u32 dataNum = pRes->getDataNum();
    for (u32 i = 0; i < dataNum; ++i) {
        cOcdImmuneParamRes* pData = pRes->getData(i);
        if (pData == nullptr) {
            continue;
        }
        u32 OcdUID = pData->getOcdUID();
        u32 bank = (OcdUID >> 12) & 0xF;
        u32 index = (OcdUID & 0xFFFF0FFF) - 1;
        if (bank >= 7) {
            return;
        }
        if (mOcdList[bank].length() == 0) {
            continue;
        }
        if (mOcdList[bank].length() <= index) {
            return;
        }
        if (mOcdList[bank][index] == nullptr) {
            continue;
        }
        if (mOcdList[bank][index]->mOcdUID != OcdUID) {
            continue;
        }
        mOcdList[bank][index]->setImuuneParamRes(*pData);
    }
}

MtTypedArray<cOcdInfo>& cpOcdCtrl::getOcdList(u32 bank) {
    if (bank > 6u) {
        return mOcdList[0];
    } else {
        return mOcdList[bank];
    }
}

cOcdBase* cpOcdCtrl::getObjCondition(u32 OcdUID) {
    if (mIsInvalid) {
        return nullptr;
    }
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & ~0xf000u) - 1;
    if (bank >= 7) {
        return nullptr;
    }
    if (mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return nullptr;
    }
    if (mOcdList[bank][index] == nullptr) {
        return nullptr;
    }
    return mOcdList[bank][index]->mpObjCondition;
}

__attribute__((weak)) u32 cpOcdCtrl::getMainReaction() {
    DDON_STUB("cpOcdCtrl::getMainReaction")
    return {};
}

__attribute__((weak)) u32 cpOcdCtrl::getFallReaction() {
    DDON_STUB("cpOcdCtrl::getFallReaction")
    return {};
}

void cpOcdCtrl::setupStatusParam() {
    rOcdStatusParamRes* pCommonRes = mpOcdStatusCommonParamRes;
    rOcdStatusParamRes* pSpecialRes = mpOcdStatusParamRes;
    if (pSpecialRes == nullptr || pCommonRes == nullptr) {
        return;
    }
    const cOcdStatusParamRes* pCommonDataArray[5][32];
    for (u32 i = 0; i < 5; i++) {
        for (u32 j = 0; j < 32; j++) {
            pCommonDataArray[i][j] = nullptr;
        }
    }
    for (u32 i = 0; i < pCommonRes->getDataNum(); i++) {
        const cOcdStatusParamRes* pCommonData = pCommonRes->getData(i);
        if (pCommonData != nullptr) {
            u32 OcdUID = pCommonData->getOcdUID();
            u32 bank = (OcdUID >> 12) & 0xf;
            u32 index = (OcdUID & 0xffff0fff) - 1;
            pCommonDataArray[bank][index] = pCommonData;
        }
    }
    u32 dataNum = pSpecialRes->getDataNum();
    for (u32 i = 0; i < dataNum; i++) {
        cOcdStatusParamRes finalParam;
        const cOcdStatusParamRes* pSpecialData = pSpecialRes->getData(i);
        if (pSpecialData == nullptr) {
            continue;
        }
        u32 OcdUID = pSpecialData->getOcdUID();
        u32 bank = (OcdUID >> 12) & 0xf;
        u32 index = (OcdUID & 0xffff0fff) - 1;
        if (isInvalidBankIndex(bank, index)) {
            continue;
        }
        if (mOcdList[bank][index]->mOcdUID != OcdUID) {
            continue;
        }
        bool isUseCommonData = false;
        const cOcdStatusParamRes* pCommonData = pCommonDataArray[bank][index];
        if (pCommonData != nullptr) {
            if (pCommonData->mOcdUID == OcdUID) {
                isUseCommonData = true;
            }
        }
        if (isUseCommonData) {
            finalParam.copyParam(*pCommonData);
            finalParam.copyEffectiveParam(*pSpecialData);
        } else {
            finalParam.copyParam(*pSpecialData);
        }
        mOcdList[bank][index]->setStatusParamRes(finalParam);
    }
}

void cpOcdCtrl::calcOcdDamage(cHitInfoAfter* pHitInfo) {
    if (mIsInvalid) {
        return;
    }
    if (!pHitInfo->mCommonInfo.mpAttackParam || !pHitInfo->mCommonInfo.mpChildRegion) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    const cChildRegionStatus* pRegionC = pHitInfo->mCommonInfo.mpChildRegion;
    f32 actRate = pAttackParam->mWeaponBadStatusRate;
    f32 regionAdj = pRegionC->mOcdAdj;
    f32 lvAdj = pHitInfo->mCommonInfo.getLvAdj(nObjCollision::LV_ADJ_OCD);
    f32 irAdj = calcOcdIrAdj(pHitInfo);
    auto calcOcdFinalAdj = [this]() {
        f32 adjRate = 1.0f;
        if (!sQuestManagerExt::getInstance()->isEndContentsPlayNow() && !sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
            if (mpModel->isHuman()) {
                cContextPlayerInfo* pInfo = static_cast<uHuman*>(mpModel)->getContextPlayerInfo();
                if (pInfo) {
                    if (pInfo->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_DEBUFF_DAMAGE_CUT_OFF)) {
                        f32 rate = pInfo->getChargeEffectParam0(nGpCourse::GP_COURSE_EFFECT_DEBUFF_DAMAGE_CUT_OFF) / 100.0f;
                        adjRate = rate;
                    }
                }
            }
        }
        return adjRate;
    };
    f32 finalAdj = calcOcdFinalAdj();
    bool isPhysExist = pAttackParam->mPhysAttackRate > 1.1920929e-07f;
    for (u32 i = 0; i < nObjCondition::OCD_BAD_TYPE_NUM; ++i) {
        cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromIndex(i);
        if (!pData) {
            continue;
        }
        f32 attackBase = 0.0f;
        f32 attackEnch = 0.0f;
        f32 attack = 0.0f;
        attackBase = pData->mWepAttack * irAdj;
        attackBase += pData->mSkillAttack;
        attackBase *= actRate;
        attackEnch = pData->mEnchantAttack * actRate;
        attack = attackBase + attackEnch;
        if (pData->getOcdUID() == nObjCondition::OCD_BAD_FAINT && !isPhysExist) {
            attack = pData->mSkillAttack * actRate;
        }
        f32 ocdAttackAdj = 0.0f;
        for (u32 i = 0; i < nObjCollision::OCD_ATTACK_ADJ_TYPE_NUM; ++i) {
            f32 adj = pData->getOcdAttackAdj(static_cast<nObjCollision::OCD_ATTACK_ADJ_TYPE>(i));
            f32 max = sObjCollision::getInstance()->getOcdAtkAdjMax(static_cast<nObjCollision::OCD_ATTACK_ADJ_TYPE>(i));
            f32 min = sObjCollision::getInstance()->getOcdAtkAdjMin(static_cast<nObjCollision::OCD_ATTACK_ADJ_TYPE>(i));
            if (adj > max) {
                adj = max;
            }
            if (adj < min) {
                adj = min;
            }
            ocdAttackAdj += adj;
        }
        f32 atkMax = sObjCollision::getInstance()->getOcdAtkAdjMax(nObjCollision::OCD_ATTACK_ADJ_SUM);
        f32 atkMin = sObjCollision::getInstance()->getOcdAtkAdjMin(nObjCollision::OCD_ATTACK_ADJ_SUM);
        if (ocdAttackAdj > atkMax) {
            ocdAttackAdj = atkMax;
        }
        if (ocdAttackAdj < atkMin) {
            ocdAttackAdj = atkMin;
        }
        ocdAttackAdj += 1.0f;
        if (ocdAttackAdj < 1.1920929e-07f) {
            ocdAttackAdj = 0.0f;
        }
        f32 ocdDefenceAdj = 0.0f;
        for (u32 i = 0; i < nObjCollision::OCD_DEFENCE_ADJ_TYPE_NUM; ++i) {
            f32 adj = pData->getOcdDefenceAdj(static_cast<nObjCollision::OCD_DEFENCE_ADJ_TYPE>(i));
            f32 max = sObjCollision::getInstance()->getOcdDefAdjMax(static_cast<nObjCollision::OCD_DEFENCE_ADJ_TYPE>(i));
            f32 min = sObjCollision::getInstance()->getOcdDefAdjMin(static_cast<nObjCollision::OCD_DEFENCE_ADJ_TYPE>(i));
            if (adj > max) {
                adj = max;
            }
            if (adj < min) {
                adj = min;
            }
            ocdDefenceAdj += adj;
        }
        f32 defMax = sObjCollision::getInstance()->getOcdDefAdjMax(nObjCollision::OCD_DEFENCE_ADJ_SUM);
        f32 defMin = sObjCollision::getInstance()->getOcdDefAdjMin(nObjCollision::OCD_DEFENCE_ADJ_SUM);
        if (ocdDefenceAdj > defMax) {
            ocdDefenceAdj = defMax;
        }
        if (ocdDefenceAdj < defMin) {
            ocdDefenceAdj = defMin;
        }
        ocdDefenceAdj += 1.0f;
        if (ocdDefenceAdj < 1.1920929e-07f) {
            ocdDefenceAdj = 0.0f;
        }
        f32 damage = attack * regionAdj * lvAdj * ocdAttackAdj * ocdDefenceAdj;
        damage *= finalAdj;
        pData->mDamage = damage;
    }
    for (u32 i = nDDOGame::ELEMENT_TYPE_NONE; i < nDDOGame::ELEMENT_TYPE_NUM; ++i) {
        if (pHitInfo->mOcdDamageInfo.mElementResultType != i) {
            cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataEnchantTarget(static_cast<nDDOGame::ELEMENT_TYPE>(i));
            if (pData) {
                pData->mDamage = 0.0f;
            }
        }
    }
    pHitInfo->mOcdDamageInfo.setOcdIrAdj(irAdj);
}

f32 cpOcdCtrl::calcOcdIrAdj(cHitInfoAfter* pHitInfo) const {
    if (pHitInfo != nullptr) {
        uDDOModel* pAtkModel = pHitInfo->mCommonInfo.getAttckerPtr();
        if (pAtkModel != nullptr) {
            uDDOModel* pDfdModel = pHitInfo->mCommonInfo.mpDfdModel;
            if (pDfdModel != nullptr) {
                if ((pDfdModel->mUnitId & 1026u) != 0) {
                    sObjCondition* t0 = sObjCondition::getInstance();
                    const cOcdIrAdj* pIrData = t0->getOcdIrAdjData(pDfdModel->getLv());
                    const cOcdIrAdjPL* pIrPLData = sObjCondition::getInstance()->getOcdIrAdjPLData(pHitInfo->mOcdDamageInfo.mWepItemRank);
                    if (pIrData != nullptr) {
                        if (pIrPLData != nullptr) {
                            f32 itemRank = pIrPLData->getOcdRank();
                            if ((pIrData->getOcdRank() + -2.0f) >= itemRank) {
                                return powf(0.5f, 0.5f * ((pIrData->getOcdRank() + -2.0f) - itemRank));
                            } else {
                                return 1.0f;
                            }
                        } else {
                            return 1.0f;
                        }
                    } else {
                        return 1.0f;
                    }
                } else {
                    return 1.0f;
                }
            } else {
                return 1.0f;
            }
        } else {
            return 1.0f;
        }
    } else {
        return 1.0f;
    }
}

void cpOcdCtrl::checkAnnihilation(cOcdInfo* pOcdInfo) {
    if (!mIsInvalid) {
        if (static_cast<unsigned int>(pOcdInfo->getOcdReqResult() - 1) <= 1) {
            u32 OcdUID = pOcdInfo->mOcdUID;
            unsigned int i0_0 = 0;
            unsigned int i1_10;
            for (;;) {
                if (mOcdList[i0_0].mLength != 0) {
                    i1_10 = 0;
                    for (;;) {
                        cOcdInfo* pTargetOcdInfo = static_cast<cOcdInfo*>(mOcdList[i0_0].getBuffer()[static_cast<int>(i1_10)]);
                        if (pTargetOcdInfo != nullptr) {
                            if (pTargetOcdInfo->mpObjCondition != nullptr) {
                                if (pTargetOcdInfo->mOcdUID != OcdUID) {
                                    if (sObjCondition::getInstance()->checkAnnihilation(OcdUID, pTargetOcdInfo->mOcdUID)) {
                                        pTargetOcdInfo->turnOffChengeRequest();
                                        pTargetOcdInfo->turnOffReqResult();
                                        if (pTargetOcdInfo->getOcdMode() == nObjCondition::OCD_MODE_ACTIVE) {
                                            if (pTargetOcdInfo->mpObjCondition->isEnableEndAction()) {
                                                pTargetOcdInfo->setOcdReqResult(nObjCondition::OCD_RESULT_END_AND_ACTION);
                                            } else {
                                                pTargetOcdInfo->setOcdReqResult(nObjCondition::OCD_RESULT_END);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if ((i1_10 + 1u) < mOcdList[i0_0].mLength) {
                            i1_10 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if ((i0_0 + 1u) != 7) {
                    i0_0 = i0_0 + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpOcdCtrl::checkTimerEndNextOcd(cOcdInfo* pOcdInfo) {
    struct stNextOcd {
        u32 mNowOcdId;
        u32 mNextOcdId;
    };
    static const stNextOcd nextOcdInfo[3] = {
        {4123, 4124},
        {4124, 4125},
        {4125, 4126},
    };
    if (mIsInvalid) {
        return;
    }
    const nObjCondition::OCD_MODE_REQ_RESULT result = pOcdInfo->getOcdReqResult();
    if (result != nObjCondition::OCD_RESULT_TIME_END && result != nObjCondition::OCD_RESULT_TIME_END_AND_ACTION) {
        return;
    }
    const u32 length = 3;
    u32 index = length;
    for (u32 i = 0; i < length; ++i) {
        if (pOcdInfo->mOcdUID == nextOcdInfo[i].mNowOcdId) {
            index = i;
            break;
        }
    }
    if (index >= length) {
        return;
    }
    const u32 nextOcdUID = nextOcdInfo[index].mNextOcdId;
    for (u32 bank = 0; bank < 7; ++bank) {
        for (u32 index = 0; index < mOcdList[bank].length(); ++index) {
            if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
                continue;
            }
            cOcdInfo* pTargetOcdInfo = mOcdList[bank][index];
            if (pTargetOcdInfo->mOcdUID == nextOcdUID) {
                pTargetOcdInfo->setOcdReqResult(nObjCondition::OCD_RESULT_INIT_AND_ACTION);
            }
        }
    }
}

void cpOcdCtrl::checkReqestOcdMode(cOcdInfo* pOcdInfo) {
    if (pOcdInfo == nullptr) {
        return;
    }
    if (pOcdInfo->mpObjCondition == nullptr) {
        return;
    }
    switch (static_cast<unsigned int>(pOcdInfo->getOcdModeReq() - 1)) {
        case 0:
        {
            pOcdInfo->setOcdReqResult(checkOcdInit(pOcdInfo));
            break;
        }
        case 1:
        {
            if (pOcdInfo->mpObjCondition->isEnableFinal()) {
                pOcdInfo->setOcdReqResult(static_cast<nObjCondition::OCD_MODE_REQ_RESULT>(static_cast<unsigned long>(pOcdInfo->mpObjCondition->isEnableEndAction()) | 4));
            } else {
                pOcdInfo->setOcdReqResult(nObjCondition::OCD_RESULT_NONE);
            }
            break;
        }
        case 2:
        {
            pOcdInfo->setOcdReqResult(!pOcdInfo->mpObjCondition->isEnableMultiInit() ? nObjCondition::OCD_RESULT_NONE : nObjCondition::OCD_RESULT_MULTI);
            break;
        }
        case 3:
        {
            if (pOcdInfo->mpObjCondition->isEnableFinal()) {
                pOcdInfo->setOcdReqResult(static_cast<nObjCondition::OCD_MODE_REQ_RESULT>(pOcdInfo->mpObjCondition->isEnableEndAction() + 7));
            } else {
                pOcdInfo->setOcdReqResult(nObjCondition::OCD_RESULT_NONE);
            }
            break;
        }
        default:
        {
            pOcdInfo->setOcdReqResult(nObjCondition::OCD_RESULT_NONE);
            break;
        }
    }
}

__attribute__((weak)) nObjCondition::OCD_MODE_REQ_RESULT cpOcdCtrl::checkOcdInit(const cOcdInfo* pOcdInfo) {
    DDON_STUB("cpOcdCtrl::checkOcdInit")
    return {};
}

void cpOcdCtrl::applyReqResult(cOcdInfo* pOcdInfo, bool isCallFunction) {
    if (isInvalid() || pOcdInfo == nullptr) {
        return;
    }
    if (pOcdInfo->mpObjCondition == nullptr) {
        return;
    }
    nObjCondition::OCD_MODE_REQ_RESULT resultMode = pOcdInfo->getOcdReqResult();
    switch (resultMode) {
    case nObjCondition::OCD_RESULT_END:
    case nObjCondition::OCD_RESULT_TIME_END:
        if (isCallFunction) {
            callFinal(pOcdInfo);
        } else {
            pOcdInfo->changeMode(nObjCondition::OCD_MODE_NONE);
        }
        break;
    case nObjCondition::OCD_RESULT_END_AND_ACTION:
    case nObjCondition::OCD_RESULT_TIME_END_AND_ACTION:
        if (isCallFunction) {
            if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster()) {
                reqOcdActionEnd(pOcdInfo);
            }
            callFinal(pOcdInfo);
            if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster()) {
                mpModel->getActionRequestPtr()->reqDamageAction();
            }
        } else {
            pOcdInfo->changeMode(nObjCondition::OCD_MODE_NONE);
        }
        break;
    case nObjCondition::OCD_RESULT_INIT:
        if (isCallFunction) {
            callInit(pOcdInfo, true);
        } else {
            pOcdInfo->changeMode(nObjCondition::OCD_MODE_ACTIVE);
        }
        break;
    case nObjCondition::OCD_RESULT_INIT_AND_ACTION:
        if (isCallFunction) {
            if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster()) {
                reqOcdActionInit(pOcdInfo, true);
            }
            callInit(pOcdInfo, true);
            if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster()) {
                mpModel->getActionRequestPtr()->reqDamageAction();
            }
        } else {
            pOcdInfo->changeMode(nObjCondition::OCD_MODE_ACTIVE);
        }
        break;
    case nObjCondition::OCD_RESULT_MULTI:
        if (isCallFunction) {
            callMulti(pOcdInfo, true);
        }
        break;
    default:
        break;
    }
    pOcdInfo->turnOffReqResult();
    if (pOcdInfo->isCustomRequest()) {
        pOcdInfo->clearCustomReqInfo();
    }
    cOcdBase* pOcdBase = pOcdInfo->mpObjCondition;
    pOcdBase->clearOcdReqParam();
}

void cpOcdCtrl::checkOcdRequest(bool isCallFunction) {
    unsigned int i0_8 = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mOcdList[i0_8].mLength != 0) {
            v1_0 = mOcdList[i0_8].mLength;
            i1_7 = 0;
            for (;;) {
                if (mOcdList[i0_8].getBuffer()[static_cast<int>(i1_7)] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[i0_8].getBuffer()[static_cast<int>(i1_7)]) + 8)) == 0) {
                        v2_0 = v1_0;
                    } else {
                        checkReqestOcdMode(static_cast<cOcdInfo*>(mOcdList[i0_8].getBuffer()[static_cast<int>(i1_7)]));
                        v2_0 = mOcdList[i0_8].mLength;
                    }
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if ((i0_8 + 1u) != 7) {
            i0_8 = i0_8 + 1u;
        } else {
            break;
        }
    }
    unsigned int i5_8 = 0;
    u32 v6_0;
    unsigned int i6_3;
    u32 v7_0;
    for (;;) {
        if (mOcdList[i5_8].mLength != 0) {
            v6_0 = mOcdList[i5_8].mLength;
            i6_3 = 0;
            for (;;) {
                if (mOcdList[i5_8].getBuffer()[static_cast<int>(i6_3)] == nullptr) {
                    v7_0 = v6_0;
                } else {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[i5_8].getBuffer()[static_cast<int>(i6_3)]) + 8)) == 0) {
                        v7_0 = v6_0;
                    } else {
                        checkAnnihilation(static_cast<cOcdInfo*>(mOcdList[i5_8].getBuffer()[static_cast<int>(i6_3)]));
                        v7_0 = mOcdList[i5_8].mLength;
                    }
                }
                if ((i6_3 + 1u) < v7_0) {
                    v6_0 = v7_0;
                    i6_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if ((i5_8 + 1u) != 7) {
            i5_8 = i5_8 + 1u;
        } else {
            break;
        }
    }
    unsigned int i15_10;
    if (mIsInvalid) {
        i15_10 = 0;
    } else {
        unsigned int i10_0 = 0;
        u32 v11_0;
        unsigned int i11_7;
        u32 v12_0;
        for (;;) {
            if (mOcdList[i10_0].mLength != 0) {
                v11_0 = mOcdList[i10_0].mLength;
                i11_7 = 0;
                for (;;) {
                    if (mOcdList[i10_0].getBuffer()[static_cast<int>(i11_7)] == nullptr) {
                        v12_0 = v11_0;
                    } else {
                        static_cast<cOcdInfo*>(mOcdList[i10_0].getBuffer()[static_cast<int>(i11_7)])->turnOffChengeRequest();
                        v12_0 = mOcdList[i10_0].mLength;
                    }
                    if ((i11_7 + 1u) < v12_0) {
                        v11_0 = v12_0;
                        i11_7 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((i10_0 + 1u) != 7) {
                i10_0 = i10_0 + 1u;
            } else {
                break;
            }
        }
        i15_10 = 0;
    }
    u32 v16_0;
    unsigned int i16_3;
    u32 v17_0;
    for (;;) {
        if (mOcdList[i15_10].mLength != 0) {
            v16_0 = mOcdList[i15_10].mLength;
            i16_3 = 0;
            for (;;) {
                if (mOcdList[i15_10].getBuffer()[static_cast<int>(i16_3)] == nullptr) {
                    v17_0 = v16_0;
                } else {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[i15_10].getBuffer()[static_cast<int>(i16_3)]) + 8)) == 0) {
                        v17_0 = v16_0;
                    } else {
                        checkTimerEndNextOcd(static_cast<cOcdInfo*>(mOcdList[i15_10].getBuffer()[static_cast<int>(i16_3)]));
                        v17_0 = mOcdList[i15_10].mLength;
                    }
                }
                if ((i16_3 + 1u) < v17_0) {
                    v16_0 = v17_0;
                    i16_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if ((i15_10 + 1u) != 7) {
            i15_10 = i15_10 + 1u;
        } else {
            break;
        }
    }
    unsigned int i20_8 = 0;
    u32 v21_0;
    unsigned int i21_7;
    u32 v22_0;
    for (;;) {
        if (mOcdList[i20_8].mLength != 0) {
            v21_0 = mOcdList[i20_8].mLength;
            i21_7 = 0;
            for (;;) {
                if (mOcdList[i20_8].getBuffer()[static_cast<int>(i21_7)] == nullptr) {
                    v22_0 = v21_0;
                } else {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[i20_8].getBuffer()[static_cast<int>(i21_7)]) + 8)) == 0) {
                        v22_0 = v21_0;
                    } else {
                        applyReqResult(static_cast<cOcdInfo*>(mOcdList[i20_8].getBuffer()[static_cast<int>(i21_7)]), isCallFunction);
                        v22_0 = mOcdList[i20_8].mLength;
                    }
                }
                if ((i21_7 + 1u) < v22_0) {
                    v21_0 = v22_0;
                    i21_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if ((i20_8 + 1u) != 7) {
            i20_8 = i20_8 + 1u;
        } else {
            break;
        }
    }
}

__attribute__((weak)) void cpOcdCtrl::reqOcdApply(u32 OcdUID, nObjCondition::OCD_REASON reason, f32 cacheTime, u32 option, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType) {
    DDON_STUB("cpOcdCtrl::reqOcdApply")
    /* stub */
}

void cpOcdCtrl::reqOcdApplyForce(u32 OcdUID, nObjCondition::OCD_REASON reason, f32 cacheTime) {
    reqOcdApply(OcdUID, reason, cacheTime, 1u, nObjCollision::INV_THROUGH_TYPE_NONE);
}

__attribute__((weak)) void cpOcdCtrl::reqOcdApplyCustom(u32 OcdUID, const cOcdCustomReqInfo& reqInfo, nObjCondition::OCD_REASON reason, f32 cacheTime, s32 priority) {
    DDON_STUB("cpOcdCtrl::reqOcdApplyCustom")
    /* stub */
}

void cpOcdCtrl::reqOcdCure(u32 OcdUID) {
    if (mIsInvalid) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        if (mpModel->isMaster()) {
            if (((OcdUID >> 12) & 15u) <= 6u) {
                if (mOcdList[(OcdUID >> 12) & 15u].mLength != 0) {
                    if (((OcdUID & 0xFFFF0FFFu) - 1u) < mOcdList[(OcdUID >> 12) & 15u].mLength) {
                        if (mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)] != nullptr) {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]) + 8)) != 0) {
                                if (!mIsInvalid) {
                                    if (mOcdList[(OcdUID >> 12) & 15u].getBuffer()[(OcdUID & 0xFFFF0FFFu) - 1u] != nullptr) {
                                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[(OcdUID & 0xFFFF0FFFu) - 1u]) + 8)) != 0) {
                                            if (static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[(OcdUID & 0xFFFF0FFFu) - 1u])->isActive()) {
                                                static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)])->reqChangeOcdMode(nObjCondition::OCD_REQ_END, nObjCollision::INV_THROUGH_TYPE_NONE);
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

__attribute__((weak)) void cpOcdCtrl::reqOcdCureForce(u32 OcdUID) {
    DDON_STUB("cpOcdCtrl::reqOcdCureForce")
    /* stub */
}

void cpOcdCtrl::reqOcdChargeClear(u32 OcdUID) {
    if (mIsInvalid) {
        return;
    }
    if (mpModel == nullptr || !mpModel->isEnable() || !mpModel->isMaster()) {
        return;
    }
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & ~0xf000u) - 1;
    if (bank >= 7) {
        return;
    }
    if (mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return;
    }
    if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
        return;
    }
    mOcdList[bank][index]->mpObjCondition->resetParam();
}

bool cpOcdCtrl::isOcdActive(u32 OcdUID) const {
    if (!mIsInvalid) {
        if (((OcdUID >> 12) & 15u) <= 6u) {
            if (mOcdList[(OcdUID >> 12) & 15u].mLength != 0) {
                if (((OcdUID & 0xFFFF0FFFu) - 1u) < mOcdList[(OcdUID >> 12) & 15u].mLength) {
                    if (mOcdList[(OcdUID >> 12) & 15u].mpArray[(OcdUID & 0xFFFF0FFFu) - 1u] != nullptr) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[(OcdUID >> 12) & 15u].mpArray[(OcdUID & 0xFFFF0FFFu) - 1u]) + 8)) != 0) {
                            return static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].mpArray[(OcdUID & 0xFFFF0FFFu) - 1u])->isActive();
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool cpOcdCtrl::isOcdActiveOld(u32 OcdUID) const {
    // Approximate from the ELF
    return ((mOcdActiveBitOld[(OcdUID >> 12) & 15u] >> ((OcdUID - 1u) & 31u)) & 1u) != 0;
}

__attribute__((weak)) bool cpOcdCtrl::isOcdApplyAble(u32 OcdUID) {
    DDON_STUB("cpOcdCtrl::isOcdApplyAble")
    return {};
}

bool cpOcdCtrl::isOcdAlreadyRequest(u32 OcdUID) {
    if (!mIsInvalid) {
        if (((OcdUID >> 12) & 15u) <= 6u) {
            if (mOcdList[(OcdUID >> 12) & 15u].mLength != 0) {
                if (((OcdUID & 0xFFFF0FFFu) - 1u) < mOcdList[(OcdUID >> 12) & 15u].mLength) {
                    if (mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)] != nullptr) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]) + 8)) != 0) {
                            return static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)])->getOcdModeReq() == nObjCondition::OCD_REQ_INIT;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void cpOcdCtrl::resetActiveTimer(u32 OcdUID) {
    cOcdBase* pObj = getObjCondition(OcdUID);
    if (pObj != nullptr) {
        pObj->resetActiveTimer();
    }
}

cOcdStatusParam* cpOcdCtrl::getStatusParam(u32 OcdUID) {
    if (mIsInvalid) {
        return nullptr;
    }
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & ~0xf000u) - 1;
    if (bank >= 7) {
        return nullptr;
    }
    if (mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return nullptr;
    }
    if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
        return nullptr;
    }
    return mOcdList[bank][index]->mpObjCondition->getOcdStatusParam();
}

cOcdImmuneParam* cpOcdCtrl::getImmuneParam(u32 OcdUID) {
    if (mIsInvalid) {
        return nullptr;
    }
    u32 bank = (OcdUID >> 12) & 0xf;
    u32 index = (OcdUID & ~0xf000u) - 1;
    if (bank >= 7) {
        return nullptr;
    }
    if (mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return nullptr;
    }
    if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
        return nullptr;
    }
    return mOcdList[bank][index]->mpObjCondition->getOcdImmuneParam();
}

f32 cpOcdCtrl::getOcdFreeParam(u32 OcdUID, u32 index) {
    if (isInvalid() || index > 1) {
        return 0.0f;
    }
    const cOcdStatusParam* pParam = getStatusParam(OcdUID);
    if (pParam == nullptr) {
        return 0.0f;
    }
    switch (index) {
    case 0:
        return pParam->getFreeParam0();
    case 1:
        return pParam->getFreeParam1();
    default:
        return 0.0f;
    }
}

void cpOcdCtrl::addOcdSystemFlag(u32 flag) {
    mOcdSystemFlag = flag | mOcdSystemFlag;
}

bool cpOcdCtrl::isOcdSystemFlagActive(nObjCondition::OCD_SYSTEM_FLAG flag) const {
    if (mIsInvalid) {
        return false;
    } else {
        return (flag & mOcdSystemFlag) != 0;
    }
}

void cpOcdCtrl::cancelOcdReqest() {
    if (!mIsInvalid) {
        u32 bank = 0;
        u32 v1_0;
        unsigned int i1_3;
        u32 v2_0;
        for (;;) {
            if (mOcdList[bank].mLength != 0) {
                v1_0 = mOcdList[bank].mLength;
                i1_3 = 0;
                for (;;) {
                    if (mOcdList[bank].getBuffer()[static_cast<int>(i1_3)] == nullptr) {
                        v2_0 = v1_0;
                    } else {
                        static_cast<cOcdInfo*>(mOcdList[bank].getBuffer()[static_cast<int>(i1_3)])->turnOffChengeRequest();
                        v2_0 = mOcdList[bank].mLength;
                    }
                    if ((i1_3 + 1u) < v2_0) {
                        v1_0 = v2_0;
                        i1_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if ((bank + 1u) != 7) {
                bank = bank + 1u;
            } else {
                break;
            }
        }
    }
}

void cpOcdCtrl::cancelOcdReqest(u32 OcdUID) {
    if (mIsInvalid) {
        return;
    }
    if (((OcdUID >> 12) & 15u) <= 6u) {
        if (mOcdList[(OcdUID >> 12) & 15u].mLength != 0) {
            if (((OcdUID & 0xFFFF0FFFu) - 1u) < mOcdList[(OcdUID >> 12) & 15u].mLength) {
                if (mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)] != nullptr) {
                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]) + 8)) != 0) {
                        static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)])->turnOffChengeRequest();
                    }
                }
            }
        }
    }
}

bool cpOcdCtrl::isRecoverEnd() const {
    return mOcdMsgCtrl2.mIsRecoverEnd;
}

bool cpOcdCtrl::isUseSleepChangeTime() const {
    if (mpModel->mIsEnemy) {
        return true;
    } else {
        return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mpModel) + 8040)) & 1024) >> 10);
    }
}

void cpOcdCtrl::notifyReceiveMsg(bool recvFlag) {
    if (mIsInvalid) {
        return;
    }
    mOcdMsgCtrl2.mIsReceiveMsg = true;
    mOcdMsgCtrl2.mInitFlag = recvFlag;
}

void cpOcdCtrl::callInit(u32 OcdUID, bool initFlag) {
    if (mIsInvalid) {
        return;
    }
    if (mOcdList[(OcdUID >> 12) & 15u].mLength == 0) {
        return;
    }
    cOcdInfo* pInfo = static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]);
    if (pInfo == nullptr) {
        return;
    }
    cOcdBase* t0 = pInfo->mpObjCondition;
    if (t0 == nullptr) {
        return;
    }
    pInfo->setOcdMode(nObjCondition::OCD_MODE_ACTIVE);
    t0->init(initFlag);
    mMainActionNo = pInfo->mOcdActParam.getMainActionNo();
    mMainActPriority = pInfo->mOcdActParam.getMainActPriority();
    mReactionStartTiming = pInfo->mOcdActParam.getReactionStartTiming();
    mTimerStartTiming = pInfo->mOcdActParam.getTimerStartTiming();
}

void cpOcdCtrl::callFinal(u32 OcdUID) {
    if (mIsInvalid) {
        return;
    }
    if (mOcdList[(OcdUID >> 12) & 15u].mLength == 0) {
        return;
    }
    cOcdInfo* pInfo = static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]);
    if (pInfo == nullptr) {
        return;
    }
    if (pInfo->mpObjCondition == nullptr) {
        return;
    }
    pInfo->setOcdMode(nObjCondition::OCD_MODE_NONE);
    pInfo->mpObjCondition->final();
    mMainActionNo = 0xFFFFFFFF;
    mMainActPriority = nAction::PRIO_DMG_LOWEST;
    mReactionStartTiming = 1;
    mTimerStartTiming = 0;
}

void cpOcdCtrl::callMulti(u32 OcdUID, bool initFlag) {
    if (mIsInvalid) {
        return;
    }
    if (mOcdList[(OcdUID >> 12) & 15u].mLength == 0) {
        return;
    }
    cOcdInfo* pInfo = static_cast<cOcdInfo*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]);
    if (pInfo == nullptr) {
        return;
    }
    if (pInfo->mpObjCondition == nullptr) {
        return;
    }
    pInfo->mpObjCondition->multiInit(initFlag);
}

void cpOcdCtrl::callbackReceiveActive(u32 OcdUID, bool initFlag, bool isAction) {
    if (mIsInvalid) {
        return;
    }
    
    u32 bank = (OcdUID >> 12) & 15u;
    u32 index = (OcdUID & 0xFFFF0FFFu) - 1u;
    if (mOcdList[bank].mLength == 0) {
        return;
    }
    cOcdInfo* pOcdInfo = static_cast<cOcdInfo*>(mOcdList[bank].getBuffer()[static_cast<s32>(index)]);
    if (pOcdInfo == nullptr) {
        return;
    }
    
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster() && isAction) {
        if (mpModel != nullptr && mpModel->mGuardComponent.mpActMgr != nullptr &&
            mpModel->mGuardComponent.mpActionRequest != nullptr) {
            if (mpModel->mGuardComponent.mpStateLive == nullptr ||
                (cContextInterface::getStateLive(mpModel->mContextInterface.mpContextInstance,
                                                mpModel->mContextInterface.mpContextCharacter) | 4u) == 516u) {
                // workaround
                (*static_cast<uDDOModel* volatile*>(&mpModel))->callbackReqOcdAction(*pOcdInfo, initFlag);
            }
        }
    }
    
    if (!mIsInvalid) {
        cOcdBase* t1 = pOcdInfo->mpObjCondition;
        if (t1 != nullptr) {
            pOcdInfo->setOcdMode(nObjCondition::OCD_MODE_ACTIVE);
            t1->init(initFlag);
            mMainActionNo = pOcdInfo->mOcdActParam.mMainActionNo;
            mMainActPriority = pOcdInfo->mOcdActParam.mMainActPriority;
            mReactionStartTiming = pOcdInfo->mOcdActParam.mReactionStartTiming;
            mTimerStartTiming = pOcdInfo->mOcdActParam.mTimerStartTiming;
        }
    }
    
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isMaster() && isAction) {
        cpActionRequest* t2 = mpModel->mGuardComponent.mpActionRequest;
        // workaround
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(t2) + 0x84) = t2->getDamageAction();
    }
}

__attribute__((weak)) u32 cpOcdCtrl::checkResetActOcd(const cOcdActiveReqArray& activeArray) const {
    DDON_STUB("cpOcdCtrl::checkResetActOcd")
    return {};
}

void cpOcdCtrl::setOcdElectricRes(rOcdElectricParam* pResOcdElec) {
    if (mIsInvalid) {
        return;
    }
    if (pResOcdElec == mpOcdElectricParam) {
        return;
    }
    if (mpOcdElectricParam != nullptr) {
        mpOcdElectricParam->release();
        mpOcdElectricParam = nullptr;
    }
    mpOcdElectricParam = pResOcdElec;
    if (pResOcdElec == nullptr) {
        return;
    }
    pResOcdElec->addRef();
}

void cpOcdCtrl::registOcdShader(nDDOShader::SHADER_MODE_ENUM shaderType, u32 priority, s32 lv) {
    if (priority >= mShaderPriority) {
        mShaderPriority = priority;
        mOcdShaderType = shaderType;
        mOcdShaderLv = lv;
    }
}

bool cpOcdCtrl::checkOcdDamageCache(const cOcdCache& newChach) {
    if (mIsInvalid) {
        return false;
    } else {
        if (newChach.mReason != nObjCondition::OCD_REASON_NONE) {
            if (!mOcdDamageCacheArray.elems[(static_cast<unsigned int>(newChach.mReason) <= 2) ? newChach.mReason : nObjCondition::OCD_REASON_NONE].mIsActive) {
                mOcdDamageCacheArray.elems[(static_cast<unsigned int>(newChach.mReason) <= 2) ? newChach.mReason : nObjCondition::OCD_REASON_NONE].copy(newChach);
                return true;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
}

void cpOcdCtrl::setupOcdCycleEffect() {
    mCycleEffectReqInfo.elems[1].mEffLoopTime = 30.0f;
    mCycleEffectReqInfo.elems[1].mPartType = nEffectCycle::PART_TYPE_REST;
    mCycleEffectReqInfo.elems[2].mEffLoopTime = 30.0f;
    const cOutlineParam* t0 = static_cast<sEffectExt*>(sEffect::getInstance())->getOutlineParam(sEffectExt::OUTLINE_HEALING_SPOT);
    if (t0 != nullptr) {
        mCycleEffectReqInfo.elems[2].mEffLoopTime = t0->mFrame;
    }
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            mCycleEffectReqInfo.elems[2].mEpvIndex = 1;
            mCycleEffectReqInfo.elems[2].mEpvElement = 23;
            mCycleEffectReqInfo.elems[2].mIsEffect = true;
            mCycleEffectReqInfo.elems[2].mEpvFinishIndex = 1;
            mCycleEffectReqInfo.elems[2].mEpvFinishElement = 24;
            mCycleEffectReqInfo.elems[2].mIsEndEffect = true;
        }
    }
    mCycleEffectReqInfo.elems[2].mOutLineIndex = 4;
    mCycleEffectReqInfo.elems[2].mIsOutLine = true;
    mCycleEffectReqInfo.elems[2].mPartType = nEffectCycle::PART_TYPE_EFFCT_CALL;
    mCycleEffectReqInfo.elems[3].mEffLoopTime = 30.0f;
    const cOutlineParam* t1 = static_cast<sEffectExt*>(sEffect::getInstance())->getOutlineParam(sEffectExt::OUTLINE_HOLY_ABSORB);
    if (t1 != nullptr) {
        mCycleEffectReqInfo.elems[3].mEffLoopTime = t1->mFrame;
    }
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            mCycleEffectReqInfo.elems[3].mEpvIndex = 1;
            mCycleEffectReqInfo.elems[3].mEpvElement = 29;
            mCycleEffectReqInfo.elems[3].mIsEffect = true;
            mCycleEffectReqInfo.elems[3].mEpvFinishIndex = 1;
            mCycleEffectReqInfo.elems[3].mEpvFinishElement = 30;
            mCycleEffectReqInfo.elems[3].mIsEndEffect = true;
        }
    }
    mCycleEffectReqInfo.elems[3].mIsOutLine = true;
    mCycleEffectReqInfo.elems[3].mOutLineIndex = 5;
    mCycleEffectReqInfo.elems[3].mPartType = nEffectCycle::PART_TYPE_EFFCT_CALL;
    mCycleEffectReqInfo.elems[4].mEffLoopTime = 30.0f;
    const cOutlineParam* t2 = static_cast<sEffectExt*>(sEffect::getInstance())->getOutlineParam(sEffectExt::OUTLINE_ST_DOWN_TRG);
    if (t2 != nullptr) {
        mCycleEffectReqInfo.elems[4].mEffLoopTime = t2->mFrame;
    }
    if (mpModel != nullptr) {
        if (mpModel->mIsHuman) {
            mCycleEffectReqInfo.elems[4].mEpvIndex = 1;
            mCycleEffectReqInfo.elems[4].mEpvElement = 5;
            mCycleEffectReqInfo.elems[4].mIsEffect = true;
            mCycleEffectReqInfo.elems[4].mEpvFinishIndex = -1;
            mCycleEffectReqInfo.elems[4].mEpvFinishElement = -1;
            mCycleEffectReqInfo.elems[4].mIsEndEffect = false;
        }
    }
    mCycleEffectReqInfo.elems[4].mIsOutLine = true;
    mCycleEffectReqInfo.elems[4].mOutLineIndex = 9;
    mCycleEffectReqInfo.elems[4].mPartType = nEffectCycle::PART_TYPE_EFFCT_CALL;
    mCycleEffectReqInfo.elems[5].mEffLoopTime = 30.0f;
    const cOutlineParam* t3 = static_cast<sEffectExt*>(sEffect::getInstance())->getOutlineParam(sEffectExt::OUTLINE_ST_UP_TRG);
    if (t3 != nullptr) {
        mCycleEffectReqInfo.elems[5].mEffLoopTime = t3->mFrame;
    }
    uDDOModel* v7_3 = mpModel;
    if (v7_3 != nullptr) {
        if (v7_3->mIsHuman) {
            mCycleEffectReqInfo.elems[5].mEpvIndex = 1;
            mCycleEffectReqInfo.elems[5].mEpvElement = 4;
            mCycleEffectReqInfo.elems[5].mIsEffect = true;
            mCycleEffectReqInfo.elems[5].mEpvFinishIndex = -1;
            mCycleEffectReqInfo.elems[5].mEpvFinishElement = -1;
            mCycleEffectReqInfo.elems[5].mIsEndEffect = false;
        }
    }
    mCycleEffectReqInfo.elems[5].mIsOutLine = true;
    mCycleEffectReqInfo.elems[5].mOutLineIndex = 8;
    mCycleEffectReqInfo.elems[5].mPartType = nEffectCycle::PART_TYPE_EFFCT_CALL;
    mEffectCycleCtrl.setOwner(v7_3);
}

__attribute__((weak)) void cpOcdCtrl::updateOcdCycleEffect() {
    DDON_STUB("cpOcdCtrl::updateOcdCycleEffect")
    /* stub */
}

void cpOcdCtrl::notifyMoveFreeze() {
    mIsMoveFreeze = true;
}

__attribute__((weak)) void cpOcdCtrl::checkBadOcdEndEffect() {
    DDON_STUB("cpOcdCtrl::checkBadOcdEndEffect")
    /* stub */
}

f32 cpOcdCtrl::getOcdEndurance(u32 OcdUID) {
    const cOcdStatusParam* pOcdParam = getStatusParam(OcdUID);
    if (pOcdParam != nullptr) {
        return pOcdParam->getEndurance();
    }
    return 0.0f;
}

f32 cpOcdCtrl::getOcdEnduranceMax(u32 OcdUID) {
    const cOcdStatusParam* pOcdParam = getStatusParam(OcdUID);
    if (pOcdParam == nullptr) {
        return 0.0f;
    }
    return pOcdParam->getEnduranceMax();
}

f32 cpOcdCtrl::getOcdAccumulation(u32 OcdUID) {
    if (!mIsInvalid) {
        if (((OcdUID >> 12) & 15u) <= 6u) {
            if (mOcdList[(OcdUID >> 12) & 15u].mLength != 0) {
                if (((OcdUID & 0xFFFF0FFFu) - 1u) < mOcdList[(OcdUID >> 12) & 15u].mLength) {
                    if (mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)] != nullptr) {
                        const cOcdStatusParam* pOcdParam = reinterpret_cast<const cOcdStatusParam*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mOcdList[(OcdUID >> 12) & 15u].getBuffer()[static_cast<int>((OcdUID & 0xFFFF0FFFu) - 1u)]) + 8));
                        if (pOcdParam != nullptr) {
                            return pOcdParam->getAccumulationValue();
                        } else {
                            return 0.0f;
                        }
                    } else {
                        return 0.0f;
                    }
                } else {
                    return 0.0f;
                }
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

inline cpOcdCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOcdCtrl::MyDTI cpOcdCtrl::DTI("cpOcdCtrl", &::cpComponent::DTI, 1344ul, 0u, 0u);

MtObject* cpOcdCtrl::MyDTI::newInstance() const {
    return new (16u) cpOcdCtrl;
}

template MtTypedArray<cOcdInfo>::~MtTypedArray();

