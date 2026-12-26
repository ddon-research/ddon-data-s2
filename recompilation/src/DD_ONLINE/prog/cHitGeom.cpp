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

const MtDTI& cGeomIterator::getDTI() const {
    return cGeomIterator::DTI;
}

__attribute__((weak)) void cGeomIterator::begin(cpObjCollisionBase* pObjCollision, u32 attr) {
    DDON_STUB("cGeomIterator::begin")
    /* stub */
}

__attribute__((weak)) void cGeomIterator::next() {
    DDON_STUB("cGeomIterator::next")
    /* stub */
}

bool cGeomIterator::isEnd() {
    return mIsEnd;
}

cHitGeom* cGeomIterator::getGeom() {
    return mpGeom;
}

MtObject* cGeomIterator::MyDTI::newInstance() const {
    return new (16u) cGeomIterator;
}

const MtDTI& cHitGeom::getDTI() const {
    return cHitGeom::DTI;
}

void* cHitGeom::operator new(size_t sz, u32 align) {
    return cHitGeom::getAllocator()->memAlloc(sz, align, cHitGeom::DTI.getID());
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

void cHitGeom::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpSrcGeom", reinterpret_cast<MtObject**>(const_cast<cCollGeom**>(&mpSrcGeom)), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSrcNode", reinterpret_cast<MtObject**>(const_cast<cCollNode**>(&mpSrcNode)), 0u, 0u);
}

const MtSphere* cHitGeom::getSphere() const {
    if (mpSrcGeom->mShape == 0) {
        // workaround
        return reinterpret_cast<const MtSphere*>(mpGeom + 1);
    }
    return nullptr;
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

const MtCapsule* cHitGeom::getCapsule() const {
    if (mpSrcGeom->mShape == 1) {
        return &static_cast<MtGeomCapsule*>(mpGeom)->mCapsule;
    }
    return nullptr;
}

void cHitGeom::setCapsule(const MtCapsule& capsule) {
    if (mpSrcGeom->mShape == 1) {
        MtCapsule& DstCapsule = static_cast<MtGeomCapsule*>(mpGeom)->mCapsule;
        DstCapsule = capsule;
    }
}

const MtOBB* cHitGeom::getOBB() const {
    if (mpSrcGeom->mShape == 2) {
        return &static_cast<MtGeomOBB*>(mpGeom)->mOBB;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cHitGeom::updateGeom() {
    DDON_STUB("cHitGeom::updateGeom")
    /* stub */
}

__attribute__((weak)) void cHitGeom::updateRangeCheckMat() {
    DDON_STUB("cHitGeom::updateRangeCheckMat")
    /* stub */
}

__attribute__((weak)) void cHitGeom::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("cHitGeom::applyWorldOffset")
    /* stub */
}

MtObject* cHitGeom::MyDTI::newInstance() const {
    return new (16u) cHitGeom;
}

const MtDTI& cNodeGeomIterator::getDTI() const {
    return cNodeGeomIterator::DTI;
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

MtObject* cNodeGeomIterator::MyDTI::newInstance() const {
    return new (16u) cNodeGeomIterator;
}

inline cHitGeom::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHitGeom::MyDTI cHitGeom::DTI("cHitGeom", &::MtObject::DTI, 128ul, 0u, 0u);

inline cGeomIterator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGeomIterator::MyDTI cGeomIterator::DTI("cGeomIterator", &::MtObject::DTI, 48ul, 0u, 0u);

inline cNodeGeomIterator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNodeGeomIterator::MyDTI cNodeGeomIterator::DTI("cNodeGeomIterator", &::MtObject::DTI, 32ul, 0u, 0u);

