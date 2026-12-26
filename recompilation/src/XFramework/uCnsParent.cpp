// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsParent.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsParent.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCnsParent::usage() {
}

const MtDTI& uCnsParent::getDTI() const {
    return uCnsParent::DTI;
}

uCnsParent::~uCnsParent() {
    if (mpCnsParentRes == nullptr) {
        return;
    }
    mpCnsParentRes->release();
    mpCnsParentRes = nullptr;
}

void uCnsParent::setup() {
    this->uConstraint::setup();
}

void uCnsParent::move() {
    this->uConstraint::move();
}

void uCnsParent::draw(cDraw* pDraw) {
}

__attribute__((weak)) void uCnsParent::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uCnsParent::adjust")
    /* stub */
}

__attribute__((weak)) void uCnsParent::setResource(cResource* pRes) {
    DDON_STUB("uCnsParent::setResource")
    /* stub */
}

cResource* uCnsParent::getResource() {
    return mpCnsParentRes;
}

void uCnsParent::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsParentRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsParent::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsParent::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsParent::getJoint), reinterpret_cast<MT_MFUNC>(&::uCnsParent::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpParentModel", reinterpret_cast<MT_MFUNC>(&::uCnsParent::getParentModel), reinterpret_cast<MT_MFUNC>(&::uCnsParent::setParentModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mpParentJoint", reinterpret_cast<MT_MFUNC>(&::uCnsParent::getParentJoint), reinterpret_cast<MT_MFUNC>(&::uCnsParent::setParentJoint), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttr", reinterpret_cast<MT_MFUNC>(&::uCnsParent::getAttr), reinterpret_cast<MT_MFUNC>(&::uCnsParent::setAttr), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uCnsParent::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsParent::remove() {
    removeConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsParent::update() {
}

u32 uCnsParent::getDependentJointNum() {
    if (mpParentModel != nullptr) {
        if (mpParentModel->mJointTable[mParentJointNo] != 0xFF) {
            if ((&mpParentModel->mJoint[mpParentModel->mJointTable[mParentJointNo]]) == nullptr) {
                return 0;
            } else {
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

uModel::Joint* uCnsParent::getDependentJoint(u32 Idx) {
    if (mpParentModel != nullptr) {
        if ((mpParentModel->mJointTable[mParentJointNo] != 0xFF) && ((&mpParentModel->mJoint[mpParentModel->mJointTable[mParentJointNo]]) != nullptr)) {
            return &mpParentModel->mJoint[mpParentModel->mJointTable[mParentJointNo]];
        }
    }
    return nullptr;
}

void uCnsParent::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pJnts) + 160);
    uModel* t1 = getModel();
    mJoint = t0 >> 24;
    setConstraint(t1, static_cast<s32>(t0 >> 24));
}

static auto ddon_emit_0x01b677e0 __attribute__((used)) = &uCnsParent::getJoint;

void uCnsParent::setParentModel(uModel* pModel) {
    mpParentModel = pModel;
}

uModel* uCnsParent::getParentModel() {
    return mpParentModel;
}

static auto ddon_emit_0x01b67830 __attribute__((used)) = &uCnsParent::setParentJoint;

static auto ddon_emit_0x01b67820 __attribute__((used)) = &uCnsParent::getParentJoint;

static auto ddon_emit_0x01b67850 __attribute__((used)) = &uCnsParent::setAttr;

static auto ddon_emit_0x01b67840 __attribute__((used)) = &uCnsParent::getAttr;

void uCnsParent::setJointForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    mJoint = JntNo;
    setConstraint(t0, static_cast<s32>(JntNo));
}

inline uCnsParent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsParent::MyDTI uCnsParent::DTI("uCnsParent", &::uConstraint::DTI, 176ul, 0u, 0u);

__attribute__((weak)) MtObject* uCnsParent::MyDTI::newInstance() const {
    DDON_STUB("uCnsParent::MyDTI::newInstance")
    return nullptr;
}

