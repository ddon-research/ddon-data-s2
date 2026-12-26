// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSoftBody.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "uModel.h"
#include "uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uSoftBody::usage() {
}

const MtDTI& uSoftBody::getDTI() const {
    return uSoftBody::DTI;
}

uSoftBody::~uSoftBody() {
}

void uSoftBody::move() {
    this->uModel::move();
    if (mpSimSoftBody == nullptr) {
        return;
    }
    mpSimSoftBody->mBlowSpPos.x = mBlowSpPos.x;
    mpSimSoftBody->mBlowSpPos.y = mBlowSpPos.y;
    mpSimSoftBody->mBlowSpPos.z = mBlowSpPos.z;
    mpSimSoftBody->mBlowSpPos.pad_ = 0.0f;
    mpSimSoftBody->mBlowSpRad = mBlowSpRad;
    mpSimSoftBody->mColMode = mColMode;
    mpSimSoftBody->mColTest = mColTest;
    mpSimSoftBody->mMaxForce = mMaxForce;
}

MtUI* uSoftBody::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

void uSoftBody::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpSimSoftBody", reinterpret_cast<MT_MFUNC>(&::uSoftBody::getSoftBody), reinterpret_cast<MT_MFUNC>(&::uSoftBody::setSoftBody), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mColTest", &mColTest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxForce", &mMaxForce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColMode", &mColMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlowSpPos", &mBlowSpPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlowSpRad", &mBlowSpRad, 0u, 0u);
    this->uModel::createProperty(s);
}

void uSoftBody::draw(cDraw* pdraw) {
    if (mpSimSoftBody != nullptr) {
        mpSimSoftBody->callDraw(pdraw);
    } else {
        this->uModel::draw(pdraw);
    }
}

static auto ddon_emit_0x01b64f40 __attribute__((used)) = &uSoftBody::getSoftBody;

void uSoftBody::setSoftBody(uSimSoftBody* pSB) {
    if (pSB == mpSimSoftBody) {
        return;
    }
    if (mpSimSoftBody != nullptr) {
        delete mpSimSoftBody;
        mpSimSoftBody = nullptr;
    }
    mpSimSoftBody = pSB;
    if (pSB == nullptr) {
        return;
    }
    pSB->setTargetUnit(static_cast<uModel*>(this));
}

inline uSoftBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoftBody::MyDTI uSoftBody::DTI("uSoftBody", &::uModel::DTI, 8080ul, 0u, 0u);

MtObject* uSoftBody::MyDTI::newInstance() const {
    return new (16u) uSoftBody;
}

