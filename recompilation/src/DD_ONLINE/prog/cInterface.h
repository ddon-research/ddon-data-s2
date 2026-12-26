#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;

// Declarations
class cInterfaceBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cInterfaceBase : public MtObject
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
    cInterfaceBase();
    virtual ~cInterfaceBase() {}
public:
    MT_CTSTR mName;  // offset: 0x8
    static MyDTI DTI;
};

inline void* cInterfaceBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cInterfaceBase::cInterfaceBase() {
    this->mName = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cInterfaceBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cInterfaceBase::DTI)->memAlloc(sz, align, ::cInterfaceBase::DTI.::MtDTI::getID());
}

inline void cInterfaceBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cInterfaceBase::DTI)->memFree(p_addr);
}
