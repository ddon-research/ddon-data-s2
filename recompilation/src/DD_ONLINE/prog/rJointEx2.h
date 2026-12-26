#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtVector3;

// Declarations
class cJointEx2;
class rJointEx2;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cJointEx2 : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 3,
    };
    enum
    {
        AXIS_NONE = 0,
        AXIS_X = 1,
        AXIS_Y = 2,
        AXIS_Z = 3,
        AXIS_XY = 4,
        AXIS_XZ = 5,
        AXIS_YZ = 6,
        AXIS_XYZ = 7,
    };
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
    cJointEx2();
    virtual ~cJointEx2() {}
public:
    u8 mJntNo;  // offset: 0x8
    u8 mRefJntNo;  // offset: 0x9
    u8 mAxis;  // offset: 0xa
    u8 mLimitAxis;  // offset: 0xb
    f32 mRate;  // offset: 0xc
    f32 mTwistRate;  // offset: 0x10
    MtVector3 mRotAdd;  // offset: 0x20
    f32 mLimitMin;  // offset: 0x30
    f32 mLimitMax;  // offset: 0x34
    static MyDTI DTI;
};

class rJointEx2 : public rTbl2<cJointEx2>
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
    rJointEx2();
    virtual ~rJointEx2();
    virtual bool loadData(MtDataReader& r, cJointEx2* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
public:
    static MyDTI DTI;
};

inline void* cJointEx2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rJointEx2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rJointEx2::rJointEx2() {
}

inline rJointEx2::~rJointEx2() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJointEx2::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJointEx2::DTI)->memFree(p_addr);
}

inline void* cJointEx2::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJointEx2::DTI)->memAlloc(sz, align, ::cJointEx2::DTI.::MtDTI::getID());
}

inline void* cJointEx2::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJointEx2::DTI)->memAlloc(sz, align, ::cJointEx2::DTI.::MtDTI::getID());
}

inline void cJointEx2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJointEx2::DTI)->memFree(p_addr);
}

inline cJointEx2::cJointEx2() {
    this->mJntNo = 0;
    this->mRefJntNo = 0;
    this->mAxis = 7;
    this->mRate = 0.5f;
    this->mTwistRate = 0.0f;
    this->mRotAdd = ::MtVector3::Zero;
    this->mLimitAxis = 0;
    this->mLimitMin = 0.0f;
    this->mLimitMax = 0.0f;
}

inline void* rJointEx2::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rJointEx2::DTI)->memAlloc(sz, align, ::rJointEx2::DTI.::MtDTI::getID());
}

inline void rJointEx2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rJointEx2::DTI)->memFree(p_addr);
}
