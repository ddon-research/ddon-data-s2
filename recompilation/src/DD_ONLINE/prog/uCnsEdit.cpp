// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsEdit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uCnsEdit::getDTI() const {
    return uCnsEdit::DTI;
}

void* uCnsEdit::operator new(size_t sz, u32 align) {
    return uCnsEdit::getAllocator()->memAlloc(sz, align, uCnsEdit::DTI.getID());
}

uCnsEdit::uCnsEdit() {
    mJoint = 0u;
    mOrgTrans = MtVector3::Zero;
    mOrgScl = MtVector3::One;
    mOrgQuat = MtQuaternion::Identity;
    mScl = MtVector3::One;
    mTrans = MtVector3::Zero;
    mQuat = MtQuaternion::Identity;
    mPresetScl = MtVector3::Zero;
    mPresetTrans = MtVector3::Zero;
    mPresetQuat = MtQuaternion::Identity;
    mEyeAnimScaleY = 1.0f;
    mTransFlag = 0u;
    mFatAdjust = 0u;
}

uCnsEdit::~uCnsEdit() {
    // Approximate from the ELF
}

void uCnsEdit::setResource(cResource* pRes) {
}

cResource* uCnsEdit::getResource() {
    return nullptr;
}

__attribute__((weak)) void uCnsEdit::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uCnsEdit::adjust")
    /* stub */
}

void uCnsEdit::remove() {
    removeConstraint();
}

void uCnsEdit::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsEdit::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsEdit::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTransFlag", &mTransFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOrgScl", &mOrgScl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOrgQuat", &mOrgQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOrgTrans", &mOrgTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetScl", &mPresetScl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetQuat", &mPresetQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPresetTrans", &mPresetTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScl", &mScl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrans", &mTrans, 0u, 0u);
}

MtUI* uCnsEdit::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsEdit::draw(cDraw* pDraw) {
}

void uCnsEdit::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

inline uCnsEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsEdit::MyDTI uCnsEdit::DTI("uCnsEdit", &::uConstraint::DTI, 336ul, 0u, 0u);

MtObject* uCnsEdit::MyDTI::newInstance() const {
    return new (16u) uCnsEdit;
}

