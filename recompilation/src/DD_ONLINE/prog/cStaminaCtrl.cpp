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

inline cStaminaCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStaminaCtrl::MyDTI cStaminaCtrl::DTI("cStaminaCtrl", &::MtObject::DTI, 488ul, 0u, 0u);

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

MtObject* cStaminaCtrl::MyDTI::newInstance() const {
    return new (16u) cStaminaCtrl;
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

void cStaminaCtrl::clearRequestParam() {
    mFocusIndex = 0;
    mRequestFluctuationList.fill(stOverRideParam());
}

cStaminaCtrl::~cStaminaCtrl() {
}

void cStaminaCtrl::createProperty(MtPropertyList& proplist) {
}

MtUI* cStaminaCtrl::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cStaminaCtrl::update(uHuman& owner) {
    if (!owner.isMaster()) {
        return;
    }
    if (owner.isHumanEnemy()) {
        return;
    }
    cContextPlayerInfo* pContext = owner.getContextPlayerInfo();
    if (pContext == nullptr) {
        clearRequestParam();
        return;
    }
    f32 weight = pContext->getWeight();
    f32 recoveryRate = 1.0f;
    f32 decreaseRate = 1.0f;
    calcRateFromWeight(owner, weight, recoveryRate, decreaseRate);
    f32 finalcalcstamina;
    f32 addstamina = 0.0f;
    f32 substamina = 0.0f;
    for (u32 i = 0; i < 16; i++) {
        stOverRideParam& param = mRequestFluctuationList[i];
        if (param.mIsRequested) {
            if (!checkUpdateThroughReq(owner, param.mPriority)) {
                stProcParam ProcParam;
                ProcParam.convertFromExternalRequest(owner, param.mProcParam, *pContext);
                switch (ProcParam.mUType) {
                case nStamina::TYPE_RECOVERY:
                    recoveryStamina(owner, addstamina, ProcParam, *pContext, recoveryRate);
                    break;
                case nStamina::TYPE_DECREASE:
                    decreaseStamina(owner, substamina, ProcParam, *pContext, decreaseRate);
                    break;
                }
            }
        }
    }
    if (!checkUpdateThroughSequence(owner)) {
        cpSequenceCtrl* pSeqCtrl = owner.getSequenceCtrlPtr();
        if (pSeqCtrl != nullptr) {
            stProcParam ProcParam;
            if (pSeqCtrl->checkSequence(nHuman::SEQ_STAMINA_DECREASE, 1, MOT_BASE)) {
                if (ProcParam.convertFromSequence(owner, *this, *pContext, nHuman::SEQ_STAMINA_DECREASE)) {
                    decreaseStaminaSequence(owner, substamina, ProcParam, *pContext, decreaseRate);
                }
            }
            if (!mSleepRecover) {
                if (pSeqCtrl->checkSequence(nHuman::SEQ_STAMINA_RECOVER, 1, MOT_BASE)) {
                    if (ProcParam.convertFromSequence(owner, *this, *pContext, nHuman::SEQ_STAMINA_RECOVER)) {
                        recoveryStaminaSequence(owner, substamina, ProcParam, *pContext, recoveryRate);
                    }
                }
            }
        }
    }
    mSleepRecover = false;
    finalcalcstamina = substamina + addstamina;
    pContext->addStamina(finalcalcstamina);
    clearRequestParam();
    mExtRecoveryRate = mExtDecreaseRate = 1.0f;
    if (mIsJumpRecoverSlow) {
        if (mJumpRecoverSlowTime <= 0.0f || (owner.mObjStatus & 0x25) != 0) {
            mIsJumpRecoverSlow = false;
        }
        mJumpRecoverSlowTime -= owner.getDeltaTime();
    }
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

bool cStaminaCtrl::recoveryStamina(uHuman& owner, f32& stamina, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context, f32 recoveryRate) {
    switch (procParam.mStaminaType) {
    case 1: {
        s32 level, param;
        f32 abilityrate;
        if (owner.isBowAim()) {
            if (owner.getContextPlayerInfo() != nullptr && owner.getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0036, level, param, 0)) {
                abilityrate = static_cast<f32>(param) / 100.0f;
                recoveryRate *= abilityrate;
            }
        }
        if (context.checkAbility(nAbility::ABILITY_0213, level, param, 0)) {
            abilityrate = static_cast<f32>(param) / 100.0f;
            recoveryRate *= abilityrate;
        }
        if (context.checkDying() && context.checkAbility(nAbility::ABILITY_0214, level, param, 0)) {
            abilityrate = static_cast<f32>(param) / 100.0f;
            recoveryRate *= abilityrate;
        }
        if (mIsJumpRecoverSlow) {
            recoveryRate *= owner.getComAdjustParam(144);
        }
        break;
    }
    case 15: {
        s32 level, param;
        if (context.checkAbility(nAbility::ABILITY_0217, level, param, 0)) {
            recoveryRate *= (static_cast<f32>(param) / 100.0f);
        }
        break;
    }
    }
    recoveryRate *= mExtRecoveryRate;
    stamina += recoveryRate * procParam.mStamina;
    return true;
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

void cStaminaCtrl::requestExternalUpdate(f32 stamina, nStamina::VALUE_TYPE vType, nStamina::UPDATE_TYPE uType, nStamina::CONTINUATION_TYPE cType, u32 staminaType, cStaminaCtrl::OVERRIDE_PRIO prio) {
    if (mpOwner != nullptr) {
        if (!mpOwner->isMaster() || mpOwner->isHumanEnemy()) {
            return;
        }
    }
    if (mFocusIndex < mRequestFluctuationList.size()) {
        mRequestFluctuationList[mFocusIndex].mIsRequested = true;
        mRequestFluctuationList[mFocusIndex].mProcParam.mStamina = stamina;
        mRequestFluctuationList[mFocusIndex].mProcParam.mVType = vType;
        mRequestFluctuationList[mFocusIndex].mProcParam.mUType = uType;
        mRequestFluctuationList[mFocusIndex].mProcParam.mCType = cType;
        mRequestFluctuationList[mFocusIndex].mProcParam.mStaminaType = staminaType;
        mRequestFluctuationList[mFocusIndex].mPriority = prio;
        mFocusIndex++;
    } else {
        for (u32 i = 0; i < mRequestFluctuationList.size(); i++) {
            // workaround
            if (static_cast<u32>(mRequestFluctuationList[i].mPriority) <= static_cast<u32>(prio)) {
                mRequestFluctuationList[i].mIsRequested = true;
                mRequestFluctuationList[i].mProcParam.mStamina = stamina;
                mRequestFluctuationList[i].mProcParam.mVType = vType;
                mRequestFluctuationList[i].mProcParam.mUType = uType;
                mRequestFluctuationList[i].mProcParam.mCType = cType;
                mRequestFluctuationList[i].mProcParam.mStaminaType = staminaType;
                mRequestFluctuationList[i].mPriority = prio;
            }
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

const MtDTI& cStaminaCtrl::getDTI() const {
    return cStaminaCtrl::DTI;
}

bool cStaminaCtrl::checkUpdateThroughReq(uHuman& owner, cStaminaCtrl::OVERRIDE_PRIO prio) {
    bool result = false;
    switch (prio) {
    case PRIO_MIN:
    case PRIO_NORMAL:
        result = owner.getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_FREEZE);
        break;
    default:
        break;
    }
    return result;
}

bool cStaminaCtrl::checkUpdateThroughSequence(uHuman& owner) {
    bool result = owner.getOcdCtrl()->isOcdActive(nObjCondition::OCD_BAD_FREEZE);
    return result;
}

bool cStaminaCtrl::decreaseStaminaSequence(uHuman& owner, f32& stamina, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context, f32 decreaseRate) {
    bool result = false;
    switch (procParam.mCType) {
    case nStamina::TYPE_ALWAYS:
        result = decreaseStamina(owner, stamina, procParam, context, decreaseRate);
        break;
    case nStamina::TYPE_ONE_TIME: {
        cpSequenceCtrl* pSeqCtrl = owner.getSequenceCtrlPtr();
        if ((pSeqCtrl->getSequenceTrg(1, MOT_BASE) & (1 << nHuman::SEQ_STAMINA_DECREASE)) != 0) {
            result = decreaseStamina(owner, stamina, procParam, context, decreaseRate);
        }
        break;
    }
    }
    return result;
}

bool cStaminaCtrl::recoveryStaminaSequence(uHuman& owner, f32& stamina, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context, f32 recoveryRate) {
    bool result = false;
    switch (procParam.mCType) {
    case nStamina::TYPE_ALWAYS:
        result = recoveryStamina(owner, stamina, procParam, context, recoveryRate);
        break;
    case nStamina::TYPE_ONE_TIME: {
        cpSequenceCtrl* pSeqCtrl = owner.getSequenceCtrlPtr();
        if ((pSeqCtrl->getSequenceTrg(1, MOT_BASE) & (1 << nHuman::SEQ_STAMINA_RECOVER)) != 0) {
            result = recoveryStamina(owner, stamina, procParam, context, recoveryRate);
        }
        break;
    }
    }
    return result;
}

