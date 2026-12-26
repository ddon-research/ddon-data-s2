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
class cStateEnemy4LegLActAir;
class cStateEnemy4LegLActDead;
class cStateEnemy4LegLActGround;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemy4LegLActAir : public cStateEnemyActAir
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
    cStateEnemy4LegLActAir();
    virtual ~cStateEnemy4LegLActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemy4LegLActDead : public cStateEnemyActDead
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
    cStateEnemy4LegLActDead();
    virtual ~cStateEnemy4LegLActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateEnemy4LegLActGround : public cStateEnemyActGround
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
    cStateEnemy4LegLActGround();
    virtual ~cStateEnemy4LegLActGround() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemy4LegLActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy4LegLActAir::cStateEnemy4LegLActAir() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 40;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
}

inline void* cStateEnemy4LegLActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy4LegLActDead::cStateEnemy4LegLActDead() {
}

inline void* cStateEnemy4LegLActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemy4LegLActGround::cStateEnemy4LegLActGround() {
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 41;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemy4LegLActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegLActAir::DTI)->memAlloc(sz, align, ::cStateEnemy4LegLActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemy4LegLActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegLActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemy4LegLActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegLActDead::DTI)->memAlloc(sz, align, ::cStateEnemy4LegLActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemy4LegLActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegLActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemy4LegLActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegLActGround::DTI)->memAlloc(sz, align, ::cStateEnemy4LegLActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemy4LegLActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemy4LegLActGround::DTI)->memFree(p_addr);
}
