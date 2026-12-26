// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "uMaterialControl.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cUnit.h"
#include "nDrawMaterial.h"
#include "uBaseModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uMaterialControl::usage() {
}

const MtDTI& uMaterialControl::getDTI() const {
    return uMaterialControl::DTI;
}

uMaterialControl::~uMaterialControl() {
    DDON_STUB("uMaterialControl::~uMaterialControl")
    /* stub */
}

void uMaterialControl::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpTarget", reinterpret_cast<MtObject* *>(&mpTarget), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mControlAllSlot", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::isControlAllSlot), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::setControlAllSlot), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mController", static_cast<MtObject*>(&mController[0]), 32u, 32u);
}

MtUI* uMaterialControl::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uMaterialControl::move() {
    DDON_STUB("uMaterialControl::move")
    /* stub */
}

static auto ddon_emit_0x01b63120 __attribute__((used)) = &uMaterialControl::isControlAllSlot;

void uMaterialControl::setControlAllSlot(bool v) {
    // Approximate from the ELF
    if (mControlAllSlot != v) {
        mControlAllSlot = v;
        if (!v) {
            if (mpTarget != nullptr) {
                if (mpTarget->mMaterialNum != 0) {
                    unsigned int i0_3 = 0;
                    uBaseModel* v0_5 = mpTarget;
                    for (u32 v0_8 = mpTarget->mMaterialNum - 1u;;) {
                        v0_5->getMaterial(i0_3)->resetAllAnimation();
                        if (i0_3 == v0_8) {
                            break;
                        } else {
                            i0_3 += 1u;
                            v0_5 = mpTarget;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtObject* uMaterialControl::MyDTI::newInstance() const {
    DDON_STUB("uMaterialControl::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uMaterialControl::Controller::getDTI() const {
    return uMaterialControl::Controller::DTI;
}

uMaterialControl::Controller::~Controller() {
}

void uMaterialControl::Controller::update() {
    if (mpParent != nullptr) {
        if (mpParent->mpTarget != nullptr) {
            if (mAnimation.value != nullptr) {
                if (mAnimation.value->length != 0) {
                    u32 n = mpParent->mpTarget->mMaterialNum;
                    if (n != 0) {
                        unsigned int i0_3 = 0;
                        for (uBaseModel* v0_5 = mpParent->mpTarget;;) {
                            nDraw::Material* t0 = v0_5->getMaterial(i0_3);
                            if (mControlID > -1) {
                                if (mControlID == static_cast<int>(t0->mID)) {
                                    if (t0->mpAnimation != nullptr) {
                                        s32 t1 = t0->mpAnimation->getNo(mAnimation.ptr());
                                        t0->setAnimation(static_cast<nDraw::Material::SLOT_TYPE>(mSlot), t1);
                                        if (t1 > -1) {
                                            u32 t2 = mSlot;
                                            t0->mAnimationState[t2].frame = fmodf(mFrame, static_cast<float>(t0->mpAnimation->mpList->animations[static_cast<unsigned int>(t1)]->length));
                                        }
                                    }
                                }
                            } else {
                                if (t0->mpAnimation != nullptr) {
                                    s32 t1 = t0->mpAnimation->getNo(mAnimation.ptr());
                                    t0->setAnimation(static_cast<nDraw::Material::SLOT_TYPE>(mSlot), t1);
                                    if (t1 > -1) {
                                        u32 t2 = mSlot;
                                        t0->mAnimationState[t2].frame = fmodf(mFrame, static_cast<float>(t0->mpAnimation->mpList->animations[static_cast<unsigned int>(t1)]->length));
                                    }
                                }
                            }
                            if (n == (i0_3 + 1u)) {
                                break;
                            } else {
                                i0_3 += 1u;
                                v0_5 = mpParent->mpTarget;
                            }
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtVector4 uMaterialControl::Controller::getBaseMapFactor() {
    DDON_STUB("uMaterialControl::Controller::getBaseMapFactor")
    __builtin_unreachable();
}

void uMaterialControl::Controller::setBaseMapFactor(const MtVector4& factor) {
    if (mpParent != nullptr) {
        if (mpParent->mpTarget != nullptr) {
            u32 n = mpParent->mpTarget->mMaterialNum;
            if (n != 0) {
                unsigned int i0_3 = 0;
                for (uBaseModel* v0_5 = mpParent->mpTarget;;) {
                    nDraw::Material* t0 = v0_5->getMaterial(i0_3);
                    if (mControlID > -1) {
                        if (mControlID == static_cast<int>(t0->mID)) {
                            t0->setBaseColor(factor);
                        }
                    } else {
                        t0->setBaseColor(factor);
                    }
                    if (n == (i0_3 + 1u)) {
                        break;
                    } else {
                        i0_3 += 1u;
                        v0_5 = mpParent->mpTarget;
                    }
                }
            }
        }
    }
}

void uMaterialControl::Controller::setBaseUVOffset(const MtVector2& v) {
    if (mpParent != nullptr) {
        if (mpParent->mpTarget != nullptr) {
            u32 n = mpParent->mpTarget->mMaterialNum;
            if (n != 0) {
                unsigned int i0_3 = 0;
                for (uBaseModel* v0_5 = mpParent->mpTarget;;) {
                    nDraw::Material* t0 = v0_5->getMaterial(i0_3);
                    if (mControlID > -1) {
                        if (mControlID == static_cast<int>(t0->mID)) {
                            t0->setBaseUVOffset(v);
                        }
                    } else {
                        t0->setBaseUVOffset(v);
                    }
                    if (n == (i0_3 + 1u)) {
                        break;
                    } else {
                        i0_3 += 1u;
                        v0_5 = mpParent->mpTarget;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtVector2 uMaterialControl::Controller::getBaseUVOffset() {
    DDON_STUB("uMaterialControl::Controller::getBaseUVOffset")
    __builtin_unreachable();
}

void uMaterialControl::Controller::setBaseUVScale(const MtVector2& v) {
    if (mpParent != nullptr) {
        if (mpParent->mpTarget != nullptr) {
            u32 n = mpParent->mpTarget->mMaterialNum;
            if (n != 0) {
                unsigned int i0_3 = 0;
                for (uBaseModel* v0_5 = mpParent->mpTarget;;) {
                    nDraw::Material* t0 = v0_5->getMaterial(i0_3);
                    if (mControlID > -1) {
                        if (mControlID == static_cast<int>(t0->mID)) {
                            t0->setBaseUVScale(v);
                        }
                    } else {
                        t0->setBaseUVScale(v);
                    }
                    if (n == (i0_3 + 1u)) {
                        break;
                    } else {
                        i0_3 += 1u;
                        v0_5 = mpParent->mpTarget;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtVector2 uMaterialControl::Controller::getBaseUVScale() {
    DDON_STUB("uMaterialControl::Controller::getBaseUVScale")
    __builtin_unreachable();
}

static auto ddon_emit_0x01b62f60 __attribute__((used)) = &uMaterialControl::Controller::setFrame;

static auto ddon_emit_0x01b62f50 __attribute__((used)) = &uMaterialControl::Controller::getFrame;

static auto ddon_emit_0x01b62f30 __attribute__((used)) = &uMaterialControl::Controller::getSlot;

static auto ddon_emit_0x01b62f40 __attribute__((used)) = &uMaterialControl::Controller::setSlot;

void uMaterialControl::Controller::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mControlID", &mControlID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "BaseMapFactor", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getBaseMapFactor), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setBaseMapFactor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "BaseUVOffset", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getBaseUVOffset), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setBaseUVOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "BaseUVScale", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getBaseUVScale), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setBaseUVScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAnimation", &mAnimation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSlot", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getSlot), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setSlot), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFrame", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getFrame), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "UVOffset0", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getUVOffset0), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setUVOffset0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "UVOffset1", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getUVOffset1), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setUVOffset1), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "UVOffset2", reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::getUVOffset2), reinterpret_cast<MT_MFUNC>(&::uMaterialControl::Controller::setUVOffset2), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* uMaterialControl::Controller::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void uMaterialControl::Controller::setUVOffset0(const MtFloat2& v) {
    DDON_STUB("uMaterialControl::Controller::setUVOffset0")
    /* stub */
}

__attribute__((weak)) void uMaterialControl::Controller::setUVOffset1(const MtFloat2& v) {
    DDON_STUB("uMaterialControl::Controller::setUVOffset1")
    /* stub */
}

__attribute__((weak)) void uMaterialControl::Controller::setUVOffset2(const MtFloat2& v) {
    DDON_STUB("uMaterialControl::Controller::setUVOffset2")
    /* stub */
}

__attribute__((weak)) MtFloat2 uMaterialControl::Controller::getUVOffset0() {
    DDON_STUB("uMaterialControl::Controller::getUVOffset0")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat2 uMaterialControl::Controller::getUVOffset1() {
    DDON_STUB("uMaterialControl::Controller::getUVOffset1")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat2 uMaterialControl::Controller::getUVOffset2() {
    DDON_STUB("uMaterialControl::Controller::getUVOffset2")
    __builtin_unreachable();
}

MtObject* uMaterialControl::Controller::MyDTI::newInstance() const {
    return new (16u) uMaterialControl::Controller;
}

inline uMaterialControl::Controller::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMaterialControl::Controller::MyDTI uMaterialControl::Controller::DTI("uMaterialControl::Controller", &::MtObject::DTI, 40ul, 0u, 0u);

inline uMaterialControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMaterialControl::MyDTI uMaterialControl::DTI("uMaterialControl", &::cUnit::DTI, 1368ul, 0u, 0u);

