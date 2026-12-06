// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rGeometry2.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomCylinder.h"
#include "../MT/MtGeomLineSweptSphere.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "nCollisionNode.h"
#include "rMotionList.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rGeometry2::getDTI() const {
    return rGeometry2::DTI;
}

rGeometry2::~rGeometry2() {
    if (mpGeometry == nullptr) {
        return;
    }
    delete mpGeometry;
    mpGeometry = nullptr;
}

MtUI* rGeometry2::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rGeometry2::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMagic", &mMagic, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVersion", &mVersion, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpGeometry", reinterpret_cast<MtObject* *>(&mpGeometry), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParentResource", "resource", static_cast<void*>(&mpParentResource), 3u, 0u);
}

void rGeometry2::clear() {
    if (mpGeometry == nullptr) {
        return;
    }
    delete mpGeometry;
    mpGeometry = nullptr;
}

bool rGeometry2::load(MtStream& in) {
    clear();
    mMagic = 0;
    mVersion = 0;
    u32* held0 = &mVersion;
    in.read(static_cast<void*>(&mMagic), 4u);
    in.read(static_cast<void*>(held0), 4u);
    if (mMagic == 0x326F6567) {
        if (mVersion == 0xBFB81A4) {
            MtSerializer sz(65536);
            return sz.deserializeBinary(in, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
        }
    }
    return false;
}

bool rGeometry2::save(MtStream& out) {
    if (mpGeometry != nullptr) {
        mMagic = 0x326F6567;
        mVersion = 0xBFB81A4;
        u32* held0 = &mVersion;
        out.write(static_cast<const void*>(&mMagic), 4u);
        out.write(static_cast<const void*>(held0), 4u);
        MtSerializer sz(65536);
        return sz.serializeBinary(out, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(nullptr));
    } else {
        return false;
    }
}

MT_CTSTR rGeometry2::getExt() const {
    return "geo2";
}

const rGeometry2::cGeometryArray* rGeometry2::getGeometryArray() const {
    return mpGeometry;
}

u32 rGeometry2::getGeometryNum() const {
    if (mpGeometry != nullptr) {
        return mpGeometry->mGeometryArray.mLength;
    } else {
        return 0;
    }
}

bool rGeometry2::isIncludeResource() const {
    return mpParentResource != nullptr;
}

void rGeometry2::setParentResource(rGeometry2Group* pRGeometryGroup) {
    mpParentResource = pRGeometryGroup;
}

inline rGeometry2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGeometry2::MyDTI rGeometry2::DTI("rGeometry2", &::cResource::DTI, 136ul, 0u, 0u);

MtObject* rGeometry2::MyDTI::newInstance() const {
    return new (16u) rGeometry2;
}

const MtDTI& rGeometry2::cGeometryArray::getDTI() const {
    return rGeometry2::cGeometryArray::DTI;
}

rGeometry2::cGeometryArray::cGeometryArray(const MtDTI* pEditGeometryDTI) : nCollision::cCollisionNode(pEditGeometryDTI) {
    mFlgEnableSequence = false;
    mMotionListIndex = 0;
    mSequenceIndex = 0;
    mTargetSequenceBitIndex = 0;
    mpAttachModel = nullptr;
    mpAddonObject = nullptr;
    mBeforeSequenceMotionNo = 0xFFFF;
    mBeforeSequenceFrameIndex = 0;
}

rGeometry2::cGeometryArray::~cGeometryArray() {
    if (mpAddonObject == nullptr) {
        return;
    }
    delete mpAddonObject;
    mpAddonObject = nullptr;
}

MtUI* rGeometry2::cGeometryArray::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rGeometry2::cGeometryArray::createProperty(MtPropertyList& s) {
    this->nCollision::cCollisionNode::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpAddonObject", &mpAddonObject, 4u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgEnableSequence", &mFlgEnableSequence, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMotionListIndex", &mMotionListIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSequenceIndex", &mSequenceIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetSequenceBitIndex", &mTargetSequenceBitIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "UseSequence", &mFlgEnableSequence, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Index(Motion)", &mMotionListIndex, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Index(Sequence)", &mSequenceIndex, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Bit(Sequence)", &mTargetSequenceBitIndex, 2u, 0u);
}

__attribute__((weak)) bool rGeometry2::cGeometryArray::load(MtDataReader& r, MtStream& in) {
    DDON_STUB("rGeometry2::cGeometryArray::load")
    return {};
}

__attribute__((weak)) bool rGeometry2::cGeometryArray::save(MtDataWriter& w, MtStream& out) {
    DDON_STUB("rGeometry2::cGeometryArray::save")
    return {};
}

__attribute__((weak)) void rGeometry2::cGeometryArray::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("rGeometry2::cGeometryArray::copy")
    /* stub */
}

__attribute__((weak)) void rGeometry2::cGeometryArray::move() {
    if (mFlgEnableSequence && mpAttachModel != nullptr) {
        // workaround
        rMotionList* pTargetMotionResource = reinterpret_cast<rMotionList**>(reinterpret_cast<u8*>(mpAttachModel) + 0x1e58)[mMotionListIndex];
        if (pTargetMotionResource != nullptr) {
            // workaround
            uModel::Motion* pTargetMotion = &reinterpret_cast<uModel::Motion*>(reinterpret_cast<u8*>(mpAttachModel) + 0x1200)[mMotionListIndex];
            u32 NowMotionNo = pTargetMotion->getMotionNo();
            f32 NowMotionFrame = pTargetMotion->getFrame();
            u32 SequenceBit;
            if (NowMotionNo != mBeforeSequenceMotionNo) {
                SequenceBit = pTargetMotion->calcSequence(mSequenceIndex, 0, static_cast<s32>(NowMotionFrame));
            } else if (NowMotionFrame > mBeforeSequenceFrameIndex) {
                SequenceBit = pTargetMotion->calcSequence(mSequenceIndex, mBeforeSequenceFrameIndex, static_cast<s32>(NowMotionFrame));
            } else {
                // workaround
                SequenceBit = reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(pTargetMotion) + 0x140)[mSequenceIndex];
            }
            mBeforeSequenceMotionNo = NowMotionNo;
            mBeforeSequenceFrameIndex = static_cast<s32>(NowMotionFrame);
            if ((SequenceBit & (1u << mTargetSequenceBitIndex)) != 0) {
                setActive(true);
            } else {
                setActive(false);
            }
        }
    }
    this->nCollision::cCollisionNode::move();
}

bool rGeometry2::cGeometryArray::isActive() const {
    return this->nCollision::cObjectBase::isActive();
}

void rGeometry2::cGeometryArray::setActive(bool FlgSetActive) {
    // Approximate from the ELF
    if (!isActive()) {
        if (!!FlgSetActive) {
            u32 v0_10 = mGeometryArray.mLength;
            if (v0_10 != 0) {
                for (unsigned int i0_3 = 0;;) {
                    nCollision::cGeometry* t0 = getGeometryClass(i0_3);
                    if (t0 != nullptr) {
                        static_cast<rGeometry2::cGeometry*>(t0)->updateAttachGeometry();
                    }
                    if (v0_10 != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    this->nCollision::cObjectBase::setActive(FlgSetActive);
}

__attribute__((weak)) void rGeometry2::cGeometryArray::copyEx(const nCollision::cCollisionNode& src, bool FlgSkipEditDTI, bool FlgGeometryInsideDataCopy) {
    DDON_STUB("rGeometry2::cGeometryArray::copyEx")
    /* stub */
}

MtObject* rGeometry2::cGeometryArray::getAddonObject() const {
    return mpAddonObject;
}

MtGeomConvex* rGeometry2::cGeometryArray::getAttachGeometry(u32 TargetGeometryIndex) const {
    const cGeometry* pTargetGeometry = static_cast<const cGeometry*>(getGeometryClassConst(TargetGeometryIndex));
    if (pTargetGeometry != nullptr) {
        return pTargetGeometry->mpAttachGeometry;
    } else {
        return nullptr;
    }
}

MtGeomConvex* rGeometry2::cGeometryArray::getLocalGeometry(u32 TargetGeometryIndex) const {
    const cGeometry* pTargetGeometry = static_cast<const cGeometry*>(getGeometryClassConst(TargetGeometryIndex));
    if (pTargetGeometry != nullptr) {
        return pTargetGeometry->getRegistGeometryConst();
    } else {
        return nullptr;
    }
}

MtObject* rGeometry2::cGeometryArray::getGeometryAddonObject(u32 TargetGeometryIndex) const {
    const cGeometry* pTargetGeometry = static_cast<const cGeometry*>(getGeometryClassConst(TargetGeometryIndex));
    if (pTargetGeometry != nullptr) {
        return pTargetGeometry->mpAddonObject;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void rGeometry2::cGeometryArray::setAttachModel(uModel* pAttachModel) {
    DDON_STUB("rGeometry2::cGeometryArray::setAttachModel")
    /* stub */
}

__attribute__((weak)) void rGeometry2::cGeometryArray::restoreSweptSphere() {
    DDON_STUB("rGeometry2::cGeometryArray::restoreSweptSphere")
    /* stub */
}

inline rGeometry2::cGeometryArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGeometry2::cGeometryArray::MyDTI rGeometry2::cGeometryArray::DTI("rGeometry2::cGeometryArray", &::nCollision::cCollisionNode::DTI, 160ul, 0u, 0u);

__attribute__((weak)) MtObject* rGeometry2::cGeometryArray::MyDTI::newInstance() const {
    DDON_STUB("rGeometry2::cGeometryArray::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rGeometry2::cGeometry::getDTI() const {
    return rGeometry2::cGeometry::DTI;
}

rGeometry2::cGeometry::~cGeometry() {
    if (mpAttachGeometry != nullptr) {
        delete mpAttachGeometry;
        mpAttachGeometry = nullptr;
    }
    if (mpAddonObject == nullptr) {
        return;
    }
    delete mpAddonObject;
    mpAddonObject = nullptr;
}

MtUI* rGeometry2::cGeometry::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void rGeometry2::cGeometry::createProperty(MtPropertyList& s) {
    DDON_STUB("rGeometry2::cGeometry::createProperty")
    /* stub */
}

__attribute__((weak)) bool rGeometry2::cGeometry::load(MtDataReader& r, MtStream& in) {
    DDON_STUB("rGeometry2::cGeometry::load")
    return {};
}

__attribute__((weak)) bool rGeometry2::cGeometry::save(MtDataWriter& w, MtStream& out) {
    DDON_STUB("rGeometry2::cGeometry::save")
    return {};
}

void rGeometry2::cGeometry::move() {
    if (!mFlgActive) {
        return;
    }
    updateAttachGeometry();
    updateBoundingAABB();
}

bool rGeometry2::cGeometry::isActive() const {
    return this->nCollision::cObjectBase::isActive();
}

void rGeometry2::cGeometry::setActive(bool FlgSetActive) {
    if (!isActive()) {
        if (!!FlgSetActive) {
            updateAttachGeometry();
        }
    }
    this->nCollision::cObjectBase::setActive(FlgSetActive);
}

__attribute__((weak)) void rGeometry2::cGeometry::updateBoundingAABB() {
    DDON_STUB("rGeometry2::cGeometry::updateBoundingAABB")
    /* stub */
}

__attribute__((weak)) void rGeometry2::cGeometry::evGeometryTypeChange() {
    DDON_STUB("rGeometry2::cGeometry::evGeometryTypeChange")
    /* stub */
}

__attribute__((weak)) void rGeometry2::cGeometry::copy(const nCollision::cObjectBase& src) {
    DDON_STUB("rGeometry2::cGeometry::copy")
    /* stub */
}

void rGeometry2::cGeometry::registGeometryByType(u32 GeometryType) {
    if (mFlgAllocateGeometry) {
        if (mpGeometry->mType == GeometryType) {
            mFlgAllocateGeometry = true;
        } else {
            unregistGeometry();
            mpGeometry = static_cast<MtGeomConvex*>(MtCollisionUtil::allocateGeometryFromGeometryType(GeometryType));
            mFlgAllocateGeometry = true;
            evGeometryTypeChange();
        }
    } else {
        unregistGeometry();
        mpGeometry = static_cast<MtGeomConvex*>(MtCollisionUtil::allocateGeometryFromGeometryType(GeometryType));
        mFlgAllocateGeometry = true;
        evGeometryTypeChange();
    }
}

__attribute__((weak)) void rGeometry2::cGeometry::updateAttachGeometry() {
    DDON_STUB("rGeometry2::cGeometry::updateAttachGeometry")
    /* stub */
}

__attribute__((weak)) MtSphere rGeometry2::cGeometry::getAttachGeometryBySphere() {
    DDON_STUB("rGeometry2::cGeometry::getAttachGeometryBySphere")
    __builtin_unreachable();
}

__attribute__((weak)) void rGeometry2::cGeometry::setAttachGeometryBySphere(const MtSphere& sphere) {
    DDON_STUB("rGeometry2::cGeometry::setAttachGeometryBySphere")
    /* stub */
}

__attribute__((weak)) MtCapsule rGeometry2::cGeometry::getAttachGeometryByCapsule() {
    DDON_STUB("rGeometry2::cGeometry::getAttachGeometryByCapsule")
    __builtin_unreachable();
}

__attribute__((weak)) void rGeometry2::cGeometry::setAttachGeometryByCapsule(const MtCapsule& capsule) {
    DDON_STUB("rGeometry2::cGeometry::setAttachGeometryByCapsule")
    /* stub */
}

__attribute__((weak)) MtOBB rGeometry2::cGeometry::getAttachGeometryByOBB() {
    DDON_STUB("rGeometry2::cGeometry::getAttachGeometryByOBB")
    __builtin_unreachable();
}

__attribute__((weak)) void rGeometry2::cGeometry::setAttachGeometryByOBB(const MtOBB& obb) {
    DDON_STUB("rGeometry2::cGeometry::setAttachGeometryByOBB")
    /* stub */
}

__attribute__((weak)) MtCylinder rGeometry2::cGeometry::getAttachGeometryByCylinder() {
    DDON_STUB("rGeometry2::cGeometry::getAttachGeometryByCylinder")
    __builtin_unreachable();
}

__attribute__((weak)) void rGeometry2::cGeometry::setAttachGeometryByCylinder(const MtCylinder& cylinder) {
    DDON_STUB("rGeometry2::cGeometry::setAttachGeometryByCylinder")
    /* stub */
}

__attribute__((weak)) MtCapsule rGeometry2::cGeometry::getAttachGeometryByLineSweptSphere() {
    DDON_STUB("rGeometry2::cGeometry::getAttachGeometryByLineSweptSphere")
    __builtin_unreachable();
}

__attribute__((weak)) void rGeometry2::cGeometry::setAttachGeometryByLineSweptSphere(const MtCapsule& capsule) {
    DDON_STUB("rGeometry2::cGeometry::setAttachGeometryByLineSweptSphere")
    /* stub */
}

__attribute__((weak)) MtSphere rGeometry2::cGeometry::getAttachGeometryByLineSweptSpherePos1Sphere() {
    DDON_STUB("rGeometry2::cGeometry::getAttachGeometryByLineSweptSpherePos1Sphere")
    __builtin_unreachable();
}

__attribute__((weak)) void rGeometry2::cGeometry::setAttachGeometryByLineSweptSpherePos1Sphere(const MtSphere& sphere) {
    MtCapsule SetCapsule;
    SetCapsule.p0 = MtVector3(sphere.pos.x, sphere.pos.y, sphere.pos.z);
    SetCapsule.p1 = MtVector3(sphere.pos.x, sphere.pos.y, sphere.pos.z);
    SetCapsule.r = sphere.r;
    setAttachGeometryByLineSweptSphere(SetCapsule);
}

__attribute__((weak)) MtMatrix rGeometry2::cGeometry::getAttachMatrix(u8 JointIndex) {
    DDON_STUB("rGeometry2::cGeometry::getAttachMatrix")
    __builtin_unreachable();
}

inline rGeometry2::cGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGeometry2::cGeometry::MyDTI rGeometry2::cGeometry::DTI("rGeometry2::cGeometry", &::nCollision::cGeometry::DTI, 112ul, 0u, 0u);

MtObject* rGeometry2::cGeometry::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) rGeometry2::cGeometry;
}

