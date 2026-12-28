// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cHitGeom.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtGeomCapsule.h"
#include "../../MT/MtGeomOBB.h"
#include "../../MT/MtGeomSphere.h"
#include "../../MT/MtGeometry3D.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cHitNode.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollGeom.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cHitGeom::MyDTI::newInstance() const {
    return new (16u) cHitGeom;
}

void* cHitGeom::operator new(size_t sz, u32 align) {
    return cHitGeom::getAllocator()->memAlloc(sz, align, cHitGeom::DTI.getID());
}

void cHitGeom::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpSrcGeom", reinterpret_cast<MtObject**>(const_cast<cCollGeom**>(&mpSrcGeom)), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSrcNode", reinterpret_cast<MtObject**>(const_cast<cCollNode**>(&mpSrcNode)), 0u, 0u);
}

__attribute__((weak)) void cHitGeom::updateGeom() {
    DDON_STUB("cHitGeom::updateGeom")
    /* stub */
}

void cHitGeom::setSphere(const MtSphere& sphere) {
    if (mpSrcGeom->mShape == 0) {
        // workaround
        MtSphere& DstSphere = *reinterpret_cast<MtSphere*>(mpGeom + 1);
        // workaround
        memcpy(&DstSphere, &sphere, sizeof(MtSphere));
    }
}

const MtCapsule* cHitGeom::getInterpolateCapsule() const {
    if (mpSrcGeom->mShape == 0 && mInterpolate != 0) {
        // workaround
        return reinterpret_cast<const MtCapsule*>(mpGeomInter + 1);
    }
    return nullptr;
}

void cHitGeom::setCapsule(const MtCapsule& capsule) {
    if (mpSrcGeom->mShape == 1) {
        MtCapsule& DstCapsule = static_cast<MtGeomCapsule*>(mpGeom)->mCapsule;
        DstCapsule = capsule;
    }
}

void cHitGeom::updateRangeCheckMat() {
    if ((mpSrcGeom->mOption & 0x20) == 0) {
        return;
    }
    MtMatrix mat;
    MtMatrix mat2;
    mat2.identity();
    mat.identity();
    if (mpObjCollision == nullptr) {
        return;
    }
    uDDOModel* pModel = mpObjCollision->getModel();
    if (pModel == nullptr) {
        return;
    }
    if (static_cast<u16>(mpSrcGeom->mRangeCheckBaseJnt) == 0xFFFF) {
        mat2 = pModel->getWorldMatrix(-1);
    } else {
        uModel::Joint* pJnt = pModel->getJointFromNo(static_cast<u8>(mpSrcGeom->mRangeCheckBaseJnt));
        if (pJnt != nullptr) {
            mat2 = pJnt->mWmat;
        }
    }
    mat2.m[0].setLength(1.0f);
    mat2.m[1].setLength(1.0f);
    mat2.m[2].setLength(1.0f);
    MtVector3 dir;
    MtVector3 up;
    dir = reinterpret_cast<const MtVector3&>(mat2.m[2]);
    up = reinterpret_cast<const MtVector3&>(mat2.m[1]);
    if (dir == up) {
        return;
    }
    switch (mpSrcGeom->mShape) {
    case 0: {
        MtGeomSphere* pGeomSphere = static_cast<MtGeomSphere*>(mpGeom);
        nDDOMath::calcRotateVectorZYPos(mat, dir, up, MtVector3(pGeomSphere->mSphere.pos));
        mRangeCheckMat = mat;
        break;
    }
    case 1: {
        MtGeomCapsule* pGeomCapsule = static_cast<MtGeomCapsule*>(mpGeom);
        MtVector3 p0(pGeomCapsule->mCapsule.p0);
        MtVector3 p1(pGeomCapsule->mCapsule.p1);
        up = p1 - p0;
        if (up.lengthSq() > 1.1920929e-07f) {
            up = up.normalizeFast();
            nDDOMath::calcRotateVectorYZPos(mat, up, dir, (p0 + p1) * 0.5f);
            mRangeCheckMat = mat;
        } else {
            mat.m[3] = MtVector4((p0 + p1) * 0.5f, 1.0f);
            mRangeCheckMat = mat;
        }
        break;
    }
    case 2: {
        MtGeomOBB* pGeomOBB = static_cast<MtGeomOBB*>(mpGeom);
        mat = pGeomOBB->mOBB.coord;
        mRangeCheckMat = mat;
        break;
    }
    }
}

const MtSphere* cHitGeom::getSphere() const {
    if (mpSrcGeom->mShape == 0) {
        // workaround
        return reinterpret_cast<const MtSphere*>(mpGeom + 1);
    }
    return nullptr;
}

const MtCapsule* cHitGeom::getCapsule() const {
    if (mpSrcGeom->mShape == 1) {
        return &static_cast<MtGeomCapsule*>(mpGeom)->mCapsule;
    }
    return nullptr;
}

const MtOBB* cHitGeom::getOBB() const {
    if (mpSrcGeom->mShape == 2) {
        return &static_cast<MtGeomOBB*>(mpGeom)->mOBB;
    } else {
        return nullptr;
    }
}

void cHitGeom::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    switch (mpSrcGeom->mShape) {
    case 0: {
        MtGeomSphere* pGeomSphere = static_cast<MtGeomSphere*>(mpGeom);
        if (pGeomSphere != nullptr) {
            pGeomSphere->mSphere.pos.x += offset.x;
            pGeomSphere->mSphere.pos.y += offset.y;
            pGeomSphere->mSphere.pos.z += offset.z;
        }
        if (isInterpolate()) {
            MtGeomCapsule* pGeomCapsule = static_cast<MtGeomCapsule*>(mpGeomInter);
            if (pGeomCapsule != nullptr) {
                pGeomCapsule->mCapsule.p0 += offset;
                pGeomCapsule->mCapsule.p1 += offset;
            }
        }
        break;
    }
    case 1: {
        MtGeomCapsule* pGeomCapsule = static_cast<MtGeomCapsule*>(mpGeom);
        if (pGeomCapsule != nullptr) {
            pGeomCapsule->mCapsule.p0 += offset;
            pGeomCapsule->mCapsule.p1 += offset;
        }
        break;
    }
    case 2: {
        MtGeomOBB* pGeomOBB = static_cast<MtGeomOBB*>(mpGeom);
        if (pGeomOBB != nullptr) {
            pGeomOBB->mOBB.coord.m[3] += MtVector4(offset, 0.0f);
        }
        break;
    }
    }
}

MtObject* cGeomIterator::MyDTI::newInstance() const {
    return new (16u) cGeomIterator;
}

void cGeomIterator::begin(cpObjCollisionBase* pObjCollision, u32 attr) {
    mpObjCollision = pObjCollision;
    if (mpObjCollision == nullptr) {
        mIsEnd = true;
        return;
    }
    mNodeIndex = 0;
    mGeomIndex = 0;
    mpNode = nullptr;
    mpGeom = nullptr;
    mIsEnd = false;
    if (mpObjCollision->mNodeArray.length() != 0) {
        mpNode = static_cast<cHitNode*>(mpObjCollision->mNodeArray[0]);
        if (mpNode != nullptr) {
            if (mpNode->mGeomArray.length() == 0) {
                nextNode();
            } else {
                mpGeom = static_cast<cHitGeom*>(mpNode->mGeomArray[0]);
            }
        }
    } else {
        mIsEnd = true;
    }
}

void cGeomIterator::next() {
    if (mpObjCollision == nullptr) {
        mIsEnd = true;
        return;
    }
    mGeomIndex++;
    if (mGeomIndex >= mpNode->mGeomArray.length()) {
        nextNode();
    } else {
        mpGeom = static_cast<cHitGeom*>(mpNode->mGeomArray[mGeomIndex]);
    }
}

bool cGeomIterator::isEnd() {
    return mIsEnd;
}

cHitGeom* cGeomIterator::getGeom() {
    return mpGeom;
}

MtObject* cNodeGeomIterator::MyDTI::newInstance() const {
    return new (16u) cNodeGeomIterator;
}

void cNodeGeomIterator::begin(const cHitNode* pNode) {
    mpNode = pNode;
    if (pNode != nullptr) {
        mGeomIndex = 0;
        mIsEnd = false;
        if (pNode->mGeomArray.mLength != 0) {
            mpGeom = static_cast<const cHitGeom*>(*pNode->mGeomArray.mpArray);
        } else {
            mIsEnd = true;
        }
    } else {
        mIsEnd = true;
    }
}

void cNodeGeomIterator::next() {
    if (mpNode != nullptr) {
        if (!mIsEnd) {
            if ((mGeomIndex + 1u) < mpNode->mGeomArray.mLength) {
                mpGeom = static_cast<const cHitGeom*>(mpNode->mGeomArray.mpArray[mGeomIndex + 1u]);
            } else {
                mIsEnd = true;
                mpGeom = nullptr;
            }
            mGeomIndex = mGeomIndex + 1u;
        }
    } else {
        mIsEnd = true;
    }
}

bool cNodeGeomIterator::isEnd() {
    return mIsEnd;
}

const cHitGeom* cNodeGeomIterator::getGeom() {
    return mpGeom;
}

cHitGeom::~cHitGeom() {
    if (mpGeom != nullptr) {
        delete mpGeom;
        mpGeom = nullptr;
    }
    if (mpGeomInter == nullptr) {
        return;
    }
    delete mpGeomInter;
    mpGeomInter = nullptr;
}

const MtDTI& cHitGeom::getDTI() const {
    return cHitGeom::DTI;
}

const MtDTI& cNodeGeomIterator::getDTI() const {
    return cNodeGeomIterator::DTI;
}

const MtDTI& cGeomIterator::getDTI() const {
    return cGeomIterator::DTI;
}

inline cHitGeom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHitGeom::MyDTI cHitGeom::DTI("cHitGeom", &::MtObject::DTI, 128ul, 0u, 0u);

inline cGeomIterator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGeomIterator::MyDTI cGeomIterator::DTI("cGeomIterator", &::MtObject::DTI, 48ul, 0u, 0u);

inline cNodeGeomIterator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNodeGeomIterator::MyDTI cNodeGeomIterator::DTI("cNodeGeomIterator", &::MtObject::DTI, 32ul, 0u, 0u);

