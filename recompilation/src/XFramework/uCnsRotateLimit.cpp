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

inline uCnsRotateLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsRotateLimit::MyDTI uCnsRotateLimit::DTI("uCnsRotateLimit", &::uConstraint::DTI, 208ul, 0u, 0u);

MtObject* uCnsRotateLimit::MyDTI::newInstance() const {
    return new (16u) uCnsRotateLimit;
}

void uCnsRotateLimit::usage() {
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

static auto ddon_emit_0x01b67ad0 __attribute__((used)) = &uCnsRotateLimit::getJointNo;

void uCnsRotateLimit::setJointNoForProperty(u32 JntNo) {
    uModel* t0 = getModel();
    if (!uConstraint::checkJointNo(t0, static_cast<s32>(JntNo))) {
        return;
    }
    setConstraint(t0, static_cast<s32>(JntNo));
    mJointNo = JntNo;
}

static auto ddon_emit_0x01b67b30 __attribute__((used)) = &uCnsRotateLimit::getOrder;

static auto ddon_emit_0x01b67b40 __attribute__((used)) = &uCnsRotateLimit::setOrder;

static auto ddon_emit_0x01b67b60 __attribute__((used)) = &uCnsRotateLimit::getAxis;

static auto ddon_emit_0x01b67b70 __attribute__((used)) = &uCnsRotateLimit::setAxis;

MtVector3 uCnsRotateLimit::getRotMax() {
    return MtVector3(57.295776f * mRotMax.x, 57.295776f * mRotMax.y, 57.295776f * mRotMax.z);
}

void uCnsRotateLimit::setRotMax(const MtVector3& max_limit) {
    if (max_limit.x > 180.0f || max_limit.y > 180.0f || max_limit.z > 180.0f || max_limit.x < 0.0f || max_limit.y < 0.0f || max_limit.z < 0.0f) {
        MtString work;
        work.format("Max limit ( %d >= limit >= 0 )", 180);
    }
    mRotMax.x = max_limit.x * 0.0174532942f;
    mRotMax.y = max_limit.y * 0.0174532942f;
    mRotMax.z = max_limit.z * 0.0174532942f;
    mRotMax = mRotMax.minimize(MtVector3(3.14159274f, 3.14159274f, 3.14159274f));
    mRotMax = mRotMax.maximize(MtVector3::Zero);
}

MtVector3 uCnsRotateLimit::getRotMin() {
    return MtVector3(57.295776f * mRotMin.x, 57.295776f * mRotMin.y, 57.295776f * mRotMin.z);
}

void uCnsRotateLimit::setRotMin(const MtVector3& min_limit) {
    if (min_limit.x < -180.0f || min_limit.y < -180.0f || min_limit.z < -180.0f || min_limit.x > 0.0f || min_limit.y > 0.0f || min_limit.z > 0.0f) {
        MtString work;
        work.format("Min limit ( -%d <= limit <= 0 )", 180);
    }
    mRotMin.x = min_limit.x * 0.0174532942f;
    mRotMin.y = min_limit.y * 0.0174532942f;
    mRotMin.z = min_limit.z * 0.0174532942f;
    mRotMin = mRotMin.maximize(MtVector3(-3.14159274f, -3.14159274f, -3.14159274f));
    mRotMin = mRotMin.minimize(MtVector3::Zero);
}

MtUI* uCnsRotateLimit::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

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

void uCnsRotateLimit::setCnsRotateLimitRes(rCnsRotateLimit* pRes) {
    if (mpResource != pRes) {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
        mpResource = pRes;
        if (pRes != nullptr) {
            pRes->addRef();
            uConstraint::setResource(pRes);
            mJointNo = pRes->mData.jointNo;
            mOrder = pRes->mData.order;
            mAxis = pRes->mData.axis;
            mRotMax = pRes->mData.rotMax;
            mRotMin = pRes->mData.rotMin;
        }
    }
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

__attribute__((weak)) void uCnsRotateLimit::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uCnsRotateLimit::adjust")
    /* stub */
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

const MtDTI& uCnsRotateLimit::getDTI() const {
    return uCnsRotateLimit::DTI;
}

cResource* uCnsRotateLimit::getResource() {
    return mpResource;
}

inline void* uCnsRotateLimit::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCnsRotateLimit::DTI.::MtDTI::getID());
}

