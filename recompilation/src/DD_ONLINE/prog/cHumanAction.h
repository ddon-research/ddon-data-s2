#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cAction.h"
#include "cJumpParamCtrl.h"
#include "cpInput.h"
#include "../../generated/shared/nHuman.h"
#include "nNpc.h"
#include "nShlBase.h"
#include "../../XFramework/uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtQuaternion;
class MtVector3;
class cActParam;
class cHmFreeMagic;
class cHmMagicChantNormalPreShot;
class cHmMagicChantWalk;
class cJob02WireJumpBase;
class cJob06IceSpearChargeShotSpear;
class cJob06IceSpearMode;
class cJob06ProminentSphereBegin;
class cJumpParamCtrl;
class cpFsmCtrl;
namespace nNpc { struct tActTurnParam; }
class uDDOModel;
class uHuman;
class uModel;

// Declarations
class cHumanActAirCatchLadder;
class cHumanActAltitudeFall;
class cHumanActAltitudeFallLand;
class cHumanActAutoRunBase;
class cHumanActBaphometEXMWarp;
class cHumanActBaphometEXMWarpEnd;
class cHumanActBase;
class cHumanActBlow;
class cHumanActBlowLanding;
class cHumanActBowAttackBase;
class cHumanActBowAttackEnd;
class cHumanActBowAttackMove;
class cHumanActBowAttackWait;
class cHumanActCallWaitting;
class cHumanActCallWaittingEnd;
class cHumanActCatapult;
class cHumanActCatapultJump;
class cHumanActCatchBase;
class cHumanActCatchLadder;
class cHumanActCaughtBase;
class cHumanActChangeBattleMode;
class cHumanActChangeBattleModeAir;
class cHumanActClimbLadder;
class cHumanActClutched;
class cHumanActCommonLand;
class cHumanActCustomSkillChange;
class cHumanActDash;
class cHumanActDashJump;
class cHumanActDashLand;
class cHumanActDashStop;
class cHumanActDashTurn;
class cHumanActDead;
class cHumanActDeathWarp;
class cHumanActDisconnectRecover;
class cHumanActDisconnectWait;
class cHumanActDown;
class cHumanActDownDamage;
class cHumanActEarthQuake;
class cHumanActElectric;
class cHumanActElectricRecovery;
class cHumanActEmotion;
class cHumanActEmotionBase;
class cHumanActEmotionLoop;
class cHumanActEmotionLoopBegin;
class cHumanActEmotionLoopEnd;
class cHumanActEmotionLoopEndManual;
class cHumanActEmotionLoopEndNoIK;
class cHumanActEmotionMoving;
class cHumanActEmotionRabbitJump;
class cHumanActEmotionRabbitJumpEnd;
class cHumanActEmotionRabbitJumpJump;
class cHumanActErosionLost;
class cHumanActErosionRescue;
class cHumanActFall;
class cHumanActFallDown;
class cHumanActFastClimb;
class cHumanActFootwork;
class cHumanActFreeze;
class cHumanActFreezeRecovery;
class cHumanActGetOffLadder;
class cHumanActGetOffLadderSummit;
class cHumanActGraspedLoop;
class cHumanActHomingAutoRun;
class cHumanActHugeble;
class cHumanActHumitodomari;
class cHumanActInjuredLoop;
class cHumanActInjuredLoopNext;
class cHumanActInjuredRecover;
class cHumanActInjuredStart;
class cHumanActItemFinish;
class cHumanActItemPickOut;
class cHumanActItemPickOutWait;
class cHumanActItemThrow;
class cHumanActItemThrowPre;
class cHumanActJob09FrightBoardJump;
class cHumanActJump;
class cHumanActJumpLadder;
class cHumanActLost;
class cHumanActLostEnd;
class cHumanActMotionPlay;
class cHumanActNpcTalk;
class cHumanActNpcTurn;
class cHumanActOcdRescue;
class cHumanActOnsenIn;
class cHumanActPawnFollowWarp;
class cHumanActPawnPartyIn;
class cHumanActPawnTalk;
class cHumanActPutLever;
class cHumanActReceiveErosionRescue;
class cHumanActReceiveErosionRescueEnd;
class cHumanActRescue;
class cHumanActRescueEnd;
class cHumanActRun;
class cHumanActSetMotion;
class cHumanActSetNpcMotMyRoom;
class cHumanActSetNpcMotion;
class cHumanActShrink;
class cHumanActShrinkAir;
class cHumanActShrinkBase;
class cHumanActShrinkLadder;
class cHumanActShrinkLanding;
class cHumanActSitChairBegin;
class cHumanActSitChairSuccess;
class cHumanActSleep;
class cHumanActSlideLadder;
class cHumanActSlideLadderEnd;
class cHumanActSlipSlope;
class cHumanActSlipSlopeEnd;
class cHumanActSpread;
class cHumanActSpreadRecovery;
class cHumanActStaminaOutLand;
class cHumanActStaminaOutWalk;
class cHumanActStaminaRecover;
class cHumanActStaminaRefresh;
class cHumanActStaminaRescue;
class cHumanActStone;
class cHumanActStoneLost;
class cHumanActStoneRecovery;
class cHumanActStraightAutoRun;
class cHumanActStun;
class cHumanActStunRecovery;
class cHumanActTouchAct;
class cHumanActTouchActBase;
class cHumanActTouchActLoop;
class cHumanActUkemi;
class cHumanActVerticalJump;
class cHumanActWakeUp;
class cHumanActWalk;
class cHumanActWallStop;
class cHumanActWarpBegin;
class cHumanActWarpEnd;
class cHumanActWeatherForecast;
class cHumanBathtubAction;
class cHumanBedAction;
class cHumanCustomBase;
class cHumanCustomDodgeAfterBase;
class cHumanCustomDodgeBeforeBase;
class cHumanPickUp;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

namespace nHumanActUtility {

    u32 getSequenceCountNum(uHuman& human, u32 bit, MOT_TYPE blend, u32 seqPage);
    f32 getAttackAngleY(uHuman& human, f32 range);
    f32 getAttackAngleY2(uHuman& human, f32 range);
    f32 getAttackAngleY3(uHuman& human, f32 range);
    f32 getAttackAngleY4(uHuman& human, f32 range);
    bool reqSetSynchronizeEffect(uHuman* pHuman, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset);
    bool reqSetSynchronizeEffectToTarget(uHuman* pHuman, uDDOModel* pTarget, u32 epvType, u64 syncFlag, u32 endType, s32 indexNo, s32 elementNo, s32 JointNo, const MtVector3& offset);
    void reqOnSyncFlag(uHuman* pHuman, u64 syncFlag);
    void requestOnTutorialFlg(s32 questTarget);
    void setInvincibleTime(uHuman& human, f32 time, bool isApplyAbility);
    cpInput::unBtnInfo getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    cpInput::unBtnInfo getRendaCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    bool searchMyShlFromShlID(uDDOModel& mod, nShlBase::SHL_ID id);
    bool cheakSequence(uHuman& human, u32 bit, u32 seqPage, MOT_TYPE s);
    bool judgeDirLorR(const MtVector3& v1, const MtVector3& v2);
    f32 getSequenceCountFrame(uHuman& human, u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage);
    cpInput::unBtnInfo getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    f32 getSequenceCountFrame(u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage, uHuman* pHuman);
    void setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman);
    void resetCstmResource(uHuman* pHuman);
    void staminaRequestExternalUpdate(u32 bank, s32 index, bool isDeltaTime, u32 skillLv, uHuman* pHuman);
    u32 getActionNo(uDDOModel& mod);

}  // namespace nHumanActUtility

class cHumanActBase : public cAction
{
    friend class cHmFreeMagic;
    friend class cHmMagicChantNormalPreShot;
    friend class cHmMagicChantWalk;
    friend class cJob02WireJumpBase;
    friend class cJob06IceSpearChargeShotSpear;
    friend class cJob06IceSpearMode;
    friend class cJob06ProminentSphereBegin;
public:
    enum
    {
        UPDATE_VELOCITY_NONE = 0,
        UPDATE_VELOCITY_UPDATE = 1,
        UPDATE_VELOCITY_NO_SPD = 2,
        UPDATE_QUAT_CAM_DIR = 4,
        UPDATE_VELOCITY_CAM_DIR = 8,
        UPDATE_VELOCITY_NUM = 9,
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
    cHumanActBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    nHuman::HM_SKILL_LV getSkillLevel() const;
    void setSkillLevel(nHuman::HM_SKILL_LV lv);
protected:
    bool updateFinalQuat();
    bool updateFinalQuatAndVelocity(f32 velocityRate, u32 type);
    void changeJobCommonMotion(u32& motNo);
    void getCustomSkillIDAndLevelFromActNo(u32 ActionNo);
    void getCustomSkillIDAndLevelFromActNo_PreInit(u32 ActionNo);
    bool checkActParamBit(nHuman::HM_ACTPARAM_BIT bit);
    bool isCustomSKillBuildUp() const;
    void actionWorkFlag_On();
    void actionWorkFlag_Off();
    bool isActionWorkFlag_On() const;
    void setEndActNoSendOcdBadStatus();
private:
    void clearActionWorkFlag();
public:
    nHuman::CUSTOM_SKILL_ENUM getActCustomSkillId() const;
protected:
    uHuman* mpHuman;  // offset: 0x28
    const cActParam* mpParam;  // offset: 0x30
    nHuman::HM_SKILL_LV mSkillLv;  // offset: 0x38
    nHuman::CUSTOM_SKILL_ENUM mCustomSkillID;  // offset: 0x3c
    bool mIsBeforeActDrawingSword;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cHumanActBlow : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    u32 getBlowType(u32 actNo);
private:
    u32 mBlowBeginMotNo;  // offset: 0x44
    u32 mBlowLoopMotNo;  // offset: 0x48
    bool mIsLandType;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cHumanActBlowLanding : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActBowAttackBase : public cHumanActBase
{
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
protected:
    void requestArrowShell();
public:
    static MyDTI DTI;
};

class cHumanActBowAttackEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActBowAttackMove : public cHumanActBowAttackBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActBowAttackWait : public cHumanActBowAttackBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActCallWaitting : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTimer;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActCallWaittingEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    f32 mTimer;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActCatapult : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    u32 mBaseMotNo;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActCatapultJump : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    MtMatrix mCollMatrix;  // offset: 0x50
    bool mIsCollActive;  // offset: 0x90
    f32 mJumpInitSpeed;  // offset: 0x94
    f32 mInterTime;  // offset: 0x98
public:
    static MyDTI DTI;
};

class cHumanActCatchBase : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActCatchLadder : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    MtVector3 mTargetPos;  // offset: 0x50
    MtVector3 mMoveVec;  // offset: 0x60
    f32 mCnt;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cHumanActCaughtBase : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActChangeBattleMode : public cHumanActBase
{
public:
    enum MOT_TBL_TYPE
    {
        TBL_TYPE_WAIT = 0,
        TBL_TYPE_WALK = 1,
        TBL_TYPE_RUN = 2,
        TBL_TYPE_BLEND = 3,
        TBL_TYPE_NUM = 4,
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTransLimitFrame;  // offset: 0x44
    u32 mPhase;  // offset: 0x48
    f32 mBlendEndHokan;  // offset: 0x4c
public:
    static MyDTI DTI;
private:
    static const u32 mMotNoTbl[2][4];
};

class cHumanActChangeBattleModeAir : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    f32 mTransLimitFrame;  // offset: 0x50
    u32 mPhase;  // offset: 0x54
    f32 mBlendEndHokan;  // offset: 0x58
public:
    static MyDTI DTI;
private:
    static const u32 mMotNoTbl[2];
};

class cHumanActClimbLadder : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool cheakTopLeg();
private:
    MtVector3 mLadderTopPos;  // offset: 0x50
    bool mMoving;  // offset: 0x60
    bool mDir;  // offset: 0x61
    bool mOnce;  // offset: 0x62
    f32 hosei_right;  // offset: 0x64
    f32 hosei_left;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cHumanActClutched : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActCommonLand : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsCanDash;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHumanActCustomSkillChange : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mRecoverCommandTbl;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHumanActDash : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mMotSpeedMagnification;  // offset: 0x44
    f32 needRad;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActDashJump : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
private:
    bool mIsCanDash;  // offset: 0x50
    s16 mNeutralCount;  // offset: 0x52
public:
    static MyDTI DTI;
};

class cHumanActDashLand : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsCanDash;  // offset: 0x41
    bool mIsGoTurn;  // offset: 0x42
    s16 mNeutralCount;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActDashStop : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mAngle;  // offset: 0x44
    bool mdir;  // offset: 0x48
    bool mIsCanDash;  // offset: 0x49
    f32 mNeedRad;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cHumanActDashTurn : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsStartTurn;  // offset: 0x41
    bool mIsCanDash;  // offset: 0x42
    f32 mTargetAngle;  // offset: 0x44
    f32 mMoveAngle;  // offset: 0x48
    f32 mNowAngle;  // offset: 0x4c
    f32 mFrameCount;  // offset: 0x50
    MtVector3 mFirstVector;  // offset: 0x60
    f32 mNowSpeed;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cHumanActDead : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    u32 mDrawMode;  // offset: 0x44
    f32 mTimer;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActDeathWarp : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void fallInit();
private:
    f32 maxSpeed;  // offset: 0x44
    f32 addSpeed;  // offset: 0x48
    MtVector3 nowSpeed;  // offset: 0x50
    u32 mMode;  // offset: 0x60
    u32 frameCount;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cHumanActDisconnectRecover : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActDisconnectWait : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
public:
    bool mIsOnce;  // offset: 0x41
    static MyDTI DTI;
};

class cHumanActDown : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mDownTimer;  // offset: 0x44
    u32 mDrawMode;  // offset: 0x48
    f32 mTimer;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cHumanActDownDamage : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActEarthQuake : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActElectric : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActElectricRecovery : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionBase : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    virtual void setEmotionFingerMot();  // vtable slot 18
protected:
    f32 mIntervalTime;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoop : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoopBegin : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoopEnd : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoopEndManual : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionLoopEndNoIK : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionMoving : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsMove;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActEmotionRabbitJump : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    bool isCanJump();
private:
    bool mISCanJump;  // offset: 0x48
    bool mIsBeginCharge;  // offset: 0x49
    bool mIsCalledSe;  // offset: 0x4a
public:
    static MyDTI DTI;
};

class cHumanActEmotionRabbitJumpEnd : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActEmotionRabbitJumpJump : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsBeginJump;  // offset: 0x50
    bool mIsEndJump;  // offset: 0x51
    bool mIsFailed;  // offset: 0x52
public:
    static MyDTI DTI;
};

class cHumanActErosionLost : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTimer;  // offset: 0x44
    u32 mDrawMode;  // offset: 0x48
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
    bool mIsAir;  // offset: 0x58
    bool mIsLoadCustomMot;  // offset: 0x59
    bool mIsSetUpMot;  // offset: 0x5a
public:
    static MyDTI DTI;
};

class cHumanActFall : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsCanDash;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cHumanActFallDown : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActFastClimb : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    bool mIsUp;  // offset: 0x41
    static MyDTI DTI;
};

class cHumanActFootwork : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsRight;  // offset: 0x41
    f32 mFootWorkTime;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActFreeze : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsAir;  // offset: 0x50
    bool mIsDown;  // offset: 0x51
    bool mIsSetUpMot;  // offset: 0x52
    bool mIsLoadCustomMot;  // offset: 0x53
public:
    static MyDTI DTI;
};

class cHumanActFreezeRecovery : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsAir;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHumanActGetOffLadder : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActGetOffLadderSummit : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsChangeKey;  // offset: 0x41
    bool mIsFirstGravi;  // offset: 0x42
    bool mIsOFFSBC;  // offset: 0x43
    MtVector3 mTargetPos;  // offset: 0x50
    f32 mMoveMent;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cHumanActGraspedLoop : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActHugeble : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsHugeble;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHumanActHumitodomari : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActInjuredLoop : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActInjuredLoopNext : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActInjuredRecover : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTimer;  // offset: 0x44
    f32 mShlTimer;  // offset: 0x48
    bool mIsOnce;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cHumanActInjuredStart : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActItemFinish : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActItemPickOut : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActItemPickOutWait : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    void checkThrowItem();
public:
    static MyDTI DTI;
};

class cHumanActItemThrow : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActItemThrowPre : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActJob09FrightBoardJump : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mAirAction;  // offset: 0x50
    nHuman::HM_SKILL_LV mFrightBoardLv;  // offset: 0x54
    bool mIsCanDash;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cHumanActJump : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsVerticalJump;  // offset: 0x50
    nHuman::MOT_NO mBeginMotNo;  // offset: 0x54
    nHuman::MOT_NO mLoopMotNo;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cHumanActJumpLadder : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    static MyDTI DTI;
};

class cHumanActLost : public cHumanActBase
{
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
    cHumanActLost();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsNeedChangeMotion;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHumanActLostEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    f32 mTimer;  // offset: 0x44
    f32 mDeadEffectTimer;  // offset: 0x48
    bool mIsNeedChangeMotion;  // offset: 0x4c
    bool mIsStoneHumanEnemy;  // offset: 0x4d
    static MyDTI DTI;
};

class cHumanActMotionPlay : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActNpcTalk : public cHumanActBase
{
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
    void moveTurn_TurnInit();
    void moveTurn_TurnWait();
    void moveTurn_TurnEnd();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    nNpc::tActTurnParam mParam;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActNpcTurn : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsTurnOnly;  // offset: 0x41
    f32 mBaseAngle;  // offset: 0x44
    f32 mTargetAngle;  // offset: 0x48
    f32 mTimer;  // offset: 0x4c
    f32 mTimeMax;  // offset: 0x50
    MtVector3 mTargetPos;  // offset: 0x60
    MtVector3 mBasePos;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cHumanActPawnFollowWarp : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActPawnPartyIn : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    bool mVisible;  // offset: 0x41
    static MyDTI DTI;
};

class cHumanActPawnTalk : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActReceiveErosionRescue : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActReceiveErosionRescueEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActRescue : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void progRescueSucceed();
    void checkSendMsgProc();
    bool checkStopRescue();
private:
    bool mIsRight;  // offset: 0x41
    f32 mMsgSendInterval;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActRescueEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActRun : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsRight;  // offset: 0x41
    bool mIsOldHura;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cHumanActSetMotion : public cHumanActBase
{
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
protected:
    cpFsmCtrl* getFsmCtrl() const;
    u32 getMotNo() const;
    u32 getMotAttr() const;
    u32 getFsmAttr() const;
    f32 getHokanFrame() const;
    f32 getStartFrame() const;
    f32 getEndFrame() const;
    f32 getMotSpeed() const;
public:
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    void setupMotParam();
    bool checkMotEnd();
public:
    static MyDTI DTI;
};

class cHumanActSetNpcMotMyRoom : public cHumanActBase
{
public:
    enum
    {
        SEQ_DISP_ITEM = 18,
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
    u32 getMotionNo() const;
    u32 getNoHokan() const;
    u32 getIndex() const;
    u32 getEmotion() const;
    s32 getPlayMotNo() const;
    s32 getMotIndex() const;
    void setNextMotion();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsCancel;  // offset: 0x41
    bool mIsLoop;  // offset: 0x42
    s32 mNextNPCMotIndex;  // offset: 0x44
    s32 mCancelNPCMotIndex;  // offset: 0x48
    s32 mNPCMotIndex;  // offset: 0x4c
    f32 mNPCMotTimer;  // offset: 0x50
    u32 mMotNo;  // offset: 0x54
    u8 mSex;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cHumanActSetNpcMotion : public cHumanActBase
{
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
    u32 getCategory() const;
    u32 getMotionNo() const;
    u32 getNoHokan() const;
    s32 getMotIndex() const;
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    s32 mNextNPCMotIndex;  // offset: 0x44
    s32 mNPCMotIndex;  // offset: 0x48
    f32 mNPCMotTimer;  // offset: 0x4c
    MtVector3 mInitPos;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cHumanActShrinkBase : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    u32 getShrinkType(u32 actNo);
public:
    static MyDTI DTI;
};

class cHumanActShrinkLadder : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    bool mIsClimb;  // offset: 0x41
    MtVector3 mLastPos;  // offset: 0x50
    static MyDTI DTI;
};

class cHumanActShrinkLanding : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActSleep : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActSlideLadder : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    static MyDTI DTI;
};

class cHumanActSlideLadderEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActSlipSlope : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
private:
    MtVector3 mVel;  // offset: 0x50
    MtVector3 mAcc;  // offset: 0x60
    MtQuaternion mOrgQuat;  // offset: 0x70
    MtQuaternion mDstQuat;  // offset: 0x80
    f32 mLowestPosY;  // offset: 0x90
    f32 mLowestPosYCount;  // offset: 0x94
    u32 mAjpSpeedIndex;  // offset: 0x98
    u32 mAjpAccelIndex;  // offset: 0x9c
    u32 mAjpSpeedMaxIndex;  // offset: 0xa0
    u32 mAjpAdjustMoveIndex;  // offset: 0xa4
public:
    static MyDTI DTI;
};

class cHumanActSlipSlopeEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    MtVector3 mVel;  // offset: 0x50
    u32 mAjpDamping;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cHumanActSpread : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActSpreadRecovery : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActStaminaOutLand : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTime;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActStaminaOutWalk : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mOutTimer;  // offset: 0x44
    f32 mSpeed;  // offset: 0x48
    f32 mFinalSpeed;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cHumanActStaminaRecover : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActStaminaRefresh : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTime;  // offset: 0x44
    bool mFlgUseStaminaItem;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActStone : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActStoneLost : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    f32 mTimer;  // offset: 0x44
    u32 mDrawMode;  // offset: 0x48
    static MyDTI DTI;
};

class cHumanActStoneRecovery : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActStun : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActStunRecovery : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActTouchActBase : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void final();  // vtable slot 9
    void endItemMode(bool& isRecoverKey);
protected:
    bool mIsItemEndMode;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHumanActTouchActLoop : public cHumanActTouchActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsRecoverKey;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cHumanActUkemi : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActVerticalJump : public cHumanActJump
{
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
    virtual void init();  // vtable slot 7
public:
    static MyDTI DTI;
};

class cHumanActWakeUp : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActWalk : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsRight;  // offset: 0x41
    bool mIsOldHura;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cHumanActWallStop : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActWarpBegin : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsVisi;  // offset: 0x41
    bool mIsRecoverKey;  // offset: 0x42
    u32 mMode;  // offset: 0x44
    s32 mEndTimer;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActWarpEnd : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActWeatherForecast : public cHumanActTouchActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanBathtubAction : public cHumanActTouchActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsChapChap;  // offset: 0x42
    MtVector3 mWalkMovePoint;  // offset: 0x50
    MtVector3 mMovePoint;  // offset: 0x60
    MtVector3 mMovePointChap;  // offset: 0x70
    MtVector3 StartPoint;  // offset: 0x80
    s32 mNowCount;  // offset: 0x90
    u32 mType;  // offset: 0x94
public:
    static MyDTI DTI;
};

class cHumanBedAction : public cHumanActTouchActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    MtVector3 mWalkMovePoint;  // offset: 0x50
    MtVector3 mMovePoint;  // offset: 0x60
    MtVector3 StartPoint;  // offset: 0x70
    s32 mNowCount;  // offset: 0x80
    u32 mType;  // offset: 0x84
public:
    static MyDTI DTI;
};

class cHumanCustomBase : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    cpInput::unBtnInfo getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID);
    cpInput::unBtnInfo getSpecifiedCustomBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID);
    f32 getSequenceCountFrame(u32 seqCnt, u32 bit, MOT_TYPE blend, u32 seqPage);
    void setCstmResource(nHuman::CUSTOM_SKILL_ENUM skillID);
    void resetCstmResource();
    void staminaRequestExternalUpdate(u32 bank, s32 index, bool isDeltaTime);
public:
    static MyDTI DTI;
};

class cHumanCustomDodgeAfterBase : public cHumanCustomBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanCustomDodgeBeforeBase : public cHumanCustomBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
public:
    static MyDTI DTI;
};

class cHumanPickUp : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mWaitCount;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cHumanActAirCatchLadder : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    MtVector3 mTargetPos;  // offset: 0x50
    MtVector3 mMoveVec;  // offset: 0x60
    f32 mCnt;  // offset: 0x70
    static MyDTI DTI;
};

class cHumanActAltitudeFall : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mIsBlow;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHumanActAltitudeFallLand : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActAutoRunBase : public cHumanActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
protected:
    bool checkCancelAutoRun();
    void checkMotion();
    void checkMoveSpeed(f32& speed);
    void setWaitMotion();
public:
    static MyDTI DTI;
};

class cHumanActBaphometEXMWarp : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsAir;  // offset: 0x50
    f32 mPrepareTimer;  // offset: 0x54
    u32 mDrawMode;  // offset: 0x58
    bool mIsAlreadyNoCommand;  // offset: 0x5c
public:
    static MyDTI DTI;
};

class cHumanActBaphometEXMWarpEnd : public cHumanActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActEmotion : public cHumanActEmotionBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActErosionRescue : public cHumanActTouchActBase
{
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
    cHumanActErosionRescue();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool checkScrPos();
    bool checkRescueEnd();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
private:
    f32 mWaitFrame;  // offset: 0x44
    f32 mNowCount;  // offset: 0x48
    MtVector3 mMovePoint;  // offset: 0x50
    MtVector3 StartPoint;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cHumanActHomingAutoRun : public cHumanActAutoRunBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
protected:
    void updateTargetPos();
protected:
    MtVector3 mTargetPos;  // offset: 0x50
    bool mIsMove;  // offset: 0x60
    f32 mResumeDistance;  // offset: 0x64
    f32 mStopDistance;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cHumanActOcdRescue : public cHumanActTouchActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mIsSquat;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cHumanActOnsenIn : public cHumanActTouchActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActPutLever : public cHumanActTouchActBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    MtVector3 mMovePoint;  // offset: 0x50
    bool mIsLeft;  // offset: 0x60
    f32 mTimer;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cHumanActShrink : public cHumanActShrinkBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsLand;  // offset: 0x41
    bool mIsAir;  // offset: 0x42
    bool mIsClimb;  // offset: 0x43
    MtVector3 mMax;  // offset: 0x50
    f32 mAccelXZ;  // offset: 0x60
    f32 mSlowTimer;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cHumanActShrinkAir : public cHumanActShrinkBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHumanActSitChairBegin : public cHumanActTouchActBase
{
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
    cHumanActSitChairBegin();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    MtVector3 mMovePoint;  // offset: 0x50
    f32 mTimer;  // offset: 0x60
    f32 mSitStartPosY;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cHumanActStaminaRescue : public cHumanActTouchActBase
{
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mIsSquat;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cHumanActStraightAutoRun : public cHumanActAutoRunBase
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cHumanActTouchAct : public cHumanActTouchActBase
{
    friend class cHumanActSitChairSuccess;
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void judgeVisibleItem();
private:
    uModel* mpModItem;  // offset: 0x48
    bool mIsHvaeItem;  // offset: 0x50
    bool mIsItemVisi;  // offset: 0x51
    bool mIsRecoverKey;  // offset: 0x52
    f32 mChairEndY;  // offset: 0x54
public:
    static MyDTI DTI;
};

class cHumanActSitChairSuccess : public cHumanActTouchAct
{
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    f32 mSitStartPosY;  // offset: 0x58
    static MyDTI DTI;
};

inline void* cHumanActAirCatchLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActAltitudeFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActAltitudeFallLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActAutoRunBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBaphometEXMWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBaphometEXMWarpEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHumanActBase::cHumanActBase() {
    this->mpParam = nullptr;
    this->mpHuman = nullptr;
    this->mSkillLv = static_cast<nHuman::HM_SKILL_LV>(1);
    this->mCustomSkillID = static_cast<nHuman::CUSTOM_SKILL_ENUM>(255);
    this->mIsBeforeActDrawingSword = false;
}

inline void* cHumanActBlow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBlowLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBowAttackBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBowAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBowAttackMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActBowAttackWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCallWaitting::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCallWaittingEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCatapult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCatapultJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCatchBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCatchLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCaughtBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActChangeBattleMode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActChangeBattleModeAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActClimbLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActClutched::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCommonLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCustomSkillChange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDash::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDashJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDashLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDashStop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDashTurn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDeathWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDisconnectRecover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDisconnectWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActDownDamage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEarthQuake::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActElectric::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActElectricRecovery::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoopBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoopEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoopEndManual::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionLoopEndNoIK::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionMoving::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionRabbitJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionRabbitJumpEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEmotionRabbitJumpJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActErosionLost::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActErosionRescue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActFallDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActFastClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActFootwork::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActFreeze::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActFreezeRecovery::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActGetOffLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActGetOffLadderSummit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActGraspedLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActHomingAutoRun::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActHugeble::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActHumitodomari::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActInjuredLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActInjuredLoopNext::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActInjuredRecover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActInjuredStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActItemFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActItemPickOut::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActItemPickOutWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActItemThrow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActItemThrowPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActJob09FrightBoardJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActJumpLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActLost::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHumanActLost::cHumanActLost() {
    this->mIsNeedChangeMotion = false;
}

inline void* cHumanActLostEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActMotionPlay::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActNpcTalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActNpcTurn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActOcdRescue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActOnsenIn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActPawnFollowWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActPawnPartyIn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActPawnTalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActPutLever::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActReceiveErosionRescue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActReceiveErosionRescueEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActRescue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActRescueEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActRun::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSetMotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSetNpcMotMyRoom::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cHumanActSetNpcMotMyRoom::getMotIndex() const {
    return this->mNPCMotIndex;
}

inline void* cHumanActSetNpcMotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cHumanActSetNpcMotion::getMotIndex() const {
    return this->mNPCMotIndex;
}

inline void* cHumanActShrink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActShrinkAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActShrinkBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActShrinkLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActShrinkLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSitChairBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHumanActSitChairBegin::cHumanActSitChairBegin() {
    this->mMovePoint.pad_ = 0.0f;
    this->mTimer = 0.0f;
    this->mSitStartPosY = 0.0f;
}

inline void* cHumanActSitChairSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSleep::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSlideLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSlideLadderEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSlipSlope::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSlipSlopeEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSpread::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActSpreadRecovery::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStaminaOutLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStaminaOutWalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStaminaRecover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStaminaRefresh::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStaminaRescue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStone::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStoneLost::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStoneRecovery::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStraightAutoRun::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStun::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActStunRecovery::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActTouchAct::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActTouchActBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActTouchActLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActUkemi::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActVerticalJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWakeUp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallStop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWarpBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWarpEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWeatherForecast::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanBathtubAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanBedAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanCustomBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanCustomDodgeAfterBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanCustomDodgeBeforeBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanPickUp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cActList.h"
#include "cFSMUnit.h"
#include "cpActionManager.h"
#include "cpFsmCtrl.h"
#include "cpStateManager.h"
#include "sCollisionExt.h"
#include "sPlayerManager.h"
#include "uHuman.h"

inline bool cHumanActBase::checkActParamBit(nHuman::HM_ACTPARAM_BIT bit) {
    if (mpActMgr != nullptr) {
        const cActParam* pParam = mpActMgr->getActParam();
        if (pParam != nullptr && (pParam->getBitWork() & bit) != 0) {
            return true;
        }
    }
    return false;
}

inline void cHumanActBase::clearActionWorkFlag() {
    if (mpHuman != nullptr) {
        mpHuman->setActionWorkFlag(false);
    }
}

inline nHuman::CUSTOM_SKILL_ENUM cHumanActBase::getActCustomSkillId() const {
    return mCustomSkillID;
}

inline void cHumanActBase::setSkillLevel(nHuman::HM_SKILL_LV lv) {
    mSkillLv = lv;
}

inline bool cHumanActClimbLadder::cheakTopLeg() {
    MtVector3 p1 = mpHuman->getJointFromNo(20)->getWorldPos();
    MtVector3 p2 = mpHuman->getJointFromNo(16)->getWorldPos();
    return p1.y > p2.y;
}

inline void cHumanActDeathWarp::fallInit() {
    MtVector3 offset(0.0f, 105.0f, 0.0f);
    mpHuman->setPos(mpHuman->getPos() + offset);
    nowSpeed = MtVector3::AxisY * -0.1f;
    maxSpeed = -1.0f;
    addSpeed = 0.016f;
}

inline cHumanActErosionRescue::cHumanActErosionRescue() {
    mWaitFrame = 0.0f;
    mNowCount = 0.0f;
    mMovePoint = MtVector3::Zero;
    StartPoint = MtVector3::Zero;
}

inline bool cHumanActErosionRescue::checkScrPos() {
    MtLineSegment ls;
    ls.p0 = mMovePoint;
    ls.p1 = mMovePoint + MtVector3(0.0f, -100.0f, 0.0f);
    sCollision::TriangleInfo info;
    sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
    param.setCollisionTarget(1, 0x20070101, 1, true);
    return static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0;
}

inline MtAllocator* cHumanActErosionRescue::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHumanActErosionRescue::DTI);
}

inline void* cHumanActErosionRescue::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cHumanActErosionRescue::DTI.::MtDTI::getID());
}

inline void cHumanActHomingAutoRun::updateTargetPos() {
    if (mpHuman) {
        cContextInterface& pInterface = mpHuman->getContextInterface();
        if (mpHuman->isMaster()) {
            const uDDOModel* pTarget = mpHuman->getAutoRunTarget();
            if (pTarget) {
                mTargetPos = pTarget->getWorldPos();
            } else {
                mTargetPos = mpHuman->getWorldPos();
                endAction();
            }
            pInterface.setTargetPos(mTargetPos);
        }
        mTargetPos = pInterface.getTargetPos();
    }
}

inline void cHumanActItemPickOutWait::checkThrowItem() {
    if (mpHuman->isMaster()) {
        sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->getEnableUseItemStorage();
        if (pItemBag != nullptr) {
            bool isFailed = false;
            if (pItemBag->checkItemReq<sPlayerManager>(mpHuman->getThrowItemUId(), 1, &sPlayerManager::callBackItemThrowCheck, mpHuman) != nullptr) {
                mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_ITEM_WHIP_OUT);
            } else {
                isFailed = true;
            }
            if (isFailed) {
                mpModel->getActionRequestPtr()->setEndAction(nHuman::ACT_ITEM_FINISH);
                mpHuman->getActionRequestPtr()->reqEndAction();
            }
        }
    }
}

inline MtAllocator* cHumanActNpcTalk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHumanActNpcTalk::DTI);
}

inline void* cHumanActNpcTalk::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cHumanActNpcTalk::DTI.::MtDTI::getID());
}

inline void cHumanActRescue::checkSendMsgProc() {
    if (!mpModel->isMaster()) {
        return;
    }
    mMsgSendInterval += sMain::getInstance()->getDeltaTime();
    if (mMsgSendInterval > 90.0f) {
        mpModel->getCtrl()->getNetRpc()->sendNetAction(
            nNetMsgData::nCtrl::NET_MSG_ID_ACT_RESCUE_ONLY,
            nNetMsg::MSG_PRIO_MAX,
            nNetMsg::MSG_ADR_OTHER,
            0);
        mMsgSendInterval = 0.0f;
    }
}

inline bool cHumanActRescue::checkStopRescue() {
    if (!mpModel->isMaster()) {
        return false;
    }
    uDDOModel* pTgt = mpHuman->getTarget();
    if (pTgt == nullptr) {
        mRno0++;
        return true;
    }
    if (!pTgt->isHuman()) {
        return true;
    }
    if (cContextInterface::isSessionLost(pTgt->getContextInst())) {
        return true;
    }
    if ((mpHuman->getWorldPos() - pTgt->getWorldPos()).length() > 500.0f) {
        return true;
    }
    if (pTgt->getStateLivePtr() == nullptr) {
        return true;
    }
    if (pTgt->getStateLivePtr()->getStateNo() != cState::STATE_INJURED) {
        if (pTgt->getStateLivePtr()->getStateNo() == cState::STATE_ALIVE) {
            progRescueSucceed();
        }
        return true;
    }
    return false;
}

inline bool cHumanActSetMotion::checkMotEnd() {
    if (mpModel == nullptr) {
        return false;
    }
    bool isMotionEnd = isActionMotionEnd(MOT_BASE);
    if (mpModel->getMotion(MOT_BASE)->getFrame() >= getEndFrame() && (mpModel->getActMgrPtr()->mActExParam.mUParam[2] & 2) != 0) {
        isMotionEnd = true;
    }
    return isMotionEnd;
}

inline f32 cHumanActSetMotion::getEndFrame() const {
    return mpModel->getActMgrPtr()->mActExParam.mFParam[3];
}

inline u32 cHumanActSetMotion::getFsmAttr() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[2];
}

inline cpFsmCtrl* cHumanActSetMotion::getFsmCtrl() const {
    cpComponent* pCp = mpModel->getRootComponent();
    if (pCp != nullptr) {
        return static_cast<cpFsmCtrl*>(pCp->find(cpFsmCtrl::DTI, true, true));
    }
    return nullptr;
}

inline void cHumanActSetMotion::setupMotParam() {
    const bool isLoopOffFsm = (getFsmAttr() & cFSMUnit::cParamSetMotion::A_LOOP_OFF) != 0;
    const bool isLoopOffAttr = (mpModel->getMotion(MOT_BASE)->getAttr() & uModel::Motion::A_LOOP_OFF) != 0;
    if (!isLoopOffFsm && isLoopOffAttr) {
        const u32 setNewAttr = mpModel->getMotion(MOT_BASE)->getAttr() & ~uModel::Motion::A_LOOP_OFF;
        mpModel->getMotion(MOT_BASE)->setAttr(setNewAttr);
        mpModel->getMotion(MOT_BASE)->setLoopFrame(0.1f);
    }
}

inline u32 cHumanActSetNpcMotMyRoom::getIndex() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[1];
}

inline u32 cHumanActSetNpcMotMyRoom::getMotionNo() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[0];
}

inline u32 cHumanActSetNpcMotMyRoom::getNoHokan() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[2];
}

inline u32 cHumanActSetNpcMotion::getNoHokan() const {
    return mpModel->getActMgrPtr()->mActExParam.mUParam[2];
}

inline void* cHumanActSetNpcMotion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotion::DTI)->memAlloc(sz, align, ::cHumanActSetNpcMotion::DTI.::MtDTI::getID());
}

inline u32 cHumanActShrinkBase::getShrinkType(u32 actNo) {
    switch (actNo) {
    case nHuman::ACT_SHRINK_S_FRONT:
    case nHuman::ACT_SHRINK_S_FRONT_AIR:
    case nHuman::ACT_SHRINK_S_BACK:
    case nHuman::ACT_SHRINK_S_BACK_AIR:
    case nHuman::ACT_SHRINK_S_CLIMB:
    case nHuman::ACT_SHRINK_S_LADDER:
        return 1;
    case nHuman::ACT_SHRINK_L_FRONT:
    case nHuman::ACT_SHRINK_L_FRONT_AIR:
    case nHuman::ACT_SHRINK_L_BACK:
    case nHuman::ACT_SHRINK_L_BACK_AIR:
    case nHuman::ACT_SHRINK_L_CLIMB:
    case nHuman::ACT_SHRINK_L_LADDER:
        return 2;
    }
    return 0;
}

inline void cHumanActTouchAct::judgeVisibleItem() {
    if (mpHuman->getMotion(MOT_BASE)->getSequence(nHuman::SEQ_PAGE_SEQ_CNT) & (1 << nHuman::SEQ_C_SPECIAL_1)) {
        if (!mIsItemVisi) {
            mpModItem->setVisible(true);
            mIsItemVisi = true;
        }
    } else if (mIsItemVisi) {
        mpModItem->setVisible(false);
        mIsItemVisi = false;
    }
}

inline cpInput::unBtnInfo nHumanActUtility::getAllocatedBtnInfo(nHuman::CUSTOM_SKILL_ENUM skillID, uHuman* pHuman) {
    nHuman::CUSTOM_SKILL_PALLET skillPalletNo = nHuman::CUSTOM_SKILL_PALLET_NONE;
    bool isRightPallet = false;
    bool isFind = pHuman->getCustomSkillPalletFromSkillID(skillID, skillPalletNo, isRightPallet);
    cpInput::unBtnInfo resultBtnInfo;
    resultBtnInfo.raw = 0;
    if (isFind) {
        switch (skillPalletNo) {
        case nHuman::CUSTOM_SKILL_PALLET_1:
            resultBtnInfo.attack1 = 1;
            if (isRightPallet) {
                resultBtnInfo.customSkill2 = 1;
            } else {
                resultBtnInfo.customSkill0 = 1;
            }
            break;
        case nHuman::CUSTOM_SKILL_PALLET_2:
            resultBtnInfo.attack2 = 1;
            if (isRightPallet) {
                resultBtnInfo.customSkill3 = 1;
            } else {
                resultBtnInfo.customSkill1 = 1;
            }
            break;
        }
    }
    return resultBtnInfo;
}

inline bool nHumanActUtility::judgeDirLorR(const MtVector3& v1, const MtVector3& v2) {
    f32 angle = nDDOMath::calcAngleSign(v1, v2, MtVector3::AxisY);
    return angle > 0.0f && angle < 3.14159274f;
}

inline void* cHumanActAirCatchLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActAirCatchLadder::DTI)->memAlloc(sz, align, ::cHumanActAirCatchLadder::DTI.::MtDTI::getID());
}

inline void cHumanActAirCatchLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActAirCatchLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActAltitudeFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActAltitudeFall::DTI)->memAlloc(sz, align, ::cHumanActAltitudeFall::DTI.::MtDTI::getID());
}

inline void cHumanActAltitudeFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActAltitudeFall::DTI)->memFree(p_addr);
}

inline void* cHumanActAltitudeFallLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActAltitudeFallLand::DTI)->memAlloc(sz, align, ::cHumanActAltitudeFallLand::DTI.::MtDTI::getID());
}

inline void cHumanActAltitudeFallLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActAltitudeFallLand::DTI)->memFree(p_addr);
}

inline void* cHumanActAutoRunBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActAutoRunBase::DTI)->memAlloc(sz, align, ::cHumanActAutoRunBase::DTI.::MtDTI::getID());
}

inline void cHumanActAutoRunBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActAutoRunBase::DTI)->memFree(p_addr);
}

inline void* cHumanActBaphometEXMWarp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBaphometEXMWarp::DTI)->memAlloc(sz, align, ::cHumanActBaphometEXMWarp::DTI.::MtDTI::getID());
}

inline void cHumanActBaphometEXMWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBaphometEXMWarp::DTI)->memFree(p_addr);
}

inline void* cHumanActBaphometEXMWarpEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBaphometEXMWarpEnd::DTI)->memAlloc(sz, align, ::cHumanActBaphometEXMWarpEnd::DTI.::MtDTI::getID());
}

inline void cHumanActBaphometEXMWarpEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBaphometEXMWarpEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBase::DTI)->memAlloc(sz, align, ::cHumanActBase::DTI.::MtDTI::getID());
}

inline void cHumanActBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBase::DTI)->memFree(p_addr);
}

inline void* cHumanActBlow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBlow::DTI)->memAlloc(sz, align, ::cHumanActBlow::DTI.::MtDTI::getID());
}

inline void cHumanActBlow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBlow::DTI)->memFree(p_addr);
}

inline void* cHumanActBlowLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBlowLanding::DTI)->memAlloc(sz, align, ::cHumanActBlowLanding::DTI.::MtDTI::getID());
}

inline void cHumanActBlowLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBlowLanding::DTI)->memFree(p_addr);
}

inline void* cHumanActBowAttackBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackBase::DTI)->memAlloc(sz, align, ::cHumanActBowAttackBase::DTI.::MtDTI::getID());
}

inline void cHumanActBowAttackBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackBase::DTI)->memFree(p_addr);
}

inline void* cHumanActBowAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackEnd::DTI)->memAlloc(sz, align, ::cHumanActBowAttackEnd::DTI.::MtDTI::getID());
}

inline void cHumanActBowAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActBowAttackMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackMove::DTI)->memAlloc(sz, align, ::cHumanActBowAttackMove::DTI.::MtDTI::getID());
}

inline void cHumanActBowAttackMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackMove::DTI)->memFree(p_addr);
}

inline void* cHumanActBowAttackWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackWait::DTI)->memAlloc(sz, align, ::cHumanActBowAttackWait::DTI.::MtDTI::getID());
}

inline void cHumanActBowAttackWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActBowAttackWait::DTI)->memFree(p_addr);
}

inline void* cHumanActCallWaitting::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCallWaitting::DTI)->memAlloc(sz, align, ::cHumanActCallWaitting::DTI.::MtDTI::getID());
}

inline void cHumanActCallWaitting::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCallWaitting::DTI)->memFree(p_addr);
}

inline void* cHumanActCallWaittingEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCallWaittingEnd::DTI)->memAlloc(sz, align, ::cHumanActCallWaittingEnd::DTI.::MtDTI::getID());
}

inline void cHumanActCallWaittingEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCallWaittingEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActCatapult::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCatapult::DTI)->memAlloc(sz, align, ::cHumanActCatapult::DTI.::MtDTI::getID());
}

inline void cHumanActCatapult::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCatapult::DTI)->memFree(p_addr);
}

inline void* cHumanActCatapultJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCatapultJump::DTI)->memAlloc(sz, align, ::cHumanActCatapultJump::DTI.::MtDTI::getID());
}

inline void cHumanActCatapultJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCatapultJump::DTI)->memFree(p_addr);
}

inline void* cHumanActCatchBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCatchBase::DTI)->memAlloc(sz, align, ::cHumanActCatchBase::DTI.::MtDTI::getID());
}

inline void cHumanActCatchBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCatchBase::DTI)->memFree(p_addr);
}

inline void* cHumanActCatchLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCatchLadder::DTI)->memAlloc(sz, align, ::cHumanActCatchLadder::DTI.::MtDTI::getID());
}

inline void cHumanActCatchLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCatchLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActCaughtBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCaughtBase::DTI)->memAlloc(sz, align, ::cHumanActCaughtBase::DTI.::MtDTI::getID());
}

inline void cHumanActCaughtBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCaughtBase::DTI)->memFree(p_addr);
}

inline void* cHumanActChangeBattleMode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActChangeBattleMode::DTI)->memAlloc(sz, align, ::cHumanActChangeBattleMode::DTI.::MtDTI::getID());
}

inline void cHumanActChangeBattleMode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActChangeBattleMode::DTI)->memFree(p_addr);
}

inline void* cHumanActChangeBattleModeAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActChangeBattleModeAir::DTI)->memAlloc(sz, align, ::cHumanActChangeBattleModeAir::DTI.::MtDTI::getID());
}

inline void cHumanActChangeBattleModeAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActChangeBattleModeAir::DTI)->memFree(p_addr);
}

inline void* cHumanActClimbLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActClimbLadder::DTI)->memAlloc(sz, align, ::cHumanActClimbLadder::DTI.::MtDTI::getID());
}

inline void cHumanActClimbLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActClimbLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActClutched::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActClutched::DTI)->memAlloc(sz, align, ::cHumanActClutched::DTI.::MtDTI::getID());
}

inline void cHumanActClutched::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActClutched::DTI)->memFree(p_addr);
}

inline void* cHumanActCommonLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCommonLand::DTI)->memAlloc(sz, align, ::cHumanActCommonLand::DTI.::MtDTI::getID());
}

inline void cHumanActCommonLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCommonLand::DTI)->memFree(p_addr);
}

inline void* cHumanActCustomSkillChange::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCustomSkillChange::DTI)->memAlloc(sz, align, ::cHumanActCustomSkillChange::DTI.::MtDTI::getID());
}

inline void cHumanActCustomSkillChange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCustomSkillChange::DTI)->memFree(p_addr);
}

inline void* cHumanActDash::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDash::DTI)->memAlloc(sz, align, ::cHumanActDash::DTI.::MtDTI::getID());
}

inline void cHumanActDash::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDash::DTI)->memFree(p_addr);
}

inline void* cHumanActDashJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDashJump::DTI)->memAlloc(sz, align, ::cHumanActDashJump::DTI.::MtDTI::getID());
}

inline void cHumanActDashJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDashJump::DTI)->memFree(p_addr);
}

inline void* cHumanActDashLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDashLand::DTI)->memAlloc(sz, align, ::cHumanActDashLand::DTI.::MtDTI::getID());
}

inline void cHumanActDashLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDashLand::DTI)->memFree(p_addr);
}

inline void* cHumanActDashStop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDashStop::DTI)->memAlloc(sz, align, ::cHumanActDashStop::DTI.::MtDTI::getID());
}

inline void cHumanActDashStop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDashStop::DTI)->memFree(p_addr);
}

inline void* cHumanActDashTurn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDashTurn::DTI)->memAlloc(sz, align, ::cHumanActDashTurn::DTI.::MtDTI::getID());
}

inline void cHumanActDashTurn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDashTurn::DTI)->memFree(p_addr);
}

inline void* cHumanActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDead::DTI)->memAlloc(sz, align, ::cHumanActDead::DTI.::MtDTI::getID());
}

inline void cHumanActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDead::DTI)->memFree(p_addr);
}

inline void* cHumanActDeathWarp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDeathWarp::DTI)->memAlloc(sz, align, ::cHumanActDeathWarp::DTI.::MtDTI::getID());
}

inline void cHumanActDeathWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDeathWarp::DTI)->memFree(p_addr);
}

inline void* cHumanActDisconnectRecover::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDisconnectRecover::DTI)->memAlloc(sz, align, ::cHumanActDisconnectRecover::DTI.::MtDTI::getID());
}

inline void cHumanActDisconnectRecover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDisconnectRecover::DTI)->memFree(p_addr);
}

inline void* cHumanActDisconnectWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDisconnectWait::DTI)->memAlloc(sz, align, ::cHumanActDisconnectWait::DTI.::MtDTI::getID());
}

inline void cHumanActDisconnectWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDisconnectWait::DTI)->memFree(p_addr);
}

inline void* cHumanActDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDown::DTI)->memAlloc(sz, align, ::cHumanActDown::DTI.::MtDTI::getID());
}

inline void cHumanActDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDown::DTI)->memFree(p_addr);
}

inline void* cHumanActDownDamage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActDownDamage::DTI)->memAlloc(sz, align, ::cHumanActDownDamage::DTI.::MtDTI::getID());
}

inline void cHumanActDownDamage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActDownDamage::DTI)->memFree(p_addr);
}

inline void* cHumanActEarthQuake::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEarthQuake::DTI)->memAlloc(sz, align, ::cHumanActEarthQuake::DTI.::MtDTI::getID());
}

inline void cHumanActEarthQuake::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEarthQuake::DTI)->memFree(p_addr);
}

inline void* cHumanActElectric::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActElectric::DTI)->memAlloc(sz, align, ::cHumanActElectric::DTI.::MtDTI::getID());
}

inline void cHumanActElectric::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActElectric::DTI)->memFree(p_addr);
}

inline void* cHumanActElectricRecovery::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActElectricRecovery::DTI)->memAlloc(sz, align, ::cHumanActElectricRecovery::DTI.::MtDTI::getID());
}

inline void cHumanActElectricRecovery::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActElectricRecovery::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotion::DTI)->memAlloc(sz, align, ::cHumanActEmotion::DTI.::MtDTI::getID());
}

inline void cHumanActEmotion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotion::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionBase::DTI)->memAlloc(sz, align, ::cHumanActEmotionBase::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionBase::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoop::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoop::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoop::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoopBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopBegin::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoopBegin::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoopBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopBegin::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoopEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEnd::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoopEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoopEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoopEndManual::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEndManual::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoopEndManual::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoopEndManual::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEndManual::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionLoopEndNoIK::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEndNoIK::DTI)->memAlloc(sz, align, ::cHumanActEmotionLoopEndNoIK::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionLoopEndNoIK::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionLoopEndNoIK::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionMoving::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionMoving::DTI)->memAlloc(sz, align, ::cHumanActEmotionMoving::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionMoving::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionMoving::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionRabbitJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJump::DTI)->memAlloc(sz, align, ::cHumanActEmotionRabbitJump::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionRabbitJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJump::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionRabbitJumpEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJumpEnd::DTI)->memAlloc(sz, align, ::cHumanActEmotionRabbitJumpEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionRabbitJumpEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJumpEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEmotionRabbitJumpJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJumpJump::DTI)->memAlloc(sz, align, ::cHumanActEmotionRabbitJumpJump::DTI.::MtDTI::getID());
}

inline void cHumanActEmotionRabbitJumpJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEmotionRabbitJumpJump::DTI)->memFree(p_addr);
}

inline void* cHumanActErosionLost::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActErosionLost::DTI)->memAlloc(sz, align, ::cHumanActErosionLost::DTI.::MtDTI::getID());
}

inline void cHumanActErosionLost::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActErosionLost::DTI)->memFree(p_addr);
}

inline void cHumanActErosionRescue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActErosionRescue::DTI)->memFree(p_addr);
}

inline void* cHumanActFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActFall::DTI)->memAlloc(sz, align, ::cHumanActFall::DTI.::MtDTI::getID());
}

inline void cHumanActFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActFall::DTI)->memFree(p_addr);
}

inline void* cHumanActFallDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActFallDown::DTI)->memAlloc(sz, align, ::cHumanActFallDown::DTI.::MtDTI::getID());
}

inline void cHumanActFallDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActFallDown::DTI)->memFree(p_addr);
}

inline void* cHumanActFastClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActFastClimb::DTI)->memAlloc(sz, align, ::cHumanActFastClimb::DTI.::MtDTI::getID());
}

inline void cHumanActFastClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActFastClimb::DTI)->memFree(p_addr);
}

inline void* cHumanActFootwork::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActFootwork::DTI)->memAlloc(sz, align, ::cHumanActFootwork::DTI.::MtDTI::getID());
}

inline void cHumanActFootwork::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActFootwork::DTI)->memFree(p_addr);
}

inline void* cHumanActFreeze::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActFreeze::DTI)->memAlloc(sz, align, ::cHumanActFreeze::DTI.::MtDTI::getID());
}

inline void cHumanActFreeze::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActFreeze::DTI)->memFree(p_addr);
}

inline void* cHumanActFreezeRecovery::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActFreezeRecovery::DTI)->memAlloc(sz, align, ::cHumanActFreezeRecovery::DTI.::MtDTI::getID());
}

inline void cHumanActFreezeRecovery::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActFreezeRecovery::DTI)->memFree(p_addr);
}

inline void* cHumanActGetOffLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActGetOffLadder::DTI)->memAlloc(sz, align, ::cHumanActGetOffLadder::DTI.::MtDTI::getID());
}

inline void cHumanActGetOffLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActGetOffLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActGetOffLadderSummit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActGetOffLadderSummit::DTI)->memAlloc(sz, align, ::cHumanActGetOffLadderSummit::DTI.::MtDTI::getID());
}

inline void cHumanActGetOffLadderSummit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActGetOffLadderSummit::DTI)->memFree(p_addr);
}

inline void* cHumanActGraspedLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActGraspedLoop::DTI)->memAlloc(sz, align, ::cHumanActGraspedLoop::DTI.::MtDTI::getID());
}

inline void cHumanActGraspedLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActGraspedLoop::DTI)->memFree(p_addr);
}

inline void* cHumanActHomingAutoRun::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActHomingAutoRun::DTI)->memAlloc(sz, align, ::cHumanActHomingAutoRun::DTI.::MtDTI::getID());
}

inline void cHumanActHomingAutoRun::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActHomingAutoRun::DTI)->memFree(p_addr);
}

inline void* cHumanActHugeble::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActHugeble::DTI)->memAlloc(sz, align, ::cHumanActHugeble::DTI.::MtDTI::getID());
}

inline void cHumanActHugeble::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActHugeble::DTI)->memFree(p_addr);
}

inline void* cHumanActHumitodomari::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActHumitodomari::DTI)->memAlloc(sz, align, ::cHumanActHumitodomari::DTI.::MtDTI::getID());
}

inline void cHumanActHumitodomari::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActHumitodomari::DTI)->memFree(p_addr);
}

inline void* cHumanActInjuredLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActInjuredLoop::DTI)->memAlloc(sz, align, ::cHumanActInjuredLoop::DTI.::MtDTI::getID());
}

inline void cHumanActInjuredLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActInjuredLoop::DTI)->memFree(p_addr);
}

inline void* cHumanActInjuredLoopNext::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActInjuredLoopNext::DTI)->memAlloc(sz, align, ::cHumanActInjuredLoopNext::DTI.::MtDTI::getID());
}

inline void cHumanActInjuredLoopNext::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActInjuredLoopNext::DTI)->memFree(p_addr);
}

inline void* cHumanActInjuredRecover::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActInjuredRecover::DTI)->memAlloc(sz, align, ::cHumanActInjuredRecover::DTI.::MtDTI::getID());
}

inline void cHumanActInjuredRecover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActInjuredRecover::DTI)->memFree(p_addr);
}

inline void* cHumanActInjuredStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActInjuredStart::DTI)->memAlloc(sz, align, ::cHumanActInjuredStart::DTI.::MtDTI::getID());
}

inline void cHumanActInjuredStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActInjuredStart::DTI)->memFree(p_addr);
}

inline void* cHumanActItemFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActItemFinish::DTI)->memAlloc(sz, align, ::cHumanActItemFinish::DTI.::MtDTI::getID());
}

inline void cHumanActItemFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActItemFinish::DTI)->memFree(p_addr);
}

inline void* cHumanActItemPickOut::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActItemPickOut::DTI)->memAlloc(sz, align, ::cHumanActItemPickOut::DTI.::MtDTI::getID());
}

inline void cHumanActItemPickOut::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActItemPickOut::DTI)->memFree(p_addr);
}

inline void* cHumanActItemPickOutWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActItemPickOutWait::DTI)->memAlloc(sz, align, ::cHumanActItemPickOutWait::DTI.::MtDTI::getID());
}

inline void cHumanActItemPickOutWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActItemPickOutWait::DTI)->memFree(p_addr);
}

inline void* cHumanActItemThrow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActItemThrow::DTI)->memAlloc(sz, align, ::cHumanActItemThrow::DTI.::MtDTI::getID());
}

inline void cHumanActItemThrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActItemThrow::DTI)->memFree(p_addr);
}

inline void* cHumanActItemThrowPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActItemThrowPre::DTI)->memAlloc(sz, align, ::cHumanActItemThrowPre::DTI.::MtDTI::getID());
}

inline void cHumanActItemThrowPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActItemThrowPre::DTI)->memFree(p_addr);
}

inline void* cHumanActJob09FrightBoardJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActJob09FrightBoardJump::DTI)->memAlloc(sz, align, ::cHumanActJob09FrightBoardJump::DTI.::MtDTI::getID());
}

inline void cHumanActJob09FrightBoardJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActJob09FrightBoardJump::DTI)->memFree(p_addr);
}

inline void* cHumanActJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActJump::DTI)->memAlloc(sz, align, ::cHumanActJump::DTI.::MtDTI::getID());
}

inline void cHumanActJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActJump::DTI)->memFree(p_addr);
}

inline void* cHumanActJumpLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActJumpLadder::DTI)->memAlloc(sz, align, ::cHumanActJumpLadder::DTI.::MtDTI::getID());
}

inline void cHumanActJumpLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActJumpLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActLost::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActLost::DTI)->memAlloc(sz, align, ::cHumanActLost::DTI.::MtDTI::getID());
}

inline void cHumanActLost::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActLost::DTI)->memFree(p_addr);
}

inline void* cHumanActLostEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActLostEnd::DTI)->memAlloc(sz, align, ::cHumanActLostEnd::DTI.::MtDTI::getID());
}

inline void cHumanActLostEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActLostEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActMotionPlay::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActMotionPlay::DTI)->memAlloc(sz, align, ::cHumanActMotionPlay::DTI.::MtDTI::getID());
}

inline void cHumanActMotionPlay::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActMotionPlay::DTI)->memFree(p_addr);
}

inline void cHumanActNpcTalk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActNpcTalk::DTI)->memFree(p_addr);
}

inline void* cHumanActNpcTurn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActNpcTurn::DTI)->memAlloc(sz, align, ::cHumanActNpcTurn::DTI.::MtDTI::getID());
}

inline void cHumanActNpcTurn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActNpcTurn::DTI)->memFree(p_addr);
}

inline void* cHumanActOcdRescue::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActOcdRescue::DTI)->memAlloc(sz, align, ::cHumanActOcdRescue::DTI.::MtDTI::getID());
}

inline void cHumanActOcdRescue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActOcdRescue::DTI)->memFree(p_addr);
}

inline void* cHumanActOnsenIn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActOnsenIn::DTI)->memAlloc(sz, align, ::cHumanActOnsenIn::DTI.::MtDTI::getID());
}

inline void cHumanActOnsenIn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActOnsenIn::DTI)->memFree(p_addr);
}

inline void* cHumanActPawnFollowWarp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActPawnFollowWarp::DTI)->memAlloc(sz, align, ::cHumanActPawnFollowWarp::DTI.::MtDTI::getID());
}

inline void cHumanActPawnFollowWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActPawnFollowWarp::DTI)->memFree(p_addr);
}

inline void* cHumanActPawnPartyIn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActPawnPartyIn::DTI)->memAlloc(sz, align, ::cHumanActPawnPartyIn::DTI.::MtDTI::getID());
}

inline void cHumanActPawnPartyIn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActPawnPartyIn::DTI)->memFree(p_addr);
}

inline void* cHumanActPawnTalk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActPawnTalk::DTI)->memAlloc(sz, align, ::cHumanActPawnTalk::DTI.::MtDTI::getID());
}

inline void cHumanActPawnTalk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActPawnTalk::DTI)->memFree(p_addr);
}

inline void* cHumanActPutLever::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActPutLever::DTI)->memAlloc(sz, align, ::cHumanActPutLever::DTI.::MtDTI::getID());
}

inline void cHumanActPutLever::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActPutLever::DTI)->memFree(p_addr);
}

inline void* cHumanActReceiveErosionRescue::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActReceiveErosionRescue::DTI)->memAlloc(sz, align, ::cHumanActReceiveErosionRescue::DTI.::MtDTI::getID());
}

inline void cHumanActReceiveErosionRescue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActReceiveErosionRescue::DTI)->memFree(p_addr);
}

inline void* cHumanActReceiveErosionRescueEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActReceiveErosionRescueEnd::DTI)->memAlloc(sz, align, ::cHumanActReceiveErosionRescueEnd::DTI.::MtDTI::getID());
}

inline void cHumanActReceiveErosionRescueEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActReceiveErosionRescueEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActRescue::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActRescue::DTI)->memAlloc(sz, align, ::cHumanActRescue::DTI.::MtDTI::getID());
}

inline void cHumanActRescue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActRescue::DTI)->memFree(p_addr);
}

inline void* cHumanActRescueEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActRescueEnd::DTI)->memAlloc(sz, align, ::cHumanActRescueEnd::DTI.::MtDTI::getID());
}

inline void cHumanActRescueEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActRescueEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActRun::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActRun::DTI)->memAlloc(sz, align, ::cHumanActRun::DTI.::MtDTI::getID());
}

inline void cHumanActRun::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActRun::DTI)->memFree(p_addr);
}

inline void* cHumanActSetMotion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSetMotion::DTI)->memAlloc(sz, align, ::cHumanActSetMotion::DTI.::MtDTI::getID());
}

inline void cHumanActSetMotion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSetMotion::DTI)->memFree(p_addr);
}

inline void* cHumanActSetNpcMotMyRoom::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotMyRoom::DTI)->memAlloc(sz, align, ::cHumanActSetNpcMotMyRoom::DTI.::MtDTI::getID());
}

inline void cHumanActSetNpcMotMyRoom::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotMyRoom::DTI)->memFree(p_addr);
}

inline void cHumanActSetNpcMotion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSetNpcMotion::DTI)->memFree(p_addr);
}

inline void* cHumanActShrink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActShrink::DTI)->memAlloc(sz, align, ::cHumanActShrink::DTI.::MtDTI::getID());
}

inline void cHumanActShrink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActShrink::DTI)->memFree(p_addr);
}

inline void* cHumanActShrinkAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActShrinkAir::DTI)->memAlloc(sz, align, ::cHumanActShrinkAir::DTI.::MtDTI::getID());
}

inline void cHumanActShrinkAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActShrinkAir::DTI)->memFree(p_addr);
}

inline void* cHumanActShrinkBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActShrinkBase::DTI)->memAlloc(sz, align, ::cHumanActShrinkBase::DTI.::MtDTI::getID());
}

inline void cHumanActShrinkBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActShrinkBase::DTI)->memFree(p_addr);
}

inline void* cHumanActShrinkLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActShrinkLadder::DTI)->memAlloc(sz, align, ::cHumanActShrinkLadder::DTI.::MtDTI::getID());
}

inline void cHumanActShrinkLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActShrinkLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActShrinkLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActShrinkLanding::DTI)->memAlloc(sz, align, ::cHumanActShrinkLanding::DTI.::MtDTI::getID());
}

inline void cHumanActShrinkLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActShrinkLanding::DTI)->memFree(p_addr);
}

inline void* cHumanActSitChairBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSitChairBegin::DTI)->memAlloc(sz, align, ::cHumanActSitChairBegin::DTI.::MtDTI::getID());
}

inline void cHumanActSitChairBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSitChairBegin::DTI)->memFree(p_addr);
}

inline void* cHumanActSitChairSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSitChairSuccess::DTI)->memAlloc(sz, align, ::cHumanActSitChairSuccess::DTI.::MtDTI::getID());
}

inline void cHumanActSitChairSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSitChairSuccess::DTI)->memFree(p_addr);
}

inline void* cHumanActSleep::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSleep::DTI)->memAlloc(sz, align, ::cHumanActSleep::DTI.::MtDTI::getID());
}

inline void cHumanActSleep::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSleep::DTI)->memFree(p_addr);
}

inline void* cHumanActSlideLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSlideLadder::DTI)->memAlloc(sz, align, ::cHumanActSlideLadder::DTI.::MtDTI::getID());
}

inline void cHumanActSlideLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSlideLadder::DTI)->memFree(p_addr);
}

inline void* cHumanActSlideLadderEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSlideLadderEnd::DTI)->memAlloc(sz, align, ::cHumanActSlideLadderEnd::DTI.::MtDTI::getID());
}

inline void cHumanActSlideLadderEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSlideLadderEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActSlipSlope::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSlipSlope::DTI)->memAlloc(sz, align, ::cHumanActSlipSlope::DTI.::MtDTI::getID());
}

inline void cHumanActSlipSlope::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSlipSlope::DTI)->memFree(p_addr);
}

inline void* cHumanActSlipSlopeEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSlipSlopeEnd::DTI)->memAlloc(sz, align, ::cHumanActSlipSlopeEnd::DTI.::MtDTI::getID());
}

inline void cHumanActSlipSlopeEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSlipSlopeEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActSpread::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSpread::DTI)->memAlloc(sz, align, ::cHumanActSpread::DTI.::MtDTI::getID());
}

inline void cHumanActSpread::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSpread::DTI)->memFree(p_addr);
}

inline void* cHumanActSpreadRecovery::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActSpreadRecovery::DTI)->memAlloc(sz, align, ::cHumanActSpreadRecovery::DTI.::MtDTI::getID());
}

inline void cHumanActSpreadRecovery::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActSpreadRecovery::DTI)->memFree(p_addr);
}

inline void* cHumanActStaminaOutLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStaminaOutLand::DTI)->memAlloc(sz, align, ::cHumanActStaminaOutLand::DTI.::MtDTI::getID());
}

inline void cHumanActStaminaOutLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStaminaOutLand::DTI)->memFree(p_addr);
}

inline void* cHumanActStaminaOutWalk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStaminaOutWalk::DTI)->memAlloc(sz, align, ::cHumanActStaminaOutWalk::DTI.::MtDTI::getID());
}

inline void cHumanActStaminaOutWalk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStaminaOutWalk::DTI)->memFree(p_addr);
}

inline void* cHumanActStaminaRecover::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStaminaRecover::DTI)->memAlloc(sz, align, ::cHumanActStaminaRecover::DTI.::MtDTI::getID());
}

inline void cHumanActStaminaRecover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStaminaRecover::DTI)->memFree(p_addr);
}

inline void* cHumanActStaminaRefresh::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStaminaRefresh::DTI)->memAlloc(sz, align, ::cHumanActStaminaRefresh::DTI.::MtDTI::getID());
}

inline void cHumanActStaminaRefresh::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStaminaRefresh::DTI)->memFree(p_addr);
}

inline void* cHumanActStaminaRescue::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStaminaRescue::DTI)->memAlloc(sz, align, ::cHumanActStaminaRescue::DTI.::MtDTI::getID());
}

inline void cHumanActStaminaRescue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStaminaRescue::DTI)->memFree(p_addr);
}

inline void* cHumanActStone::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStone::DTI)->memAlloc(sz, align, ::cHumanActStone::DTI.::MtDTI::getID());
}

inline void cHumanActStone::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStone::DTI)->memFree(p_addr);
}

inline void* cHumanActStoneLost::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStoneLost::DTI)->memAlloc(sz, align, ::cHumanActStoneLost::DTI.::MtDTI::getID());
}

inline void cHumanActStoneLost::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStoneLost::DTI)->memFree(p_addr);
}

inline void* cHumanActStoneRecovery::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStoneRecovery::DTI)->memAlloc(sz, align, ::cHumanActStoneRecovery::DTI.::MtDTI::getID());
}

inline void cHumanActStoneRecovery::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStoneRecovery::DTI)->memFree(p_addr);
}

inline void* cHumanActStraightAutoRun::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStraightAutoRun::DTI)->memAlloc(sz, align, ::cHumanActStraightAutoRun::DTI.::MtDTI::getID());
}

inline void cHumanActStraightAutoRun::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStraightAutoRun::DTI)->memFree(p_addr);
}

inline void* cHumanActStun::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStun::DTI)->memAlloc(sz, align, ::cHumanActStun::DTI.::MtDTI::getID());
}

inline void cHumanActStun::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStun::DTI)->memFree(p_addr);
}

inline void* cHumanActStunRecovery::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActStunRecovery::DTI)->memAlloc(sz, align, ::cHumanActStunRecovery::DTI.::MtDTI::getID());
}

inline void cHumanActStunRecovery::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActStunRecovery::DTI)->memFree(p_addr);
}

inline void* cHumanActTouchAct::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActTouchAct::DTI)->memAlloc(sz, align, ::cHumanActTouchAct::DTI.::MtDTI::getID());
}

inline void cHumanActTouchAct::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActTouchAct::DTI)->memFree(p_addr);
}

inline void* cHumanActTouchActBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActTouchActBase::DTI)->memAlloc(sz, align, ::cHumanActTouchActBase::DTI.::MtDTI::getID());
}

inline void cHumanActTouchActBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActTouchActBase::DTI)->memFree(p_addr);
}

inline void* cHumanActTouchActLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActTouchActLoop::DTI)->memAlloc(sz, align, ::cHumanActTouchActLoop::DTI.::MtDTI::getID());
}

inline void cHumanActTouchActLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActTouchActLoop::DTI)->memFree(p_addr);
}

inline void* cHumanActUkemi::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActUkemi::DTI)->memAlloc(sz, align, ::cHumanActUkemi::DTI.::MtDTI::getID());
}

inline void cHumanActUkemi::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActUkemi::DTI)->memFree(p_addr);
}

inline void* cHumanActVerticalJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActVerticalJump::DTI)->memAlloc(sz, align, ::cHumanActVerticalJump::DTI.::MtDTI::getID());
}

inline void cHumanActVerticalJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActVerticalJump::DTI)->memFree(p_addr);
}

inline void* cHumanActWakeUp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWakeUp::DTI)->memAlloc(sz, align, ::cHumanActWakeUp::DTI.::MtDTI::getID());
}

inline void cHumanActWakeUp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWakeUp::DTI)->memFree(p_addr);
}

inline void* cHumanActWalk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWalk::DTI)->memAlloc(sz, align, ::cHumanActWalk::DTI.::MtDTI::getID());
}

inline void cHumanActWalk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWalk::DTI)->memFree(p_addr);
}

inline void* cHumanActWallStop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallStop::DTI)->memAlloc(sz, align, ::cHumanActWallStop::DTI.::MtDTI::getID());
}

inline void cHumanActWallStop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallStop::DTI)->memFree(p_addr);
}

inline void* cHumanActWarpBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWarpBegin::DTI)->memAlloc(sz, align, ::cHumanActWarpBegin::DTI.::MtDTI::getID());
}

inline void cHumanActWarpBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWarpBegin::DTI)->memFree(p_addr);
}

inline void* cHumanActWarpEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWarpEnd::DTI)->memAlloc(sz, align, ::cHumanActWarpEnd::DTI.::MtDTI::getID());
}

inline void cHumanActWarpEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWarpEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActWeatherForecast::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWeatherForecast::DTI)->memAlloc(sz, align, ::cHumanActWeatherForecast::DTI.::MtDTI::getID());
}

inline void cHumanActWeatherForecast::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWeatherForecast::DTI)->memFree(p_addr);
}

inline void* cHumanBathtubAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanBathtubAction::DTI)->memAlloc(sz, align, ::cHumanBathtubAction::DTI.::MtDTI::getID());
}

inline void cHumanBathtubAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanBathtubAction::DTI)->memFree(p_addr);
}

inline void* cHumanBedAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanBedAction::DTI)->memAlloc(sz, align, ::cHumanBedAction::DTI.::MtDTI::getID());
}

inline void cHumanBedAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanBedAction::DTI)->memFree(p_addr);
}

inline void* cHumanCustomDodgeAfterBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanCustomDodgeAfterBase::DTI)->memAlloc(sz, align, ::cHumanCustomDodgeAfterBase::DTI.::MtDTI::getID());
}

inline void cHumanCustomDodgeAfterBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanCustomDodgeAfterBase::DTI)->memFree(p_addr);
}

inline void* cHumanCustomDodgeBeforeBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanCustomDodgeBeforeBase::DTI)->memAlloc(sz, align, ::cHumanCustomDodgeBeforeBase::DTI.::MtDTI::getID());
}

inline void cHumanCustomDodgeBeforeBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanCustomDodgeBeforeBase::DTI)->memFree(p_addr);
}

inline void* cHumanPickUp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanPickUp::DTI)->memAlloc(sz, align, ::cHumanPickUp::DTI.::MtDTI::getID());
}

inline void cHumanPickUp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanPickUp::DTI)->memFree(p_addr);
}
