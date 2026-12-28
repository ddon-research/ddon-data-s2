// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cAreaHit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "sAreaHit.h"
#include "sPlayerManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline AreaHitShape::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

AreaHitShape::MyDTI AreaHitShape::DTI("AreaHitShape", &::MtObject::DTI, 80ul, 0u, 0u);

inline cAreaHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAreaHit::MyDTI cAreaHit::DTI("cAreaHit", &::MtObject::DTI, 160ul, 0u, 0u);

MtObject* AreaHitShape::MyDTI::newInstance() const {
    return new (16u) AreaHitShape;
}

void* AreaHitShape::operator new(size_t sz, u32 align) {
    return AreaHitShape::getAllocator()->memAlloc(sz, align, AreaHitShape::DTI.getID());
}

void* AreaHitShape::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

MtObject* cAreaHit::MyDTI::newInstance() const {
    return new (16u) cAreaHit;
}

cAreaHit::~cAreaHit() {
    if (mpShape != nullptr) {
        delete mpShape;
        mpShape = nullptr;
    }
    mbEnable = false;
}

void cAreaHit::createProperty(MtPropertyList& s) {
}

MtUI* cAreaHit::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cAreaHit::setup(AREAHIT_SHAPE_TYPE_ENUM type, MtObject* pOwner) {
    mpOwner = pOwner;
    if (pOwner != nullptr) {
        mOwnerId = pOwner->getDTI().getID();
    }
    mbEnable = true;
    mbFix = false;
    mAttr = 0;
    mDetect = 0;
    mWorld.x = MtVector3::Zero.x;
    mWorld.y = MtVector3::Zero.y;
    mWorld.z = MtVector3::Zero.z;
    mWorld.pad_ = 0.0f;
    mLocal.x = MtVector3::Zero.x;
    mLocal.y = MtVector3::Zero.y;
    mLocal.z = MtVector3::Zero.z;
    mLocal.pad_ = 0.0f;
    mRotate.x = MtVector3::Zero.x;
    mRotate.y = MtVector3::Zero.y;
    mRotate.z = MtVector3::Zero.z;
    mCkRange = 0.0f;
    mCkToward = 0.0f;
    mRotate.pad_ = 0.0f;
    mCkAngle = 0.0f;
    if (mpShape != nullptr) {
        delete mpShape;
        mpShape = nullptr;
    }
    mpShape = AreaHitShape::createShape(type);
}

AreaHitShape* AreaHitShape::createShape(AREAHIT_SHAPE_TYPE_ENUM e) {
    ZShape* pzs = nullptr;
    switch (e) {
    case AREAHIT_SHAPE_TYPE_BOX:
        pzs = new (16u) nZone::ShapeInfoArea;
        break;
    case AREAHIT_SHAPE_TYPE_SPHERE:
        pzs = new (16u) nZone::ShapeInfoSphere;
        break;
    case AREAHIT_SHAPE_TYPE_CYLINDER: {
        nZone::ShapeInfoCylinder* p = new (16u) nZone::ShapeInfoCylinder;
        MtCylinder cyl;
        cyl.p0 = MtVector3::Zero;
        cyl.p1 = MtVector3(0.0f, 100.0f, 0.0f);
        p->setParam(cyl);
        pzs = p;
        break;
    }
    case AREAHIT_SHAPE_TYPE_CONE:
        pzs = new (16u) nZone::ShapeInfoCone;
        break;
    case AREAHIT_SHAPE_TYPE_AABB:
        pzs = new (16u) nZone::ShapeInfoAABB;
        break;
    case AREAHIT_SHAPE_TYPE_OBB:
        pzs = new (16u) nZone::ShapeInfoOBB;
        break;
    default:
        break;
    }
    if (pzs != nullptr) {
        AreaHitShape* pShape = new (16u) AreaHitShape;
        pShape->setZone(pzs);
        return pShape;
    }
    return nullptr;
}

void cAreaHit::final() {
    if (mpShape != nullptr) {
        delete mpShape;
        mpShape = nullptr;
    }
    mbEnable = false;
}

void cAreaHit::move() {
    mDetect = 0;
    update();
    if ((mAttr & 31u) != 0) {
        if ((sPlayerManager::mpInstance)->sPlayerManager::getMyPlayer() != nullptr) {
            if (collide(static_cast<uDDOModel*>((sPlayerManager::mpInstance)->sPlayerManager::getMyPlayer()))) {
                mDetect = mDetect | 17u;
            }
        }
    }
    if ((mAttr & 1024u) == 0) {
        return;
    }
    if (!collide(static_cast<uDDOModel*>(nullptr))) {
        return;
    }
    mDetect = mDetect | 1024u;
}

void cAreaHit::update() {
    if (!mbEnable || mpOwner == nullptr || mpShape == nullptr) {
        return;
    }
    mpShape->setAngFlag((mAttr & 0x2000000) != 0);
    uCoord* p = static_cast<uCoord*>(mpOwner->cast(uCoord::DTI));
    if (p == nullptr) {
        return;
    }
    if (!p->isEnable()) {
        mpOwner = nullptr;
        return;
    }
    if ((mAttr & 0x2000000) != 0) {
        mpShape->setCkRange(mCkRange);
    }
    if ((mAttr & 0x20000000) != 0) {
        MtVector3 rot;
        if (p->mpParent == nullptr) {
            rot = p->getAngle();
        } else {
            MtMatrix mat = p->mWmat;
            rot = mat.eulerAngleZXY();
        }
        mRotate = rot;
        if ((mAttr & 0x2000000) != 0) {
            mpShape->setCkAngle(mRotate.y + mCkAngle);
        }
        if ((mAttr & 0x80000000) == 0) {
            mAttr &= ~0x20000000;
        }
    }
}

__attribute__((weak)) void cAreaHit::copyShape(AreaHitShape* pShape) {
    DDON_STUB("cAreaHit::copyShape")
    /* stub */
}

AREAHIT_SHAPE_TYPE_ENUM AreaHitShape::getShapeType() const {
    if (mpZone != nullptr) {
        switch (static_cast<unsigned int>(mpZone->getShapeType() - 1)) {
            case 0:
            {
                return AREAHIT_SHAPE_TYPE_BOX;
            }
            case 1:
            {
                return AREAHIT_SHAPE_TYPE_AABB;
            }
            case 2:
            {
                return AREAHIT_SHAPE_TYPE_OBB;
            }
            case 3:
            {
                return AREAHIT_SHAPE_TYPE_SPHERE;
            }
            case 5:
            {
                return AREAHIT_SHAPE_TYPE_CYLINDER;
            }
            case 9:
            {
                return AREAHIT_SHAPE_TYPE_CONE;
            }
            default:
            {
                return AREAHIT_SHAPE_TYPE_NONE;
            }
        }
    } else {
        return AREAHIT_SHAPE_TYPE_NONE;
    }
}

MtVector3 AreaHitShape::getCenter() const {
    if (mpZone == nullptr) {
        return MtVector3::Zero;
    }
    switch (mpZone->getShapeType()) {
    case nZone::ShapeInfoBase::SHAPE_TYPE_AREA: {
        nZone::ShapeInfoArea* pArea = static_cast<nZone::ShapeInfoArea*>(mpZone);
        MtVector3 pos = pArea->calcCenter();
        pos.y -= pArea->getHeight() * 0.5f;
        return pos;
    }
    case nZone::ShapeInfoBase::SHAPE_TYPE_AABB: {
        nZone::ShapeInfoAABB* pAABB = static_cast<nZone::ShapeInfoAABB*>(mpZone);
        MtVector3 pos = pAABB->getCenterPos();
        pos.y = pAABB->mAABB.minpos.y;
        return pos;
    }
    case nZone::ShapeInfoBase::SHAPE_TYPE_OBB: {
        nZone::ShapeInfoOBB* pOBB = static_cast<nZone::ShapeInfoOBB*>(mpZone);
        MtOBB obb = pOBB->mOBB;
        MtVector3 pos(obb.coord.m[3]);
        pos.y -= obb.extent.y;
        return pos;
    }
    case nZone::ShapeInfoBase::SHAPE_TYPE_CONE: {
        nZone::ShapeInfoCone* pCone = static_cast<nZone::ShapeInfoCone*>(mpZone);
        return pCone->mPos;
    }
    case nZone::ShapeInfoBase::SHAPE_TYPE_CYLINDER: {
        nZone::ShapeInfoCylinder* pCyl = static_cast<nZone::ShapeInfoCylinder*>(mpZone);
        return pCyl->mCylinder.p0;
    }
    default:
        return mpZone->getCenterPos();
    }
}

bool cAreaHit::collide(uDDOModel* pObj) {
    f32 ang = 0.0f;
    MtVector3 pos = MtVector3::Zero;
    MtVector3 underPos = MtVector3::Zero;
    if ((mAttr & 1024u) != 0) {
        getTargetPos(mpSpTarget, &pos, &underPos);
        if (mpSpTarget != nullptr) {
            ang = mpSpTarget->getAngle().y;
        }
    } else {
        getTargetPos(pObj, &pos, &underPos);
        ang = pObj->getAngle().y;
    }
    if (mpShape != nullptr) {
        // workaround
        const MtAABB* t1 = reinterpret_cast<const MtAABB*>(mpShape + 1) - 1;
        if (pos.x < t1->minpos.x || pos.z < t1->minpos.z || pos.x > t1->maxpos.x || pos.z > t1->maxpos.z || pos.y < t1->minpos.y || pos.y > t1->maxpos.y) {
            return false;
        }
    }
    if ((mAttr & 0x4000000u) != 0) {
        if (!checkToward(pObj)) {
            return false;
        }
    }
    bool f = collide(pos, ang);
    return f;
}

void cAreaHit::getTargetPos(uDDOModel* pObj, MtVector3* pTargetPos, MtVector3* pTargetUnderPos) const {
    MtVector3 pos = MtVector3::Zero;
    if (pObj != nullptr) {
        if ((mAttr & 0x100000u) != 0) {
            uModel::Joint* p = pObj->getJointFromNo(mRefJointNo);
            if (p != nullptr) {
                pos = p->mWmat.m[3];
            }
        } else if ((mAttr & 0x200000u) != 0) {
            pos = mRefPos;
        } else {
            pos = pObj->getWorldPos();
        }
        if (mRotate == MtVector3::Zero) {
            pos -= mWorld;
        } else {
            MtMatrix mat;
            mat.setRotateZXY(mRotate);
            mat.m[3] = MtVector4(mWorld, 1.0f);
            pos = pos.transformCoord(mat.inverse());
        }
        pos.y += 25.0f;
        if (pTargetUnderPos != nullptr) {
            *pTargetUnderPos = pos;
        }
        if ((mAttr & 0x1000000u) != 0) {
            MtMatrix mtx;
            mtx.setRotateZXY(pObj->getAngle());
            MtVector3 offset = MtVector3::AxisZ;
            offset = offset.transformNormal(mtx);
            offset *= 55.0f;
            pos += offset;
        }
        if (pTargetPos != nullptr) {
            *pTargetPos = pos;
        }
    }
}

bool cAreaHit::collide(const MtVector3& pos, f32 ang) {
    if (isEnable()) {
        if (mpShape != nullptr) {
            if ((mAttr & 0x2000000u) != 0) {
                if (mpShape->mAngleFlag) {
                    if (((ang - mpShape->mCheckAngle) + (mpShape->mCheckRange * 0.5f)) >= 0.0f) {
                        if ((mpShape->mCheckRange > (((ang - mpShape->mCheckAngle) + (mpShape->mCheckRange * 0.5f)) - (6.2831855f * static_cast<float>(static_cast<int>(((ang - mpShape->mCheckAngle) + (mpShape->mCheckRange * 0.5f)) / 6.2831855f))))) && (mpShape->mpZone != nullptr)) {
                            return mpShape->mpZone->isHit(pos);
                        }
                    } else {
                        if ((mpShape->mCheckRange > (6.2831855f + (((ang - mpShape->mCheckAngle) + (mpShape->mCheckRange * 0.5f)) - (6.2831855f * static_cast<float>(static_cast<int>(((ang - mpShape->mCheckAngle) + (mpShape->mCheckRange * 0.5f)) / 6.2831855f)))))) && (mpShape->mpZone != nullptr)) {
                            return mpShape->mpZone->isHit(pos);
                        }
                    }
                    return false;
                } else {
                    if (mpShape->mpZone == nullptr) {
                        return false;
                    } else {
                        return mpShape->mpZone->isHit(pos);
                    }
                }
            } else {
                if (mpShape->mpZone != nullptr) {
                    return mpShape->mpZone->isHit(pos);
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool AreaHitShape::hitCheck(const MtVector3& tarPos) const {
    if (mpZone != nullptr) {
        return mpZone->isHit(tarPos);
    } else {
        return false;
    }
}

bool cAreaHit::checkToward(const uDDOModel* pObj) {
    if (mpShape == nullptr || pObj == nullptr) {
        return false;
    }
    MtMatrix mat = pObj->getWorldMatrix(-1);
    MtVector3 pos(mat.m[3]);
    f32 ang = mat.eulerAngleZXY().y;
    f32 y = sAreaHit::yaw(getCenter() - pos);
    f32 c = nDDOMath::calcAngLimit(y - ang);
    return fabsf(c) < mpShape->getCkToward() * 0.5f;
}

MtVector3 cAreaHit::getCenter() const {
    if (mpShape != nullptr) {
        MtVector3 frame56(mpShape->getCenter());
        return MtVector3(mWorld.x + frame56.x, mWorld.y + frame56.y, mWorld.z + frame56.z);
    } else {
        return mWorld;
    }
}

void AreaHitShape::setCenter(const MtVector3& pos) {
    if (mpZone == nullptr) {
        return;
    }
    MtVector3 ctr = getCenter();
    MtVector3 dif = pos - ctr;
    if (dif != MtVector3::Zero) {
        mpZone->applyWorldOffset(dif);
        mZoneBoundingBox = mpZone->getAABB();
    }
}

ZShape* AreaHitShape::getZone() const {
    return mpZone;
}

void cAreaHit::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    AreaHitShape* t0 = mpShape;
    if (t0 == nullptr) {
        return;
    }
    if (t0->mpZone == nullptr) {
        return;
    }
    t0->mpZone->applyWorldOffset(offset);
    MtAABB frame72(t0->mpZone->getAABB());
    t0->mZoneBoundingBox.minpos.x = frame72.minpos.x;
    t0->mZoneBoundingBox.minpos.y = frame72.minpos.y;
    t0->mZoneBoundingBox.minpos.z = frame72.minpos.z;
    t0->mZoneBoundingBox.minpos.pad_ = 0.0f;
    t0->mZoneBoundingBox.maxpos.x = frame72.maxpos.x;
    t0->mZoneBoundingBox.maxpos.y = frame72.maxpos.y;
    t0->mZoneBoundingBox.maxpos.z = frame72.maxpos.z;
    t0->mZoneBoundingBox.maxpos.pad_ = 0.0f;
}

AreaHitShape::AreaHitShape() {
    mCheckAngle = 0.0f;
    mCheckRange = 0.0f;
    mCheckToward = 0.0f;
    mAngleFlag = false;
    mTowardFlag = false;
    mIsDeleteZone = true;
    mpZone = nullptr;
    mZoneBoundingBox.minpos = MtVector3::Zero;
    mZoneBoundingBox.maxpos = MtVector3::One;
}

AreaHitShape::~AreaHitShape() {
    if (mIsDeleteZone) {
        if (mpZone != nullptr) {
            delete mpZone;
            mpZone = nullptr;
        }
    } else {
        mIsDeleteZone = false;
        mpZone = nullptr;
    }
}

void AreaHitShape::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Name", &mName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CheckAngle", &mCheckAngle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CheckRange", &mCheckRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CheckToward", &mCheckToward, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AngleFlag", &mAngleFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "TowardFlag", &mTowardFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpZone", reinterpret_cast<MT_MFUNC>(&::AreaHitShape::getZone), reinterpret_cast<MT_MFUNC>(&::AreaHitShape::setZone), 132u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mZoneBoundingBox", &mZoneBoundingBox, 0u, 0u);
}

void AreaHitShape::setZone(ZShape* p) {
    if (mpZone != p) {
        if (mIsDeleteZone) {
            if (mpZone != nullptr) {
                delete mpZone;
                mpZone = nullptr;
            }
        } else {
            mIsDeleteZone = false;
            mpZone = nullptr;
        }
        mpZone = p;
        if (mpZone != nullptr) {
            mZoneBoundingBox = mpZone->getAABB();
        }
    }
}

MtUI* AreaHitShape::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool AreaHitShape::load(MtDataReader& r, AreaHitShape::NativeAllocInfo* pBuffer) {
    nDDOIO::readData(r, mName);
    nDDOIO::readData(r, mCheckAngle);
    nDDOIO::readData(r, mCheckRange);
    nDDOIO::readData(r, mCheckToward);
    nDDOIO::readData(r, mAngleFlag);
    nDDOIO::readData(r, mTowardFlag);
    AREAHIT_SHAPE_TYPE_ENUM type = static_cast<AREAHIT_SHAPE_TYPE_ENUM>(r.readS32());
    mIsDeleteZone = true;
    switch (type) {
    case AREAHIT_SHAPE_TYPE_NONE:
        return true;
    case AREAHIT_SHAPE_TYPE_BOX:
        if (pBuffer != nullptr && pBuffer->ShapeBoxUseNum < pBuffer->ShapeBoxMaxNum) {
            mpZone = &pBuffer->pShapeBoxArray[pBuffer->ShapeBoxUseNum];
            pBuffer->ShapeBoxUseNum++;
            mIsDeleteZone = false;
        } else {
            mpZone = new (16u) nZone::ShapeInfoArea;
        }
        break;
    case AREAHIT_SHAPE_TYPE_SPHERE:
        if (pBuffer != nullptr && pBuffer->ShapeSphereUseNum < pBuffer->ShapeSphereMaxNum) {
            mpZone = &pBuffer->pShapeSphereArray[pBuffer->ShapeSphereUseNum++];
            mIsDeleteZone = false;
        } else {
            mpZone = new (16u) nZone::ShapeInfoSphere;
        }
        break;
    case AREAHIT_SHAPE_TYPE_CYLINDER: {
        if (pBuffer != nullptr && pBuffer->ShapeCylinderUseNum < pBuffer->ShapeCylinderMaxNum) {
            mpZone = &pBuffer->pShapeCylinderArray[pBuffer->ShapeCylinderUseNum++];
            mIsDeleteZone = false;
        } else {
            mpZone = new (16u) nZone::ShapeInfoCylinder;
        }
        MtCylinder cyl;
        cyl.p0 = MtVector3::Zero;
        cyl.p1 = MtVector3(0.0f, 100.0f, 0.0f);
        static_cast<nZone::ShapeInfoCylinder*>(mpZone)->setParam(cyl);
        break;
    }
    case AREAHIT_SHAPE_TYPE_CONE:
        if (pBuffer != nullptr && pBuffer->ShapeConeUseNum < pBuffer->ShapeConeMaxNum) {
            mpZone = &pBuffer->pShapeConeArray[pBuffer->ShapeConeUseNum++];
            mIsDeleteZone = false;
        } else {
            mpZone = new (16u) nZone::ShapeInfoCone;
        }
        break;
    case AREAHIT_SHAPE_TYPE_AABB:
        if (pBuffer != nullptr && pBuffer->ShapeAABBUseNum < pBuffer->ShapeAABBMaxNum) {
            mpZone = &pBuffer->pShapeAABBArray[pBuffer->ShapeAABBUseNum++];
            mIsDeleteZone = false;
        } else {
            mpZone = new (16u) nZone::ShapeInfoAABB;
        }
        break;
    case AREAHIT_SHAPE_TYPE_OBB:
        if (pBuffer != nullptr && pBuffer->ShapeOBBUseNum < pBuffer->ShapeOBBMaxNum) {
            mpZone = &pBuffer->pShapeOBBArray[pBuffer->ShapeOBBUseNum++];
            mIsDeleteZone = false;
        } else {
            mpZone = new (16u) nZone::ShapeInfoOBB;
        }
        break;
    default:
        break;
    }
    if (mpZone != nullptr) {
        mpZone->loadBinary(r);
        mZoneBoundingBox = mpZone->getAABB();
        return true;
    }
    return false;
}

bool AreaHitShape::save(MtDataWriter& w) {
    nDDOIO::writeData(w, mName);
    nDDOIO::writeData(w, mCheckAngle);
    nDDOIO::writeData(w, mCheckRange);
    nDDOIO::writeData(w, mCheckToward);
    nDDOIO::writeData(w, mAngleFlag);
    nDDOIO::writeData(w, mTowardFlag);
    AREAHIT_SHAPE_TYPE_ENUM type = getShapeType();
    w.writeS32(type);
    if (type == AREAHIT_SHAPE_TYPE_NONE) {
        return true;
    }
    if (mpZone == nullptr) {
        return false;
    }
    mpZone->saveBinary(w);
    return true;
}

AreaHitShape& AreaHitShape::operator=(const AreaHitShape& shape) {
    mAngleFlag = shape.mAngleFlag;
    mTowardFlag = shape.mTowardFlag;
    mCheckAngle = shape.mCheckAngle;
    mCheckRange = shape.mCheckRange;
    mCheckToward = shape.mCheckToward;
    mName = shape.mName;
    ZShape* psrc = shape.getZone();
    if (psrc != nullptr) {
        ZShape* pdst = static_cast<ZShape*>(psrc->getDTI().newInstance());
        pdst->copy(*psrc);
        setZone(pdst);
        mZoneBoundingBox = pdst->getAABB();
    } else {
        deleteZone();
    }
    return *this;
}

bool AreaHitShape::calcIntersectionLine2Line2D(const MtVector3& pos0, const MtVector3& pos1, const MtVector3& pos2, const MtVector3& pos3, MtVector3& pos_out) const {
    float x0 = pos0.x;
    float z0 = pos0.z;
    float x1 = pos1.x;
    float z1 = pos1.z;
    float x2 = pos2.x;
    float z2 = pos2.z;
    float x3 = pos3.x;
    float z3 = pos3.z;
    if (1.1920929e-7f >= __builtin_fabsf(((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))) {
        return false;
    } else {
        if (((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))) > 1.0f) {
            return false;
        } else {
            if (0.0f > ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))) {
                return false;
            } else {
                if (x0 > x1) {
                    if ((x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))))) > x0) {
                        return false;
                    } else {
                        if (x1 > (x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))))) {
                            return false;
                        } else {
                            if (z0 > z1) {
                                if ((z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))))) > z0) {
                                    return false;
                                } else {
                                    if (z1 > (z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))))) {
                                        return false;
                                    } else {
                                        pos_out.x = x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        pos_out.y = pos0.y;
                                        pos_out.z = z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        return true;
                                    }
                                }
                            } else {
                                if (z0 > (z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))))) {
                                    return false;
                                } else {
                                    if ((z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))))) > z1) {
                                        return false;
                                    } else {
                                        pos_out.x = x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        pos_out.y = pos0.y;
                                        pos_out.z = z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (x0 > (x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))))) {
                        return false;
                    } else {
                        if ((x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))))) > x1) {
                            return false;
                        } else {
                            if (z0 > z1) {
                                if ((z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))))) > z0) {
                                    return false;
                                } else {
                                    if (z1 > (z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))))) {
                                        return false;
                                    } else {
                                        pos_out.x = x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        pos_out.y = pos0.y;
                                        pos_out.z = z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        return true;
                                    }
                                }
                            } else {
                                if (z0 > (z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2))))))) {
                                    return false;
                                } else {
                                    if ((z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))))) > z1) {
                                        return false;
                                    } else {
                                        pos_out.x = x2 + ((x3 - x2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        pos_out.y = pos0.y;
                                        pos_out.z = z2 + ((z3 - z2) * ((((x1 - x0) * (z2 - z0)) - ((z1 - z0) * (x2 - x0))) / (((z1 - z0) * (x3 - x2)) - ((x1 - x0) * (z3 - z2)))));
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

const MtDTI& cAreaHit::getDTI() const {
    return cAreaHit::DTI;
}

const MtDTI& AreaHitShape::getDTI() const {
    return AreaHitShape::DTI;
}

