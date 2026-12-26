// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsScaleFix.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "uCnsEdit.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uCnsScaleFix::getDTI() const {
    return uCnsScaleFix::DTI;
}

void* uCnsScaleFix::operator new(size_t sz, u32 align) {
    return uCnsScaleFix::getAllocator()->memAlloc(sz, align, uCnsScaleFix::DTI.getID());
}

uCnsScaleFix::uCnsScaleFix() {
    mJoint = 0;
    mpCnsEdit = nullptr;
}

uCnsScaleFix::~uCnsScaleFix() {
}

void uCnsScaleFix::setResource(cResource* pRes) {
}

cResource* uCnsScaleFix::getResource() {
    return nullptr;
}

void uCnsScaleFix::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    if (mpCnsEdit != nullptr) {
        MtVector3 Scl = mpCnsEdit->mScl;
        pJnt->mWmat.m[0].setLength(Scl.x);
        pJnt->mWmat.m[1].setLength(Scl.y);
        pJnt->mWmat.m[2].setLength(Scl.z);
    }
}

void uCnsScaleFix::remove() {
    removeConstraint();
}

void uCnsScaleFix::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsScaleFix::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsScaleFix::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 0u, 0u);
}

MtUI* uCnsScaleFix::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsScaleFix::draw(cDraw* pDraw) {
}

void uCnsScaleFix::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

inline uCnsScaleFix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsScaleFix::MyDTI uCnsScaleFix::DTI("uCnsScaleFix", &::uConstraint::DTI, 168ul, 0u, 0u);

MtObject* uCnsScaleFix::MyDTI::newInstance() const {
    return new (16u) uCnsScaleFix;
}

