// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsBoneScale.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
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

const MtDTI& cCnsBoneScaleCtrl::getDTI() const {
    return cCnsBoneScaleCtrl::DTI;
}

cCnsBoneScaleCtrl::cCnsBoneScaleCtrl() {
    mbEnable = false;
    mpCnsBoneScale = nullptr;
    mStartScale = MtVector3::Zero;
    mScale = MtVector3::Zero;
    mFrame = 0.0f;
    mNo = 0;
}

cCnsBoneScaleCtrl::~cCnsBoneScaleCtrl() {
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    mpCnsBoneScale->remove();
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    delete mpCnsBoneScale;
    mpCnsBoneScale = nullptr;
}

void cCnsBoneScaleCtrl::updatePtr() {
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    if (mpCnsBoneScale->isEnable()) {
        return;
    }
    mpCnsBoneScale = nullptr;
}

__attribute__((weak)) bool cCnsBoneScaleCtrl::setScaleCtrl(u32 no, uModel* pModel, u32 JntNo, f32 scaleX, f32 scaleY, f32 scaleZ, f32 frame, u32 pri) {
    DDON_STUB("cCnsBoneScaleCtrl::setScaleCtrl")
    return {};
}

__attribute__((weak)) bool cCnsBoneScaleCtrl::setScaleCtrl(u32 no, uModel* pModel, u32 JntNo, const MtVector3& initScale, const MtVector3& endScale, f32 frame, u32 pri) {
    DDON_STUB("cCnsBoneScaleCtrl::setScaleCtrl")
    return {};
}

void cCnsBoneScaleCtrl::update(f32 deltatime) {
    if (!mbEnable) {
        return;
    }
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    mFrame += deltatime;
    if (mFrame > mFrameMax) {
        mFrame = mFrameMax;
    }
    f32 per = 1.0f;
    if (mFrameMax > 1.0f) {
        per = mFrame / mFrameMax;
    }
    mpCnsBoneScale->mScl = MtVector3::lerp(mStartScale, mScale, per);
}

MtObject* cCnsBoneScaleCtrl::MyDTI::newInstance() const {
    return new (16u) cCnsBoneScaleCtrl;
}

const MtDTI& uCnsBoneScale::getDTI() const {
    return uCnsBoneScale::DTI;
}

uCnsBoneScale::~uCnsBoneScale() {
}

void uCnsBoneScale::setResource(cResource* pRes) {
}

cResource* uCnsBoneScale::getResource() {
    return nullptr;
}

__attribute__((weak)) void uCnsBoneScale::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uCnsBoneScale::adjust")
    /* stub */
}

void uCnsBoneScale::remove() {
    removeConstraint();
}

void uCnsBoneScale::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsBoneScale::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsBoneScale::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScl", &mScl, 0u, 0u);
}

MtUI* uCnsBoneScale::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsBoneScale::draw(cDraw* pDraw) {
}

MtObject* uCnsBoneScale::MyDTI::newInstance() const {
    return new (16u) uCnsBoneScale;
}

inline uCnsBoneScale::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsBoneScale::MyDTI uCnsBoneScale::DTI("uCnsBoneScale", &::uConstraint::DTI, 192ul, 0u, 0u);

inline cCnsBoneScaleCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCnsBoneScaleCtrl::MyDTI cCnsBoneScaleCtrl::DTI("cCnsBoneScaleCtrl", &::MtObject::DTI, 80ul, 0u, 0u);

