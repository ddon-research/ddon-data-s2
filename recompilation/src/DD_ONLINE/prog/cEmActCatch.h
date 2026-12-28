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
class cEmActCatchAttack;
class cEmActCatchCancel;
class cEmActCatchFailed;
class cEmActCatchFailedStretch;
class cEmActCatchLoop;
class cEmActCatchRelease;
class cEmActCatchStart;
class cEmActCatchStartStretch;
class cEmActCatchSuccess;
class cEmActCatchSuccessStretch;
class cEmActCatchWait;
class cEmActCatchWaitStretch;
class cEmActCaughtBeardownCancel;
class cEmActCaughtBeardownEscape;
class cEmActCaughtBeardownFailed;
class cEmActCaughtBeardownLoop;
class cEmActCaughtBeardownStart;
class cEmActCaughtBeardownSuccess;
class cEmActCaughtBindCancel;
class cEmActCaughtBindEscape;
class cEmActCaughtBindFailed;
class cEmActCaughtBindLoop;
class cEmActCaughtBindStart;
class cEmActCaughtBindSuccess;
class cEmActCaughtCancel;
class cEmActCaughtEscape;
class cEmActCaughtFailed;
class cEmActCaughtLoop;
class cEmActCaughtStart;
class cEmActCaughtSuccess;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActCatchAttack : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchAttack();
    virtual ~cEmActCatchAttack() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchCancel : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchCancel();
    virtual ~cEmActCatchCancel() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchFailed : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchFailed();
    virtual ~cEmActCatchFailed() {}
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchFailedStretch : public cEmActCatchFailed
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchFailedStretch();
    virtual ~cEmActCatchFailedStretch() {}
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchLoop : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchLoop();
    virtual ~cEmActCatchLoop() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mLoopTimer;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cEmActCatchRelease : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchRelease();
    virtual ~cEmActCatchRelease() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchStart : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchStart();
    virtual ~cEmActCatchStart() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchStartStretch : public cEmActCatchStart
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchStartStretch();
    virtual ~cEmActCatchStartStretch() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void setCatchMotionBlend(bool is_init);
private:
    f32 mBlendRate;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cEmActCatchSuccess : public cEmActCatchBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchSuccess();
    virtual ~cEmActCatchSuccess() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchSuccessStretch : public cEmActCatchSuccess
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchSuccessStretch();
    virtual ~cEmActCatchSuccessStretch() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCatchWait : public cEmActCatchBase
{
    friend class cEmActCatchWaitStretch;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchWait();
    virtual ~cEmActCatchWait() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mSyncTimer;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cEmActCatchWaitStretch : public cEmActCatchWait
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCatchWaitStretch();
    virtual ~cEmActCatchWaitStretch() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mSyncTimer;  // offset: 0x54
public:
    static MyDTI DTI;
};

class cEmActCaughtCancel : public cEmActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtCancel();
    virtual ~cEmActCaughtCancel();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtEscape : public cEmActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtEscape();
    virtual ~cEmActCaughtEscape();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtFailed : public cEmActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtFailed();
    virtual ~cEmActCaughtFailed();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtLoop : public cEmActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtLoop();
    virtual ~cEmActCaughtLoop();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtStart : public cEmActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtStart();
    virtual ~cEmActCaughtStart();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtSuccess : public cEmActCaughtBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtSuccess();
    virtual ~cEmActCaughtSuccess();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cEmActCaughtBeardownCancel : public cEmActCaughtCancel
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBeardownCancel();
    virtual ~cEmActCaughtBeardownCancel() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBeardownEscape : public cEmActCaughtEscape
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBeardownEscape();
    virtual ~cEmActCaughtBeardownEscape() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBeardownFailed : public cEmActCaughtFailed
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBeardownFailed();
    virtual ~cEmActCaughtBeardownFailed() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBeardownLoop : public cEmActCaughtLoop
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBeardownLoop();
    virtual ~cEmActCaughtBeardownLoop() {}
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mIsConscious;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cEmActCaughtBeardownStart : public cEmActCaughtStart
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBeardownStart();
    virtual ~cEmActCaughtBeardownStart() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBeardownSuccess : public cEmActCaughtSuccess
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBeardownSuccess();
    virtual ~cEmActCaughtBeardownSuccess() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBindCancel : public cEmActCaughtCancel
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBindCancel();
    virtual ~cEmActCaughtBindCancel() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBindEscape : public cEmActCaughtEscape
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBindEscape();
    virtual ~cEmActCaughtBindEscape() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBindFailed : public cEmActCaughtFailed
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBindFailed();
    virtual ~cEmActCaughtBindFailed() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBindLoop : public cEmActCaughtLoop
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBindLoop();
    virtual ~cEmActCaughtBindLoop() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBindStart : public cEmActCaughtStart
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBindStart();
    virtual ~cEmActCaughtBindStart() {}
public:
    static MyDTI DTI;
};

class cEmActCaughtBindSuccess : public cEmActCaughtSuccess
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cEmActCaughtBindSuccess();
    virtual ~cEmActCaughtBindSuccess() {}
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

inline void* cEmActCatchAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchAttack::cEmActCatchAttack() {
}

inline void* cEmActCatchCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchCancel::cEmActCatchCancel() {
}

inline void* cEmActCatchFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchFailed::cEmActCatchFailed() {
}

inline void* cEmActCatchFailedStretch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchFailedStretch::cEmActCatchFailedStretch() {
}

inline void* cEmActCatchLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchLoop::cEmActCatchLoop() {
    this->mLoopTimer = 0.0f;
}

inline void* cEmActCatchRelease::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchRelease::cEmActCatchRelease() {
}

inline void* cEmActCatchStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchStart::cEmActCatchStart() {
}

inline void* cEmActCatchStartStretch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchStartStretch::cEmActCatchStartStretch() {
    this->mBlendRate = 1.0f;
}

inline void* cEmActCatchSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchSuccess::cEmActCatchSuccess() {
}

inline void* cEmActCatchSuccessStretch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchSuccessStretch::cEmActCatchSuccessStretch() {
}

inline void* cEmActCatchWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchWait::cEmActCatchWait() {
    this->mSyncTimer = 0.0f;
}

inline void* cEmActCatchWaitStretch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCatchWaitStretch::cEmActCatchWaitStretch() {
    this->mSyncTimer = 0.0f;
}

inline void* cEmActCaughtBeardownCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBeardownCancel::cEmActCaughtBeardownCancel() {
}

inline void* cEmActCaughtBeardownEscape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBeardownEscape::cEmActCaughtBeardownEscape() {
}

inline void* cEmActCaughtBeardownFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBeardownFailed::cEmActCaughtBeardownFailed() {
}

inline void* cEmActCaughtBeardownLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBeardownLoop::cEmActCaughtBeardownLoop() {
    this->mIsConscious = false;
}

inline void* cEmActCaughtBeardownStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBeardownStart::cEmActCaughtBeardownStart() {
}

inline void* cEmActCaughtBeardownSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBeardownSuccess::cEmActCaughtBeardownSuccess() {
}

inline void* cEmActCaughtBindCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBindCancel::cEmActCaughtBindCancel() {
}

inline void* cEmActCaughtBindEscape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBindEscape::cEmActCaughtBindEscape() {
}

inline void* cEmActCaughtBindFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBindFailed::cEmActCaughtBindFailed() {
}

inline void* cEmActCaughtBindLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBindLoop::cEmActCaughtBindLoop() {
}

inline void* cEmActCaughtBindStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBindStart::cEmActCaughtBindStart() {
}

inline void* cEmActCaughtBindSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtBindSuccess::cEmActCaughtBindSuccess() {
}

inline void* cEmActCaughtCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtCancel::cEmActCaughtCancel() {
}

inline void* cEmActCaughtEscape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtEscape::cEmActCaughtEscape() {
}

inline void* cEmActCaughtFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtFailed::cEmActCaughtFailed() {
}

inline void* cEmActCaughtLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtLoop::cEmActCaughtLoop() {
}

inline void* cEmActCaughtStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtStart::cEmActCaughtStart() {
}

inline void* cEmActCaughtSuccess::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmActCaughtSuccess::cEmActCaughtSuccess() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uDDOModel.h"
#include "uEnemy.h"

inline void cEmActCatchStartStretch::setCatchMotionBlend(bool is_init) {
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt != nullptr && pTgt->isEnable()) {
        f32 length = (pTgt->getWorldPos() - mpModel->getWorldPos()).length();
        f32 targetBlend = 0.0f;
        f32 delta_lenth = length - 900.0f;
        if (delta_lenth <= 0.0f) {
            targetBlend = 1.0f;
        } else {
            f32 rate = delta_lenth * (1.0f / 1100.0f);
            if (rate >= 1.0f) {
                targetBlend = 0.0f;
            } else {
                targetBlend = 1.0f - rate;
            }
        }
        if (is_init) {
            mBlendRate = targetBlend;
        } else if (mBlendRate <= targetBlend) {
            mBlendRate += 0.05f;
            if (mBlendRate > targetBlend) {
                mBlendRate = targetBlend;
            }
        } else {
            mBlendRate -= 0.05f;
            if (targetBlend > mBlendRate) {
                mBlendRate = targetBlend;
            }
        }
        mpModel->setMotionBlendRate(MOT_BLEND1, mBlendRate);
    }
    mpEnemy->mContextInterface.setActFreeWork(static_cast<u32>(mBlendRate * 100.0f));
}

inline cEmActCaughtCancel::~cEmActCaughtCancel() {
    // unproven
}

inline cEmActCaughtEscape::~cEmActCaughtEscape() {
    // unproven
}

inline cEmActCaughtFailed::~cEmActCaughtFailed() {
    // unproven
}

inline cEmActCaughtLoop::~cEmActCaughtLoop() {
    // unproven
}

inline cEmActCaughtStart::~cEmActCaughtStart() {
    // unproven
}

inline cEmActCaughtSuccess::~cEmActCaughtSuccess() {
    // unproven
}

inline void* cEmActCatchAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchAttack::DTI)->memAlloc(sz, align, ::cEmActCatchAttack::DTI.::MtDTI::getID());
}

inline void cEmActCatchAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchAttack::DTI)->memFree(p_addr);
}

inline void* cEmActCatchCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchCancel::DTI)->memAlloc(sz, align, ::cEmActCatchCancel::DTI.::MtDTI::getID());
}

inline void cEmActCatchCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchCancel::DTI)->memFree(p_addr);
}

inline void* cEmActCatchFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchFailed::DTI)->memAlloc(sz, align, ::cEmActCatchFailed::DTI.::MtDTI::getID());
}

inline void cEmActCatchFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchFailed::DTI)->memFree(p_addr);
}

inline void* cEmActCatchFailedStretch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchFailedStretch::DTI)->memAlloc(sz, align, ::cEmActCatchFailedStretch::DTI.::MtDTI::getID());
}

inline void cEmActCatchFailedStretch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchFailedStretch::DTI)->memFree(p_addr);
}

inline void* cEmActCatchLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchLoop::DTI)->memAlloc(sz, align, ::cEmActCatchLoop::DTI.::MtDTI::getID());
}

inline void cEmActCatchLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchLoop::DTI)->memFree(p_addr);
}

inline void* cEmActCatchRelease::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchRelease::DTI)->memAlloc(sz, align, ::cEmActCatchRelease::DTI.::MtDTI::getID());
}

inline void cEmActCatchRelease::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchRelease::DTI)->memFree(p_addr);
}

inline void* cEmActCatchStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchStart::DTI)->memAlloc(sz, align, ::cEmActCatchStart::DTI.::MtDTI::getID());
}

inline void cEmActCatchStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchStart::DTI)->memFree(p_addr);
}

inline void* cEmActCatchStartStretch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchStartStretch::DTI)->memAlloc(sz, align, ::cEmActCatchStartStretch::DTI.::MtDTI::getID());
}

inline void cEmActCatchStartStretch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchStartStretch::DTI)->memFree(p_addr);
}

inline void* cEmActCatchSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchSuccess::DTI)->memAlloc(sz, align, ::cEmActCatchSuccess::DTI.::MtDTI::getID());
}

inline void cEmActCatchSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchSuccess::DTI)->memFree(p_addr);
}

inline void* cEmActCatchSuccessStretch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchSuccessStretch::DTI)->memAlloc(sz, align, ::cEmActCatchSuccessStretch::DTI.::MtDTI::getID());
}

inline void cEmActCatchSuccessStretch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchSuccessStretch::DTI)->memFree(p_addr);
}

inline void* cEmActCatchWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchWait::DTI)->memAlloc(sz, align, ::cEmActCatchWait::DTI.::MtDTI::getID());
}

inline void cEmActCatchWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchWait::DTI)->memFree(p_addr);
}

inline void* cEmActCatchWaitStretch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCatchWaitStretch::DTI)->memAlloc(sz, align, ::cEmActCatchWaitStretch::DTI.::MtDTI::getID());
}

inline void cEmActCatchWaitStretch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCatchWaitStretch::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBeardownCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownCancel::DTI)->memAlloc(sz, align, ::cEmActCaughtBeardownCancel::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBeardownCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownCancel::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBeardownEscape::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownEscape::DTI)->memAlloc(sz, align, ::cEmActCaughtBeardownEscape::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBeardownEscape::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownEscape::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBeardownFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownFailed::DTI)->memAlloc(sz, align, ::cEmActCaughtBeardownFailed::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBeardownFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownFailed::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBeardownLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownLoop::DTI)->memAlloc(sz, align, ::cEmActCaughtBeardownLoop::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBeardownLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownLoop::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBeardownStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownStart::DTI)->memAlloc(sz, align, ::cEmActCaughtBeardownStart::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBeardownStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownStart::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBeardownSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownSuccess::DTI)->memAlloc(sz, align, ::cEmActCaughtBeardownSuccess::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBeardownSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBeardownSuccess::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBindCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindCancel::DTI)->memAlloc(sz, align, ::cEmActCaughtBindCancel::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBindCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindCancel::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBindEscape::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindEscape::DTI)->memAlloc(sz, align, ::cEmActCaughtBindEscape::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBindEscape::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindEscape::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBindFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindFailed::DTI)->memAlloc(sz, align, ::cEmActCaughtBindFailed::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBindFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindFailed::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBindLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindLoop::DTI)->memAlloc(sz, align, ::cEmActCaughtBindLoop::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBindLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindLoop::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBindStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindStart::DTI)->memAlloc(sz, align, ::cEmActCaughtBindStart::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBindStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindStart::DTI)->memFree(p_addr);
}

inline void* cEmActCaughtBindSuccess::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindSuccess::DTI)->memAlloc(sz, align, ::cEmActCaughtBindSuccess::DTI.::MtDTI::getID());
}

inline void cEmActCaughtBindSuccess::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActCaughtBindSuccess::DTI)->memFree(p_addr);
}
