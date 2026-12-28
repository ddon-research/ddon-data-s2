// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGeometry3.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollisionNode.h"
#include "rGeometry3.h"
#include "sCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGeometry3::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGeometry3::MyDTI uGeometry3::DTI("uGeometry3", &::cUnit::DTI, 304ul, 0u, 0u);

MtObject* uGeometry3::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(uGeometry3::DTI)->memAlloc(sizeof(uGeometry3), 16u, uGeometry3::DTI.getID())) uGeometry3;
}

void uGeometry3::usage() {
}

uGeometry3::~uGeometry3() {
    if (mpRGeometry != nullptr) {
        mpRGeometry->release();
        mpRGeometry = nullptr;
    }
    if (mpColliderNode == nullptr) {
        return;
    }
    delete mpColliderNode;
    mpColliderNode = nullptr;
}

void uGeometry3::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "AttachModel", reinterpret_cast<MT_MFUNC>(&::uGeometry3::getAttachModel), reinterpret_cast<MT_MFUNC>(&::uGeometry3::registAttachModel), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpRGeometry", "resource", reinterpret_cast<MT_MFUNC>(&::uGeometry3::getResourceForUI), reinterpret_cast<MT_MFUNC>(&::uGeometry3::setResourceForUI), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGeometryGroup", static_cast<MtObject*>(&mGeometryGroup), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpColliderNode", reinterpret_cast<MtObject* *>(&mpColliderNode), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgUseGroupID", &mFlgUseGroupID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUserPtrUseMode", &mUserPtrUseMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mUseGroupID", reinterpret_cast<MT_MFUNC>(&::uGeometry3::getUseGroupID), reinterpret_cast<MT_MFUNC>(&::uGeometry3::setUseGroupID), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mUseGroupIndex", reinterpret_cast<MT_MFUNC>(&::uGeometry3::getUseGroupIndex), reinterpret_cast<MT_MFUNC>(&::uGeometry3::setUseGroupIndex), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "RestoreGeometry", static_cast<MT_MFUNC>(&::uGeometry3::restoreGeometryFromResource), 0u);
}

uModel* uGeometry3::getAttachModel() const {
    return static_cast<const nCollision::cGeometryJointGroup&>(mGeometryGroup).getAttachModel();
}

void uGeometry3::registAttachModel(uModel* pAttachModel) {
    mGeometryGroup.setAttachModel(pAttachModel);
}

cResource* uGeometry3::getResourceForUI() {
    return mpRGeometry;
}

void uGeometry3::setResourceForUI(cResource* pRGeometry) {
    loadResource(static_cast<rGeometry3*>(pRGeometry));
}

u32 uGeometry3::getUseGroupID() const {
    return mUseGroupID;
}

void uGeometry3::setUseGroupID(u32 NewTargetGroupID) {
    if (mUseGroupID == NewTargetGroupID) {
        return;
    }
    if (mpRGeometry == nullptr) {
        return;
    }
    if (mpRGeometry->getGeometryGroupFromID(NewTargetGroupID) == nullptr) {
        return;
    }
    mUseGroupID = NewTargetGroupID;
    if (!mFlgUseGroupID) {
        return;
    }
    if (mpRGeometry == nullptr) {
        return;
    }
    nCollision::cGeometryJointGroup* t0 = mpRGeometry->getGeometryGroupFromID(NewTargetGroupID);
    if (t0 == nullptr) {
        return;
    }
    uModel* t1 = mGeometryGroup.getAttachModel();
    mGeometryGroup.nCollision::cGeometryJointGroup::copyEx(*t0, true, true, true);
    mGeometryGroup.setAttachModel(t1);
}

u32 uGeometry3::getUseGroupIndex() const {
    return mUseGroupIndex;
}

void uGeometry3::setUseGroupIndex(u32 NewGroupIndex) {
    if (mUseGroupIndex == NewGroupIndex) {
        return;
    }
    if (mpRGeometry == nullptr) {
        return;
    }
    if (mpRGeometry->getGeometryGroupFromIndex(NewGroupIndex) == nullptr) {
        return;
    }
    mUseGroupIndex = NewGroupIndex;
    if (mFlgUseGroupID) {
        return;
    }
    if (mpRGeometry == nullptr) {
        return;
    }
    nCollision::cGeometryJointGroup* t0 = mpRGeometry->getGeometryGroupFromIndex(NewGroupIndex);
    if (t0 == nullptr) {
        return;
    }
    uModel* t1 = mGeometryGroup.getAttachModel();
    mGeometryGroup.nCollision::cGeometryJointGroup::copyEx(*t0, true, true, true);
    mGeometryGroup.setAttachModel(t1);
}

void uGeometry3::restoreGeometryFromResource() {
    if (mpRGeometry == nullptr) {
        return;
    }
    if (mFlgUseGroupID) {
        nCollision::cGeometryJointGroup* t0 = mpRGeometry->getGeometryGroupFromID(mUseGroupID);
        if (t0 != nullptr) {
            uModel* pAttachModel = mGeometryGroup.getAttachModel();
            mGeometryGroup.nCollision::cGeometryJointGroup::copyEx(*t0, true, true, true);
            mGeometryGroup.setAttachModel(pAttachModel);
        }
    } else {
        nCollision::cGeometryJointGroup* t1 = mpRGeometry->getGeometryGroupFromIndex(mUseGroupIndex);
        if (t1 != nullptr) {
            uModel* pAttachModel = mGeometryGroup.getAttachModel();
            mGeometryGroup.nCollision::cGeometryJointGroup::copyEx(*t1, true, true, true);
            mGeometryGroup.setAttachModel(pAttachModel);
        }
    }
}

void uGeometry3::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mGeometryGroup.getAttachModel() != nullptr) {
        return;
    }
    rGeometry3* pResourceGeometry = mpRGeometry;
    nCollision::cGeometryJointGroup& MyGroup = mGeometryGroup;
    const u32 MyGeometryNum = MyGroup.getGeometryNum();
    if (pResourceGeometry != nullptr && absolute_offset.x == MtVector3::Zero.x && absolute_offset.y == MtVector3::Zero.y &&
        absolute_offset.z == MtVector3::Zero.z && absolute_offset.pad_ == MtVector3::Zero.pad_) {
        const nCollision::cGeometryJointGroup* pResourceGroup =
            mFlgUseGroupID ? pResourceGeometry->getGeometryGroupFromID(mUseGroupID) : pResourceGeometry->getGeometryGroupFromIndex(mUseGroupIndex);
        if (pResourceGroup == nullptr) {
            return;
        }
        const u32 ResourceGeometryNum = pResourceGroup->getGeometryNum();
        const u32 LoopNum = (ResourceGeometryNum < MyGeometryNum) ? ResourceGeometryNum : MyGeometryNum;
        for (u32 i = 0; i < LoopNum; i++) {
            MtGeomConvex* pMyConvex = MyGroup.getGeometryConst(i);
            if (pMyConvex == nullptr) {
                continue;
            }
            const MtGeomConvex* pResourceConvex = pResourceGroup->getGeometryConst(i);
            if (pResourceConvex == nullptr) {
                continue;
            }
            if (pMyConvex->getType() != pResourceConvex->getType()) {
                continue;
            }
            pMyConvex->copy(*pResourceConvex);
            pMyConvex->addPos(absolute_offset);
        }
    } else {
        for (u32 i = 0; i < MyGeometryNum; i++) {
            MtGeomConvex* pMyConvex = MyGroup.getGeometryConst(i);
            if (pMyConvex == nullptr) {
                continue;
            }
            pMyConvex->addPos(offset);
        }
    }
}

MT_CTSTR uGeometry3::getName() {
    return "uGeometry3";
}

void uGeometry3::setup() {
    this->cUnit::setup();
}

void uGeometry3::move() {
    mGeometryGroup.nCollision::cGeometryJointGroup::move();
    setGeometryToColliderNode(mpColliderNode);
}

void uGeometry3::setGeometryToColliderNode(sCollision::Node* pTargetNode) {
    if (pTargetNode == nullptr) {
        return;
    }
    const u32 SrcGeometryNum = mGeometryGroup.getGeometryNum();
    if (pTargetNode->getGeometryNum() > SrcGeometryNum) {
        const u32 EraseNum = pTargetNode->getGeometryNum() - SrcGeometryNum;
        for (u32 i = 0; i < EraseNum; i++) {
            pTargetNode->eraseGeometry(pTargetNode->getGeometryNum() - 1, true);
        }
    }
    for (u32 i = 0; i < SrcGeometryNum; i++) {
        nCollision::cGeometryJoint* pSrcGeometryClass = static_cast<nCollision::cGeometryJoint*>(mGeometryGroup.getGeometryClass(i));
        if (pSrcGeometryClass == nullptr) {
            continue;
        }
        MtGeomConvex* pSrcGeomConvex = mGeometryGroup.getAttachGeometryFromIndex(i);
        if (pSrcGeomConvex == nullptr) {
            continue;
        }
        if (pTargetNode->setGeometry(pSrcGeomConvex, i, false) == 0xFFFFFFFF) {
            continue;
        }
        nCollision::cGeometryExpansion* pNowGeometryClass = static_cast<nCollision::cGeometryExpansion*>(pTargetNode->getGeometryClass(i));
        if (pNowGeometryClass == nullptr) {
            continue;
        }
        switch (mUserPtrUseMode) {
        case USER_PTR_DEFAULT:
            pNowGeometryClass->setUserPtr(pSrcGeometryClass);
            break;
        case USER_PTR_FREESPACE_OBJECT:
            pNowGeometryClass->setUserPtr(mGeometryGroup.getGeometryFreeObject(i));
            break;
        }
    }
    switch (mUserPtrUseMode) {
    case USER_PTR_DEFAULT:
        pTargetNode->setUserDataPtr(&mGeometryGroup);
        break;
    case USER_PTR_FREESPACE_OBJECT:
        pTargetNode->setUserDataPtr(mGeometryGroup.getFreeObject());
        break;
    }
}

void uGeometry3::sync() {
}

void uGeometry3::moveAfter() {
}

void uGeometry3::draw(cDraw* pdraw) {
}

bool uGeometry3::loadResource(rGeometry3* pRGeometry) {
    if (pRGeometry != mpRGeometry) {
        if (mpRGeometry != nullptr) {
            mpRGeometry->release();
            mpRGeometry = nullptr;
        }
        mpRGeometry = pRGeometry;
        if (pRGeometry != nullptr) {
            pRGeometry->addRef();
            if (mpRGeometry != nullptr) {
                if (mFlgUseGroupID) {
                    nCollision::cGeometryJointGroup* t0 = mpRGeometry->getGeometryGroupFromID(mUseGroupID);
                    if (t0 != nullptr) {
                        uModel* t2 = mGeometryGroup.getAttachModel();
                        mGeometryGroup.nCollision::cGeometryJointGroup::copyEx(*t0, true, true, true);
                        mGeometryGroup.setAttachModel(t2);
                        return true;
                    } else {
                        return true;
                    }
                } else {
                    nCollision::cGeometryJointGroup* t1 = mpRGeometry->getGeometryGroupFromIndex(mUseGroupIndex);
                    if (t1 != nullptr) {
                        uModel* t2 = mGeometryGroup.getAttachModel();
                        mGeometryGroup.nCollision::cGeometryJointGroup::copyEx(*t1, true, true, true);
                        mGeometryGroup.setAttachModel(t2);
                        return true;
                    } else {
                        return true;
                    }
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

const MtDTI& uGeometry3::getDTI() const {
    return uGeometry3::DTI;
}

inline uGeometry3::uGeometry3() : mGeometryGroup(&nCollision::cGeometryJoint::DTI) {
    mpRGeometry = nullptr;
    mpColliderNode = nullptr;
    mFlgUseGroupID = true;
    mUseGroupID = -1;
    mUseGroupIndex = -1;
    mUserPtrUseMode = USER_PTR_DEFAULT;
}

