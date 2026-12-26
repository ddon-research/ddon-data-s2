#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cState.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cStateEm015720Base;
class cStateEm015720SBC;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEm015720Base : public cState
{
public:
    enum
    {
        STATE_EM015720_DEFAULT = 0,
        STATE_EM015720_SBC_ACTIVE = 1,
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
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEm015720SBC : public cStateEm015720Base
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

inline void* cStateEm015720Base::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cStateEm015720SBC::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEm015720Base::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEm015720Base::DTI)->memAlloc(sz, align, ::cStateEm015720Base::DTI.::MtDTI::getID());
}

inline void cStateEm015720Base::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEm015720Base::DTI)->memFree(p_addr);
}

inline void* cStateEm015720SBC::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEm015720SBC::DTI)->memAlloc(sz, align, ::cStateEm015720SBC::DTI.::MtDTI::getID());
}

inline void cStateEm015720SBC::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEm015720SBC::DTI)->memFree(p_addr);
}
