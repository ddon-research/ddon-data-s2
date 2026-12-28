// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollisionDefine.h"
#include "MtAllocator.h"
#include "MtCollection.h"
#include "MtCollisionMath.h"
#include "MtCollisionUtil.h"
#include "MtDTI.h"
#include "MtDataReader.h"
#include "MtDataWriter.h"
#include "MtGeomAABB.h"
#include "MtGeomAABB4.h"
#include "MtGeomCapsule.h"
#include "MtGeomCylinder.h"
#include "MtGeomLine.h"
#include "MtGeomLineSegment.h"
#include "MtGeomLineSegment4.h"
#include "MtGeomLineSweptSphere.h"
#include "MtGeomOBB.h"
#include "MtGeomPlane.h"
#include "MtGeomRay.h"
#include "MtGeomSphere.h"
#include "MtGeomTriangle.h"
#include "MtGeometry3D.h"
#include "MtMath.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtCollisionUtil::MtArrayElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtArrayElement::MyDTI MtCollisionUtil::MtArrayElement::DTI("MtCollisionUtil::MtArrayElement", &::MtObject::DTI, 96ul, 0u, 1u);

inline MtCollisionUtil::MtDataBuffer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtDataBuffer::MyDTI MtCollisionUtil::MtDataBuffer::DTI("MtCollisionUtil::MtDataBuffer", &::MtObject::DTI, 24ul, 0u, 0u);

inline MtCollisionUtil::MtFunc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtFunc::MyDTI MtCollisionUtil::MtFunc::DTI("MtCollisionUtil::MtFunc", &::MtObject::DTI, 40ul, 0u, 0u);

inline MtCollisionUtil::MtFunc32::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtFunc32::MyDTI MtCollisionUtil::MtFunc32::DTI("MtCollisionUtil::MtFunc32", &::MtObject::DTI, 48ul, 0u, 0u);

inline MtCollisionUtil::MtFunc32X2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtFunc32X2::MyDTI MtCollisionUtil::MtFunc32X2::DTI("MtCollisionUtil::MtFunc32X2", &::MtObject::DTI, 48ul, 0u, 0u);

inline MtCollisionUtil::MtFuncPtr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtFuncPtr::MyDTI MtCollisionUtil::MtFuncPtr::DTI("MtCollisionUtil::MtFuncPtr", &::MtObject::DTI, 40ul, 0u, 0u);

inline MtCollisionUtil::MtFuncPtr32::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtFuncPtr32::MyDTI MtCollisionUtil::MtFuncPtr32::DTI("MtCollisionUtil::MtFuncPtr32", &::MtObject::DTI, 40ul, 0u, 0u);

inline MtCollisionUtil::MtListElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtListElement::MyDTI MtCollisionUtil::MtListElement::DTI("MtCollisionUtil::MtListElement", &::MtObject::DTI, 48ul, 0u, 0u);

inline MtCollisionUtil::MtList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtList::MyDTI MtCollisionUtil::MtList::DTI("MtCollisionUtil::MtList", &::MtObject::DTI, 32ul, 0u, 0u);

inline MtCollisionUtil::MtTreeDTI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtCollisionUtil::MtTreeDTI::MyDTI MtCollisionUtil::MtTreeDTI::DTI("MtCollisionUtil::MtTreeDTI", &::MtTree::DTI, 24ul, 0u, 0u);

MtObject* MtCollisionUtil::MtArrayElement::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* MtCollisionUtil::MtDataBuffer::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtDataBuffer;
}

MtObject* MtCollisionUtil::MtFunc::MyDTI::newInstance() const {
    return new (16) MtCollisionUtil::MtFunc;
}

MtCollisionUtil::MtFunc::~MtFunc() {
}

MtObject* MtCollisionUtil::MtFunc32::MyDTI::newInstance() const {
    return new (16) MtCollisionUtil::MtFunc32;
}

MtCollisionUtil::MtFunc32::~MtFunc32() {
}

MtObject* MtCollisionUtil::MtFunc32X2::MyDTI::newInstance() const {
    return new (16) MtCollisionUtil::MtFunc32X2;
}

MtCollisionUtil::MtFunc32X2::~MtFunc32X2() {
}

MtObject* MtCollisionUtil::MtFuncPtr::MyDTI::newInstance() const {
    return new (16) MtCollisionUtil::MtFuncPtr;
}

MtCollisionUtil::MtFuncPtr::~MtFuncPtr() {
}

MtObject* MtCollisionUtil::MtFuncPtr32::MyDTI::newInstance() const {
    return new (16) MtCollisionUtil::MtFuncPtr32;
}

MtCollisionUtil::MtFuncPtr32::~MtFuncPtr32() {
}

MtObject* MtCollisionUtil::MtListElement::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtListElement;
}

MtCollisionUtil::MtListElement::~MtListElement() {
    if (!mFlgAutoDelete) {
        return;
    }
    if (mpObject != nullptr) {
        delete mpObject;
        mpObject = nullptr;
    }
    if (mpNext == nullptr) {
        return;
    }
    delete mpNext;
    mpNext = nullptr;
}

MtUI* MtCollisionUtil::MtListElement::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void MtCollisionUtil::MtListElement::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpObject", &mpObject, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgAutoDelete", &mFlgAutoDelete, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpNext", reinterpret_cast<MtObject* *>(&mpNext), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpBack", reinterpret_cast<MtObject* *>(&mpBack), 16u, 0u);
}

MtObject* MtCollisionUtil::MtList::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtList;
}

MtCollisionUtil::MtList::~MtList() {
    if (!mFlgAutoDelete) {
        return;
    }
    if (mpRoot == nullptr) {
        return;
    }
    delete mpRoot;
    mpRoot = nullptr;
}

MtUI* MtCollisionUtil::MtList::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void MtCollisionUtil::MtList::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpRoot", reinterpret_cast<MtObject* *>(&mpRoot), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpTail", reinterpret_cast<MtObject* *>(&mpTail), 16u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgAutoDelete", &mFlgAutoDelete, 0u, 0u);
}

MtObject* MtCollisionUtil::MtTreeDTI::MyDTI::newInstance() const {
    return new (16u) ::MtCollisionUtil::MtTreeDTI;
}

MtCollisionUtil::MtTreeDTI::~MtTreeDTI() {
}

MtGeometry* MtCollisionUtil::allocateGeometryFromGeometryType(u32 GeometryType) {
    MtGeometry* pret = nullptr;
    switch (GeometryType) {
    case MtGeometry::TYPE_LINE:
        pret = new (16u) MtGeomLine();
        static_cast<MtGeomLine*>(pret)->mLine.from = MtVector3::Zero;
        static_cast<MtGeomLine*>(pret)->mLine.dir = MtVector3::AxisY;
        break;
    case MtGeometry::TYPE_LINE_SEGMENT:
        pret = new (16u) MtGeomLineSegment();
        static_cast<MtGeomLineSegment*>(pret)->mLineSegment.p0 = MtVector3::Zero;
        static_cast<MtGeomLineSegment*>(pret)->mLineSegment.p1 = MtVector3(100.0f, 0.0f, 0.0f);
        break;
    case MtGeometry::TYPE_RAY:
        pret = new (16u) MtGeomRay();
        static_cast<MtGeomRay*>(pret)->mRay.from = MtVector3::Zero;
        static_cast<MtGeomRay*>(pret)->mRay.dir = MtVector3::AxisY;
        break;
    case MtGeometry::TYPE_PLANE:
        pret = new (16u) MtGeomPlane();
        static_cast<MtGeomPlane*>(pret)->mPlane = MtPlane(MtVector3::AxisY, MtVector3::Zero);
        break;
    case MtGeometry::TYPE_SPHERE:
        pret = new (16u) MtGeomSphere();
        static_cast<MtGeomSphere*>(pret)->mSphere.pos = MtVector3::Zero;
        static_cast<MtGeomSphere*>(pret)->mSphere.r = 100.0f;
        break;
    case MtGeometry::TYPE_CAPSULE:
        pret = new (16u) MtGeomCapsule();
        static_cast<MtGeomCapsule*>(pret)->mCapsule.p0 = MtVector3::Zero;
        static_cast<MtGeomCapsule*>(pret)->mCapsule.p1 = MtVector3(0.0f, 100.0f, 0.0f);
        static_cast<MtGeomCapsule*>(pret)->mCapsule.r = 100.0f;
        break;
    case MtGeometry::TYPE_AABB:
        pret = new (16u) MtGeomAABB();
        static_cast<MtGeomAABB*>(pret)->mAABB.minpos = MtVector3(-100.0f, -100.0f, -100.0f);
        static_cast<MtGeomAABB*>(pret)->mAABB.maxpos = MtVector3(100.0f, 100.0f, 100.0f);
        break;
    case MtGeometry::TYPE_OBB:
        pret = new (16u) MtGeomOBB();
        static_cast<MtGeomOBB*>(pret)->mOBB.extent = MtVector3(100.0f, 100.0f, 100.0f);
        static_cast<MtGeomOBB*>(pret)->mOBB.coord = MtMatrix::Identity;
        break;
    case MtGeometry::TYPE_CYLINDER:
        pret = new (16u) MtGeomCylinder();
        static_cast<MtGeomCylinder*>(pret)->mCylinder.p0 = MtVector3::Zero;
        static_cast<MtGeomCylinder*>(pret)->mCylinder.p1 = MtVector3(0.0f, 100.0f, 0.0f);
        static_cast<MtGeomCylinder*>(pret)->mCylinder.r = 100.0f;
        break;
    case MtGeometry::TYPE_TRIANGLE:
        pret = new (16u) MtGeomTriangle();
        static_cast<MtGeomTriangle*>(pret)->mTriangle.p0 = MtVector3::Zero;
        static_cast<MtGeomTriangle*>(pret)->mTriangle.p1 = MtVector3(0.0f, 100.0f, 0.0f);
        static_cast<MtGeomTriangle*>(pret)->mTriangle.p2 = MtVector3(100.0f, 0.0f, 0.0f);
        break;
    case MtGeometry::TYPE_LINE_SEGMENT4:
        pret = new (16u) MtGeomLineSegment4();
        break;
    case MtGeometry::TYPE_AABB4:
        pret = new (16u) MtGeomAABB4();
        break;
    case MtGeometry::TYPE_LINESWEPTSPHERE:
        pret = new (16u) MtGeomLineSweptSphere();
        static_cast<MtGeomLineSweptSphere*>(pret)->mCapsule.p0 = MtVector3::Zero;
        static_cast<MtGeomLineSweptSphere*>(pret)->mCapsule.p1 = MtVector3::Zero;
        static_cast<MtGeomLineSweptSphere*>(pret)->mCapsule.r = 100.0f;
        break;
    default:
        break;
    }
    return pret;
}

const MtDTI* MtCollisionUtil::loadDTI(MtDataReader& r) {
    const u32 TargetDtiID = r.readU32();
    if (TargetDtiID != 0) {
        return MtDTI::from(TargetDtiID);
    } else {
        return nullptr;
    }
}

bool MtCollisionUtil::saveDTI(MtDataWriter& w, const MtDTI* pSaveDTI) {
    if (pSaveDTI != nullptr) {
        w.writeU32(pSaveDTI->mID);
    } else {
        w.writeU32(0u);
    }
    return true;
}

const MtDTI& MtCollisionUtil::MtFunc::getDTI() const {
    return MtCollisionUtil::MtFunc::DTI;
}

const MtDTI& MtCollisionUtil::MtFunc32::getDTI() const {
    return MtCollisionUtil::MtFunc32::DTI;
}

const MtDTI& MtCollisionUtil::MtFunc32X2::getDTI() const {
    return MtCollisionUtil::MtFunc32X2::DTI;
}

const MtDTI& MtCollisionUtil::MtFuncPtr::getDTI() const {
    return MtCollisionUtil::MtFuncPtr::DTI;
}

const MtDTI& MtCollisionUtil::MtFuncPtr32::getDTI() const {
    return MtCollisionUtil::MtFuncPtr32::DTI;
}

const MtDTI& MtCollisionUtil::MtListElement::getDTI() const {
    return MtCollisionUtil::MtListElement::DTI;
}

const MtDTI& MtCollisionUtil::MtList::getDTI() const {
    return MtCollisionUtil::MtList::DTI;
}

const MtDTI& MtCollisionUtil::MtTreeDTI::getDTI() const {
    return MtCollisionUtil::MtTreeDTI::DTI;
}

MtCollisionUtil::MtDataBuffer::~MtDataBuffer() {
    if (mpData != nullptr) {
        return;
    }
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtDataBuffer::DTI)->memFree(static_cast<void*>(nullptr));
    mpData = nullptr;
}

const MtDTI& MtCollisionUtil::MtDataBuffer::getDTI() const {
    return MtCollisionUtil::MtDataBuffer::DTI;
}

inline MtCollisionUtil::MtFunc::MtFunc() {
    mRegistParam = nullptr;
}

inline void MtCollisionUtil::MtFunc::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFunc::DTI)->memFree(p_addr);
}

inline void* MtCollisionUtil::MtFunc::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFunc::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtFunc::DTI.::MtDTI::getID());
}

inline MtCollisionUtil::MtFunc32::MtFunc32() {
    mRegistParam = nullptr;
    mSendParamDefault = 0;
}

inline void MtCollisionUtil::MtFunc32::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFunc32::DTI)->memFree(p_addr);
}

inline void* MtCollisionUtil::MtFunc32::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFunc32::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtFunc32::DTI.::MtDTI::getID());
}

inline MtCollisionUtil::MtFunc32X2::MtFunc32X2() {
    mRegistParam = nullptr;
    mSendParamDefault0 = 0;
    mSendParamDefault1 = 0;
}

inline void* MtCollisionUtil::MtFunc32X2::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFunc32X2::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtFunc32X2::DTI.::MtDTI::getID());
}

inline MtCollisionUtil::MtFuncPtr::MtFuncPtr() {
    mRegistParam = nullptr;
}

inline void MtCollisionUtil::MtFuncPtr::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFuncPtr::DTI)->memFree(p_addr);
}

inline void* MtCollisionUtil::MtFuncPtr::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFuncPtr::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtFuncPtr::DTI.::MtDTI::getID());
}

inline MtCollisionUtil::MtFuncPtr32::MtFuncPtr32() {
    // unproven
}

inline void MtCollisionUtil::MtFuncPtr32::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFuncPtr32::DTI)->memFree(p_addr);
}

inline void* MtCollisionUtil::MtFuncPtr32::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtCollisionUtil::MtFuncPtr32::DTI)->memAlloc(sz, align, ::MtCollisionUtil::MtFuncPtr32::DTI.::MtDTI::getID());
}

