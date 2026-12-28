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
#include "../../generated/shared/nHuman.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cJumpParamCtrl;
class uHuman;

// Declarations
class cJob01AttackAirL00;
class cJob01AttackAirL01;
class cJob01AttackAirS;
class cJob01AttackDelayCombo;
class cJob01AttackL;
class cJob01AttackL_Charge_Begin;
class cJob01AttackL_Charge_Loop;
class cJob01AttackS;
class cJob01ClimeEnemyAttackEnd;
class cJob01ClimeEnemyAttackLoop;
class cJob01Custom01;
class cJob01Custom01Finish;
class cJob01Custom02;
class cJob01Custom02_01;
class cJob01Custom02_02;
class cJob01Custom02_03;
class cJob01Custom02_04;
class cJob01Custom03;
class cJob01Custom03_Loop;
class cJob01Custom04;
class cJob01Custom05;
class cJob01Custom05_End;
class cJob01Custom06;
class cJob01Custom07;
class cJob01Custom07_Attack;
class cJob01Custom07_Attack_2;
class cJob01Custom08;
class cJob01Custom08_AirBase;
class cJob01Custom08_AirStartAir;
class cJob01Custom08_AirStartLand;
class cJob01Custom08_End;
class cJob01Custom09;
class cJob01Custom10;
class cJob01Custom10Fail;
class cJob01Custom11;
class cJob01Custom11Success;
class cJob01Custom11SuccessStart;
class cJob01Custom12;
class cJob01Custom12Additional;
class cJob01Custom13;
class cJob01Custom13CancelAttack;
class cJob01Custom13End;
class cJob01Custom14;
class cJob01Custom14AirStrike;
class cJob01Custom14Finish;
class cJob01Custom14Success;
class cJob01Guard;
class cJob01GuardAirEnd;
class cJob01GuardAirReaction;
class cJob01GuardAirStart;
class cJob01GuardBase;
class cJob01GuardCounter;
class cJob01GuardCounterAir;
class cJob01GuardEnd;
class cJob01GuardJump;
class cJob01GuardLand;
class cJob01GuardReaction;
class cJob01GuardStart;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cJob01AttackAirL00 : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsFall;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01AttackAirL01 : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    u32 getCollisionIndex(u8 heightLevel);
private:
    bool mIsHitMode;  // offset: 0x41
    bool mIsHit;  // offset: 0x42
    u32 mSettingCollisionIndex;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob01AttackAirS : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsOnJumpParam;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01AttackDelayCombo : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01AttackL : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01AttackL_Charge_Begin : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01AttackL_Charge_Loop : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsGrowth;  // offset: 0x41
    bool mIsMove;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cJob01AttackS : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01ClimeEnemyAttackEnd : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01ClimeEnemyAttackLoop : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    s32 mCount;  // offset: 0xc0
    bool mIsLoop;  // offset: 0xc4
    f32 mMotSpeed;  // offset: 0xc8
public:
    static MyDTI DTI;
};

class cJob01Custom01 : public cHumanCustomBase
{
public:
    enum ATK_PHASE
    {
        ATK_PHASE_NEAR = 0,
        ATK_PHASE_MIDDLE = 1,
        ATK_PHASE_FAR = 2,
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
    f32 mLength;  // offset: 0x44
    nHuman::MOT_NO mLoopMotion;  // offset: 0x48
    nHuman::MOT_NO mEndMotion;  // offset: 0x4c
    bool mIsHoming;  // offset: 0x50
    ATK_PHASE mAtkPhase;  // offset: 0x54
public:
    static MyDTI DTI;
};

class cJob01Custom01Finish : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsColActive;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob01Custom02 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMotSpeed;  // offset: 0x44
    static MyDTI DTI;
};

class cJob01Custom02_01 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMotSpeed;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob01Custom02_02 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x48
    f32 mMotSpeed;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01Custom02_03 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMotSpeed;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob01Custom02_04 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMotSpeed;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob01Custom03 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom03_Loop : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom04 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom05 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x48
    u32 mLoopMax;  // offset: 0x50
    u32 mLoopCnt;  // offset: 0x54
    f32 mStartFrame;  // offset: 0x58
    f32 mSecondFrame;  // offset: 0x5c
    f32 mCheckFrame;  // offset: 0x60
    f32 mMotSpeed;  // offset: 0x64
    s32 mMotionNo;  // offset: 0x68
    bool mIsRendaSuccess;  // offset: 0x6c
public:
    static MyDTI DTI;
};

class cJob01Custom05_End : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom06 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsShrink;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob01Custom07 : public cHumanCustomDodgeBeforeBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsAVoid;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob01Custom07_Attack : public cHumanCustomDodgeAfterBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsAvoid;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob01Custom07_Attack_2 : public cHumanCustomDodgeAfterBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom08 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom08_AirBase : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
public:
    static MyDTI DTI;
};

class cJob01Custom08_AirStartAir : public cJob01Custom08_AirBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    u32 mJpBank;  // offset: 0x50
    u32 mJpIndexXZ;  // offset: 0x54
    u32 mJpIndexY;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cJob01Custom08_AirStartLand : public cJob01Custom08_AirBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    u32 mJpBank;  // offset: 0x50
    u32 mJpIndexXZ;  // offset: 0x54
    u32 mJpIndexY;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cJob01Custom08_End : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom09 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void setupMoveVector(uHuman& human, u32 motNo);
private:
    MtVector3 mMoveVector;  // offset: 0x50
    f32 mSpeed;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cJob01Custom10 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom10Fail : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom11 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom11();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTimer;  // offset: 0x44
    f32 mJustTimer;  // offset: 0x48
    bool mIsEffEnable;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cJob01Custom11Success : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Custom11SuccessStart : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom11SuccessStart();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    u32 mIsJust;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob01Custom12 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsHit;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob01Custom12Additional : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsHoming;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob01Custom13 : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsLoop;  // offset: 0xc0
    bool mIsNeedReqSeStop;  // offset: 0xc1
    bool mIsDecreaseStamina;  // offset: 0xc2
    f32 mCount;  // offset: 0xc4
    f32 mChargeTime;  // offset: 0xc8
    u32 mNextAct;  // offset: 0xcc
    u32 mRendaCountLv1;  // offset: 0xd0
    u32 mRendaCountLv2;  // offset: 0xd4
    cpInput::unBtnInfo mBtnInfo;  // offset: 0xd8
public:
    static MyDTI DTI;
};

class cJob01Custom13CancelAttack : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom13CancelAttack();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xc0
    u32 mJumpParamIndex;  // offset: 0xc8
public:
    static MyDTI DTI;
};

class cJob01Custom13End : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom13End();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsGrow;  // offset: 0xc0
    u32 mGrowFinishMotNo;  // offset: 0xc4
public:
    static MyDTI DTI;
};

class cJob01Custom14 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom14();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mTimer;  // offset: 0x44
    f32 mJustTimer;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob01Custom14AirStrike : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom14AirStrike();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    static MyDTI DTI;
};

class cJob01Custom14Finish : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom14Finish();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob01Custom14Success : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob01Custom14Success();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    u32 mIsJust;  // offset: 0x50
    static MyDTI DTI;
};

class cJob01GuardBase : public cHumanActBase
{
public:
    enum COUNTER_COLLISION_NO
    {
        CCN_00 = 27,
        CCN_01 = 50,
        CCN_02 = 51,
        CCN_03 = 52,
        CCN_04 = 53,
        CCN_05 = 54,
        CCN_06 = 55,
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
protected:
    COUNTER_COLLISION_NO mCCNo;  // offset: 0x44
    bool mIsCreateColNode;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob01GuardCounter : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01GuardCounterAir : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01GuardEnd : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01GuardJump : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01GuardLand : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01GuardReaction : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01GuardStart : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cJob01Guard : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsMove;  // offset: 0x49
public:
    static MyDTI DTI;
};

class cJob01GuardAirEnd : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01GuardAirReaction : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob01GuardAirStart : public cJob01GuardBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x50
public:
    static MyDTI DTI;
};

inline void* cJob01AttackAirL00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackAirL01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackAirS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackDelayCombo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackL_Charge_Begin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackL_Charge_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01ClimeEnemyAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01ClimeEnemyAttackLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom01Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom02::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom02_01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom02_02::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom02_03::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom02_04::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom03::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom03_Loop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom04::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom05::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cJob01Custom05::getLoopMax() const {
    return this->mLoopMax;
}

inline u32 cJob01Custom05::getLoopCnt() const {
    return this->mLoopCnt;
}

inline void* cJob01Custom05_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom06::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom07::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom07_Attack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom07_Attack_2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom08::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom08_AirBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom08_AirStartAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom08_AirStartLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom08_End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom09::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom10::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom10Fail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom11::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom11Success::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom11SuccessStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom12::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom12Additional::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom13::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom13CancelAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob01Custom13CancelAttack::cJob01Custom13CancelAttack() {
    this->mJumpParamIndex = 0;
}

inline void* cJob01Custom13End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob01Custom13End::cJob01Custom13End() {
    this->mIsGrow = false;
    this->mGrowFinishMotNo = 0;
}

inline void* cJob01Custom14::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01Custom14AirStrike::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob01Custom14AirStrike::cJob01Custom14AirStrike() {
}

inline void* cJob01Custom14Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob01Custom14Finish::cJob01Custom14Finish() {
}

inline void* cJob01Custom14Success::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob01Custom14Success::cJob01Custom14Success() {
    this->mIsJust = 0;
}

inline void* cJob01Guard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardAirEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardAirReaction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardAirStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardCounter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardCounterAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardReaction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob01GuardStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpAltitudeFallCtrl.h"

inline u32 cJob01AttackAirL01::getCollisionIndex(u8 heightLevel) {
    u32 tbl[] = {22, 23, 24};
    return tbl[heightLevel - cpAltitudeFallCtrl::HEIGHT_LEVEL_1];
}

inline cJob01Custom11::cJob01Custom11() : mTimer(0.0f), mJustTimer(0.0f), mIsEffEnable(false) {
}

inline MtAllocator* cJob01Custom11::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom11::DTI);
}

inline void* cJob01Custom11::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob01Custom11::DTI.::MtDTI::getID());
}

inline cJob01Custom11SuccessStart::cJob01Custom11SuccessStart() : mIsJust(0) {
}

inline MtAllocator* cJob01Custom11SuccessStart::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom11SuccessStart::DTI);
}

inline void* cJob01Custom11SuccessStart::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob01Custom11SuccessStart::DTI.::MtDTI::getID());
}

inline cJob01Custom14::cJob01Custom14() : mTimer(0.0f), mJustTimer(0.0f) {
}

inline MtAllocator* cJob01Custom14::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom14::DTI);
}

inline void* cJob01Custom14::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob01Custom14::DTI.::MtDTI::getID());
}

inline void* cJob01AttackAirL00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackAirL00::DTI)->memAlloc(sz, align, ::cJob01AttackAirL00::DTI.::MtDTI::getID());
}

inline void cJob01AttackAirL00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackAirL00::DTI)->memFree(p_addr);
}

inline void* cJob01AttackAirL01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackAirL01::DTI)->memAlloc(sz, align, ::cJob01AttackAirL01::DTI.::MtDTI::getID());
}

inline void cJob01AttackAirL01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackAirL01::DTI)->memFree(p_addr);
}

inline void* cJob01AttackAirS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackAirS::DTI)->memAlloc(sz, align, ::cJob01AttackAirS::DTI.::MtDTI::getID());
}

inline void cJob01AttackAirS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackAirS::DTI)->memFree(p_addr);
}

inline void* cJob01AttackDelayCombo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackDelayCombo::DTI)->memAlloc(sz, align, ::cJob01AttackDelayCombo::DTI.::MtDTI::getID());
}

inline void cJob01AttackDelayCombo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackDelayCombo::DTI)->memFree(p_addr);
}

inline void* cJob01AttackL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackL::DTI)->memAlloc(sz, align, ::cJob01AttackL::DTI.::MtDTI::getID());
}

inline void cJob01AttackL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackL::DTI)->memFree(p_addr);
}

inline void* cJob01AttackL_Charge_Begin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackL_Charge_Begin::DTI)->memAlloc(sz, align, ::cJob01AttackL_Charge_Begin::DTI.::MtDTI::getID());
}

inline void cJob01AttackL_Charge_Begin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackL_Charge_Begin::DTI)->memFree(p_addr);
}

inline void* cJob01AttackL_Charge_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackL_Charge_Loop::DTI)->memAlloc(sz, align, ::cJob01AttackL_Charge_Loop::DTI.::MtDTI::getID());
}

inline void cJob01AttackL_Charge_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackL_Charge_Loop::DTI)->memFree(p_addr);
}

inline void* cJob01AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01AttackS::DTI)->memAlloc(sz, align, ::cJob01AttackS::DTI.::MtDTI::getID());
}

inline void cJob01AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01AttackS::DTI)->memFree(p_addr);
}

inline void* cJob01ClimeEnemyAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01ClimeEnemyAttackEnd::DTI)->memAlloc(sz, align, ::cJob01ClimeEnemyAttackEnd::DTI.::MtDTI::getID());
}

inline void cJob01ClimeEnemyAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01ClimeEnemyAttackEnd::DTI)->memFree(p_addr);
}

inline void* cJob01ClimeEnemyAttackLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01ClimeEnemyAttackLoop::DTI)->memAlloc(sz, align, ::cJob01ClimeEnemyAttackLoop::DTI.::MtDTI::getID());
}

inline void cJob01ClimeEnemyAttackLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01ClimeEnemyAttackLoop::DTI)->memFree(p_addr);
}

inline void* cJob01Custom01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom01::DTI)->memAlloc(sz, align, ::cJob01Custom01::DTI.::MtDTI::getID());
}

inline void cJob01Custom01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom01::DTI)->memFree(p_addr);
}

inline void* cJob01Custom01Finish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom01Finish::DTI)->memAlloc(sz, align, ::cJob01Custom01Finish::DTI.::MtDTI::getID());
}

inline void cJob01Custom01Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom01Finish::DTI)->memFree(p_addr);
}

inline void* cJob01Custom02::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom02::DTI)->memAlloc(sz, align, ::cJob01Custom02::DTI.::MtDTI::getID());
}

inline void cJob01Custom02::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom02::DTI)->memFree(p_addr);
}

inline void* cJob01Custom02_01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom02_01::DTI)->memAlloc(sz, align, ::cJob01Custom02_01::DTI.::MtDTI::getID());
}

inline void cJob01Custom02_01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom02_01::DTI)->memFree(p_addr);
}

inline void* cJob01Custom02_02::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom02_02::DTI)->memAlloc(sz, align, ::cJob01Custom02_02::DTI.::MtDTI::getID());
}

inline void cJob01Custom02_02::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom02_02::DTI)->memFree(p_addr);
}

inline void* cJob01Custom02_03::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom02_03::DTI)->memAlloc(sz, align, ::cJob01Custom02_03::DTI.::MtDTI::getID());
}

inline void cJob01Custom02_03::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom02_03::DTI)->memFree(p_addr);
}

inline void* cJob01Custom02_04::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom02_04::DTI)->memAlloc(sz, align, ::cJob01Custom02_04::DTI.::MtDTI::getID());
}

inline void cJob01Custom02_04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom02_04::DTI)->memFree(p_addr);
}

inline void* cJob01Custom03::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom03::DTI)->memAlloc(sz, align, ::cJob01Custom03::DTI.::MtDTI::getID());
}

inline void cJob01Custom03::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom03::DTI)->memFree(p_addr);
}

inline void* cJob01Custom03_Loop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom03_Loop::DTI)->memAlloc(sz, align, ::cJob01Custom03_Loop::DTI.::MtDTI::getID());
}

inline void cJob01Custom03_Loop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom03_Loop::DTI)->memFree(p_addr);
}

inline void* cJob01Custom04::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom04::DTI)->memAlloc(sz, align, ::cJob01Custom04::DTI.::MtDTI::getID());
}

inline void cJob01Custom04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom04::DTI)->memFree(p_addr);
}

inline void* cJob01Custom05::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom05::DTI)->memAlloc(sz, align, ::cJob01Custom05::DTI.::MtDTI::getID());
}

inline void cJob01Custom05::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom05::DTI)->memFree(p_addr);
}

inline void* cJob01Custom05_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom05_End::DTI)->memAlloc(sz, align, ::cJob01Custom05_End::DTI.::MtDTI::getID());
}

inline void cJob01Custom05_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom05_End::DTI)->memFree(p_addr);
}

inline void* cJob01Custom06::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom06::DTI)->memAlloc(sz, align, ::cJob01Custom06::DTI.::MtDTI::getID());
}

inline void cJob01Custom06::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom06::DTI)->memFree(p_addr);
}

inline void* cJob01Custom07::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom07::DTI)->memAlloc(sz, align, ::cJob01Custom07::DTI.::MtDTI::getID());
}

inline void cJob01Custom07::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom07::DTI)->memFree(p_addr);
}

inline void* cJob01Custom07_Attack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom07_Attack::DTI)->memAlloc(sz, align, ::cJob01Custom07_Attack::DTI.::MtDTI::getID());
}

inline void cJob01Custom07_Attack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom07_Attack::DTI)->memFree(p_addr);
}

inline void* cJob01Custom07_Attack_2::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom07_Attack_2::DTI)->memAlloc(sz, align, ::cJob01Custom07_Attack_2::DTI.::MtDTI::getID());
}

inline void cJob01Custom07_Attack_2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom07_Attack_2::DTI)->memFree(p_addr);
}

inline void* cJob01Custom08::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom08::DTI)->memAlloc(sz, align, ::cJob01Custom08::DTI.::MtDTI::getID());
}

inline void cJob01Custom08::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom08::DTI)->memFree(p_addr);
}

inline void* cJob01Custom08_AirStartAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom08_AirStartAir::DTI)->memAlloc(sz, align, ::cJob01Custom08_AirStartAir::DTI.::MtDTI::getID());
}

inline void cJob01Custom08_AirStartAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom08_AirStartAir::DTI)->memFree(p_addr);
}

inline void* cJob01Custom08_AirStartLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom08_AirStartLand::DTI)->memAlloc(sz, align, ::cJob01Custom08_AirStartLand::DTI.::MtDTI::getID());
}

inline void cJob01Custom08_AirStartLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom08_AirStartLand::DTI)->memFree(p_addr);
}

inline void* cJob01Custom08_End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom08_End::DTI)->memAlloc(sz, align, ::cJob01Custom08_End::DTI.::MtDTI::getID());
}

inline void cJob01Custom08_End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom08_End::DTI)->memFree(p_addr);
}

inline void* cJob01Custom09::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom09::DTI)->memAlloc(sz, align, ::cJob01Custom09::DTI.::MtDTI::getID());
}

inline void cJob01Custom09::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom09::DTI)->memFree(p_addr);
}

inline void* cJob01Custom10::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom10::DTI)->memAlloc(sz, align, ::cJob01Custom10::DTI.::MtDTI::getID());
}

inline void cJob01Custom10::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom10::DTI)->memFree(p_addr);
}

inline void* cJob01Custom10Fail::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom10Fail::DTI)->memAlloc(sz, align, ::cJob01Custom10Fail::DTI.::MtDTI::getID());
}

inline void cJob01Custom10Fail::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom10Fail::DTI)->memFree(p_addr);
}

inline void cJob01Custom11::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom11::DTI)->memFree(p_addr);
}

inline void* cJob01Custom11Success::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom11Success::DTI)->memAlloc(sz, align, ::cJob01Custom11Success::DTI.::MtDTI::getID());
}

inline void cJob01Custom11Success::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom11Success::DTI)->memFree(p_addr);
}

inline void cJob01Custom11SuccessStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom11SuccessStart::DTI)->memFree(p_addr);
}

inline void* cJob01Custom12::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom12::DTI)->memAlloc(sz, align, ::cJob01Custom12::DTI.::MtDTI::getID());
}

inline void cJob01Custom12::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom12::DTI)->memFree(p_addr);
}

inline void* cJob01Custom12Additional::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom12Additional::DTI)->memAlloc(sz, align, ::cJob01Custom12Additional::DTI.::MtDTI::getID());
}

inline void cJob01Custom12Additional::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom12Additional::DTI)->memFree(p_addr);
}

inline void* cJob01Custom13::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom13::DTI)->memAlloc(sz, align, ::cJob01Custom13::DTI.::MtDTI::getID());
}

inline void cJob01Custom13::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom13::DTI)->memFree(p_addr);
}

inline void* cJob01Custom13CancelAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom13CancelAttack::DTI)->memAlloc(sz, align, ::cJob01Custom13CancelAttack::DTI.::MtDTI::getID());
}

inline void cJob01Custom13CancelAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom13CancelAttack::DTI)->memFree(p_addr);
}

inline void* cJob01Custom13End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom13End::DTI)->memAlloc(sz, align, ::cJob01Custom13End::DTI.::MtDTI::getID());
}

inline void cJob01Custom13End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom13End::DTI)->memFree(p_addr);
}

inline void cJob01Custom14::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom14::DTI)->memFree(p_addr);
}

inline void* cJob01Custom14AirStrike::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom14AirStrike::DTI)->memAlloc(sz, align, ::cJob01Custom14AirStrike::DTI.::MtDTI::getID());
}

inline void cJob01Custom14AirStrike::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom14AirStrike::DTI)->memFree(p_addr);
}

inline void* cJob01Custom14Finish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom14Finish::DTI)->memAlloc(sz, align, ::cJob01Custom14Finish::DTI.::MtDTI::getID());
}

inline void cJob01Custom14Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom14Finish::DTI)->memFree(p_addr);
}

inline void* cJob01Custom14Success::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom14Success::DTI)->memAlloc(sz, align, ::cJob01Custom14Success::DTI.::MtDTI::getID());
}

inline void cJob01Custom14Success::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom14Success::DTI)->memFree(p_addr);
}

inline void* cJob01Guard::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Guard::DTI)->memAlloc(sz, align, ::cJob01Guard::DTI.::MtDTI::getID());
}

inline void cJob01Guard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Guard::DTI)->memFree(p_addr);
}

inline void* cJob01GuardAirEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardAirEnd::DTI)->memAlloc(sz, align, ::cJob01GuardAirEnd::DTI.::MtDTI::getID());
}

inline void cJob01GuardAirEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardAirEnd::DTI)->memFree(p_addr);
}

inline void* cJob01GuardAirReaction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardAirReaction::DTI)->memAlloc(sz, align, ::cJob01GuardAirReaction::DTI.::MtDTI::getID());
}

inline void cJob01GuardAirReaction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardAirReaction::DTI)->memFree(p_addr);
}

inline void* cJob01GuardAirStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardAirStart::DTI)->memAlloc(sz, align, ::cJob01GuardAirStart::DTI.::MtDTI::getID());
}

inline void cJob01GuardAirStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardAirStart::DTI)->memFree(p_addr);
}

inline void* cJob01GuardBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardBase::DTI)->memAlloc(sz, align, ::cJob01GuardBase::DTI.::MtDTI::getID());
}

inline void cJob01GuardBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardBase::DTI)->memFree(p_addr);
}

inline void* cJob01GuardCounter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardCounter::DTI)->memAlloc(sz, align, ::cJob01GuardCounter::DTI.::MtDTI::getID());
}

inline void cJob01GuardCounter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardCounter::DTI)->memFree(p_addr);
}

inline void* cJob01GuardCounterAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardCounterAir::DTI)->memAlloc(sz, align, ::cJob01GuardCounterAir::DTI.::MtDTI::getID());
}

inline void cJob01GuardCounterAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardCounterAir::DTI)->memFree(p_addr);
}

inline void* cJob01GuardEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardEnd::DTI)->memAlloc(sz, align, ::cJob01GuardEnd::DTI.::MtDTI::getID());
}

inline void cJob01GuardEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardEnd::DTI)->memFree(p_addr);
}

inline void* cJob01GuardJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardJump::DTI)->memAlloc(sz, align, ::cJob01GuardJump::DTI.::MtDTI::getID());
}

inline void cJob01GuardJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardJump::DTI)->memFree(p_addr);
}

inline void* cJob01GuardLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardLand::DTI)->memAlloc(sz, align, ::cJob01GuardLand::DTI.::MtDTI::getID());
}

inline void cJob01GuardLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardLand::DTI)->memFree(p_addr);
}

inline void* cJob01GuardReaction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardReaction::DTI)->memAlloc(sz, align, ::cJob01GuardReaction::DTI.::MtDTI::getID());
}

inline void cJob01GuardReaction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardReaction::DTI)->memFree(p_addr);
}

inline void* cJob01GuardStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01GuardStart::DTI)->memAlloc(sz, align, ::cJob01GuardStart::DTI.::MtDTI::getID());
}

inline void cJob01GuardStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01GuardStart::DTI)->memFree(p_addr);
}
