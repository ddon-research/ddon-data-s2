// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uAmbientShadow.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "rTexture.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uAmbientShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uAmbientShadow::MyDTI uAmbientShadow::DTI("uAmbientShadow", &::cUnit::DTI, 224ul, 0u, 0u);

MtObject* uAmbientShadow::MyDTI::newInstance() const {
    return new (16u) uAmbientShadow;
}

void uAmbientShadow::usage() {
}

uAmbientShadow::~uAmbientShadow() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
}

void uAmbientShadow::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbientMaskGroup", &mAmbientMaskGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendType", &mBlendType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mProjectionType", &mProjectionType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartDecay", &mStartDecay, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndDecay", &mEndDecay, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpread", &mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIntensity", &mIntensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexture", "resource", static_cast<void*>(&mpTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSize", &mSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDir", &mDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFov", &mFov, 0u, 0u);
}

MtUI* uAmbientShadow::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uAmbientShadow::moveAfter() {
    if (mpParent != nullptr && !mpParent->isEnable()) {
        mpParent = nullptr;
    }
    if (mpParent != nullptr) {
        mWPos = mPos.transform(mpParent->getWorldMatrix(mParentNo));
        mWDir = mDir.transformNormal(mpParent->getWorldMatrix(mParentNo));
    } else {
        mWPos = mPos;
        mWDir = mDir;
    }
}

__attribute__((weak)) void uAmbientShadow::draw(cDraw* pdraw) {
    DDON_STUB("uAmbientShadow::draw")
    /* stub */
}

MtMatrix uAmbientShadow::getGroundMatrix() const {
    MtMatrix view;
    view.setLookAtRH(mWPos, mWPos - MtVector3::AxisY, MtVector3::AxisZ);
    MtMatrix proj;
    proj.setOrthoRH(mSize, mSize, mStart, mEnd);
    return view * proj;
}

MtMatrix uAmbientShadow::getPerspectiveMatrix() const {
    MtMatrix view;
    view.setLookAtRH(mWPos, mWPos + mWDir, MtVector3::AxisY);
    MtMatrix proj;
    proj.setPerspectiveFovRH(mStart, mEnd, mFov * 0.0174532942f, 1.0f);
    return view * proj;
}

const MtDTI& uAmbientShadow::getDTI() const {
    return uAmbientShadow::DTI;
}

