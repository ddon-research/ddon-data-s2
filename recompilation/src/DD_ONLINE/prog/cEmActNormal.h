#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cEnemyAction.h"
#include "cParabolicMoveCtrl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cParabolicMoveCtrl;

// Declarations
class cEmActAngryStart;
class cEmActAppear;
class cEmActAppearEnd;
class cEmActAroundMove;
class cEmActAroundMoveStop;
class cEmActBackMove;
class cEmActBackTurn;
class cEmActBaphoFoundationStart;
class cEmActErosionRegenerateAll;
class cEmActErosionRegenerateInit;
class cEmActErosionRegeneratePriority;
class cEmActErosionRegenerateSetAll;
class cEmActErosionRegenerateSetInit;
class cEmActErosionRegenerateSetPriority;
class cEmActGuardEnd;
class cEmActGuardStart;
class cEmActGuardWait;
class cEmActNmlFall;
class cEmActNmlJump;
class cEmActNmlLanding;
class cEmActNmlMove;
class cEmActNmlMoveStop;
class cEmActNmlOmWait;
class cEmActNmlSummonAppear;
class cEmActNmlSummonWait;
class cEmActNmlTraceMove;
class cEmActNmlTurn;
class cEmActNmlWait;
class cEmActPointJump;
class cEmActRegenerateSet;
class cEmActRegenerateStart;
class cEmActReturnTerritoryWarp;
class cEmActStepMove;
class cEmActWarpEnd;
class cEmActWarpStart;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActAngryStart : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAppear : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActAppear();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    u32 mPhase;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cEmActAppearEnd : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAroundMove : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActAroundMoveStop : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActBackMove : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActBackTurn : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActBaphoFoundationStart : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActErosionRegenerateAll : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActErosionRegenerateInit : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActErosionRegeneratePriority : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActErosionRegenerateSetAll : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActErosionRegenerateSetInit : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActErosionRegenerateSetPriority : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActGuardEnd : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActGuardStart : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActGuardWait : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlFall : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlJump : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlLanding : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlMove : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlMoveStop : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlTraceMove : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
protected:
    MtVector3 mGoalPos;  // offset: 0x50
    f32 mRotateSpeed;  // offset: 0x60
    f32 mEndLength;  // offset: 0x64
    f32 mIntervalTime;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cEmActNmlTurn : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActNmlTurn();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
private:
    u32 mTurnType;  // offset: 0x50
    MtVector3 mBasePos;  // offset: 0x60
    MtVector3 mTargetPos;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cEmActNmlWait : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActPointJump : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActPointJump();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
private:
    void setJumpParam();
    void updateJumpParam();
private:
    MtVector3 mStartPos;  // offset: 0x50
    MtVector3 mGoalPos;  // offset: 0x60
    MtVector3 mSpeedXZ;  // offset: 0x70
    cParabolicMoveCtrl mParabolicMoveCtrl;  // offset: 0x80
public:
    static MyDTI DTI;
};

class cEmActRegenerateSet : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActRegenerateStart : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActReturnTerritoryWarp : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActStepMove : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActWarpEnd : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActWarpStart : public cEmActNormalBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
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

class cEmActNmlOmWait : public cEmActNmlWait
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActNmlSummonAppear : public cEmActNmlWait
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActNmlSummonWait : public cEmActNmlWait
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

inline void* cEmActAngryStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAppear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActAppear::cEmActAppear() {
    this->mPhase = 0;
}

inline void* cEmActAppearEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAroundMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActAroundMoveStop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBackMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBackTurn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActBaphoFoundationStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActErosionRegenerateAll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActErosionRegenerateInit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActErosionRegeneratePriority::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActErosionRegenerateSetAll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActErosionRegenerateSetInit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActErosionRegenerateSetPriority::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGuardEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGuardStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActGuardWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlMoveStop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlOmWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlSummonAppear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlSummonWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlTraceMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActNmlTurn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActNmlTurn::cEmActNmlTurn() {
    this->mTurnType = 0;
}

inline void* cEmActNmlWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActPointJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActPointJump::cEmActPointJump() {
}

inline void* cEmActRegenerateSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActRegenerateStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActReturnTerritoryWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActStepMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActWarpEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActWarpStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uEnemy.h"

inline void cEmActPointJump::setJumpParam() {
    mParabolicMoveCtrl.initParabolicParam(mpEnemy->getWorldPos(), mpEnemy->getTargetPos(), 200.0f, 5.0f);
}

inline void cEmActPointJump::updateJumpParam() {
    MtVector3 newPos;
    mParabolicMoveCtrl.updateParabolic(newPos, mpEnemy->getWorldPos(), mpEnemy->getDeltaTime());
    mpEnemy->setPos(newPos);
}

inline void* cEmActAngryStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAngryStart::DTI)->memAlloc(sz, align, ::cEmActAngryStart::DTI.::MtDTI::getID());
}

inline void cEmActAngryStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAngryStart::DTI)->memFree(p_addr);
}

inline void* cEmActAppear::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAppear::DTI)->memAlloc(sz, align, ::cEmActAppear::DTI.::MtDTI::getID());
}

inline void cEmActAppear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAppear::DTI)->memFree(p_addr);
}

inline void* cEmActAppearEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAppearEnd::DTI)->memAlloc(sz, align, ::cEmActAppearEnd::DTI.::MtDTI::getID());
}

inline void cEmActAppearEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAppearEnd::DTI)->memFree(p_addr);
}

inline void* cEmActAroundMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAroundMove::DTI)->memAlloc(sz, align, ::cEmActAroundMove::DTI.::MtDTI::getID());
}

inline void cEmActAroundMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAroundMove::DTI)->memFree(p_addr);
}

inline void* cEmActAroundMoveStop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActAroundMoveStop::DTI)->memAlloc(sz, align, ::cEmActAroundMoveStop::DTI.::MtDTI::getID());
}

inline void cEmActAroundMoveStop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActAroundMoveStop::DTI)->memFree(p_addr);
}

inline void* cEmActBackMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBackMove::DTI)->memAlloc(sz, align, ::cEmActBackMove::DTI.::MtDTI::getID());
}

inline void cEmActBackMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBackMove::DTI)->memFree(p_addr);
}

inline void* cEmActBackTurn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBackTurn::DTI)->memAlloc(sz, align, ::cEmActBackTurn::DTI.::MtDTI::getID());
}

inline void cEmActBackTurn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBackTurn::DTI)->memFree(p_addr);
}

inline void* cEmActBaphoFoundationStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActBaphoFoundationStart::DTI)->memAlloc(sz, align, ::cEmActBaphoFoundationStart::DTI.::MtDTI::getID());
}

inline void cEmActBaphoFoundationStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActBaphoFoundationStart::DTI)->memFree(p_addr);
}

inline void* cEmActErosionRegenerateAll::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateAll::DTI)->memAlloc(sz, align, ::cEmActErosionRegenerateAll::DTI.::MtDTI::getID());
}

inline void cEmActErosionRegenerateAll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateAll::DTI)->memFree(p_addr);
}

inline void* cEmActErosionRegenerateInit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateInit::DTI)->memAlloc(sz, align, ::cEmActErosionRegenerateInit::DTI.::MtDTI::getID());
}

inline void cEmActErosionRegenerateInit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateInit::DTI)->memFree(p_addr);
}

inline void* cEmActErosionRegeneratePriority::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActErosionRegeneratePriority::DTI)->memAlloc(sz, align, ::cEmActErosionRegeneratePriority::DTI.::MtDTI::getID());
}

inline void cEmActErosionRegeneratePriority::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActErosionRegeneratePriority::DTI)->memFree(p_addr);
}

inline void* cEmActErosionRegenerateSetAll::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateSetAll::DTI)->memAlloc(sz, align, ::cEmActErosionRegenerateSetAll::DTI.::MtDTI::getID());
}

inline void cEmActErosionRegenerateSetAll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateSetAll::DTI)->memFree(p_addr);
}

inline void* cEmActErosionRegenerateSetInit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateSetInit::DTI)->memAlloc(sz, align, ::cEmActErosionRegenerateSetInit::DTI.::MtDTI::getID());
}

inline void cEmActErosionRegenerateSetInit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateSetInit::DTI)->memFree(p_addr);
}

inline void* cEmActErosionRegenerateSetPriority::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateSetPriority::DTI)->memAlloc(sz, align, ::cEmActErosionRegenerateSetPriority::DTI.::MtDTI::getID());
}

inline void cEmActErosionRegenerateSetPriority::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActErosionRegenerateSetPriority::DTI)->memFree(p_addr);
}

inline void* cEmActGuardEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGuardEnd::DTI)->memAlloc(sz, align, ::cEmActGuardEnd::DTI.::MtDTI::getID());
}

inline void cEmActGuardEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGuardEnd::DTI)->memFree(p_addr);
}

inline void* cEmActGuardStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGuardStart::DTI)->memAlloc(sz, align, ::cEmActGuardStart::DTI.::MtDTI::getID());
}

inline void cEmActGuardStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGuardStart::DTI)->memFree(p_addr);
}

inline void* cEmActGuardWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActGuardWait::DTI)->memAlloc(sz, align, ::cEmActGuardWait::DTI.::MtDTI::getID());
}

inline void cEmActGuardWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActGuardWait::DTI)->memFree(p_addr);
}

inline void* cEmActNmlFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlFall::DTI)->memAlloc(sz, align, ::cEmActNmlFall::DTI.::MtDTI::getID());
}

inline void cEmActNmlFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlFall::DTI)->memFree(p_addr);
}

inline void* cEmActNmlJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlJump::DTI)->memAlloc(sz, align, ::cEmActNmlJump::DTI.::MtDTI::getID());
}

inline void cEmActNmlJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlJump::DTI)->memFree(p_addr);
}

inline void* cEmActNmlLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlLanding::DTI)->memAlloc(sz, align, ::cEmActNmlLanding::DTI.::MtDTI::getID());
}

inline void cEmActNmlLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlLanding::DTI)->memFree(p_addr);
}

inline void* cEmActNmlMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlMove::DTI)->memAlloc(sz, align, ::cEmActNmlMove::DTI.::MtDTI::getID());
}

inline void cEmActNmlMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlMove::DTI)->memFree(p_addr);
}

inline void* cEmActNmlMoveStop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlMoveStop::DTI)->memAlloc(sz, align, ::cEmActNmlMoveStop::DTI.::MtDTI::getID());
}

inline void cEmActNmlMoveStop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlMoveStop::DTI)->memFree(p_addr);
}

inline void* cEmActNmlOmWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlOmWait::DTI)->memAlloc(sz, align, ::cEmActNmlOmWait::DTI.::MtDTI::getID());
}

inline void cEmActNmlOmWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlOmWait::DTI)->memFree(p_addr);
}

inline void* cEmActNmlSummonAppear::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlSummonAppear::DTI)->memAlloc(sz, align, ::cEmActNmlSummonAppear::DTI.::MtDTI::getID());
}

inline void cEmActNmlSummonAppear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlSummonAppear::DTI)->memFree(p_addr);
}

inline void* cEmActNmlSummonWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlSummonWait::DTI)->memAlloc(sz, align, ::cEmActNmlSummonWait::DTI.::MtDTI::getID());
}

inline void cEmActNmlSummonWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlSummonWait::DTI)->memFree(p_addr);
}

inline void* cEmActNmlTraceMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlTraceMove::DTI)->memAlloc(sz, align, ::cEmActNmlTraceMove::DTI.::MtDTI::getID());
}

inline void cEmActNmlTraceMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlTraceMove::DTI)->memFree(p_addr);
}

inline void* cEmActNmlTurn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlTurn::DTI)->memAlloc(sz, align, ::cEmActNmlTurn::DTI.::MtDTI::getID());
}

inline void cEmActNmlTurn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlTurn::DTI)->memFree(p_addr);
}

inline void* cEmActNmlWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActNmlWait::DTI)->memAlloc(sz, align, ::cEmActNmlWait::DTI.::MtDTI::getID());
}

inline void cEmActNmlWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActNmlWait::DTI)->memFree(p_addr);
}

inline void* cEmActPointJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActPointJump::DTI)->memAlloc(sz, align, ::cEmActPointJump::DTI.::MtDTI::getID());
}

inline void cEmActPointJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActPointJump::DTI)->memFree(p_addr);
}

inline void* cEmActRegenerateSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRegenerateSet::DTI)->memAlloc(sz, align, ::cEmActRegenerateSet::DTI.::MtDTI::getID());
}

inline void cEmActRegenerateSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRegenerateSet::DTI)->memFree(p_addr);
}

inline void* cEmActRegenerateStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActRegenerateStart::DTI)->memAlloc(sz, align, ::cEmActRegenerateStart::DTI.::MtDTI::getID());
}

inline void cEmActRegenerateStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActRegenerateStart::DTI)->memFree(p_addr);
}

inline void* cEmActReturnTerritoryWarp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActReturnTerritoryWarp::DTI)->memAlloc(sz, align, ::cEmActReturnTerritoryWarp::DTI.::MtDTI::getID());
}

inline void cEmActReturnTerritoryWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActReturnTerritoryWarp::DTI)->memFree(p_addr);
}

inline void* cEmActStepMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActStepMove::DTI)->memAlloc(sz, align, ::cEmActStepMove::DTI.::MtDTI::getID());
}

inline void cEmActStepMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActStepMove::DTI)->memFree(p_addr);
}

inline void* cEmActWarpEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActWarpEnd::DTI)->memAlloc(sz, align, ::cEmActWarpEnd::DTI.::MtDTI::getID());
}

inline void cEmActWarpEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActWarpEnd::DTI)->memFree(p_addr);
}

inline void* cEmActWarpStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActWarpStart::DTI)->memAlloc(sz, align, ::cEmActWarpStart::DTI.::MtDTI::getID());
}

inline void cEmActWarpStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActWarpStart::DTI)->memFree(p_addr);
}
