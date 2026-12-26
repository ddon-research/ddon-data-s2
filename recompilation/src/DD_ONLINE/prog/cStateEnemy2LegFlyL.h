#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cStateEnemy.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cStateEnemy2LegFlyLActAir;
class cStateEnemy2LegFlyLActDead;
class cStateEnemy2LegFlyLActGround;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemy2LegFlyLActAir : public cStateEnemyActAir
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
    cStateEnemy2LegFlyLActAir();
    virtual ~cStateEnemy2LegFlyLActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemy2LegFlyLActDead : public cStateEnemyActDead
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
    cStateEnemy2LegFlyLActDead();
    virtual ~cStateEnemy2LegFlyLActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEnemy2LegFlyLActGround : public cStateEnemyActGround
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
    cStateEnemy2LegFlyLActGround();
    virtual ~cStateEnemy2LegFlyLActGround() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemy2LegFlyLActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegFlyLActAir::cStateEnemy2LegFlyLActAir() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
}

inline void* cStateEnemy2LegFlyLActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegFlyLActDead::cStateEnemy2LegFlyLActDead() {
}

inline void* cStateEnemy2LegFlyLActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegFlyLActGround::cStateEnemy2LegFlyLActGround() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 41;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemy2LegFlyLActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlyLActAir::DTI)->memAlloc(sz, align, ::cStateEnemy2LegFlyLActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegFlyLActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlyLActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegFlyLActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlyLActDead::DTI)->memAlloc(sz, align, ::cStateEnemy2LegFlyLActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegFlyLActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlyLActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegFlyLActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlyLActGround::DTI)->memAlloc(sz, align, ::cStateEnemy2LegFlyLActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegFlyLActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlyLActGround::DTI)->memFree(p_addr);
}
