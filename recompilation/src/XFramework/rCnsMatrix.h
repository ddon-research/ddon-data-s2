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
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class uConstraint;

// Declarations
class rCnsMatrix;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rCnsMatrix : public rConstraint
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
    rCnsMatrix();
    virtual ~rCnsMatrix();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void copyUnitProperty(uConstraint* pSrcUnit);  // vtable slot 16
public:
    u32 mJoint;  // offset: 0x78
    MtMatrix mMat;  // offset: 0x80
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsMatrix::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsMatrix::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsMatrix::DTI)->memAlloc(sz, align, ::rCnsMatrix::DTI.::MtDTI::mID);
}

inline void rCnsMatrix::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsMatrix::DTI)->memFree(p_addr);
}

inline rCnsMatrix::rCnsMatrix() {
    this->::cResource::mAttr = 16;
    this->mJoint = 0;
    this->mMat.m[0].x = ::MtMatrix::Identity.m[0].x;
    this->mMat.m[0].y = ::MtMatrix::Identity.m[0].y;
    this->mMat.m[0].z = ::MtMatrix::Identity.m[0].z;
    this->mMat.m[0].w = ::MtMatrix::Identity.m[0].w;
    this->mMat.m[1] = ::MtMatrix::Identity.m[1];
    this->mMat.m[2] = ::MtMatrix::Identity.m[2];
    this->mMat.m[3] = ::MtMatrix::Identity.m[3];
}
