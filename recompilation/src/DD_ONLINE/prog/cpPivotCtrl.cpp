// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpPivotCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpPivotCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPivotCtrl::MyDTI cpPivotCtrl::DTI("cpPivotCtrl", &::cpComponent::DTI, 160ul, 0u, 0u);

MtObject* cpPivotCtrl::MyDTI::newInstance() const {
    return new (16u) cpPivotCtrl;
}

void* cpPivotCtrl::operator new(size_t sz, u32 align) {
    return cpPivotCtrl::getAllocator()->memAlloc(sz, align, cpPivotCtrl::DTI.getID());
}

cpPivotCtrl::cpPivotCtrl() {
    mpModel = nullptr;
    mPivotPos = MtVector3::Zero;
    mPivotJointNo = 255;
    mPivotOffset = MtVector3::Zero;
    mOrgPos = MtVector3::Zero;
}

cpPivotCtrl::~cpPivotCtrl() {
}

void cpPivotCtrl::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOrgPos.x = offset.x + mOrgPos.x;
    mOrgPos.y = offset.y + mOrgPos.y;
    mOrgPos.z = offset.z + mOrgPos.z;
    mOrgPosModel.x = offset.x + mOrgPosModel.x;
    mOrgPosModel.y = offset.y + mOrgPosModel.y;
    mOrgPosModel.z = offset.z + mOrgPosModel.z;
    mPivotPos.x = offset.x + mPivotPos.x;
    mPivotPos.y = offset.y + mPivotPos.y;
    mPivotPos.z = offset.z + mPivotPos.z;
}

void cpPivotCtrl::setActive(bool active) {
    cpComponent::setActive(active);
    if (active) {
        uModel::Joint* pJnt = mpModel->getJointFromNo(mPivotJointNo);
        mOrgPos = mpModel->getPos() + mPivotOffset.transformNormal(mpModel->getWorldMatrix(-1));
        mOrgPosModel = mpModel->getPos();
        if (mPivotJointNo != 255) {
            mOrgPos = pJnt->getWorldPos() + mPivotOffset.transformNormal(pJnt->getWorldMat());
        }
        MtVector3 PivotPos;
        if (mPivotJointNo != 255) {
            uModel::Joint* pJnt = mpModel->getJointFromNo(mPivotJointNo);
            PivotPos = pJnt->getWorldPos() + mPivotOffset.transformNormal(pJnt->getWorldMat());
        } else {
            PivotPos = mpModel->getPos() + mPivotOffset.transformNormal(mpModel->getWorldMatrix(-1));
        }
        mPivotPos = PivotPos;
    }
}

void cpPivotCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
}

void cpPivotCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpPivotCtrl::before() {
    if (!isActive()) {
        return;
    }
    uModel::Joint* pJnt = mpModel->getJointFromNo(mPivotJointNo);
    mOrgPos = mpModel->getPos() + mPivotOffset.transformNormal(mpModel->getWorldMatrix(-1));
    mOrgPosModel = mpModel->getPos();
    if (mPivotJointNo != 255) {
        mOrgPos = pJnt->getWorldPos() + mPivotOffset.transformNormal(pJnt->getWorldMat());
    }
}

__attribute__((weak)) void cpPivotCtrl::after() {
    DDON_STUB("cpPivotCtrl::after")
    /* stub */
}

void cpPivotCtrl::setPivotOffset(const MtVector3& offset) {
    mPivotOffset = offset;
    MtVector3 PivotPos;
    if (mPivotJointNo != 255) {
        uModel::Joint* pJnt = mpModel->getJointFromNo(mPivotJointNo);
        PivotPos = pJnt->getWorldPos() + mPivotOffset.transformNormal(pJnt->mWmat);
        mOrgPos = PivotPos;
    } else {
        PivotPos = mpModel->mPos + mPivotOffset.transformNormal(mpModel->getWorldMatrix(-1));
        mOrgPos = mpModel->mPos + mPivotOffset.transformNormal(mpModel->getWorldMatrix(-1));
    }
    mPivotPos = PivotPos;
}

void cpPivotCtrl::setPivotPos(const MtVector3& pos) {
    if (!isActive()) {
        return;
    }
    MtVector3 PivotPos;
    if (mPivotJointNo != 255) {
        uModel::Joint* pJnt = mpModel->getJointFromNo(mPivotJointNo);
        PivotPos = pJnt->getWorldPos() + mPivotOffset.transformNormal(pJnt->getWorldMat());
    } else {
        PivotPos = mpModel->getPos() + mPivotOffset.transformNormal(mpModel->getWorldMatrix(-1));
    }
    MtVector3 Dir = mpModel->getPos() - PivotPos;
    MtVector3 Pos = Dir + pos;
    mPivotPos = pos;
    mpModel->setPos(Pos);
}

const MtDTI& cpPivotCtrl::getDTI() const {
    return cpPivotCtrl::DTI;
}

void cpPivotCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

