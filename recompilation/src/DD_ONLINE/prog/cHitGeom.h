#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtCapsule;
class MtDTI;
class MtGeomConvex;
class MtMatrix;
class MtOBB;
class MtPropertyList;
class MtSphere;
class MtVector3;
class cCollGeom;
class cCollNode;
class cHitNode;
class cpObjCollisionBase;

// Declarations
class cGeomIterator;
class cHitGeom;
class cNodeGeomIterator;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGeomIterator : public MtObject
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
    cGeomIterator();
    void begin(cpObjCollisionBase* pObjCollision, u32 attr);
    void next();
    bool isEnd();
    cHitGeom* getGeom();
private:
    void nextNode();
private:
    cHitNode* mpNode;  // offset: 0x8
    cHitGeom* mpGeom;  // offset: 0x10
    cpObjCollisionBase* mpObjCollision;  // offset: 0x18
    u32 mNodeIndex;  // offset: 0x20
    u32 mGeomIndex;  // offset: 0x24
    bool mIsEnd;  // offset: 0x28
public:
    static MyDTI DTI;
};

class cHitGeom : public MtObject
{
public:
    enum InterpolateRno
    {
        NO_INTERPOLATE = 0,
        INTERPOLATE_INIT = 1,
        INTERPOLATE_MOVE = 2,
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
    cHitGeom();
    virtual ~cHitGeom();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    const MtSphere* getSphere() const;
    void setSphere(const MtSphere& sphere);
    const MtCapsule* getInterpolateCapsule() const;
    void setInterpolateCapsule(const MtCapsule& capsule);
    const MtCapsule* getCapsule() const;
    void setCapsule(const MtCapsule& capsule);
    const MtOBB* getOBB() const;
    void setOBB(const MtOBB& obb);
    void updateGeom();
    void updateRangeCheckMat();
    void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);
    bool isInterpolate() const;
public:
    const cCollGeom* mpSrcGeom;  // offset: 0x8
    const cCollNode* mpSrcNode;  // offset: 0x10
    MtGeomConvex* mpGeom;  // offset: 0x18
    MtGeomConvex* mpGeomInter;  // offset: 0x20
    cpObjCollisionBase* mpObjCollision;  // offset: 0x28
    cHitNode* mpNode;  // offset: 0x30
    bool mIsActive;  // offset: 0x38
    u32 mInterpolate;  // offset: 0x3c
    MtMatrix mRangeCheckMat;  // offset: 0x40
    static MyDTI DTI;
};

class cNodeGeomIterator : public MtObject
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
    cNodeGeomIterator();
    void begin(const cHitNode* pNode);
    void next();
    bool isEnd();
    const cHitGeom* getGeom();
private:
    const cHitNode* mpNode;  // offset: 0x8
    const cHitGeom* mpGeom;  // offset: 0x10
    u32 mGeomIndex;  // offset: 0x18
    bool mIsEnd;  // offset: 0x1c
public:
    static MyDTI DTI;
};

inline void* cGeomIterator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cGeomIterator::cGeomIterator() {
    this->mIsEnd = false;
    this->mNodeIndex = 0;
    this->mGeomIndex = 0;
    this->mpObjCollision = nullptr;
    this->mpGeom = nullptr;
    this->mpNode = nullptr;
}

inline void* cHitGeom::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cNodeGeomIterator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cNodeGeomIterator::cNodeGeomIterator() {
    this->mIsEnd = false;
    this->mGeomIndex = 0;
    this->mpGeom = nullptr;
    this->mpNode = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cHitNode.h"
#include "cpObjCollision.h"

inline void cGeomIterator::nextNode() {
    // workaround
    if (mpObjCollision == nullptr) {
        return;
    }
    mNodeIndex++;
    mGeomIndex = 0;
    mpGeom = nullptr;
    if (mNodeIndex >= mpObjCollision->mNodeArray.length()) {
        mpNode = nullptr;
        mIsEnd = true;
        return;
    }
    mpNode = static_cast<cHitNode*>(mpObjCollision->mNodeArray[mNodeIndex]);
    if (mpNode->mGeomArray.length() == 0) {
        nextNode();
    } else {
        mpGeom = static_cast<cHitGeom*>(mpNode->mGeomArray[0]);
    }
}

inline bool cHitGeom::isInterpolate() const {
    return mInterpolate != 0;
}

inline void* cGeomIterator::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cGeomIterator::DTI)->memAlloc(sz, align, ::cGeomIterator::DTI.::MtDTI::getID());
}

inline void cGeomIterator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGeomIterator::DTI)->memFree(p_addr);
}

inline MtAllocator* cHitGeom::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHitGeom::DTI);
}

inline void cHitGeom::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHitGeom::DTI)->memFree(p_addr);
}

inline cHitGeom::cHitGeom() {
    this->mpNode = nullptr;
    this->mpObjCollision = nullptr;
    this->mpGeomInter = nullptr;
    this->mpGeom = nullptr;
    this->mpSrcNode = nullptr;
    this->mpSrcGeom = nullptr;
    this->mIsActive = true;
    this->mInterpolate = 0;
    this->mRangeCheckMat.m[0].x = ::MtMatrix::Identity.m[0].x;
    this->mRangeCheckMat.m[0].y = ::MtMatrix::Identity.m[0].y;
    this->mRangeCheckMat.m[0].z = ::MtMatrix::Identity.m[0].z;
    this->mRangeCheckMat.m[0].w = ::MtMatrix::Identity.m[0].w;
    this->mRangeCheckMat.m[1] = ::MtMatrix::Identity.m[1];
    this->mRangeCheckMat.m[2] = ::MtMatrix::Identity.m[2];
    this->mRangeCheckMat.m[3] = ::MtMatrix::Identity.m[3];
}

inline void* cNodeGeomIterator::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cNodeGeomIterator::DTI)->memAlloc(sz, align, ::cNodeGeomIterator::DTI.::MtDTI::getID());
}

inline void cNodeGeomIterator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cNodeGeomIterator::DTI)->memFree(p_addr);
}
