// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "uCnsRotateLimit.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsRotateLimit.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCnsRotateLimit::usage() {
}

const MtDTI& uCnsRotateLimit::getDTI() const {
    return uCnsRotateLimit::DTI;
}

uCnsRotateLimit::uCnsRotateLimit() {
    mJointNo = 0;
    mOrder = ORDER_YZX;
    mAxis = AXIS_ALL;
    mRotMax = MtVector3(3.141593f, 3.141593f, 3.141593f);
    mRotMin = MtVector3(-3.141593f, -3.141593f, -3.141593f);
    mpResource = nullptr;
}

uCnsRotateLimit::~uCnsRotateLimit() {
}

void uCnsRotateLimit::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResouce", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::getJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::setJointNoForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Order", reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::getOrder), reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::setOrder), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Axis", reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::getAxis), reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::setAxis), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "RotMax", reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::getRotMax), reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::setRotMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "RotMin", reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::getRotMin), reinterpret_cast<MT_MFUNC>(&::uCnsRotateLimit::setRotMin), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uCnsRotateLimit::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsRotateLimit::draw(cDraw* pDraw) {
}

void uCnsRotateLimit::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsRotateLimit::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                setCnsRotateLimitRes(static_cast<rCnsRotateLimit*>(pRes));
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    } else {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
    }
}

cResource* uCnsRotateLimit::getResource() {
    return mpResource;
}

__attribute__((weak)) void uCnsRotateLimit::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uCnsRotateLimit::adjust")
    /* stub */
}

void uCnsRotateLimit::remove() {
    removeConstraint(getModel(), static_cast<s32>(mJointNo));
}

void uCnsRotateLimit::update() {
    remove();
    u32 t0 = mJointNo;
    uModel* t1 = getModel();
    if (!uConstraint::checkJointNo(t1, static_cast<s32>(t0))) {
        return;
    }
    setConstraint(t1, static_cast<s32>(t0));
    mJointNo = t0;
}

void uCnsRotateLimit::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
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

void uCnsRotateLimit::solveLimitRot(MtVector3& dest_rot) {
    if ((mAxis & 1u) != 0) {
        if (mRotMin.x > dest_rot.x) {
            dest_rot.x = mRotMin.x;
        } else {
            if (dest_rot.x > mRotMax.x) {
                dest_rot.x = mRotMax.x;
            }
        }
    }
    if ((mAxis & 2u) != 0) {
        if (mRotMin.y > dest_rot.y) {
            dest_rot.y = mRotMin.y;
        } else {
            if (dest_rot.y > mRotMax.y) {
                dest_rot.y = mRotMax.y;
            }
        }
    }
    if ((mAxis & 4u) == 0) {
        return;
    }
    if (mRotMin.z > dest_rot.z) {
        dest_rot.z = mRotMin.z;
    } else {
        if (dest_rot.z > mRotMax.z) {
            dest_rot.z = mRotMax.z;
        }
    }
}

__attribute__((weak)) void uCnsRotateLimit::setCnsRotateLimitRes(rCnsRotateLimit* pRes) {
    DDON_STUB("uCnsRotateLimit::setCnsRotateLimitRes")
    /* stub */
}

static auto ddon_emit_0x01b67ad0 __attribute__((used)) = &uCnsRotateLimit::getJointNo;

bool uCnsRotateLimit::setJointNo(u32 JntNo) {
    uModel* pModel = getModel();
    if (uConstraint::checkJointNo(pModel, static_cast<s32>(JntNo))) {
        setConstraint(pModel, static_cast<s32>(JntNo));
        mJointNo = JntNo;
        return true;
    } else {
        return false;
    }
}

static auto ddon_emit_0x01b67b30 __attribute__((used)) = &uCnsRotateLimit::getOrder;

static auto ddon_emit_0x01b67b40 __attribute__((used)) = &uCnsRotateLimit::setOrder;

static auto ddon_emit_0x01b67b60 __attribute__((used)) = &uCnsRotateLimit::getAxis;

static auto ddon_emit_0x01b67b70 __attribute__((used)) = &uCnsRotateLimit::setAxis;

MtVector3 uCnsRotateLimit::getRotMax() {
    return MtVector3(57.295776f * mRotMax.x, 57.295776f * mRotMax.y, 57.295776f * mRotMax.z);
}

__attribute__((weak)) void uCnsRotateLimit::setRotMax(const MtVector3& max_limit) {
    DDON_STUB("uCnsRotateLimit::setRotMax")
    /* stub */
}

MtVector3 uCnsRotateLimit::getRotMin() {
    return MtVector3(57.295776f * mRotMin.x, 57.295776f * mRotMin.y, 57.295776f * mRotMin.z);
}

__attribute__((weak)) void uCnsRotateLimit::setRotMin(const MtVector3& min_limit) {
    DDON_STUB("uCnsRotateLimit::setRotMin")
    /* stub */
}

void uCnsRotateLimit::setJointNoForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    if (!uConstraint::checkJointNo(t0, static_cast<s32>(JntNo))) {
        return;
    }
    setConstraint(t0, static_cast<s32>(JntNo));
    mJointNo = JntNo;
}

inline uCnsRotateLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsRotateLimit::MyDTI uCnsRotateLimit::DTI("uCnsRotateLimit", &::uConstraint::DTI, 208ul, 0u, 0u);

__attribute__((weak)) MtObject* uCnsRotateLimit::MyDTI::newInstance() const {
    DDON_STUB("uCnsRotateLimit::MyDTI::newInstance")
    return nullptr;
}

