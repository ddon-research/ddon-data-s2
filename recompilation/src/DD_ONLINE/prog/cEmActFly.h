#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cEnemyAction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;

// Declarations
class cEmActFlyMove;
class cEmActFlyToHover;
class cEmActFlyTraceMove;
class cEmActHoverLoop;
class cEmActHoverMotion;
class cEmActHoverMotionStop;
class cEmActHoverMove;
class cEmActHoverToFly;
class cEmActHoverTraceMove;
class cEmActHoverTurn;
class cEmActLanding;
class cEmActLandingApproach;
class cEmActTakeoff;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmActFlyMove : public cEmActFlyBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMoveSpeed;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cEmActFlyToHover : public cEmActFlyBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActFlyTraceMove : public cEmActFlyMove
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActHoverLoop : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActHoverMotion : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActHoverMotionStop : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActHoverMove : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMoveSpeed;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cEmActHoverToFly : public cEmActFlyBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActHoverTraceMove : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    f32 mMoveSpeed;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cEmActHoverTurn : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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
    u32 mTurnType;  // offset: 0x50
    f32 mTurnSpeed;  // offset: 0x54
    bool mIsTurnStart;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cEmActLanding : public cEmActFlyBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActLandingApproach : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEmActTakeoff : public cEmActHoverBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

inline void* cEmActFlyMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActFlyToHover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActFlyTraceMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverMotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverMotionStop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverToFly::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverTraceMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActHoverTurn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActLanding::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActLandingApproach::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmActTakeoff::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cEmActFlyMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFlyMove::DTI)->memAlloc(sz, align, ::cEmActFlyMove::DTI.::MtDTI::getID());
}

inline void cEmActFlyMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFlyMove::DTI)->memFree(p_addr);
}

inline void* cEmActFlyToHover::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFlyToHover::DTI)->memAlloc(sz, align, ::cEmActFlyToHover::DTI.::MtDTI::getID());
}

inline void cEmActFlyToHover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFlyToHover::DTI)->memFree(p_addr);
}

inline void* cEmActFlyTraceMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActFlyTraceMove::DTI)->memAlloc(sz, align, ::cEmActFlyTraceMove::DTI.::MtDTI::getID());
}

inline void cEmActFlyTraceMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActFlyTraceMove::DTI)->memFree(p_addr);
}

inline void* cEmActHoverLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverLoop::DTI)->memAlloc(sz, align, ::cEmActHoverLoop::DTI.::MtDTI::getID());
}

inline void cEmActHoverLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverLoop::DTI)->memFree(p_addr);
}

inline void* cEmActHoverMotion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverMotion::DTI)->memAlloc(sz, align, ::cEmActHoverMotion::DTI.::MtDTI::getID());
}

inline void cEmActHoverMotion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverMotion::DTI)->memFree(p_addr);
}

inline void* cEmActHoverMotionStop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverMotionStop::DTI)->memAlloc(sz, align, ::cEmActHoverMotionStop::DTI.::MtDTI::getID());
}

inline void cEmActHoverMotionStop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverMotionStop::DTI)->memFree(p_addr);
}

inline void* cEmActHoverMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverMove::DTI)->memAlloc(sz, align, ::cEmActHoverMove::DTI.::MtDTI::getID());
}

inline void cEmActHoverMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverMove::DTI)->memFree(p_addr);
}

inline void* cEmActHoverToFly::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverToFly::DTI)->memAlloc(sz, align, ::cEmActHoverToFly::DTI.::MtDTI::getID());
}

inline void cEmActHoverToFly::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverToFly::DTI)->memFree(p_addr);
}

inline void* cEmActHoverTraceMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverTraceMove::DTI)->memAlloc(sz, align, ::cEmActHoverTraceMove::DTI.::MtDTI::getID());
}

inline void cEmActHoverTraceMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverTraceMove::DTI)->memFree(p_addr);
}

inline void* cEmActHoverTurn::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActHoverTurn::DTI)->memAlloc(sz, align, ::cEmActHoverTurn::DTI.::MtDTI::getID());
}

inline void cEmActHoverTurn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActHoverTurn::DTI)->memFree(p_addr);
}

inline void* cEmActLanding::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActLanding::DTI)->memAlloc(sz, align, ::cEmActLanding::DTI.::MtDTI::getID());
}

inline void cEmActLanding::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActLanding::DTI)->memFree(p_addr);
}

inline void* cEmActLandingApproach::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActLandingApproach::DTI)->memAlloc(sz, align, ::cEmActLandingApproach::DTI.::MtDTI::getID());
}

inline void cEmActLandingApproach::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActLandingApproach::DTI)->memFree(p_addr);
}

inline void* cEmActTakeoff::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmActTakeoff::DTI)->memAlloc(sz, align, ::cEmActTakeoff::DTI.::MtDTI::getID());
}

inline void cEmActTakeoff::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmActTakeoff::DTI)->memFree(p_addr);
}
