#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cState.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cStateEnemyActAir;
class cStateEnemyActDead;
class cStateEnemyActFlight;
class cStateEnemyActGround;
class cStateEnemyActHover;
class cStateEnemyBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cStateEnemyBase : public cStateAction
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
    cStateEnemyBase();
    virtual ~cStateEnemyBase() {}
public:
    static MyDTI DTI;
};

class cStateEnemyActAir : public cStateEnemyBase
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
    cStateEnemyActAir();
    virtual ~cStateEnemyActAir() {}
public:
    static MyDTI DTI;
};

class cStateEnemyActDead : public cStateEnemyBase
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
    cStateEnemyActDead();
    virtual ~cStateEnemyActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    u32 mActDeadRno;  // offset: 0x2c
public:
    static MyDTI DTI;
};

class cStateEnemyActFlight : public cStateEnemyBase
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
    cStateEnemyActFlight();
    virtual ~cStateEnemyActFlight() {}
public:
    static MyDTI DTI;
};

class cStateEnemyActGround : public cStateEnemyBase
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
    cStateEnemyActGround();
    virtual ~cStateEnemyActGround() {}
public:
    static MyDTI DTI;
};

class cStateEnemyActHover : public cStateEnemyBase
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
    cStateEnemyActHover();
    virtual ~cStateEnemyActHover() {}
public:
    static MyDTI DTI;
};

inline void* cStateEnemyActAir::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cStateEnemyActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cStateEnemyActFlight::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemyActFlight::cStateEnemyActFlight() {
    this->::cStateAction::mDefaultShrinkAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultBlowAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
}

inline void* cStateEnemyActGround::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cStateEnemyActHover::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemyActHover::cStateEnemyActHover() {
    this->::cStateAction::mDefaultShrinkAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultBlowAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultEndAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
}

inline void* cStateEnemyBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateEnemyBase::cStateEnemyBase() {
    this->::cStateAction::mDefaultEndAction = 17;
    this->::cStateAction::mDefaultBlowAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultShrinkAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultLandAction = 0xFFFFFFFF;
    this->::cStateAction::mDefaultFallAction = 0xFFFFFFFF;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cStateEnemyActAir::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemyActAir::DTI)->memAlloc(sz, align, ::cStateEnemyActAir::DTI.::MtDTI::getID());
}

inline void cStateEnemyActAir::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemyActAir::DTI)->memFree(p_addr);
}

inline void* cStateEnemyActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemyActDead::DTI)->memAlloc(sz, align, ::cStateEnemyActDead::DTI.::MtDTI::getID());
}

inline void cStateEnemyActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemyActDead::DTI)->memFree(p_addr);
}

inline void* cStateEnemyActFlight::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemyActFlight::DTI)->memAlloc(sz, align, ::cStateEnemyActFlight::DTI.::MtDTI::getID());
}

inline void cStateEnemyActFlight::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemyActFlight::DTI)->memFree(p_addr);
}

inline void* cStateEnemyActGround::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemyActGround::DTI)->memAlloc(sz, align, ::cStateEnemyActGround::DTI.::MtDTI::getID());
}

inline void cStateEnemyActGround::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemyActGround::DTI)->memFree(p_addr);
}

inline void* cStateEnemyActHover::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemyActHover::DTI)->memAlloc(sz, align, ::cStateEnemyActHover::DTI.::MtDTI::getID());
}

inline void cStateEnemyActHover::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemyActHover::DTI)->memFree(p_addr);
}

inline void* cStateEnemyBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateEnemyBase::DTI)->memAlloc(sz, align, ::cStateEnemyBase::DTI.::MtDTI::getID());
}

inline void cStateEnemyBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateEnemyBase::DTI)->memFree(p_addr);
}
