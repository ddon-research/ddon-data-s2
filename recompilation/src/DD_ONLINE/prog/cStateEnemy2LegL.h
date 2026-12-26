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
class cStateEnemy2LegLActAir;
class cStateEnemy2LegLActDead;
class cStateEnemy2LegLActGround;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemy2LegLActAir : public cStateEnemyActAir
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
    cStateEnemy2LegLActAir();
    virtual ~cStateEnemy2LegLActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemy2LegLActDead : public cStateEnemyActDead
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
    cStateEnemy2LegLActDead();
    virtual ~cStateEnemy2LegLActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEnemy2LegLActGround : public cStateEnemyActGround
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
    cStateEnemy2LegLActGround();
    virtual ~cStateEnemy2LegLActGround() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemy2LegLActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegLActAir::cStateEnemy2LegLActAir() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 40;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
}

inline void* cStateEnemy2LegLActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegLActDead::cStateEnemy2LegLActDead() {
}

inline void* cStateEnemy2LegLActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy2LegLActGround::cStateEnemy2LegLActGround() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 41;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemy2LegLActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegLActAir::DTI)->memAlloc(sz, align, ::cStateEnemy2LegLActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegLActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegLActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegLActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegLActDead::DTI)->memAlloc(sz, align, ::cStateEnemy2LegLActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegLActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegLActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemy2LegLActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegLActGround::DTI)->memAlloc(sz, align, ::cStateEnemy2LegLActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemy2LegLActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy2LegLActGround::DTI)->memFree(p_addr);
}
