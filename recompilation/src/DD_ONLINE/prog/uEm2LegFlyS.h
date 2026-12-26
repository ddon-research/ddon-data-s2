#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uEnemy.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class uEm2LegFlyS;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uEm2LegFlyS : public uEnemy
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
    uEm2LegFlyS();
    virtual ~uEm2LegFlyS() {}
protected:
    virtual void setupActionList();  // vtable slot 199
public:
    static MyDTI DTI;
};

inline void* uEm2LegFlyS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm2LegFlyS::uEm2LegFlyS() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uEm2LegFlyS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm2LegFlyS::DTI)->memAlloc(sz, align, ::uEm2LegFlyS::DTI.::MtDTI::getID());
}

inline void uEm2LegFlyS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm2LegFlyS::DTI)->memFree(p_addr);
}
