#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "rConstraint.h"
#include "sCollision.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;

// Declarations
class rCnsTinyIK;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rCnsTinyIK : public rConstraint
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
    rCnsTinyIK();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
protected:
    u32 mAttr;  // offset: 0x78
    u32 mJointNo[4];  // offset: 0x7c
    u8 mIKDir;  // offset: 0x8c
    u8 mIKUp;  // offset: 0x8d
    u8 mFitDir;  // offset: 0x8e
    u8 mFitUp;  // offset: 0x8f
    u8 mBlendMode;  // offset: 0x90
    u8 mJntRotMode;  // offset: 0x91
    u8 mEffRotMode;  // offset: 0x92
    u8 mFitMode;  // offset: 0x93
    u8 mFitBlendMode;  // offset: 0x94
    u8 mReserved[3];  // offset: 0x95
    f32 m3BonePushResist;  // offset: 0x98
    f32 m3BonePullResist;  // offset: 0x9c
    u32 mCollisionMode;  // offset: 0xa0
    f32 mGroundOffset;  // offset: 0xa4
    f32 mGroundBlendDist;  // offset: 0xa8
    f32 mCheckGroundLengthUpper;  // offset: 0xac
    f32 mCheckGroundLengthLower;  // offset: 0xb0
    sCollision::Param mCollisionParam;  // offset: 0xc0
    s32 mCashTargetJntNo;  // offset: 0x1e0
    f32 mCashRange;  // offset: 0x1e4
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 1;
};

inline void* rCnsTinyIK::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rCnsTinyIK::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rCnsTinyIK::DTI);
}

inline void rCnsTinyIK::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsTinyIK::DTI)->memFree(p_addr);
}
