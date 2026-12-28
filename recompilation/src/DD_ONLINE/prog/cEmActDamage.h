#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cEnemyAction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cEmActAirShrink;
class cEmActAirShrinkBlow;
class cEmActAirSwayed;
class cEmActAirSwayedGetup;
class cEmActAirSwayedLanding;
class cEmActAltitudeFall;
class cEmActAltitudeLanding;
class cEmActBind;
class cEmActBlow;
class cEmActBlowLanding;
class cEmActChanceDown;
class cEmActCrush;
class cEmActCrushLanding;
class cEmActCrushLandingToDown;
class cEmActCrushToDown;
class cEmActDead;
class cEmActDeadSelf;
class cEmActDmgDown;
class cEmActDmgToFall;
class cEmActDown;
class cEmActFallSwayed;
class cEmActFallSwayedLanding;
class cEmActFallToDown;
class cEmActGetup;
class cEmActGetupFromChanceDown;
class cEmActGuardBreak;
class cEmActGuardHit;
class cEmActJumpSwayed;
class cEmActJumpSwayedGetup;
class cEmActJumpSwayedLanding;
class cEmActMoveFreezeDie;
class cEmActQuake;
class cEmActRigid;
class cEmActRigidAir;
class cEmActRigidEnd;
class cEmActRigidFly;
class cEmActRigidLanding;
class cEmActShrink;
class cEmActSleepLoop;
class cEmActSleepStart;
class cEmActSpBlow;
class cEmActStun;
class cEmActStunEnd;
class cEmActSwayed;
class cEmActSwayedEnd;
class cEmActToDown;
class cEmActWind;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActAirShrink : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActAirShrinkBlow : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void updateVel();
public:
    static MyDTI DTI;
};

class cEmActAirSwayed : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActAirSwayedGetup : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActAirSwayedLanding : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActAltitudeFall : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActBind : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActBlow : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void updateVel();
public:
    static MyDTI DTI;
};

class cEmActBlowLanding : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActCrush : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActCrushLanding : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActCrushLandingToDown : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActCrushToDown : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActDead : public cEmActDeadBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActDead();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mCallEffectTimer;  // offset: 0x68
    f32 mEraseTimer;  // offset: 0x6c
public:
    static MyDTI DTI;
};

class cEmActDeadSelf : public cEmActDeadBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mCallEffectTimer;  // offset: 0x68
    f32 mEraseTimer;  // offset: 0x6c
    static MyDTI DTI;
};

class cEmActDmgDown : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActDmgToFall : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActDown : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActFallSwayed : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActFallSwayedLanding : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActFallToDown : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActGetup : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActGetupFromChanceDown : public cEmActGetup
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
public:
    static MyDTI DTI;
};

class cEmActGuardBreak : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActGuardHit : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActJumpSwayed : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActJumpSwayedGetup : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActJumpSwayedLanding : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActMoveFreezeDie : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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
    f32 mStopTime;  // offset: 0x68
    static MyDTI DTI;
};

class cEmActQuake : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActRigid : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActRigidAir : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActRigidEnd : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActRigidFly : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActRigidLanding : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActShrink : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void updateVel();
public:
    static MyDTI DTI;
};

class cEmActSleepLoop : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActSleepStart : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActSpBlow : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void updateVel();
public:
    static MyDTI DTI;
};

class cEmActStun : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActStunEnd : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActSwayed : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActSwayed();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsContinueShake;  // offset: 0x65
public:
    static MyDTI DTI;
};

class cEmActSwayedEnd : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActToDown : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActWind : public cEmActDamageBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    void setWindVelocity();
    void updateVel();
public:
    bool mIsUseDmColParam;  // offset: 0x65
    static MyDTI DTI;
};

class cEmActAltitudeLanding : public cEmActBlowLanding
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActChanceDown : public cEmActDown
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

inline void* cEmActAirShrink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirShrinkBlow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirSwayed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirSwayedGetup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirSwayedLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAltitudeFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAltitudeLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBlow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBlowLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActChanceDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActCrush::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActCrushLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActCrushLandingToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActCrushToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDeadSelf::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDmgDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDmgToFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActFallSwayed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActFallSwayedLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActFallToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGetup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGetupFromChanceDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGuardBreak::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGuardHit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActJumpSwayed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActJumpSwayedGetup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActJumpSwayedLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActMoveFreezeDie::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActQuake::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActRigid::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActRigidAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActRigidEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActRigidFly::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActRigidLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActShrink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActSleepLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActSleepStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActSpBlow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActStun::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActStunEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActSwayed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActSwayedEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActToDown::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActWind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cEmActDead::cEmActDead() {
    mEraseTimer = 0.0f;
    mCallEffectTimer = 0.0f;
}

inline cEmActSwayed::cEmActSwayed() : mIsContinueShake(false) {
}

inline MtAllocator* cEmActSwayed::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cEmActSwayed::DTI);
}

inline void* cEmActSwayed::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cEmActSwayed::DTI.::MtDTI::getID());
}

inline void* cEmActAirShrink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirShrink::DTI)->memAlloc(sz, align, ::cEmActAirShrink::DTI.::MtDTI::getID());
}

inline void cEmActAirShrink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirShrink::DTI)->memFree(p_addr);
}

inline void* cEmActAirShrinkBlow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirShrinkBlow::DTI)->memAlloc(sz, align, ::cEmActAirShrinkBlow::DTI.::MtDTI::getID());
}

inline void cEmActAirShrinkBlow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirShrinkBlow::DTI)->memFree(p_addr);
}

inline void* cEmActAirSwayed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirSwayed::DTI)->memAlloc(sz, align, ::cEmActAirSwayed::DTI.::MtDTI::getID());
}

inline void cEmActAirSwayed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirSwayed::DTI)->memFree(p_addr);
}

inline void* cEmActAirSwayedGetup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirSwayedGetup::DTI)->memAlloc(sz, align, ::cEmActAirSwayedGetup::DTI.::MtDTI::getID());
}

inline void cEmActAirSwayedGetup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirSwayedGetup::DTI)->memFree(p_addr);
}

inline void* cEmActAirSwayedLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirSwayedLanding::DTI)->memAlloc(sz, align, ::cEmActAirSwayedLanding::DTI.::MtDTI::getID());
}

inline void cEmActAirSwayedLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirSwayedLanding::DTI)->memFree(p_addr);
}

inline void* cEmActAltitudeFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAltitudeFall::DTI)->memAlloc(sz, align, ::cEmActAltitudeFall::DTI.::MtDTI::getID());
}

inline void cEmActAltitudeFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAltitudeFall::DTI)->memFree(p_addr);
}

inline void* cEmActAltitudeLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAltitudeLanding::DTI)->memAlloc(sz, align, ::cEmActAltitudeLanding::DTI.::MtDTI::getID());
}

inline void cEmActAltitudeLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAltitudeLanding::DTI)->memFree(p_addr);
}

inline void* cEmActBind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBind::DTI)->memAlloc(sz, align, ::cEmActBind::DTI.::MtDTI::getID());
}

inline void cEmActBind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBind::DTI)->memFree(p_addr);
}

inline void* cEmActBlow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBlow::DTI)->memAlloc(sz, align, ::cEmActBlow::DTI.::MtDTI::getID());
}

inline void cEmActBlow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBlow::DTI)->memFree(p_addr);
}

inline void* cEmActBlowLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBlowLanding::DTI)->memAlloc(sz, align, ::cEmActBlowLanding::DTI.::MtDTI::getID());
}

inline void cEmActBlowLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBlowLanding::DTI)->memFree(p_addr);
}

inline void* cEmActChanceDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActChanceDown::DTI)->memAlloc(sz, align, ::cEmActChanceDown::DTI.::MtDTI::getID());
}

inline void cEmActChanceDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActChanceDown::DTI)->memFree(p_addr);
}

inline void* cEmActCrush::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCrush::DTI)->memAlloc(sz, align, ::cEmActCrush::DTI.::MtDTI::getID());
}

inline void cEmActCrush::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCrush::DTI)->memFree(p_addr);
}

inline void* cEmActCrushLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCrushLanding::DTI)->memAlloc(sz, align, ::cEmActCrushLanding::DTI.::MtDTI::getID());
}

inline void cEmActCrushLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCrushLanding::DTI)->memFree(p_addr);
}

inline void* cEmActCrushLandingToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCrushLandingToDown::DTI)->memAlloc(sz, align, ::cEmActCrushLandingToDown::DTI.::MtDTI::getID());
}

inline void cEmActCrushLandingToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCrushLandingToDown::DTI)->memFree(p_addr);
}

inline void* cEmActCrushToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCrushToDown::DTI)->memAlloc(sz, align, ::cEmActCrushToDown::DTI.::MtDTI::getID());
}

inline void cEmActCrushToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCrushToDown::DTI)->memFree(p_addr);
}

inline void* cEmActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDead::DTI)->memAlloc(sz, align, ::cEmActDead::DTI.::MtDTI::getID());
}

inline void cEmActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDead::DTI)->memFree(p_addr);
}

inline void* cEmActDeadSelf::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDeadSelf::DTI)->memAlloc(sz, align, ::cEmActDeadSelf::DTI.::MtDTI::getID());
}

inline void cEmActDeadSelf::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDeadSelf::DTI)->memFree(p_addr);
}

inline void* cEmActDmgDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDmgDown::DTI)->memAlloc(sz, align, ::cEmActDmgDown::DTI.::MtDTI::getID());
}

inline void cEmActDmgDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDmgDown::DTI)->memFree(p_addr);
}

inline void* cEmActDmgToFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDmgToFall::DTI)->memAlloc(sz, align, ::cEmActDmgToFall::DTI.::MtDTI::getID());
}

inline void cEmActDmgToFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDmgToFall::DTI)->memFree(p_addr);
}

inline void* cEmActDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActDown::DTI)->memAlloc(sz, align, ::cEmActDown::DTI.::MtDTI::getID());
}

inline void cEmActDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActDown::DTI)->memFree(p_addr);
}

inline void* cEmActFallSwayed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFallSwayed::DTI)->memAlloc(sz, align, ::cEmActFallSwayed::DTI.::MtDTI::getID());
}

inline void cEmActFallSwayed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFallSwayed::DTI)->memFree(p_addr);
}

inline void* cEmActFallSwayedLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFallSwayedLanding::DTI)->memAlloc(sz, align, ::cEmActFallSwayedLanding::DTI.::MtDTI::getID());
}

inline void cEmActFallSwayedLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFallSwayedLanding::DTI)->memFree(p_addr);
}

inline void* cEmActFallToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFallToDown::DTI)->memAlloc(sz, align, ::cEmActFallToDown::DTI.::MtDTI::getID());
}

inline void cEmActFallToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFallToDown::DTI)->memFree(p_addr);
}

inline void* cEmActGetup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGetup::DTI)->memAlloc(sz, align, ::cEmActGetup::DTI.::MtDTI::getID());
}

inline void cEmActGetup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGetup::DTI)->memFree(p_addr);
}

inline void* cEmActGetupFromChanceDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGetupFromChanceDown::DTI)->memAlloc(sz, align, ::cEmActGetupFromChanceDown::DTI.::MtDTI::getID());
}

inline void cEmActGetupFromChanceDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGetupFromChanceDown::DTI)->memFree(p_addr);
}

inline void* cEmActGuardBreak::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGuardBreak::DTI)->memAlloc(sz, align, ::cEmActGuardBreak::DTI.::MtDTI::getID());
}

inline void cEmActGuardBreak::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGuardBreak::DTI)->memFree(p_addr);
}

inline void* cEmActGuardHit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGuardHit::DTI)->memAlloc(sz, align, ::cEmActGuardHit::DTI.::MtDTI::getID());
}

inline void cEmActGuardHit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGuardHit::DTI)->memFree(p_addr);
}

inline void* cEmActJumpSwayed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActJumpSwayed::DTI)->memAlloc(sz, align, ::cEmActJumpSwayed::DTI.::MtDTI::getID());
}

inline void cEmActJumpSwayed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActJumpSwayed::DTI)->memFree(p_addr);
}

inline void* cEmActJumpSwayedGetup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActJumpSwayedGetup::DTI)->memAlloc(sz, align, ::cEmActJumpSwayedGetup::DTI.::MtDTI::getID());
}

inline void cEmActJumpSwayedGetup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActJumpSwayedGetup::DTI)->memFree(p_addr);
}

inline void* cEmActJumpSwayedLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActJumpSwayedLanding::DTI)->memAlloc(sz, align, ::cEmActJumpSwayedLanding::DTI.::MtDTI::getID());
}

inline void cEmActJumpSwayedLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActJumpSwayedLanding::DTI)->memFree(p_addr);
}

inline void* cEmActMoveFreezeDie::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActMoveFreezeDie::DTI)->memAlloc(sz, align, ::cEmActMoveFreezeDie::DTI.::MtDTI::getID());
}

inline void cEmActMoveFreezeDie::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActMoveFreezeDie::DTI)->memFree(p_addr);
}

inline void* cEmActQuake::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActQuake::DTI)->memAlloc(sz, align, ::cEmActQuake::DTI.::MtDTI::getID());
}

inline void cEmActQuake::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActQuake::DTI)->memFree(p_addr);
}

inline void* cEmActRigid::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRigid::DTI)->memAlloc(sz, align, ::cEmActRigid::DTI.::MtDTI::getID());
}

inline void cEmActRigid::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRigid::DTI)->memFree(p_addr);
}

inline void* cEmActRigidAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRigidAir::DTI)->memAlloc(sz, align, ::cEmActRigidAir::DTI.::MtDTI::getID());
}

inline void cEmActRigidAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRigidAir::DTI)->memFree(p_addr);
}

inline void* cEmActRigidEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRigidEnd::DTI)->memAlloc(sz, align, ::cEmActRigidEnd::DTI.::MtDTI::getID());
}

inline void cEmActRigidEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRigidEnd::DTI)->memFree(p_addr);
}

inline void* cEmActRigidFly::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRigidFly::DTI)->memAlloc(sz, align, ::cEmActRigidFly::DTI.::MtDTI::getID());
}

inline void cEmActRigidFly::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRigidFly::DTI)->memFree(p_addr);
}

inline void* cEmActRigidLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRigidLanding::DTI)->memAlloc(sz, align, ::cEmActRigidLanding::DTI.::MtDTI::getID());
}

inline void cEmActRigidLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRigidLanding::DTI)->memFree(p_addr);
}

inline void* cEmActShrink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActShrink::DTI)->memAlloc(sz, align, ::cEmActShrink::DTI.::MtDTI::getID());
}

inline void cEmActShrink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActShrink::DTI)->memFree(p_addr);
}

inline void* cEmActSleepLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActSleepLoop::DTI)->memAlloc(sz, align, ::cEmActSleepLoop::DTI.::MtDTI::getID());
}

inline void cEmActSleepLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActSleepLoop::DTI)->memFree(p_addr);
}

inline void* cEmActSleepStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActSleepStart::DTI)->memAlloc(sz, align, ::cEmActSleepStart::DTI.::MtDTI::getID());
}

inline void cEmActSleepStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActSleepStart::DTI)->memFree(p_addr);
}

inline void* cEmActSpBlow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActSpBlow::DTI)->memAlloc(sz, align, ::cEmActSpBlow::DTI.::MtDTI::getID());
}

inline void cEmActSpBlow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActSpBlow::DTI)->memFree(p_addr);
}

inline void* cEmActStun::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActStun::DTI)->memAlloc(sz, align, ::cEmActStun::DTI.::MtDTI::getID());
}

inline void cEmActStun::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActStun::DTI)->memFree(p_addr);
}

inline void* cEmActStunEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActStunEnd::DTI)->memAlloc(sz, align, ::cEmActStunEnd::DTI.::MtDTI::getID());
}

inline void cEmActStunEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActStunEnd::DTI)->memFree(p_addr);
}

inline void cEmActSwayed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActSwayed::DTI)->memFree(p_addr);
}

inline void* cEmActSwayedEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActSwayedEnd::DTI)->memAlloc(sz, align, ::cEmActSwayedEnd::DTI.::MtDTI::getID());
}

inline void cEmActSwayedEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActSwayedEnd::DTI)->memFree(p_addr);
}

inline void* cEmActToDown::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActToDown::DTI)->memAlloc(sz, align, ::cEmActToDown::DTI.::MtDTI::getID());
}

inline void cEmActToDown::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActToDown::DTI)->memFree(p_addr);
}

inline void* cEmActWind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActWind::DTI)->memAlloc(sz, align, ::cEmActWind::DTI.::MtDTI::getID());
}

inline void cEmActWind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActWind::DTI)->memFree(p_addr);
}
