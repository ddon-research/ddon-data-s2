#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cEmActAttack.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cEmAct015850AtkDashEnd;
class cEmAct015850AtkDashFinish;
class cEmAct015850AtkDashMove;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cEmAct015850AtkDashEnd : public cEmActAtkDashEnd
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cEmAct015850AtkDashFinish : public cEmActAtkDashFinish
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cEmAct015850AtkDashMove : public cEmActAtkDashMove
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

inline void* cEmAct015850AtkDashEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015850AtkDashFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cEmAct015850AtkDashMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cEmAct015850AtkDashEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015850AtkDashEnd::DTI)->memAlloc(sz, align, ::cEmAct015850AtkDashEnd::DTI.::MtDTI::getID());
}

inline void cEmAct015850AtkDashEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015850AtkDashEnd::DTI)->memFree(p_addr);
}

inline void* cEmAct015850AtkDashFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015850AtkDashFinish::DTI)->memAlloc(sz, align, ::cEmAct015850AtkDashFinish::DTI.::MtDTI::getID());
}

inline void cEmAct015850AtkDashFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015850AtkDashFinish::DTI)->memFree(p_addr);
}

inline void* cEmAct015850AtkDashMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmAct015850AtkDashMove::DTI)->memAlloc(sz, align, ::cEmAct015850AtkDashMove::DTI.::MtDTI::getID());
}

inline void cEmAct015850AtkDashMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmAct015850AtkDashMove::DTI)->memFree(p_addr);
}
