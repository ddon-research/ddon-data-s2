// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsScaleNormalize.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsScaleNormalize.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsScaleNormalize::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsScaleNormalize::MyDTI uCnsScaleNormalize::DTI("uCnsScaleNormalize", &::uConstraint::DTI, 168ul, 0u, 0u);

MtObject* uCnsScaleNormalize::MyDTI::newInstance() const {
    return new (16u) uCnsScaleNormalize;
}

void uCnsScaleNormalize::usage() {
}

uCnsScaleNormalize::~uCnsScaleNormalize() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

void uCnsScaleNormalize::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsScaleNormalize::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsScaleNormalize::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsScaleNormalize::getJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsScaleNormalize::setJointNoForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b67bd0 __attribute__((used)) = &uCnsScaleNormalize::getJointNo;

void uCnsScaleNormalize::setJointNoForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    if (!uConstraint::checkJointNo(t0, static_cast<s32>(JntNo))) {
        return;
    }
    setConstraint(t0, static_cast<s32>(JntNo));
    mJointNo = JntNo;
}

MtUI* uCnsScaleNormalize::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsScaleNormalize::remove() {
    removeConstraint();
}

void uCnsScaleNormalize::update() {
    u32 t0 = mJointNo;
    uModel* t1 = getModel();
    if (!uConstraint::checkJointNo(t1, static_cast<s32>(t0))) {
        return;
    }
    setConstraint(t1, static_cast<s32>(t0));
    mJointNo = t0;
}

void uCnsScaleNormalize::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*pJnts) + 160);
    uModel* t1 = getModel();
    if (!uConstraint::checkJointNo(t1, static_cast<s32>(t0 >> 24))) {
        return;
    }
    setConstraint(t1, static_cast<s32>(t0 >> 24));
    mJointNo = t0 >> 24;
}

void uCnsScaleNormalize::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (mEnable) {
        pJnt->mWmat.m[0] = pJnt->mWmat.m[0].normalize();
        pJnt->mWmat.m[1] = pJnt->mWmat.m[1].normalize();
        pJnt->mWmat.m[2] = pJnt->mWmat.m[2].normalize();
    }
}

void uCnsScaleNormalize::draw(cDraw* pDraw) {
}

void uCnsScaleNormalize::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsScaleNormalize::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (pRes != mpResource) {
                    if (mpResource != nullptr) {
                        mpResource->release();
                        mpResource = nullptr;
                    }
                    mpResource = static_cast<rCnsScaleNormalize*>(pRes);
                    pRes->addRef();
                    this->uConstraint::setResource(pRes);
                    unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pRes) + 120);
                    uModel* t2 = getModel();
                    if (uConstraint::checkJointNo(t2, static_cast<s32>(t1))) {
                        setConstraint(t2, static_cast<s32>(t1));
                        mJointNo = t1;
                    }
                }
                return;
            }
        }
    } else {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
    }
}

const MtDTI& uCnsScaleNormalize::getDTI() const {
    return uCnsScaleNormalize::DTI;
}

cResource* uCnsScaleNormalize::getResource() {
    return mpResource;
}

inline void* uCnsScaleNormalize::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCnsScaleNormalize::DTI.::MtDTI::getID());
}

inline uCnsScaleNormalize::uCnsScaleNormalize() {
    mJointNo = 0;
    mpResource = nullptr;
}

