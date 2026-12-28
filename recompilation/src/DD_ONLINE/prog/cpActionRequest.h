#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cAction;
class cBowAttackKick;
class cBowAttackKickAir;
class cBowAttackKickAirSecond;
class cEmActNmlTraceMove;
class cFSMUnit;
class cHmActBringOMJump;
class cHmActBringOMJumpLand;
class cHmActCatchFailed;
class cHmMagicChantCustomBegin;
class cHmMagicChantNormalBegin;
class cHumanActAltitudeFallLand;
class cHumanActBaphometEXMWarp;
class cHumanActBase;
class cHumanActCallWaitting;
class cHumanActDashJump;
class cHumanActDeathWarp;
class cHumanActDown;
class cHumanActDownDamage;
class cHumanActElectric;
class cHumanActEmotionLoopBegin;
class cHumanActEmotionMoving;
class cHumanActEmotionRabbitJumpJump;
class cHumanActEnemyClimbEnd;
class cHumanActEnemyClimbEndure;
class cHumanActEnemyClimbEndureEnd;
class cHumanActEnemyClimbShakeDamageL;
class cHumanActErosionLost;
class cHumanActFallDown;
class cHumanActFreeze;
class cHumanActGetOffLadder;
class cHumanActInjuredLoop;
class cHumanActInjuredLoopNext;
class cHumanActInjuredStart;
class cHumanActItemPickOutWait;
class cHumanActItemThrowPre;
class cHumanActJumpLadder;
class cHumanActLost;
class cHumanActSleep;
class cHumanActSlideLadderEnd;
class cHumanActStaminaOutLand;
class cHumanActStoneLost;
class cHumanActVerticalJump;
class cHumanActWallClimbFastMove;
class cHumanActWallClimbJump;
class cHumanActWallClimbShrink;
class cJob010Custom01AirStrike;
class cJob010Custom01MoreJump;
class cJob01AttackAirL00;
class cJob01AttackAirS;
class cJob01AttackS;
class cJob01ClimeEnemyAttackEnd;
class cJob01Custom07;
class cJob01Custom13End;
class cJob01Custom14AirStrike;
class cJob01GuardAirEnd;
class cJob02AttackAirL00;
class cJob02ClimeEnemyAttackEnd;
class cJob02Custom01_attack01;
class cJob02Custom03;
class cJob02Custom05JumpWire;
class cJob02Custom05JumpWireAir;
class cJob02Custom05WireThrowBase;
class cJob02Custom07_Jump;
class cJob02Custom09;
class cJob02Custom14_ZentyuBase;
class cJob02Custom14_ZentyuLoop;
class cJob02WireJumpHitKick;
class cJob02WireJumpHitLand;
class cJob02WireJumpThroughLand;
class cJob02WireThrowAir;
class cJob03ArrowReload;
class cJob03ClimbAttack;
class cJob03ClimbBase;
class cJob04AttackAirLEnd;
class cJob04CircleShiftBegin;
class cJob04PreAttackAirS;
class cJob04ShortChargeShot;
class cJob05AttackAirS;
class cJob05ClimbEnemyAttackEnd;
class cJob05ClimbEnemyAttackLoop;
class cJob05ClimbEnemyAttackStart;
class cJob05EelementEnchantAir;
class cJob05EelementEnchantAirPre;
class cJob05ElementChangeAirLoop;
class cJob05GCHateAttackPre;
class cJob05GuardAirEnd;
class cJob05GuardAirReaction;
class cJob06BackStep;
class cJob06ClimbEnemyAttack;
class cJob06ClimbEnemyAttackCancel;
class cJob06IceSpearShot;
class cJob06MeteorFallShot;
class cJob06PreClimbEnemyAttack;
class cJob07AttackAirL00;
class cJob07AttackAirS00;
class cJob07ClimbEnemyAttack;
class cJob07ClimbEnemyAttackEnd;
class cJob07Custom07DivineCounter00;
class cJob07Custom09AttitudeOfFury;
class cJob07Custom11PurificationBringerBegin;
class cJob07Custom12CaelumMitte;
class cJob07Custom12CaelumMitteJump;
class cJob07Custom13End;
class cJob08ClimbAttack;
class cJob08Custom12End;
class cJob09AirAttackS;
class cJob09AttackLClimbBase;
class cJob09Custom06AirPre;
class cJob09ReleaseAlchemyPre;
class cJob09SecondJump;
class cJob10ActCustom01;
class cJob10ActCustom01Jump;
class cJob10AirAttackL;
class cJob10AirAttackS;
class cJob10AirSupportActPre;
class cJob10ClimbAttack;
class cJob10ClimbAttackEnd;
class cJob10Custom02Air;
class cJob10Custom06FireClimb;
class cJob10Custom08Shot;
class cJob10Custom08ShotPre;
class cJob10SupportActPre;
class cJob5ElementAttackAir;
class cJob5ElementAttackAirPre;
class cJob5ElementAttackPre;
class cNetGameServer;
class cPlActWpnBow;
class cStateActEnemyClimb;
class cTalkStatePawnExpeditionSally;
class cpOmBase;
class cpOmBath;
class cpOmFell;
class cpOmLever;
class cpOmMine;
class cpOmOutPost;
class cpOmSpa;
class cpOmTreasureBox;
class cpPartnerPawn;
namespace nSessionManager { class cNetSessionManager; }
class sGUIExt;
class uCharacter;
class uDDOModel;
class uEm010820;
class uEm011400;
class uEm015010;
class uEmOm;
class uEnemy;
class uHuman;
class uHumanEnemy;
class uNpc;

// Declarations
class cpActionRequest;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cpActionRequest : public cpComponent
{
    friend class cAction;
    friend class cBowAttackKick;
    friend class cBowAttackKickAir;
    friend class cBowAttackKickAirSecond;
    friend class cEmActNmlTraceMove;
    friend class cFSMUnit;
    friend class cHmActBringOMJump;
    friend class cHmActBringOMJumpLand;
    friend class cHmActCatchFailed;
    friend class cHmMagicChantCustomBegin;
    friend class cHmMagicChantNormalBegin;
    friend class cHumanActAltitudeFallLand;
    friend class cHumanActBaphometEXMWarp;
    friend class cHumanActBase;
    friend class cHumanActCallWaitting;
    friend class cHumanActDashJump;
    friend class cHumanActDeathWarp;
    friend class cHumanActDown;
    friend class cHumanActDownDamage;
    friend class cHumanActElectric;
    friend class cHumanActEmotionLoopBegin;
    friend class cHumanActEmotionMoving;
    friend class cHumanActEmotionRabbitJumpJump;
    friend class cHumanActEnemyClimbEnd;
    friend class cHumanActEnemyClimbEndure;
    friend class cHumanActEnemyClimbEndureEnd;
    friend class cHumanActEnemyClimbShakeDamageL;
    friend class cHumanActErosionLost;
    friend class cHumanActFallDown;
    friend class cHumanActFreeze;
    friend class cHumanActGetOffLadder;
    friend class cHumanActInjuredLoop;
    friend class cHumanActInjuredLoopNext;
    friend class cHumanActInjuredStart;
    friend class cHumanActItemPickOutWait;
    friend class cHumanActItemThrowPre;
    friend class cHumanActJumpLadder;
    friend class cHumanActLost;
    friend class cHumanActSleep;
    friend class cHumanActSlideLadderEnd;
    friend class cHumanActStaminaOutLand;
    friend class cHumanActStoneLost;
    friend class cHumanActVerticalJump;
    friend class cHumanActWallClimbFastMove;
    friend class cHumanActWallClimbJump;
    friend class cHumanActWallClimbShrink;
    friend class cJob010Custom01AirStrike;
    friend class cJob010Custom01MoreJump;
    friend class cJob01AttackAirL00;
    friend class cJob01AttackAirS;
    friend class cJob01AttackS;
    friend class cJob01ClimeEnemyAttackEnd;
    friend class cJob01Custom07;
    friend class cJob01Custom13End;
    friend class cJob01Custom14AirStrike;
    friend class cJob01GuardAirEnd;
    friend class cJob02AttackAirL00;
    friend class cJob02ClimeEnemyAttackEnd;
    friend class cJob02Custom01_attack01;
    friend class cJob02Custom03;
    friend class cJob02Custom05JumpWire;
    friend class cJob02Custom05JumpWireAir;
    friend class cJob02Custom05WireThrowBase;
    friend class cJob02Custom07_Jump;
    friend class cJob02Custom09;
    friend class cJob02Custom14_ZentyuBase;
    friend class cJob02Custom14_ZentyuLoop;
    friend class cJob02WireJumpHitKick;
    friend class cJob02WireJumpHitLand;
    friend class cJob02WireJumpThroughLand;
    friend class cJob02WireThrowAir;
    friend class cJob03ArrowReload;
    friend class cJob03ClimbAttack;
    friend class cJob03ClimbBase;
    friend class cJob04AttackAirLEnd;
    friend class cJob04CircleShiftBegin;
    friend class cJob04PreAttackAirS;
    friend class cJob04ShortChargeShot;
    friend class cJob05AttackAirS;
    friend class cJob05ClimbEnemyAttackEnd;
    friend class cJob05ClimbEnemyAttackLoop;
    friend class cJob05ClimbEnemyAttackStart;
    friend class cJob05EelementEnchantAir;
    friend class cJob05EelementEnchantAirPre;
    friend class cJob05ElementChangeAirLoop;
    friend class cJob05GCHateAttackPre;
    friend class cJob05GuardAirEnd;
    friend class cJob05GuardAirReaction;
    friend class cJob06BackStep;
    friend class cJob06ClimbEnemyAttack;
    friend class cJob06ClimbEnemyAttackCancel;
    friend class cJob06IceSpearShot;
    friend class cJob06MeteorFallShot;
    friend class cJob06PreClimbEnemyAttack;
    friend class cJob07AttackAirL00;
    friend class cJob07AttackAirS00;
    friend class cJob07ClimbEnemyAttack;
    friend class cJob07ClimbEnemyAttackEnd;
    friend class cJob07Custom07DivineCounter00;
    friend class cJob07Custom09AttitudeOfFury;
    friend class cJob07Custom11PurificationBringerBegin;
    friend class cJob07Custom12CaelumMitte;
    friend class cJob07Custom12CaelumMitteJump;
    friend class cJob07Custom13End;
    friend class cJob08ClimbAttack;
    friend class cJob08Custom12End;
    friend class cJob09AirAttackS;
    friend class cJob09AttackLClimbBase;
    friend class cJob09Custom06AirPre;
    friend class cJob09ReleaseAlchemyPre;
    friend class cJob09SecondJump;
    friend class cJob10ActCustom01;
    friend class cJob10ActCustom01Jump;
    friend class cJob10AirAttackL;
    friend class cJob10AirAttackS;
    friend class cJob10AirSupportActPre;
    friend class cJob10ClimbAttack;
    friend class cJob10ClimbAttackEnd;
    friend class cJob10Custom02Air;
    friend class cJob10Custom06FireClimb;
    friend class cJob10Custom08Shot;
    friend class cJob10Custom08ShotPre;
    friend class cJob10SupportActPre;
    friend class cJob5ElementAttackAir;
    friend class cJob5ElementAttackAirPre;
    friend class cJob5ElementAttackPre;
    friend class cNetGameServer;
    friend class cPlActWpnBow;
    friend class cStateActEnemyClimb;
    friend class cTalkStatePawnExpeditionSally;
    friend class cpOmBase;
    friend class cpOmBath;
    friend class cpOmFell;
    friend class cpOmLever;
    friend class cpOmMine;
    friend class cpOmOutPost;
    friend class cpOmSpa;
    friend class cpOmTreasureBox;
    friend class cpPartnerPawn;
    friend class nSessionManager::cNetSessionManager;
    friend class sGUIExt;
    friend class uCharacter;
    friend class uDDOModel;
    friend class uEm010820;
    friend class uEm011400;
    friend class uEm015010;
    friend class uEmOm;
    friend class uEnemy;
    friend class uHuman;
    friend class uHumanEnemy;
    friend class uNpc;
public:
    enum SET_ACT_TYPE
    {
        RESULT_NONE = -1,
        RESULT_ACTION_REQ = 0,
        RESULT_FALL = 1,
        RESULT_END = 2,
        RESULT_LAND = 3,
        RESULT_DAMAGE = 4,
        RESULT_TOUCH = 5,
        RESULT_SHRINK = 6,
        RESULT_BLOW = 7,
        RESULT_GUARD = 8,
        RESULT_HIGH = 9,
        RESULT_NUM = 10,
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
    cpActionRequest();
    virtual ~cpActionRequest();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void updatePtr();  // vtable slot 9
    u32 callbackGetAutoAction();
    u32 callbackGetDamageAction();
    u32 callbackGetTouchAction();
    u32 callbackGetEndAction();
    u32 callbackGetRequestAction();
    u32 callbackGetHighPriorityAction();
    u32 getDamageAction();
    u32 getLandAction() const;
    void setEndAction(u32 ActNo);
    void setLandAction(u32 ActNo);
    void setFallAction(u32 ActNo);
    void setTouchAction(u32 ActNo);
    void setDamageAction(u32 ActNo);
    void setShrinkAction(u32 ActNo);
    void setBlowAction(u32 ActNo);
    void requestHighPriorityAction(u32 ActNo);
    void requestAction(u32 ActNo);
    void reqEndAction();
    void reqLandAction();
    void reqFallAction();
    void reqDamageAction();
    void reqTouchAction();
    void reqShrinkAction();
    void reqBlowAction();
    void requestArgAction(u32 ActNo, u32 uparam0, u32 uparam1, u32 uparam2, u32 uparam3, f32 fparam0, f32 fparam1, f32 fparam2, f32 fparam3);
    void setRequestActionNoSend(bool isSend);
    void reqEndActionNoSend(bool isSend);
    void reqLandActionNoSend(bool isSend = false);
    void reqFallActionNoSend(bool isSend = false);
    void reqDamageActionNoSend(bool);
    void reqTouchActionNoSend(bool);
    void reqShrinkActionNoSend(bool);
    void reqBlowActionNoSend(bool);
    SET_ACT_TYPE getSetActionType();
    bool isArgument();
    u32 getUparam(u32 no);
    f32 getFparam(u32 no);
    void clearReqestActionAll();
    void resetNoSendFlag();
    bool checkNoSendFlag();
public:
    uDDOModel* mpModel;  // offset: 0x50
private:
    u32 mFallAction;  // offset: 0x58
    u32 mEndAction;  // offset: 0x5c
    u32 mLandAction;  // offset: 0x60
    u32 mDamageAction;  // offset: 0x64
    u32 mTouchAction;  // offset: 0x68
    u32 mShrinkAction;  // offset: 0x6c
    u32 mBlowAction;  // offset: 0x70
    u32 mRequestActionReq;  // offset: 0x74
    u32 mFallActionReq;  // offset: 0x78
    u32 mEndActionReq;  // offset: 0x7c
    u32 mLandActionReq;  // offset: 0x80
    u32 mDamageActionReq;  // offset: 0x84
    u32 mTouchActionReq;  // offset: 0x88
    u32 mShrinkActionReq;  // offset: 0x8c
    u32 mBlowActionReq;  // offset: 0x90
    u32 mHighPriorityActionReq;  // offset: 0x94
    u32 mUparam0;  // offset: 0x98
    u32 mUparam1;  // offset: 0x9c
    u32 mUparam2;  // offset: 0xa0
    u32 mUparam3;  // offset: 0xa4
    f32 mFparam0;  // offset: 0xa8
    f32 mFparam1;  // offset: 0xac
    f32 mFparam2;  // offset: 0xb0
    f32 mFparam3;  // offset: 0xb4
    SET_ACT_TYPE mSetActionType;  // offset: 0xb8
    bool mRequestActionNoSend;  // offset: 0xbc
    bool mFallActionNoSend;  // offset: 0xbd
    bool mEndActionNoSend;  // offset: 0xbe
    bool mLandActionNoSend;  // offset: 0xbf
    bool mDamageActionNoSend;  // offset: 0xc0
    bool mTouchActionNoSend;  // offset: 0xc1
    bool mShrinkActionNoSend;  // offset: 0xc2
    bool mBlowActionNoSend;  // offset: 0xc3
    bool mIsArgument;  // offset: 0xc4
public:
    static MyDTI DTI;
};

inline void* cpActionRequest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cpActionRequest::getDamageAction() {
    return this->mDamageAction;
}

inline u32 cpActionRequest::getLandAction() const {
    return this->mLandAction;
}

inline void cpActionRequest::setShrinkAction(u32 ActNo) {
    this->mShrinkAction = ActNo;
}

inline void cpActionRequest::setBlowAction(u32 ActNo) {
    this->mBlowAction = ActNo;
}

inline void cpActionRequest::reqLandAction() {
    this->mLandActionReq = this->mLandAction;
}

inline void cpActionRequest::reqShrinkAction() {
    this->mShrinkActionReq = this->mShrinkAction;
}

inline void cpActionRequest::reqBlowAction() {
    this->mBlowActionReq = this->mBlowAction;
}

inline void cpActionRequest::reqLandActionNoSend(bool isSend) {
    this->mLandActionNoSend = false;
}

inline void cpActionRequest::reqFallActionNoSend(bool isSend) {
    this->mFallActionNoSend = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cpActionRequest::reqDamageAction() {
    mDamageActionReq = mDamageAction;
}

inline void cpActionRequest::reqEndAction() {
    mEndActionReq = mEndAction;
}

inline void cpActionRequest::reqFallAction() {
    mFallActionReq = mFallAction;
}

inline void cpActionRequest::reqTouchAction() {
    // unproven
    mTouchActionReq = mTouchAction;
}

inline void cpActionRequest::requestAction(u32 ActNo) {
    mRequestActionReq = ActNo;
}

inline void cpActionRequest::requestArgAction(u32 ActNo, u32 uparam0, u32 uparam1, u32 uparam2, u32 uparam3, f32 fparam0, f32 fparam1, f32 fparam2, f32 fparam3) {
    mRequestActionReq = ActNo;
    mIsArgument = true;
    mUparam0 = uparam0;
    mUparam1 = uparam1;
    mUparam2 = uparam2;
    mUparam3 = uparam3;
    mFparam0 = fparam0;
    mFparam1 = fparam1;
    mFparam2 = fparam2;
    mFparam3 = fparam3;
}

inline void cpActionRequest::setDamageAction(u32 ActNo) {
    mDamageAction = ActNo;
}

inline void cpActionRequest::setEndAction(u32 ActNo) {
    mEndAction = ActNo;
}

inline void cpActionRequest::setFallAction(u32 ActNo) {
    mFallAction = ActNo;
}

inline void cpActionRequest::setLandAction(u32 ActNo) {
    this->mLandAction = ActNo;
}

inline void cpActionRequest::setRequestActionNoSend(bool isSend) {
    mRequestActionNoSend = isSend;
}

inline void cpActionRequest::setTouchAction(u32 ActNo) {
    // unproven
    mTouchAction = ActNo;
}

inline MtAllocator* cpActionRequest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpActionRequest::DTI);
}

inline void cpActionRequest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpActionRequest::DTI)->memFree(p_addr);
}
