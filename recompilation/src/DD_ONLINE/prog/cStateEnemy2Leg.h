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
class cStateEnemy2LegActAir;
class cStateEnemy2LegActDead;
class cStateEnemy2LegActGround;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemy2LegActAir : public cStateEnemyActAir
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
    cStateEnemy2LegActAir();
    virtual ~cStateEnemy2LegActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemy2LegActDead : public cStateEnemyActDead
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
    cStateEnemy2LegActDead();
    virtual ~cStateEnemy2LegActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEnemy2LegActGround : public cStateEnemyActGround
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
    cStateEnemy2LegActGround();
    virtual ~cStateEnemy2LegActGround() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemy2LegActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegActAir::cStateEnemy2LegActAir() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 40;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultBlowAction = 8198;
    this->::cStateAction::mDefaultShrinkAction = 8198;
}

inline void* cStateEnemy2LegActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegActDead::cStateEnemy2LegActDead() {
}

inline void* cStateEnemy2LegActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegActGround::cStateEnemy2LegActGround() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 41;
    this->::cStateAction::mDefaultBlowAction = 8210;
    this->::cStateAction::mDefaultShrinkAction = 8192;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemy2LegActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegActAir::DTI)->memAlloc(sz, align, ::cStateEnemy2LegActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegActDead::DTI)->memAlloc(sz, align, ::cStateEnemy2LegActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegActGround::DTI)->memAlloc(sz, align, ::cStateEnemy2LegActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegActGround::DTI)->memFree(p_addr);
}
