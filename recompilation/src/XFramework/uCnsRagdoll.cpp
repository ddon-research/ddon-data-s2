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
    DDON_STUB("uCnsRagdoll::uCnsRagdoll")
    /* stub */
}

uCnsRagdoll::~uCnsRagdoll() {
    if (mpCnsRagdollRes == nullptr) {
        return;
    }
    mpCnsRagdollRes->release();
    mpCnsRagdollRes = nullptr;
}

__attribute__((weak)) void uCnsRagdoll::draw(cDraw* pDraw) {
}

__attribute__((weak)) void uCnsRagdoll::setResource(cResource* pRes) {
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

__attribute__((weak)) void uCnsRagdoll::adjust(uModel::Joint* joint, uModel* model) {
    DDON_STUB("uCnsRagdoll::adjust")
    /* stub */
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

__attribute__((weak)) MtObject* uCnsRagdoll::MyDTI::newInstance() const {
    DDON_STUB("uCnsRagdoll::MyDTI::newInstance")
    return nullptr;
}

