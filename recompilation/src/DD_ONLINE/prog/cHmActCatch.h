#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cJumpParamCtrl;

// Declarations
class cHmActBringOMCancel;
class cHmActBringOMFall;
class cHmActBringOMJump;
class cHmActBringOMJumpLand;
class cHmActBringOMLoop;
class cHmActBringOMRelease;
class cHmActBringOMReleaseAir;
class cHmActBringOMSuccess;
class cHmActBringOMThrow;
class cHmActBringOMThrowAir;
class cHmActCatchAttack;
class cHmActCatchCancel;
class cHmActCatchFailed;
class cHmActCatchLoop;
class cHmActCatchRelease;
class cHmActCatchStart;
class cHmActCatchSuccess;
class cHmActCatchWait;
class cHmActCaughtBeardownCancel;
class cHmActCaughtBeardownEscape;
class cHmActCaughtBeardownFailed;
class cHmActCaughtBeardownLoop;
class cHmActCaughtBeardownStart;
class cHmActCaughtBeardownSuccess;
class cHmActCaughtBindCancel;
class cHmActCaughtBindEscape;
class cHmActCaughtBindFailed;
class cHmActCaughtBindLoop;
class cHmActCaughtBindStart;
class cHmActCaughtBindSuccess;
class cHmActCaughtCancel;
class cHmActCaughtEscape;
class cHmActCaughtFailed;
class cHmActCaughtLoop;
class cHmActCaughtStart;
class cHmActCaughtSuccess;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cHmActBringOMFall : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMFall();
    virtual ~cHmActBringOMFall() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHmActBringOMJump : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMJump();
    virtual ~cHmActBringOMJump() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    u32 mBeginMotNo;  // offset: 0x50
    u32 mLoopMotNo;  // offset: 0x54
public:
    static MyDTI DTI;
};

class cHmActBringOMJumpLand : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMJumpLand();
    virtual ~cHmActBringOMJumpLand() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActBringOMLoop : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMLoop();
    virtual ~cHmActBringOMLoop() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActBringOMReleaseAir : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMReleaseAir();
    virtual ~cHmActBringOMReleaseAir() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsConstClear;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHmActBringOMThrow : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMThrow();
    virtual ~cHmActBringOMThrow() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsConstClear;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHmActCatchAttack : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchAttack();
    virtual ~cHmActCatchAttack() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCatchCancel : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchCancel();
    virtual ~cHmActCatchCancel() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCatchFailed : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchFailed();
    virtual ~cHmActCatchFailed() {}
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHmActCatchLoop : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchLoop();
    virtual ~cHmActCatchLoop() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCatchRelease : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchRelease();
    virtual ~cHmActCatchRelease() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCatchStart : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchStart();
    virtual ~cHmActCatchStart() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHmActCatchSuccess : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchSuccess();
    virtual ~cHmActCatchSuccess() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCatchWait : public cHumanActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCatchWait();
    virtual ~cHmActCatchWait() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mSyncTimer;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cHmActCaughtCancel : public cHumanActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtCancel();
    virtual ~cHmActCaughtCancel() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCaughtEscape : public cHumanActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtEscape();
    virtual ~cHmActCaughtEscape() {}
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCaughtFailed : public cHumanActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtFailed();
    virtual ~cHmActCaughtFailed() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCaughtLoop : public cHumanActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtLoop();
    virtual ~cHmActCaughtLoop() {}
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCaughtStart : public cHumanActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtStart();
    virtual ~cHmActCaughtStart() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActCaughtSuccess : public cHumanActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtSuccess();
    virtual ~cHmActCaughtSuccess() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActBringOMCancel : public cHmActCatchCancel
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMCancel();
    virtual ~cHmActBringOMCancel() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsConstClear;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHmActBringOMRelease : public cHmActCatchRelease
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMRelease();
    virtual ~cHmActBringOMRelease() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    const MtVector3& getPutPos() const;
private:
    void cheakPutSpace();
private:
    bool mIsConstClear;  // offset: 0x41
    MtVector3 mPutPos;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cHmActBringOMSuccess : public cHmActCatchSuccess
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMSuccess();
    virtual ~cHmActBringOMSuccess() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cHmActBringOMThrowAir : public cHmActCatchCancel
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActBringOMThrowAir();
    virtual ~cHmActBringOMThrowAir() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsConstClear;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHmActCaughtBeardownCancel : public cHmActCaughtCancel
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBeardownCancel();
    virtual ~cHmActCaughtBeardownCancel() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBeardownEscape : public cHmActCaughtEscape
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBeardownEscape();
    virtual ~cHmActCaughtBeardownEscape() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBeardownFailed : public cHmActCaughtFailed
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBeardownFailed();
    virtual ~cHmActCaughtBeardownFailed() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBeardownLoop : public cHmActCaughtLoop
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBeardownLoop();
    virtual ~cHmActCaughtBeardownLoop() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mIsConscious;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cHmActCaughtBeardownStart : public cHmActCaughtStart
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBeardownStart();
    virtual ~cHmActCaughtBeardownStart() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBeardownSuccess : public cHmActCaughtSuccess
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBeardownSuccess();
    virtual ~cHmActCaughtBeardownSuccess() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBindCancel : public cHmActCaughtCancel
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBindCancel();
    virtual ~cHmActCaughtBindCancel() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBindEscape : public cHmActCaughtEscape
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBindEscape();
    virtual ~cHmActCaughtBindEscape() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBindFailed : public cHmActCaughtFailed
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBindFailed();
    virtual ~cHmActCaughtBindFailed() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBindLoop : public cHmActCaughtLoop
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBindLoop();
    virtual ~cHmActCaughtBindLoop() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBindStart : public cHmActCaughtStart
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBindStart();
    virtual ~cHmActCaughtBindStart() {}
public:
    static MyDTI DTI;
};

class cHmActCaughtBindSuccess : public cHmActCaughtSuccess
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmActCaughtBindSuccess();
    virtual ~cHmActCaughtBindSuccess() {}
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

inline void* cHmActBringOMCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMCancel::cHmActBringOMCancel() {
}

inline void* cHmActBringOMFall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMFall::cHmActBringOMFall() {
}

inline void* cHmActBringOMJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMJump::cHmActBringOMJump() {
}

inline void* cHmActBringOMJumpLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMJumpLand::cHmActBringOMJumpLand() {
}

inline void* cHmActBringOMLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMLoop::cHmActBringOMLoop() {
}

inline void* cHmActBringOMRelease::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMRelease::cHmActBringOMRelease() {
}

inline void* cHmActBringOMReleaseAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMReleaseAir::cHmActBringOMReleaseAir() {
}

inline void* cHmActBringOMSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMSuccess::cHmActBringOMSuccess() {
}

inline void* cHmActBringOMThrow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMThrow::cHmActBringOMThrow() {
}

inline void* cHmActBringOMThrowAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActBringOMThrowAir::cHmActBringOMThrowAir() {
}

inline void* cHmActCatchAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchAttack::cHmActCatchAttack() {
}

inline void* cHmActCatchCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchCancel::cHmActCatchCancel() {
}

inline void* cHmActCatchFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchFailed::cHmActCatchFailed() {
}

inline void* cHmActCatchLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchLoop::cHmActCatchLoop() {
}

inline void* cHmActCatchRelease::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchRelease::cHmActCatchRelease() {
}

inline void* cHmActCatchStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchStart::cHmActCatchStart() {
}

inline void* cHmActCatchSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchSuccess::cHmActCatchSuccess() {
}

inline void* cHmActCatchWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCatchWait::cHmActCatchWait() {
}

inline void* cHmActCaughtBeardownCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBeardownCancel::cHmActCaughtBeardownCancel() {
}

inline void* cHmActCaughtBeardownEscape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBeardownEscape::cHmActCaughtBeardownEscape() {
}

inline void* cHmActCaughtBeardownFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBeardownFailed::cHmActCaughtBeardownFailed() {
}

inline void* cHmActCaughtBeardownLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBeardownLoop::cHmActCaughtBeardownLoop() {
    this->mIsConscious = false;
}

inline void* cHmActCaughtBeardownStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBeardownStart::cHmActCaughtBeardownStart() {
}

inline void* cHmActCaughtBeardownSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBeardownSuccess::cHmActCaughtBeardownSuccess() {
}

inline void* cHmActCaughtBindCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBindCancel::cHmActCaughtBindCancel() {
}

inline void* cHmActCaughtBindEscape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBindEscape::cHmActCaughtBindEscape() {
}

inline void* cHmActCaughtBindFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBindFailed::cHmActCaughtBindFailed() {
}

inline void* cHmActCaughtBindLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBindLoop::cHmActCaughtBindLoop() {
}

inline void* cHmActCaughtBindStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBindStart::cHmActCaughtBindStart() {
}

inline void* cHmActCaughtBindSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtBindSuccess::cHmActCaughtBindSuccess() {
}

inline void* cHmActCaughtCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtCancel::cHmActCaughtCancel() {
}

inline void* cHmActCaughtEscape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtEscape::cHmActCaughtEscape() {
}

inline void* cHmActCaughtFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtFailed::cHmActCaughtFailed() {
}

inline void* cHmActCaughtLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtLoop::cHmActCaughtLoop() {
}

inline void* cHmActCaughtStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtStart::cHmActCaughtStart() {
}

inline void* cHmActCaughtSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmActCaughtSuccess::cHmActCaughtSuccess() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cHmActBringOMCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMCancel::DTI)->memAlloc(sz, align, ::cHmActBringOMCancel::DTI.::MtDTI::getID());
}

inline void cHmActBringOMCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMCancel::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMFall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMFall::DTI)->memAlloc(sz, align, ::cHmActBringOMFall::DTI.::MtDTI::getID());
}

inline void cHmActBringOMFall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMFall::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMJump::DTI)->memAlloc(sz, align, ::cHmActBringOMJump::DTI.::MtDTI::getID());
}

inline void cHmActBringOMJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMJump::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMJumpLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMJumpLand::DTI)->memAlloc(sz, align, ::cHmActBringOMJumpLand::DTI.::MtDTI::getID());
}

inline void cHmActBringOMJumpLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMJumpLand::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMLoop::DTI)->memAlloc(sz, align, ::cHmActBringOMLoop::DTI.::MtDTI::getID());
}

inline void cHmActBringOMLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMLoop::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMRelease::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMRelease::DTI)->memAlloc(sz, align, ::cHmActBringOMRelease::DTI.::MtDTI::getID());
}

inline void cHmActBringOMRelease::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMRelease::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMReleaseAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMReleaseAir::DTI)->memAlloc(sz, align, ::cHmActBringOMReleaseAir::DTI.::MtDTI::getID());
}

inline void cHmActBringOMReleaseAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMReleaseAir::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMSuccess::DTI)->memAlloc(sz, align, ::cHmActBringOMSuccess::DTI.::MtDTI::getID());
}

inline void cHmActBringOMSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMSuccess::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMThrow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMThrow::DTI)->memAlloc(sz, align, ::cHmActBringOMThrow::DTI.::MtDTI::getID());
}

inline void cHmActBringOMThrow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMThrow::DTI)->memFree(p_addr);
}

inline void* cHmActBringOMThrowAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActBringOMThrowAir::DTI)->memAlloc(sz, align, ::cHmActBringOMThrowAir::DTI.::MtDTI::getID());
}

inline void cHmActBringOMThrowAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActBringOMThrowAir::DTI)->memFree(p_addr);
}

inline void* cHmActCatchAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchAttack::DTI)->memAlloc(sz, align, ::cHmActCatchAttack::DTI.::MtDTI::getID());
}

inline void cHmActCatchAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchAttack::DTI)->memFree(p_addr);
}

inline void* cHmActCatchCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchCancel::DTI)->memAlloc(sz, align, ::cHmActCatchCancel::DTI.::MtDTI::getID());
}

inline void cHmActCatchCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchCancel::DTI)->memFree(p_addr);
}

inline void* cHmActCatchFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchFailed::DTI)->memAlloc(sz, align, ::cHmActCatchFailed::DTI.::MtDTI::getID());
}

inline void cHmActCatchFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchFailed::DTI)->memFree(p_addr);
}

inline void* cHmActCatchLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchLoop::DTI)->memAlloc(sz, align, ::cHmActCatchLoop::DTI.::MtDTI::getID());
}

inline void cHmActCatchLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchLoop::DTI)->memFree(p_addr);
}

inline void* cHmActCatchRelease::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchRelease::DTI)->memAlloc(sz, align, ::cHmActCatchRelease::DTI.::MtDTI::getID());
}

inline void cHmActCatchRelease::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchRelease::DTI)->memFree(p_addr);
}

inline void* cHmActCatchStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchStart::DTI)->memAlloc(sz, align, ::cHmActCatchStart::DTI.::MtDTI::getID());
}

inline void cHmActCatchStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchStart::DTI)->memFree(p_addr);
}

inline void* cHmActCatchSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchSuccess::DTI)->memAlloc(sz, align, ::cHmActCatchSuccess::DTI.::MtDTI::getID());
}

inline void cHmActCatchSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchSuccess::DTI)->memFree(p_addr);
}

inline void* cHmActCatchWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCatchWait::DTI)->memAlloc(sz, align, ::cHmActCatchWait::DTI.::MtDTI::getID());
}

inline void cHmActCatchWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCatchWait::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBeardownCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownCancel::DTI)->memAlloc(sz, align, ::cHmActCaughtBeardownCancel::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBeardownCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownCancel::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBeardownEscape::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownEscape::DTI)->memAlloc(sz, align, ::cHmActCaughtBeardownEscape::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBeardownEscape::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownEscape::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBeardownFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownFailed::DTI)->memAlloc(sz, align, ::cHmActCaughtBeardownFailed::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBeardownFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownFailed::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBeardownLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownLoop::DTI)->memAlloc(sz, align, ::cHmActCaughtBeardownLoop::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBeardownLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownLoop::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBeardownStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownStart::DTI)->memAlloc(sz, align, ::cHmActCaughtBeardownStart::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBeardownStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownStart::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBeardownSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownSuccess::DTI)->memAlloc(sz, align, ::cHmActCaughtBeardownSuccess::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBeardownSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBeardownSuccess::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBindCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindCancel::DTI)->memAlloc(sz, align, ::cHmActCaughtBindCancel::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBindCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindCancel::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBindEscape::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindEscape::DTI)->memAlloc(sz, align, ::cHmActCaughtBindEscape::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBindEscape::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindEscape::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBindFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindFailed::DTI)->memAlloc(sz, align, ::cHmActCaughtBindFailed::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBindFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindFailed::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBindLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindLoop::DTI)->memAlloc(sz, align, ::cHmActCaughtBindLoop::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBindLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindLoop::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBindStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindStart::DTI)->memAlloc(sz, align, ::cHmActCaughtBindStart::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBindStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindStart::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtBindSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindSuccess::DTI)->memAlloc(sz, align, ::cHmActCaughtBindSuccess::DTI.::MtDTI::getID());
}

inline void cHmActCaughtBindSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtBindSuccess::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtCancel::DTI)->memAlloc(sz, align, ::cHmActCaughtCancel::DTI.::MtDTI::getID());
}

inline void cHmActCaughtCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtCancel::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtEscape::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtEscape::DTI)->memAlloc(sz, align, ::cHmActCaughtEscape::DTI.::MtDTI::getID());
}

inline void cHmActCaughtEscape::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtEscape::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtFailed::DTI)->memAlloc(sz, align, ::cHmActCaughtFailed::DTI.::MtDTI::getID());
}

inline void cHmActCaughtFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtFailed::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtLoop::DTI)->memAlloc(sz, align, ::cHmActCaughtLoop::DTI.::MtDTI::getID());
}

inline void cHmActCaughtLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtLoop::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtStart::DTI)->memAlloc(sz, align, ::cHmActCaughtStart::DTI.::MtDTI::getID());
}

inline void cHmActCaughtStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtStart::DTI)->memFree(p_addr);
}

inline void* cHmActCaughtSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmActCaughtSuccess::DTI)->memAlloc(sz, align, ::cHmActCaughtSuccess::DTI.::MtDTI::getID());
}

inline void cHmActCaughtSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmActCaughtSuccess::DTI)->memFree(p_addr);
}
