#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cEffectCycleCtrl.h"
#include "cOcdCache.h"
#include "cOcdInfo.h"
#include "cOcdMsgCtrl2.h"
#include "cpComponent.h"
#include "../../generated/shared/nAction.h"
#include "../../generated/shared/nDDOShader.h"
#include "nDDOUtility.h"
#include "nObjCollision.h"
#include "nObjCondition.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cContextPlayerInfo;
class cCyclePartReqInfo;
class cEffectCycleCtrl;
class cEmActReturnTerritoryWarp;
class cHitInfo;
class cHitInfoAfter;
class cOcdBase;
class cOcdCache;
class cOcdCustomReqInfo;
class cOcdImmuneParam;
class cOcdImmuneParamRes;
class cOcdInfo;
class cOcdMsgCtrl2;
class cOcdStatusParam;
class cOcdStatusParamRes;
class cQuestTask;
class cShlConditionInfo;
class cUnitDieInfo;
class cpShakeCtrl;
class rOcdElectricParam;
class rOcdImmuneParamRes;
class rOcdStatusParamRes;
class uDDOModel;

// Declarations
class cpOcdCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cOcdActiveReqArray = nDDOUtility::cArray<nDDOUtility::cArray<bool, 32>, 7>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cpOcdCtrl : public cpComponent
{
    friend class cContextPlayerInfo;
    friend class cEmActReturnTerritoryWarp;
    friend class cOcdMsgCtrl2;
    friend class cQuestTask;
    friend class cpShakeCtrl;
public:
    enum OCD_EFFECT_CATEGORY
    {
        EFFECT_CATEGORY_INVALID = 0,
        EFFECT_CATEGORY_INIT = 1,
        EFFECT_CATEGORY_REST = 1,
        EFFECT_CATEGORY_BOTTOM = 2,
        EFFECT_CATEGORY_D = 2,
        EFFECT_CATEGORY_C = 3,
        EFFECT_CATEGORY_B = 4,
        EFFECT_CATEGORY_A = 5,
        EFFECT_CATEGORY_NUM = 6,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cpOcdCtrl();
    virtual ~cpOcdCtrl();
    virtual void setup();  // vtable slot 6
    void before();
    void update();
    virtual void updatePtr();  // vtable slot 9
    virtual void updateEfcHandle();  // vtable slot 10
    virtual void kill();  // vtable slot 8
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void callbackDie(cUnitDieInfo& dieInfo);
    void callbackDamageAfter_make(cHitInfoAfter* pHitInfo);
    void callbackDamageAfter_calc(cHitInfoAfter* pHitInfo);
    void callbackDamageAfter_apply(cHitInfoAfter* pHitInfo);
    void addOcdDamage(u32 OcdUID, f32 damage, nObjCondition::OCD_REASON reason, f32 cacheTime);
    void callbackApplyDamageVisual(cHitInfoAfter* pHitInfo);
    void callbackHitShlCondition_Catch(u32 OcdUID, const cShlConditionInfo* pInfo);
    void callbackAltitudeFall();
    void callbackAltitudeFallLand();
    void callbackSetCaught();
    void callbackChecked_Give(cHitInfoAfter* pHitInfo);
    void callbackChecked_Cure(cHitInfoAfter* pHitInfo);
    void callbackChecked(cHitInfo* pHitInfo);
    uDDOModel* getDDOModel() const;
    void setOcdList(u32 bank, cOcdInfo* pList, u32 length);
    void setStatusCommonParamRes(rOcdStatusParamRes* pRes);
    const cOcdStatusParamRes* getOcdStatusParamResData(u32 OcdUID);
    void setStatusParamRes(rOcdStatusParamRes* pRes);
    void setImmuneParamRes(rOcdImmuneParamRes* pRes);
    rOcdImmuneParamRes* getImmuneParamRes();
    const cOcdImmuneParamRes* getImmuneParamResData(u32 OcdUID);
    bool isInvalidOcdID(u32 OcdUID) const;
    bool isInvalidBankIndex(u32 bank, u32 index) const;
    MtTypedArray<cOcdInfo>& getOcdList(u32 bank);
    cOcdBase* getObjCondition(u32 OcdUID);
    u32 getMainReaction();
    u32 getFallReaction();
    void setWarpReactionStartTiming();
    void setInvalid(bool flag);
    bool isInvalid() const;
private:
    void setupStatusParam();
    void calcOcdDamage(cHitInfoAfter* pHitInfo);
    f32 calcOcdIrAdj(cHitInfoAfter* pHitInfo) const;
    f32 calcOcdFinalAdj(cHitInfoAfter* pHitInfo) const;
    void applyOcdDamage(cHitInfoAfter* pHitInfo);
    void checkAnnihilation(cOcdInfo* pOcdInfo);
    void checkTimerEndNextOcd(cOcdInfo* pOcdInfo);
    cOcdInfo* getOcdInfo(u32 OcdUID) const;
    void checkReqestOcdMode(cOcdInfo* pOcdInfo);
    nObjCondition::OCD_MODE_REQ_RESULT checkOcdInit(const cOcdInfo* pOcdInfo);
    nObjCondition::OCD_MODE_REQ_RESULT checkOcdFinal(const cOcdInfo* pOcdInfo, bool time_end);
    nObjCondition::OCD_MODE_REQ_RESULT checkOcdMultiInit(const cOcdInfo* pOcdInfo);
    bool isReqActionInit(const cOcdInfo* pOcdInfo);
    bool isReqActionEnd(const cOcdInfo* pOcdInfo);
    void applyReqResult(cOcdInfo* pOcdInfo, bool isCallFunction);
    void callInit(cOcdInfo* pOcdInfo, bool initFlag);
    void callFinal(cOcdInfo* pOcdInfo);
    void callMulti(cOcdInfo* pOcdInfo, bool initFlag);
    void reqOcdActionInit(cOcdInfo* pOcdInfo, bool initFlag);
    void reqOcdActionEnd(cOcdInfo* pOcdInfo);
    void checkOcdRequest(bool isCallFunction);
public:
    void reqOcdApply(u32 OcdUID, nObjCondition::OCD_REASON reason, f32 cacheTime, u32 option, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType);
    void reqOcdApplyForce(u32 OcdUID, nObjCondition::OCD_REASON reason, f32 cacheTime);
    void reqOcdApplyCustom(u32 OcdUID, const cOcdCustomReqInfo& reqInfo, nObjCondition::OCD_REASON reason, f32 cacheTime, s32 priority);
    void reqOcdCure(u32 OcdUID);
    void reqOcdCureForce(u32 OcdUID);
    void reqOcdChargeClear(u32 OcdUID);
    bool isOcdActive(u32 OcdUID) const;
    bool isOcdActiveOld(u32 OcdUID) const;
    bool isOcdApplyAble(u32 OcdUID);
    bool isOcdEndAble(u32 OcdUID);
    bool isOcdAlreadyRequest(u32 OcdUID);
    void resetActiveTimer(u32 OcdUID);
    cOcdStatusParam* getStatusParam(u32 OcdUID);
    const cOcdStatusParam* getStatusParamOriginal(u32 OcdUID);
    cOcdImmuneParam* getImmuneParam(u32 OcdUID);
    f32 getOcdFreeParam(u32 OcdUID, u32 index);
    void setOcdSystemFlag(u32 flag);
    void addOcdSystemFlag(u32 flag);
    void removeOcdSystemFlag(u32 flag);
    bool isOcdSystemFlagActive(nObjCondition::OCD_SYSTEM_FLAG flag) const;
    void cancelOcdReqest();
    void cancelOcdReqest(u32 OcdUID);
    void callOcdEffect_Init(u32 OcdUID);
    void callOcdEffect_End(u32 OcdUID);
    bool isRecoverEnd() const;
    bool isUseSleepChangeTime() const;
    bool isCallKill() const;
    void notifyReceiveMsg(bool recvFlag);
private:
    void callInit(u32 OcdUID, bool initFlag);
    void callFinal(u32 OcdUID);
    void callMulti(u32 OcdUID, bool initFlag);
    void callbackReceiveActive(u32 OcdUID, bool initFlag, bool isAction);
    u32 checkResetActOcd(const cOcdActiveReqArray& activeArray) const;
public:
    void setOcdElectricRes(rOcdElectricParam* pResOcdElec);
    rOcdElectricParam* getOcdElectricRes() const;
private:
    void checkHolyAbsorpVisual(cHitInfoAfter* pHitInfo);
public:
    void registOcdShader(nDDOShader::SHADER_MODE_ENUM shaderType, u32 priority, s32 lv);
    bool checkOcdDamageCache(const cOcdCache& newChach);
    void clearOcdDamageCache(nObjCondition::OCD_REASON reason);
private:
    OCD_EFFECT_CATEGORY getOcdEffectCategory(u32 OcdUID) const;
    s32 getOcdEffectCategory(OCD_EFFECT_CATEGORY category) const;
    void setupOcdCycleEffect();
    void updateOcdCycleEffect();
    void callOcdShader();
    void resetOcdShaderInfo();
    s32 getOcdSeOffset() const;
    s32 getCenterJointNo() const;
    void updateOcdActiveBit();
public:
    void notifyMoveFreeze();
private:
    void checkBadOcdEndEffect();
    void checkMoveFreeze();
    void clearMoveFreeze();
    void checkCheckOcd();
public:
    u32 getOcdActiveBit(u32 bank) const;
    u32 getOcdActiveNum(u32 bank) const;
    f32 getOcdEndurance(u32 OcdUID);
    f32 getOcdEnduranceMax(u32 OcdUID);
    f32 getOcdAccumulation(u32 OcdUID);
    bool isOCDapplyContinue();
private:
    MtTypedArray<cOcdInfo> mOcdList[7];  // offset: 0x50
    u32 mMainActionNo;  // offset: 0x130
    nAction::ACT_PRIO mMainActPriority;  // offset: 0x134
    u8 mReactionStartTiming;  // offset: 0x138
    u8 mTimerStartTiming;  // offset: 0x139
    uDDOModel* mpModel;  // offset: 0x140
    rOcdStatusParamRes* mpOcdStatusCommonParamRes;  // offset: 0x148
    rOcdStatusParamRes* mpOcdStatusParamRes;  // offset: 0x150
    rOcdImmuneParamRes* mpOcdImmuneParamRes;  // offset: 0x158
    u32 mOcdSystemFlag;  // offset: 0x160
    bool mIsInvalid;  // offset: 0x164
    bool mIsCallKill;  // offset: 0x165
    cOcdMsgCtrl2 mOcdMsgCtrl2;  // offset: 0x168
    rOcdElectricParam* mpOcdElectricParam;  // offset: 0x348
    nDDOUtility::cArray<cCyclePartReqInfo, 6> mCycleEffectReqInfo;  // offset: 0x350
    cEffectCycleCtrl mEffectCycleCtrl;  // offset: 0x470
    nDDOShader::SHADER_MODE_ENUM mOcdShaderType;  // offset: 0x4a8
    u32 mShaderPriority;  // offset: 0x4ac
    s32 mOcdShaderLv;  // offset: 0x4b0
    nDDOUtility::cArray<cOcdCache, 3> mOcdDamageCacheArray;  // offset: 0x4b8
    u32 mOcdActiveBit[7];  // offset: 0x500
    u32 mOcdActiveBitOld[7];  // offset: 0x51c
    bool mIsMoveFreeze;  // offset: 0x538
    bool mIsMoveFreezeOld;  // offset: 0x539
    bool mIsOCDapplyContinue;  // offset: 0x53a
public:
    static MyDTI DTI;
};

inline void* cpOcdCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpOcdCtrl::setWarpReactionStartTiming() {
    this->mReactionStartTiming = 3;
    this->mTimerStartTiming = 3;
}

inline bool cpOcdCtrl::isInvalid() const {
    return this->mIsInvalid;
}

inline void cpOcdCtrl::clearMoveFreeze() {
    this->mIsMoveFreeze = false;
}

inline bool cpOcdCtrl::isOCDapplyContinue() {
    return this->mIsOCDapplyContinue;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cOcdBase.h"
#include "cpDDMrlMgr.h"
#include "uDDOModel.h"

inline void cpOcdCtrl::applyOcdDamage(cHitInfoAfter* pHitInfo) {
    if (pHitInfo->checkAttackParamFlag(0x40000000ul)) {
        return;
    }
    const u32 bank = nObjCondition::OCD_BANK_BAD;
    for (u32 index = 0; index < mOcdList[bank].mLength; index++) {
        if (mOcdList[bank][index] == nullptr || mOcdList[bank][index]->mpObjCondition == nullptr) {
            continue;
        }
        cOcdDamageInfo::stDamageData* pData = pHitInfo->mOcdDamageInfo.getOcdDataFromIndex(index);
        if (pData == nullptr) {
            continue;
        }
        mOcdList[bank][index]->mpObjCondition->callbackDamage(pHitInfo);
    }
}

inline void cpOcdCtrl::callFinal(cOcdInfo* pOcdInfo) {
    if (isInvalid()) {
        return;
    }
    if (pOcdInfo == nullptr || pOcdInfo->mpObjCondition == nullptr) {
        return;
    }
    pOcdInfo->changeMode(nObjCondition::OCD_MODE_NONE);
    pOcdInfo->mpObjCondition->final();
    mMainActionNo = 0xFFFFFFFF;
    mMainActPriority = nAction::PRIO_DMG_LOWEST;
    mReactionStartTiming = 1;
    mTimerStartTiming = 0;
}

inline void cpOcdCtrl::callInit(cOcdInfo* pOcdInfo, bool initFlag) {
    if (mIsInvalid) {
        return;
    }
    if (pOcdInfo->mpObjCondition == nullptr) {
        return;
    }
    cOcdBase* pOcdBase = pOcdInfo->mpObjCondition;
    pOcdInfo->changeMode(nObjCondition::OCD_MODE_ACTIVE);
    pOcdBase->init(initFlag);
    mMainActionNo = pOcdInfo->mOcdActParam.getMainActionNo();
    mMainActPriority = pOcdInfo->mOcdActParam.getMainActPriority();
    mReactionStartTiming = pOcdInfo->mOcdActParam.getReactionStartTiming();
    mTimerStartTiming = pOcdInfo->mOcdActParam.getTimerStartTiming();
}

inline void cpOcdCtrl::callMulti(cOcdInfo* pOcdInfo, bool initFlag) {
    if (mIsInvalid) {
        return;
    }
    if (pOcdInfo->mpObjCondition == nullptr) {
        return;
    }
    pOcdInfo->mpObjCondition->multiInit(initFlag);
}

inline void cpOcdCtrl::callbackChecked_Cure(cHitInfoAfter* pHitInfo) {
    if (mIsInvalid) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    u32 goodStatusFlag = pAttackParam->mGoodStatusFlag;
    for (u32 i = 0; i < 27; i++) {
        if ((goodStatusFlag & (1u << i)) != 0) {
            u32 OcdUID = nObjCondition::OCD_GOOD_TYPE_INIT + i;
            reqOcdCure(OcdUID);
        }
    }
    u64 boodStatusFlag = pAttackParam->mBadStatusFlag2;
    for (u32 i = 0; i < 31; i++) {
        if ((boodStatusFlag & (1ull << i)) != 0) {
            u32 OcdUID = nObjCondition::OCD_BAD_TYPE_INIT + i;
            reqOcdCure(OcdUID);
        }
    }
}

inline void cpOcdCtrl::callbackChecked_Give(cHitInfoAfter* pHitInfo) {
    if (mIsInvalid) {
        return;
    }
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return;
    }
    u32 goodStatusFlag = pAttackParam->mGoodStatusFlag;
    for (u32 i = 0; i < 27; i++) {
        if ((goodStatusFlag & (1u << i)) != 0) {
            u32 OcdUID = nObjCondition::OCD_GOOD_TYPE_INIT + i;
            reqOcdApply(OcdUID, nObjCondition::OCD_REASON_HIT, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
        }
    }
    u64 boodStatusFlag = pAttackParam->mBadStatusFlag2;
    for (u32 i = 0; i < 31; i++) {
        if ((boodStatusFlag & (1ull << i)) != 0) {
            u32 OcdUID = nObjCondition::OCD_BAD_TYPE_INIT + i;
            reqOcdApply(OcdUID, nObjCondition::OCD_REASON_HIT, 60.0f, 0u, nObjCollision::INV_THROUGH_TYPE_NONE);
        }
    }
}

inline void cpOcdCtrl::checkCheckOcd() {
    for (u32 bank = 0; bank < 7; bank++) {
        for (u32 index = 0; index < mOcdList[bank].length(); index++) {
            cOcdInfo* pOcdInfo = mOcdList[bank][index];
            if (pOcdInfo == nullptr) {
                continue;
            }
            pOcdInfo->checkCheckOcd();
        }
    }
}

inline void cpOcdCtrl::checkMoveFreeze() {
    uDDOModel* pModel = mpModel;
    if (pModel == nullptr || !pModel->isCharacter()) {
        return;
    }
    
    typedef void (*VirtualFn)(uDDOModel*);
    if (!mIsMoveFreezeOld && mIsMoveFreeze) {
        (*reinterpret_cast<VirtualFn**>(pModel))[180](pModel);
        (*reinterpret_cast<VirtualFn**>(pModel))[181](pModel);
    } else if (mIsMoveFreezeOld && mIsMoveFreeze) {
        (*reinterpret_cast<VirtualFn**>(pModel))[181](pModel);
    } else if (mIsMoveFreezeOld && !mIsMoveFreeze) {
        (*reinterpret_cast<VirtualFn**>(pModel))[182](pModel);
    }
    mIsMoveFreezeOld = mIsMoveFreeze;
}

inline nObjCondition::OCD_MODE_REQ_RESULT cpOcdCtrl::checkOcdFinal(const cOcdInfo* pOcdInfo, bool time_end) {
    if (!pOcdInfo->mpObjCondition->isEnableFinal()) {
        return nObjCondition::OCD_RESULT_NONE;
    }
    if (isReqActionEnd(pOcdInfo)) {
        return time_end ? nObjCondition::OCD_RESULT_TIME_END_AND_ACTION : nObjCondition::OCD_RESULT_END_AND_ACTION;
    }
    return time_end ? nObjCondition::OCD_RESULT_TIME_END : nObjCondition::OCD_RESULT_END;
}

inline nObjCondition::OCD_MODE_REQ_RESULT cpOcdCtrl::checkOcdMultiInit(const cOcdInfo* pOcdInfo) {
    if (pOcdInfo->mpObjCondition->isEnableMultiInit()) {
        return nObjCondition::OCD_RESULT_MULTI;
    }
    return nObjCondition::OCD_RESULT_NONE;
}

inline cpOcdCtrl::OCD_EFFECT_CATEGORY cpOcdCtrl::getOcdEffectCategory(u32 OcdUID) const {
    OCD_EFFECT_CATEGORY category = EFFECT_CATEGORY_INVALID;
    switch (OcdUID) {
    case nObjCondition::OCD_GOOD_PHYS_ATK:
    case nObjCondition::OCD_GOOD_PHYS_DEF:
    case nObjCondition::OCD_GOOD_MGC_ATK:
    case nObjCondition::OCD_GOOD_MGC_DEF:
    case nObjCondition::OCD_GOOD_POWER:
    case nObjCondition::OCD_GOOD_ENDURANCE:
    case nObjCondition::OCD_GOOD_GUTS:
    case nObjCondition::OCD_GOOD_FIRE_DEF:
    case nObjCondition::OCD_GOOD_ICE_DEF:
    case nObjCondition::OCD_GOOD_ELECTRIC_DEF:
    case nObjCondition::OCD_GOOD_HOLY_DEF:
    case nObjCondition::OCD_GOOD_DARK_DEF:
    case nObjCondition::OCD_GOOD_ABILITY098:
    case nObjCondition::OCD_GOOD_HIT_POINT:
    case nObjCondition::OCD_GOOD_STAMINA:
    case nObjCondition::OCD_GOOD_CRAFT_LUCK:
    case nObjCondition::OCD_GOOD_EXP_LUCK:
    case nObjCondition::OCD_GOOD_MONEY_LUCK:
    case nObjCondition::OCD_GOOD_ABILITY370:
    case nObjCondition::OCD_HUMAN_ATTACK_CIRCLE:
    case nObjCondition::OCD_HUMAN_DEFENSE_CIRCLE:
    case nObjCondition::OCD_HUMAN_ELEMENT_COVER:
        return EFFECT_CATEGORY_A;
    case nObjCondition::OCD_BAD_FIRE_DEF:
    case nObjCondition::OCD_BAD_ICE_DEF:
    case nObjCondition::OCD_BAD_ELECTRIC_DEF:
    case nObjCondition::OCD_BAD_HOLY_DEF:
    case nObjCondition::OCD_BAD_DARK_DEF:
    case nObjCondition::OCD_BAD_PHYS_ATK:
    case nObjCondition::OCD_BAD_PHYS_DEF:
    case nObjCondition::OCD_BAD_MGC_ATK:
    case nObjCondition::OCD_BAD_MGC_DEF:
        return EFFECT_CATEGORY_B;
    case nObjCondition::OCD_BAD_HOLY_ABSORP:
        return EFFECT_CATEGORY_C;
    case nObjCondition::OCD_BAD_BLIND:
        return EFFECT_CATEGORY_D;
    default:
        break;
    }
    return category;
}

inline cOcdInfo* cpOcdCtrl::getOcdInfo(u32 OcdUID) const {
    const u32 bank = (OcdUID >> 12) & 0xf;
    const u32 index = (OcdUID & 0xffff0fff) - 1;
    if (bank >= 7 || mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return nullptr;
    }
    return mOcdList[bank][index];
}

inline bool cpOcdCtrl::isInvalidBankIndex(u32 bank, u32 index) const {
    if (bank > 6) {
        return true;
    }
    if (mOcdList[bank].length() == 0 || mOcdList[bank].length() <= index) {
        return true;
    }
    if (mOcdList[bank][index] == nullptr) {
        return true;
    }
    return false;
}

inline bool cpOcdCtrl::isOcdEndAble(u32 OcdUID) {
    if (mIsInvalid) {
        return false;
    }
    u32 bank = (OcdUID >> 12) & 15u;
    u32 index = (OcdUID & 0xFFFF0FFFu) - 1u;
    if (bank < nObjCondition::OCD_BANK_NUM) {
        if (mOcdList[bank].length() != 0 && mOcdList[bank].length() > index) {
            if (mOcdList[bank][index] != nullptr && mOcdList[bank][index]->mpObjCondition != nullptr) {
                const cOcdInfo* pInfo = mOcdList[bank][index];
                if (isOcdActive(OcdUID)) {
                    nObjCondition::OCD_MODE_REQ_RESULT result = checkOcdFinal(pInfo, false);
                    return result != nObjCondition::OCD_RESULT_NONE;
                }
            }
        }
    }
    return false;
}

inline bool cpOcdCtrl::isReqActionEnd(const cOcdInfo* pOcdInfo) {
    return pOcdInfo->mpObjCondition->isEnableEndAction();
}

inline void cpOcdCtrl::reqOcdActionEnd(cOcdInfo* pOcdInfo) {
    if (mpModel == nullptr || mpModel->mGuardComponent.mpActMgr == nullptr || mpModel->mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (mpModel->isDead()) {
        return;
    }
    if (mpModel->mGuardComponent.mpStateLive != nullptr) {
        u32 state = mpModel->mContextInterface.getStateLive();
        if (state != 0x200 && state != 0x204) {
            return;
        }
    }
    u32 actNo = pOcdInfo->mOcdActParam.getEndActionNo();
    nAction::ACT_PRIO priority = pOcdInfo->mOcdActParam.getEndActPriority();
    if (actNo != 0xFFFFFFFF) {
        mpModel->callbackReqOcdEndAction(actNo, priority);
    }
}

inline void cpOcdCtrl::reqOcdActionInit(cOcdInfo* pOcdInfo, bool initFlag) {
    if (mpModel == nullptr || mpModel->mGuardComponent.mpActMgr == nullptr || mpModel->mGuardComponent.mpActionRequest == nullptr) {
        return;
    }
    if (mpModel->mGuardComponent.mpStateLive != nullptr) {
        u32 state = mpModel->mContextInterface.getStateLive();
        if (state != 0x200 && state != 0x204) {
            return;
        }
    }
    mpModel->callbackReqOcdAction(*pOcdInfo, initFlag);
}

inline void cpOcdCtrl::resetOcdShaderInfo() {
    mOcdShaderType = static_cast<nDDOShader::SHADER_MODE_ENUM>(0);
    mShaderPriority = 0;
    mOcdShaderLv = -1;
}

inline void cpOcdCtrl::updateOcdActiveBit() {
    for (u32 bank = 0; bank < 7; bank++) {
        mOcdActiveBitOld[bank] = mOcdActiveBit[bank];
        mOcdActiveBit[bank] = 0;
        for (u32 index = 0; index < mOcdList[bank].length(); index++) {
            cOcdInfo* pOcdInfo = mOcdList[bank][index];
            if (pOcdInfo == nullptr || pOcdInfo->mpObjCondition == nullptr) {
                continue;
            }
            if (pOcdInfo->isActive()) {
                mOcdActiveBit[bank] |= (1 << index);
            }
        }
    }
}

inline MtAllocator* cpOcdCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOcdCtrl::DTI);
}

inline void cpOcdCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOcdCtrl::DTI)->memFree(p_addr);
}

inline void cpOcdCtrl::callOcdShader() {
    if (this->mpModel == nullptr) {
        return;
    }
    if (this->mpModel->mpDDMrlMgr == nullptr) {
        return;
    }
    this->mpModel->mpDDMrlMgr->::cpDDMrlMgr::requestAilmentShader(static_cast<u32>(this->mOcdShaderType), this->mShaderPriority);
    if (this->mOcdShaderType != static_cast<nDDOShader::SHADER_MODE_ENUM>(7)) {
        return;
    }
    this->mpModel->mpDDMrlMgr->::cpDDMrlMgr::setErosionLevel(this->mOcdShaderLv);
}
