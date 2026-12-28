#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cpJob09.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cJumpParamCtrl;

// Declarations
class cJob09AirAttackS;
class cJob09AttackLClimbBase;
class cJob09AttackS;
class cJob09AvoidAlchemy;
class cJob09Custom01;
class cJob09Custom01Attack;
class cJob09Custom02;
class cJob09Custom02AirStart;
class cJob09Custom02Finish;
class cJob09Custom03;
class cJob09Custom03Attack;
class cJob09Custom03Stop;
class cJob09Custom04;
class cJob09Custom05;
class cJob09Custom05Finish;
class cJob09Custom06;
class cJob09Custom06Air;
class cJob09Custom06AirPre;
class cJob09Custom06Jump;
class cJob09Custom07;
class cJob09Custom08;
class cJob09Custom08Finish;
class cJob09Custom10AirStart;
class cJob09Custom10ComAction;
class cJob09Custom10ComLand;
class cJob09Custom10LandStart;
class cJob09DelayAttack;
class cJob09ReleaseAlchemy;
class cJob09ReleaseAlchemyPre;
class cJob09SecondJump;
template <typename ParentClass> class cJob09AttackLFinishBase;
template <typename ParentClass> class cJob09AttackLLoopBase;
template <typename ParentClass> class cJob09AttackLStartBase;
template <typename ParentClass> class cJob09AttackLStopBase;
template <typename ParentClass> class cJob09Custom09Base;
template <typename ParentClass> class cJob09Custom09FinishBase;
template <typename ParentClass> class cJob09Custom09ReleaseBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob09AirAttackS : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    void createShl();
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsForward;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob09AttackLClimbBase : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09AttackS : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09AttackS();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    void createShl();
private:
    u32 mIndex;  // offset: 0x44
    s32 mAttackIndex;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09AvoidAlchemy : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    MtVector3 mMoveVector;  // offset: 0x50
    f32 mSpeed;  // offset: 0x60
    f32 mAbilityRate;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cJob09Custom01 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom01Attack : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom01Attack();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void createShell();
private:
    f32 mCameraTime;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob09Custom02 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom02AirStart : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom02Finish : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom02Finish();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void setPillarShlNo();
    void createShell();
private:
    u32 mPillarShiNo;  // offset: 0x44
    bool mFlgStep2;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09Custom03 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsAngleHoming;  // offset: 0x41
    MtVector3 mMoveVector;  // offset: 0x50
    f32 mSpeed;  // offset: 0x60
    f32 mMoveLength;  // offset: 0x64
    f32 mMaxMoveLength;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cJob09Custom03Attack : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    void createShl(bool flg_sp);
private:
    s32 mAttackIndexNormal;  // offset: 0x44
    s32 mAttackIndexSp;  // offset: 0x48
    MtVector3 mMoveVector;  // offset: 0x50
    f32 mSpeed;  // offset: 0x60
    bool mTargetNear;  // offset: 0x64
    u32 mStopCheckCount;  // offset: 0x68
    bool mIsAngleHoming;  // offset: 0x6c
public:
    static MyDTI DTI;
};

class cJob09Custom03Stop : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom04 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    void createShl();
public:
    static MyDTI DTI;
};

class cJob09Custom05 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom05Finish : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    void createShl();
public:
    static MyDTI DTI;
};

class cJob09Custom06 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom06();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void createShl();
    void requestShlSe();
private:
    u32 mShlUniqId;  // offset: 0x44
    bool mSlaveCreatedShl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09Custom06Air : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom06Air();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void createShl();
    void requestShlSe();
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    u32 mShlUniqId;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob09Custom06AirPre : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom06Jump : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom07 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    void createShl();
public:
    static MyDTI DTI;
};

class cJob09Custom08 : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom08();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mFlgAir;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09Custom08Finish : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom08Finish();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mFlgAir;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09Custom10AirStart : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom10ComAction : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09Custom10ComAction();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void createShl();
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mIsAirAction;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob09Custom10ComLand : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09Custom10LandStart : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob09DelayAttack : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    void createShl();
private:
    bool mIsHoming;  // offset: 0x41
    u32 mIndex;  // offset: 0x44
    s32 mAttackIndex;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09ReleaseAlchemy : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09ReleaseAlchemy();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mFlgAir;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09ReleaseAlchemyPre : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09ReleaseAlchemyPre();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mFlgAir;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob09SecondJump : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob09SecondJump();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    bool mFlgUpdateJumpMove;  // offset: 0x50
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLFinishBase<cHumanActBase> : public cHumanActBase
{
public:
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
    cJob09AttackLFinishBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    s32 mShlConstJoint;  // offset: 0x50
    MtVector3 mShlOffset;  // offset: 0x60
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLFinishBase<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09AttackLFinishBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0xc0
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xc8
    s32 mShlConstJoint;  // offset: 0xd0
    MtVector3 mShlOffset;  // offset: 0xe0
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLLoopBase<cHumanActBase> : public cHumanActBase
{
public:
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
    cJob09AttackLLoopBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    s32 mShlConstJoint;  // offset: 0x50
    MtVector3 mShlOffset;  // offset: 0x60
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLLoopBase<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09AttackLLoopBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0xc0
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xc8
    s32 mShlConstJoint;  // offset: 0xd0
    MtVector3 mShlOffset;  // offset: 0xe0
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLStartBase<cHumanActBase> : public cHumanActBase
{
public:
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
    cJob09AttackLStartBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    s32 mShlConstJoint;  // offset: 0x50
    MtVector3 mShlOffset;  // offset: 0x60
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLStartBase<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09AttackLStartBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0xc0
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xc8
    s32 mShlConstJoint;  // offset: 0xd0
    MtVector3 mShlOffset;  // offset: 0xe0
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLStopBase<cHumanActBase> : public cHumanActBase
{
public:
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
    cJob09AttackLStopBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0x44
public:
    static MyDTI DTI;
};

template <>
class cJob09AttackLStopBase<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09AttackLStopBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mSpAlchemyStat;  // offset: 0xc0
public:
    static MyDTI DTI;
};

template <>
class cJob09Custom09Base<cHumanCustomBase> : public cHumanCustomBase
{
public:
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
    cJob09Custom09Base();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void progEnd();
private:
    cpJob09::SP_ALCHEMY_STAT mActionState;  // offset: 0x44
    bool mLandContinue;  // offset: 0x48
public:
    static MyDTI DTI;
};

template <>
class cJob09Custom09Base<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09Custom09Base();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void progEnd();
private:
    cpJob09::SP_ALCHEMY_STAT mActionState;  // offset: 0xc0
    bool mLandContinue;  // offset: 0xc4
public:
    static MyDTI DTI;
};

template <>
class cJob09Custom09FinishBase<cHumanCustomBase> : public cHumanCustomBase
{
public:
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
    cJob09Custom09FinishBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mActionState;  // offset: 0x44
    bool mFlgAlchemyRelease;  // offset: 0x48
public:
    static MyDTI DTI;
};

template <>
class cJob09Custom09FinishBase<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09Custom09FinishBase();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mActionState;  // offset: 0xc0
    bool mFlgAlchemyRelease;  // offset: 0xc4
public:
    static MyDTI DTI;
};

template <>
class cJob09Custom09ReleaseBase<cHumanCustomBase> : public cHumanCustomBase
{
public:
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
    cJob09Custom09ReleaseBase();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mActionState;  // offset: 0x44
public:
    static MyDTI DTI;
};

template <>
class cJob09Custom09ReleaseBase<cJob09AttackLClimbBase> : public cJob09AttackLClimbBase
{
public:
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
    cJob09Custom09ReleaseBase();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cpJob09::SP_ALCHEMY_STAT mActionState;  // offset: 0xc0
public:
    static MyDTI DTI;
};

inline void* cJob09AirAttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09AttackLClimbBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob09AttackS::cJob09AttackS() {
    this->mIndex = 0;
    this->mAttackIndex = 0;
}

inline void* cJob09AvoidAlchemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom01Attack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom02::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom02AirStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom02Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom03::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom03Attack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom03Stop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom04::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom05::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom05Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom06::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom06Air::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob09Custom06Air::cJob09Custom06Air() {
    this->mShlUniqId = 0;
}

inline void* cJob09Custom06AirPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom06Jump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom07::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom08::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom08Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom10AirStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom10ComAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob09Custom10ComAction::cJob09Custom10ComAction() {
    this->mIsAirAction = false;
}

inline void* cJob09Custom10ComLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09Custom10LandStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09DelayAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob09ReleaseAlchemy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob09ReleaseAlchemy::cJob09ReleaseAlchemy() {
    this->mFlgAir = false;
}

inline void* cJob09ReleaseAlchemyPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob09ReleaseAlchemyPre::cJob09ReleaseAlchemyPre() {
    this->mFlgAir = false;
}

inline void* cJob09SecondJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob09SecondJump::cJob09SecondJump() {
    this->mFlgUpdateJumpMove = false;
}

inline cJob09AttackLStopBase<cHumanActBase>::cJob09AttackLStopBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
}

inline cJob09AttackLStopBase<cJob09AttackLClimbBase>::cJob09AttackLStopBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
}

inline MtAllocator* cJob09Custom09Base<cHumanCustomBase>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom09Base<cHumanCustomBase>::DTI);
}

inline void* cJob09Custom09Base<cHumanCustomBase>::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom09Base<cHumanCustomBase>::DTI.::MtDTI::getID());
}

inline cJob09Custom09Base<cHumanCustomBase>::cJob09Custom09Base() {
    mActionState = cpJob09::STAT_LAND;
    mLandContinue = false;
}

inline cJob09Custom09Base<cJob09AttackLClimbBase>::cJob09Custom09Base() {
    this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mLandContinue = false;
}

inline MtAllocator* cJob09Custom09FinishBase<cHumanCustomBase>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom09FinishBase<cHumanCustomBase>::DTI);
}

inline void* cJob09Custom09FinishBase<cHumanCustomBase>::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom09FinishBase<cHumanCustomBase>::DTI.::MtDTI::getID());
}

inline cJob09Custom09FinishBase<cHumanCustomBase>::cJob09Custom09FinishBase() {
    mFlgAlchemyRelease = false;
    mActionState = cpJob09::STAT_LAND;
}

inline cJob09Custom09FinishBase<cJob09AttackLClimbBase>::cJob09Custom09FinishBase() {
    this->mFlgAlchemyRelease = false;
    this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
}

inline MtAllocator* cJob09Custom09ReleaseBase<cHumanCustomBase>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom09ReleaseBase<cHumanCustomBase>::DTI);
}

inline void* cJob09Custom09ReleaseBase<cHumanCustomBase>::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom09ReleaseBase<cHumanCustomBase>::DTI.::MtDTI::getID());
}

inline cJob09Custom09ReleaseBase<cHumanCustomBase>::cJob09Custom09ReleaseBase() {
    mActionState = cpJob09::STAT_LAND;
}

inline cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::cJob09Custom09ReleaseBase() {
    this->mActionState = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJob09AirAttackS::createShl() {
    cpShlShotCtrl::cShlShotReqInfo info;
    info.mShotGroup = 2;
    if (mIsForward) {
        info.mShotIndex = 0;
    } else {
        info.mShotIndex = 1;
    }
    info.mPos = mpHuman->getWorldPos();
    info.mDirection = mpHuman->getQuat().getDirection();
    info.addShotSts(static_cast<cpShlShotCtrl::SHL_NET_STS>(cpShlShotCtrl::SHL_NET_STS_POS | cpShlShotCtrl::SHL_NET_STS_DIR));
    mpHuman->getShlShotCtrlPtr()->requestShotShell(info, true);
}

inline cJob09Custom01Attack::cJob09Custom01Attack() : mCameraTime(0.0f) {
}

inline MtAllocator* cJob09Custom01Attack::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom01Attack::DTI);
}

inline void* cJob09Custom01Attack::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom01Attack::DTI.::MtDTI::getID());
}

inline cJob09Custom02Finish::cJob09Custom02Finish() {
    mPillarShiNo = 0;
    mFlgStep2 = false;
}

inline MtAllocator* cJob09Custom02Finish::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom02Finish::DTI);
}

inline void* cJob09Custom02Finish::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom02Finish::DTI.::MtDTI::getID());
}

inline cJob09Custom06::cJob09Custom06() {
    mShlUniqId = 0;
    mSlaveCreatedShl = false;
}

inline MtAllocator* cJob09Custom06::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom06::DTI);
}

inline void* cJob09Custom06::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom06::DTI.::MtDTI::getID());
}

inline cJob09Custom08::cJob09Custom08() {
    mFlgAir = false;
}

inline MtAllocator* cJob09Custom08::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom08::DTI);
}

inline void* cJob09Custom08::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom08::DTI.::MtDTI::getID());
}

inline cJob09Custom08Finish::cJob09Custom08Finish() {
    mFlgAir = false;
}

inline MtAllocator* cJob09Custom08Finish::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom08Finish::DTI);
}

inline void* cJob09Custom08Finish::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob09Custom08Finish::DTI.::MtDTI::getID());
}

inline void* cJob09AirAttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AirAttackS::DTI)->memAlloc(sz, align, ::cJob09AirAttackS::DTI.::MtDTI::getID());
}

inline void cJob09AirAttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09AirAttackS::DTI)->memFree(p_addr);
}

inline void* cJob09AttackLClimbBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLClimbBase::DTI)->memAlloc(sz, align, ::cJob09AttackLClimbBase::DTI.::MtDTI::getID());
}

inline void cJob09AttackLClimbBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09AttackLClimbBase::DTI)->memFree(p_addr);
}

inline void* cJob09AttackLFinishBase<cHumanActBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLFinishBase<cHumanActBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLFinishBase<cHumanActBase>::DTI.::MtDTI::getID());
}

inline cJob09AttackLFinishBase<cHumanActBase>::cJob09AttackLFinishBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mShlConstJoint = -1;
    this->mShlOffset = ::MtVector3::Zero;
}

inline void* cJob09AttackLFinishBase<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLFinishBase<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLFinishBase<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline cJob09AttackLFinishBase<cJob09AttackLClimbBase>::cJob09AttackLFinishBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mShlConstJoint = -1;
    this->mShlOffset = ::MtVector3::Zero;
}

inline void* cJob09AttackLLoopBase<cHumanActBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLLoopBase<cHumanActBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLLoopBase<cHumanActBase>::DTI.::MtDTI::getID());
}

inline cJob09AttackLLoopBase<cHumanActBase>::cJob09AttackLLoopBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mShlConstJoint = -1;
    this->mShlOffset = ::MtVector3::Zero;
}

inline void* cJob09AttackLLoopBase<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLLoopBase<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLLoopBase<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline cJob09AttackLLoopBase<cJob09AttackLClimbBase>::cJob09AttackLLoopBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mShlConstJoint = -1;
    this->mShlOffset = ::MtVector3::Zero;
}

inline void* cJob09AttackLStartBase<cHumanActBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLStartBase<cHumanActBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLStartBase<cHumanActBase>::DTI.::MtDTI::getID());
}

inline cJob09AttackLStartBase<cHumanActBase>::cJob09AttackLStartBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mShlConstJoint = -1;
    this->mShlOffset = ::MtVector3::Zero;
}

inline void* cJob09AttackLStartBase<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLStartBase<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLStartBase<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline cJob09AttackLStartBase<cJob09AttackLClimbBase>::cJob09AttackLStartBase() {
    this->mSpAlchemyStat = static_cast<cpJob09::SP_ALCHEMY_STAT>(0);
    this->mShlConstJoint = -1;
    this->mShlOffset = ::MtVector3::Zero;
}

inline void* cJob09AttackLStopBase<cHumanActBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLStopBase<cHumanActBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLStopBase<cHumanActBase>::DTI.::MtDTI::getID());
}

inline void* cJob09AttackLStopBase<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackLStopBase<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09AttackLStopBase<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline void* cJob09AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AttackS::DTI)->memAlloc(sz, align, ::cJob09AttackS::DTI.::MtDTI::getID());
}

inline void cJob09AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09AttackS::DTI)->memFree(p_addr);
}

inline void* cJob09AvoidAlchemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09AvoidAlchemy::DTI)->memAlloc(sz, align, ::cJob09AvoidAlchemy::DTI.::MtDTI::getID());
}

inline void cJob09AvoidAlchemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09AvoidAlchemy::DTI)->memFree(p_addr);
}

inline void* cJob09Custom01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom01::DTI)->memAlloc(sz, align, ::cJob09Custom01::DTI.::MtDTI::getID());
}

inline void cJob09Custom01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom01::DTI)->memFree(p_addr);
}

inline void cJob09Custom01Attack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom01Attack::DTI)->memFree(p_addr);
}

inline void* cJob09Custom02::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom02::DTI)->memAlloc(sz, align, ::cJob09Custom02::DTI.::MtDTI::getID());
}

inline void cJob09Custom02::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom02::DTI)->memFree(p_addr);
}

inline void* cJob09Custom02AirStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom02AirStart::DTI)->memAlloc(sz, align, ::cJob09Custom02AirStart::DTI.::MtDTI::getID());
}

inline void cJob09Custom02AirStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom02AirStart::DTI)->memFree(p_addr);
}

inline void cJob09Custom02Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom02Finish::DTI)->memFree(p_addr);
}

inline void* cJob09Custom03::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom03::DTI)->memAlloc(sz, align, ::cJob09Custom03::DTI.::MtDTI::getID());
}

inline void cJob09Custom03::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom03::DTI)->memFree(p_addr);
}

inline void* cJob09Custom03Attack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom03Attack::DTI)->memAlloc(sz, align, ::cJob09Custom03Attack::DTI.::MtDTI::getID());
}

inline void cJob09Custom03Attack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom03Attack::DTI)->memFree(p_addr);
}

inline void* cJob09Custom03Stop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom03Stop::DTI)->memAlloc(sz, align, ::cJob09Custom03Stop::DTI.::MtDTI::getID());
}

inline void cJob09Custom03Stop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom03Stop::DTI)->memFree(p_addr);
}

inline void* cJob09Custom04::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom04::DTI)->memAlloc(sz, align, ::cJob09Custom04::DTI.::MtDTI::getID());
}

inline void cJob09Custom04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom04::DTI)->memFree(p_addr);
}

inline void* cJob09Custom05::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom05::DTI)->memAlloc(sz, align, ::cJob09Custom05::DTI.::MtDTI::getID());
}

inline void cJob09Custom05::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom05::DTI)->memFree(p_addr);
}

inline void* cJob09Custom05Finish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom05Finish::DTI)->memAlloc(sz, align, ::cJob09Custom05Finish::DTI.::MtDTI::getID());
}

inline void cJob09Custom05Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom05Finish::DTI)->memFree(p_addr);
}

inline void cJob09Custom06::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom06::DTI)->memFree(p_addr);
}

inline void* cJob09Custom06Air::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom06Air::DTI)->memAlloc(sz, align, ::cJob09Custom06Air::DTI.::MtDTI::getID());
}

inline void cJob09Custom06Air::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom06Air::DTI)->memFree(p_addr);
}

inline void* cJob09Custom06AirPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom06AirPre::DTI)->memAlloc(sz, align, ::cJob09Custom06AirPre::DTI.::MtDTI::getID());
}

inline void cJob09Custom06AirPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom06AirPre::DTI)->memFree(p_addr);
}

inline void* cJob09Custom06Jump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom06Jump::DTI)->memAlloc(sz, align, ::cJob09Custom06Jump::DTI.::MtDTI::getID());
}

inline void cJob09Custom06Jump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom06Jump::DTI)->memFree(p_addr);
}

inline void* cJob09Custom07::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom07::DTI)->memAlloc(sz, align, ::cJob09Custom07::DTI.::MtDTI::getID());
}

inline void cJob09Custom07::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom07::DTI)->memFree(p_addr);
}

inline void cJob09Custom08::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom08::DTI)->memFree(p_addr);
}

inline void cJob09Custom08Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom08Finish::DTI)->memFree(p_addr);
}

inline void* cJob09Custom09Base<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom09Base<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09Custom09Base<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline void* cJob09Custom09FinishBase<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom09FinishBase<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09Custom09FinishBase<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline void* cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::DTI)->memAlloc(sz, align, ::cJob09Custom09ReleaseBase<cJob09AttackLClimbBase>::DTI.::MtDTI::getID());
}

inline void* cJob09Custom10AirStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom10AirStart::DTI)->memAlloc(sz, align, ::cJob09Custom10AirStart::DTI.::MtDTI::getID());
}

inline void cJob09Custom10AirStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom10AirStart::DTI)->memFree(p_addr);
}

inline void* cJob09Custom10ComAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom10ComAction::DTI)->memAlloc(sz, align, ::cJob09Custom10ComAction::DTI.::MtDTI::getID());
}

inline void cJob09Custom10ComAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom10ComAction::DTI)->memFree(p_addr);
}

inline void* cJob09Custom10ComLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom10ComLand::DTI)->memAlloc(sz, align, ::cJob09Custom10ComLand::DTI.::MtDTI::getID());
}

inline void cJob09Custom10ComLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom10ComLand::DTI)->memFree(p_addr);
}

inline void* cJob09Custom10LandStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09Custom10LandStart::DTI)->memAlloc(sz, align, ::cJob09Custom10LandStart::DTI.::MtDTI::getID());
}

inline void cJob09Custom10LandStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09Custom10LandStart::DTI)->memFree(p_addr);
}

inline void* cJob09DelayAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09DelayAttack::DTI)->memAlloc(sz, align, ::cJob09DelayAttack::DTI.::MtDTI::getID());
}

inline void cJob09DelayAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09DelayAttack::DTI)->memFree(p_addr);
}

inline void* cJob09ReleaseAlchemy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09ReleaseAlchemy::DTI)->memAlloc(sz, align, ::cJob09ReleaseAlchemy::DTI.::MtDTI::getID());
}

inline void cJob09ReleaseAlchemy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09ReleaseAlchemy::DTI)->memFree(p_addr);
}

inline void* cJob09ReleaseAlchemyPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09ReleaseAlchemyPre::DTI)->memAlloc(sz, align, ::cJob09ReleaseAlchemyPre::DTI.::MtDTI::getID());
}

inline void cJob09ReleaseAlchemyPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09ReleaseAlchemyPre::DTI)->memFree(p_addr);
}

inline void* cJob09SecondJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob09SecondJump::DTI)->memAlloc(sz, align, ::cJob09SecondJump::DTI.::MtDTI::getID());
}

inline void cJob09SecondJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob09SecondJump::DTI)->memFree(p_addr);
}
