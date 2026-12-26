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
class cStateEnemy4LegFlyLActAir;
class cStateEnemy4LegFlyLActDead;
class cStateEnemy4LegFlyLActGround;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemy4LegFlyLActAir : public cStateEnemyActAir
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
    cStateEnemy4LegFlyLActAir();
    virtual ~cStateEnemy4LegFlyLActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemy4LegFlyLActDead : public cStateEnemyActDead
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
    cStateEnemy4LegFlyLActDead();
    virtual ~cStateEnemy4LegFlyLActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEnemy4LegFlyLActGround : public cStateEnemyActGround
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
    cStateEnemy4LegFlyLActGround();
    virtual ~cStateEnemy4LegFlyLActGround() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemy4LegFlyLActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy4LegFlyLActAir::cStateEnemy4LegFlyLActAir() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
}

inline void* cStateEnemy4LegFlyLActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy4LegFlyLActDead::cStateEnemy4LegFlyLActDead() {
}

inline void* cStateEnemy4LegFlyLActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy4LegFlyLActGround::cStateEnemy4LegFlyLActGround() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 41;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemy4LegFlyLActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegFlyLActAir::DTI)->memAlloc(sz, align, ::cStateEnemy4LegFlyLActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemy4LegFlyLActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegFlyLActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemy4LegFlyLActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegFlyLActDead::DTI)->memAlloc(sz, align, ::cStateEnemy4LegFlyLActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemy4LegFlyLActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegFlyLActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemy4LegFlyLActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegFlyLActGround::DTI)->memAlloc(sz, align, ::cStateEnemy4LegFlyLActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemy4LegFlyLActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegFlyLActGround::DTI)->memFree(p_addr);
}
