#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "rConstraint.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class MtVector3;
class uConstraint;

// Declarations
class rCnsJointOffset;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rCnsJointOffset : public rConstraint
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
    rCnsJointOffset();
    virtual ~rCnsJointOffset();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void copyUnitProperty(uConstraint* pSrcUnit);  // vtable slot 16
public:
    u32 mOrder;  // offset: 0x78
    MtVector3 mRot;  // offset: 0x80
    MtVector3 mScl;  // offset: 0x90
    MtVector3 mTrans;  // offset: 0xa0
    u32 mJoint;  // offset: 0xb0
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsJointOffset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsJointOffset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsJointOffset::DTI)->memAlloc(sz, align, ::rCnsJointOffset::DTI.::MtDTI::mID);
}

inline void rCnsJointOffset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsJointOffset::DTI)->memFree(p_addr);
}

inline rCnsJointOffset::rCnsJointOffset() {
    this->::cResource::mAttr = 16;
    this->mOrder = 0;
    this->mScl.x = 1.0f;
    this->mScl.y = 1.0f;
    this->mScl.z = 1.0f;
    this->mScl.pad_ = 0.0f;
    this->mRot.x = ::MtVector3::Zero.x;
    this->mRot.y = ::MtVector3::Zero.y;
    this->mRot.z = ::MtVector3::Zero.z;
    this->mRot.pad_ = 0.0f;
    this->mTrans.x = ::MtVector3::Zero.x;
    this->mTrans.y = ::MtVector3::Zero.y;
    this->mTrans.z = ::MtVector3::Zero.z;
    this->mTrans.pad_ = 0.0f;
    this->mJoint = 0;
}
