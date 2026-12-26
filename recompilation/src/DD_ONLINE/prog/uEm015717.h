#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cEnemyAction.h"
#include "uEm4LegL.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cEm015717ActAtkDashFinish;
class cEm015717ActAtkDashLoop;
class cEm015717ActAtkDashStart;
class uEm015717;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEm015717ActAtkDashFinish : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEm015717ActAtkDashLoop : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class cEm015717ActAtkDashStart : public cEmActAttackBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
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

class uEm015717 : public uEm4LegL
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    uEm015717();
    virtual ~uEm015717() {}
protected:
    virtual void setupActionList();  // vtable slot 199
public:
    static MyDTI DTI;
};

inline void* cEm015717ActAtkDashFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEm015717ActAtkDashLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEm015717ActAtkDashStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uEm015717::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm015717::uEm015717() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cEm015717ActAtkDashFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEm015717ActAtkDashFinish::DTI)->memAlloc(sz, align, ::cEm015717ActAtkDashFinish::DTI.::MtDTI::getID());
}

inline void cEm015717ActAtkDashFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEm015717ActAtkDashFinish::DTI)->memFree(p_addr);
}

inline void* cEm015717ActAtkDashLoop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEm015717ActAtkDashLoop::DTI)->memAlloc(sz, align, ::cEm015717ActAtkDashLoop::DTI.::MtDTI::getID());
}

inline void cEm015717ActAtkDashLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEm015717ActAtkDashLoop::DTI)->memFree(p_addr);
}

inline void* cEm015717ActAtkDashStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEm015717ActAtkDashStart::DTI)->memAlloc(sz, align, ::cEm015717ActAtkDashStart::DTI.::MtDTI::getID());
}

inline void cEm015717ActAtkDashStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEm015717ActAtkDashStart::DTI)->memFree(p_addr);
}

inline void* uEm015717::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm015717::DTI)->memAlloc(sz, align, ::uEm015717::DTI.::MtDTI::getID());
}

inline void uEm015717::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm015717::DTI)->memFree(p_addr);
}
