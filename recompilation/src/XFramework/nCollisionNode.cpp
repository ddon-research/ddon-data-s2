// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nCollisionNode.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomCylinder.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomLineSweptSphere.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cDynamicBVHCollision.h"
#include "../generated/shared/nCollisionDefine.h"
#include "rConvexHull.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
namespace nCollision { MtObject* copyObject(MtObject* pSrcObj, MtObject* pDestObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute); }
using u32 = unsigned int;
namespace nCollision { MtObject* createCloneObject(MtObject* pSrcObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute); }

MtObject* nCollision::cMotionSequenceSupport::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cMotionSequenceSupport;
}

nCollision::cMotionSequenceSupport::~cMotionSequenceSupport() {
}

void nCollision::cMotionSequenceSupport::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mFlgActive", &mFlgActive, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Rule", &mBitCheckRule, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "MotionListNo", &mTargetMotionListIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SequencePageNo", &mTargetMotionSequencePageNo, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetSequenceBit[Hex]", &mTargetSequenceBit, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetSequenceBit[Bit]", &mTargetSequenceBit, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mNowSequenceBit", &mNowSequenceBit, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetBeforeMotionNo", &mTargetBeforeMotionNo, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTargetBeforeMotionFrame", &mTargetBeforeMotionFrame, 2u, 0u);
}

MtObject* nCollision::cObjectBase::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cObjectBase;
}

nCollision::cObjectBase::~cObjectBase() {
}

void nCollision::cObjectBase::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "Active", &mFlgActive, 0u, 0u);
}

bool nCollision::cObjectBase::load(MtDataReader& r, MtStream& in) {
    u32 t0 = r.mSeekPt;
    u32 t1 = r.mBufsiz;
    if (t0 >= t1) {
        if (r.refill()) {
            u32 t3 = r.mSeekPt;
            u8* t4 = r.mBuffer;
            u8 t5 = t4[r.mSeekPt];
            r.mSeekPt = t3 + 1u;
            mFlgActive = t5 != 0;
            return true;
        } else {
            mFlgActive = false;
            return true;
        }
    } else {
        u8* t4 = r.mBuffer;
        u8 t5 = t4[r.mSeekPt];
        r.mSeekPt = t0 + 1u;
        mFlgActive = t5 != 0;
        return true;
    }
}

bool nCollision::cObjectBase::save(MtDataWriter& w, MtStream& out) {
    bool t0 = mFlgActive;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    return true;
}

void nCollision::cObjectBase::move() {
}

void nCollision::cObjectBase::copy(const nCollision::cObjectBase& src) {
    mFlgActive = src.mFlgActive;
}

bool nCollision::cObjectBase::isActive() const {
    return mFlgActive;
}

void nCollision::cObjectBase::setActive(bool FlgSetActive) {
    mFlgActive = FlgSetActive;
}

bool nCollision::cObjectBase::isDisp() const {
    return false;
}

void nCollision::cObjectBase::setDisp(bool FlgDisp) {
}

MtObject* nCollision::cGeometry::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cGeometry;
}

nCollision::cGeometry::cGeometry() {
    mpGeometry = nullptr;
    mFlgAllocateGeometry = false;
    mGeometryBoundingAABB = MtAABB::Zero;
}

nCollision::cGeometry::~cGeometry() {
    if (mFlgAllocateGeometry) {
        if (mpGeometry != nullptr) {
            delete mpGeometry;
            mpGeometry = nullptr;
        }
    } else {
        mpGeometry = nullptr;
    }
    mFlgAllocateGeometry = false;
}

void nCollision::cGeometry::unregistGeometry() {
    if (mFlgAllocateGeometry) {
        if (mpGeometry != nullptr) {
            delete mpGeometry;
            mpGeometry = nullptr;
        }
    } else {
        mpGeometry = nullptr;
    }
    mFlgAllocateGeometry = false;
}

void nCollision::cGeometry::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::getGeometryType), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::registGeometryByType), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "Active", &mFlgActive, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "LocalAllocate", &mFlgAllocateGeometry, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "GeometryAABB", &mGeometryBoundingAABB, 8192u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_CLASSREF, "Geometry", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::getRegistGeometry), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::registGeometryForUI), 132u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 nCollision::cGeometry::getGeometryType() const {
    if (mpGeometry != nullptr) {
        return mpGeometry->mType;
    } else {
        return 0;
    }
}

MtGeomConvex* nCollision::cGeometry::getRegistGeometry() {
    return mpGeometry;
}

void nCollision::cGeometry::registGeometryForUI(MtGeomConvex* pRegistGeomConvex) {
    if (mFlgAllocateGeometry) {
        if (pRegistGeomConvex != nullptr) {
            mpGeometry = pRegistGeomConvex;
            mFlgAllocateGeometry = true;
        }
    }
}

bool nCollision::cGeometry::load(MtDataReader& r, MtStream& in) {
    mFlgActive = r.readU8() != 0;
    if (mpGeometry != nullptr) {
        delete mpGeometry;
        mpGeometry = nullptr;
    }
    const u32 DtiID = r.readU32();
    if (DtiID != 0) {
        const MtDTI* pGeometryDti = MtDTI::from(DtiID);
        if (pGeometryDti == nullptr) {
            return false;
        }
        mpGeometry = static_cast<MtGeomConvex*>(pGeometryDti->newInstance());
        mpGeometry->load(r);
    }
    mFlgAllocateGeometry = true;
    r.read(&mGeometryBoundingAABB, sizeof(mGeometryBoundingAABB));
    evGeometryTypeChange();
    return true;
}

bool nCollision::cGeometry::save(MtDataWriter& w, MtStream& out) {
    w.writeU8(mFlgActive);
    updateBoundingAABB();
    if (mpGeometry) {
        w.writeU32(mpGeometry->getDTI().getID());
        mpGeometry->save(w);
    } else {
        w.writeU32(0);
    }
    w.write(&mGeometryBoundingAABB, sizeof(mGeometryBoundingAABB));
    return true;
}

void nCollision::cGeometry::move() {
    if (!mFlgActive) {
        return;
    }
    updateBoundingAABB();
}

void nCollision::cGeometry::copy(const nCollision::cObjectBase& src) {
    const MtDTI& t0 = src.getDTI();
    MT_CTSTR v0_1 = ::nCollision::cGeometry::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            mFlgActive = src.mFlgActive;
            const nCollision::cGeometry& MySrc = static_cast<const nCollision::cGeometry&>(src);
            registGeometry(MySrc.mpGeometry, MySrc.mFlgAllocateGeometry);
            mGeometryBoundingAABB.minpos.x = MySrc.mGeometryBoundingAABB.minpos.x;
            mGeometryBoundingAABB.minpos.y = MySrc.mGeometryBoundingAABB.minpos.y;
            mGeometryBoundingAABB.minpos.z = MySrc.mGeometryBoundingAABB.minpos.z;
            mGeometryBoundingAABB.minpos.pad_ = 0.0f;
            mGeometryBoundingAABB.maxpos.x = MySrc.mGeometryBoundingAABB.maxpos.x;
            mGeometryBoundingAABB.maxpos.y = MySrc.mGeometryBoundingAABB.maxpos.y;
            mGeometryBoundingAABB.maxpos.z = MySrc.mGeometryBoundingAABB.maxpos.z;
            mGeometryBoundingAABB.maxpos.pad_ = 0.0f;
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

void nCollision::cGeometry::registGeometry(MtGeomConvex* pRegistGeomConvex, bool FlgAllocateLocal) {
    if (pRegistGeomConvex == nullptr) {
        unregistGeometry();
        return;
    }
    if (!FlgAllocateLocal) {
        unregistGeometry();
        mpGeometry = pRegistGeomConvex;
        mFlgAllocateGeometry = false;
        return;
    }
    if (!mFlgAllocateGeometry || mpGeometry->getType() != pRegistGeomConvex->getType()) {
        unregistGeometry();
        mpGeometry = static_cast<MtGeomConvex*>(pRegistGeomConvex->getDTI().newInstance());
        mpGeometry->copy(*pRegistGeomConvex);
        evGeometryTypeChange();
    } else {
        mpGeometry->copy(*pRegistGeomConvex);
    }
    mFlgAllocateGeometry = true;
}

MtGeomConvex* nCollision::cGeometry::getRegistGeometryConst() const {
    return mpGeometry;
}

__attribute__((weak)) void nCollision::cGeometry::registGeometryByType(u32 GeometryType) {
    DDON_STUB("nCollision::cGeometry::registGeometryByType")
    /* stub */
}

void nCollision::cGeometry::updateBoundingAABB() {
    if (mpGeometry == nullptr) {
        return;
    }
    mpGeometry->getBoundingAABB(mGeometryBoundingAABB);
    mGeometryBoundingAABB -= MtVector3::One;
    mGeometryBoundingAABB += MtVector3::One;
    mGeometryBoundingAABB.minpos = MtCollisionUtil::getVec3Select(mGeometryBoundingAABB.minpos, MtVector3::Zero, MtCollisionUtil::MtVectorU4::SELECT_PATTERN_LLLR);
    mGeometryBoundingAABB.maxpos = MtCollisionUtil::getVec3Select(mGeometryBoundingAABB.maxpos, MtVector3::Zero, MtCollisionUtil::MtVectorU4::SELECT_PATTERN_LLLR);
}

void nCollision::cGeometry::evGeometryTypeChange() {
}

void nCollision::cGeometry::registGeometryByTypeInterface(u32 GeometryType) {
    registGeometryByType(GeometryType);
}

MtObject* nCollision::cGeometryExpansion::MyDTI::newInstance() const {
    return new (16) nCollision::cGeometryExpansion;
}

nCollision::cGeometryExpansion::~cGeometryExpansion() {
    if (mFlgAutoDeleteUserPtr) {
        if (mpUserPtr != nullptr) {
            delete mpUserPtr;
            mpUserPtr = nullptr;
        }
    } else {
        mpUserPtr = nullptr;
    }
}

void nCollision::cGeometryExpansion::createProperty(MtPropertyList& s) {
    this->::nCollision::cGeometry::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Attribute", &mAttribute, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Attribute(Bit)", &mAttribute, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "UserPtrAddr", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryExpansion::getUserPtrAddr), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryExpansion::setDummyU32), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mpUserPtr", &mpUserPtr, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "UserID", &mUserID, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "AutoDelete", &mFlgAutoDeleteUserPtr, 0u, 0u);
}

uintptr nCollision::cGeometryExpansion::getUserPtrAddr() {
    return mpUserPtr != nullptr ? reinterpret_cast<uintptr>(mpUserPtr) : 0;
}

void nCollision::cObjectBase::setDummyU32(u32 num) {
}

bool nCollision::cGeometryExpansion::load(MtDataReader& r, MtStream& in) {
    unregistUserPtr();
    mpUserPtr = nullptr;
    cGeometry::load(r, in);
    mAttribute = r.readU32();
    mUserID = r.readU32();
    mFlgAutoDeleteUserPtr = r.readU8() != 0;
    return loadUserPtr(r, in);
}

bool nCollision::cGeometryExpansion::loadUserPtr(MtDataReader& r, MtStream& in) {
    const u32 UserPtrDtiID = r.readU32();
    if (UserPtrDtiID != 0) {
        const MtDTI* pUserPtrDti = ::MtDTI::from(UserPtrDtiID);
        if (pUserPtrDti != nullptr) {
            if ((mpUserPtr = pUserPtrDti->newInstance()) != nullptr) {
                r.flush();
                MtSerializer sz(65536);
                MtObject* t0 = sz.deserializeBinary(in, static_cast<u16>(1), mpUserPtr, ::MtSerializer::MODE_STATE);
                return t0 != nullptr;
            }
        }
        return false;
    } else {
        return true;
    }
}

bool nCollision::cGeometryExpansion::save(MtDataWriter& w, MtStream& out) {
    nCollision::cGeometry::save(w, out);
    w.writeU32(mAttribute);
    w.writeU32(mUserID);
    w.writeU8(mFlgAutoDeleteUserPtr);
    if (mpUserPtr) {
        w.writeU32(mpUserPtr->getDTI().getID());
        w.flush();
        MtSerializer sz(0x10000);
        sz.serializeBinary(out, 1, mpUserPtr, MtSerializer::MODE_STATE, nullptr);
    } else {
        w.writeU32(0);
    }
    return true;
}

void nCollision::cGeometryExpansion::move() {
    if (!mFlgActive) {
        return;
    }
    updateBoundingAABB();
}

void nCollision::cGeometryExpansion::copy(const nCollision::cObjectBase& src) {
    const MtDTI& t0 = src.getDTI();
    MT_CTSTR v0_1 = ::nCollision::cGeometryExpansion::DTI.mName;
    const MtDTI* v0_0 = &t0;
    const MtDTI* v2_0;
    MT_CTSTR v2_1;
    for (;;) {
        if (v0_1 != v0_0->mName) {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                return;
            }
        } else {
            const MtDTI& t1 = src.getDTI();
            v2_1 = ::nCollision::cGeometry::DTI.mName;
            v2_0 = &t1;
            break;
        }
    }
    for (;;) {
        if (v2_1 != v2_0->mName) {
            if (v2_0->mpParent != nullptr) {
                v2_0 = v2_0->mpParent;
            } else {
                break;
            }
        } else {
            mFlgActive = src.mFlgActive;
            const nCollision::cGeometryExpansion& MySrc = static_cast<const nCollision::cGeometryExpansion&>(src);
            registGeometry(MySrc.mpGeometry, MySrc.mFlgAllocateGeometry);
            mGeometryBoundingAABB.minpos.x = MySrc.mGeometryBoundingAABB.minpos.x;
            mGeometryBoundingAABB.minpos.y = MySrc.mGeometryBoundingAABB.minpos.y;
            mGeometryBoundingAABB.minpos.z = MySrc.mGeometryBoundingAABB.minpos.z;
            mGeometryBoundingAABB.minpos.pad_ = 0.0f;
            mGeometryBoundingAABB.maxpos.x = MySrc.mGeometryBoundingAABB.maxpos.x;
            mGeometryBoundingAABB.maxpos.y = MySrc.mGeometryBoundingAABB.maxpos.y;
            mGeometryBoundingAABB.maxpos.z = MySrc.mGeometryBoundingAABB.maxpos.z;
            mGeometryBoundingAABB.maxpos.pad_ = 0.0f;
            break;
        }
    }
    const nCollision::cGeometryExpansion& MySrc = static_cast<const nCollision::cGeometryExpansion&>(src);
    mAttribute = MySrc.mAttribute;
    mUserID = MySrc.mUserID;
    mpUserPtr = MySrc.mpUserPtr;
}

void nCollision::cGeometryExpansion::setUserPtr(MtObject* pNewUserPtr) {
    if (pNewUserPtr == mpUserPtr) {
        return;
    }
    if (mFlgAutoDeleteUserPtr) {
        if (mpUserPtr != nullptr) {
            delete mpUserPtr;
            mpUserPtr = nullptr;
        }
    } else {
        mpUserPtr = nullptr;
    }
    mpUserPtr = pNewUserPtr;
}

MtObject* nCollision::cGeometryJoint::MyDTI::newInstance() const {
    return new (16) nCollision::cGeometryJoint;
}

nCollision::cGeometryJoint::~cGeometryJoint() {
    if (mpAttachGeometry != nullptr) {
        delete mpAttachGeometry;
        mpAttachGeometry = nullptr;
    }
    if (mpFreeObject != nullptr) {
        delete mpFreeObject;
        mpFreeObject = nullptr;
    }
}

void nCollision::cGeometryJoint::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "ID ", &mUniqueID, ::MtProperty::ATTR_READONLY, 0u);
    if ((mFlgAllocateGeometry && mpGeometry != nullptr) || (!mFlgAllocateGeometry && mpGeometry == nullptr)) {
        s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::getGeometryType), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::registGeometryByTypeInterface), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    } else {
        s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "Type", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::getGeometryType), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometry::registGeometryByTypeInterface), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE | ::MtProperty::ATTR_READONLY, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    }
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U8, "mAttachMode", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachMode), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachMode), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mJointNo", mJointNo, ::MtProperty::ATTR_ARRAY, 2u);
    
    if (mpGeometry != nullptr) {
        MtGeometry* pGeometry = mpGeometry;
        switch (pGeometry->getType()) {
            case MtGeometry::TYPE_SPHERE:
                s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_SPHERE, "WorldGeometry[Sphere]", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachGeometryBySphere), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachGeometryBySphere), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
                break;
            case MtGeometry::TYPE_CAPSULE:
                s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_CAPSULE, "WorldGeometry[Capsule]", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachGeometryByCapsule), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachGeometryByCapsule), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
                break;
            case MtGeometry::TYPE_OBB:
                s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_OBB, "WorldGeometry[OBB]", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachGeometryByOBB), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachGeometryByOBB), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
                break;
            case MtGeometry::TYPE_CYLINDER:
                s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_CYLINDER, "WorldGeometry[Cylinder]", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachGeometryByCylinder), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachGeometryByCylinder), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
                break;
            case MtGeometry::TYPE_LINESWEPTSPHERE:
                s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_SPHERE, "WorldGeometry[SweptSphere]", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachGeometryByLineSweptSpherePos1Sphere), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachGeometryByLineSweptSpherePos1Sphere), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
                break;
            default:
                break;
        }
    }
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_VECTOR3, "WorldCenter", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getWorldCenter), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setWorldCenter), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE | ::MtProperty::ATTR_NOBINARY, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    
    s << ::MtProperty(static_cast<MtObject*>(this), "Free0", &mFreeParam[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free1", &mFreeParam[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free2", &mFreeParam[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free3", &mFreeParam[3], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpFreeObject", &mpFreeObject, 0u, 0u);
    
    nCollision::cGeometry::createProperty(s);
    MtProperty* pProp = s.find("Geometry");
    if (pProp != nullptr) {
        u16 attr = pProp->getAttr();
        if (attr & ::MtProperty::ATTR_EXPAND) {
            pProp->setAttr(attr ^ ::MtProperty::ATTR_EXPAND);
        }
    }
    
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U8, "mAttachModeIO", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachMode), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachMode), ::MtProperty::ATTR_DYNAMIC, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mpAttachGeometry", reinterpret_cast<MtObject**>(&mpAttachGeometry), ::MtProperty::ATTR_NOSERIALIZE, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBeforeAttachPos0", &mBeforeAttachPos0, ::MtProperty::ATTR_NOBINARY, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U8, "Attach", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::getAttachMode), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJoint::setAttachMode), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_NOSERIALIZE, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "Joint0", &mJointNo[JOINT_0], ::MtProperty::ATTR_NOSERIALIZE, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Joint1", &mJointNo[JOINT_1], ::MtProperty::ATTR_NOSERIALIZE, 0u);
    if (mpFreeObject != nullptr) {
        MtPropertyList s2;
        mpFreeObject->createProperty(s2);
        for (MtProperty* pProp = s2.begin(); pProp != nullptr; pProp = pProp->getNext()) {
            pProp->setAttr(pProp->getAttr() | ::MtProperty::ATTR_NOBINARY | ::MtProperty::ATTR_NOSERIALIZE);
            s << *pProp;
        }
    }
}

u8 nCollision::cGeometryJoint::getAttachMode() const {
    return mAttachMode;
}

void nCollision::cGeometryJoint::setAttachMode(u8 NewAttachMode) {
    mAttachMode = NewAttachMode;
}

MtSphere nCollision::cGeometryJoint::getAttachGeometryBySphere() {
    MtSphere ret;
    if (mpGeometry == nullptr) {
        ret = MtSphere(MtVector3::Zero, 0.1f);
        return ret;
    }
    if (mpGeometry->mType != MtGeometry::TYPE_SPHERE) {
        ret = MtSphere(MtVector3::Zero, 1.0f);
        return ret;
    }
    const MtSphere& ConvexOrg = static_cast<MtGeomSphere*>(mpGeometry)->mSphere;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix = getAttachMatrixByAttachJointNo(JOINT_0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        default:
            ret.pos = ConvexOrg.getPos().transform(AttachMatrix);
            break;
        case ATTACH_TYPE_JOINT_POS:
            ret.pos = ConvexOrg.getPos() + MtVector3(AttachMatrix.m[3]);
            break;
        case ATTACH_TYPE_JOINT_FIX:
            ret.pos = AttachMatrix.m[3];
            break;
    }
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    return ret;
}

void nCollision::cGeometryJoint::setAttachGeometryBySphere(const MtSphere& sphere) {
    if (mpGeometry->mType != MtGeometry::TYPE_SPHERE) {
        return;
    }
    MtSphere& ConvexOrg = static_cast<MtGeomSphere*>(mpGeometry)->mSphere;
    if (mpAttachModel == nullptr) {
        ConvexOrg = sphere;
        return;
    }
    const MtMatrix AttachMatrix = getAttachMatrixByAttachJointNo(JOINT_0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_JOINT_FIX:
            ConvexOrg.pos = MtVector3::Zero;
            break;
        case ATTACH_TYPE_JOINT_POS: {
            const MtVector3 AttachPos(AttachMatrix.m[3]);
            ConvexOrg.pos = MtVector3(sphere.pos.x - AttachPos.x, sphere.pos.y - AttachPos.y, sphere.pos.z - AttachPos.z);
            break;
        }
        default: {
            const MtMatrix InvMatrix = AttachMatrix.inverse();
            ConvexOrg.pos = sphere.getPos().transform(InvMatrix);
            break;
        }
    }
    ConvexOrg.r = mFlgEnableScale ? sphere.r / AttachScale : sphere.r;
}

MtCapsule nCollision::cGeometryJoint::getAttachGeometryByCapsule() {
    MtCapsule ret;
    if (mpGeometry == nullptr) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 0.1f);
        return ret;
    }
    if (mpGeometry->mType != MtGeometry::TYPE_CAPSULE) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 1.0f);
        return ret;
    }
    const MtCapsule& ConvexOrg = static_cast<MtGeomCapsule*>(mpGeometry)->mCapsule;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix0 = getAttachMatrixByAttachJointNo(JOINT_0);
    const MtMatrix AttachMatrix1 = getAttachMatrixByAttachJointNo(JOINT_1);
    const f32 AttachScale = getAttachScaleMaxElement();
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    switch (mAttachMode) {
    case ATTACH_TYPE_NULL:
    case ATTACH_TYPE_JOINT_LOCAL:
        ret.p0 = ConvexOrg.p0.transform(AttachMatrix0);
        ret.p1 = ConvexOrg.p1.transform(AttachMatrix1);
        break;
    case ATTACH_TYPE_JOINT_POS:
        ret.p0 = ConvexOrg.p0 + MtVector3(AttachMatrix0.m[3]);
        ret.p1 = ConvexOrg.p1 + MtVector3(AttachMatrix1.m[3]);
        break;
    case ATTACH_TYPE_JOINT_FIX:
        ret.p0 = AttachMatrix0.m[3];
        ret.p1 = AttachMatrix1.m[3];
        break;
    case ATTACH_TYPE_JOINT_FIT: {
        const MtVector3 axis = AttachMatrix1.m[3] - AttachMatrix0.m[3];
        const MtVector3 axisN = axis.normalize();
        const MtVector3 axisR = axisN * ret.r;
        ret.p0.x = AttachMatrix0.m[3].x + axisR.x;
        ret.p0.y = AttachMatrix0.m[3].y + axisR.y;
        ret.p0.z = AttachMatrix0.m[3].z + axisR.z;
        ret.p1.x = AttachMatrix1.m[3].x - axisR.x;
        ret.p1.y = AttachMatrix1.m[3].y - axisR.y;
        ret.p1.z = AttachMatrix1.m[3].z - axisR.z;
        const MtVector3 AfterAxis = ret.p1 - ret.p0;
        const MtVector3 AfterAxisN = AfterAxis.normalize();
        if (axisN.innerProduct(AfterAxisN) < 0.0f) {
            ret.p0.x = AttachMatrix0.m[3].x + axis.x * 0.5f - axisN.x;
            ret.p0.y = AttachMatrix0.m[3].y + axis.y * 0.5f - axisN.y;
            ret.p0.z = AttachMatrix0.m[3].z + axis.z * 0.5f - axisN.z;
            ret.p1.x = AttachMatrix1.m[3].x - axis.x * 0.5f + axisN.x;
            ret.p1.y = AttachMatrix1.m[3].y - axis.y * 0.5f + axisN.y;
            ret.p1.z = AttachMatrix1.m[3].z - axis.z * 0.5f + axisN.z;
        }
        break;
    }
    }
    return ret;
}

void nCollision::cGeometryJoint::setAttachGeometryByCapsule(const MtCapsule& capsule) {
    if (mpGeometry->mType != MtGeometry::TYPE_CAPSULE) {
        return;
    }
    MtCapsule& ConvexOrg = static_cast<MtGeomCapsule*>(mpGeometry)->mCapsule;
    if (mpAttachModel == nullptr) {
        ConvexOrg = capsule;
        return;
    }
    const MtMatrix AttachMatrix0 = getAttachMatrixByAttachJointNo(JOINT_0);
    const MtMatrix AttachMatrix1 = getAttachMatrixByAttachJointNo(JOINT_1);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ConvexOrg.p0 = capsule.p0.transform(AttachMatrix0.inverse());
            ConvexOrg.p1 = capsule.p1.transform(AttachMatrix1.inverse());
            break;
        case ATTACH_TYPE_JOINT_POS:
            ConvexOrg.p0 = capsule.p0 - MtVector3(AttachMatrix0.m[3]);
            ConvexOrg.p1 = capsule.p1 - MtVector3(AttachMatrix1.m[3]);
            break;
        case ATTACH_TYPE_JOINT_FIX:
        case ATTACH_TYPE_JOINT_FIT:
            ConvexOrg.p0 = MtVector3::Zero;
            ConvexOrg.p1 = MtVector3::Zero;
            break;
    }
    ConvexOrg.r = mFlgEnableScale ? capsule.r / AttachScale : capsule.r;
}

MtOBB nCollision::cGeometryJoint::getAttachGeometryByOBB() {
    MtOBB ret;
    if (mpGeometry == nullptr) {
        ret = MtOBB(MtVector3(0.1f), MtMatrix::Identity);
        return ret;
    }
    if (mpGeometry->mType != MtGeometry::TYPE_OBB) {
        ret = MtOBB(MtVector3::One, MtMatrix::Identity);
        return ret;
    }
    const MtOBB& ConvexOrg = static_cast<MtGeomOBB*>(mpGeometry)->mOBB;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix = getAttachMatrixByAttachJointNo(JOINT_0);
    const MtVector3 AttachScale = mpAttachModel && mFlgEnableScale ? mpAttachModel->mScale : MtVector3::One;
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ret.coord = ConvexOrg.coord * AttachMatrix;
            break;
        case ATTACH_TYPE_JOINT_POS:
            ret.coord = ConvexOrg.coord;
            ret.coord.m[3] = ConvexOrg.coord.m[3] + AttachMatrix.m[3];
            ret.coord.m[3].w = 1.0f;
            break;
        case ATTACH_TYPE_JOINT_FIX:
            ret.coord.m[3] = AttachMatrix.m[3];
            break;
    }
    ret.extent = mFlgEnableScale ? AttachScale * ConvexOrg.extent : ConvexOrg.extent;
    return ret;
}

void nCollision::cGeometryJoint::setAttachGeometryByOBB(const MtOBB& obb) {
    if (mpGeometry->mType != MtGeometry::TYPE_OBB) {
        return;
    }
    MtOBB& ConvexOrg = static_cast<MtGeomOBB*>(mpGeometry)->mOBB;
    if (mpAttachModel == nullptr) {
        ConvexOrg = obb;
    } else {
    const MtMatrix AttachMatrix = getAttachMatrix(mJointNo[0]);
    const MtVector3 AttachScale = mpAttachModel != nullptr && mFlgEnableScale ? MtVector3(mpAttachModel->getScale()) : MtVector3(MtVector3::One);
    switch (mAttachMode) {
    case ATTACH_TYPE_NULL:
    case ATTACH_TYPE_JOINT_LOCAL:
        ConvexOrg.coord = obb.coord * AttachMatrix.inverse();
        break;
    case ATTACH_TYPE_JOINT_POS:
        ConvexOrg.coord = obb.coord;
        ConvexOrg.coord.m[3] = obb.coord.m[3] - AttachMatrix.m[3];
        ConvexOrg.coord.m[3].w = 1.0f;
        break;
    case ATTACH_TYPE_JOINT_FIX:
        ConvexOrg.coord.m[3] = MtMatrix::Identity.m[3];
        break;
    }
    ConvexOrg.extent = mFlgEnableScale ? obb.extent * AttachScale : obb.extent;
    }
}

MtCylinder nCollision::cGeometryJoint::getAttachGeometryByCylinder() {
    MtCylinder ret;
    if (mpGeometry == nullptr) {
        ret = MtCylinder(MtVector3::Zero, MtVector3::One, 0.1f);
        return ret;
    }
    if (mpGeometry->mType != MtGeometry::TYPE_CYLINDER) {
        ret = MtCylinder(MtVector3::Zero, MtVector3::One, 1.0f);
        return ret;
    }
    const MtCylinder& ConvexOrg = static_cast<MtGeomCylinder*>(mpGeometry)->mCylinder;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix0 = getAttachMatrixByAttachJointNo(JOINT_0);
    const MtMatrix AttachMatrix1 = getAttachMatrixByAttachJointNo(JOINT_0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ret.p0 = ConvexOrg.p0.transform(AttachMatrix0);
            ret.p1 = ConvexOrg.p1.transform(AttachMatrix1);
            break;
        case ATTACH_TYPE_JOINT_POS:
            ret.p0 = ConvexOrg.p0 + MtVector3(AttachMatrix0.m[3]);
            ret.p1 = ConvexOrg.p1 + MtVector3(AttachMatrix1.m[3]);
            break;
        case ATTACH_TYPE_JOINT_FIX:
            ret.p0 = AttachMatrix0.m[3];
            ret.p1 = AttachMatrix1.m[3];
            break;
    }
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    return ret;
}

void nCollision::cGeometryJoint::setAttachGeometryByCylinder(const MtCylinder& cylinder) {
    if (mpGeometry->mType != MtGeometry::TYPE_CYLINDER) {
        return;
    }
    MtCylinder& ConvexOrg = static_cast<MtGeomCylinder*>(mpGeometry)->mCylinder;
    if (mpAttachModel == nullptr) {
        ConvexOrg = cylinder;
        return;
    }
    const MtMatrix AttachMatrix = getAttachMatrixByAttachJointNo(JOINT_0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ConvexOrg.p0 = cylinder.p0.transform(AttachMatrix.inverse());
            ConvexOrg.p1 = cylinder.p1.transform(AttachMatrix.inverse());
            break;
        case ATTACH_TYPE_JOINT_POS:
            ConvexOrg.p0 = cylinder.p0 - MtVector3(AttachMatrix.m[3]);
            ConvexOrg.p1 = cylinder.p1 - MtVector3(AttachMatrix.m[3]);
            break;
        case ATTACH_TYPE_JOINT_FIX:
            ConvexOrg.p0 = MtVector3::Zero;
            ConvexOrg.p1 = MtVector3::Zero;
            break;
    }
    ConvexOrg.r = mFlgEnableScale ? cylinder.r / AttachScale : cylinder.r;
}

MtSphere nCollision::cGeometryJoint::getAttachGeometryByLineSweptSpherePos1Sphere() {
    MtCapsule SweptCapsule = getAttachGeometryByLineSweptSphere();
    return SweptCapsule.getSpherePoint1();
}

void nCollision::cGeometryJoint::setAttachGeometryByLineSweptSpherePos1Sphere(const MtSphere& sphere) {
    MtCapsule SetCapsule;
    SetCapsule.p0 = MtVector3(sphere.pos.x, sphere.pos.y, sphere.pos.z);
    SetCapsule.p1 = MtVector3(sphere.pos.x, sphere.pos.y, sphere.pos.z);
    SetCapsule.r = sphere.r;
    setAttachGeometryByLineSweptSphere(SetCapsule);
}

MtVector3 nCollision::cGeometryJoint::getWorldCenter() const {
    MtSphere s;
    if (mpAttachGeometry != nullptr) {
        mpAttachGeometry->getBoundingSphere(s);
        MtVector3 t0;
        t0.x = s.pos.x;
        t0.y = s.pos.y;
        t0.z = s.pos.z;
        t0.pad_ = 0.0f;
        return t0;
    }
    return MtVector3(MtVector3::Zero);
}

void nCollision::cGeometryJoint::setWorldCenter(const MtVector3& pos) {
    if (mpGeometry == nullptr) {
        return;
    }
    
    MtSphere s;
    mpAttachGeometry->getBoundingSphere(s);
    const MtVector3 MoveVector = pos - s.getPos();
    MtGeometry* pGeometry = mpGeometry;
    switch (pGeometry->getType()) {
        case MtGeometry::TYPE_SPHERE: {
            const MtSphere MovedSphere = static_cast<MtGeomSphere*>(pGeometry)->mSphere + MoveVector;
            setAttachGeometryBySphere(MovedSphere);
            break;
        }
        case MtGeometry::TYPE_CAPSULE: {
            const MtCapsule MovedCapsule = static_cast<MtGeomCapsule*>(pGeometry)->mCapsule + MoveVector;
            setAttachGeometryByCapsule(MovedCapsule);
            break;
        }
        case MtGeometry::TYPE_OBB: {
            const MtOBB MovedOBB = static_cast<MtGeomOBB*>(pGeometry)->mOBB + MoveVector;
            setAttachGeometryByOBB(MovedOBB);
            break;
        }
        case MtGeometry::TYPE_CYLINDER: {
            const MtCylinder MovedCylinder = static_cast<MtGeomCylinder*>(pGeometry)->mCylinder + MoveVector;
            setAttachGeometryByCylinder(MovedCylinder);
            break;
        }
        case MtGeometry::TYPE_LINESWEPTSPHERE: {
            const MtCapsule MovedLineSweptSphere = static_cast<MtGeomLineSweptSphere*>(pGeometry)->mCapsule + MoveVector;
            setAttachGeometryByLineSweptSphere(MovedLineSweptSphere);
            break;
        }
        default:
            break;
    }
}

void nCollision::cGeometryJoint::move() {
    if (!mFlgActive | (mpGeometry == nullptr)) {
        return;
    }
    updateAttachGeometry();
    updateBoundingAABB();
}

void nCollision::cGeometryJoint::updateAttachGeometry() {
    if (mpGeometry == nullptr) {
        return;
    }
    if (!isActive()) {
        return;
    }
    switch (static_cast<s32>(mpGeometry->mType)) {
    case MtGeometry::TYPE_SPHERE: {
        MtGeomSphere* pWork = static_cast<MtGeomSphere*>(mpAttachGeometry);
        pWork->mSphere = getAttachGeometryBySphere();
        break;
    }
    case MtGeometry::TYPE_CAPSULE: {
        MtGeomCapsule* pWork = static_cast<MtGeomCapsule*>(mpAttachGeometry);
        pWork->mCapsule = getAttachGeometryByCapsule();
        break;
    }
    case MtGeometry::TYPE_OBB: {
        MtGeomOBB* pWork = static_cast<MtGeomOBB*>(mpAttachGeometry);
        pWork->mOBB = getAttachGeometryByOBB();
        break;
    }
    case MtGeometry::TYPE_CYLINDER: {
        MtGeomCylinder* pWork = static_cast<MtGeomCylinder*>(mpAttachGeometry);
        pWork->mCylinder = getAttachGeometryByCylinder();
        break;
    }
    case MtGeometry::TYPE_LINESWEPTSPHERE: {
        MtGeomLineSweptSphere* pWork = static_cast<MtGeomLineSweptSphere*>(mpAttachGeometry);
        mBeforeAttachPos0 = pWork->mCapsule.p1;
        pWork->mCapsule = getAttachGeometryByLineSweptSphere();
        break;
    }
    default:
        mpAttachGeometry->copy(*mpGeometry);
        cGeometry::updateBoundingAABB();
        break;
    }
}

bool nCollision::cGeometryJoint::isActive() const {
    return mFlgActive;
}

void nCollision::cGeometryJoint::setActive(bool FlgSetActive) {
    if (!isActive()) {
        if (!!FlgSetActive) {
            updateAttachGeometry();
        }
    }
    mFlgActive = FlgSetActive;
}

void nCollision::cGeometryJoint::updateBoundingAABB() {
    switch (static_cast<s32>(mpGeometry->getType())) {
    case MtGeometry::TYPE_SPHERE:
        getAttachGeometryBySphere().getBoundingAABB(mGeometryBoundingAABB);
        break;
    case MtGeometry::TYPE_CAPSULE:
        getAttachGeometryByCapsule().getBoundingAABB(mGeometryBoundingAABB);
        break;
    case MtGeometry::TYPE_OBB:
        getAttachGeometryByOBB().getBoundingAABB(mGeometryBoundingAABB);
        break;
    case MtGeometry::TYPE_CYLINDER:
        getAttachGeometryByCylinder().getBoundingAABB(mGeometryBoundingAABB);
        break;
    case MtGeometry::TYPE_LINESWEPTSPHERE:
        getAttachGeometryByLineSweptSphere().getBoundingAABB(mGeometryBoundingAABB);
        break;
    default:
        cGeometry::updateBoundingAABB();
        break;
    }
}

MtCapsule nCollision::cGeometryJoint::getAttachGeometryByLineSweptSphere() {
    MtCapsule ret;
    if (mpGeometry == nullptr) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 0.1f);
        return ret;
    }
    if (mpGeometry->mType != MtGeometry::TYPE_LINESWEPTSPHERE) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 1.0f);
        return ret;
    }
    const MtCapsule& ConvexOrg = static_cast<MtGeomLineSweptSphere*>(mpGeometry)->mCapsule;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix0 = getAttachMatrixByAttachJointNo(JOINT_0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ret.p0 = mBeforeAttachPos0;
            ret.p1 = ConvexOrg.p1.transform(AttachMatrix0);
            break;
        case ATTACH_TYPE_JOINT_POS:
            ret.p0 = mBeforeAttachPos0;
            ret.p1 = ConvexOrg.p1 + MtVector3(AttachMatrix0.m[3]);
            break;
        case ATTACH_TYPE_JOINT_FIX:
            ret.p0 = mBeforeAttachPos0;
            ret.p1 = AttachMatrix0.m[3];
            break;
    }
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    return ret;
}

void nCollision::cGeometryJoint::evGeometryTypeChange() {
    if (mpAttachGeometry != nullptr) {
        delete mpAttachGeometry;
        mpAttachGeometry = nullptr;
    }
    MtGeomConvex* pParentGeometry = mpGeometry;
    if (pParentGeometry != nullptr) {
        mpAttachGeometry = static_cast<MtGeomConvex*>(pParentGeometry->getDTI().newInstance());
        mpAttachGeometry->copy(*pParentGeometry);
    }
}

void nCollision::cGeometryJoint::copy(const nCollision::cObjectBase& src) {
    if (!src.isKindOf(cGeometryJoint::DTI)) {
        return;
    }
    const cGeometryJoint& MySrc = static_cast<const cGeometryJoint&>(src);
    cGeometry::copy(src);
    if (MySrc.mpGeometry != nullptr) {
        if (mpAttachGeometry == nullptr || mpAttachGeometry->getDTI().getID() != MySrc.mpGeometry->getDTI().getID()) {
            if (mpAttachGeometry != nullptr) {
                delete mpAttachGeometry;
                mpAttachGeometry = nullptr;
            }
            mpAttachGeometry = static_cast<MtGeomConvex*>(MySrc.mpGeometry->getDTI().newInstance());
        }
        if (MySrc.mpAttachGeometry != nullptr) {
            mpAttachGeometry->copy(*MySrc.mpAttachGeometry);
        } else {
            mpAttachGeometry->copy(*MySrc.mpGeometry);
        }
    } else if (mpAttachGeometry != nullptr) {
        delete mpAttachGeometry;
        mpAttachGeometry = nullptr;
    }
    mAttachMode = MySrc.mAttachMode;
    for (u32 i = 0; i < JOINT_NUM; ++i) {
        mJointNo[i] = MySrc.mJointNo[i];
    }
    mFlgEnableScale = MySrc.mFlgEnableScale;
    if (mpFreeObject != nullptr) {
        if (MySrc.mpFreeObject != nullptr && mpFreeObject->getDTI().getID() == MySrc.mpFreeObject->getDTI().getID()) {
            MtPropertyList s_dest;
            MtPropertyList s_src;
            mpFreeObject->createProperty(s_dest);
            MySrc.mpFreeObject->createProperty(s_src);
            MtProperty* pPropDest = s_dest.begin();
            MtProperty* pPropSrc = s_src.begin();
            while (pPropDest != nullptr && pPropSrc != nullptr) {
                pPropDest->copy(*pPropSrc);
                pPropDest = pPropDest->getNext();
                pPropSrc = pPropSrc->getNext();
            }
        } else {
            if (mpFreeObject != nullptr) {
                delete mpFreeObject;
                mpFreeObject = nullptr;
            }
            if (MySrc.mpFreeObject != nullptr) {
                mpFreeObject = ::nCollision::createCloneObject(MySrc.mpFreeObject, false, 3);
            }
        }
    } else if (MySrc.mpFreeObject != nullptr) {
        mpFreeObject = ::nCollision::createCloneObject(MySrc.mpFreeObject, false, 3);
    }
    mpAttachModel = MySrc.mpAttachModel;
}

void nCollision::cGeometryJoint::registGeometryByType(u32 GeometryType) {
    if (!mFlgAllocateGeometry || mpGeometry->getType() != GeometryType) {
        unregistGeometry();
        mpGeometry = static_cast<MtGeomConvex*>(MtCollisionUtil::allocateGeometryFromGeometryType(GeometryType));
        mFlgAllocateGeometry = true;
        evGeometryTypeChange();
    } else {
        mFlgAllocateGeometry = true;
    }
}

void nCollision::cGeometryJoint::copyEx(const nCollision::cGeometryJoint& src, bool FlgCopyFreeFlag, bool FlgCopyFreeSpace) {
    copy(src);
    if (FlgCopyFreeFlag) {
        memcpy(mFreeParam, src.mFreeParam, sizeof(mFreeParam));
    }
    if (FlgCopyFreeSpace) {
        if (mpFreeObject != nullptr) {
            if (src.mpFreeObject != nullptr) {
                if (mpFreeObject->getDTI().getID() == src.mpFreeObject->getDTI().getID()) {
                    ::nCollision::copyObject(src.mpFreeObject, mpFreeObject, false, 3);
                } else {
                    if (mpFreeObject != nullptr) {
                        delete mpFreeObject;
                        mpFreeObject = nullptr;
                    }
                    mpFreeObject = ::nCollision::createCloneObject(src.mpFreeObject, false, 3);
                }
            } else {
                delete mpFreeObject;
                mpFreeObject = nullptr;
            }
        } else if (src.mpFreeObject != nullptr) {
            mpFreeObject = ::nCollision::createCloneObject(src.mpFreeObject, false, 3);
        }
    }
    mpAttachModel = src.mpAttachModel;
}

void nCollision::cGeometryJoint::setAttachGeometryByLineSweptSphere(const MtCapsule& capsule) {
    if (mpGeometry->mType != MtGeometry::TYPE_LINESWEPTSPHERE) {
        return;
    }
    MtCapsule& ConvexOrg = static_cast<MtGeomLineSweptSphere*>(mpGeometry)->mCapsule;
    if (mpAttachModel == nullptr) {
        ConvexOrg = capsule;
        return;
    }
    const MtMatrix AttachMatrix0 = getAttachMatrixByAttachJointNo(JOINT_0);
    const MtMatrix AttachMatrix1 = getAttachMatrixByAttachJointNo(JOINT_1);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            mBeforeAttachPos0 =
                ConvexOrg.p0 =
                ConvexOrg.p1 = capsule.p1.transform(AttachMatrix0.inverse());
            break;
        case ATTACH_TYPE_JOINT_POS:
            mBeforeAttachPos0 =
                ConvexOrg.p0 =
                ConvexOrg.p1 = capsule.p1 - MtVector3(AttachMatrix0.m[3]);
            break;
        case ATTACH_TYPE_JOINT_FIX:
            mBeforeAttachPos0 =
                ConvexOrg.p0 =
                ConvexOrg.p1 = MtVector3::Zero;
            break;
    }
    ConvexOrg.r = mFlgEnableScale ? capsule.r / AttachScale : capsule.r;
}

MtMatrix nCollision::cGeometryJoint::getAttachMatrix(s32 JointIndex) const {
    if (mpAttachModel == nullptr) {
        return MtMatrix::Identity;
    }
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
            return MtMatrix(mpAttachModel->getQuat(), mpAttachModel->getWorldPos());
        case ATTACH_TYPE_JOINT_POS:
        case ATTACH_TYPE_JOINT_LOCAL:
        case ATTACH_TYPE_JOINT_FIX:
        case ATTACH_TYPE_JOINT_FIT:
            if (static_cast<u32>(JointIndex) == JOINT_ID_NULL || static_cast<u32>(JointIndex) == JOINT_ID_NOSET) {
                return MtMatrix(mpAttachModel->getQuat(), mpAttachModel->getWorldPos());
            } else {
                uModel::Joint* pAttachJoint = mpAttachModel->getJointFromNo(static_cast<u8>(JointIndex));
                if (pAttachJoint != nullptr) {
                    return pAttachJoint->getWorldMat();
                }
            }
            break;
    }
    return MtMatrix::Identity;
}

MtObject* nCollision::cCollisionNode::MyDTI::newInstance() const {
    return new (16u) nCollision::cCollisionNode(&nCollision::cGeometry::DTI);
}

nCollision::cCollisionNode::cCollisionNode(const MtDTI* pEditGeometryDTI) {
    if (pEditGeometryDTI != nullptr && *pEditGeometryDTI == nCollision::cGeometry::DTI) {
        mpEditDTI = pEditGeometryDTI;
    } else {
        mpEditDTI = nullptr;
    }
    mGeometryArray.setAutoDelete(true);
    mBoundingAABB.minpos = MtVector3::Zero;
    mBoundingAABB.maxpos = MtVector3::One;
    mDispColor = MtColor::Pink;
}

nCollision::cCollisionNode::~cCollisionNode() {
    if (mGeometryArray.mLength != 0) {
        u32 v0_0 = mGeometryArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGeometryArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGeometryArray.mpArray[i0_3];
                v1_0 = mGeometryArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGeometryArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGeometryArray.mpArray));
    }
    mGeometryArray.mpArray = nullptr;
    mGeometryArray.mBufsiz = 0;
    mGeometryArray.mLength = 0;
}

void nCollision::cCollisionNode::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "Active", &mFlgActive, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_STRING, "EditDTI", reinterpret_cast<MT_MFUNC>(&::nCollision::cCollisionNode::getEditDTIName), reinterpret_cast<MT_MFUNC>(&::nCollision::cCollisionNode::setDummyString), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "GeometryArray", static_cast<MtObject*>(&mGeometryArray), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "BoundingAABB", &mBoundingAABB, 8192u, 0u);
}

MT_CTSTR nCollision::cCollisionNode::getEditDTIName() const {
    if (mpEditDTI != nullptr) {
        return mpEditDTI->mName;
    } else {
        return "NoRegist";
    }
}

void nCollision::cObjectBase::setDummyString(const MtString& str) {
}

bool nCollision::cCollisionNode::load(MtDataReader& r, MtStream& in) {
    mFlgActive = r.readU8() != 0;
    if (mpEditDTI == nullptr) {
        return false;
    }
    mGeometryArray.deleteAll(true);
    const u32 GeometryNum = r.readU32();
    for (u32 i = 0; i < GeometryNum; i++) {
        nCollision::cGeometry* pNowGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
        mGeometryArray.add(pNowGeometry);
        const u8 FlagParam = r.readU8();
        if (FlagParam != 0) {
            pNowGeometry->load(r, in);
        }
    }
    r.read(&mBoundingAABB, sizeof(mBoundingAABB));
    return true;
}

bool nCollision::cCollisionNode::save(MtDataWriter& w, MtStream& out) {
    bool t0 = mFlgActive;
    if (w.mSeekPt >= w.mBufsiz) {
        w.flush();
    }
    w.mBuffer[w.mSeekPt] = static_cast<u8>(t0);
    w.mSeekPt = w.mSeekPt + 1u;
    u32 v3_0;
    if (mpEditDTI != nullptr) {
        u32 v0_10 = mGeometryArray.mLength;
        w.writeU32(v0_10);
        if (v0_10 != 0) {
            for (u32 i = 0;;) {
                nCollision::cGeometry* pNowGeometry = static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[i]);
                if (pNowGeometry != nullptr) {
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                    }
                    u8* t2 = w.mBuffer;
                    t2[w.mSeekPt] = 1;
                    w.mSeekPt = w.mSeekPt + 1u;
                    pNowGeometry->save(w, out);
                } else {
                    if (w.mSeekPt >= w.mBufsiz) {
                        w.flush();
                    }
                    w.mBuffer[w.mSeekPt] = 0;
                    w.mSeekPt = w.mSeekPt + 1u;
                }
                if (v0_10 != (i + 1u)) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
        updateBoundingAABB();
        v3_0 = (w.write(static_cast<const void*>(&mBoundingAABB), 32u) & 0xFFFFFF00u) | 1u;
    } else {
        v3_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_0));
}

void nCollision::cCollisionNode::updateBoundingAABB() {
    const u32 GeometryNum = mGeometryArray.length();
    mBoundingAABB.setEmpty();
    for (u32 i = 0; i < GeometryNum; i++) {
        nCollision::cGeometry* pNowGeometry = static_cast<nCollision::cGeometry*>(mGeometryArray[i]);
        if (pNowGeometry == nullptr) {
            continue;
        }
        pNowGeometry->updateBoundingAABB();
        const MtAABB& NowGeometryAABB = pNowGeometry->getBoundingAABB();
        mBoundingAABB.inflate(NowGeometryAABB);
    }
}

void nCollision::cCollisionNode::move() {
    if (!isActive()) {
        return;
    }
    const u32 GeometryNum = mGeometryArray.length();
    mBoundingAABB.setEmpty();
    for (u32 i = 0; i < GeometryNum; i++) {
        nCollision::cGeometry* pNowGeometry = static_cast<nCollision::cGeometry*>(mGeometryArray[i]);
        if (pNowGeometry == nullptr) {
            continue;
        }
        pNowGeometry->move();
        const MtAABB& NowGeometryAABB = pNowGeometry->getBoundingAABB();
        mBoundingAABB.inflate(NowGeometryAABB);
    }
}

void nCollision::cCollisionNode::copy(const nCollision::cObjectBase& src) {
    copyEx(static_cast<const nCollision::cCollisionNode&>(src), false, true);
}

void nCollision::cCollisionNode::copyEx(const nCollision::cCollisionNode& src, bool FlgSkipEditDTI, bool FlgGeometryInsideDataCopy) {
    if (!src.isKindOf(DTI)) {
        return;
    }
    if (this == &src) {
        return;
    }
    const nCollision::cCollisionNode& MySrc = src;
    mFlgActive = MySrc.mFlgActive;
    if (!FlgSkipEditDTI) {
        mpEditDTI = MySrc.mpEditDTI;
    }
    const u32 MyGeometryNum = mGeometryArray.length();
    const u32 SrcGeometryNum = MySrc.mGeometryArray.length();
    if (MyGeometryNum < SrcGeometryNum) {
        const u32 AddNum = SrcGeometryNum - MyGeometryNum;
        for (u32 i = 0; i < AddNum; i++) {
            const nCollision::cGeometry* pSrcGeometry = MySrc.mGeometryArray.length() > MyGeometryNum + i ? static_cast<const nCollision::cGeometry*>(MySrc.mGeometryArray[MyGeometryNum + i]) : nullptr;
            if (pSrcGeometry) {
                nCollision::cGeometry* pDestGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
                mGeometryArray.add(pDestGeometry);
            }
        }
    } else if (MyGeometryNum > SrcGeometryNum) {
        const u32 EraseNum = MyGeometryNum - SrcGeometryNum;
        for (u32 i = 0; i < EraseNum; i++) {
            mGeometryArray.erase(mGeometryArray.length() - 1);
        }
    }
    if (FlgGeometryInsideDataCopy) {
        for (u32 i = 0; i < SrcGeometryNum; i++) {
            const nCollision::cGeometry* pSrcGeometry = MySrc.mGeometryArray.length() > i ? static_cast<const nCollision::cGeometry*>(MySrc.mGeometryArray[i]) : nullptr;
            nCollision::cGeometry* pDestGeometry = mGeometryArray.length() > i ? static_cast<nCollision::cGeometry*>(mGeometryArray[i]) : nullptr;
            if (pSrcGeometry) {
                if (!pDestGeometry || pSrcGeometry->getDTI() != *mpEditDTI) {
                    delete pDestGeometry;
                    pDestGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
                }
                pDestGeometry->copy(*pSrcGeometry);
            }
        }
    }
    mBoundingAABB = MySrc.mBoundingAABB;
    mDispColor = MySrc.mDispColor;
    mFlgSetup = MySrc.mFlgSetup;
}

const nCollision::cGeometry* nCollision::cCollisionNode::getGeometryClassConst(u32 TargetIndex) const {
    if (TargetIndex < mGeometryArray.mLength) {
        return static_cast<const nCollision::cGeometry*>(mGeometryArray.mpArray[TargetIndex]);
    } else {
        return nullptr;
    }
}

nCollision::cGeometry* nCollision::cCollisionNode::getGeometryClass(u32 TargetIndex) {
    if (TargetIndex < mGeometryArray.mLength) {
        return static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[TargetIndex]);
    } else {
        return nullptr;
    }
}

const MtAABB& nCollision::cCollisionNode::getBoundingAABB() const {
    return mBoundingAABB;
}

void nCollision::cCollisionNode::initialize() {
    mFlgSetup = false;
}

void nCollision::cCollisionNode::setup() {
}

u32 nCollision::cCollisionNode::addGeometry(MtGeomConvex* pGeomConvex, bool FlgEnableDeepCopy) {
    if (mpEditDTI == nullptr) {
        return static_cast<u32>(-1);
    }
    nCollision::cGeometry* pNewGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
    if (pNewGeometry == nullptr) {
        return static_cast<u32>(-1);
    }
    pNewGeometry->registGeometry(pGeomConvex, FlgEnableDeepCopy);
    u32 i = 0;
    const u32 NowGeometryNum = mGeometryArray.size();
    for (i = 0; i < NowGeometryNum; i++) {
        if (mGeometryArray[i] == nullptr) {
            MtObject** ppArrayBuffer = mGeometryArray.getBuffer();
            ppArrayBuffer[i] = pNewGeometry;
            return i;
        }
    }
    mGeometryArray.add(pNewGeometry);
    return i;
}

u32 nCollision::cCollisionNode::setGeometry(MtGeomConvex* pGeomConvex, u32 RegistArrayIndex, bool FlgEnableDeepCopy) {
    if (mpEditDTI != nullptr) {
        if (RegistArrayIndex < mGeometryArray.mLength) {
            if (mGeometryArray.mpArray[RegistArrayIndex] != nullptr) {
                static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[RegistArrayIndex])->registGeometry(pGeomConvex, FlgEnableDeepCopy);
            } else {
                addGeometry(pGeomConvex, FlgEnableDeepCopy);
            }
        } else {
            addGeometry(pGeomConvex, FlgEnableDeepCopy);
        }
        return RegistArrayIndex;
    } else {
        return 0xFFFFFFFF;
    }
}

u32 nCollision::cCollisionNode::insertGeometry(MtGeomConvex* pGeomConvex, u32 RegistArrayIndex, bool FlgEnableDeepCopy) {
    if (mpEditDTI != nullptr) {
        if (RegistArrayIndex < mGeometryArray.mLength) {
            nCollision::cGeometry* pTargetIndexGeometry = static_cast<nCollision::cGeometry*>(mpEditDTI->newInstance());
            if (pTargetIndexGeometry != nullptr) {
                pTargetIndexGeometry->registGeometry(pGeomConvex, FlgEnableDeepCopy);
                mGeometryArray.insert(static_cast<MtObject*>(pTargetIndexGeometry), RegistArrayIndex);
                return RegistArrayIndex;
            } else {
                return 0xFFFFFFFF;
            }
        } else {
            return setGeometry(pGeomConvex, RegistArrayIndex, FlgEnableDeepCopy);
        }
    } else {
        return 0xFFFFFFFF;
    }
}

MtGeomConvex* nCollision::cCollisionNode::getGeometry(u32 TargetGeometryIndex) {
    if (TargetGeometryIndex < mGeometryArray.mLength) {
        nCollision::cGeometry* pTargetGeometry = static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[TargetGeometryIndex]);
        if (pTargetGeometry != nullptr) {
            return pTargetGeometry->mpGeometry;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

MtGeomConvex* nCollision::cCollisionNode::getGeometryConst(u32 TargetGeometryIndex) const {
    if (TargetGeometryIndex < mGeometryArray.mLength) {
        const nCollision::cGeometry* pTargetGeometry = static_cast<const nCollision::cGeometry*>(mGeometryArray.mpArray[TargetGeometryIndex]);
        if (pTargetGeometry != nullptr) {
            return pTargetGeometry->mpGeometry;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

bool nCollision::cCollisionNode::eraseGeometry(u32 TargetGeometryIndex, bool FlgResize) {
    const u32 GeometryNum = mGeometryArray.length();
    if (GeometryNum <= TargetGeometryIndex) {
        return false;
    }
    if (!FlgResize) {
        MtObject** ppArrayBuffer = mGeometryArray.getBuffer();
        if (ppArrayBuffer[TargetGeometryIndex] == nullptr) {
            return false;
        }
        delete ppArrayBuffer[TargetGeometryIndex];
        ppArrayBuffer[TargetGeometryIndex] = nullptr;
    } else {
        mGeometryArray.erase(TargetGeometryIndex);
    }
    return true;
}

void nCollision::cCollisionNode::eraseGeometryAll() {
    if (mGeometryArray.mLength != 0) {
        u32 v0_0 = mGeometryArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGeometryArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGeometryArray.mpArray[i0_3];
                v1_0 = mGeometryArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGeometryArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGeometryArray.mpArray));
    }
    mGeometryArray.mpArray = nullptr;
    mGeometryArray.mBufsiz = 0;
    mGeometryArray.mLength = 0;
}

bool nCollision::cCollisionNode::isSetupMove(bool FlgSetupUpdate) {
    if (!mFlgSetup) {
        if (!!FlgSetupUpdate) {
            mFlgSetup = true;
            return true;
        }
    }
    return !mFlgSetup;
}

void nCollision::cCollisionNode::callbackGeometryListMove(MtObject* pTool, u32 ElementIndex) {
}

void nCollision::cCollisionNode::callbackGeometryAdd(u32 ElementIndex) {
}

void nCollision::cCollisionNode::callbackGeometryDelete(u32 ElementIndex) {
}

MtObject* nCollision::cCollisionNodeObject::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cCollisionNodeObject;
}

nCollision::cCollisionNodeObject::cCollisionNodeObject() : nCollision::cCollisionNode(&nCollision::cGeometryExpansion::DTI) {
    mpCallbackFuncSetup = nullptr;
    mpOwner = nullptr;
    mGroup = 0xffffffffu;
    mAttribute = 0xffffffffu;
    mMoveVector = MtVector3::Zero;
    mUserDataU32 = 0;
    mpUserDataPtr = nullptr;
    mFlgAutoDeleteUserDataPtr = false;
}

nCollision::cCollisionNodeObject::~cCollisionNodeObject() {
    if (mFlgAutoDeleteUserDataPtr) {
        if (mpUserDataPtr != nullptr) {
            delete mpUserDataPtr;
            mpUserDataPtr = nullptr;
        }
    } else {
        mpUserDataPtr = nullptr;
    }
}

void nCollision::cCollisionNodeObject::createProperty(MtPropertyList& s) {
    this->::nCollision::cCollisionNode::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Owner", &mpOwner, 16u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_BOOL, "setup", reinterpret_cast<MT_MFUNC>(&::nCollision::cCollisionNodeObject::isRegistCallbackSetup), reinterpret_cast<MT_MFUNC>(&::nCollision::cCollisionNodeObject::setDummyBool), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    addPropertyCallbackGroup(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "Group", &mGroup, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Group(Bit)", &mGroup, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Attribute", &mAttribute, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Attribute(Bit)", &mAttribute, 2u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "MtObject* ", reinterpret_cast<MT_MFUNC>(&::nCollision::cCollisionNodeObject::getUserDataPtr), reinterpret_cast<MT_MFUNC>(&::nCollision::cCollisionNodeObject::setDummyU32), 146u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mpUserDataPtr", &mpUserDataPtr, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "u32 ", &mUserDataU32, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "AutoDelete", &mFlgAutoDeleteUserDataPtr, 0u, 0u);
}

static auto ddon_emit_0x01b85730 __attribute__((used)) = &nCollision::cCollisionNodeObject::isRegistCallbackSetup;

void nCollision::cObjectBase::setDummyBool(bool flg) {
}

static auto ddon_emit_0x01b85750 __attribute__((used)) = &nCollision::cCollisionNodeObject::getUserDataPtr;

bool nCollision::cCollisionNodeObject::load(MtDataReader& r, MtStream& in) {
    if (!nCollision::cCollisionNode::load(r, in)) {
        return false;
    }
    if (mFlgAutoDeleteUserDataPtr) {
        if (mpUserDataPtr != nullptr) {
            delete mpUserDataPtr;
            mpUserDataPtr = nullptr;
        }
    }
    mpUserDataPtr = nullptr;
    mAttribute = r.readU32();
    mUserDataU32 = r.readU32();
    mFlgAutoDeleteUserDataPtr = (r.readU8() != 0);
    const u8 FlagSaveUsrPtr = r.readU8();
    if (FlagSaveUsrPtr != 0) {
        const MtDTI* pUserPtrDti = MtCollisionUtil::loadDTI(r);
        if (pUserPtrDti == nullptr) {
            return false;
        }
        mpUserDataPtr = pUserPtrDti->newInstance();
        r.flush();
        MtSerializer sz(0x10000);
        return sz.deserializeBinary(in, VERSION, mpUserDataPtr, MtSerializer::MODE_STATE) != nullptr;
    }
    return true;
}

bool nCollision::cCollisionNodeObject::save(MtDataWriter& w, MtStream& out) {
    cCollisionNode::save(w, out);
    w.writeU32(mAttribute);
    w.writeU32(mUserDataU32);
    w.writeU8(static_cast<u8>(mFlgAutoDeleteUserDataPtr));
    if (mpUserDataPtr != nullptr) {
        MtCollisionUtil::saveDTI(w, &mpUserDataPtr->getDTI());
        w.flush();
        MtSerializer sz(0x10000);
        return sz.serializeBinary(out, VERSION, mpUserDataPtr, MtSerializer::MODE_STATE, nullptr);
    } else {
        MtCollisionUtil::saveDTI(w, nullptr);
        return true;
    }
}

void nCollision::cCollisionNodeObject::move() {
    this->::nCollision::cCollisionNode::move();
}

void nCollision::cCollisionNodeObject::copy(const nCollision::cObjectBase& src) {
    if (!src.isKindOf(nCollision::cCollisionNodeObject::DTI)) {
        return;
    }
    const nCollision::cCollisionNodeObject& MySrc = static_cast<const nCollision::cCollisionNodeObject&>(src);
    copyEx(MySrc, false, true);
    const u32 GeometryNum = MySrc.getGeometryNum();
    for (u32 i = 0; i < GeometryNum; i++) {
        u32 attribute = MySrc.mGeometryArray.length() && MySrc.mGeometryArray[0] ? static_cast<const nCollision::cGeometryExpansion*>(MySrc.mGeometryArray[0])->mAttribute : 0;
        if (mGeometryArray.length() > i && mGeometryArray[i]) {
            static_cast<nCollision::cGeometryExpansion*>(mGeometryArray[i])->mAttribute = attribute;
        }
        u32 userID = MySrc.mGeometryArray.length() && MySrc.mGeometryArray[0] ? static_cast<const nCollision::cGeometryExpansion*>(MySrc.mGeometryArray[0])->mUserID : 0;
        if (i < mGeometryArray.length() && mGeometryArray[i]) {
            static_cast<nCollision::cGeometryExpansion*>(mGeometryArray[i])->mUserID = userID;
        }
        u32 attribute2 = MySrc.mGeometryArray.length() && MySrc.mGeometryArray[0] ? static_cast<const nCollision::cGeometryExpansion*>(MySrc.mGeometryArray[0])->mAttribute : 0;
        if (i < mGeometryArray.length() && mGeometryArray[i]) {
            static_cast<nCollision::cGeometryExpansion*>(mGeometryArray[i])->mAttribute = attribute2;
        }
        MtObject* ptr = MySrc.mGeometryArray.length() && MySrc.mGeometryArray[0] ? static_cast<const nCollision::cGeometryExpansion*>(MySrc.mGeometryArray[0])->mpUserPtr : nullptr;
        if (i < mGeometryArray.length() && mGeometryArray[i]) {
            nCollision::cGeometryExpansion* geom = static_cast<nCollision::cGeometryExpansion*>(mGeometryArray[i]);
            if (geom->mpUserPtr != ptr) {
                if (geom->mFlgAutoDeleteUserPtr) {
                    if (geom->mpUserPtr != nullptr) {
                        delete geom->mpUserPtr;
                        geom->mpUserPtr = nullptr;
                    }
                } else {
                    geom->mpUserPtr = nullptr;
                }
                geom->mpUserPtr = ptr;
            }
        }
        bool autoDelete = MySrc.mGeometryArray.length() && MySrc.mGeometryArray[0] ? *reinterpret_cast<const unsigned char*>(&static_cast<const nCollision::cGeometryExpansion*>(MySrc.mGeometryArray[0])->mFlgAutoDeleteUserPtr) != 0 : false;
        if (mGeometryArray.length() > i && mGeometryArray[i]) {
            static_cast<nCollision::cGeometryExpansion*>(mGeometryArray[i])->mFlgAutoDeleteUserPtr = autoDelete;
        }
    }
    mpOwner = MySrc.mpOwner;
    mpCallbackFuncSetup = MySrc.mpCallbackFuncSetup;
    mGroup = MySrc.mGroup;
    mAttribute = MySrc.mAttribute;
    mMoveVector.x = MySrc.mMoveVector.x;
    mMoveVector.y = MySrc.mMoveVector.y;
    mMoveVector.z = MySrc.mMoveVector.z;
    mMoveVector.pad_ = 0.0f;
    mUserDataU32 = MySrc.mUserDataU32;
    mpUserDataPtr = MySrc.mpUserDataPtr;
    mFlgAutoDeleteUserDataPtr = MySrc.mFlgAutoDeleteUserDataPtr;
}

MtObject* nCollision::cCollisionNodeObject::getGeometryUserPtr(u32 TargetGeometryIndex) const {
    if (TargetGeometryIndex < mGeometryArray.mLength) {
        const nCollision::cGeometryExpansion* pGeomtryExpansion = static_cast<const nCollision::cGeometryExpansion*>(mGeometryArray.mpArray[TargetGeometryIndex]);
        if (pGeomtryExpansion != nullptr) {
            return pGeomtryExpansion->mpUserPtr;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

void nCollision::cCollisionNodeObject::initialize() {
    mFlgSetup = false;
}

void nCollision::cCollisionNodeObject::setup() {
    if (!mFlgSetup) {
        mFlgSetup = true;
        if (mpOwner != nullptr && *reinterpret_cast<void**>(&mpCallbackFuncSetup) != nullptr) {
            (mpOwner->*mpCallbackFuncSetup)();
        }
    }
}

__attribute__((weak)) nCollision::cCollisionNodeObject::HitCheckResult nCollision::cCollisionNodeObject::hitCheck(nCollision::cCollisionNodeObject& PassiveNode, nCollision::COLLISION_TYPE CollisionType, MtObject* pCallbackOwnerObj, nCollision::OBJ_HIT_FUNC pCallbackFunc, nCollision::OBJ_HIT_FUNC_FILTERING_NODE pCallbackFuncFilteringNode, nCollision::OBJ_HIT_FUNC_FILTERING_GEOMETRY pCallbackFuncFilteringGeometry, void* pUserSendParam) {
    DDON_STUB("nCollision::cCollisionNodeObject::hitCheck")
    __builtin_unreachable();
}

void nCollision::cCollisionNodeObject::addPropertyCallbackGroup(MtPropertyList& s) {
}

u32 nCollision::cCollisionNodeObject::addGeometry(MtGeomConvex* pGeomConvex, u32 GeometryAttribute, u32 GeometryUserID, MtObject* pGeometryUserPtr, bool FlgGeometryLocalAlloc, bool FlgAutoDeleteUserPtr) {
    u32 AddGeometryIndex = nCollision::cCollisionNode::addGeometry(pGeomConvex, FlgGeometryLocalAlloc);
    if (AddGeometryIndex == 0xffffffffu) {
        return 0xffffffffu;
    }
    nCollision::cGeometryExpansion* pGeomtryExpansion = getEditGeometryClass(AddGeometryIndex);
    pGeomtryExpansion->setAttribute(GeometryAttribute);
    pGeomtryExpansion->setUserID(GeometryUserID);
    pGeomtryExpansion->setUserPtr(pGeometryUserPtr);
    pGeomtryExpansion->setAutoDeleteUserPtr(FlgAutoDeleteUserPtr);
    return AddGeometryIndex;
}

u32 nCollision::cCollisionNodeObject::setGeometry(MtGeomConvex* pGeomConvex, u32 RegistGeometryArrayIndex, u32 GeometryAttribute, u32 GeometryUserID, MtObject* pGeometryUserPtr, bool FlgGeometryLocalAlloc, bool FlgAutoDeleteUserPtr) {
    u32 AddGeometryIndex = nCollision::cCollisionNode::setGeometry(pGeomConvex, RegistGeometryArrayIndex, FlgGeometryLocalAlloc);
    if (AddGeometryIndex == 0xffffffffu) {
        return 0xffffffffu;
    }
    nCollision::cGeometryExpansion* pGeomtryExpansion = getEditGeometryClass(AddGeometryIndex);
    pGeomtryExpansion->setAttribute(GeometryAttribute);
    pGeomtryExpansion->setUserID(GeometryUserID);
    pGeomtryExpansion->setUserPtr(pGeometryUserPtr);
    pGeomtryExpansion->setAutoDeleteUserPtr(FlgAutoDeleteUserPtr);
    return AddGeometryIndex;
}

void nCollision::cCollisionNodeObject::setUserDataPtr(MtObject* ptr) {
    if (mFlgAutoDeleteUserDataPtr) {
        if (mpUserDataPtr != nullptr) {
            delete mpUserDataPtr;
            mpUserDataPtr = nullptr;
        }
    } else {
        mpUserDataPtr = nullptr;
    }
    mpUserDataPtr = ptr;
}

MtObject* nCollision::cCollisionNodeGroup::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cCollisionNodeGroup;
}

void* nCollision::cCollisionNodeGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCollision::cCollisionNodeGroup::DTI)->memAlloc(sz, align, ::nCollision::cCollisionNodeGroup::DTI.mID);
}

nCollision::cCollisionNodeGroup::cCollisionNodeGroup() {
    mAreaAABB.minpos = MtVector3::Max;
    mAreaAABB.maxpos = MtVector3::Min;
    mGroupNodeArray.setAutoDelete(false);
    mpDynamicBVHNode = nullptr;
}

nCollision::cCollisionNodeGroup::~cCollisionNodeGroup() {
    if (mGroupNodeArray.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mGroupNodeArray.mpArray));
    }
    mGroupNodeArray.mpArray = nullptr;
    mGroupNodeArray.mLength = 0;
    mGroupNodeArray.mBufsiz = 0;
}

void nCollision::cCollisionNodeGroup::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mAreaAABB", &mAreaAABB, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mGroupNodeArray", static_cast<MtObject*>(&mGroupNodeArray), 0u, 0u);
}

void nCollision::cCollisionNodeGroup::clearGroup() {
    mAreaAABB.minpos.x = ::MtVector3::Max.x;
    mAreaAABB.minpos.y = ::MtVector3::Max.y;
    mAreaAABB.minpos.z = ::MtVector3::Max.z;
    mAreaAABB.minpos.pad_ = 0.0f;
    mAreaAABB.maxpos.x = ::MtVector3::Min.x;
    mAreaAABB.maxpos.y = ::MtVector3::Min.y;
    mAreaAABB.maxpos.z = ::MtVector3::Min.z;
    mAreaAABB.maxpos.pad_ = 0.0f;
    mGroupNodeArray.mLength = 0;
}

bool nCollision::cCollisionNodeGroup::registNode(nCollision::cCollisionNode& node) {
    const MtAABB& NodeAABB = node.getBoundingAABB();
    const u32 NowRegistNum = mGroupNodeArray.length();
    if (NowRegistNum == 0) {
        mAreaAABB = NodeAABB;
        mGroupNodeArray.add(&node);
        return true;
    }
    if (NodeAABB.minpos.x > mAreaAABB.maxpos.x ||
        NodeAABB.maxpos.x < mAreaAABB.minpos.x ||
        NodeAABB.minpos.z > mAreaAABB.maxpos.z ||
        NodeAABB.maxpos.z < mAreaAABB.minpos.z ||
        NodeAABB.minpos.y > mAreaAABB.maxpos.y) {
        return false;
    }
    if (NodeAABB.maxpos.y < mAreaAABB.minpos.y) {
        return false;
    } else {
        mAreaAABB = mAreaAABB.getInflateAABB(NodeAABB);
        mGroupNodeArray.add(&node);
        return true;
    }
}

const MtAABB& nCollision::cCollisionNodeGroup::getBoundingAABB() const {
    return mAreaAABB;
}

nCollision::cCollisionNode& nCollision::cCollisionNodeGroup::getNode(u32 NodeIndex) const {
    return *static_cast<nCollision::cCollisionNode*>(mGroupNodeArray[NodeIndex]);
}

u32 nCollision::cCollisionNodeGroup::getNodeNum() const {
    return mGroupNodeArray.mLength;
}

void nCollision::cCollisionNodeGroup::registDynamicBVHNode(cDynamicBVHCollision::Node* pDynamicBVHNode) {
    mpDynamicBVHNode = pDynamicBVHNode;
}

MtObject* nCollision::cGeometryJointGroup::MyDTI::newInstance() const {
    return new (16u) ::nCollision::cGeometryJointGroup(static_cast<const MtDTI*>(&::nCollision::cGeometryJoint::DTI));
}

nCollision::cGeometryJointGroup::cGeometryJointGroup(const MtDTI* pEditGeometryDTI) : nCollision::cCollisionNode(pEditGeometryDTI), mGeometryFreeObjectDTI(nullptr) {
    for (u32 i = 0; i < 4; i++) {
        mFreeParam[i] = 0;
    }
    mpFreeObject = nullptr;
    mpAttachModel = nullptr;
    mUniqueID = 0xffffffffu;
    mUniqueIDTableNum = 0;
    mpUniqueIDTable = nullptr;
    mpMotionSequenceSupport = nullptr;
}

nCollision::cGeometryJointGroup::~cGeometryJointGroup() {
    if (mpFreeObject != nullptr) {
        delete mpFreeObject;
    }
    u32* t0 = mpUniqueIDTable;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(t0);
    }
    if (mpMotionSequenceSupport != nullptr) {
        delete mpMotionSequenceSupport;
    }
}

void nCollision::cGeometryJointGroup::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpMotionSequenceSupport", reinterpret_cast<MtObject**>(&mpMotionSequenceSupport), ::MtProperty::ATTR_UI_EXPAND, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpFreeObject", &mpFreeObject, ::MtProperty::ATTR_UI_EXPAND, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "ID ", &mUniqueID, ::MtProperty::ATTR_READONLY, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free0", &mFreeParam[0], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free1", &mFreeParam[1], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free2", &mFreeParam[2], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Free3", &mFreeParam[3], 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "UniqueID", reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJointGroup::getUniqueIDTableForInside), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJointGroup::setUniqueIDTableForInside), ::MtProperty::ATTR_DYNAMIC | ::MtProperty::ATTR_ARRAY, reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJointGroup::getUniqueIDTableNumForInside), reinterpret_cast<MT_MFUNC>(&::nCollision::cGeometryJointGroup::setUniqueIDTableNumForInside));
    s << ::MtProperty(static_cast<MtObject*>(this), "mGeometryFreeObjectDTI", static_cast<MtObject*>(&mGeometryFreeObjectDTI), 0u, 0u);
    this->::nCollision::cCollisionNode::createProperty(s);
    if (mpFreeObject != nullptr) {
        MtPropertyList s2;
        mpFreeObject->createProperty(s2);
        for (MtProperty* pProp = s2.begin(); pProp != nullptr; pProp = pProp->getNext()) {
            pProp->setAttr(pProp->getAttr() | ::MtProperty::ATTR_NOBINARY | ::MtProperty::ATTR_NOSERIALIZE);
            s << *pProp;
        }
    }
}

u32 nCollision::cGeometryJointGroup::getUniqueIDTableForInside(u32 TargetIndex) {
    return mpUniqueIDTable[TargetIndex];
}

void nCollision::cGeometryJointGroup::setUniqueIDTableForInside(u32 UniqueID, u32 TargetIndex) {
    if (TargetIndex < mUniqueIDTableNum) {
        mpUniqueIDTable[TargetIndex] = UniqueID;
    }
}

u32 nCollision::cGeometryJointGroup::getUniqueIDTableNumForInside() {
    return mUniqueIDTableNum;
}

void nCollision::cGeometryJointGroup::setUniqueIDTableNumForInside(u32 num) {
    if (mUniqueIDTableNum == num) {
        return;
    }
    u32* t0 = mpUniqueIDTable;
    if (t0 != nullptr) {
        ::MtMemoryAllocator::getAllocator(::nCollision::cGeometryJointGroup::DTI)->memFree(static_cast<void*>(t0));
        mpUniqueIDTable = nullptr;
    }
    mpUniqueIDTable = static_cast<u32*>(::MtMemoryAllocator::getAllocator(::nCollision::cGeometryJointGroup::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u));
    mUniqueIDTableNum = num;
}

void nCollision::cGeometryJointGroup::copy(const nCollision::cObjectBase& src) {
    copyEx(static_cast<const nCollision::cGeometryJointGroup&>(src), false, true, true);
}

void nCollision::cGeometryJointGroup::copyEx(const nCollision::cCollisionNode& src, bool FlgSkipEditDTI, bool FlgGeometryInsideDataCopy) {
    copyEx(static_cast<const nCollision::cGeometryJointGroup&>(src), FlgSkipEditDTI, true, true);
}

void nCollision::cGeometryJointGroup::callbackGeometryAdd(u32 ElementIndex) {
    nCollision::cGeometryJoint* pAddGeometry = static_cast<nCollision::cGeometryJoint*>(getGeometryClass(ElementIndex));
    if (pAddGeometry == nullptr) {
        return;
    }
    pAddGeometry->setAttachModel(mpAttachModel);
    pAddGeometry->setFreeObjectByDTI(mGeometryFreeObjectDTI.getRegistDTI());
}

void nCollision::cGeometryJointGroup::copyEx(const nCollision::cGeometryJointGroup& src, bool FlgGeometryInsideDataCopy, bool FlgCopyFreeFlag, bool FlgCopyFreeSpace) {
    if (!src.isKindOf(DTI)) {
        return;
    }
    cCollisionNode::copyEx(src, true, false);
    mpAttachModel = src.mpAttachModel;
    if (FlgCopyFreeSpace) {
        if (mpFreeObject) {
            if (src.mpFreeObject) {
                if (mpFreeObject->getDTI().getID() == src.mpFreeObject->getDTI().getID()) {
                    ::nCollision::copyObject(src.mpFreeObject, mpFreeObject, false, 3);
                } else {
                    if (mpFreeObject) {
                        delete mpFreeObject;
                        mpFreeObject = nullptr;
                    }
                    mpFreeObject = ::nCollision::createCloneObject(src.mpFreeObject, false, 3);
                }
            } else {
                delete mpFreeObject;
                mpFreeObject = nullptr;
            }
        } else if (src.mpFreeObject) {
            mpFreeObject = ::nCollision::createCloneObject(src.mpFreeObject, false, 3);
        }
    }
    if (FlgGeometryInsideDataCopy) {
        const u32 GeometryNum = getGeometryNum();
        for (u32 i = 0; i < GeometryNum; i++) {
            const nCollision::cGeometryJoint* pSrcGeometry;
            if (src.mGeometryArray.size() <= i) {
                pSrcGeometry = nullptr;
            } else {
                pSrcGeometry = static_cast<const nCollision::cGeometryJoint*>(src.mGeometryArray[i]);
            }
            nCollision::cGeometryJoint* pDestGeometry;
            if (mGeometryArray.size() <= i) {
                pDestGeometry = nullptr;
            } else {
                pDestGeometry = static_cast<nCollision::cGeometryJoint*>(mGeometryArray[i]);
            }
            if (pSrcGeometry) {
                if (!pDestGeometry) {
                    pDestGeometry = static_cast<nCollision::cGeometryJoint*>(mpEditDTI->newInstance());
                }
                pDestGeometry->copyEx(*pSrcGeometry, FlgCopyFreeFlag, FlgCopyFreeSpace);
            }
        }
    }
    const u32 count = src.mUniqueIDTableNum;
    if (mUniqueIDTableNum != count) {
        u32* oldTable = mpUniqueIDTable;
        if (oldTable) {
            MtMemoryAllocator::getAllocator(DTI)->memFree(oldTable);
            mpUniqueIDTable = nullptr;
        }
        size_t bytes = count * sizeof(u32);
        mpUniqueIDTable = static_cast<u32*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(bytes, 16));
        mUniqueIDTableNum = count;
    }
    for (u32 i = 0; i < mUniqueIDTableNum; i++) {
        u32 value;
        if (src.mUniqueIDTableNum <= i) {
            value = INVALID_ID;
        } else {
            value = src.mpUniqueIDTable[i];
        }
        if (mUniqueIDTableNum <= i) {
        } else {
            mpUniqueIDTable[i] = value;
        }
    }
    nCollision::cMotionSequenceSupport* sourceSupport = src.mpMotionSequenceSupport;
    if (sourceSupport) {
        if (!mpMotionSequenceSupport) {
            mpMotionSequenceSupport = new (16u) nCollision::cMotionSequenceSupport;
            sourceSupport = src.mpMotionSequenceSupport;
        }
        if (mpMotionSequenceSupport) {
            mpMotionSequenceSupport->mFlgActive = sourceSupport->mFlgActive;
            mpMotionSequenceSupport->mNowSequenceBit = 0;
            mpMotionSequenceSupport->mTargetBeforeMotionNo = 0;
            mpMotionSequenceSupport->mTargetBeforeMotionFrame = 0.0f;
            mpMotionSequenceSupport->mBitCheckRule = sourceSupport->mBitCheckRule;
            mpMotionSequenceSupport->mTargetMotionListIndex = sourceSupport->mTargetMotionListIndex;
            mpMotionSequenceSupport->mTargetMotionSequencePageNo = sourceSupport->mTargetMotionSequencePageNo;
            mpMotionSequenceSupport->mTargetSequenceBit = sourceSupport->mTargetSequenceBit;
        }
    } else if (mpMotionSequenceSupport) {
        mpMotionSequenceSupport->mFlgActive = false;
    }
}

void nCollision::cGeometryJointGroup::move() {
    if (mpAttachModel != nullptr && !mpAttachModel->isEnable()) {
        setAttachModel(nullptr);
    }
    uModel* pAttachModel = mpAttachModel;
    const bool FlgSequenceSync = isEnableMotionSequenceSync();
    if (pAttachModel != nullptr && FlgSequenceSync) {
        const bool FlgActive = mpMotionSequenceSupport->updateSequence(*pAttachModel);
        setActive(FlgActive);
    }
    nCollision::cCollisionNode::move();
}

void nCollision::cGeometryJointGroup::setAttachModel(uModel* pAttachModel) {
    if (mpAttachModel == pAttachModel) {
        return;
    }
    mpAttachModel = pAttachModel;
    const u32 GeometryNum = mGeometryArray.length();
    for (u32 i = 0; i < GeometryNum; i++) {
        nCollision::cGeometryJoint* pNowGeometry = static_cast<nCollision::cGeometryJoint*>(getGeometryClass(i));
        if (pNowGeometry == nullptr) {
            continue;
        }
        pNowGeometry->setAttachModel(pAttachModel);
        pNowGeometry->updateAttachGeometry();
    }
    const u32 SweptGeometryNum = mGeometryArray.length();
    for (u32 i = 0; i < SweptGeometryNum; i++) {
        nCollision::cGeometryJoint* pNowGeometry = static_cast<nCollision::cGeometryJoint*>(getGeometryClass(i));
        if (pNowGeometry == nullptr) {
            continue;
        }
        pNowGeometry->restoreSweptSphere();
    }
}

uModel* nCollision::cGeometryJointGroup::getAttachModel() const {
    return mpAttachModel;
}

bool nCollision::cGeometryJointGroup::isActive() const {
    return mFlgActive;
}

void nCollision::cGeometryJointGroup::setActive(bool FlgSetActive) {
    if (mFlgActive == FlgSetActive) {
        return;
    }
    if (!isActive() && FlgSetActive) {
        const u32 GeometryNum = mGeometryArray.length();
        for (u32 i = 0; i < GeometryNum; i++) {
            nCollision::cGeometryJoint* pNowGeometry = static_cast<nCollision::cGeometryJoint*>(getGeometryClass(i));
            if (pNowGeometry == nullptr) {
                continue;
            }
            pNowGeometry->restoreSweptSphere();
            pNowGeometry->updateAttachGeometry();
        }
    }
    mFlgActive = FlgSetActive;
}

MtObject* nCollision::cGeometryJointGroup::getFreeObject() const {
    return mpFreeObject;
}

MtObject* nCollision::cGeometryJointGroup::getGeometryFreeObject(u32 GeometryIndex) {
    if (GeometryIndex < mGeometryArray.mLength) {
        nCollision::cGeometryJoint* pNowGeometry = static_cast<nCollision::cGeometryJoint*>(mGeometryArray.mpArray[GeometryIndex]);
        if (pNowGeometry != nullptr) {
            return pNowGeometry->mpFreeObject;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

MtGeomConvex* nCollision::cGeometryJointGroup::getAttachGeometryFromIndex(u32 TargetGeometryIndex) const {
    if (TargetGeometryIndex < mGeometryArray.mLength) {
        const nCollision::cGeometryJoint* pTargetGeometry = static_cast<const nCollision::cGeometryJoint*>(mGeometryArray.mpArray[TargetGeometryIndex]);
        if (pTargetGeometry != nullptr) {
            return pTargetGeometry->mpAttachGeometry;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

const MtDTI& nCollision::cObjectBase::getDTI() const {
    return nCollision::cObjectBase::DTI;
}

const MtDTI& nCollision::cGeometry::getDTI() const {
    return nCollision::cGeometry::DTI;
}

const MtDTI& nCollision::cGeometryExpansion::getDTI() const {
    return nCollision::cGeometryExpansion::DTI;
}

const MtDTI& nCollision::cCollisionNode::getDTI() const {
    return nCollision::cCollisionNode::DTI;
}

const MtDTI& nCollision::cCollisionNodeObject::getDTI() const {
    return nCollision::cCollisionNodeObject::DTI;
}

u32 nCollision::cCollisionNodeObject::addGeometry(MtGeomConvex* pGeomConvex, bool FlgEnableDeepCopy) {
    return this->::nCollision::cCollisionNode::addGeometry(pGeomConvex, FlgEnableDeepCopy);
}

u32 nCollision::cCollisionNodeObject::setGeometry(MtGeomConvex* pGeomConvex, u32 RegistArrayIndex, bool FlgEnableDeepCopy) {
    if (mpEditDTI != nullptr) {
        if (RegistArrayIndex < mGeometryArray.mLength) {
            if (mGeometryArray.mpArray[RegistArrayIndex] != nullptr) {
                static_cast<nCollision::cGeometry*>(mGeometryArray.mpArray[RegistArrayIndex])->registGeometry(pGeomConvex, FlgEnableDeepCopy);
            } else {
                addGeometry(pGeomConvex, FlgEnableDeepCopy);
            }
        } else {
            addGeometry(pGeomConvex, FlgEnableDeepCopy);
        }
        return RegistArrayIndex;
    } else {
        return 0xFFFFFFFF;
    }
}

const MtDTI& nCollision::cMotionSequenceSupport::getDTI() const {
    return nCollision::cMotionSequenceSupport::DTI;
}

const MtDTI& nCollision::cGeometryJoint::getDTI() const {
    return nCollision::cGeometryJoint::DTI;
}

const MtDTI& nCollision::cCollisionNodeGroup::getDTI() const {
    return nCollision::cCollisionNodeGroup::DTI;
}

const MtDTI& nCollision::cGeometryJointGroup::getDTI() const {
    return nCollision::cGeometryJointGroup::DTI;
}

inline nCollision::cMotionSequenceSupport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cMotionSequenceSupport::MyDTI nCollision::cMotionSequenceSupport::DTI("nCollision::cMotionSequenceSupport", &::MtObject::DTI, 40ul, 0u, 0u);

inline nCollision::cObjectBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cObjectBase::MyDTI nCollision::cObjectBase::DTI("nCollision::cObjectBase", &::MtObject::DTI, 16ul, 0u, 0u);

inline nCollision::cGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometry::MyDTI nCollision::cGeometry::DTI("nCollision::cGeometry", &::nCollision::cObjectBase::DTI, 64ul, 0u, 0u);

inline nCollision::cGeometryExpansion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometryExpansion::MyDTI nCollision::cGeometryExpansion::DTI("nCollision::cGeometryExpansion", &::nCollision::cGeometry::DTI, 96ul, 0u, 0u);

inline nCollision::cGeometryJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometryJoint::MyDTI nCollision::cGeometryJoint::DTI("nCollision::cGeometryJoint", &::nCollision::cGeometry::DTI, 144ul, 0u, 0u);

inline nCollision::cCollisionNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cCollisionNode::MyDTI nCollision::cCollisionNode::DTI("nCollision::cCollisionNode", &::nCollision::cObjectBase::DTI, 128ul, 0u, 0u);

inline nCollision::cCollisionNodeObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cCollisionNodeObject::MyDTI nCollision::cCollisionNodeObject::DTI("nCollision::cCollisionNodeObject", &::nCollision::cCollisionNode::DTI, 208ul, 0u, 0u);

inline nCollision::cCollisionNodeGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cCollisionNodeGroup::MyDTI nCollision::cCollisionNodeGroup::DTI("nCollision::cCollisionNodeGroup", &::MtObject::DTI, 96ul, 0u, 0u);

inline nCollision::cGeometryJointGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCollision::cGeometryJointGroup::MyDTI nCollision::cGeometryJointGroup::DTI("nCollision::cGeometryJointGroup", &::nCollision::cCollisionNode::DTI, 192ul, 0u, 0u);

inline void* nCollision::cCollisionNode::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCollision::cCollisionNode::DTI)->memAlloc(sz, align, ::nCollision::cCollisionNode::DTI.getID());
}

inline nCollision::cGeometryExpansion* nCollision::cCollisionNodeObject::getEditGeometryClass(u32 TargetIndex) {
    return static_cast<nCollision::cGeometryExpansion*>(getGeometryClass(TargetIndex));
}

inline const MtAABB& nCollision::cGeometry::getBoundingAABB() const {
    return mGeometryBoundingAABB;
}

inline nCollision::cGeometryExpansion::cGeometryExpansion() {
    mAttribute = 0xffffffff;
    mUserID = 0xffffffff;
    mpUserPtr = nullptr;
    mFlgAutoDeleteUserPtr = false;
}

inline void* nCollision::cGeometryExpansion::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCollision::cGeometryExpansion::DTI)->memAlloc(sz, align, ::nCollision::cGeometryExpansion::DTI.::MtDTI::getID());
}

inline void nCollision::cGeometryExpansion::setAttribute(u32 NewAttribute) {
    mAttribute = NewAttribute;
}

inline void nCollision::cGeometryExpansion::setAutoDeleteUserPtr(bool FlgNextAutoDeleteUserPtr) {
    mFlgAutoDeleteUserPtr = FlgNextAutoDeleteUserPtr;
}

inline void nCollision::cGeometryExpansion::setUserID(u32 NewUserID) {
    mUserID = NewUserID;
}

inline void nCollision::cGeometryExpansion::unregistUserPtr() {
    if (mFlgAutoDeleteUserPtr) {
        if (mpUserPtr != nullptr) {
            delete mpUserPtr;
            mpUserPtr = nullptr;
        }
    }
}

inline nCollision::cGeometryJoint::cGeometryJoint() {
    // unproven
    mpAttachGeometry = nullptr;
    mAttachMode = 0;
    mJointNo[0] = 0xffffffff;
    mJointNo[1] = 0xffffffff;
    mFlgEnableScale = true;
    mpAttachModel = nullptr;
    mBeforeAttachPos0 = MtVector3::Zero;
    mpFreeObject = nullptr;
    for (u32 i = 0; i < 4; i++) {
        mFreeParam[i] = 0;
    }
    mUniqueID = 0xffffffff;
}

inline f32 nCollision::cGeometryJoint::getAttachScaleMaxElement() {
    if (mpAttachModel != nullptr && mFlgEnableScale) {
        const MtVector3& Scale = mpAttachModel->getScale();
        f32 MaxElement = Scale.y > Scale.x ? Scale.y : Scale.x;
        return Scale.z > MaxElement ? Scale.z : MaxElement;
    }
    return 1.0f;
}

inline void* nCollision::cGeometryJoint::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nCollision::cGeometryJoint::DTI)->memAlloc(sz, align, ::nCollision::cGeometryJoint::DTI.::MtDTI::getID());
}

inline void nCollision::cGeometryJoint::restoreSweptSphere() {
    if (mpGeometry == nullptr || mpGeometry->mType != MtGeometry::TYPE_LINESWEPTSPHERE) {
        return;
    }
    MtGeomLineSweptSphere* pSweptSphere = static_cast<MtGeomLineSweptSphere*>(mpAttachGeometry);
    pSweptSphere->mCapsule = getAttachGeometryByLineSweptSphere();
    pSweptSphere->mCapsule.p0 = pSweptSphere->mCapsule.p1;
    mBeforeAttachPos0 = pSweptSphere->mCapsule.p1;
}

inline void nCollision::cGeometryJoint::setFreeObjectByDTI(const MtDTI* pDti) {
    if (pDti != nullptr) {
        if (mpFreeObject != nullptr && mpFreeObject->getDTI().getID() == pDti->getID()) {
            return;
        }
    } else if (mpFreeObject == nullptr) {
        return;
    }
    if (mpFreeObject != nullptr) {
        delete mpFreeObject;
        mpFreeObject = nullptr;
    }
    if (pDti != nullptr) {
        mpFreeObject = pDti->newInstance();
    } else {
        mpFreeObject = nullptr;
    }
}

inline bool nCollision::cMotionSequenceSupport::isEnableSequence() const {
    // unproven
    if (!mFlgActive) {
        return true;
    }
    switch (mBitCheckRule) {
        case RULE_EQUAL:
            return mNowSequenceBit == mTargetSequenceBit;
        case RULE_AND:
            return (mTargetSequenceBit & mNowSequenceBit) != 0;
        case RULE_NOT_EQUAL:
            return mNowSequenceBit != mTargetSequenceBit;
        case RULE_NAND:
            return (mTargetSequenceBit & mNowSequenceBit) == 0;
    }
    return true;
}

inline bool nCollision::cMotionSequenceSupport::updateSequence(uModel& TargetModel) {
    mNowSequenceBit = 0;
    if (!mFlgActive) {
        return true;
    }
    if (TargetModel.getMotionList(0) == nullptr) {
        return false;
    }
    if (mTargetMotionListIndex >= MOT_TYPE_NUM) {
        return false;
    }
    if (mTargetMotionSequencePageNo >= 4) {
        return false;
    }
    // workaround
    uModel::Motion* pMotion = TargetModel.getMotion(MOT_BASE) + mTargetMotionListIndex;
    mNowSequenceBit = pMotion->getSequence(mTargetMotionSequencePageNo) | pMotion->calcSequence(mTargetMotionSequencePageNo, static_cast<s32>(mTargetBeforeMotionFrame), static_cast<s32>(pMotion->getFrame()));
    mTargetBeforeMotionFrame = pMotion->getFrame();
    return isEnableSequence();
}

