#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cEffect.h"
#include "uGrassWind.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cSynchronization;
class cUnit;

// Declarations
class uSynchroGrassWindDirection;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uSynchroGrassWindDirection : public uGrassWindDirection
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
    uSynchroGrassWindDirection();
    uSynchroGrassWindDirection(cUnit* pParent);
    virtual ~uSynchroGrassWindDirection();
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
private:
    cSynchronization mSynchronization;  // offset: 0x1050
public:
    static MyDTI DTI;
};

inline void* uSynchroGrassWindDirection::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void uSynchroGrassWindDirection::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSynchroGrassWindDirection::DTI)->memFree(p_addr);
}
