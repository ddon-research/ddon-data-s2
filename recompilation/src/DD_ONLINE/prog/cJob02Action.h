#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cpInput.h"
#include "../../XFramework/sCollision.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtQuaternion;
class MtVector3;
class cGeneralPoint;
class cHumanActBase;
class cHumanCustomBase;
class cJumpParamCtrl;
class cStateJob02_CS01;
class uDDOModel;

// Declarations
class cJob02AttackAirL00;
class cJob02AttackAirLLand00;
class cJob02AttackAirS00;
class cJob02AttackAirS01;
class cJob02AttackDelayCombo;
class cJob02AttackL;
class cJob02AttackLEnd;
class cJob02AttackS;
class cJob02ClimeEnemyAttack;
class cJob02ClimeEnemyAttackEnd;
class cJob02Custom01;
class cJob02Custom01Base;
class cJob02Custom01_attack01;
class cJob02Custom02Begin;
class cJob02Custom02Finish;
class cJob02Custom03;
class cJob02Custom03_Attack;
class cJob02Custom03_AvoidAttack;
class cJob02Custom04PullUp;
class cJob02Custom04WireThrow;
class cJob02Custom05DropAttack;
class cJob02Custom05JumpWire;
class cJob02Custom05JumpWireAir;
class cJob02Custom05Land;
class cJob02Custom05WireThrowBase;
class cJob02Custom06;
class cJob02Custom07;
class cJob02Custom07Air;
class cJob02Custom07Air_Failed;
class cJob02Custom07Air_Jump;
class cJob02Custom07_Failed;
class cJob02Custom07_Jump;
class cJob02Custom08;
class cJob02Custom08_Ignite;
class cJob02Custom08_Ignite_Pre;
class cJob02Custom09;
class cJob02Custom09Finish;
class cJob02Custom09Land;
class cJob02Custom10;
class cJob02Custom10Fall;
class cJob02Custom10Slide;
class cJob02Custom11;
class cJob02Custom11End;
class cJob02Custom11Start;
class cJob02Custom12;
class cJob02Custom12End;
class cJob02Custom12Success;
class cJob02Custom12SuccessBase;
class cJob02Custom12SuccessLarge;
class cJob02Custom13;
class cJob02Custom13_Air;
class cJob02Custom13_Air2;
class cJob02Custom14;
class cJob02Custom14_Air;
class cJob02Custom14_Stop;
class cJob02Custom14_UpperCut;
class cJob02Custom14_ZentyuAir_Down;
class cJob02Custom14_ZentyuAir_DownDown;
class cJob02Custom14_ZentyuAir_Mid;
class cJob02Custom14_ZentyuAir_UP;
class cJob02Custom14_ZentyuAir_UPUP;
class cJob02Custom14_ZentyuBase;
class cJob02Custom14_ZentyuLand;
class cJob02Custom14_ZentyuLandFnish;
class cJob02Custom14_ZentyuLoop;
class cJob02Custom14_Zentyu_Down;
class cJob02Custom14_Zentyu_DownDown;
class cJob02Custom14_Zentyu_Mid;
class cJob02Custom14_Zentyu_UP;
class cJob02Custom14_Zentyu_UPUP;
class cJob02Evasion00;
class cJob02EvasionFall;
class cJob02FallFromCS06;
class cJob02SecondJump;
class cJob02WallJump;
class cJob02WallJumpPre;
class cJob02WireJump;
class cJob02WireJumpAir;
class cJob02WireJumpBase;
class cJob02WireJumpFall;
class cJob02WireJumpHitKick;
class cJob02WireJumpHitLand;
class cJob02WireJumpThroughLand;
class cJob02WireLand;
class cJob02WireReady;
class cJob02WireReadyEnd;
class cJob02WireThrow;
class cJob02WireThrowAir;
class cJob02WireWait;
class cJob02WireWaitAir;
template <typename ParentClass> class cJob02WireTemplate;
template <typename ParentClass> class cJob02WireThrowTemplate;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using cJob02WireBase = cJob02WireTemplate<cHumanActBase>;
using cJob02WireThrowBase = cJob02WireThrowTemplate<cJob02WireTemplate<cHumanActBase> >;
using cJob02WireThrowCustomBase = cJob02WireThrowTemplate<cJob02WireTemplate<cHumanCustomBase> >;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cJob02AttackAirL00 : public cHumanActBase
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

class cJob02AttackAirLLand00 : public cHumanActBase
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

class cJob02AttackAirS00 : public cHumanActBase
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

class cJob02AttackAirS01 : public cHumanActBase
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

class cJob02AttackDelayCombo : public cHumanActBase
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

class cJob02AttackL : public cHumanActBase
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
    u32 getLoopMax() const;
    u32 getLoopCnt() const;
private:
    u32 mLoopMax;  // offset: 0x44
    u32 mLoopCount;  // offset: 0x48
    u32 mLoopType;  // offset: 0x4c
    f32 mMotSpeed;  // offset: 0x50
    bool mIsSpeedUp;  // offset: 0x54
    bool mIsGrowUp;  // offset: 0x55
    s32 mSeqCnt;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cJob02AttackLEnd : public cHumanActBase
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

class cJob02AttackS : public cHumanActBase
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

class cJob02ClimeEnemyAttack : public cHumanActEnemyClimbBase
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
    u32 mLoopMax;  // offset: 0xc0
    u32 mLoopCount;  // offset: 0xc4
    f32 mMotSpeed;  // offset: 0xc8
    bool mIsSpeedUp;  // offset: 0xcc
    bool mIsGrowUp;  // offset: 0xcd
    s32 mSeqCnt;  // offset: 0xd0
    f32 mActTime;  // offset: 0xd4
public:
    static MyDTI DTI;
};

class cJob02ClimeEnemyAttackEnd : public cHumanActEnemyClimbBase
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

class cJob02Custom01Base : public cHumanCustomBase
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
    cStateJob02_CS01* getCurrentStateCS01() const;
public:
    static MyDTI DTI;
};

class cJob02Custom01_attack01 : public cJob02Custom01Base
{
public:
    enum
    {
        TURN_INIT = 0,
        TURN_WAIT = 1,
        ATTACK_SET = 2,
        ATTACK_MOVE = 3,
        END = 4,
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
    bool turnCheck();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
    void correctAngle();
    cGeneralPoint* getAttackTargetPtr();
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsAttackHit;  // offset: 0x50
    bool mIsRightAttack;  // offset: 0x51
    bool mIsFinish;  // offset: 0x52
    u32 mTurnMotionNo;  // offset: 0x54
    u32 mAttackMotionNo;  // offset: 0x58
    f32 mStartFrame;  // offset: 0x5c
    bool mIsCorrectAngle;  // offset: 0x60
    bool mIsMotionTransOn;  // offset: 0x61
    bool mIsAttackTargetExist;  // offset: 0x62
    MtVector3 mAttackTargetPos;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cJob02Custom02Begin : public cHumanCustomBase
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
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x48
    static MyDTI DTI;
};

class cJob02Custom02Finish : public cHumanCustomBase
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
    bool mIsShlSet;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob02Custom03 : public cHumanCustomDodgeBeforeBase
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

class cJob02Custom03_Attack : public cHumanCustomDodgeAfterBase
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

class cJob02Custom03_AvoidAttack : public cHumanCustomDodgeAfterBase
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

class cJob02Custom05Land : public cHumanCustomBase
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

class cJob02Custom06 : public cHumanCustomBase
{
public:
    enum eStaminaDecIndex
    {
        eStaminaOther = 6,
        eStaminaAttack = 7,
        eStaminaDamage = 8,
    };
    enum eActType
    {
        eActTypeOther = 0,
        eActTypeAttack = 1,
        eActTypeDamage = 2,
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
    void ReduceStamina(u32 index, u32 number);
private:
    bool mIsAir;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Custom07 : public cHumanCustomBase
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

class cJob02Custom07Air : public cHumanCustomBase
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

class cJob02Custom07Air_Failed : public cHumanCustomBase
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

class cJob02Custom07Air_Jump : public cHumanCustomBase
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
    u32 mBeginMotNo;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Custom07_Failed : public cHumanCustomBase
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

class cJob02Custom07_Jump : public cHumanCustomBase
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
    u32 mBeginMotNo;  // offset: 0x44
    u32 mLoopMotNo;  // offset: 0x48
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob02Custom08 : public cHumanCustomBase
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

class cJob02Custom08_Ignite : public cHumanCustomBase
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

class cJob02Custom08_Ignite_Pre : public cHumanCustomBase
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

class cJob02Custom09 : public cHumanCustomBase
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
    f32 mMotSpdTimer;  // offset: 0x50
    bool mIsHoming;  // offset: 0x54
    f32 mAdjustAngle;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cJob02Custom09Finish : public cHumanCustomBase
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

class cJob02Custom09Land : public cHumanCustomBase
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
    f32 mDistance;  // offset: 0x44
    f32 mSpeed;  // offset: 0x48
    f32 mMotSpeed;  // offset: 0x4c
    bool mIsHoming;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob02Custom10Fall : public cHumanActBase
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

class cJob02Custom11 : public cHumanCustomBase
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

class cJob02Custom11End : public cHumanCustomBase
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

class cJob02Custom11Start : public cHumanCustomBase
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
    void setup();
public:
    static MyDTI DTI;
};

class cJob02Custom12 : public cHumanCustomBase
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
    cJob02Custom12();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsForce;  // offset: 0x41
    f32 mReceptionTimer;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob02Custom12End : public cHumanCustomBase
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

class cJob02Custom12SuccessBase : public cHumanCustomBase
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
    cJob02Custom12SuccessBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
protected:
    virtual void createTargetPosQuat(MtVector3&, MtQuaternion&, const uDDOModel&) = 0;  // vtable slot 18
protected:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    MtQuaternion mOrgQuat;  // offset: 0x50
    MtVector3 mOrgPos;  // offset: 0x60
    f32 mTimer;  // offset: 0x70
    s32 mConstJointNo;  // offset: 0x74
    s32 mShotIndex;  // offset: 0x78
    u32 mJumpIndex;  // offset: 0x7c
public:
    static MyDTI DTI;
};

class cJob02Custom12SuccessLarge : public cJob02Custom12SuccessBase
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
    virtual void createTargetPosQuat(MtVector3& targetPos, MtQuaternion& targetQuat, const uDDOModel& target);  // vtable slot 18
private:
    u32 mAngleType;  // offset: 0x80
public:
    static MyDTI DTI;
};

class cJob02Custom13 : public cHumanCustomBase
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
    cJob02Custom13();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02Custom13_Air : public cHumanCustomBase
{
public:
    enum SEQ_NO_CS13
    {
        SEQ_NO_CS13_SHELL_SHOT = 0,
        SEQ_NO_CS13_JUMP_START = 1,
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
    cJob02Custom13_Air();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsJunpEnd;  // offset: 0x41
    bool mIsShlEnd;  // offset: 0x42
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Custom13_Air2 : public cHumanCustomBase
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
    cJob02Custom13_Air2();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Custom14_Stop : public cHumanCustomBase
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
    cJob02Custom14_Stop();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Custom14_UpperCut : public cHumanCustomBase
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
    cJob02Custom14_UpperCut();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuLand : public cHumanCustomBase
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
    cJob02Custom14_ZentyuLand();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuLandFnish : public cHumanCustomBase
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
    cJob02Custom14_ZentyuLandFnish();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob02Evasion00 : public cHumanActBase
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
    f32 getRotSpeed();
private:
    f32 mSpeed;  // offset: 0x44
    bool mIsRotManual;  // offset: 0x48
    f32 mAbilityRate;  // offset: 0x4c
    bool mIsEvaCol;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob02EvasionFall : public cHumanActBase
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

class cJob02FallFromCS06 : public cHumanActBase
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

class cJob02SecondJump : public cHumanActBase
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
    bool mChangeBattoleModeReserve;  // offset: 0x50
    u32 mSeqCancelReserve;  // offset: 0x54
    u32 mSeqCancel;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cJob02WallJump : public cHumanActBase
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
public:
    static MyDTI DTI;
};

class cJob02WallJumpPre : public cHumanActBase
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
public:
    static MyDTI DTI;
};

class cJob02WireJumpFall : public cHumanActBase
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

template <typename ParentClass>
class cJob02WireTemplate : public ParentClass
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
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void init();  // vtable slot 7
protected:
    void getHandJointPos(MtVector3& handPos);
    bool checkWireModel() const;
    void setWireJointPos(bool single, const MtVector3& throwTarget);
protected:
    bool mIsAdjustBottom;  // offset: 0x41
public:
    static MyDTI DTI;
protected:
    static const u32 mJntNoHandWire = 1;
    static const u32 mJntNoThrowWire = 2;
};

template <typename ParentClass>
class cJob02WireThrowTemplate : public ParentClass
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
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
    void moveWire(bool scrcheck);
protected:
    bool isCreateWireNode() const;
    void createTargetPos(bool isCameraBase, bool isWide, f32 angleEx, f32 rangeEx);
    virtual void callbackScrHit(u32 contact, const sCollision::TriangleInfo& info);  // vtable slot 18
protected:
    bool mIsThrowMove;  // offset: 0x42
    bool mIsReverse;  // offset: 0x43
    bool mIsCatch;  // offset: 0x44
    bool mIsWireScrHitNow;  // offset: 0x45
    f32 mWireSpeed;  // offset: 0x48
    f32 mWireWaitTime;  // offset: 0x4c
    f32 mWireLength;  // offset: 0x50
    f32 mWireMaxLength;  // offset: 0x54
    MtVector3 mWireTsumePos;  // offset: 0x60
    MtVector3 mWireTargetPos;  // offset: 0x70
    MtVector3 mOldColPos;  // offset: 0x80
    MtVector3 mWireTargetOffset;  // offset: 0x90
    f32 mFrontCheckTime;  // offset: 0xa0
public:
    static MyDTI DTI;
};

class cJob02Custom01 : public cJob02Custom01Base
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
    void updateMoveAndPos();
private:
    f32 mDashDistance;  // offset: 0x44
    f32 mDashDistanceMax;  // offset: 0x48
    f32 mMoveSpeed;  // offset: 0x4c
    f32 mMoveAcc;  // offset: 0x50
    MtVector3 mMoveDir;  // offset: 0x60
    bool mIsAttack;  // offset: 0x70
    bool mIsHoming;  // offset: 0x71
public:
    static MyDTI DTI;
};

class cJob02Custom04PullUp : public cJob02WireThrowCustomBase
{
public:
    enum BLOW_TYPE
    {
        BLOW_TYPE_0M = 0,
        BLOW_TYPE_2M = 1,
        BLOW_TYPE_4M = 2,
        BLOW_TYPE_6M = 3,
        BLOW_TYPE_8M = 4,
        BLOW_TYPE_10M = 5,
        BLOW_TYPE_12M = 6,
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
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
private:
    void calcShellIndex(f32 lengthSq, s32& shellIndex);
    void createBlowShell();
public:
    static MyDTI DTI;
};

class cJob02Custom04WireThrow : public cJob02WireThrowCustomBase
{
public:
    enum COLL_TYPE
    {
        COLL_TYPE_LV1 = 1,
        COLL_TYPE_CHECK = 3,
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
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
private:
    COLL_TYPE mCollType;  // offset: 0xa4
    bool mIsWideLock;  // offset: 0xa8
    f32 mWireHitWaitTime;  // offset: 0xac
public:
    static MyDTI DTI;
};

class cJob02Custom05DropAttack : public cJob02WireThrowCustomBase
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
    f32 mSpeed;  // offset: 0xa4
    MtVector3 mDir;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cJob02Custom05WireThrowBase : public cJob02WireThrowCustomBase
{
    friend class cJob02Custom05JumpWire;
    friend class cJob02Custom05JumpWireAir;
public:
    enum eColIndex
    {
        eColHitCheck = 1,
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
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
    void throwWire();
protected:
    virtual void callbackScrHit(u32 contact, const sCollision::TriangleInfo& info);  // vtable slot 18
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xa8
    u32 mWirePhase;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cJob02Custom10 : public cJob02WireThrowCustomBase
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
    virtual void callbackScrHit(u32 contact, const sCollision::TriangleInfo& info);  // vtable slot 18
private:
    bool mIsWideLock;  // offset: 0xa4
public:
    static MyDTI DTI;
};

class cJob02Custom10Slide : public cJob02WireThrowCustomBase
{
public:
    enum eCollType
    {
        eCollTypeAttackLv1 = 2,
        eCollTypeAttackLv2 = 3,
    };
    enum eTransType
    {
        eTransTypeMotSetup = 0,
        eTransTypeMotUpdate = 1,
        eTransTypeProgSetup = 2,
        eTransTypeProgUpdate = 3,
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
    f32 mMaxDist;  // offset: 0xa4
    f32 mDistance;  // offset: 0xa8
    f32 mSpeed;  // offset: 0xac
    eCollType mCollType;  // offset: 0xb0
    bool mIsUpdateWire;  // offset: 0xb4
    u32 mLoopMotNo;  // offset: 0xb8
    bool mIsCameraOnce;  // offset: 0xbc
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob02Custom12Success : public cJob02Custom12SuccessBase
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
    virtual void createTargetPosQuat(MtVector3& targetPos, MtQuaternion& targetQuat, const uDDOModel& target);  // vtable slot 18
public:
    static MyDTI DTI;
};

class cJob02Custom14 : public cJob02WireThrowCustomBase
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
    cJob02Custom14();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mCreateTargetAngle;  // offset: 0xa4
    f32 mCreateTargetRange;  // offset: 0xa8
    bool mIsWideLock;  // offset: 0xac
public:
    static MyDTI DTI;
private:
    static const u32 WIRE_NODE_INDEX = 1;
};

class cJob02Custom14_Air : public cJob02WireThrowCustomBase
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
    cJob02Custom14_Air();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mCreateTargetAngle;  // offset: 0xa4
    f32 mCreateTargetRange;  // offset: 0xa8
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xb0
    bool mIsWideLock;  // offset: 0xb8
public:
    static MyDTI DTI;
private:
    static const u32 WIRE_NODE_INDEX = 1;
};

class cJob02Custom14_ZentyuBase : public cJob02WireThrowCustomBase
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
    cJob02Custom14_ZentyuBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    bool mIsLand;  // offset: 0xa4
    f32 mSpeed;  // offset: 0xa8
    s32 mJumpParamNo;  // offset: 0xac
    u64 mPreOst;  // offset: 0xb0
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuLoop : public cJob02WireThrowCustomBase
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
    cJob02Custom14_ZentyuLoop();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool checkTargetFront(const MtVector3& targetPos);
public:
    static MyDTI DTI;
};

class cJob02Custom14_Zentyu_Down : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_Zentyu_Down();
public:
    static MyDTI DTI;
};

class cJob02Custom14_Zentyu_DownDown : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_Zentyu_DownDown();
public:
    static MyDTI DTI;
};

class cJob02Custom14_Zentyu_Mid : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_Zentyu_Mid();
public:
    static MyDTI DTI;
};

class cJob02Custom14_Zentyu_UP : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_Zentyu_UP();
public:
    static MyDTI DTI;
};

class cJob02Custom14_Zentyu_UPUP : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_Zentyu_UPUP();
public:
    static MyDTI DTI;
};

class cJob02WireJumpBase : public cJob02WireBase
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
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
protected:
    f32 mSpeed;  // offset: 0x44
    MtVector3 mTargetPos;  // offset: 0x50
    u64 mPreMoveStatus;  // offset: 0x60
    u32 mMoveMotNoBottom;  // offset: 0x68
    u32 mMoveMotNoTop;  // offset: 0x6c
    f32 mWireJumpTime;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cJob02WireJumpHitKick : public cJob02WireBase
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

class cJob02WireJumpHitLand : public cJob02WireBase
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

class cJob02WireJumpThroughLand : public cJob02WireBase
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

class cJob02WireLand : public cJob02WireBase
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

class cJob02WireReady : public cJob02WireBase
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
    bool mIsConstHand;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cJob02WireReadyEnd : public cJob02WireBase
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
    bool mIsHandConst;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cJob02WireThrow : public cJob02WireThrowBase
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
    MtVector3 mThrowDir;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cJob02WireThrowAir : public cJob02WireThrowBase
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xa8
public:
    static MyDTI DTI;
};

class cJob02WireWait : public cJob02WireBase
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
public:
    static MyDTI DTI;
};

class cJob02WireWaitAir : public cJob02WireBase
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

class cJob02Custom05JumpWire : public cJob02Custom05WireThrowBase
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xb8
    MtVector3 mBackupVelocity;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob02Custom05JumpWireAir : public cJob02Custom05WireThrowBase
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuAir_Down : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_ZentyuAir_Down();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuAir_DownDown : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_ZentyuAir_DownDown();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuAir_Mid : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_ZentyuAir_Mid();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuAir_UP : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_ZentyuAir_UP();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02Custom14_ZentyuAir_UPUP : public cJob02Custom14_ZentyuBase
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
    cJob02Custom14_ZentyuAir_UPUP();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob02WireJump : public cJob02WireJumpBase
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

class cJob02WireJumpAir : public cJob02WireJumpBase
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

inline void* cJob02AttackAirL00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02AttackAirLLand00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02AttackAirS00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02AttackAirS01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02AttackDelayCombo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02AttackL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cJob02AttackL::getLoopMax() const {
    return this->mLoopMax;
}

inline u32 cJob02AttackL::getLoopCnt() const {
    return this->mLoopCount;
}

inline void* cJob02AttackLEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02ClimeEnemyAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02ClimeEnemyAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom01Base::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom01_attack01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom02Begin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom02Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom03::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom03_Attack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom03_AvoidAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom04PullUp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom04WireThrow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom05DropAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom05JumpWire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom05JumpWireAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom05Land::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom05WireThrowBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom06::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom07::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom07Air::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom07Air_Failed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom07Air_Jump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom07_Failed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom07_Jump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom08::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom08_Ignite::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom08_Ignite_Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom09::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom09Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom09Land::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom10::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom10Fall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom10Slide::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom11::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom11End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom11Start::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom12::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom12End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom12Success::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom12SuccessBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom12SuccessLarge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom13::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom13::cJob02Custom13() {
}

inline void* cJob02Custom13_Air::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom13_Air::cJob02Custom13_Air() {
}

inline void* cJob02Custom13_Air2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom13_Air2::cJob02Custom13_Air2() {
}

inline void* cJob02Custom14::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Air::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Stop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom14_Stop::cJob02Custom14_Stop() {
}

inline void* cJob02Custom14_UpperCut::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom14_UpperCut::cJob02Custom14_UpperCut() {
}

inline void* cJob02Custom14_ZentyuAir_Down::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_ZentyuAir_DownDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_ZentyuAir_Mid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_ZentyuAir_UP::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_ZentyuAir_UPUP::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_ZentyuBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_ZentyuLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom14_ZentyuLand::cJob02Custom14_ZentyuLand() {
}

inline void* cJob02Custom14_ZentyuLandFnish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob02Custom14_ZentyuLandFnish::cJob02Custom14_ZentyuLandFnish() {
}

inline void* cJob02Custom14_ZentyuLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Zentyu_Down::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Zentyu_DownDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Zentyu_Mid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Zentyu_UP::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Custom14_Zentyu_UPUP::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02Evasion00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02EvasionFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02FallFromCS06::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02SecondJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WallJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WallJumpPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJumpAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJumpBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJumpFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJumpHitKick::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJumpHitLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireJumpThroughLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireReady::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireReadyEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireThrow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireThrowAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob02WireWaitAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cAction.h"
#include "cStateHuman.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sLockOnManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"

template <typename ParentClass>
const MtDTI& cJob02WireTemplate<ParentClass>::getDTI() const {
    return cJob02WireTemplate<ParentClass>::DTI;
}

template <typename ParentClass>
inline bool cJob02WireTemplate<ParentClass>::checkWireModel() const {
    uJobEquip* pMod = this->mpHuman->getWireModel();
    return pMod != nullptr;
}

template <typename ParentClass>
inline void* cJob02WireTemplate<ParentClass>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireTemplate<ParentClass>::DTI)->memAlloc(sz, align, ::cJob02WireTemplate<ParentClass>::DTI.MtDTI::getID());
}

template <typename ParentClass>
inline void cJob02WireTemplate<ParentClass>::getHandJointPos(MtVector3& handPos) {
    handPos = this->mpModel->mPos;
    uModel::Joint* pJnt = this->mpModel->getJointFromNo(nHuman::JOINT_RIGHT_HAND);
    if (pJnt != nullptr) {
        handPos = pJnt->getWorldPos();
        handPos += pJnt->mWmat.m[0].normalizeFast() * -8.0f;
    }
}

template <typename ParentClass>
const MtDTI& cJob02WireThrowTemplate<ParentClass>::getDTI() const {
    return DTI;
}

template <typename ParentClass>
inline bool cJob02WireThrowTemplate<ParentClass>::isCreateWireNode() const {
    return (mIsThrowMove && !mIsReverse && !mIsCatch) || mIsWireScrHitNow;
}

template <typename ParentClass>
inline MtAllocator* cJob02WireThrowTemplate<ParentClass>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(DTI);
}

template <typename ParentClass>
inline void* cJob02WireThrowTemplate<ParentClass>::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, DTI.getID());
}

inline void cJob02Custom01::updateMoveAndPos() {
    mMoveSpeed += mMoveAcc * mpHuman->getDeltaTime();
    MtVector3 vel = mMoveDir * mMoveSpeed;
    mpHuman->mVelocity.x = vel.x;
    mpHuman->mVelocity.z = vel.z;
}

inline cStateJob02_CS01* cJob02Custom01Base::getCurrentStateCS01() const {
    return static_cast<cStateJob02_CS01*>(mpHuman->getActionState());
}

inline cGeneralPoint* cJob02Custom01_attack01::getAttackTargetPtr() {
    cGeneralPoint* pGp = const_cast<cGeneralPoint*>(mpHuman->mpKeyCommand->getAttackLockOnTarget().get());
    if (pGp == nullptr) {
        f32 dist = mpHuman->getJobAdjustParam(30);
        cpLockOn::cLockOnTarget* pLock = sLockOnManager::getInstance()->searchLockOnTarget(mpHuman, cpLockOn::MODE_NEAREST, dist, -1.0f, 0, 0.0f, nullptr);
        pGp = pLock;
    }
    return pGp;
}

inline void cJob02Custom06::ReduceStamina(u32 index, u32 number) {
    if (mpHuman->isMaster()) {
        mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, index, number, false);
    }
}

inline cJob02Custom12::cJob02Custom12() : mIsForce(false), mReceptionTimer(0.0f) {
}

inline MtAllocator* cJob02Custom12::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom12::DTI);
}

inline void* cJob02Custom12::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom12::DTI.::MtDTI::getID());
}

inline cJob02Custom12SuccessBase::cJob02Custom12SuccessBase() : mOrgQuat(MtQuaternion::Identity), mOrgPos(MtVector3::Zero), mTimer(0.0f), mConstJointNo(-1), mShotIndex(-1), mJumpIndex(0xFFFFFFFFu) {
}

inline cJob02Custom14::cJob02Custom14() {
    // unproven
}

inline MtAllocator* cJob02Custom14::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14::DTI);
}

inline void* cJob02Custom14::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14::DTI.::MtDTI::getID());
}

inline cJob02Custom14_Air::cJob02Custom14_Air() {
    // unproven
}

inline MtAllocator* cJob02Custom14_Air::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Air::DTI);
}

inline void* cJob02Custom14_Air::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_Air::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuAir_Down::cJob02Custom14_ZentyuAir_Down() {
    mIsLand = false;
    mJumpParamNo = 90;
    mPreOst = 2;
}

inline MtAllocator* cJob02Custom14_ZentyuAir_Down::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_Down::DTI);
}

inline void* cJob02Custom14_ZentyuAir_Down::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuAir_Down::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuAir_DownDown::cJob02Custom14_ZentyuAir_DownDown() {
    mIsLand = false;
    mJumpParamNo = 91;
    mPreOst = 2;
}

inline MtAllocator* cJob02Custom14_ZentyuAir_DownDown::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_DownDown::DTI);
}

inline void* cJob02Custom14_ZentyuAir_DownDown::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuAir_DownDown::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuAir_Mid::cJob02Custom14_ZentyuAir_Mid() {
    mIsLand = false;
    mJumpParamNo = 89;
    mPreOst = 2;
}

inline MtAllocator* cJob02Custom14_ZentyuAir_Mid::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_Mid::DTI);
}

inline void* cJob02Custom14_ZentyuAir_Mid::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuAir_Mid::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuAir_UP::cJob02Custom14_ZentyuAir_UP() {
    mIsLand = false;
    mJumpParamNo = 88;
    mPreOst = 2;
}

inline MtAllocator* cJob02Custom14_ZentyuAir_UP::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_UP::DTI);
}

inline void* cJob02Custom14_ZentyuAir_UP::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuAir_UP::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuAir_UPUP::cJob02Custom14_ZentyuAir_UPUP() {
    mIsLand = false;
    mJumpParamNo = 87;
    mPreOst = 2;
}

inline MtAllocator* cJob02Custom14_ZentyuAir_UPUP::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_UPUP::DTI);
}

inline void* cJob02Custom14_ZentyuAir_UPUP::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuAir_UPUP::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuBase::cJob02Custom14_ZentyuBase() {
    mJumpParamNo = 88;
    mPreOst = 1;
    mSpeed = 0.0f;
    mIsLand = true;
}

inline MtAllocator* cJob02Custom14_ZentyuBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuBase::DTI);
}

inline void* cJob02Custom14_ZentyuBase::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuBase::DTI.::MtDTI::getID());
}

inline cJob02Custom14_ZentyuLoop::cJob02Custom14_ZentyuLoop() {
    // unproven
}

inline MtAllocator* cJob02Custom14_ZentyuLoop::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuLoop::DTI);
}

inline void* cJob02Custom14_ZentyuLoop::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_ZentyuLoop::DTI.::MtDTI::getID());
}

inline cJob02Custom14_Zentyu_Down::cJob02Custom14_Zentyu_Down() {
    mIsLand = true;
    mJumpParamNo = 85;
    mPreOst = 1;
}

inline MtAllocator* cJob02Custom14_Zentyu_Down::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_Down::DTI);
}

inline void* cJob02Custom14_Zentyu_Down::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_Zentyu_Down::DTI.::MtDTI::getID());
}

inline cJob02Custom14_Zentyu_DownDown::cJob02Custom14_Zentyu_DownDown() {
    mIsLand = true;
    mJumpParamNo = 86;
    mPreOst = 1;
}

inline MtAllocator* cJob02Custom14_Zentyu_DownDown::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_DownDown::DTI);
}

inline void* cJob02Custom14_Zentyu_DownDown::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_Zentyu_DownDown::DTI.::MtDTI::getID());
}

inline cJob02Custom14_Zentyu_Mid::cJob02Custom14_Zentyu_Mid() {
    mIsLand = true;
    mJumpParamNo = 84;
    mPreOst = 1;
}

inline MtAllocator* cJob02Custom14_Zentyu_Mid::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_Mid::DTI);
}

inline void* cJob02Custom14_Zentyu_Mid::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_Zentyu_Mid::DTI.::MtDTI::getID());
}

inline cJob02Custom14_Zentyu_UP::cJob02Custom14_Zentyu_UP() {
    mIsLand = true;
    mJumpParamNo = 83;
    mPreOst = 1;
}

inline MtAllocator* cJob02Custom14_Zentyu_UP::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_UP::DTI);
}

inline void* cJob02Custom14_Zentyu_UP::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_Zentyu_UP::DTI.::MtDTI::getID());
}

inline cJob02Custom14_Zentyu_UPUP::cJob02Custom14_Zentyu_UPUP() {
    mIsLand = true;
    mJumpParamNo = 82;
    mPreOst = 1;
}

inline MtAllocator* cJob02Custom14_Zentyu_UPUP::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_UPUP::DTI);
}

inline void* cJob02Custom14_Zentyu_UPUP::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob02Custom14_Zentyu_UPUP::DTI.::MtDTI::getID());
}

inline f32 cJob02Evasion00::getRotSpeed() {
    f32 rot = mpHuman->getJobAdjustParam(15);
    s32 level;
    s32 param;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0103, level, param, 0)) {
        rot += static_cast<f32>(param);
    }
    return rot;
}

inline void* cJob02AttackAirL00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackAirL00::DTI)->memAlloc(sz, align, ::cJob02AttackAirL00::DTI.::MtDTI::getID());
}

inline void cJob02AttackAirL00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackAirL00::DTI)->memFree(p_addr);
}

inline void* cJob02AttackAirLLand00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackAirLLand00::DTI)->memAlloc(sz, align, ::cJob02AttackAirLLand00::DTI.::MtDTI::getID());
}

inline void cJob02AttackAirLLand00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackAirLLand00::DTI)->memFree(p_addr);
}

inline void* cJob02AttackAirS00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackAirS00::DTI)->memAlloc(sz, align, ::cJob02AttackAirS00::DTI.::MtDTI::getID());
}

inline void cJob02AttackAirS00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackAirS00::DTI)->memFree(p_addr);
}

inline void* cJob02AttackAirS01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackAirS01::DTI)->memAlloc(sz, align, ::cJob02AttackAirS01::DTI.::MtDTI::getID());
}

inline void cJob02AttackAirS01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackAirS01::DTI)->memFree(p_addr);
}

inline void* cJob02AttackDelayCombo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackDelayCombo::DTI)->memAlloc(sz, align, ::cJob02AttackDelayCombo::DTI.::MtDTI::getID());
}

inline void cJob02AttackDelayCombo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackDelayCombo::DTI)->memFree(p_addr);
}

inline void* cJob02AttackL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackL::DTI)->memAlloc(sz, align, ::cJob02AttackL::DTI.::MtDTI::getID());
}

inline void cJob02AttackL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackL::DTI)->memFree(p_addr);
}

inline void* cJob02AttackLEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackLEnd::DTI)->memAlloc(sz, align, ::cJob02AttackLEnd::DTI.::MtDTI::getID());
}

inline void cJob02AttackLEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackLEnd::DTI)->memFree(p_addr);
}

inline void* cJob02AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackS::DTI)->memAlloc(sz, align, ::cJob02AttackS::DTI.::MtDTI::getID());
}

inline void cJob02AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackS::DTI)->memFree(p_addr);
}

inline void* cJob02ClimeEnemyAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02ClimeEnemyAttack::DTI)->memAlloc(sz, align, ::cJob02ClimeEnemyAttack::DTI.::MtDTI::getID());
}

inline void cJob02ClimeEnemyAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02ClimeEnemyAttack::DTI)->memFree(p_addr);
}

inline void* cJob02ClimeEnemyAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02ClimeEnemyAttackEnd::DTI)->memAlloc(sz, align, ::cJob02ClimeEnemyAttackEnd::DTI.::MtDTI::getID());
}

inline void cJob02ClimeEnemyAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02ClimeEnemyAttackEnd::DTI)->memFree(p_addr);
}

inline void* cJob02Custom01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom01::DTI)->memAlloc(sz, align, ::cJob02Custom01::DTI.::MtDTI::getID());
}

inline void cJob02Custom01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom01::DTI)->memFree(p_addr);
}

inline void* cJob02Custom01Base::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom01Base::DTI)->memAlloc(sz, align, ::cJob02Custom01Base::DTI.::MtDTI::getID());
}

inline void cJob02Custom01Base::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom01Base::DTI)->memFree(p_addr);
}

inline void* cJob02Custom01_attack01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom01_attack01::DTI)->memAlloc(sz, align, ::cJob02Custom01_attack01::DTI.::MtDTI::getID());
}

inline void cJob02Custom01_attack01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom01_attack01::DTI)->memFree(p_addr);
}

inline void* cJob02Custom02Begin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom02Begin::DTI)->memAlloc(sz, align, ::cJob02Custom02Begin::DTI.::MtDTI::getID());
}

inline void cJob02Custom02Begin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom02Begin::DTI)->memFree(p_addr);
}

inline void* cJob02Custom02Finish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom02Finish::DTI)->memAlloc(sz, align, ::cJob02Custom02Finish::DTI.::MtDTI::getID());
}

inline void cJob02Custom02Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom02Finish::DTI)->memFree(p_addr);
}

inline void* cJob02Custom03::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom03::DTI)->memAlloc(sz, align, ::cJob02Custom03::DTI.::MtDTI::getID());
}

inline void cJob02Custom03::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom03::DTI)->memFree(p_addr);
}

inline void* cJob02Custom03_Attack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom03_Attack::DTI)->memAlloc(sz, align, ::cJob02Custom03_Attack::DTI.::MtDTI::getID());
}

inline void cJob02Custom03_Attack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom03_Attack::DTI)->memFree(p_addr);
}

inline void* cJob02Custom03_AvoidAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom03_AvoidAttack::DTI)->memAlloc(sz, align, ::cJob02Custom03_AvoidAttack::DTI.::MtDTI::getID());
}

inline void cJob02Custom03_AvoidAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom03_AvoidAttack::DTI)->memFree(p_addr);
}

inline void* cJob02Custom04PullUp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom04PullUp::DTI)->memAlloc(sz, align, ::cJob02Custom04PullUp::DTI.::MtDTI::getID());
}

inline void cJob02Custom04PullUp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom04PullUp::DTI)->memFree(p_addr);
}

inline void* cJob02Custom04WireThrow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom04WireThrow::DTI)->memAlloc(sz, align, ::cJob02Custom04WireThrow::DTI.::MtDTI::getID());
}

inline void cJob02Custom04WireThrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom04WireThrow::DTI)->memFree(p_addr);
}

inline void* cJob02Custom05DropAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom05DropAttack::DTI)->memAlloc(sz, align, ::cJob02Custom05DropAttack::DTI.::MtDTI::getID());
}

inline void cJob02Custom05DropAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom05DropAttack::DTI)->memFree(p_addr);
}

inline void* cJob02Custom05JumpWire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom05JumpWire::DTI)->memAlloc(sz, align, ::cJob02Custom05JumpWire::DTI.::MtDTI::getID());
}

inline void cJob02Custom05JumpWire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom05JumpWire::DTI)->memFree(p_addr);
}

inline void* cJob02Custom05JumpWireAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom05JumpWireAir::DTI)->memAlloc(sz, align, ::cJob02Custom05JumpWireAir::DTI.::MtDTI::getID());
}

inline void cJob02Custom05JumpWireAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom05JumpWireAir::DTI)->memFree(p_addr);
}

inline void* cJob02Custom05Land::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom05Land::DTI)->memAlloc(sz, align, ::cJob02Custom05Land::DTI.::MtDTI::getID());
}

inline void cJob02Custom05Land::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom05Land::DTI)->memFree(p_addr);
}

inline void* cJob02Custom05WireThrowBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom05WireThrowBase::DTI)->memAlloc(sz, align, ::cJob02Custom05WireThrowBase::DTI.::MtDTI::getID());
}

inline void cJob02Custom05WireThrowBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom05WireThrowBase::DTI)->memFree(p_addr);
}

inline void* cJob02Custom06::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom06::DTI)->memAlloc(sz, align, ::cJob02Custom06::DTI.::MtDTI::getID());
}

inline void cJob02Custom06::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom06::DTI)->memFree(p_addr);
}

inline void* cJob02Custom07::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom07::DTI)->memAlloc(sz, align, ::cJob02Custom07::DTI.::MtDTI::getID());
}

inline void cJob02Custom07::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom07::DTI)->memFree(p_addr);
}

inline void* cJob02Custom07Air::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom07Air::DTI)->memAlloc(sz, align, ::cJob02Custom07Air::DTI.::MtDTI::getID());
}

inline void cJob02Custom07Air::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom07Air::DTI)->memFree(p_addr);
}

inline void* cJob02Custom07Air_Failed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom07Air_Failed::DTI)->memAlloc(sz, align, ::cJob02Custom07Air_Failed::DTI.::MtDTI::getID());
}

inline void cJob02Custom07Air_Failed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom07Air_Failed::DTI)->memFree(p_addr);
}

inline void* cJob02Custom07Air_Jump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom07Air_Jump::DTI)->memAlloc(sz, align, ::cJob02Custom07Air_Jump::DTI.::MtDTI::getID());
}

inline void cJob02Custom07Air_Jump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom07Air_Jump::DTI)->memFree(p_addr);
}

inline void* cJob02Custom07_Failed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom07_Failed::DTI)->memAlloc(sz, align, ::cJob02Custom07_Failed::DTI.::MtDTI::getID());
}

inline void cJob02Custom07_Failed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom07_Failed::DTI)->memFree(p_addr);
}

inline void* cJob02Custom07_Jump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom07_Jump::DTI)->memAlloc(sz, align, ::cJob02Custom07_Jump::DTI.::MtDTI::getID());
}

inline void cJob02Custom07_Jump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom07_Jump::DTI)->memFree(p_addr);
}

inline void* cJob02Custom08::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom08::DTI)->memAlloc(sz, align, ::cJob02Custom08::DTI.::MtDTI::getID());
}

inline void cJob02Custom08::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom08::DTI)->memFree(p_addr);
}

inline void* cJob02Custom08_Ignite::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom08_Ignite::DTI)->memAlloc(sz, align, ::cJob02Custom08_Ignite::DTI.::MtDTI::getID());
}

inline void cJob02Custom08_Ignite::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom08_Ignite::DTI)->memFree(p_addr);
}

inline void* cJob02Custom08_Ignite_Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom08_Ignite_Pre::DTI)->memAlloc(sz, align, ::cJob02Custom08_Ignite_Pre::DTI.::MtDTI::getID());
}

inline void cJob02Custom08_Ignite_Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom08_Ignite_Pre::DTI)->memFree(p_addr);
}

inline void* cJob02Custom09::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom09::DTI)->memAlloc(sz, align, ::cJob02Custom09::DTI.::MtDTI::getID());
}

inline void cJob02Custom09::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom09::DTI)->memFree(p_addr);
}

inline void* cJob02Custom09Finish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom09Finish::DTI)->memAlloc(sz, align, ::cJob02Custom09Finish::DTI.::MtDTI::getID());
}

inline void cJob02Custom09Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom09Finish::DTI)->memFree(p_addr);
}

inline void* cJob02Custom09Land::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom09Land::DTI)->memAlloc(sz, align, ::cJob02Custom09Land::DTI.::MtDTI::getID());
}

inline void cJob02Custom09Land::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom09Land::DTI)->memFree(p_addr);
}

inline void* cJob02Custom10::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom10::DTI)->memAlloc(sz, align, ::cJob02Custom10::DTI.::MtDTI::getID());
}

inline void cJob02Custom10::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom10::DTI)->memFree(p_addr);
}

inline void* cJob02Custom10Fall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom10Fall::DTI)->memAlloc(sz, align, ::cJob02Custom10Fall::DTI.::MtDTI::getID());
}

inline void cJob02Custom10Fall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom10Fall::DTI)->memFree(p_addr);
}

inline void* cJob02Custom10Slide::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom10Slide::DTI)->memAlloc(sz, align, ::cJob02Custom10Slide::DTI.::MtDTI::getID());
}

inline void cJob02Custom10Slide::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom10Slide::DTI)->memFree(p_addr);
}

inline void* cJob02Custom11::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom11::DTI)->memAlloc(sz, align, ::cJob02Custom11::DTI.::MtDTI::getID());
}

inline void cJob02Custom11::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom11::DTI)->memFree(p_addr);
}

inline void* cJob02Custom11End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom11End::DTI)->memAlloc(sz, align, ::cJob02Custom11End::DTI.::MtDTI::getID());
}

inline void cJob02Custom11End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom11End::DTI)->memFree(p_addr);
}

inline void* cJob02Custom11Start::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom11Start::DTI)->memAlloc(sz, align, ::cJob02Custom11Start::DTI.::MtDTI::getID());
}

inline void cJob02Custom11Start::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom11Start::DTI)->memFree(p_addr);
}

inline void cJob02Custom12::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom12::DTI)->memFree(p_addr);
}

inline void* cJob02Custom12End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom12End::DTI)->memAlloc(sz, align, ::cJob02Custom12End::DTI.::MtDTI::getID());
}

inline void cJob02Custom12End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom12End::DTI)->memFree(p_addr);
}

inline void* cJob02Custom12Success::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom12Success::DTI)->memAlloc(sz, align, ::cJob02Custom12Success::DTI.::MtDTI::getID());
}

inline void cJob02Custom12Success::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom12Success::DTI)->memFree(p_addr);
}

inline void* cJob02Custom12SuccessLarge::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom12SuccessLarge::DTI)->memAlloc(sz, align, ::cJob02Custom12SuccessLarge::DTI.::MtDTI::getID());
}

inline void cJob02Custom12SuccessLarge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom12SuccessLarge::DTI)->memFree(p_addr);
}

inline void* cJob02Custom13::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom13::DTI)->memAlloc(sz, align, ::cJob02Custom13::DTI.::MtDTI::getID());
}

inline void cJob02Custom13::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom13::DTI)->memFree(p_addr);
}

inline void* cJob02Custom13_Air::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom13_Air::DTI)->memAlloc(sz, align, ::cJob02Custom13_Air::DTI.::MtDTI::getID());
}

inline void cJob02Custom13_Air::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom13_Air::DTI)->memFree(p_addr);
}

inline void* cJob02Custom13_Air2::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom13_Air2::DTI)->memAlloc(sz, align, ::cJob02Custom13_Air2::DTI.::MtDTI::getID());
}

inline void cJob02Custom13_Air2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom13_Air2::DTI)->memFree(p_addr);
}

inline void cJob02Custom14::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_Air::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Air::DTI)->memFree(p_addr);
}

inline void* cJob02Custom14_Stop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Stop::DTI)->memAlloc(sz, align, ::cJob02Custom14_Stop::DTI.::MtDTI::getID());
}

inline void cJob02Custom14_Stop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Stop::DTI)->memFree(p_addr);
}

inline void* cJob02Custom14_UpperCut::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_UpperCut::DTI)->memAlloc(sz, align, ::cJob02Custom14_UpperCut::DTI.::MtDTI::getID());
}

inline void cJob02Custom14_UpperCut::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_UpperCut::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuAir_Down::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_Down::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuAir_DownDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_DownDown::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuAir_Mid::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_Mid::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuAir_UP::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_UP::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuAir_UPUP::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuAir_UPUP::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuBase::DTI)->memFree(p_addr);
}

inline void* cJob02Custom14_ZentyuLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuLand::DTI)->memAlloc(sz, align, ::cJob02Custom14_ZentyuLand::DTI.::MtDTI::getID());
}

inline void cJob02Custom14_ZentyuLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuLand::DTI)->memFree(p_addr);
}

inline void* cJob02Custom14_ZentyuLandFnish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuLandFnish::DTI)->memAlloc(sz, align, ::cJob02Custom14_ZentyuLandFnish::DTI.::MtDTI::getID());
}

inline void cJob02Custom14_ZentyuLandFnish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuLandFnish::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_ZentyuLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_ZentyuLoop::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_Zentyu_Down::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_Down::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_Zentyu_DownDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_DownDown::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_Zentyu_Mid::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_Mid::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_Zentyu_UP::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_UP::DTI)->memFree(p_addr);
}

inline void cJob02Custom14_Zentyu_UPUP::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Custom14_Zentyu_UPUP::DTI)->memFree(p_addr);
}

inline void* cJob02Evasion00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02Evasion00::DTI)->memAlloc(sz, align, ::cJob02Evasion00::DTI.::MtDTI::getID());
}

inline void cJob02Evasion00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02Evasion00::DTI)->memFree(p_addr);
}

inline void* cJob02EvasionFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02EvasionFall::DTI)->memAlloc(sz, align, ::cJob02EvasionFall::DTI.::MtDTI::getID());
}

inline void cJob02EvasionFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02EvasionFall::DTI)->memFree(p_addr);
}

inline void* cJob02FallFromCS06::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02FallFromCS06::DTI)->memAlloc(sz, align, ::cJob02FallFromCS06::DTI.::MtDTI::getID());
}

inline void cJob02FallFromCS06::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02FallFromCS06::DTI)->memFree(p_addr);
}

inline void* cJob02SecondJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02SecondJump::DTI)->memAlloc(sz, align, ::cJob02SecondJump::DTI.::MtDTI::getID());
}

inline void cJob02SecondJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02SecondJump::DTI)->memFree(p_addr);
}

inline void* cJob02WallJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WallJump::DTI)->memAlloc(sz, align, ::cJob02WallJump::DTI.::MtDTI::getID());
}

inline void cJob02WallJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WallJump::DTI)->memFree(p_addr);
}

inline void* cJob02WallJumpPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WallJumpPre::DTI)->memAlloc(sz, align, ::cJob02WallJumpPre::DTI.::MtDTI::getID());
}

inline void cJob02WallJumpPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WallJumpPre::DTI)->memFree(p_addr);
}

inline void* cJob02WireJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJump::DTI)->memAlloc(sz, align, ::cJob02WireJump::DTI.::MtDTI::getID());
}

inline void cJob02WireJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJump::DTI)->memFree(p_addr);
}

inline void* cJob02WireJumpAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJumpAir::DTI)->memAlloc(sz, align, ::cJob02WireJumpAir::DTI.::MtDTI::getID());
}

inline void cJob02WireJumpAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJumpAir::DTI)->memFree(p_addr);
}

inline void* cJob02WireJumpBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJumpBase::DTI)->memAlloc(sz, align, ::cJob02WireJumpBase::DTI.::MtDTI::getID());
}

inline void cJob02WireJumpBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJumpBase::DTI)->memFree(p_addr);
}

inline void* cJob02WireJumpFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJumpFall::DTI)->memAlloc(sz, align, ::cJob02WireJumpFall::DTI.::MtDTI::getID());
}

inline void cJob02WireJumpFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJumpFall::DTI)->memFree(p_addr);
}

inline void* cJob02WireJumpHitKick::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJumpHitKick::DTI)->memAlloc(sz, align, ::cJob02WireJumpHitKick::DTI.::MtDTI::getID());
}

inline void cJob02WireJumpHitKick::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJumpHitKick::DTI)->memFree(p_addr);
}

inline void* cJob02WireJumpHitLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJumpHitLand::DTI)->memAlloc(sz, align, ::cJob02WireJumpHitLand::DTI.::MtDTI::getID());
}

inline void cJob02WireJumpHitLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJumpHitLand::DTI)->memFree(p_addr);
}

inline void* cJob02WireJumpThroughLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireJumpThroughLand::DTI)->memAlloc(sz, align, ::cJob02WireJumpThroughLand::DTI.::MtDTI::getID());
}

inline void cJob02WireJumpThroughLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireJumpThroughLand::DTI)->memFree(p_addr);
}

inline void* cJob02WireLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireLand::DTI)->memAlloc(sz, align, ::cJob02WireLand::DTI.::MtDTI::getID());
}

inline void cJob02WireLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireLand::DTI)->memFree(p_addr);
}

inline void* cJob02WireReady::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireReady::DTI)->memAlloc(sz, align, ::cJob02WireReady::DTI.::MtDTI::getID());
}

inline void cJob02WireReady::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireReady::DTI)->memFree(p_addr);
}

inline void* cJob02WireReadyEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireReadyEnd::DTI)->memAlloc(sz, align, ::cJob02WireReadyEnd::DTI.::MtDTI::getID());
}

inline void cJob02WireReadyEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireReadyEnd::DTI)->memFree(p_addr);
}

inline void* cJob02WireThrow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireThrow::DTI)->memAlloc(sz, align, ::cJob02WireThrow::DTI.::MtDTI::getID());
}

inline void cJob02WireThrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireThrow::DTI)->memFree(p_addr);
}

inline void* cJob02WireThrowAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireThrowAir::DTI)->memAlloc(sz, align, ::cJob02WireThrowAir::DTI.::MtDTI::getID());
}

inline void cJob02WireThrowAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireThrowAir::DTI)->memFree(p_addr);
}

inline void* cJob02WireWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireWait::DTI)->memAlloc(sz, align, ::cJob02WireWait::DTI.::MtDTI::getID());
}

inline void cJob02WireWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireWait::DTI)->memFree(p_addr);
}

inline void* cJob02WireWaitAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02WireWaitAir::DTI)->memAlloc(sz, align, ::cJob02WireWaitAir::DTI.::MtDTI::getID());
}

inline void cJob02WireWaitAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02WireWaitAir::DTI)->memFree(p_addr);
}
