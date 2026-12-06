#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cHumanCustomBase;

// Declarations
class cJob06ProminentSphereControlSphere;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cHmMagicChantCustomBase = cHmMagicChant<cHumanCustomBase>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob06ProminentSphereControlSphere : public cHmMagicChantCustomBase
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
    cJob06ProminentSphereControlSphere();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
    void controlSphere();
    void setTimer(s32 time);
private:
    s32 mNowTimer;  // offset: 0xb0
    s32 mMaxTimer;  // offset: 0xb4
    s32 mAddSize;  // offset: 0xb8
    s32 mMinSize;  // offset: 0xbc
    s32 mMaxSize;  // offset: 0xc0
    f32 mNowFov;  // offset: 0xc4
    f32 mTargetFov;  // offset: 0xc8
    f32 lmitShotTime;  // offset: 0xcc
    f32 mSphereControlTimer;  // offset: 0xd0
    MtVector3 mEffectSpotPos;  // offset: 0xe0
public:
    static MyDTI DTI;
    static const s32 INIT_SIZE = 40;
};

inline void* cJob06ProminentSphereControlSphere::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJob06ProminentSphereControlSphere::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereControlSphere::DTI)->memFree(p_addr);
}
