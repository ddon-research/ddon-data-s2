// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStaminaCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cContextPlayerInfo.h"
#include "cHumanAction.h"
#include "cpActionManager.h"
#include "cpOcdCtrl.h"
#include "cpSequenceCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nStamina.h"
#include "rCalcDamage.h"
#include "rStaminaDecTbl.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sMain.h"
#include "sObjCollision.h"
#include "sSoundManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cStaminaCtrl::getDTI() const {
    return cStaminaCtrl::DTI;
}

cStaminaCtrl::cStaminaCtrl() {
    mSleepDecrease = false;
    mSleepRecover = false;
    mJumpRecoverSlowTime = 0.0f;
    mIsJumpRecoverSlow = false;
    mExtRecoveryRate = 1.0f;
    mExtDecreaseRate = 1.0f;
    mpOwner = nullptr;
    cStaminaCtrl::clearRequestParam();
}

cStaminaCtrl::~cStaminaCtrl() {
}

void cStaminaCtrl::createProperty(MtPropertyList& proplist) {
}

MtUI* cStaminaCtrl::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cStaminaCtrl::update(uHuman& owner) {
    DDON_STUB("cStaminaCtrl::update")
    /* stub */
}

void cStaminaCtrl::requestExternalUpdate(f32 stamina, nStamina::VALUE_TYPE vType, nStamina::UPDATE_TYPE uType, nStamina::CONTINUATION_TYPE cType, u32 staminaType, cStaminaCtrl::OVERRIDE_PRIO prio) {
    // Approximate from the ELF
    u32 i;
    nStamina::CONTINUATION_TYPE v0_1;
    u32 v0_5;
    f32 v0_8;
    if (mpOwner != nullptr) {
        if (mpOwner->isMaster()) {
            if (!mpOwner->mIsHumanEnemy) {
                if (mFocusIndex > 15u) {
                    i = 0;
                    v0_1 = cType;
                    v0_5 = staminaType;
                    v0_8 = stamina;
                } else {
                    mRequestFluctuationList.elems[mFocusIndex].mIsRequested = true;
                    mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mStamina = stamina;
                    mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mVType = vType;
                    mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mUType = uType;
                    mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mCType = cType;
                    mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mStaminaType = staminaType;
                    mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mPriority = prio;
                    mFocusIndex = mFocusIndex + 1u;
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        if (mFocusIndex > 15u) {
            i = 0;
            v0_1 = cType;
            v0_5 = staminaType;
            v0_8 = stamina;
        } else {
            mRequestFluctuationList.elems[mFocusIndex].mIsRequested = true;
            mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mStamina = stamina;
            mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mVType = vType;
            mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mUType = uType;
            mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mCType = cType;
            mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mProcParam.mStaminaType = staminaType;
            mRequestFluctuationList.elems[(mFocusIndex <= 15u) ? mFocusIndex : 0u].mPriority = prio;
            mFocusIndex = mFocusIndex + 1u;
            return;
        }
    }
    for (;;) {
        if (static_cast<unsigned int>(prio) >= static_cast<unsigned int>(mRequestFluctuationList.elems[i].mPriority)) {
            mRequestFluctuationList.elems[i].mIsRequested = true;
            mRequestFluctuationList.elems[i].mProcParam.mStamina = v0_8;
            mRequestFluctuationList.elems[i].mProcParam.mVType = vType;
            mRequestFluctuationList.elems[i].mProcParam.mUType = uType;
            mRequestFluctuationList.elems[i].mProcParam.mCType = v0_1;
            mRequestFluctuationList.elems[i].mProcParam.mStaminaType = v0_5;
            mRequestFluctuationList.elems[i].mPriority = prio;
        }
        if (i != 15) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

f32 cStaminaCtrl::calcStaminaTemporarily(uHuman& owner, f32 calcStamina, nStamina::VALUE_TYPE vType, nStamina::UPDATE_TYPE uType, nStamina::CONTINUATION_TYPE cType, u32 staminaType) {
    cContextPlayerInfo* pContext = owner.getContextPlayerInfo();
    if (pContext == nullptr) {
        return 0.0f;
    }
    stProcParam ProcParam;
    ProcParam.mStamina = calcStamina;
    ProcParam.mVType = vType;
    ProcParam.mUType = uType;
    ProcParam.mCType = cType;
    ProcParam.mStaminaType = staminaType;
    ProcParam.convertFromExternalRequest(owner, ProcParam, *pContext);
    f32 weight = pContext->getWeight();
    f32 recoveryRate = 1.0f;
    f32 decreaseRate = 1.0f;
    calcRateFromWeight(owner, weight, recoveryRate, decreaseRate);
    f32 finalstamina = 0.0f;
    switch (uType) {
        case nStamina::TYPE_DECREASE:
            decreaseStamina(owner, finalstamina, ProcParam, *pContext, decreaseRate);
            break;
        case nStamina::TYPE_RECOVERY:
            recoveryStamina(owner, finalstamina, ProcParam, *pContext, recoveryRate);
            break;
    }
    f32 nowStamina = pContext->getStamina();
    return nowStamina + finalstamina;
}

bool cStaminaCtrl::decreaseStamina(uHuman& owner, f32& stamina, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context, f32 decreaseRate) {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isJobActArea()) {
        return false;
    }
    f32 abilityDecreaseRate = 1.0f;
    s32 abilityVal, abilityLv;
    switch (procParam.mStaminaType) {
    case 2:
        if (context.checkAbility(nAbility::ABILITY_0215, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        if (context.checkDying() && context.checkAbility(nAbility::ABILITY_0216, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate *= abilityVal / 100.0f;
        }
        break;
    case 4:
        if (static_cast<sSoundManager*>(sSoundManager::getInstance())->getBattleState() == 0) {
            abilityDecreaseRate = owner.getComAdjustParam(142);
        }
        if (owner.isAwakeningActive(nDDOModel::AWAKE_TYPE_RUN)) {
            abilityDecreaseRate *= owner.getComAdjustParam(139);
        }
        break;
    case 3:
        if (context.checkAbility(nAbility::ABILITY_0105, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        break;
    case 5:
        if (context.checkAbility(nAbility::ABILITY_0015, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        break;
    case 8:
        if (context.checkAbility(nAbility::ABILITY_0109, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        break;
    case 10:
        if (context.checkAbility(nAbility::ABILITY_0112, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        break;
    case 13:
        if (context.checkAbility(nAbility::ABILITY_0051, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        break;
    case 14:
        if (context.checkAbility(nAbility::ABILITY_0106, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate = abilityVal / 100.0f;
        }
        break;
    }
    if (owner.isObjStatus(2)) {
        s32 abilityVal, abilityLv;
        if (context.checkAbility(nAbility::ABILITY_0121, abilityLv, abilityVal, 0)) {
            abilityDecreaseRate *= abilityVal / 100.0f;
        }
    }
    f32 pawnDecreaseRate = 1.0f;
    bool use_pawn_adj = owner.isPawn();
    if (use_pawn_adj) {
        const cDmLvPawnAdjParam* pDmLvPawnAdjParam = sObjCollision::getInstance()->getDmLvPawnAdjParam(owner.getLv());
        if (pDmLvPawnAdjParam != nullptr) {
            f32 level_adjust = pDmLvPawnAdjParam->mLvAdjRateWep;
            f32 rate = sAIPawnSys::getInstance()->getPawnPrmF32("STAMINA_DEC_LV_ADJ", 16.0f);
            f32 stamina_max = context.getFinalMaxStamina();
            pawnDecreaseRate = stamina_max * (1.0f / (stamina_max + level_adjust * rate));
        }
    }
    decreaseRate = decreaseRate * mExtDecreaseRate * abilityDecreaseRate * pawnDecreaseRate;
    stamina -= decreaseRate * procParam.mStamina;
    return true;
}

__attribute__((weak)) bool cStaminaCtrl::recoveryStamina(uHuman& owner, f32& stamina, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context, f32 recoveryRate) {
    DDON_STUB("cStaminaCtrl::recoveryStamina")
    return {};
}

void cStaminaCtrl::calcRateFromWeight(uHuman& owner, f32 weight, f32& recoveryRate, f32& decreaseRate) {
    recoveryRate = 1.0f;
    decreaseRate = 1.0f;
    if (owner.getContextPlayerInfo() != nullptr) {
        switch (cContextPlayerInfo::getWeightType(owner.getContextPlayerInfo()->getWeight())) {
            case nHuman::WEIGHT_VERY_LIGHT:
            {
                recoveryRate = owner.getComAdjustParam(13u);
                decreaseRate = owner.getComAdjustParam(7u);
                break;
            }
            case nHuman::WEIGHT_LIGHT:
            {
                recoveryRate = owner.getComAdjustParam(14u);
                decreaseRate = owner.getComAdjustParam(8u);
                break;
            }
            case nHuman::WEIGHT_MIDDLE:
            {
                recoveryRate = owner.getComAdjustParam(15u);
                decreaseRate = owner.getComAdjustParam(9u);
                break;
            }
            case nHuman::WEIGHT_HEAVY:
            {
                recoveryRate = owner.getComAdjustParam(16u);
                decreaseRate = owner.getComAdjustParam(10u);
                break;
            }
            case nHuman::WEIGHT_VERY_HEAVY:
            {
                recoveryRate = owner.getComAdjustParam(17u);
                decreaseRate = owner.getComAdjustParam(11u);
                break;
            }
            case nHuman::WEIGHT_OVER:
            {
                recoveryRate = owner.getComAdjustParam(18u);
                decreaseRate = owner.getComAdjustParam(12u);
                break;
            }
            default:
            {
                recoveryRate = owner.getComAdjustParam(18u);
                decreaseRate = owner.getComAdjustParam(12u);
                break;
            }
        }
    } else {
        recoveryRate = owner.getComAdjustParam(18u);
        decreaseRate = owner.getComAdjustParam(12u);
    }
}

void cStaminaCtrl::clearRequestParam() {
    mFocusIndex = 0;
    mRequestFluctuationList.fill(stOverRideParam());
}

void cStaminaCtrl::setJumpSTRecoverSlow() {
    if (mpOwner == nullptr) {
        return;
    }
    if (!mpOwner->mIsHuman) {
        return;
    }
    mIsJumpRecoverSlow = true;
    mJumpRecoverSlowTime = static_cast<uHuman*>(mpOwner)->getComAdjustParam(143u);
}

inline cStaminaCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStaminaCtrl::MyDTI cStaminaCtrl::DTI("cStaminaCtrl", &::MtObject::DTI, 488ul, 0u, 0u);

MtObject* cStaminaCtrl::MyDTI::newInstance() const {
    return new (16u) cStaminaCtrl;
}

bool cStaminaCtrl::stProcParam::convertFromSequence(uHuman& owner, cStaminaCtrl& stmnCtrl, const cContextPlayerInfo& context, u32 SeqIndex) {
        cpSequenceCtrl* pSeqCtrl = owner.getSequenceCtrlPtr();
        if (pSeqCtrl == nullptr) {
            return false;
        }
        if (SeqIndex != 14u && SeqIndex != 15u) {
            return false;
        }
        const nMotion::SEQUENCE_INFO* t1 = *reinterpret_cast<nMotion::SEQUENCE_INFO* const*>(
    // workaround
            reinterpret_cast<const unsigned char*>(&owner) + 0x1200 + 0x120 + sizeof(nMotion::SEQUENCE_INFO*));
        u16 work = t1 != nullptr ? reinterpret_cast<const u16*>(t1)[SeqIndex] : static_cast<u16>(0);
        cHumanActBase* pAct = static_cast<cHumanActBase*>(owner.getActMgrPtr()->getAction());
        u32 skillLevel = pAct != nullptr
            ? static_cast<u32>(*reinterpret_cast<const nHuman::HM_SKILL_LV*>(
    // workaround
                  reinterpret_cast<const unsigned char*>(pAct) + 0x38))
            : 1u;
        if (!work) {
            return false;
        }
        cStaminaDecList* pDecList = owner.getStaminaDecList(work / 1000,
                                                           static_cast<u16>(work % 1000));
        if (pDecList == nullptr) {
            return false;
        }
        const MtTypedArray<cStaminaDecParam>& t2 = *reinterpret_cast<const MtTypedArray<cStaminaDecParam>*>(
    // workaround
            reinterpret_cast<const unsigned char*>(pDecList) + 0x8);
        if (t2.length() <= skillLevel) {
            return false;
        }
        cStaminaDecParam* pParam = t2[skillLevel];
        if (pParam == nullptr) {
            return false;
        }
    // workaround
        mStamina = *reinterpret_cast<const f32*>(reinterpret_cast<const unsigned char*>(pParam) + 0x8);
        mVType = pDecList->getValueType();
        mUType = pDecList->getExecuteType();
        mCType = *reinterpret_cast<const nStamina::CONTINUATION_TYPE*>(
    // workaround
            reinterpret_cast<const unsigned char*>(pDecList) + 0x30);
        mStaminaType = pDecList->getStaminaType();
        if (SeqIndex == 15u) {
            if (mUType != nStamina::TYPE_DECREASE) {
                return false;
            }
        } else if (SeqIndex == 14u) {
            if (mUType != nStamina::TYPE_RECOVERY) {
                return false;
            }
        }
        if (mVType == nStamina::TYPE_RATE) {
            f32 max = context.getFinalMaxStamina();
            mStamina = (mStamina < 0.0f ? 0.0f : mStamina);
            mStamina = (mStamina > 1.0f ? 1.0f : mStamina) * max;
        }
        if (mCType == nStamina::TYPE_ALWAYS) {
            mStamina *= sMain::getInstance()->getDeltaTime();
        }
        return true;
}

