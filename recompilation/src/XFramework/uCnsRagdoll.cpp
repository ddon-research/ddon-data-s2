// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsRagdoll.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "uConstraint.h"
#include "uModel.h"
#include "uRagdoll.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uCnsRagdoll::getDTI() const {
    return uCnsRagdoll::DTI;
}

uCnsRagdoll::uCnsRagdoll() {
    mpCnsRagdollRes = nullptr;
    mMat = MtMatrix::Identity;
    mJoint = 0;
    mReset = false;
    mpRagdoll = nullptr;
    mRigidBodyNo = 0;
}

uCnsRagdoll::~uCnsRagdoll() {
    if (mpCnsRagdollRes == nullptr) {
        return;
    }
    mpCnsRagdollRes->release();
    mpCnsRagdollRes = nullptr;
}

void uCnsRagdoll::draw(cDraw* pDraw) {
}

void uCnsRagdoll::setResource(cResource* pRes) {
}

cResource* uCnsRagdoll::getResource() {
    return mpCnsRagdollRes;
}

void uCnsRagdoll::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsRagdoll::getJoint), reinterpret_cast<MT_MFUNC>(&::uCnsRagdoll::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMat", &mMat, 0u, 0u);
}

MtUI* uCnsRagdoll::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

bool uCnsRagdoll::setJoint(u32 JntNo) {
    uModel* pModel = getModel();
    if (uConstraint::checkJointNo(pModel, static_cast<s32>(JntNo))) {
        removeConstraint(pModel, mJoint);
        setConstraint(pModel, static_cast<s32>(JntNo));
        mJoint = static_cast<s32>(JntNo);
        return true;
    } else {
        return false;
    }
}

static auto ddon_emit_0x01b67a20 __attribute__((used)) = &uCnsRagdoll::getJoint;

void uCnsRagdoll::move() {
    this->uConstraint::move();
}

void uCnsRagdoll::adjust(uModel::Joint* joint, uModel* model) {
    if (!mEnable) {
        return;
    }
    MtMatrix LMatC, LMatJ, LMat;
    if (mpRagdoll == nullptr) {
        return;
    }
    if (!(mpRagdoll->mStatus & 0xa0)) {
        return;
    }
    mMat = mpRagdoll->getJointMatrix(mRigidBodyNo);
    MtMatrix parent_matrix;
    MtMatrix inverse_parent_matrix;
    MtMatrix Mat;
    MtVector3 Scale;
    const u32 parent_index = joint->getParentIndex();
    if (parent_index != 0xff) {
        const uModel::Joint* parent_joint = &model->mJoint[parent_index];
        parent_matrix = parent_joint->mWmat;
    } else {
        parent_matrix = model->getWorldMatrix(-1);
    }
    parent_matrix.m[0] = parent_matrix.m[0].normalizeFast();
    parent_matrix.m[1] = parent_matrix.m[1].normalizeFast();
    parent_matrix.m[2] = parent_matrix.m[2].normalizeFast();
    Scale.x = joint->mWmat.m[0].length();
    Scale.y = joint->mWmat.m[1].length();
    Scale.z = joint->mWmat.m[2].length();
    Mat.m[0] = joint->mWmat.m[0] * (1.0f / Scale.x);
    Mat.m[1] = joint->mWmat.m[1] * (1.0f / Scale.y);
    Mat.m[2] = joint->mWmat.m[2] * (1.0f / Scale.z);
    Mat.m[3] = joint->mWmat.m[3];
    inverse_parent_matrix = parent_matrix.inverseFast();
    LMatC = mMat * inverse_parent_matrix;
    LMatJ = Mat * inverse_parent_matrix;
    LMat.setInterpolationXY(LMatC, LMatJ, mBlendWeight);
    joint->mWmat = LMat * parent_matrix;
    joint->mWmat.m[0] *= Scale.x;
    joint->mWmat.m[1] *= Scale.y;
    joint->mWmat.m[2] *= Scale.z;
}

void uCnsRagdoll::remove() {
    removeConstraint(getModel(), mJoint);
}

void uCnsRagdoll::update() {
    remove();
    s32 t0 = mJoint;
    uModel* t1 = getModel();
    if (!uConstraint::checkJointNo(t1, t0)) {
        return;
    }
    removeConstraint(t1, mJoint);
    setConstraint(t1, t0);
    mJoint = t0;
}

void uCnsRagdoll::setJointForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    if (!uConstraint::checkJointNo(t0, static_cast<s32>(JntNo))) {
        return;
    }
    removeConstraint(t0, mJoint);
    setConstraint(t0, static_cast<s32>(JntNo));
    mJoint = static_cast<s32>(JntNo);
}

inline uCnsRagdoll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsRagdoll::MyDTI uCnsRagdoll::DTI("uCnsRagdoll", &::uConstraint::DTI, 288ul, 0u, 2u);

MtObject* uCnsRagdoll::MyDTI::newInstance() const {
    return new (16u) uCnsRagdoll;
}

inline void* uCnsRagdoll::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsRagdoll::DTI)->memAlloc(sz, align, ::uCnsRagdoll::DTI.getID());
}

