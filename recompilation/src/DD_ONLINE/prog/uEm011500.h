#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "uEm4Leg.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cHitInfoAfter;

// Declarations
class uEm011500;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uEm011500 : public uEm4Leg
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
    uEm011500();
    virtual ~uEm011500() {}
    virtual u32 subActSelectDmgChanceDown(cHitInfoAfter* pHitInfo);  // vtable slot 206
protected:
    virtual void registOcdList(bool initSet);  // vtable slot 207
public:
    static MyDTI DTI;
};

inline void* uEm011500::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm011500::uEm011500() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uEm011500::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm011500::DTI)->memAlloc(sz, align, ::uEm011500::DTI.::MtDTI::getID());
}

inline void uEm011500::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm011500::DTI)->memFree(p_addr);
}
