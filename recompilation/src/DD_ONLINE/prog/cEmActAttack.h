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
class cEmActAirAtkBreath;
class cEmActAirAtkExtra;
class cEmActAirAtkJumpEnd;
class cEmActAirAtkJumpStart;
class cEmActAirAtkMiddle;
class cEmActAirAtkMiddleStart;
class cEmActAirAtkNear;
class cEmActAirAtkReset;
class cEmActAirAtkShakeoff;
class cEmActAirAtkShell;
class cEmActAirAtkSpellSet;
class cEmActAirAtkSpellShoot;
class cEmActAirAtkSpellStart;
class cEmActAirAtkSummonSet;
class cEmActAtkBehind;
class cEmActAtkBreath;
class cEmActAtkBreathWait;
class cEmActAtkChargeEnd;
class cEmActAtkChargeLoop;
class cEmActAtkChargeStart;
class cEmActAtkDashEnd;
class cEmActAtkDashFinish;
class cEmActAtkDashMove;
class cEmActAtkHerald;
class cEmActAtkJump;
class cEmActAtkJumpLanding;
class cEmActAtkMiddle;
class cEmActAtkNear;
class cEmActAtkReset;
class cEmActAtkShakeoff;
class cEmActAtkShell;
class cEmActAtkSpellSet;
class cEmActAtkSpellShoot;
class cEmActAtkSpellStart;
class cEmActAtkSummonSet;
class cEmActAtkTurn;
class cEmActGuardCounter;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActAirAtkBreath : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkExtra : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkJumpEnd : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkJumpStart : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkMiddle : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkMiddleStart : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkNear : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkReset : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkShakeoff : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkShell : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkSpellSet : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkSpellShoot : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkSpellStart : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAirAtkSummonSet : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkBehind : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkBreath : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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
    void requestShell();
public:
    static MyDTI DTI;
};

class cEmActAtkBreathWait : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkChargeEnd : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkChargeLoop : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkChargeStart : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkDashEnd : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkDashFinish : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkDashMove : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkHerald : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkJump : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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
    void setSpeedParam();
public:
    static MyDTI DTI;
};

class cEmActAtkJumpLanding : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkMiddle : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkNear : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkReset : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkShakeoff : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkShell : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkSpellSet : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkSpellShoot : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkSpellStart : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAtkSummonSet : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActAtkTurn : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActGuardCounter : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

inline void* cEmActAirAtkBreath::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkExtra::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkJumpEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkJumpStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkMiddle::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkMiddleStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkNear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkReset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkShakeoff::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkShell::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkSpellSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkSpellShoot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkSpellStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAirAtkSummonSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkBehind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkBreath::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkBreathWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkChargeEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkChargeLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkChargeStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkDashEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkDashFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkDashMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkHerald::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkJumpLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkMiddle::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkNear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkReset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkShakeoff::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkShell::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkSpellSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkSpellShoot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkSpellStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkSummonSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAtkTurn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGuardCounter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cEmActAirAtkBreath::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkBreath::DTI)->memAlloc(sz, align, ::cEmActAirAtkBreath::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkBreath::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkBreath::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkExtra::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkExtra::DTI)->memAlloc(sz, align, ::cEmActAirAtkExtra::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkExtra::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkExtra::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkJumpEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkJumpEnd::DTI)->memAlloc(sz, align, ::cEmActAirAtkJumpEnd::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkJumpEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkJumpEnd::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkJumpStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkJumpStart::DTI)->memAlloc(sz, align, ::cEmActAirAtkJumpStart::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkJumpStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkJumpStart::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkMiddle::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkMiddle::DTI)->memAlloc(sz, align, ::cEmActAirAtkMiddle::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkMiddle::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkMiddle::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkMiddleStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkMiddleStart::DTI)->memAlloc(sz, align, ::cEmActAirAtkMiddleStart::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkMiddleStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkMiddleStart::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkNear::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkNear::DTI)->memAlloc(sz, align, ::cEmActAirAtkNear::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkNear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkNear::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkReset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkReset::DTI)->memAlloc(sz, align, ::cEmActAirAtkReset::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkReset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkReset::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkShakeoff::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkShakeoff::DTI)->memAlloc(sz, align, ::cEmActAirAtkShakeoff::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkShakeoff::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkShakeoff::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkShell::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkShell::DTI)->memAlloc(sz, align, ::cEmActAirAtkShell::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkShell::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkShell::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkSpellSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSpellSet::DTI)->memAlloc(sz, align, ::cEmActAirAtkSpellSet::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkSpellSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSpellSet::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkSpellShoot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSpellShoot::DTI)->memAlloc(sz, align, ::cEmActAirAtkSpellShoot::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkSpellShoot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSpellShoot::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkSpellStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSpellStart::DTI)->memAlloc(sz, align, ::cEmActAirAtkSpellStart::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkSpellStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSpellStart::DTI)->memFree(p_addr);
}

inline void* cEmActAirAtkSummonSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSummonSet::DTI)->memAlloc(sz, align, ::cEmActAirAtkSummonSet::DTI.::MtDTI::getID());
}

inline void cEmActAirAtkSummonSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAirAtkSummonSet::DTI)->memFree(p_addr);
}

inline void* cEmActAtkBehind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkBehind::DTI)->memAlloc(sz, align, ::cEmActAtkBehind::DTI.::MtDTI::getID());
}

inline void cEmActAtkBehind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkBehind::DTI)->memFree(p_addr);
}

inline void* cEmActAtkBreath::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkBreath::DTI)->memAlloc(sz, align, ::cEmActAtkBreath::DTI.::MtDTI::getID());
}

inline void cEmActAtkBreath::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkBreath::DTI)->memFree(p_addr);
}

inline void* cEmActAtkBreathWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkBreathWait::DTI)->memAlloc(sz, align, ::cEmActAtkBreathWait::DTI.::MtDTI::getID());
}

inline void cEmActAtkBreathWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkBreathWait::DTI)->memFree(p_addr);
}

inline void* cEmActAtkChargeEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkChargeEnd::DTI)->memAlloc(sz, align, ::cEmActAtkChargeEnd::DTI.::MtDTI::getID());
}

inline void cEmActAtkChargeEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkChargeEnd::DTI)->memFree(p_addr);
}

inline void* cEmActAtkChargeLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkChargeLoop::DTI)->memAlloc(sz, align, ::cEmActAtkChargeLoop::DTI.::MtDTI::getID());
}

inline void cEmActAtkChargeLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkChargeLoop::DTI)->memFree(p_addr);
}

inline void* cEmActAtkChargeStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkChargeStart::DTI)->memAlloc(sz, align, ::cEmActAtkChargeStart::DTI.::MtDTI::getID());
}

inline void cEmActAtkChargeStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkChargeStart::DTI)->memFree(p_addr);
}

inline void* cEmActAtkDashEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkDashEnd::DTI)->memAlloc(sz, align, ::cEmActAtkDashEnd::DTI.::MtDTI::getID());
}

inline void cEmActAtkDashEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkDashEnd::DTI)->memFree(p_addr);
}

inline void* cEmActAtkDashFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkDashFinish::DTI)->memAlloc(sz, align, ::cEmActAtkDashFinish::DTI.::MtDTI::getID());
}

inline void cEmActAtkDashFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkDashFinish::DTI)->memFree(p_addr);
}

inline void* cEmActAtkDashMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkDashMove::DTI)->memAlloc(sz, align, ::cEmActAtkDashMove::DTI.::MtDTI::getID());
}

inline void cEmActAtkDashMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkDashMove::DTI)->memFree(p_addr);
}

inline void* cEmActAtkHerald::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkHerald::DTI)->memAlloc(sz, align, ::cEmActAtkHerald::DTI.::MtDTI::getID());
}

inline void cEmActAtkHerald::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkHerald::DTI)->memFree(p_addr);
}

inline void* cEmActAtkJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkJump::DTI)->memAlloc(sz, align, ::cEmActAtkJump::DTI.::MtDTI::getID());
}

inline void cEmActAtkJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkJump::DTI)->memFree(p_addr);
}

inline void* cEmActAtkJumpLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkJumpLanding::DTI)->memAlloc(sz, align, ::cEmActAtkJumpLanding::DTI.::MtDTI::getID());
}

inline void cEmActAtkJumpLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkJumpLanding::DTI)->memFree(p_addr);
}

inline void* cEmActAtkMiddle::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkMiddle::DTI)->memAlloc(sz, align, ::cEmActAtkMiddle::DTI.::MtDTI::getID());
}

inline void cEmActAtkMiddle::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkMiddle::DTI)->memFree(p_addr);
}

inline void* cEmActAtkNear::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkNear::DTI)->memAlloc(sz, align, ::cEmActAtkNear::DTI.::MtDTI::getID());
}

inline void cEmActAtkNear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkNear::DTI)->memFree(p_addr);
}

inline void* cEmActAtkReset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkReset::DTI)->memAlloc(sz, align, ::cEmActAtkReset::DTI.::MtDTI::getID());
}

inline void cEmActAtkReset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkReset::DTI)->memFree(p_addr);
}

inline void* cEmActAtkShakeoff::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkShakeoff::DTI)->memAlloc(sz, align, ::cEmActAtkShakeoff::DTI.::MtDTI::getID());
}

inline void cEmActAtkShakeoff::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkShakeoff::DTI)->memFree(p_addr);
}

inline void* cEmActAtkShell::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkShell::DTI)->memAlloc(sz, align, ::cEmActAtkShell::DTI.::MtDTI::getID());
}

inline void cEmActAtkShell::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkShell::DTI)->memFree(p_addr);
}

inline void* cEmActAtkSpellSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkSpellSet::DTI)->memAlloc(sz, align, ::cEmActAtkSpellSet::DTI.::MtDTI::getID());
}

inline void cEmActAtkSpellSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkSpellSet::DTI)->memFree(p_addr);
}

inline void* cEmActAtkSpellShoot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkSpellShoot::DTI)->memAlloc(sz, align, ::cEmActAtkSpellShoot::DTI.::MtDTI::getID());
}

inline void cEmActAtkSpellShoot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkSpellShoot::DTI)->memFree(p_addr);
}

inline void* cEmActAtkSpellStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkSpellStart::DTI)->memAlloc(sz, align, ::cEmActAtkSpellStart::DTI.::MtDTI::getID());
}

inline void cEmActAtkSpellStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkSpellStart::DTI)->memFree(p_addr);
}

inline void* cEmActAtkSummonSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkSummonSet::DTI)->memAlloc(sz, align, ::cEmActAtkSummonSet::DTI.::MtDTI::getID());
}

inline void cEmActAtkSummonSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkSummonSet::DTI)->memFree(p_addr);
}

inline void* cEmActAtkTurn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAtkTurn::DTI)->memAlloc(sz, align, ::cEmActAtkTurn::DTI.::MtDTI::getID());
}

inline void cEmActAtkTurn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAtkTurn::DTI)->memFree(p_addr);
}

inline void* cEmActGuardCounter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGuardCounter::DTI)->memAlloc(sz, align, ::cEmActGuardCounter::DTI.::MtDTI::getID());
}

inline void cEmActGuardCounter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGuardCounter::DTI)->memFree(p_addr);
}
