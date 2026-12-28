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
class cJob010Custom01AirStrike;
class cJob010Custom01MoreJump;
class cJob10ActCustom01;
class cJob10ActCustom01Jump;
class cJob10ActCustom01Land;
class cJob10AirAttackL;
class cJob10AirAttackLLand;
class cJob10AirAttackS;
class cJob10AirSupportAct;
class cJob10AirSupportActPre;
class cJob10AttackS;
class cJob10AttackSFinish;
class cJob10ClimbAttack;
class cJob10ClimbAttackEnd;
class cJob10Custom02;
class cJob10Custom02Air;
class cJob10Custom03;
class cJob10Custom03End;
class cJob10Custom03Finish;
class cJob10Custom04;
class cJob10Custom04Atk;
class cJob10Custom05;
class cJob10Custom05Fire;
class cJob10Custom05FireAir;
class cJob10Custom05FireAirPre;
class cJob10Custom05FirePre;
class cJob10Custom05Pre;
class cJob10Custom06;
class cJob10Custom06Fire;
class cJob10Custom06FireClimb;
class cJob10Custom06Pre;
class cJob10Custom07;
class cJob10Custom07Shl;
class cJob10Custom08;
class cJob10Custom08End;
class cJob10Custom08Shot;
class cJob10Custom08ShotPre;
class cJob10CustomAttackBase;
class cJob10Dodge;
class cJob10ExecuteBoost;
class cJob10NormalAttackBase;
class cJob10SupportAct;
class cJob10SupportActPre;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cJob10ClimbAttack : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    bool mIsReserve;  // offset: 0xc0
    f32 mMotionSpeed;  // offset: 0xc4
public:
    static MyDTI DTI;
};

class cJob10ClimbAttackEnd : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom06FireClimb : public cHumanActEnemyClimbBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob10Custom06FireClimb();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsSuccess;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob10CustomAttackBase : public cHumanCustomBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10NormalAttackBase : public cHumanActBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10SupportAct : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10SupportActPre : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob010Custom01AirStrike : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsDispShl;  // offset: 0x41
    bool mIsOnJumpParam;  // offset: 0x42
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob010Custom01MoreJump : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsOnJumpParam;  // offset: 0x41
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob10ActCustom01 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsHorming;  // offset: 0x41
    static MyDTI DTI;
};

class cJob10ActCustom01Jump : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10ActCustom01Land : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10AirAttackL : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsFall;  // offset: 0x50
    bool mIsOnJumpParam;  // offset: 0x51
public:
    static MyDTI DTI;
};

class cJob10AirAttackLLand : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    u8 mNowHeightPower;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob10AirAttackS : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsCanLand;  // offset: 0x51
public:
    static MyDTI DTI;
};

class cJob10AirSupportAct : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10AirSupportActPre : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10AttackS : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob10AttackS();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob10AttackSFinish : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom02 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob10Custom02();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsRotate;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob10Custom02Air : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom03 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob10Custom03();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void startRendaCheck();
    void setOrgFinishAction();
private:
    u32 mNowLoopCount;  // offset: 0x44
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x48
    bool mFirstRenda;  // offset: 0x50
    bool mRendaSucceed;  // offset: 0x51
    bool mIsBoostMot;  // offset: 0x52
public:
    static MyDTI DTI;
};

class cJob10Custom03End : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom03Finish : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom04 : public cJob10CustomAttackBase
{
public:
    enum SET_MOTION_TYPE
    {
        SMT_WAIT = 0,
        SMT_FRONT = 1,
        SMT_BACK = 2,
        SMT_LEFT = 3,
        SMT_RIGHT = 4,
    };
    enum TURN_TYPE
    {
        TURN_TYPE_NONE = 0,
        TURN_TYPE_LEFT = 1,
        TURN_TYPE_RIGHT = 2,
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
    cJob10Custom04();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void setMotionOrg(SET_MOTION_TYPE type);
    void moveSubTurnUp();
    void moveSubPos();
    void moveSubCharge();
    void moveSubTurnDown();
private:
    bool mFlgTurnMove;  // offset: 0x41
    bool mFlgTurnUp;  // offset: 0x42
    bool mIsMove;  // offset: 0x43
    MtVector3 mTurnTarget;  // offset: 0x50
    SET_MOTION_TYPE mMoveType;  // offset: 0x60
    SET_MOTION_TYPE mMoveTypeOld;  // offset: 0x64
    TURN_TYPE mTurnType;  // offset: 0x68
    f32 mTurnNow;  // offset: 0x6c
    bool mDispMarker;  // offset: 0x70
    u32 mNowChageLevel;  // offset: 0x74
public:
    static MyDTI DTI;
};

class cJob10Custom04Atk : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob10Custom04Atk();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
private:
    void calcTargetPos();
private:
    bool mIsShlShot;  // offset: 0x41
    MtVector3 mTargetPos;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob10Custom05 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom05Fire : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mCallingCam;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob10Custom05FireAir : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsjumped;  // offset: 0x50
    bool mCallingCam;  // offset: 0x51
public:
    static MyDTI DTI;
};

class cJob10Custom05FireAirPre : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsHitMax;  // offset: 0x50
    bool mCallingCam;  // offset: 0x51
public:
    static MyDTI DTI;
};

class cJob10Custom05FirePre : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsHitMax;  // offset: 0x41
    bool mCallingCam;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cJob10Custom05Pre : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom06 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom06Fire : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mIsSuccess;  // offset: 0x41
    static MyDTI DTI;
};

class cJob10Custom06Pre : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom07 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom07Shl : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom08 : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool mHasStartedCharge;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob10Custom08End : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Custom08Shot : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cJob10Custom08Shot();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mLoopTime;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob10Custom08ShotPre : public cJob10CustomAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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

class cJob10Dodge : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    f32 getRotSpeed() const;
private:
    bool mIsBoost;  // offset: 0x41
    bool mIsRotManual;  // offset: 0x42
    f32 mAbilityRate;  // offset: 0x44
    f32 mSpeed;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob10ExecuteBoost : public cJob10NormalAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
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
    bool getIsStartDecSpirit();
public:
    bool mIsStartDecSpirit;  // offset: 0x41
    static MyDTI DTI;
};

inline void* cJob010Custom01AirStrike::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob010Custom01MoreJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10ActCustom01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10ActCustom01Jump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10ActCustom01Land::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10AirAttackL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10AirAttackLLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10AirAttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10AirSupportAct::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10AirSupportActPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob10AttackS::cJob10AttackS() {
}

inline void* cJob10AttackSFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10ClimbAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10ClimbAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom02::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom02Air::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom03::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom03End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom03Finish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom04::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom04Atk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom05::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom05Fire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom05FireAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom05FireAirPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom05FirePre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom05Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom06::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom06Fire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom06FireClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob10Custom06FireClimb::cJob10Custom06FireClimb() {
    this->mIsSuccess = true;
}

inline void* cJob10Custom06Pre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom07::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom07Shl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom08::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom08End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom08Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Custom08ShotPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10CustomAttackBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10Dodge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10ExecuteBoost::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10NormalAttackBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10SupportAct::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob10SupportActPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cJob10Custom02::cJob10Custom02() : mIsRotate(false) {
}

inline MtAllocator* cJob10Custom02::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom02::DTI);
}

inline void* cJob10Custom02::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob10Custom02::DTI.::MtDTI::getID());
}

inline cJob10Custom03::cJob10Custom03() {
    mNowLoopCount = 0;
    mFirstRenda = false;
    mRendaSucceed = false;
    mIsBoostMot = false;
}

inline MtAllocator* cJob10Custom03::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom03::DTI);
}

inline void* cJob10Custom03::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob10Custom03::DTI.::MtDTI::getID());
}

inline cJob10Custom04::cJob10Custom04() {
    mIsMove = false;
    mFlgTurnMove = false;
    mTurnTarget = MtVector3::Zero;
    mMoveType = SMT_WAIT;
    mMoveTypeOld = SMT_WAIT;
    mTurnType = TURN_TYPE_NONE;
    mTurnNow = 0.0f;
    mDispMarker = false;
    mNowChageLevel = 0;
    mFlgTurnUp = false;
}

inline MtAllocator* cJob10Custom04::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom04::DTI);
}

inline void* cJob10Custom04::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob10Custom04::DTI.::MtDTI::getID());
}

inline cJob10Custom04Atk::cJob10Custom04Atk() {
    mIsShlShot = false;
}

inline MtAllocator* cJob10Custom04Atk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom04Atk::DTI);
}

inline void* cJob10Custom04Atk::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob10Custom04Atk::DTI.::MtDTI::getID());
}

inline cJob10Custom08Shot::cJob10Custom08Shot() : mLoopTime(0.0f) {
}

inline MtAllocator* cJob10Custom08Shot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom08Shot::DTI);
}

inline void* cJob10Custom08Shot::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob10Custom08Shot::DTI.::MtDTI::getID());
}

inline f32 cJob10Dodge::getRotSpeed() const {
    f32 rotSpeed = mpHuman->getJobAdjustParam(3u);
    if (mIsBoost) {
        rotSpeed = mpHuman->getJobAdjustParam(4u);
    }
    if (mpHuman->getContextPlayerInfo() != nullptr) {
        s32 level = 0;
        s32 param = 0;
        u32 index = 0;
        if (mIsBoost) {
            index = 1;
        }
        const bool isEnableAbility0406 = mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0406, level, param, index);
        if (isEnableAbility0406) {
            rotSpeed += static_cast<f32>(param);
        }
    }
    return rotSpeed;
}

inline bool cJob10ExecuteBoost::getIsStartDecSpirit() {
    return mIsStartDecSpirit;
}

inline void* cJob010Custom01AirStrike::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob010Custom01AirStrike::DTI)->memAlloc(sz, align, ::cJob010Custom01AirStrike::DTI.::MtDTI::getID());
}

inline void cJob010Custom01AirStrike::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob010Custom01AirStrike::DTI)->memFree(p_addr);
}

inline void* cJob010Custom01MoreJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob010Custom01MoreJump::DTI)->memAlloc(sz, align, ::cJob010Custom01MoreJump::DTI.::MtDTI::getID());
}

inline void cJob010Custom01MoreJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob010Custom01MoreJump::DTI)->memFree(p_addr);
}

inline void* cJob10ActCustom01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10ActCustom01::DTI)->memAlloc(sz, align, ::cJob10ActCustom01::DTI.::MtDTI::getID());
}

inline void cJob10ActCustom01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10ActCustom01::DTI)->memFree(p_addr);
}

inline void* cJob10ActCustom01Jump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10ActCustom01Jump::DTI)->memAlloc(sz, align, ::cJob10ActCustom01Jump::DTI.::MtDTI::getID());
}

inline void cJob10ActCustom01Jump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10ActCustom01Jump::DTI)->memFree(p_addr);
}

inline void* cJob10ActCustom01Land::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10ActCustom01Land::DTI)->memAlloc(sz, align, ::cJob10ActCustom01Land::DTI.::MtDTI::getID());
}

inline void cJob10ActCustom01Land::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10ActCustom01Land::DTI)->memFree(p_addr);
}

inline void* cJob10AirAttackL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AirAttackL::DTI)->memAlloc(sz, align, ::cJob10AirAttackL::DTI.::MtDTI::getID());
}

inline void cJob10AirAttackL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AirAttackL::DTI)->memFree(p_addr);
}

inline void* cJob10AirAttackLLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AirAttackLLand::DTI)->memAlloc(sz, align, ::cJob10AirAttackLLand::DTI.::MtDTI::getID());
}

inline void cJob10AirAttackLLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AirAttackLLand::DTI)->memFree(p_addr);
}

inline void* cJob10AirAttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AirAttackS::DTI)->memAlloc(sz, align, ::cJob10AirAttackS::DTI.::MtDTI::getID());
}

inline void cJob10AirAttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AirAttackS::DTI)->memFree(p_addr);
}

inline void* cJob10AirSupportAct::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AirSupportAct::DTI)->memAlloc(sz, align, ::cJob10AirSupportAct::DTI.::MtDTI::getID());
}

inline void cJob10AirSupportAct::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AirSupportAct::DTI)->memFree(p_addr);
}

inline void* cJob10AirSupportActPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AirSupportActPre::DTI)->memAlloc(sz, align, ::cJob10AirSupportActPre::DTI.::MtDTI::getID());
}

inline void cJob10AirSupportActPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AirSupportActPre::DTI)->memFree(p_addr);
}

inline void* cJob10AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AttackS::DTI)->memAlloc(sz, align, ::cJob10AttackS::DTI.::MtDTI::getID());
}

inline void cJob10AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AttackS::DTI)->memFree(p_addr);
}

inline void* cJob10AttackSFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10AttackSFinish::DTI)->memAlloc(sz, align, ::cJob10AttackSFinish::DTI.::MtDTI::getID());
}

inline void cJob10AttackSFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10AttackSFinish::DTI)->memFree(p_addr);
}

inline void* cJob10ClimbAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10ClimbAttack::DTI)->memAlloc(sz, align, ::cJob10ClimbAttack::DTI.::MtDTI::getID());
}

inline void cJob10ClimbAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10ClimbAttack::DTI)->memFree(p_addr);
}

inline void* cJob10ClimbAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10ClimbAttackEnd::DTI)->memAlloc(sz, align, ::cJob10ClimbAttackEnd::DTI.::MtDTI::getID());
}

inline void cJob10ClimbAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10ClimbAttackEnd::DTI)->memFree(p_addr);
}

inline void cJob10Custom02::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom02::DTI)->memFree(p_addr);
}

inline void* cJob10Custom02Air::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom02Air::DTI)->memAlloc(sz, align, ::cJob10Custom02Air::DTI.::MtDTI::getID());
}

inline void cJob10Custom02Air::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom02Air::DTI)->memFree(p_addr);
}

inline void cJob10Custom03::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom03::DTI)->memFree(p_addr);
}

inline void* cJob10Custom03End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom03End::DTI)->memAlloc(sz, align, ::cJob10Custom03End::DTI.::MtDTI::getID());
}

inline void cJob10Custom03End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom03End::DTI)->memFree(p_addr);
}

inline void* cJob10Custom03Finish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom03Finish::DTI)->memAlloc(sz, align, ::cJob10Custom03Finish::DTI.::MtDTI::getID());
}

inline void cJob10Custom03Finish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom03Finish::DTI)->memFree(p_addr);
}

inline void cJob10Custom04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom04::DTI)->memFree(p_addr);
}

inline void cJob10Custom04Atk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom04Atk::DTI)->memFree(p_addr);
}

inline void* cJob10Custom05::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom05::DTI)->memAlloc(sz, align, ::cJob10Custom05::DTI.::MtDTI::getID());
}

inline void cJob10Custom05::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom05::DTI)->memFree(p_addr);
}

inline void* cJob10Custom05Fire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom05Fire::DTI)->memAlloc(sz, align, ::cJob10Custom05Fire::DTI.::MtDTI::getID());
}

inline void cJob10Custom05Fire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom05Fire::DTI)->memFree(p_addr);
}

inline void* cJob10Custom05FireAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom05FireAir::DTI)->memAlloc(sz, align, ::cJob10Custom05FireAir::DTI.::MtDTI::getID());
}

inline void cJob10Custom05FireAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom05FireAir::DTI)->memFree(p_addr);
}

inline void* cJob10Custom05FireAirPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom05FireAirPre::DTI)->memAlloc(sz, align, ::cJob10Custom05FireAirPre::DTI.::MtDTI::getID());
}

inline void cJob10Custom05FireAirPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom05FireAirPre::DTI)->memFree(p_addr);
}

inline void* cJob10Custom05FirePre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom05FirePre::DTI)->memAlloc(sz, align, ::cJob10Custom05FirePre::DTI.::MtDTI::getID());
}

inline void cJob10Custom05FirePre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom05FirePre::DTI)->memFree(p_addr);
}

inline void* cJob10Custom05Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom05Pre::DTI)->memAlloc(sz, align, ::cJob10Custom05Pre::DTI.::MtDTI::getID());
}

inline void cJob10Custom05Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom05Pre::DTI)->memFree(p_addr);
}

inline void* cJob10Custom06::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom06::DTI)->memAlloc(sz, align, ::cJob10Custom06::DTI.::MtDTI::getID());
}

inline void cJob10Custom06::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom06::DTI)->memFree(p_addr);
}

inline void* cJob10Custom06Fire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom06Fire::DTI)->memAlloc(sz, align, ::cJob10Custom06Fire::DTI.::MtDTI::getID());
}

inline void cJob10Custom06Fire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom06Fire::DTI)->memFree(p_addr);
}

inline void* cJob10Custom06FireClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom06FireClimb::DTI)->memAlloc(sz, align, ::cJob10Custom06FireClimb::DTI.::MtDTI::getID());
}

inline void cJob10Custom06FireClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom06FireClimb::DTI)->memFree(p_addr);
}

inline void* cJob10Custom06Pre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom06Pre::DTI)->memAlloc(sz, align, ::cJob10Custom06Pre::DTI.::MtDTI::getID());
}

inline void cJob10Custom06Pre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom06Pre::DTI)->memFree(p_addr);
}

inline void* cJob10Custom07::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom07::DTI)->memAlloc(sz, align, ::cJob10Custom07::DTI.::MtDTI::getID());
}

inline void cJob10Custom07::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom07::DTI)->memFree(p_addr);
}

inline void* cJob10Custom07Shl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom07Shl::DTI)->memAlloc(sz, align, ::cJob10Custom07Shl::DTI.::MtDTI::getID());
}

inline void cJob10Custom07Shl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom07Shl::DTI)->memFree(p_addr);
}

inline void* cJob10Custom08::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom08::DTI)->memAlloc(sz, align, ::cJob10Custom08::DTI.::MtDTI::getID());
}

inline void cJob10Custom08::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom08::DTI)->memFree(p_addr);
}

inline void* cJob10Custom08End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom08End::DTI)->memAlloc(sz, align, ::cJob10Custom08End::DTI.::MtDTI::getID());
}

inline void cJob10Custom08End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom08End::DTI)->memFree(p_addr);
}

inline void cJob10Custom08Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom08Shot::DTI)->memFree(p_addr);
}

inline void* cJob10Custom08ShotPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Custom08ShotPre::DTI)->memAlloc(sz, align, ::cJob10Custom08ShotPre::DTI.::MtDTI::getID());
}

inline void cJob10Custom08ShotPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Custom08ShotPre::DTI)->memFree(p_addr);
}

inline void* cJob10CustomAttackBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10CustomAttackBase::DTI)->memAlloc(sz, align, ::cJob10CustomAttackBase::DTI.::MtDTI::getID());
}

inline void cJob10CustomAttackBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10CustomAttackBase::DTI)->memFree(p_addr);
}

inline void* cJob10Dodge::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10Dodge::DTI)->memAlloc(sz, align, ::cJob10Dodge::DTI.::MtDTI::getID());
}

inline void cJob10Dodge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10Dodge::DTI)->memFree(p_addr);
}

inline void* cJob10ExecuteBoost::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10ExecuteBoost::DTI)->memAlloc(sz, align, ::cJob10ExecuteBoost::DTI.::MtDTI::getID());
}

inline void cJob10ExecuteBoost::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10ExecuteBoost::DTI)->memFree(p_addr);
}

inline void* cJob10NormalAttackBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10NormalAttackBase::DTI)->memAlloc(sz, align, ::cJob10NormalAttackBase::DTI.::MtDTI::getID());
}

inline void cJob10NormalAttackBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10NormalAttackBase::DTI)->memFree(p_addr);
}

inline void* cJob10SupportAct::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10SupportAct::DTI)->memAlloc(sz, align, ::cJob10SupportAct::DTI.::MtDTI::getID());
}

inline void cJob10SupportAct::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10SupportAct::DTI)->memFree(p_addr);
}

inline void* cJob10SupportActPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob10SupportActPre::DTI)->memAlloc(sz, align, ::cJob10SupportActPre::DTI.::MtDTI::getID());
}

inline void cJob10SupportActPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob10SupportActPre::DTI)->memFree(p_addr);
}
