// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uCustomSimSoftBody.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "cBakeModel.h"
#include "cpBakeJoint.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rModel.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCustomSimSoftBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCustomSimSoftBody::MyDTI uCustomSimSoftBody::DTI("uCustomSimSoftBody", &::uSimSoftBody::DTI, 3712ul, 0u, 0u);

MtObject* uCustomSimSoftBody::MyDTI::newInstance() const {
    return new (16u) uCustomSimSoftBody;
}

void* uCustomSimSoftBody::operator new(size_t sz, u32 align) {
    return uCustomSimSoftBody::getAllocator()->memAlloc(sz, align, uCustomSimSoftBody::DTI.getID());
}

uCustomSimSoftBody::~uCustomSimSoftBody() {
}

void uCustomSimSoftBody::createSkinningMatrix(MtVector4* pdst, u32 jnt_num) {
    const MtMatrix* pimat = mpBakeModel->mpCallBack->mImat;
    if (jnt_num != 0) {
        for (u32 i = 0; i < jnt_num; i++) {
            MtMatrix tmat;
            u32 index = mpBakeModel->mpCallBack->mSkinToOrg[i];
            uModel::Joint* pjnt = mpBakeModel->mpCallerUnit->getJointFromIndex(index);
            tmat.setMulTransposeMatrix(pimat[index], pjnt->mWmat);
            pdst[0] = tmat.m[0];
            pdst[1] = tmat.m[1];
            pdst[2] = tmat.m[2];
            pdst += 3;
        }
    } else {
        MtMatrix tmat = getTargetJointMatrix(-1);
        tmat = tmat.transpose();
        pdst[0] = tmat.m[0];
        pdst[1] = tmat.m[1];
        pdst[2] = tmat.m[2];
    }
}

void uCustomSimSoftBody::draw(cDraw* pdraw) {
    if (mBakeRebuildComplete) {
        startSimulation(10u);
    } else {
        stopSimulation();
    }
    if (!mBakeRebuildComplete) {
        return;
    }
    this->uSimSoftBody::draw(pdraw);
}

void uCustomSimSoftBody::setTargetCommonState(cDraw* pdraw) {
    sBakingJointOrder::getInstance()->setCommonStateModelOrder(pdraw, mpBakeModel->mpCallerUnit, mpBakeModel->mpCallBack);
}

const MtDTI& uCustomSimSoftBody::getDTI() const {
    return uCustomSimSoftBody::DTI;
}

bool uCustomSimSoftBody::hasTarget() const {
    if (mpBakeModel != nullptr) {
        if (mpBakeModel->mpModel != nullptr) {
            if (mpTargetUnit != nullptr) {
                return mpTargetUnit->mpModel != nullptr;
            }
        }
    }
    return false;
}

bool uCustomSimSoftBody::isTargetEnable() const {
    return mpBakeModel->isEnable();
}

nDraw::VertexBuffer* uCustomSimSoftBody::getTargetVertexBuffer() const {
    return mpBakeModel->getVertexBuffer();
}

nDraw::IndexBuffer* uCustomSimSoftBody::getTargetIndexBuffer() const {
    return mpBakeModel->getIndexBuffer();
}

const rModel::PRIMITIVE_INFO* uCustomSimSoftBody::getTargetPrimitives() const {
    return mpBakeModel->getPrimitives();
}

u32 uCustomSimSoftBody::getTargetPrimitiveNum() const {
    return mpBakeModel->getPrimitiveNum();
}

u32 uCustomSimSoftBody::getTargetJointNum() const {
    return mpBakeModel->getJointNum();
}

bool uCustomSimSoftBody::isTargetPartsDisp(u32 no) const {
    return mpBakeModel->isPartsDisp(no);
}

const MtVector3& uCustomSimSoftBody::getTargetPos() const {
    return mpBakeModel->getPos();
}

const MtMatrix& uCustomSimSoftBody::getTargetJointMatrix(s32 jointIndex) const {
    if (jointIndex != -1) {
        return mpBakeModel->getJointFromIndex(jointIndex)->mWmat;
    } else {
        return mpBakeModel->getWorldNullMatrix();
    }
}

const MtSphere& uCustomSimSoftBody::getTargetBoundingSphere() const {
    return mpTargetUnit->mBoundingSphere;
}

void uCustomSimSoftBody::getTargetBoundingAABB(MtAABB& aabb) const {
    getTargetBoundingSphere().getBoundingAABB(aabb);
}

void uCustomSimSoftBody::getTargetTightBoundingAABB(MtAABB& aabb) const {
    MtVector3 temppos[8];
    mpBakeModel->getBoundingBox().getVertex(temppos);
    aabb = MtAABB(temppos, 8);
}

bool uCustomSimSoftBody::isDivideDelete() const {
    return true;
}

bool uCustomSimSoftBody::isDeleteComplete() const {
    return mIsDeleteComplete;
}

