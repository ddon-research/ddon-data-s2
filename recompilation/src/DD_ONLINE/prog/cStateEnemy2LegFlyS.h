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
class cStateEnemy2LegFlySActAir;
class cStateEnemy2LegFlySActDead;
class cStateEnemy2LegFlySActGround;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemy2LegFlySActAir : public cStateEnemyActAir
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
    cStateEnemy2LegFlySActAir();
    virtual ~cStateEnemy2LegFlySActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemy2LegFlySActDead : public cStateEnemyActDead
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
    cStateEnemy2LegFlySActDead();
    virtual ~cStateEnemy2LegFlySActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEnemy2LegFlySActGround : public cStateEnemyActGround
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
    cStateEnemy2LegFlySActGround();
    virtual ~cStateEnemy2LegFlySActGround() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemy2LegFlySActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegFlySActAir::cStateEnemy2LegFlySActAir() {
    this->::cStateAction::mDefaultShrinkAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultBlowAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
}

inline void* cStateEnemy2LegFlySActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegFlySActDead::cStateEnemy2LegFlySActDead() {
}

inline void* cStateEnemy2LegFlySActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegFlySActGround::cStateEnemy2LegFlySActGround() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 41;
    this->::cStateAction::mDefaultBlowAction = 8192;
    this->::cStateAction::mDefaultShrinkAction = 8192;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemy2LegFlySActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlySActAir::DTI)->memAlloc(sz, align, ::cStateEnemy2LegFlySActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegFlySActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlySActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegFlySActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlySActDead::DTI)->memAlloc(sz, align, ::cStateEnemy2LegFlySActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegFlySActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlySActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegFlySActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlySActGround::DTI)->memAlloc(sz, align, ::cStateEnemy2LegFlySActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegFlySActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegFlySActGround::DTI)->memFree(p_addr);
}
