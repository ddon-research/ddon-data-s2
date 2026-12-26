#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtString;
class MtUI;
class MtVector3;

// Declarations
class rEditConvert;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rEditConvert : public cResource
{
public:
    class MyDTI;
    class Joint;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Joint : public MtObject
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
        Joint();
        virtual ~Joint();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        MtString mName;  // offset: 0x8
        MtMatrix mWmat;  // offset: 0x10
        MtVector3 mScale;  // offset: 0x50
        MtVector3 mRotate;  // offset: 0x60
        MtVector3 mTrans;  // offset: 0x70
        static MyDTI DTI;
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
    rEditConvert();
    virtual ~rEditConvert();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void clear();  // vtable slot 15
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    void addMat(u32 jntNo, MtMatrix& mat);
public:
    MtArray mJoint;  // offset: 0x70
    static MyDTI DTI;
    static const u8 DATA_VERSION = 0;
};

inline void* rEditConvert::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rEditConvert::rEditConvert() {
    this->::cResource::mAttr = 16;
    this->mJoint.mpArray = nullptr;
    this->mJoint.mLength = 0;
    this->mJoint.mBufsiz = 0;
}

inline void* rEditConvert::Joint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rEditConvert::Joint::~Joint() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* rEditConvert::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEditConvert::DTI)->memAlloc(sz, align, ::rEditConvert::DTI.::MtDTI::getID());
}

inline void rEditConvert::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEditConvert::DTI)->memFree(p_addr);
}

inline void* rEditConvert::Joint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEditConvert::Joint::DTI)->memAlloc(sz, align, ::rEditConvert::Joint::DTI.::MtDTI::getID());
}

inline void rEditConvert::Joint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEditConvert::Joint::DTI)->memFree(p_addr);
}

inline rEditConvert::Joint::Joint() {
    this->mWmat.m[0].x = ::MtMatrix::Identity.m[0].x;
    this->mWmat.m[0].y = ::MtMatrix::Identity.m[0].y;
    this->mWmat.m[0].z = ::MtMatrix::Identity.m[0].z;
    this->mWmat.m[0].w = ::MtMatrix::Identity.m[0].w;
    this->mWmat.m[1] = ::MtMatrix::Identity.m[1];
    this->mWmat.m[2] = ::MtMatrix::Identity.m[2];
    this->mWmat.m[3] = ::MtMatrix::Identity.m[3];
}
