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

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cJumpParamCtrl;

// Declarations
class cBowAttackKick;
class cBowAttackKickAir;
class cBowAttackKickAirSecond;
class cBowAttackKickBack;
class cJob03ArrowChange;
class cJob03ArrowChangeAir;
class cJob03ArrowReload;
class cJob03ArrowReloadEnd;
class cJob03ClimbAttack;
class cJob03ClimbAttackEnd;
class cJob03ClimbBase;
class cJob03Custom07;
class cJob03Custom09;
class cJob03Custom13;
class cJob03Custom13Atk;
template <typename ParentClass> class cJob03Custom14AttackBase;
template <typename ParentClass> class cJob03Custom14LoopBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cBowAttackKick : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
public:
    static MyDTI DTI;
};

class cBowAttackKickAir : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cBowAttackKickAirSecond : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cBowAttackKickBack : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob03ArrowChange : public cHumanActBase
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
    u32 mPhase;  // offset: 0x44
    bool mIsFirst;  // offset: 0x48
public:
    static MyDTI DTI;
private:
    static const u32 mMotNoTbl[4];
};

class cJob03ArrowChangeAir : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsFirst;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob03ArrowReload : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob03ArrowReloadEnd : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
public:
    static MyDTI DTI;
};

class cJob03ClimbBase : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob03Custom07 : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob03Custom09 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob03Custom13 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob03Custom13();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsBtnOn;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob03Custom13Atk : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob03Custom13Atk();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void shlShot();
private:
    bool mIsBtnOn;  // offset: 0x41
public:
    static MyDTI DTI;
};

template <>
class cJob03Custom14AttackBase<cHumanCustomBase> : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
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
    cJob03Custom14AttackBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void shlShot();
private:
    bool mFlgClimb;  // offset: 0x41
    u32 mChargeLv;  // offset: 0x44
public:
    static MyDTI DTI;
};

template <>
class cJob03Custom14AttackBase<cJob03ClimbBase> : public cJob03ClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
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
    cJob03Custom14AttackBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void shlShot();
private:
    bool mFlgClimb;  // offset: 0xc0
    u32 mChargeLv;  // offset: 0xc4
public:
    static MyDTI DTI;
};

template <>
class cJob03Custom14LoopBase<cHumanCustomBase> : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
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
    cJob03Custom14LoopBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void setLoopMotion(const u32 level);
private:
    f32 mWazaTimeMax;  // offset: 0x44
    f32 mWazaTime;  // offset: 0x48
    u32 mMaxLevel;  // offset: 0x4c
    u32 mNeedCount;  // offset: 0x50
    bool mFlgClimb;  // offset: 0x54
    bool mRendaStart;  // offset: 0x55
    bool mTurnStart;  // offset: 0x56
    MtVector3 mTurnResult;  // offset: 0x60
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x70
    bool mCatchAction;  // offset: 0x78
    f32 mSyncTimer;  // offset: 0x7c
    s32 mRestartRenda;  // offset: 0x80
public:
    static MyDTI DTI;
};

template <>
class cJob03Custom14LoopBase<cJob03ClimbBase> : public cJob03ClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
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
    cJob03Custom14LoopBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void setLoopMotion(const u32 level);
private:
    f32 mWazaTimeMax;  // offset: 0xc0
    f32 mWazaTime;  // offset: 0xc4
    u32 mMaxLevel;  // offset: 0xc8
    u32 mNeedCount;  // offset: 0xcc
    bool mFlgClimb;  // offset: 0xd0
    bool mRendaStart;  // offset: 0xd1
    bool mTurnStart;  // offset: 0xd2
    MtVector3 mTurnResult;  // offset: 0xe0
    cpInput::unBtnInfo mBtnInfo;  // offset: 0xf0
    bool mCatchAction;  // offset: 0xf8
    f32 mSyncTimer;  // offset: 0xfc
    s32 mRestartRenda;  // offset: 0x100
public:
    static MyDTI DTI;
};

class cJob03ClimbAttack : public cJob03ClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void calcArrowAdjust(u32 arrowId);
private:
    bool mIsReserve;  // offset: 0xc0
    f32 mMotionSpeed;  // offset: 0xc4
public:
    static MyDTI DTI;
};

class cJob03ClimbAttackEnd : public cJob03ClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

inline void* cBowAttackKick::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cBowAttackKickAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cBowAttackKickAirSecond::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cBowAttackKickBack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ArrowChange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ArrowChangeAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ArrowReload::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ArrowReloadEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ClimbAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ClimbAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03ClimbBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03Custom07::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03Custom09::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03Custom13::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob03Custom13Atk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtAllocator* cJob03Custom14AttackBase<cHumanCustomBase>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom14AttackBase<cHumanCustomBase>::DTI);
}

inline void* cJob03Custom14AttackBase<cHumanCustomBase>::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob03Custom14AttackBase<cHumanCustomBase>::DTI.::MtDTI::getID());
}

inline cJob03Custom14AttackBase<cHumanCustomBase>::cJob03Custom14AttackBase() {
    mFlgClimb = false;
    mChargeLv = 0;
}

inline cJob03Custom14AttackBase<cJob03ClimbBase>::cJob03Custom14AttackBase() {
    this->mFlgClimb = false;
    this->mChargeLv = 0;
}

inline MtAllocator* cJob03Custom14LoopBase<cHumanCustomBase>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom14LoopBase<cHumanCustomBase>::DTI);
}

inline void* cJob03Custom14LoopBase<cHumanCustomBase>::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob03Custom14LoopBase<cHumanCustomBase>::DTI.::MtDTI::getID());
}

inline cJob03Custom14LoopBase<cHumanCustomBase>::cJob03Custom14LoopBase() {
    mTurnStart = false;
    mFlgClimb = false;
    mRendaStart = false;
    mMaxLevel = 0;
    mNeedCount = 0;
    mWazaTimeMax = 0.0f;
    mWazaTime = 0.0f;
    mTurnResult = MtVector3::Zero;
    mCatchAction = false;
    mSyncTimer = 0.0f;
    mRestartRenda = -1;
}

inline void cJob03Custom14LoopBase<cHumanCustomBase>::setLoopMotion(const u32 level) {
    static const u32 motion_no[4][2][2] = {
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV1_BEGIN_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV1_BEGIN_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV1_BEGIN_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV1_BEGIN_DN },
        },
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV2_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV2_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV2_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV2_DN },
        },
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_DN },
        },
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_DN },
        },
    };
    if (level < 4) {
        u32 index = mFlgClimb ? 1 : 0;
        if (mpHuman->getMotionNo(MOT_BASE) != motion_no[level][1][index]) {
            mpHuman->setDDOMotion(MOT_BASE, motion_no[level][1][index], true, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->setDDOMotion(MOT_BLEND1, motion_no[level][0][index], true, 0, -1.0f, 0.0f, 1.0f);
        }
    }
}

inline void cJob03Custom14LoopBase<cJob03ClimbBase>::setLoopMotion(const u32 level) {
    static const u32 motion_no[4][2][2] = {
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV1_BEGIN_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV1_BEGIN_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV1_BEGIN_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV1_BEGIN_DN },
        },
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV2_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV2_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV2_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV2_DN },
        },
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_DN },
        },
        {
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_UP, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_UP },
            { nHuman::MOT_JOB03_CUSTOM14_LAND_LV3_DN, nHuman::MOT_JOB03_CUSTOM14_CLIMB_LV3_DN },
        },
    };
    if (level < 4) {
        u32 index = mFlgClimb ? 1 : 0;
        if (mpHuman->getMotionNo(MOT_BASE) != motion_no[level][1][index]) {
            mpHuman->setDDOMotion(MOT_BASE, motion_no[level][1][index], true, 0, -1.0f, 0.0f, 1.0f);
            mpHuman->setDDOMotion(MOT_BLEND1, motion_no[level][0][index], true, 0, -1.0f, 0.0f, 1.0f);
        }
    }
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cJob03Custom13::cJob03Custom13() {
    mIsBtnOn = false;
}

inline MtAllocator* cJob03Custom13::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom13::DTI);
}

inline void* cJob03Custom13::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob03Custom13::DTI.::MtDTI::getID());
}

inline cJob03Custom13Atk::cJob03Custom13Atk() {
    mIsBtnOn = false;
}

inline MtAllocator* cJob03Custom13Atk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom13Atk::DTI);
}

inline void* cJob03Custom13Atk::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob03Custom13Atk::DTI.::MtDTI::getID());
}

inline void* cBowAttackKick::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBowAttackKick::DTI)->memAlloc(sz, align, ::cBowAttackKick::DTI.::MtDTI::getID());
}

inline void cBowAttackKick::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBowAttackKick::DTI)->memFree(p_addr);
}

inline void* cBowAttackKickAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBowAttackKickAir::DTI)->memAlloc(sz, align, ::cBowAttackKickAir::DTI.::MtDTI::getID());
}

inline void cBowAttackKickAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBowAttackKickAir::DTI)->memFree(p_addr);
}

inline void* cBowAttackKickAirSecond::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBowAttackKickAirSecond::DTI)->memAlloc(sz, align, ::cBowAttackKickAirSecond::DTI.::MtDTI::getID());
}

inline void cBowAttackKickAirSecond::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBowAttackKickAirSecond::DTI)->memFree(p_addr);
}

inline void* cBowAttackKickBack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBowAttackKickBack::DTI)->memAlloc(sz, align, ::cBowAttackKickBack::DTI.::MtDTI::getID());
}

inline void cBowAttackKickBack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBowAttackKickBack::DTI)->memFree(p_addr);
}

inline void* cJob03ArrowChange::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ArrowChange::DTI)->memAlloc(sz, align, ::cJob03ArrowChange::DTI.::MtDTI::getID());
}

inline void cJob03ArrowChange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ArrowChange::DTI)->memFree(p_addr);
}

inline void* cJob03ArrowChangeAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ArrowChangeAir::DTI)->memAlloc(sz, align, ::cJob03ArrowChangeAir::DTI.::MtDTI::getID());
}

inline void cJob03ArrowChangeAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ArrowChangeAir::DTI)->memFree(p_addr);
}

inline void* cJob03ArrowReload::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ArrowReload::DTI)->memAlloc(sz, align, ::cJob03ArrowReload::DTI.::MtDTI::getID());
}

inline void cJob03ArrowReload::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ArrowReload::DTI)->memFree(p_addr);
}

inline void* cJob03ArrowReloadEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ArrowReloadEnd::DTI)->memAlloc(sz, align, ::cJob03ArrowReloadEnd::DTI.::MtDTI::getID());
}

inline void cJob03ArrowReloadEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ArrowReloadEnd::DTI)->memFree(p_addr);
}

inline void* cJob03ClimbAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ClimbAttack::DTI)->memAlloc(sz, align, ::cJob03ClimbAttack::DTI.::MtDTI::getID());
}

inline void cJob03ClimbAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ClimbAttack::DTI)->memFree(p_addr);
}

inline void* cJob03ClimbAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ClimbAttackEnd::DTI)->memAlloc(sz, align, ::cJob03ClimbAttackEnd::DTI.::MtDTI::getID());
}

inline void cJob03ClimbAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ClimbAttackEnd::DTI)->memFree(p_addr);
}

inline void* cJob03ClimbBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03ClimbBase::DTI)->memAlloc(sz, align, ::cJob03ClimbBase::DTI.::MtDTI::getID());
}

inline void cJob03ClimbBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03ClimbBase::DTI)->memFree(p_addr);
}

inline void* cJob03Custom07::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom07::DTI)->memAlloc(sz, align, ::cJob03Custom07::DTI.::MtDTI::getID());
}

inline void cJob03Custom07::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03Custom07::DTI)->memFree(p_addr);
}

inline void* cJob03Custom09::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom09::DTI)->memAlloc(sz, align, ::cJob03Custom09::DTI.::MtDTI::getID());
}

inline void cJob03Custom09::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03Custom09::DTI)->memFree(p_addr);
}

inline void cJob03Custom13::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03Custom13::DTI)->memFree(p_addr);
}

inline void cJob03Custom13Atk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob03Custom13Atk::DTI)->memFree(p_addr);
}

inline void* cJob03Custom14AttackBase<cJob03ClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom14AttackBase<cJob03ClimbBase>::DTI)->memAlloc(sz, align, ::cJob03Custom14AttackBase<cJob03ClimbBase>::DTI.::MtDTI::getID());
}

inline void* cJob03Custom14LoopBase<cJob03ClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob03Custom14LoopBase<cJob03ClimbBase>::DTI)->memAlloc(sz, align, ::cJob03Custom14LoopBase<cJob03ClimbBase>::DTI.::MtDTI::getID());
}

inline cJob03Custom14LoopBase<cJob03ClimbBase>::cJob03Custom14LoopBase() {
    this->mTurnStart = false;
    this->mFlgClimb = false;
    this->mRendaStart = false;
    this->mMaxLevel = 0;
    this->mNeedCount = 0;
    this->mWazaTimeMax = 0.0f;
    this->mWazaTime = 0.0f;
    this->mTurnResult = ::MtVector3::Zero;
    this->mCatchAction = false;
    this->mSyncTimer = 0.0f;
    this->mRestartRenda = -1;
}
