#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nStamina.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtUI;
class cContextPlayerInfo;
class cHmMagicChantWalk;
class cHumanActStaminaOutLand;
class cHumanActStaminaRecover;
class cHumanActWallClimb;
class cHumanActWallClimbFastMove;
class cHumanActWallClimbShrink;
class cJob01Custom06;
class cJob02Custom12;
class cJob02Evasion00;
class cJob05Custom11Shot;
class cJob06BackStep;
class cJob07Custom01UpthrustChop;
class cJob07Custom03MajinStabEnd;
class cJob07Custom05ColossalHelix;
class cJob07Custom06MajinBreakCharge;
class cJob07Custom06MajinBreakRelease;
class cJob07Custom07DivineCounter00;
class cJob07Custom07DivineCounter01;
class cJob07Custom08AirStrike;
class cJob07Custom09AttitudeOfFury;
class cJob07Custom10WindmillSwordFinish;
class cJob07Custom11PurificationBringerBegin;
class cJob07Custom11PurificationBringerFinish;
class cJob07Custom12CaelumMitte;
class cJob07Custom12CaelumMitteJump;
class cJob07Custom12CaelumMitteLand;
class cJob07Custom14;
class cJob07Custom14Air;
class cJob07Custom14End;
class cJob07Custom14Land;
class cJob07Custom14Release;
class cJob07CustomBase;
class cJob10Custom02;
class cJob10Custom02Air;
class cStaminaDecList;
class uDDOModel;
class uHuman;

// Declarations
class cStaminaCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cStaminaCtrl : public MtObject
{
    friend class cHmMagicChantWalk;
    friend class cHumanActStaminaOutLand;
    friend class cHumanActStaminaRecover;
    friend class cHumanActWallClimb;
    friend class cHumanActWallClimbFastMove;
    friend class cHumanActWallClimbShrink;
    friend class cJob01Custom06;
    friend class cJob02Custom12;
    friend class cJob02Evasion00;
    friend class cJob05Custom11Shot;
    friend class cJob06BackStep;
    friend class cJob07Custom01UpthrustChop;
    friend class cJob07Custom03MajinStabEnd;
    friend class cJob07Custom05ColossalHelix;
    friend class cJob07Custom06MajinBreakCharge;
    friend class cJob07Custom06MajinBreakRelease;
    friend class cJob07Custom07DivineCounter00;
    friend class cJob07Custom07DivineCounter01;
    friend class cJob07Custom08AirStrike;
    friend class cJob07Custom09AttitudeOfFury;
    friend class cJob07Custom10WindmillSwordFinish;
    friend class cJob07Custom11PurificationBringerBegin;
    friend class cJob07Custom11PurificationBringerFinish;
    friend class cJob07Custom12CaelumMitte;
    friend class cJob07Custom12CaelumMitteJump;
    friend class cJob07Custom12CaelumMitteLand;
    friend class cJob07Custom14;
    friend class cJob07Custom14Air;
    friend class cJob07Custom14End;
    friend class cJob07Custom14Land;
    friend class cJob07Custom14Release;
    friend class cJob07CustomBase;
    friend class cJob10Custom02;
    friend class cJob10Custom02Air;
    friend class uHuman;
public:
    enum OVERRIDE_PRIO
    {
        PRIO_MIN = 0,
        PRIO_NORMAL = 1,
        PRIO_MAX = -1,
    };
public:
    class MyDTI;
    struct stOverRideParam;
    struct stProcParam;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stProcParam
    {
    public:
        stProcParam();
        bool convertFromSequence(uHuman& owner, cStaminaCtrl& stmnCtrl, const cContextPlayerInfo& context, u32 SeqIndex);
        bool convertFromExternalRequest(uHuman& owner, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context);
    public:
        f32 mStamina;  // offset: 0x0
        nStamina::VALUE_TYPE mVType;  // offset: 0x4
        nStamina::UPDATE_TYPE mUType;  // offset: 0x8
        nStamina::CONTINUATION_TYPE mCType;  // offset: 0xc
        u32 mStaminaType;  // offset: 0x10
    };
public:
    struct stOverRideParam
    {
    public:
        stOverRideParam();
        void clearRequest();
    public:
        bool mIsRequested;  // offset: 0x0
        cStaminaCtrl::stProcParam mProcParam;  // offset: 0x4
        cStaminaCtrl::OVERRIDE_PRIO mPriority;  // offset: 0x18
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
    cStaminaCtrl();
    virtual ~cStaminaCtrl();
    virtual void createProperty(MtPropertyList& proplist);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void update(uHuman& owner);
    void requestExternalUpdate(f32 stamina, nStamina::VALUE_TYPE vType, nStamina::UPDATE_TYPE uType, nStamina::CONTINUATION_TYPE cType, u32 staminaType, OVERRIDE_PRIO prio);
    void setSleepDecrease(bool sleep);
    void requestStopRecover();
    f32 getExtRecoveryRate() const;
    void setExtRecoveryRate(f32);
    void addExtRecoveryRate(f32);
    f32 getExtDecreaseRate() const;
    void setExtDecreaseRate(f32 rate);
    void addExtDecreaseRate(f32 rate);
    f32 calcStaminaTemporarily(uHuman& owner, f32 calcStamina, nStamina::VALUE_TYPE vType, nStamina::UPDATE_TYPE uType, nStamina::CONTINUATION_TYPE cType, u32 staminaType);
protected:
    bool decreaseStamina(uHuman& owner, f32& stamina, const stProcParam& procParam, const cContextPlayerInfo& context, f32 decreaseRate);
    bool decreaseStaminaSequence(uHuman& owner, f32& stamina, const stProcParam& procParam, const cContextPlayerInfo& context, f32 decreaseRate);
    bool recoveryStamina(uHuman& owner, f32& stamina, const stProcParam& procParam, const cContextPlayerInfo& context, f32 recoveryRate);
    bool recoveryStaminaSequence(uHuman& owner, f32& stamina, const stProcParam& procParam, const cContextPlayerInfo& context, f32 recoveryRate);
    cStaminaDecList* getStaminaDecList(const uHuman& owner, u32 work);
    bool checkUpdateThroughSequence(uHuman& owner);
    bool checkUpdateThroughReq(uHuman& owner, OVERRIDE_PRIO prio);
    void calcRateFromWeight(uHuman& owner, f32 weight, f32& recoveryRate, f32& decreaseRate);
private:
    void clearRequestParam();
public:
    void setOwner(uDDOModel* pOwner);
    void setJumpSTRecoverSlow();
private:
    nDDOUtility::cArray<stOverRideParam, 16> mRequestFluctuationList;  // offset: 0x8
    u32 mFocusIndex;  // offset: 0x1c8
    bool mSleepDecrease;  // offset: 0x1cc
    bool mSleepRecover;  // offset: 0x1cd
    f32 mJumpRecoverSlowTime;  // offset: 0x1d0
    bool mIsJumpRecoverSlow;  // offset: 0x1d4
    f32 mExtRecoveryRate;  // offset: 0x1d8
    f32 mExtDecreaseRate;  // offset: 0x1dc
    uDDOModel* mpOwner;  // offset: 0x1e0
public:
    static MyDTI DTI;
};

inline void* cStaminaCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cContextPlayerInfo.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../XFramework/sMain.h"

inline void cStaminaCtrl::addExtDecreaseRate(f32 rate) {
    mExtDecreaseRate += rate;
}

inline f32 cStaminaCtrl::getExtDecreaseRate() const {
    return mExtDecreaseRate;
}

inline void* cStaminaCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStaminaCtrl::DTI)->memAlloc(sz, align, ::cStaminaCtrl::DTI.getID());
}

inline void cStaminaCtrl::requestStopRecover() {
    mSleepRecover = true;
}

inline void cStaminaCtrl::setExtDecreaseRate(f32 rate) {
    mExtDecreaseRate = rate;
}

inline cStaminaCtrl::stOverRideParam::stOverRideParam() : mIsRequested(false), mPriority(PRIO_MIN) {
}

inline bool cStaminaCtrl::stProcParam::convertFromExternalRequest(uHuman& owner, const cStaminaCtrl::stProcParam& procParam, const cContextPlayerInfo& context) {
    f32 stamina = procParam.mStamina;
    mVType = procParam.mVType;
    mUType = procParam.mUType;
    mCType = procParam.mCType;
    mStaminaType = procParam.mStaminaType;
    if (mVType == nStamina::TYPE_RATE) {
        stamina = nDDOMath::clampValue(stamina, 0.0f, 1.0f) * context.getFinalMaxStamina();
    }
    if (mCType == nStamina::TYPE_ALWAYS) {
        stamina *= sMain::getInstance()->mDeltaTime;
    }
    mStamina = stamina;
    return true;
}

inline cStaminaCtrl::stProcParam::stProcParam() : mStamina(0.0f), mVType(nStamina::TYPE_REAL), mUType(nStamina::TYPE_DECREASE), mCType(nStamina::TYPE_ONE_TIME), mStaminaType(0) {
    // unproven
}

inline void cStaminaCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStaminaCtrl::DTI)->memFree(p_addr);
}
