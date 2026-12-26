// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uFacial.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rFacialAnimation.h"
#include "rFacialPattern.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uFacial::usage() {
}

const MtDTI& uFacial::getDTI() const {
    return uFacial::DTI;
}

uFacial::~uFacial() {
    JointInfo* t0 = mpJointInfo;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t0));
        mpJointInfo = nullptr;
    }
    if (mpPattern != nullptr) {
        mpPattern->release();
        mpPattern = nullptr;
    }
    if (mpAnimation != nullptr) {
        mpAnimation->release();
        mpAnimation = nullptr;
        s32* t1 = mpNowTrackKeyIndexArray;
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t1));
        }
    } else {
        s32* t1 = mpNowTrackKeyIndexArray;
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t1));
        }
    }
}

void uFacial::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpModel", reinterpret_cast<MT_MFUNC>(&::uFacial::getModel), reinterpret_cast<MT_MFUNC>(&::uFacial::attachModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpPattern", "resource", reinterpret_cast<MT_MFUNC>(&::uFacial::getPattern), reinterpret_cast<MT_MFUNC>(&::uFacial::setPattern), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpAnimation", "resource", reinterpret_cast<MT_MFUNC>(&::uFacial::getAnimation), reinterpret_cast<MT_MFUNC>(&::uFacial::setAnimation), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mEyeJointNumRight", reinterpret_cast<MT_MFUNC>(&::uFacial::getREyeJointNo), reinterpret_cast<MT_MFUNC>(&::uFacial::setREyeJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mEyeJointNumLeft", reinterpret_cast<MT_MFUNC>(&::uFacial::getLEyeJointNo), reinterpret_cast<MT_MFUNC>(&::uFacial::setLEyeJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFrame", reinterpret_cast<MT_MFUNC>(&::uFacial::getFrame), reinterpret_cast<MT_MFUNC>(&::uFacial::setFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSpeed", &mSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLoop", &mLoop, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPause", &mPause, 0u, 0u);
}

void uFacial::setup() {
    this->cUnit::setup();
}

__attribute__((weak)) void uFacial::move() {
    DDON_STUB("uFacial::move")
    /* stub */
}

void uFacial::draw(cDraw* pdraw) {
}

void uFacial::attachModel(uModel* pModel) {
    mpModel = pModel;
}

static auto ddon_emit_0x01b5e740 __attribute__((used)) = &uFacial::getModel;

void uFacial::setPattern(rFacialPattern* ppat) {
    if (ppat == mpPattern) {
        return;
    }
    if (mpPattern != nullptr) {
        mpPattern->release();
        mpPattern = nullptr;
    }
    mpPattern = ppat;
    if (ppat != nullptr) {
        ppat->addRef();
    }
    setupFacialWork();
}

static auto ddon_emit_0x01b5e750 __attribute__((used)) = &uFacial::getPattern;

void uFacial::setAnimation(rFacialAnimation* pRAnimation) {
    if (pRAnimation == mpAnimation) {
        return;
    }
    if (mpAnimation != nullptr) {
        mpAnimation->release();
        mpAnimation = nullptr;
    }
    mpAnimation = pRAnimation;
    if (pRAnimation != nullptr) {
        pRAnimation->addRef();
    }
    setupFacialWork();
}

static auto ddon_emit_0x01b5e760 __attribute__((used)) = &uFacial::getAnimation;

void uFacial::updateFrame() {
    // Approximate from the ELF
    mFrame = mFrame + (mSpeed * mDeltaTime);
    if (mpAnimation != nullptr) {
        if (mpNowTrackKeyIndexArray != nullptr) {
            if (mpAnimation->mHeader.TrackNum != 0) {
                s32* v0_0 = mpNowTrackKeyIndexArray;
                unsigned int i0_3 = 0;
                for (rFacialAnimation* v0_5 = mpAnimation;;) {
                    const MtFCurve::DescKey* t0 = v0_5->getKey(i0_3, v0_0[i0_3] + 1);
                    if (t0 != nullptr) {
                        if (t0->frame < static_cast<int>(mFrame)) {
                            s32 t1 = mpAnimation->getKeyIndex(i0_3, mFrame, mpNowTrackKeyIndexArray[i0_3] + 1);
                            mpNowTrackKeyIndexArray[i0_3] = t1;
                        }
                    }
                    if ((i0_3 + 1u) >= mpAnimation->mHeader.TrackNum) {
                        break;
                    } else {
                        v0_0 = mpNowTrackKeyIndexArray;
                        i0_3 += 1u;
                        v0_5 = mpAnimation;
                    }
                }
            }
        }
    }
}

void uFacial::setFrame(f32 fnum) {
    // Approximate from the ELF
    mFrame = fnum;
    if (mpAnimation != nullptr) {
        if (mpNowTrackKeyIndexArray != nullptr) {
            if (mpAnimation->mHeader.TrackNum != 0) {
                u32 i = 0;
                rFacialAnimation* v0_5 = mpAnimation;
                u32 v0_8 = mpAnimation->mHeader.TrackNum - 1u;
                for (f32 v0_9 = fnum;;) {
                    s32 t0 = v0_5->getKeyIndex(i, v0_9, 0);
                    mpNowTrackKeyIndexArray[i] = t0;
                    if (i == v0_8) {
                        break;
                    } else {
                        i = i + 1u;
                        v0_5 = mpAnimation;
                        v0_9 = mFrame;
                    }
                }
            }
        }
    }
}

static auto ddon_emit_0x01b5e770 __attribute__((used)) = &uFacial::getFrame;

s32 uFacial::getREyeJointNo() {
    if (mpAnimation != nullptr) {
        return mpAnimation->getEyeJointNoRight();
    } else {
        return -1;
    }
}

void uFacial::setREyeJointNo(s32 NewEyeJointNo) {
}

s32 uFacial::getLEyeJointNo() {
    if (mpAnimation != nullptr) {
        return mpAnimation->getEyeJointNoLeft();
    } else {
        return 0;
    }
}

void uFacial::setLEyeJointNo(s32 NewEyeJointNo) {
}

MT_CTSTR uFacial::getName() {
    if (mpAnimation != nullptr) {
        MT_CTSTR path = mpAnimation->getPath();
        s32 i;
        s32 p = 0;
        for (i = 0; path[i] != '\0'; i++) {
            if (path[i] == '\\') {
                p = i + 1;
            }
        }
        return &path[p];
    }
    return cUnit::getName();
}

void uFacial::setupFacialWork() {
    if (mpPattern != nullptr) {
        if (mpAnimation != nullptr) {
            u16 t0 = mpPattern->mpHdr->param_num;
            if (t0 != mJointInfoNum) {
                JointInfo* t1 = mpJointInfo;
                if (t1 != nullptr) {
                    MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t1));
                    mpJointInfo = nullptr;
                    u16 t2 = mpPattern->mpHdr->param_num;
                    mpJointInfo = static_cast<JointInfo*>(MtMemoryAllocator::getAllocator(uFacial::DTI)->memAlloc(static_cast<size_t>(static_cast<long>(t2) * 48), 16u));
                } else {
                    mpJointInfo = static_cast<JointInfo*>(MtMemoryAllocator::getAllocator(uFacial::DTI)->memAlloc(static_cast<size_t>(static_cast<long>(t0) * 48), 16u));
                }
                mJointInfoNum = mpPattern->mpHdr->param_num;
            }
            s32* t3 = mpNowTrackKeyIndexArray;
            if (t3 != nullptr) {
                MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t3));
                mpNowTrackKeyIndexArray = nullptr;
            }
            u32 v0_10 = mpAnimation->mHeader.TrackNum;
            mpNowTrackKeyIndexArray = static_cast<s32*>(MtMemoryAllocator::getAllocator(uFacial::DTI)->memAlloc(v0_10 * 4u, 16u));
            if (v0_10 != 0) {
                for (u32 i = 0;;) {
                    s32 t4 = mpAnimation->getKeyIndex(i, mFrame, 0);
                    mpNowTrackKeyIndexArray[i] = t4;
                    if (v0_10 != (i + 1u)) {
                        i = i + 1u;
                    } else {
                        break;
                    }
                }
            }
        } else {
            JointInfo* t5 = mpJointInfo;
            if (t5 != nullptr) {
                MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t5));
                mpJointInfo = nullptr;
            }
            s32* t6 = mpNowTrackKeyIndexArray;
            if (t6 != nullptr) {
                MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t6));
                mpNowTrackKeyIndexArray = nullptr;
            }
            mJointInfoNum = 0;
        }
    } else {
        JointInfo* t5 = mpJointInfo;
        if (t5 != nullptr) {
            MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t5));
            mpJointInfo = nullptr;
        }
        s32* t6 = mpNowTrackKeyIndexArray;
        if (t6 != nullptr) {
            MtMemoryAllocator::getAllocator(uFacial::DTI)->memFree(static_cast<void*>(t6));
            mpNowTrackKeyIndexArray = nullptr;
        }
        mJointInfoNum = 0;
    }
}

__attribute__((weak)) void uFacial::updateFacial() {
    DDON_STUB("uFacial::updateFacial")
    /* stub */
}

__attribute__((weak)) void uFacial::updateEye() {
    DDON_STUB("uFacial::updateEye")
    /* stub */
}

__attribute__((weak)) void uFacial::updateEyeJoint(u32 TargetEyeJointNo) {
    DDON_STUB("uFacial::updateEyeJoint")
    /* stub */
}

inline uFacial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFacial::MyDTI uFacial::DTI("uFacial", &::cUnit::DTI, 128ul, 0u, 0u);

MtObject* uFacial::MyDTI::newInstance() const {
    return new (16u) uFacial;
}

