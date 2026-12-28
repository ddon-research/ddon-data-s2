// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsLegCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsLegCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsLegCtrl::MyDTI uCnsLegCtrl::DTI("uCnsLegCtrl", &::uConstraint::DTI, 320ul, 0u, 0u);

MtObject* uCnsLegCtrl::MyDTI::newInstance() const {
    return new (16u) uCnsLegCtrl;
}

void* uCnsLegCtrl::operator new(size_t sz, u32 align) {
    return uCnsLegCtrl::getAllocator()->memAlloc(sz, align, uCnsLegCtrl::DTI.getID());
}

uCnsLegCtrl::uCnsLegCtrl() : mpLegCtrl(nullptr), mJoint(0) {
    mOffset = MtVector3::Zero;
    mOrgMat = MtMatrix::Identity;
    mRotMat = MtMatrix::Identity;
    mEnableCenterRot = false;
}

uCnsLegCtrl::~uCnsLegCtrl() {
}

void uCnsLegCtrl::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableCenterRot", &mEnableCenterRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotMat", &mRotMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 0u, 0u);
}

MtUI* uCnsLegCtrl::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsLegCtrl::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsLegCtrl::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsLegCtrl::remove() {
    removeConstraint();
}

void uCnsLegCtrl::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsLegCtrl::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    if (mEnableCenterRot) {
        pJnt->mWmat = mRotMat * mOrgMat;
    }
    pJnt->mWmat.m[3] = MtVector4(mOffset, 0.0f) + mOrgMat.m[3];
}

void uCnsLegCtrl::draw(cDraw* pDraw) {
}

void uCnsLegCtrl::setResource(cResource* pRes) {
}

cResource* uCnsLegCtrl::getResource() {
    return nullptr;
}

const MtDTI& uCnsLegCtrl::getDTI() const {
    return uCnsLegCtrl::DTI;
}

