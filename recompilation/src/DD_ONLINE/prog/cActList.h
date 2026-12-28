#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtDTI;
class cEmActAirShrink;
class cEmActAirShrinkBlow;
class cEmActAirSwayed;
class cEmActCatchStart;
class cEmActCrush;
class cEmActDamageBase;
class cEmActFallSwayed;
class cEmActFsmWait;
class cEmActJumpSwayed;
class cEmActRigid;
class cEmActRigidAir;
class cEmActRigidLanding;
class cEmActShrink;
class cHmActCatchFailed;
class cHmActCatchStart;
class cHmActCatchWait;
class cHmMagicChantCustomBegin;
class cHmMagicChantCustomShot;
class cHmMagicChantNormalBegin;
class cHumanActEm011040Summon;
class cHumanActEnemyClimbEnd;
class cHumanActFreeze;
class cHumanActSlipSlope;
class cHumanActSlipSlopeEnd;
class cHumanActWallClimbBase;
class cHumanActWallClimbBegin;
class cHumanActWallClimbBeginTop;
class cHumanActWallClimbFastMove;
class cJob01Custom06;
class cJob01Custom13CancelAttack;
class cJob02AttackAirL00;
class cJob02AttackAirS00;
class cJob02Custom12;
class cJob02WallJump;
class cJob02WallJumpPre;
class cJob03Custom13Atk;
class cJob05Custom05;
class cJob05Custom05_End;
class cJob05Custom13Attack;
class cJob07AttackAirL00;
class cJob07Custom02ShaftImpetus;
class cJob07Custom11PurificationBringerBegin;
class cJob07Custom11PurificationBringerFinish;
class cJob07Custom11PurificationBringerLoop;
class cJob08MyHeal;
class cJob09AirAttackS;
class cJob09Custom02Finish;
class cJob09Custom08Finish;
class cJob09Custom10ComAction;
class cJob09ReleaseAlchemy;
class cpActionManager;
class cpSlave;
class sGUIExt;

// Declarations
class cActList;
class cActNetParam;
class cActParam;

// Type aliases from DWARF
using f32 = float;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cActNetParam
{
    friend class cpSlave;
public:
    cActNetParam();
    cActNetParam(u8 interpolate, u8 msg, u8 periodic, u8 pri);
    const cActNetParam& operator=(const cActNetParam& src);
    u8 getInterpolateType() const;
    void setInterpolateType(u8 NewValue);
    u8 getMsg() const;
    void setMsg(u8 NewValue);
    u8 getPeriodic() const;
    void setPeriodic(u8 NewValue);
    u8 getPriority() const;
    void setPriority(u8 NewValue);
private:
    u8 mInterpolateType;  // offset: 0x0
    u8 mMsg;  // offset: 0x1
    u8 mPeriodic;  // offset: 0x2
    u8 mPriority;  // offset: 0x3
};

class cActParam
{
    friend class cEmActAirShrink;
    friend class cEmActAirShrinkBlow;
    friend class cEmActAirSwayed;
    friend class cEmActCatchStart;
    friend class cEmActCrush;
    friend class cEmActDamageBase;
    friend class cEmActFallSwayed;
    friend class cEmActFsmWait;
    friend class cEmActJumpSwayed;
    friend class cEmActRigid;
    friend class cEmActRigidAir;
    friend class cEmActRigidLanding;
    friend class cEmActShrink;
    friend class cHmActCatchFailed;
    friend class cHmActCatchStart;
    friend class cHmActCatchWait;
    friend class cHmMagicChantCustomBegin;
    friend class cHmMagicChantCustomShot;
    friend class cHmMagicChantNormalBegin;
    friend class cHumanActEm011040Summon;
    friend class cHumanActFreeze;
    friend class cHumanActSlipSlope;
    friend class cHumanActSlipSlopeEnd;
    friend class cHumanActWallClimbFastMove;
    friend class cJob01Custom06;
    friend class cJob02AttackAirL00;
    friend class cJob02AttackAirS00;
    friend class cJob02Custom12;
    friend class cJob02WallJump;
    friend class cJob02WallJumpPre;
    friend class cJob03Custom13Atk;
    friend class cJob05Custom05;
    friend class cJob05Custom05_End;
    friend class cJob05Custom13Attack;
    friend class cJob07AttackAirL00;
    friend class cJob07Custom02ShaftImpetus;
    friend class cJob07Custom11PurificationBringerBegin;
    friend class cJob07Custom11PurificationBringerFinish;
    friend class cJob07Custom11PurificationBringerLoop;
    friend class cJob08MyHeal;
    friend class cJob09AirAttackS;
    friend class cJob09Custom02Finish;
    friend class cJob09Custom08Finish;
    friend class cJob09Custom10ComAction;
    friend class cJob09ReleaseAlchemy;
    friend class cpActionManager;
    friend class sGUIExt;
public:
    cActParam();
    cActParam(u32 param0, u32 param1, u32 param2, u32 param3, f32 param4, f32 param5, f32 param6, f32 param7, u16 bitwork, u16 turnType, f32 rotSpeed);
    const cActParam& operator=(const cActParam& src);
    u32 getUParam0() const;
    u32 getUParam1() const;
    u32 getUParam2() const;
    u32 getUParam3() const;
    f32 getFParam0() const;
    f32 getFParam1() const;
    f32 getFParam2() const;
    f32 getFParam3() const;
    u32 getMotNo0() const;
    u32 getMotNo1() const;
    u32 getNextAction() const;
    u32 getDmDetailType() const;
    u32 getParam0() const;
    void setParam0(u32 NewValue);
    u32 getParam1() const;
    void setParam1(u32 NewValue);
    u32 getParam2() const;
    void setParam2(u32 NewValue);
    u32 getParam3() const;
    void setParam3(u32 NewValue);
    f32 getParam4() const;
    void setParam4(f32 NewValue);
    f32 getParam5() const;
    void setParam5(f32 NewValue);
    f32 getParam6() const;
    void setParam6(f32 NewValue);
    f32 getParam7() const;
    void setParam7(f32 NewValue);
    u16 getBitWork() const;
    void setBitWork(u16 NewValue);
    u16 getTurnType() const;
    void setTurnType(u16 NewValue);
    f32 getRotSpeed() const;
    void setRotSpeed(f32 NewValue);
private:
    u32 mParam0;  // offset: 0x0
    u32 mParam1;  // offset: 0x4
    u32 mParam2;  // offset: 0x8
    u32 mParam3;  // offset: 0xc
    f32 mParam4;  // offset: 0x10
    f32 mParam5;  // offset: 0x14
    f32 mParam6;  // offset: 0x18
    f32 mParam7;  // offset: 0x1c
    u16 mBitWork;  // offset: 0x20
    u16 mTurnType;  // offset: 0x22
    f32 mRotSpeed;  // offset: 0x24
};

class cActList
{
    friend class cHumanActEnemyClimbEnd;
    friend class cHumanActWallClimbBase;
    friend class cHumanActWallClimbBegin;
    friend class cHumanActWallClimbBeginTop;
    friend class cJob01Custom13CancelAttack;
public:
    cActList(const MtDTI* pDTI, u16 state, cActParam param, cActNetParam net_param);
    const MtDTI* getDtiPtr() const;
    void setDtiPtr(const MtDTI* NewValue);
    u32 getState() const;
    void setState(u32 NewValue);
private:
    const MtDTI* mpDTI;  // offset: 0x0
    u16 mState;  // offset: 0x8
public:
    cActParam mParam;  // offset: 0xc
    cActNetParam mNetParam;  // offset: 0x34
};

namespace nEnemy {
extern const cActList EnemyNormalActionList[133];
}

namespace nEnemy {
extern const cActList EnemyDamageActionList[124];
}

namespace nEnemy {
extern const cActList EnemyAttackActionList[166];
}

namespace nEnemy {
extern const cActList EnemyCaughtActionList[12];
}

inline const MtDTI* cActList::getDtiPtr() const {
    return this->mpDTI;
}

inline cActNetParam::cActNetParam() {
}

inline u32 cActParam::getUParam0() const {
    return this->mParam0;
}

inline u32 cActParam::getUParam1() const {
    return this->mParam1;
}

inline u32 cActParam::getUParam2() const {
    return this->mParam2;
}

inline u32 cActParam::getUParam3() const {
    return this->mParam3;
}

inline f32 cActParam::getFParam0() const {
    return this->mParam4;
}

inline f32 cActParam::getFParam1() const {
    return this->mParam5;
}

inline f32 cActParam::getFParam2() const {
    return this->mParam6;
}

inline u32 cActParam::getMotNo0() const {
    return this->mParam0;
}

inline u32 cActParam::getMotNo1() const {
    return this->mParam1;
}

inline u32 cActParam::getNextAction() const {
    return this->mParam3;
}

inline u32 cActParam::getParam0() const {
    return this->mParam0;
}

inline u32 cActParam::getParam1() const {
    return this->mParam1;
}

inline u32 cActParam::getParam2() const {
    return this->mParam2;
}

inline u16 cActParam::getTurnType() const {
    return this->mTurnType;
}

inline cActList::cActList(const MtDTI* pDTI, u16 state, cActParam param, cActNetParam net_param) {
    // unproven
    mpDTI = pDTI;
    mState = state;
    mParam = param;
    mNetParam = net_param;
}

inline u32 cActList::getState() const {
    return mState;
}

inline cActNetParam::cActNetParam(u8 interpolate, u8 msg, u8 periodic, u8 pri) : mInterpolateType(interpolate), mMsg(msg), mPeriodic(periodic), mPriority(pri) {
    // unproven
}

inline u8 cActNetParam::getMsg() const {
    return mMsg;
}

inline const cActNetParam& cActNetParam::operator=(const cActNetParam& src) {
    // unproven
    mInterpolateType = src.mInterpolateType;
    mMsg = src.mMsg;
    mPeriodic = src.mPeriodic;
    mPriority = src.mPriority;
    return *this;
}

inline cActParam::cActParam() : mParam0(0), mParam1(0), mParam2(0), mParam3(0), mParam4(0.0f), mParam5(0.0f), mParam6(0.0f), mParam7(0.0f), mBitWork(0), mTurnType(0), mRotSpeed(-1.0f) {
}

inline cActParam::cActParam(u32 param0, u32 param1, u32 param2, u32 param3, f32 param4, f32 param5, f32 param6, f32 param7, u16 bitwork, u16 turnType, f32 rotSpeed) : mParam0(param0), mParam1(param1), mParam2(param2), mParam3(param3), mParam4(param4), mParam5(param5), mParam6(param6), mParam7(param7), mBitWork(bitwork), mTurnType(turnType), mRotSpeed(rotSpeed) {
    // unproven
}

inline u16 cActParam::getBitWork() const {
    // unproven
    return this->mBitWork;
}

inline u32 cActParam::getDmDetailType() const {
    return static_cast<u32>(mParam4);
}

inline f32 cActParam::getFParam3() const {
    return getParam7();
}

inline u32 cActParam::getParam3() const {
    // unproven
    return mParam3;
}

inline f32 cActParam::getParam4() const {
    // unproven
    return mParam4;
}

inline f32 cActParam::getParam5() const {
    // unproven
    return mParam5;
}

inline f32 cActParam::getParam6() const {
    // unproven
    return mParam6;
}

inline f32 cActParam::getParam7() const {
    return mParam7;
}

inline f32 cActParam::getRotSpeed() const {
    return mRotSpeed;
}

inline const cActParam& cActParam::operator=(const cActParam& src) {
    // unproven
    mParam0 = src.mParam0;
    mParam1 = src.mParam1;
    mParam2 = src.mParam2;
    mParam3 = src.mParam3;
    mParam4 = src.mParam4;
    mParam5 = src.mParam5;
    mParam6 = src.mParam6;
    mParam7 = src.mParam7;
    mBitWork = src.mBitWork;
    mTurnType = src.mTurnType;
    mRotSpeed = src.mRotSpeed;
    return *this;
}
