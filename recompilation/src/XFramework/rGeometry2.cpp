// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rGeometry2.h"
#include "../MT/MtAllocator.h"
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

using u32 = unsigned int;
namespace nCollision { MtObject* createCloneObject(MtObject* pSrcObj, bool FlgFastDtiCheck, u32 SkipPropertyAttribute); }

MtObject* rGeometry2::cGeometry::MyDTI::newInstance() const {
    return new (16u) rGeometry2::cGeometry;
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

void rGeometry2::cGeometry::createProperty(MtPropertyList& s) {
    if (getRegistGeometry() != nullptr) {
        MtGeometry* pGeometry = getRegistGeometry();
        switch (pGeometry->getType()) {
            case MtGeometry::TYPE_SPHERE:
                s << MtProperty(this, MtProperty::TYPE_SPHERE, "WorldGeometry[Sphere]", reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::getAttachGeometryBySphere), reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::setAttachGeometryBySphere), MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE, nullptr, nullptr);
                break;
            case MtGeometry::TYPE_CAPSULE:
                s << MtProperty(this, MtProperty::TYPE_CAPSULE, "WorldGeometry[Capsule]", reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::getAttachGeometryByCapsule), reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::setAttachGeometryByCapsule), MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE, nullptr, nullptr);
                break;
            case MtGeometry::TYPE_OBB:
                s << MtProperty(this, MtProperty::TYPE_OBB, "WorldGeometry[OBB]", reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::getAttachGeometryByOBB), reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::setAttachGeometryByOBB), MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE, nullptr, nullptr);
                break;
            case MtGeometry::TYPE_CYLINDER:
                s << MtProperty(this, MtProperty::TYPE_CYLINDER, "WorldGeometry[Cylinder]", reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::getAttachGeometryByCylinder), reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::setAttachGeometryByCylinder), MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE, nullptr, nullptr);
                break;
            case MtGeometry::TYPE_LINESWEPTSPHERE:
                s << MtProperty(this, MtProperty::TYPE_SPHERE, "WorldGeometry[SweptSphere]", reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::getAttachGeometryByLineSweptSpherePos1Sphere), reinterpret_cast<MT_MFUNC>(&rGeometry2::cGeometry::setAttachGeometryByLineSweptSpherePos1Sphere), MtProperty::ATTR_DYNAMIC | MtProperty::ATTR_NOSERIALIZE, nullptr, nullptr);
                break;
            default:
                break;
        }
    }
    s << MtProperty(this, "Scale", &mFlgEnableScale, 0, 0);
    
    s << MtProperty(this, "mAttachMode", &mAttachMode, 0, 0);
    
    s << MtProperty(this, "mJointNo0", &mJointNo0, 0, 0);
    s << MtProperty(this, "mJointNo1", &mJointNo1, 0, 0);
    
    s << MtProperty(this, "mpAddonObject", reinterpret_cast<MtObject**>(&mpAddonObject), MtProperty::ATTR_EXPAND, 0);
    
    nCollision::cGeometry::createProperty(s);
    
    MtProperty* pProp = s.find("Geometry");
    if (pProp != nullptr) {
        u16 attr = pProp->getAttr();
        if (attr & MtProperty::ATTR_EXPAND) {
            pProp->setAttr(attr ^ MtProperty::ATTR_EXPAND);
        }
    }
    
    s << MtProperty(this, "mpAttachGeometry", reinterpret_cast<MtObject**>(&mpAttachGeometry), MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "mpAttachModel", reinterpret_cast<MtObject**>(&mpAttachModel), MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_NOINSTANCE, 0);
    s << MtProperty(this, "mBeforeAttachPos0", &mBeforeAttachPos0, MtProperty::ATTR_NOBINARY, 0);
    
    s << MtProperty(this, "Attach", &mAttachMode, MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "Jnt0", &mJointNo0, MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "Jnt1", &mJointNo1, MtProperty::ATTR_NOSERIALIZE, 0);
    if (mpAddonObject != nullptr) {
        MtPropertyList s2;
        mpAddonObject->createProperty(s2);
        for (MtProperty* pProp = s2.begin(); pProp != nullptr; pProp = pProp->getNext()) {
            pProp->setAttr(pProp->getAttr() | MtProperty::ATTR_NOBINARY | MtProperty::ATTR_NOSERIALIZE);
            s << *pProp;
        }
    }
}

MtSphere rGeometry2::cGeometry::getAttachGeometryBySphere() {
    MtSphere ret;
    if (getRegistGeometry() == nullptr) {
        ret = MtSphere(MtVector3::Zero, 0.1f);
        return ret;
    }
    if (getRegistGeometry()->getType() != MtGeomConvex::TYPE_SPHERE) {
        ret = MtSphere(MtVector3::Zero, 1.0f);
        return ret;
    }
    const MtSphere& ConvexOrg = static_cast<MtGeomSphere*>(getRegistGeometry())->mSphere;
    ret = ConvexOrg;
    if (mpAttachModel == nullptr) {
        return ret;
    }
    const MtMatrix AttachMatrix = getAttachMatrix(mJointNo0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
    case ATTACH_TYPE_NULL:
    case ATTACH_TYPE_JOINT_LOCAL:
        ret.pos = MtVector3(ConvexOrg.pos).transform(AttachMatrix);
        break;
    case ATTACH_TYPE_JOINT_POS:
        ret.pos = MtVector3(ConvexOrg.pos) + AttachMatrix.pos();
        break;
    }
    ret.r = mFlgEnableScale ? ConvexOrg.r * AttachScale : ConvexOrg.r;
    return ret;
}

void rGeometry2::cGeometry::setAttachGeometryBySphere(const MtSphere& sphere) {
    MtSphere ret;
    if (getRegistGeometry()->getType() == MtGeomConvex::TYPE_SPHERE) {
        MtSphere& ConvexOrg = static_cast<MtGeomSphere*>(getRegistGeometry())->mSphere;
        if (mpAttachModel == nullptr) {
            ConvexOrg = sphere;
            return;
        }
        const MtMatrix AttachMatrix = getAttachMatrix(mJointNo0);
        const f32 AttachScale = getAttachScaleMaxElement();
        switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
        {
            const MtMatrix t0 = AttachMatrix.inverse();
            ConvexOrg.pos = MtVector3(sphere.pos).transform(t0);
            break;
        }
        case ATTACH_TYPE_JOINT_POS:
            ConvexOrg.pos = MtVector3(sphere.pos) - AttachMatrix.pos();
            break;
        }
        ConvexOrg.r = mFlgEnableScale ? sphere.r / AttachScale : sphere.r;
    }
}

MtCapsule rGeometry2::cGeometry::getAttachGeometryByCapsule() {
    MtCapsule ret;
    if (getRegistGeometry() == nullptr) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 0.1f);
        return ret;
    }
    if (getRegistGeometry()->getType() != MtGeomConvex::TYPE_CAPSULE) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 1.0f);
        return ret;
    }
    const MtCapsule& ConvexOrg = static_cast<MtGeomCapsule*>(getRegistGeometry())->mCapsule;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix0 = getAttachMatrix(mJointNo0);
    const MtMatrix AttachMatrix1 = getAttachMatrix(mJointNo1);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ret.p0 = ConvexOrg.p0.transform(AttachMatrix0);
            ret.p1 = ConvexOrg.p1.transform(AttachMatrix1);
            break;
        case ATTACH_TYPE_JOINT_POS:
            ret.p0 = ConvexOrg.p0 + AttachMatrix0.pos();
            ret.p1 = ConvexOrg.p1 + AttachMatrix1.pos();
            break;
    }
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    return ret;
}

void rGeometry2::cGeometry::setAttachGeometryByCapsule(const MtCapsule& capsule) {
    MtCapsule ret;
    if (getRegistGeometry()->getType() == MtGeomConvex::TYPE_CAPSULE) {
        MtCapsule& ConvexOrg = static_cast<MtGeomCapsule*>(getRegistGeometry())->mCapsule;
        if (mpAttachModel == nullptr) {
            ConvexOrg = capsule;
            return;
        }
        const MtMatrix AttachMatrix0 = getAttachMatrix(mJointNo0);
        const MtMatrix AttachMatrix1 = getAttachMatrix(mJointNo1);
        const f32 AttachScale = getAttachScaleMaxElement();
        switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
        {
            const MtMatrix inv0 = AttachMatrix0.inverse();
            ConvexOrg.p0 = MtVector3(capsule.p0).transform(inv0);
            const MtMatrix inv1 = AttachMatrix1.inverse();
            ConvexOrg.p1 = MtVector3(capsule.p1).transform(inv1);
            break;
        }
        case ATTACH_TYPE_JOINT_POS:
            ConvexOrg.p0 = capsule.p0 - AttachMatrix0.pos();
            ConvexOrg.p1 = capsule.p1 - AttachMatrix1.pos();
            break;
        }
        ConvexOrg.r = mFlgEnableScale ? capsule.r / AttachScale : capsule.r;
    }
}

MtOBB rGeometry2::cGeometry::getAttachGeometryByOBB() {
    MtOBB ret;
    if (getRegistGeometry() == nullptr) {
        ret = MtOBB(MtVector3(0.1f, 0.1f, 0.1f), MtMatrix::Identity);
        return ret;
    }
    if (getRegistGeometry()->getType() != MtGeometry::TYPE_OBB) {
        ret = MtOBB(MtVector3::One, MtMatrix::Identity);
        return ret;
    }
    const MtOBB& ConvexOrg = static_cast<MtGeomOBB*>(getRegistGeometry())->mOBB;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix = getAttachMatrix(mJointNo0);
    const MtVector3 AttachScale = mpAttachModel != nullptr && mFlgEnableScale ? MtVector3(mpAttachModel->getScale().x, mpAttachModel->getScale().y, mpAttachModel->getScale().z) : MtVector3::One;
    if (mAttachMode == 0 || mAttachMode == 2) {
        ret.coord = ConvexOrg.coord * AttachMatrix;
    } else if (mAttachMode == 1) {
        ret.coord = ConvexOrg.coord;
        ret.coord.m[3] += AttachMatrix.m[3];
        ret.coord.m[3].w = 1.0f;
    }
    if (mFlgEnableScale) {
        ret.extent = ConvexOrg.extent * AttachScale;
    } else {
        ret.extent = ConvexOrg.extent;
    }
    return ret;
}

void rGeometry2::cGeometry::setAttachGeometryByOBB(const MtOBB& obb) {
    if (getRegistGeometry()->getType() != MtGeometry::TYPE_OBB) {
        return;
    }
    MtOBB& ConvexOrg = static_cast<MtGeomOBB*>(getRegistGeometry())->mOBB;
    if (mpAttachModel == nullptr) {
        ConvexOrg = obb;
        return;
    }
    const MtMatrix AttachMatrix = getAttachMatrix(mJointNo0);
    const MtVector3 AttachScale = mpAttachModel != nullptr && mFlgEnableScale ? MtVector3(mpAttachModel->getScale()) : MtVector3(MtVector3::One);
    switch (mAttachMode) {
    case 0:
    case 2:
        ConvexOrg.coord = obb.coord * AttachMatrix.inverse();
        break;
    case 1:
        ConvexOrg.coord = obb.coord;
        ConvexOrg.coord.m[3] = obb.coord.m[3] - AttachMatrix.m[3];
        ConvexOrg.coord.m[3].w = 1.0f;
        break;
    }
    ConvexOrg.extent = mFlgEnableScale ? obb.extent * AttachScale : obb.extent;
}

MtCylinder rGeometry2::cGeometry::getAttachGeometryByCylinder() {
    MtCylinder ret;
    if (getRegistGeometry() == nullptr) {
        ret = MtCylinder(MtVector3::Zero, MtVector3::One, 0.1f);
        return ret;
    }
    if (getRegistGeometry()->getType() != MtGeomConvex::TYPE_CYLINDER) {
        ret = MtCylinder(MtVector3::Zero, MtVector3::One, 1.0f);
        return ret;
    }
    const MtCylinder& ConvexOrg = static_cast<MtGeomCylinder*>(getRegistGeometry())->mCylinder;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix0 = getAttachMatrix(mJointNo0);
    const MtMatrix AttachMatrix1 = getAttachMatrix(mJointNo0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ret.p0 = ConvexOrg.p0.transform(AttachMatrix0);
            ret.p1 = ConvexOrg.p1.transform(AttachMatrix1);
            break;
        case ATTACH_TYPE_JOINT_POS:
            ret.p0 = ConvexOrg.p0 + AttachMatrix0.pos();
            ret.p1 = ConvexOrg.p1 + AttachMatrix1.pos();
            break;
    }
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    return ret;
}

void rGeometry2::cGeometry::setAttachGeometryByCylinder(const MtCylinder& cylinder) {
    MtCylinder ret;
    if (getRegistGeometry()->getType() == MtGeomConvex::TYPE_CYLINDER) {
        MtCylinder& ConvexOrg = static_cast<MtGeomCylinder*>(getRegistGeometry())->mCylinder;
        if (mpAttachModel == nullptr) {
            ConvexOrg = cylinder;
            return;
        }
        const MtMatrix AttachMatrix = getAttachMatrix(mJointNo0);
        const f32 AttachScale = getAttachScaleMaxElement();
        switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
        case ATTACH_TYPE_JOINT_LOCAL:
            ConvexOrg.p0 = cylinder.p0.transform(AttachMatrix.inverse());
            ConvexOrg.p1 = cylinder.p1.transform(AttachMatrix.inverse());
            break;
        case ATTACH_TYPE_JOINT_POS:
            ConvexOrg.p0 = cylinder.p0 - AttachMatrix.pos();
            ConvexOrg.p1 = cylinder.p1 - AttachMatrix.pos();
            break;
        }
        ConvexOrg.r = mFlgEnableScale ? cylinder.r / AttachScale : cylinder.r;
    }
}

MtSphere rGeometry2::cGeometry::getAttachGeometryByLineSweptSpherePos1Sphere() {
    MtCapsule SweptCapsule = getAttachGeometryByLineSweptSphere();
    return SweptCapsule.getSpherePoint1();
}

void rGeometry2::cGeometry::setAttachGeometryByLineSweptSpherePos1Sphere(const MtSphere& sphere) {
    MtCapsule SetCapsule;
    SetCapsule.p0 = MtVector3(sphere.pos.x, sphere.pos.y, sphere.pos.z);
    SetCapsule.p1 = MtVector3(sphere.pos.x, sphere.pos.y, sphere.pos.z);
    SetCapsule.r = sphere.r;
    setAttachGeometryByLineSweptSphere(SetCapsule);
}

bool rGeometry2::cGeometry::load(MtDataReader& r, MtStream& in) {
    // workaround
    extern u16 t0(MtObject*) __asm__("_ZN10nCollision21getAddonObjectVersionEP8MtObject");
    if (mpAddonObject != nullptr) {
        delete mpAddonObject;
        mpAddonObject = nullptr;
    }
    if (!nCollision::cGeometry::load(r, in)) {
        return false;
    }
    mAttachMode = r.readU8();
    mJointNo0 = r.readU8();
    mJointNo1 = r.readU8();
    mFlgEnableScale = r.readU8() == 1;
    const u32 DtiID = r.readU32();
    if (DtiID != 0) {
        const MtDTI* pAddonObjectDti = MtDTI::from(DtiID);
        if (pAddonObjectDti == nullptr) {
            return false;
        }
        mpAddonObject = pAddonObjectDti->newInstance();
        if (mpAddonObject == nullptr) {
            return false;
        }
        r.seek(0, MtStream::ORG_CURRENT);
        MtSerializer sz(0x10000);
        const u16 Version = t0(mpAddonObject);
        if (sz.deserializeBinary(in, Version, mpAddonObject, MtSerializer::MODE_USER) == nullptr) {
            return false;
        }
    }
    return true;
}

bool rGeometry2::cGeometry::save(MtDataWriter& w, MtStream& out) {
    // workaround
    extern u16 t0(MtObject*) __asm__("_ZN10nCollision21getAddonObjectVersionEP8MtObject");
    if (mpGeometry != nullptr && mpGeometry->getType() == MtGeometry::TYPE_LINESWEPTSPHERE) {
        MtGeomLineSweptSphere* pSweptSphere = static_cast<MtGeomLineSweptSphere*>(mpGeometry);
        pSweptSphere->mCapsule.p0 = pSweptSphere->mCapsule.p1;
    }
    if (!nCollision::cGeometry::save(w, out)) {
        return false;
    }
    w.writeU8(mAttachMode);
    w.writeU8(mJointNo0);
    w.writeU8(mJointNo1);
    w.writeU8(mFlgEnableScale);
    if (mpAddonObject != nullptr) {
        w.writeU32(mpAddonObject->getDTI().getID());
        w.flush();
        MtSerializer sz(0x10000);
        const u16 Version = t0(mpAddonObject);
        if (!sz.serializeBinary(out, Version, mpAddonObject, MtSerializer::MODE_USER, &mpAddonObject->getDTI())) {
            return false;
        }
    } else {
        w.writeU32(0);
    }
    return true;
}

void rGeometry2::cGeometry::move() {
    if (!mFlgActive) {
        return;
    }
    updateAttachGeometry();
    updateBoundingAABB();
}

void rGeometry2::cGeometry::updateAttachGeometry() {
    if (getRegistGeometry() == nullptr) {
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
        mpAttachGeometry->copy(*getRegistGeometry());
        nCollision::cGeometry::updateBoundingAABB();
        break;
    }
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

void rGeometry2::cGeometry::updateBoundingAABB() {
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
        nCollision::cGeometry::updateBoundingAABB();
        break;
    }
}

MtCapsule rGeometry2::cGeometry::getAttachGeometryByLineSweptSphere() {
    MtCapsule ret;
    if (getRegistGeometry() == nullptr) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 0.1f);
        return ret;
    }
    if (getRegistGeometry()->getType() != MtGeomConvex::TYPE_LINESWEPTSPHERE) {
        ret = MtCapsule(MtVector3::Zero, MtVector3::One, 1.0f);
        return ret;
    }
    const MtCapsule& ConvexOrg = static_cast<MtGeomLineSweptSphere*>(getRegistGeometry())->mCapsule;
    if (mpAttachModel == nullptr) {
        return ConvexOrg;
    }
    ret = ConvexOrg;
    const MtMatrix AttachMatrix0 = getAttachMatrix(mJointNo0);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
    case ATTACH_TYPE_NULL:
    case ATTACH_TYPE_JOINT_LOCAL:
        ret.p0 = mBeforeAttachPos0;
        ret.p1 = ConvexOrg.p1.transform(AttachMatrix0);
        break;
    case ATTACH_TYPE_JOINT_POS:
        ret.p0 = mBeforeAttachPos0;
        ret.p1 = ConvexOrg.p1 + AttachMatrix0.pos();
        break;
    }
    ret.r = mFlgEnableScale ? AttachScale * ConvexOrg.r : ConvexOrg.r;
    return ret;
}

void rGeometry2::cGeometry::evGeometryTypeChange() {
    if (mpAttachGeometry != nullptr) {
        delete mpAttachGeometry;
        mpAttachGeometry = nullptr;
    }
    MtGeomConvex* pParentGeometry = getRegistGeometry();
    if (pParentGeometry == nullptr) {
        return;
    }
    mpAttachGeometry = static_cast<MtGeomConvex*>(pParentGeometry->getDTI().newInstance());
    mpAttachGeometry->copy(*pParentGeometry);
}

void rGeometry2::cGeometry::copy(const nCollision::cObjectBase& src) {
    if (!src.isKindOf(DTI)) {
        return;
    }
    const cGeometry& MySrc = static_cast<const cGeometry&>(src);
    nCollision::cGeometry::copy(src);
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
    } else {
        if (mpAttachGeometry != nullptr) {
            delete mpAttachGeometry;
            mpAttachGeometry = nullptr;
        }
    }
    mAttachMode = MySrc.mAttachMode;
    mJointNo0 = MySrc.mJointNo0;
    mJointNo1 = MySrc.mJointNo1;
    mFlgEnableScale = MySrc.mFlgEnableScale;
    if (mpAddonObject != nullptr && MySrc.mpAddonObject != nullptr && mpAddonObject->getDTI().getID() == MySrc.mpAddonObject->getDTI().getID()) {
        MtPropertyList s_dest;
        MtPropertyList s_src;
        mpAddonObject->createProperty(s_dest);
        MySrc.mpAddonObject->createProperty(s_src);
        MtProperty* pPropDest = s_dest.begin();
        MtProperty* pPropSrc = s_src.begin();
        while (pPropDest != nullptr && pPropSrc != nullptr) {
            pPropDest->copy(*pPropSrc);
            pPropDest = pPropDest->getNext();
            pPropSrc = pPropSrc->getNext();
        }
    } else {
        if (mpAddonObject != nullptr) {
            delete mpAddonObject;
            mpAddonObject = nullptr;
        }
        if (MySrc.mpAddonObject != nullptr) {
            mpAddonObject = ::nCollision::createCloneObject(MySrc.mpAddonObject, false, 3);
        }
    }
    mpAttachModel = MySrc.mpAttachModel;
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

void rGeometry2::cGeometry::setAttachGeometryByLineSweptSphere(const MtCapsule& capsule) {
    MtCapsule ret;
    if (getRegistGeometry()->getType() != MtGeomConvex::TYPE_LINESWEPTSPHERE) {
        return;
    }
    MtCapsule& ConvexOrg = static_cast<MtGeomLineSweptSphere*>(getRegistGeometry())->mCapsule;
    if (mpAttachModel == nullptr) {
        ConvexOrg = capsule;
        return;
    }
    const MtMatrix AttachMatrix0 = getAttachMatrix(mJointNo0);
    const MtMatrix AttachMatrix1 = getAttachMatrix(mJointNo1);
    const f32 AttachScale = getAttachScaleMaxElement();
    switch (mAttachMode) {
    case ATTACH_TYPE_NULL:
    case ATTACH_TYPE_JOINT_LOCAL:
        mBeforeAttachPos0 =
            ConvexOrg.p0 =
            ConvexOrg.p1 =
            capsule.p1.transform(AttachMatrix0.inverse());
        break;
    case ATTACH_TYPE_JOINT_POS:
        mBeforeAttachPos0 =
            ConvexOrg.p0 =
            ConvexOrg.p1 =
            capsule.p1 - AttachMatrix0.pos();
        break;
    }
    ConvexOrg.r = mFlgEnableScale ? capsule.r / AttachScale : capsule.r;
}

MtMatrix rGeometry2::cGeometry::getAttachMatrix(u8 JointIndex) {
    if (mpAttachModel != nullptr) {
        switch (mAttachMode) {
        case ATTACH_TYPE_NULL:
            return MtMatrix(mpAttachModel->getQuat(), mpAttachModel->getWorldPos());
        case ATTACH_TYPE_JOINT_POS:
        case ATTACH_TYPE_JOINT_LOCAL: {
            uModel::Joint* pAttachJoint = mpAttachModel->getJointFromNo(JointIndex);
            if (pAttachJoint != nullptr) {
                return pAttachJoint->mWmat;
            }
            break;
        }
        }
    }
    return MtMatrix::Identity;
}

MtObject* rGeometry2::cGeometryArray::MyDTI::newInstance() const {
    // workaround
    return new (::MtMemoryAllocator::getAllocator(::rGeometry2::cGeometryArray::DTI)->memAlloc(sizeof(rGeometry2::cGeometryArray), 16u, ::rGeometry2::cGeometryArray::DTI.getID())) rGeometry2::cGeometryArray(&rGeometry2::cGeometry::DTI);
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

bool rGeometry2::cGeometryArray::load(MtDataReader& r, MtStream& in) {
    // workaround
    extern u16 t0(MtObject*) __asm__("_ZN10nCollision21getAddonObjectVersionEP8MtObject");
    if (mpAddonObject != nullptr) {
        delete mpAddonObject;
        mpAddonObject = nullptr;
    }
    if (!nCollision::cCollisionNode::load(r, in)) {
        return false;
    }
    mFlgEnableSequence = r.readU8() == 1;
    mMotionListIndex = r.readU8();
    mSequenceIndex = r.readU8();
    mTargetSequenceBitIndex = r.readU8();
    const u32 DtiID = r.readU32();
    if (DtiID != 0) {
        const MtDTI* pAddonObjectDti = MtDTI::from(DtiID);
        if (pAddonObjectDti == nullptr) {
            return false;
        }
        mpAddonObject = pAddonObjectDti->newInstance();
        if (mpAddonObject == nullptr) {
            return false;
        }
        r.seek(0, MtStream::ORG_CURRENT);
        MtSerializer sz(0x10000);
        const u16 Version = t0(mpAddonObject);
        if (sz.deserializeBinary(in, Version, mpAddonObject, MtSerializer::MODE_USER) == nullptr) {
            return false;
        }
    }
    return true;
}

bool rGeometry2::cGeometryArray::save(MtDataWriter& w, MtStream& out) {
    // workaround
    extern u16 t0(MtObject*) __asm__("_ZN10nCollision21getAddonObjectVersionEP8MtObject");
    if (!nCollision::cCollisionNode::save(w, out)) {
        return false;
    }
    w.writeU8(mFlgEnableSequence);
    w.writeU8(mMotionListIndex);
    w.writeU8(mSequenceIndex);
    w.writeU8(mTargetSequenceBitIndex);
    if (mpAddonObject != nullptr) {
        w.writeU32(mpAddonObject->getDTI().getID());
        w.flush();
        MtSerializer sz(0x10000);
        const u16 Version = t0(mpAddonObject);
        if (!sz.serializeBinary(out, Version, mpAddonObject, MtSerializer::MODE_USER, &mpAddonObject->getDTI())) {
            return false;
        }
    } else {
        w.writeU32(0);
    }
    return true;
}

void rGeometry2::cGeometryArray::copy(const nCollision::cObjectBase& src) {
    copyEx(static_cast<const nCollision::cCollisionNode&>(src), false, true);
}

void rGeometry2::cGeometryArray::copyEx(const nCollision::cCollisionNode& src, bool FlgSkipEditDTI, bool FlgGeometryInsideDataCopy) {
    // workaround
    extern MtObject* t0(MtObject*, bool, u32) __asm__("_ZN10nCollision17createCloneObjectEP8MtObjectbj");
    if (!src.isKindOf(DTI)) {
        return;
    }
    const cGeometryArray& MySrc = static_cast<const cGeometryArray&>(src);
    nCollision::cCollisionNode::copyEx(src, FlgSkipEditDTI, FlgGeometryInsideDataCopy);
    if (mpAddonObject != nullptr && MySrc.mpAddonObject != nullptr && mpAddonObject->getDTI().getID() == MySrc.mpAddonObject->getDTI().getID()) {
        MtPropertyList s_dest;
        MtPropertyList s_src;
        mpAddonObject->createProperty(s_dest);
        MySrc.mpAddonObject->createProperty(s_src);
        MtProperty* pPropDest = s_dest.begin();
        MtProperty* pPropSrc = s_src.begin();
        while (pPropDest != nullptr && pPropSrc != nullptr) {
            pPropDest->copy(*pPropSrc);
            pPropDest = pPropDest->getNext();
            pPropSrc = pPropSrc->getNext();
        }
    } else {
        if (mpAddonObject != nullptr) {
            delete mpAddonObject;
            mpAddonObject = nullptr;
        }
        if (MySrc.mpAddonObject != nullptr) {
            mpAddonObject = t0(MySrc.mpAddonObject, false, 3);
        }
    }
    mFlgEnableSequence = MySrc.mFlgEnableSequence;
    mMotionListIndex = MySrc.mMotionListIndex;
    mSequenceIndex = MySrc.mSequenceIndex;
    mTargetSequenceBitIndex = MySrc.mTargetSequenceBitIndex;
    mBeforeSequenceMotionNo = MySrc.mBeforeSequenceMotionNo;
    mBeforeSequenceFrameIndex = MySrc.mBeforeSequenceFrameIndex;
}

void rGeometry2::cGeometryArray::move() {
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

void rGeometry2::cGeometryArray::setAttachModel(uModel* pAttachModel) {
    mpAttachModel = pAttachModel;
    const u32 GeometryNum = mGeometryArray.mLength;
    if (GeometryNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            nCollision::cGeometry* t0 = getGeometryClass(i0_3);
            if (t0 != nullptr) {
                cGeometry* pNowGeometry = static_cast<cGeometry*>(t0);
                pNowGeometry->mpAttachModel = pAttachModel;
            }
            if (GeometryNum != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void rGeometry2::cGeometryArray::restoreSweptSphere() {
    const u32 GeometryNum = mGeometryArray.length();
    for (u32 i = 0; i < GeometryNum; i++) {
        cGeometry* pNowGeometry = static_cast<cGeometry*>(getGeometryClass(i));
        if (pNowGeometry == nullptr) {
            continue;
        }
        pNowGeometry->restoreSweptSphere();
    }
}

MtObject* rGeometry2::MyDTI::newInstance() const {
    return new (16u) rGeometry2;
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

const MtDTI& rGeometry2::cGeometry::getDTI() const {
    return rGeometry2::cGeometry::DTI;
}

const MtDTI& rGeometry2::cGeometryArray::getDTI() const {
    return rGeometry2::cGeometryArray::DTI;
}

const MtDTI& rGeometry2::getDTI() const {
    return rGeometry2::DTI;
}

inline rGeometry2::cGeometry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGeometry2::cGeometry::MyDTI rGeometry2::cGeometry::DTI("rGeometry2::cGeometry", &::nCollision::cGeometry::DTI, 112ul, 0u, 0u);

inline rGeometry2::cGeometryArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGeometry2::cGeometryArray::MyDTI rGeometry2::cGeometryArray::DTI("rGeometry2::cGeometryArray", &::nCollision::cCollisionNode::DTI, 160ul, 0u, 0u);

inline rGeometry2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rGeometry2::MyDTI rGeometry2::DTI("rGeometry2", &::cResource::DTI, 136ul, 0u, 0u);

inline f32 rGeometry2::cGeometry::getAttachScaleMaxElement() {
    if (mpAttachModel != nullptr && mFlgEnableScale) {
        const MtVector3& scale = mpAttachModel->getScale();
        f32 element = scale.y > scale.x ? scale.y : scale.x;
        return scale.z > element ? scale.z : element;
    }
    return 1.0f;
}

inline void rGeometry2::cGeometry::restoreSweptSphere() {
    if (getRegistGeometry() == nullptr || mpGeometry->getType() != MtGeometry::TYPE_LINESWEPTSPHERE) {
        return;
    }
    MtGeomLineSweptSphere* t0 = static_cast<MtGeomLineSweptSphere*>(mpAttachGeometry);
    MtCapsule t1 = getAttachGeometryByLineSweptSphere();
    t0->mCapsule = t1;
    MtVector3 t2 = t0->mCapsule.p1;
    t0->mCapsule.p0 = t2;
    mBeforeAttachPos0 = t2;
}

