#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uEm2LegL.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class uEm015850;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uEm015850 : public uEm2LegL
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
    uEm015850();
    virtual ~uEm015850() {}
protected:
    virtual void setupBeforeContext(bool initSet);  // vtable slot 46
    virtual void setupActionList();  // vtable slot 199
public:
    static MyDTI DTI;
};

inline void* uEm015850::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm015850::uEm015850() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uEm015850::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm015850::DTI)->memAlloc(sz, align, ::uEm015850::DTI.::MtDTI::getID());
}

inline void uEm015850::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm015850::DTI)->memFree(p_addr);
}
