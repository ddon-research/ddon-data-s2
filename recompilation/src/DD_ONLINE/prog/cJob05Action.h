#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cJumpParamCtrl;
class uHuman;

// Declarations
class cJob05AttackAirS;
class cJob05AttackS;
class cJob05Chant;
class cJob05ClimbEnemyAttackEnd;
class cJob05ClimbEnemyAttackLoop;
class cJob05ClimbEnemyAttackStart;
class cJob05Custom02_Pre;
class cJob05Custom02_Shot;
class cJob05Custom03;
class cJob05Custom03_End;
class cJob05Custom03_Loop;
class cJob05Custom04;
class cJob05Custom04_End;
class cJob05Custom04_Loop;
class cJob05Custom05;
class cJob05Custom05_End;
class cJob05Custom06_Shot;
class cJob05Custom07_Shot;
class cJob05Custom08_CatchEnd;
class cJob05Custom08_CatchFailed;
class cJob05Custom08_CatchLoop;
class cJob05Custom08_CatchSuccess;
class cJob05Custom08_CatchWait;
class cJob05Custom08_Pre;
class cJob05Custom08_Shot;
class cJob05Custom09;
class cJob05Custom09_End;
class cJob05Custom09_Loop;
class cJob05Custom10;
class cJob05Custom10Failed;
class cJob05Custom10Success;
class cJob05Custom11End;
class cJob05Custom11Pre;
class cJob05Custom11Shot;
class cJob05Custom12End;
class cJob05Custom12Failed;
class cJob05Custom12Loop;
class cJob05Custom12Pre;
class cJob05Custom12Shot;
class cJob05Custom12Success;
class cJob05Custom13;
class cJob05Custom13Attack;
class cJob05Custom13Cancel;
class cJob05Custom14;
class cJob05Custom14_End;
class cJob05Custom14_Loop;
class cJob05CustomAnchorLoopBase;
class cJob05EelementEnchant;
class cJob05EelementEnchantAir;
class cJob05EelementEnchantAirPre;
class cJob05EelementEnchantPre;
class cJob05ElementAttackBase;
class cJob05ElementChangeAirLoop;
class cJob05ElementChangeEnd;
class cJob05ElementChangeLoop;
class cJob05ElementEnchantBase;
class cJob05ElementalGuard;
class cJob05GCBackStep;
class cJob05GCHateAttack;
class cJob05GCHateAttackPre;
class cJob05Guard;
class cJob05GuardAir;
class cJob05GuardAirEnd;
class cJob05GuardAirReaction;
class cJob05GuardAirStart;
class cJob05GuardBase;
class cJob05GuardEnd;
class cJob05GuardJump;
class cJob05GuardLand;
class cJob05GuardReaction;
class cJob05GuardStart;
class cJob05LightBase;
class cJob05LightBase_End;
class cJob05LightBase_Loop;
class cJob05ProvokeEnd00;
class cJob05ProvokeEndAir;
class cJob05ProvokeLoop00;
class cJob05ProvokeLoopAir;
class cJob05ProvokeStart;
class cJob5ElementAttack;
class cJob5ElementAttackAir;
class cJob5ElementAttackAirPre;
class cJob5ElementAttackPre;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob05AttackAirS : public cHumanActBase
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

class cJob05AttackS : public cHumanActBase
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

class cJob05Chant : public cHmMagicChantCustomBegin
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

class cJob05ClimbEnemyAttackEnd : public cHumanActEnemyClimbBase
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

class cJob05ClimbEnemyAttackLoop : public cHumanActEnemyClimbBase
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
    f32 mLoopTimeMinimum;  // offset: 0xc0
    f32 mDecForceGage;  // offset: 0xc4
    bool mIsForceGageRest;  // offset: 0xc8
public:
    static MyDTI DTI;
};

class cJob05ClimbEnemyAttackStart : public cHumanActEnemyClimbBase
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
    u32 mSeqCnt;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob05Custom02_Pre : public cHumanCustomBase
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
    bool mIsForceGageRest;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob05Custom02_Shot : public cHumanCustomBase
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

class cJob05Custom05 : public cHumanCustomBase
{
public:
    enum
    {
        STAMINA_INDEX_CS_05 = 8,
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
protected:
    bool mIsForceGageRest;  // offset: 0x41
    f32 mMoveDisMin;  // offset: 0x44
    f32 mMoveDisMax;  // offset: 0x48
    f32 mMoveDis;  // offset: 0x4c
    bool mIsHoming;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob05Custom05_End : public cHumanCustomBase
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
    bool mIsForceGageRest;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob05Custom06_Shot : public cHumanCustomBase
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

class cJob05Custom07_Shot : public cHumanCustomBase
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

class cJob05Custom08_CatchEnd : public cHumanCustomBase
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
    virtual void InitSub() {}  // vtable slot 18
    virtual void MoveSub() {}  // vtable slot 19
    virtual void FinalSub() {}  // vtable slot 20
public:
    static MyDTI DTI;
};

class cJob05Custom08_CatchFailed : public cHumanCustomBase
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
    virtual void InitSub() {}  // vtable slot 18
    virtual void MoveSub() {}  // vtable slot 19
    virtual void FinalSub() {}  // vtable slot 20
public:
    static MyDTI DTI;
};

class cJob05Custom08_CatchSuccess : public cHumanCustomBase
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
    virtual void InitSub() {}  // vtable slot 18
    virtual void MoveSub() {}  // vtable slot 19
    virtual void FinalSub() {}  // vtable slot 20
public:
    static MyDTI DTI;
};

class cJob05Custom08_CatchWait : public cHumanCustomBase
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
    virtual void InitSub() {}  // vtable slot 18
    virtual void MoveSub() {}  // vtable slot 19
    virtual void FinalSub() {}  // vtable slot 20
private:
    f32 mSyncTimer;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob05Custom08_Pre : public cHmMagicChantCustomPreShot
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
    virtual void InitSub() {}  // vtable slot 20
    virtual void MoveSub() {}  // vtable slot 21
    virtual void FinalSub() {}  // vtable slot 22
public:
    static MyDTI DTI;
};

class cJob05Custom08_Shot : public cHmMagicChantCustomShot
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
    cJob05Custom08_Shot();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    virtual void InitSub() {}  // vtable slot 23
    virtual void MoveSub() {}  // vtable slot 24
    virtual void FinalSub() {}  // vtable slot 25
    bool isCatchHit() const;
private:
    u32 mStaminaStep;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class cJob05Custom10 : public cHumanCustomBase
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
    f32 mWaitTimerMin;  // offset: 0x44
    f32 mWaitTimer;  // offset: 0x48
    f32 mJustTimer;  // offset: 0x4c
    bool mIsForce;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob05Custom10Failed : public cHumanCustomBase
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

class cJob05Custom10Success : public cHumanCustomBase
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

class cJob05Custom11End : public cHumanCustomBase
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

class cJob05Custom11Pre : public cHumanCustomBase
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

class cJob05Custom11Shot : public cHumanCustomBase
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
    cJob05Custom11Shot();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTimer;  // offset: 0x44
    f32 mStaminaRate;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob05Custom12End : public cHumanCustomBase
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

class cJob05Custom12Failed : public cHumanCustomBase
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

class cJob05Custom12Pre : public cHmMagicChantCustomPreShot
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

class cJob05Custom12Shot : public cHmMagicChantCustomShot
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
    cJob05Custom12Shot();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    u32 mStaminaStep;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class cJob05Custom12Success : public cHumanCustomBase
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

class cJob05Custom13 : public cHumanCustomBase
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
    MtVector3 mLeftFootOfset;  // offset: 0x50
    MtVector3 mRightFootOfset;  // offset: 0x60
    f32 mTurnAngle;  // offset: 0x70
    f32 mTurnSpeed;  // offset: 0x74
    f32 mTurnFrame;  // offset: 0x78
public:
    static MyDTI DTI;
};

class cJob05Custom13Attack : public cHumanCustomBase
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
    void calcAngleLimit(MtVector3& vec, const MtVector3& base_vec, const f32 limit_angle);
private:
    bool mFlgAdv;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob05Custom13Cancel : public cHumanCustomBase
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

class cJob05CustomAnchorLoopBase : public cHumanCustomBase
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
    cJob05CustomAnchorLoopBase();
protected:
    bool isMove() const;
    u32 selectMoveMot(f32 angle) const;
    void updateSpeedAndQuat();
protected:
    u32 mWaitMotNo;  // offset: 0x44
    f32 mWalkSpeed;  // offset: 0x48
    f32 mEffectiveRange;  // offset: 0x4c
    s32 mStaminaID;  // offset: 0x50
    u32 mMotNoF;  // offset: 0x54
    u32 mMotNoB;  // offset: 0x58
    u32 mMotNoL;  // offset: 0x5c
    u32 mMotNoR;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cJob05EelementEnchantAirPre : public cHumanActBase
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

class cJob05EelementEnchantPre : public cHumanActBase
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

class cJob05ElementAttackBase : public cHumanActBase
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
    void requestShot(uHuman& human);
public:
    static MyDTI DTI;
};

class cJob05ElementChangeAirLoop : public cHumanActBase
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

class cJob05ElementChangeEnd : public cHumanActBase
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
    u32 mEffIndex;  // offset: 0x44
    u32 mSEIndex;  // offset: 0x48
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob05ElementChangeLoop : public cHumanActBase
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

class cJob05ElementEnchantBase : public cHumanActBase
{
public:
    enum SHEL_GROUP
    {
        SHELL_GROUP_ENCHANT_STLENGTH = 1,
        SHELL_GROUP_ENCHANT_WEEKNESS = 6,
    };
    enum SHELL_TYPE
    {
        SHELL_TYPE_ENCHANT_FIRE = 0,
        SHELL_TYPE_ENCHANT_ICE = 1,
        SHELL_TYPE_ENCHANT_THUNDER = 2,
        SHELL_TYPE_ENCHANT_HOLY = 3,
        SHELL_TYPE_ENCHANT_DARK = 4,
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
    void requestShot(uHuman& human);
public:
    static MyDTI DTI;
};

class cJob05ElementalGuard : public cHumanCustomBase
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

class cJob05GCHateAttackPre : public cHumanActBase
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
    u32 mSeqCnt;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob05GuardBase : public cHumanActBase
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

class cJob05GuardEnd : public cJob05GuardBase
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

class cJob05GuardJump : public cJob05GuardBase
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

class cJob05GuardLand : public cJob05GuardBase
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

class cJob05GuardReaction : public cJob05GuardBase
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

class cJob05GuardStart : public cJob05GuardBase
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

class cJob05LightBase : public cHumanCustomBase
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

class cJob05LightBase_End : public cHumanCustomBase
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

class cJob05LightBase_Loop : public cHumanCustomBase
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
    virtual void makeLightActionParam();  // vtable slot 18
    virtual void makeShellIndex(s32& shellIndex);  // vtable slot 19
protected:
    bool mIsForceGageRest;  // offset: 0x41
    bool mIsBuildUp;  // offset: 0x42
    s32 mStaminaIndex_Init;  // offset: 0x44
    s32 mStaminaIndex_Loop;  // offset: 0x48
    f32 mLoopTimeMinimum;  // offset: 0x4c
    f32 mDecForceGage;  // offset: 0x50
    s32 mShlGroupNo;  // offset: 0x54
    u32 mShotIndex;  // offset: 0x58
    u32 mEffIndex;  // offset: 0x5c
    u32 mEffElement;  // offset: 0x60
    u32 mEffElementFroce;  // offset: 0x64
    s32 mEffJointNo;  // offset: 0x68
    u32 mEndActionNo;  // offset: 0x6c
private:
    bool mIsMove;  // offset: 0x70
    MtVector3 mTurnResult;  // offset: 0x80
    f32 mVibrationTime;  // offset: 0x90
public:
    static MyDTI DTI;
};

class cJob05ProvokeEnd00 : public cHumanActBase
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

class cJob05ProvokeEndAir : public cHumanActBase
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

class cJob05ProvokeLoop00 : public cHumanActBase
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
    bool mIsMove;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob05ProvokeLoopAir : public cHumanActBase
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

class cJob05ProvokeStart : public cHumanActBase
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

class cJob5ElementAttack : public cJob05ElementAttackBase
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

class cJob5ElementAttackAir : public cJob05ElementAttackBase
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

class cJob5ElementAttackAirPre : public cHumanActBase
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
    u32 mSeqCnt;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob5ElementAttackPre : public cHumanActBase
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
    u32 mSeqCnt;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob05Custom03 : public cJob05LightBase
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
public:
    static MyDTI DTI;
};

class cJob05Custom03_End : public cJob05LightBase_End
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
public:
    static MyDTI DTI;
};

class cJob05Custom03_Loop : public cJob05LightBase_Loop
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
public:
    static MyDTI DTI;
};

class cJob05Custom04 : public cJob05LightBase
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
public:
    static MyDTI DTI;
};

class cJob05Custom04_End : public cJob05LightBase_End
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
public:
    static MyDTI DTI;
};

class cJob05Custom04_Loop : public cJob05LightBase_Loop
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
public:
    static MyDTI DTI;
};

class cJob05Custom08_CatchLoop : public cJob05CustomAnchorLoopBase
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

class cJob05Custom09 : public cJob05LightBase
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
public:
    static MyDTI DTI;
};

class cJob05Custom09_End : public cJob05LightBase_End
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
public:
    static MyDTI DTI;
};

class cJob05Custom09_Loop : public cJob05LightBase_Loop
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
    virtual void makeShellIndex(s32& shellIndex);  // vtable slot 19
public:
    static MyDTI DTI;
};

class cJob05Custom12Loop : public cJob05CustomAnchorLoopBase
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

class cJob05Custom14 : public cJob05LightBase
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
public:
    static MyDTI DTI;
};

class cJob05Custom14_End : public cJob05LightBase_End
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
public:
    static MyDTI DTI;
};

class cJob05Custom14_Loop : public cJob05LightBase_Loop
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
public:
    static MyDTI DTI;
};

class cJob05EelementEnchant : public cJob05ElementEnchantBase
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

class cJob05EelementEnchantAir : public cJob05ElementEnchantBase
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

class cJob05GCBackStep : public cJob05GuardBase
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
    cJob05GCBackStep();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mAbilityRate;  // offset: 0x44
    MtVector3 mPrevTransOld;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob05GCHateAttack : public cJob05GuardBase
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

class cJob05Guard : public cJob05GuardBase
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
    bool mIsMove;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob05GuardAir : public cJob05GuardBase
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

class cJob05GuardAirEnd : public cJob05GuardBase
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

class cJob05GuardAirReaction : public cJob05GuardBase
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

class cJob05GuardAirStart : public cJob05GuardBase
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

inline void* cJob05AttackAirS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Chant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ClimbEnemyAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ClimbEnemyAttackLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ClimbEnemyAttackStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom02_Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom02_Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom03::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom03_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom03_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom04::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom04_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom04_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom05::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom05_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom06_Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom07_Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_CatchEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_CatchFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_CatchLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_CatchSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_CatchWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom08_Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom09::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom09_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom09_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom10::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom10Failed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom10Success::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom11End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom11Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom11Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom12End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom12Failed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom12Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom12Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom12Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom12Success::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom13::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom13Attack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom13Cancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom14::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom14_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Custom14_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05CustomAnchorLoopBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05EelementEnchant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05EelementEnchantAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05EelementEnchantAirPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05EelementEnchantPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ElementAttackBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ElementChangeAirLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ElementChangeEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ElementChangeLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ElementEnchantBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ElementalGuard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GCBackStep::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GCHateAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GCHateAttackPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05Guard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardAirEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardAirReaction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardAirStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardReaction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05GuardStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05LightBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05LightBase_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05LightBase_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ProvokeEnd00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ProvokeEndAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ProvokeLoop00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ProvokeLoopAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob05ProvokeStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob5ElementAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob5ElementAttackAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob5ElementAttackAirPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob5ElementAttackPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cJob05Custom08_Shot::cJob05Custom08_Shot() {
    mStaminaStep = 0;
}

inline MtAllocator* cJob05Custom08_Shot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_Shot::DTI);
}

inline void* cJob05Custom08_Shot::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob05Custom08_Shot::DTI.::MtDTI::getID());
}

inline cJob05Custom11Shot::cJob05Custom11Shot() : mTimer(0.0f), mStaminaRate(0.0f) {
}

inline MtAllocator* cJob05Custom11Shot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom11Shot::DTI);
}

inline void* cJob05Custom11Shot::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob05Custom11Shot::DTI.::MtDTI::getID());
}

inline cJob05Custom12Shot::cJob05Custom12Shot() : mStaminaStep(0) {
}

inline MtAllocator* cJob05Custom12Shot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom12Shot::DTI);
}

inline void* cJob05Custom12Shot::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob05Custom12Shot::DTI.::MtDTI::getID());
}

inline void cJob05Custom13Attack::calcAngleLimit(MtVector3& vec, const MtVector3& base_vec, const f32 limit_angle) {
    if (limit_angle < 1.1920929e-07f) {
        return;
    }
    f32 delta = nDDOMath::calcAngleSign(base_vec, vec, MtVector3::AxisY);
    if (limit_angle > fabsf(delta)) {
        return;
    }
    MtMatrix mat;
    mat.setRotateY(delta > 0.0f ? limit_angle : -limit_angle);
    vec = base_vec.transformNormal(mat);
}

inline cJob05CustomAnchorLoopBase::cJob05CustomAnchorLoopBase() : mWaitMotNo(0xFFFFFFFFu), mWalkSpeed(0.0f), mEffectiveRange(0.0f), mStaminaID(-1), mMotNoF(nHuman::MOT_JOB05_BIND_ANCHOR_WALK_F), mMotNoB(nHuman::MOT_JOB05_BIND_ANCHOR_WALK_B), mMotNoL(nHuman::MOT_JOB05_BIND_ANCHOR_WALK_L), mMotNoR(nHuman::MOT_JOB05_BIND_ANCHOR_WALK_R) {
}

inline bool cJob05CustomAnchorLoopBase::isMove() const {
    bool isMove = false;
    cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
    if (mpHuman->isMaster()) {
        if (moveInfo.type != cpInput::MV_NONE) {
            isMove = true;
        }
    } else {
        f32 checkDisSq = mWalkSpeed * mWalkSpeed * 1.5f;
        MtVector3 targetPos = mpHuman->getContextInterface().getNetPos();
        f32 lengthSq = (targetPos - mpModel->getPos()).lengthSq();
        if (lengthSq >= checkDisSq) {
            isMove = true;
        }
    }
    return isMove;
}

inline u32 cJob05CustomAnchorLoopBase::selectMoveMot(f32 angle) const {
    u32 motNo = mMotNoF;
    if (angle > -0.785398185f && angle < 0.785398185f) {
        motNo = mMotNoF;
    } else if (angle < -2.3561945f || angle > 2.3561945f) {
        motNo = mMotNoB;
    } else if (angle > 0.785398185f && angle < 2.3561945f) {
        motNo = mMotNoL;
    } else {
        motNo = mMotNoR;
    }
    return motNo;
}

inline cJob05GCBackStep::cJob05GCBackStep() {
    mAbilityRate = 1.0f;
    mPrevTransOld = MtVector3::Zero;
}

inline MtAllocator* cJob05GCBackStep::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob05GCBackStep::DTI);
}

inline void* cJob05GCBackStep::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob05GCBackStep::DTI.::MtDTI::getID());
}

inline void* cJob05AttackAirS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05AttackAirS::DTI)->memAlloc(sz, align, ::cJob05AttackAirS::DTI.::MtDTI::getID());
}

inline void cJob05AttackAirS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05AttackAirS::DTI)->memFree(p_addr);
}

inline void* cJob05AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05AttackS::DTI)->memAlloc(sz, align, ::cJob05AttackS::DTI.::MtDTI::getID());
}

inline void cJob05AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05AttackS::DTI)->memFree(p_addr);
}

inline void* cJob05Chant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Chant::DTI)->memAlloc(sz, align, ::cJob05Chant::DTI.::MtDTI::getID());
}

inline void cJob05Chant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Chant::DTI)->memFree(p_addr);
}

inline void* cJob05ClimbEnemyAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ClimbEnemyAttackEnd::DTI)->memAlloc(sz, align, ::cJob05ClimbEnemyAttackEnd::DTI.::MtDTI::getID());
}

inline void cJob05ClimbEnemyAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ClimbEnemyAttackEnd::DTI)->memFree(p_addr);
}

inline void* cJob05ClimbEnemyAttackLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ClimbEnemyAttackLoop::DTI)->memAlloc(sz, align, ::cJob05ClimbEnemyAttackLoop::DTI.::MtDTI::getID());
}

inline void cJob05ClimbEnemyAttackLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ClimbEnemyAttackLoop::DTI)->memFree(p_addr);
}

inline void* cJob05ClimbEnemyAttackStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ClimbEnemyAttackStart::DTI)->memAlloc(sz, align, ::cJob05ClimbEnemyAttackStart::DTI.::MtDTI::getID());
}

inline void cJob05ClimbEnemyAttackStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ClimbEnemyAttackStart::DTI)->memFree(p_addr);
}

inline void* cJob05Custom02_Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom02_Pre::DTI)->memAlloc(sz, align, ::cJob05Custom02_Pre::DTI.::MtDTI::getID());
}

inline void cJob05Custom02_Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom02_Pre::DTI)->memFree(p_addr);
}

inline void* cJob05Custom02_Shot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom02_Shot::DTI)->memAlloc(sz, align, ::cJob05Custom02_Shot::DTI.::MtDTI::getID());
}

inline void cJob05Custom02_Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom02_Shot::DTI)->memFree(p_addr);
}

inline void* cJob05Custom03::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom03::DTI)->memAlloc(sz, align, ::cJob05Custom03::DTI.::MtDTI::getID());
}

inline void cJob05Custom03::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom03::DTI)->memFree(p_addr);
}

inline void* cJob05Custom03_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom03_End::DTI)->memAlloc(sz, align, ::cJob05Custom03_End::DTI.::MtDTI::getID());
}

inline void cJob05Custom03_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom03_End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom03_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom03_Loop::DTI)->memAlloc(sz, align, ::cJob05Custom03_Loop::DTI.::MtDTI::getID());
}

inline void cJob05Custom03_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom03_Loop::DTI)->memFree(p_addr);
}

inline void* cJob05Custom04::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom04::DTI)->memAlloc(sz, align, ::cJob05Custom04::DTI.::MtDTI::getID());
}

inline void cJob05Custom04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom04::DTI)->memFree(p_addr);
}

inline void* cJob05Custom04_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom04_End::DTI)->memAlloc(sz, align, ::cJob05Custom04_End::DTI.::MtDTI::getID());
}

inline void cJob05Custom04_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom04_End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom04_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom04_Loop::DTI)->memAlloc(sz, align, ::cJob05Custom04_Loop::DTI.::MtDTI::getID());
}

inline void cJob05Custom04_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom04_Loop::DTI)->memFree(p_addr);
}

inline void* cJob05Custom05::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom05::DTI)->memAlloc(sz, align, ::cJob05Custom05::DTI.::MtDTI::getID());
}

inline void cJob05Custom05::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom05::DTI)->memFree(p_addr);
}

inline void* cJob05Custom05_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom05_End::DTI)->memAlloc(sz, align, ::cJob05Custom05_End::DTI.::MtDTI::getID());
}

inline void cJob05Custom05_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom05_End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom06_Shot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom06_Shot::DTI)->memAlloc(sz, align, ::cJob05Custom06_Shot::DTI.::MtDTI::getID());
}

inline void cJob05Custom06_Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom06_Shot::DTI)->memFree(p_addr);
}

inline void* cJob05Custom07_Shot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom07_Shot::DTI)->memAlloc(sz, align, ::cJob05Custom07_Shot::DTI.::MtDTI::getID());
}

inline void cJob05Custom07_Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom07_Shot::DTI)->memFree(p_addr);
}

inline void* cJob05Custom08_CatchEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchEnd::DTI)->memAlloc(sz, align, ::cJob05Custom08_CatchEnd::DTI.::MtDTI::getID());
}

inline void cJob05Custom08_CatchEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchEnd::DTI)->memFree(p_addr);
}

inline void* cJob05Custom08_CatchFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchFailed::DTI)->memAlloc(sz, align, ::cJob05Custom08_CatchFailed::DTI.::MtDTI::getID());
}

inline void cJob05Custom08_CatchFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchFailed::DTI)->memFree(p_addr);
}

inline void* cJob05Custom08_CatchLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchLoop::DTI)->memAlloc(sz, align, ::cJob05Custom08_CatchLoop::DTI.::MtDTI::getID());
}

inline void cJob05Custom08_CatchLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchLoop::DTI)->memFree(p_addr);
}

inline void* cJob05Custom08_CatchSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchSuccess::DTI)->memAlloc(sz, align, ::cJob05Custom08_CatchSuccess::DTI.::MtDTI::getID());
}

inline void cJob05Custom08_CatchSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchSuccess::DTI)->memFree(p_addr);
}

inline void* cJob05Custom08_CatchWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchWait::DTI)->memAlloc(sz, align, ::cJob05Custom08_CatchWait::DTI.::MtDTI::getID());
}

inline void cJob05Custom08_CatchWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_CatchWait::DTI)->memFree(p_addr);
}

inline void* cJob05Custom08_Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom08_Pre::DTI)->memAlloc(sz, align, ::cJob05Custom08_Pre::DTI.::MtDTI::getID());
}

inline void cJob05Custom08_Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_Pre::DTI)->memFree(p_addr);
}

inline void cJob05Custom08_Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom08_Shot::DTI)->memFree(p_addr);
}

inline void* cJob05Custom09::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom09::DTI)->memAlloc(sz, align, ::cJob05Custom09::DTI.::MtDTI::getID());
}

inline void cJob05Custom09::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom09::DTI)->memFree(p_addr);
}

inline void* cJob05Custom09_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom09_End::DTI)->memAlloc(sz, align, ::cJob05Custom09_End::DTI.::MtDTI::getID());
}

inline void cJob05Custom09_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom09_End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom09_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom09_Loop::DTI)->memAlloc(sz, align, ::cJob05Custom09_Loop::DTI.::MtDTI::getID());
}

inline void cJob05Custom09_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom09_Loop::DTI)->memFree(p_addr);
}

inline void* cJob05Custom10::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom10::DTI)->memAlloc(sz, align, ::cJob05Custom10::DTI.::MtDTI::getID());
}

inline void cJob05Custom10::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom10::DTI)->memFree(p_addr);
}

inline void* cJob05Custom10Failed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom10Failed::DTI)->memAlloc(sz, align, ::cJob05Custom10Failed::DTI.::MtDTI::getID());
}

inline void cJob05Custom10Failed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom10Failed::DTI)->memFree(p_addr);
}

inline void* cJob05Custom10Success::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom10Success::DTI)->memAlloc(sz, align, ::cJob05Custom10Success::DTI.::MtDTI::getID());
}

inline void cJob05Custom10Success::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom10Success::DTI)->memFree(p_addr);
}

inline void* cJob05Custom11End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom11End::DTI)->memAlloc(sz, align, ::cJob05Custom11End::DTI.::MtDTI::getID());
}

inline void cJob05Custom11End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom11End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom11Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom11Pre::DTI)->memAlloc(sz, align, ::cJob05Custom11Pre::DTI.::MtDTI::getID());
}

inline void cJob05Custom11Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom11Pre::DTI)->memFree(p_addr);
}

inline void cJob05Custom11Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom11Shot::DTI)->memFree(p_addr);
}

inline void* cJob05Custom12End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom12End::DTI)->memAlloc(sz, align, ::cJob05Custom12End::DTI.::MtDTI::getID());
}

inline void cJob05Custom12End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom12End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom12Failed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom12Failed::DTI)->memAlloc(sz, align, ::cJob05Custom12Failed::DTI.::MtDTI::getID());
}

inline void cJob05Custom12Failed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom12Failed::DTI)->memFree(p_addr);
}

inline void* cJob05Custom12Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom12Loop::DTI)->memAlloc(sz, align, ::cJob05Custom12Loop::DTI.::MtDTI::getID());
}

inline void cJob05Custom12Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom12Loop::DTI)->memFree(p_addr);
}

inline void* cJob05Custom12Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom12Pre::DTI)->memAlloc(sz, align, ::cJob05Custom12Pre::DTI.::MtDTI::getID());
}

inline void cJob05Custom12Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom12Pre::DTI)->memFree(p_addr);
}

inline void cJob05Custom12Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom12Shot::DTI)->memFree(p_addr);
}

inline void* cJob05Custom12Success::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom12Success::DTI)->memAlloc(sz, align, ::cJob05Custom12Success::DTI.::MtDTI::getID());
}

inline void cJob05Custom12Success::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom12Success::DTI)->memFree(p_addr);
}

inline void* cJob05Custom13::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom13::DTI)->memAlloc(sz, align, ::cJob05Custom13::DTI.::MtDTI::getID());
}

inline void cJob05Custom13::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom13::DTI)->memFree(p_addr);
}

inline void* cJob05Custom13Attack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom13Attack::DTI)->memAlloc(sz, align, ::cJob05Custom13Attack::DTI.::MtDTI::getID());
}

inline void cJob05Custom13Attack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom13Attack::DTI)->memFree(p_addr);
}

inline void* cJob05Custom13Cancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom13Cancel::DTI)->memAlloc(sz, align, ::cJob05Custom13Cancel::DTI.::MtDTI::getID());
}

inline void cJob05Custom13Cancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom13Cancel::DTI)->memFree(p_addr);
}

inline void* cJob05Custom14::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom14::DTI)->memAlloc(sz, align, ::cJob05Custom14::DTI.::MtDTI::getID());
}

inline void cJob05Custom14::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom14::DTI)->memFree(p_addr);
}

inline void* cJob05Custom14_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom14_End::DTI)->memAlloc(sz, align, ::cJob05Custom14_End::DTI.::MtDTI::getID());
}

inline void cJob05Custom14_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom14_End::DTI)->memFree(p_addr);
}

inline void* cJob05Custom14_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Custom14_Loop::DTI)->memAlloc(sz, align, ::cJob05Custom14_Loop::DTI.::MtDTI::getID());
}

inline void cJob05Custom14_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Custom14_Loop::DTI)->memFree(p_addr);
}

inline void* cJob05CustomAnchorLoopBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05CustomAnchorLoopBase::DTI)->memAlloc(sz, align, ::cJob05CustomAnchorLoopBase::DTI.::MtDTI::getID());
}

inline void cJob05CustomAnchorLoopBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05CustomAnchorLoopBase::DTI)->memFree(p_addr);
}

inline void* cJob05EelementEnchant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchant::DTI)->memAlloc(sz, align, ::cJob05EelementEnchant::DTI.::MtDTI::getID());
}

inline void cJob05EelementEnchant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchant::DTI)->memFree(p_addr);
}

inline void* cJob05EelementEnchantAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchantAir::DTI)->memAlloc(sz, align, ::cJob05EelementEnchantAir::DTI.::MtDTI::getID());
}

inline void cJob05EelementEnchantAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchantAir::DTI)->memFree(p_addr);
}

inline void* cJob05EelementEnchantAirPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchantAirPre::DTI)->memAlloc(sz, align, ::cJob05EelementEnchantAirPre::DTI.::MtDTI::getID());
}

inline void cJob05EelementEnchantAirPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchantAirPre::DTI)->memFree(p_addr);
}

inline void* cJob05EelementEnchantPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchantPre::DTI)->memAlloc(sz, align, ::cJob05EelementEnchantPre::DTI.::MtDTI::getID());
}

inline void cJob05EelementEnchantPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05EelementEnchantPre::DTI)->memFree(p_addr);
}

inline void* cJob05ElementAttackBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ElementAttackBase::DTI)->memAlloc(sz, align, ::cJob05ElementAttackBase::DTI.::MtDTI::getID());
}

inline void cJob05ElementAttackBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ElementAttackBase::DTI)->memFree(p_addr);
}

inline void* cJob05ElementChangeAirLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ElementChangeAirLoop::DTI)->memAlloc(sz, align, ::cJob05ElementChangeAirLoop::DTI.::MtDTI::getID());
}

inline void cJob05ElementChangeAirLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ElementChangeAirLoop::DTI)->memFree(p_addr);
}

inline void* cJob05ElementChangeEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ElementChangeEnd::DTI)->memAlloc(sz, align, ::cJob05ElementChangeEnd::DTI.::MtDTI::getID());
}

inline void cJob05ElementChangeEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ElementChangeEnd::DTI)->memFree(p_addr);
}

inline void* cJob05ElementChangeLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ElementChangeLoop::DTI)->memAlloc(sz, align, ::cJob05ElementChangeLoop::DTI.::MtDTI::getID());
}

inline void cJob05ElementChangeLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ElementChangeLoop::DTI)->memFree(p_addr);
}

inline void* cJob05ElementEnchantBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ElementEnchantBase::DTI)->memAlloc(sz, align, ::cJob05ElementEnchantBase::DTI.::MtDTI::getID());
}

inline void cJob05ElementEnchantBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ElementEnchantBase::DTI)->memFree(p_addr);
}

inline void* cJob05ElementalGuard::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ElementalGuard::DTI)->memAlloc(sz, align, ::cJob05ElementalGuard::DTI.::MtDTI::getID());
}

inline void cJob05ElementalGuard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ElementalGuard::DTI)->memFree(p_addr);
}

inline void cJob05GCBackStep::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GCBackStep::DTI)->memFree(p_addr);
}

inline void* cJob05GCHateAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GCHateAttack::DTI)->memAlloc(sz, align, ::cJob05GCHateAttack::DTI.::MtDTI::getID());
}

inline void cJob05GCHateAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GCHateAttack::DTI)->memFree(p_addr);
}

inline void* cJob05GCHateAttackPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GCHateAttackPre::DTI)->memAlloc(sz, align, ::cJob05GCHateAttackPre::DTI.::MtDTI::getID());
}

inline void cJob05GCHateAttackPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GCHateAttackPre::DTI)->memFree(p_addr);
}

inline void* cJob05Guard::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05Guard::DTI)->memAlloc(sz, align, ::cJob05Guard::DTI.::MtDTI::getID());
}

inline void cJob05Guard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05Guard::DTI)->memFree(p_addr);
}

inline void* cJob05GuardAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardAir::DTI)->memAlloc(sz, align, ::cJob05GuardAir::DTI.::MtDTI::getID());
}

inline void cJob05GuardAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardAir::DTI)->memFree(p_addr);
}

inline void* cJob05GuardAirEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardAirEnd::DTI)->memAlloc(sz, align, ::cJob05GuardAirEnd::DTI.::MtDTI::getID());
}

inline void cJob05GuardAirEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardAirEnd::DTI)->memFree(p_addr);
}

inline void* cJob05GuardAirReaction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardAirReaction::DTI)->memAlloc(sz, align, ::cJob05GuardAirReaction::DTI.::MtDTI::getID());
}

inline void cJob05GuardAirReaction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardAirReaction::DTI)->memFree(p_addr);
}

inline void* cJob05GuardAirStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardAirStart::DTI)->memAlloc(sz, align, ::cJob05GuardAirStart::DTI.::MtDTI::getID());
}

inline void cJob05GuardAirStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardAirStart::DTI)->memFree(p_addr);
}

inline void* cJob05GuardBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardBase::DTI)->memAlloc(sz, align, ::cJob05GuardBase::DTI.::MtDTI::getID());
}

inline void cJob05GuardBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardBase::DTI)->memFree(p_addr);
}

inline void* cJob05GuardEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardEnd::DTI)->memAlloc(sz, align, ::cJob05GuardEnd::DTI.::MtDTI::getID());
}

inline void cJob05GuardEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardEnd::DTI)->memFree(p_addr);
}

inline void* cJob05GuardJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardJump::DTI)->memAlloc(sz, align, ::cJob05GuardJump::DTI.::MtDTI::getID());
}

inline void cJob05GuardJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardJump::DTI)->memFree(p_addr);
}

inline void* cJob05GuardLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardLand::DTI)->memAlloc(sz, align, ::cJob05GuardLand::DTI.::MtDTI::getID());
}

inline void cJob05GuardLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardLand::DTI)->memFree(p_addr);
}

inline void* cJob05GuardReaction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardReaction::DTI)->memAlloc(sz, align, ::cJob05GuardReaction::DTI.::MtDTI::getID());
}

inline void cJob05GuardReaction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardReaction::DTI)->memFree(p_addr);
}

inline void* cJob05GuardStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05GuardStart::DTI)->memAlloc(sz, align, ::cJob05GuardStart::DTI.::MtDTI::getID());
}

inline void cJob05GuardStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05GuardStart::DTI)->memFree(p_addr);
}

inline void* cJob05LightBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05LightBase::DTI)->memAlloc(sz, align, ::cJob05LightBase::DTI.::MtDTI::getID());
}

inline void cJob05LightBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05LightBase::DTI)->memFree(p_addr);
}

inline void* cJob05LightBase_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05LightBase_End::DTI)->memAlloc(sz, align, ::cJob05LightBase_End::DTI.::MtDTI::getID());
}

inline void cJob05LightBase_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05LightBase_End::DTI)->memFree(p_addr);
}

inline void* cJob05LightBase_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05LightBase_Loop::DTI)->memAlloc(sz, align, ::cJob05LightBase_Loop::DTI.::MtDTI::getID());
}

inline void cJob05LightBase_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05LightBase_Loop::DTI)->memFree(p_addr);
}

inline void* cJob05ProvokeEnd00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ProvokeEnd00::DTI)->memAlloc(sz, align, ::cJob05ProvokeEnd00::DTI.::MtDTI::getID());
}

inline void cJob05ProvokeEnd00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ProvokeEnd00::DTI)->memFree(p_addr);
}

inline void* cJob05ProvokeEndAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ProvokeEndAir::DTI)->memAlloc(sz, align, ::cJob05ProvokeEndAir::DTI.::MtDTI::getID());
}

inline void cJob05ProvokeEndAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ProvokeEndAir::DTI)->memFree(p_addr);
}

inline void* cJob05ProvokeLoop00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ProvokeLoop00::DTI)->memAlloc(sz, align, ::cJob05ProvokeLoop00::DTI.::MtDTI::getID());
}

inline void cJob05ProvokeLoop00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ProvokeLoop00::DTI)->memFree(p_addr);
}

inline void* cJob05ProvokeLoopAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ProvokeLoopAir::DTI)->memAlloc(sz, align, ::cJob05ProvokeLoopAir::DTI.::MtDTI::getID());
}

inline void cJob05ProvokeLoopAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ProvokeLoopAir::DTI)->memFree(p_addr);
}

inline void* cJob05ProvokeStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob05ProvokeStart::DTI)->memAlloc(sz, align, ::cJob05ProvokeStart::DTI.::MtDTI::getID());
}

inline void cJob05ProvokeStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob05ProvokeStart::DTI)->memFree(p_addr);
}

inline void* cJob5ElementAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob5ElementAttack::DTI)->memAlloc(sz, align, ::cJob5ElementAttack::DTI.::MtDTI::getID());
}

inline void cJob5ElementAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob5ElementAttack::DTI)->memFree(p_addr);
}

inline void* cJob5ElementAttackAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob5ElementAttackAir::DTI)->memAlloc(sz, align, ::cJob5ElementAttackAir::DTI.::MtDTI::getID());
}

inline void cJob5ElementAttackAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob5ElementAttackAir::DTI)->memFree(p_addr);
}

inline void* cJob5ElementAttackAirPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob5ElementAttackAirPre::DTI)->memAlloc(sz, align, ::cJob5ElementAttackAirPre::DTI.::MtDTI::getID());
}

inline void cJob5ElementAttackAirPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob5ElementAttackAirPre::DTI)->memFree(p_addr);
}

inline void* cJob5ElementAttackPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob5ElementAttackPre::DTI)->memAlloc(sz, align, ::cJob5ElementAttackPre::DTI.::MtDTI::getID());
}

inline void cJob5ElementAttackPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob5ElementAttackPre::DTI)->memFree(p_addr);
}
