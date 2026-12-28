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

inline uFacial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFacial::MyDTI uFacial::DTI("uFacial", &::cUnit::DTI, 128ul, 0u, 0u);

MtObject* uFacial::MyDTI::newInstance() const {
    return new (16u) uFacial;
}

void uFacial::usage() {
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

static auto ddon_emit_0x01b5e740 __attribute__((used)) = &uFacial::getModel;

void uFacial::attachModel(uModel* pModel) {
    mpModel = pModel;
}

static auto ddon_emit_0x01b5e750 __attribute__((used)) = &uFacial::getPattern;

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

static auto ddon_emit_0x01b5e760 __attribute__((used)) = &uFacial::getAnimation;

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

static auto ddon_emit_0x01b5e770 __attribute__((used)) = &uFacial::getFrame;

void uFacial::setFrame(f32 fnum) {
    mFrame = fnum;
    if (mpAnimation == nullptr || mpNowTrackKeyIndexArray == nullptr) {
        return;
    }
    const u32 TrackNum = mpAnimation->getTrackNum();
    for (u32 i = 0; i < TrackNum; i++) {
        mpNowTrackKeyIndexArray[i] = mpAnimation->getKeyIndex(i, mFrame, 0);
    }
}

void uFacial::setup() {
    this->cUnit::setup();
}

void uFacial::move() {
    if (mpModel != nullptr && !mpModel->isEnable()) {
        detachModel();
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpPattern == nullptr || mpAnimation == nullptr) {
        return;
    }
    updateFacial();
    updateEye();
    mpModel->updateWorldMatrixEx(0);
    if (!mPause) {
        updateFrame();
    }
    const f32 FrameMax = getFrameNum();
    if (mFrame >= FrameMax) {
        if (mLoop) {
            mFrame -= FrameMax;
            memset(mpNowTrackKeyIndexArray, 0, sizeof(s32) * mpAnimation->getTrackNum());
        } else {
            mFrame = FrameMax - 1.0f;
        }
    }
}

__attribute__((weak)) void uFacial::updateFacial() {
    DDON_STUB("uFacial::updateFacial")
    /* stub */
}

void uFacial::updateEye() {
    if (mpAnimation == nullptr) {
        return;
    }
    if (mpAnimation->isEnableExtendEye()) {
        return;
    }
    uModel::Joint* pj = nullptr;
    const s32 EyeJointNoRight = mpAnimation ? mpAnimation->getEyeJointNoRight() : -1;
    const s32 EyeJointNoLeft = mpAnimation ? mpAnimation->getEyeJointNoLeft() : 0;
    pj = mpModel->mJointTable[EyeJointNoRight & 0xff] == 0xff ? nullptr : &mpModel->mJoint[mpModel->mJointTable[EyeJointNoRight & 0xff]];
    if (pj) {
        updateEyeJoint(EyeJointNoRight);
        MtMatrix mat(pj->mQuat);
        mat.mulRotTransXYZ(MtVector3(mpAnimation->getValue(rFacialAnimation::EYE_DEFAULT_TRACK_RY, mFrame, mpNowTrackKeyIndexArray[rFacialAnimation::EYE_DEFAULT_TRACK_RY]), mpAnimation->getValue(rFacialAnimation::EYE_DEFAULT_TRACK_RX, mFrame, mpNowTrackKeyIndexArray[rFacialAnimation::EYE_DEFAULT_TRACK_RX]), 0.0f), pj->mTrans);
        pj->mQuat.setRotationMatrix(mat);
    }
    pj = mpModel->mJointTable[EyeJointNoLeft & 0xff] == 0xff ? nullptr : &mpModel->mJoint[mpModel->mJointTable[EyeJointNoLeft & 0xff]];
    if (pj) {
        updateEyeJoint(EyeJointNoLeft);
        MtMatrix mat(pj->mQuat);
        mat.mulRotTransXYZ(MtVector3(mpAnimation->getValue(rFacialAnimation::EYE_DEFAULT_TRACK_LY, mFrame, mpNowTrackKeyIndexArray[rFacialAnimation::EYE_DEFAULT_TRACK_LY]), mpAnimation->getValue(rFacialAnimation::EYE_DEFAULT_TRACK_LX, mFrame, mpNowTrackKeyIndexArray[rFacialAnimation::EYE_DEFAULT_TRACK_LX]), 0.0f), pj->mTrans);
        pj->mQuat.setRotationMatrix(mat);
    }
}

void uFacial::updateFrame() {
    mFrame += mSpeed * mDeltaTime;
    if (mpAnimation == nullptr || mpNowTrackKeyIndexArray == nullptr) {
        return;
    }
    for (u32 i = 0; i < mpAnimation->getTrackNum(); i++) {
        const MtFCurve::DescKey* pKey = mpAnimation->getKey(i, mpNowTrackKeyIndexArray[i] + 1);
        if (pKey == nullptr) {
            continue;
        }
        if (static_cast<s32>(mFrame) > pKey->frame) {
            mpNowTrackKeyIndexArray[i] = mpAnimation->getKeyIndex(i, mFrame, mpNowTrackKeyIndexArray[i] + 1);
        }
    }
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

__attribute__((weak)) void uFacial::updateEyeJoint(u32 TargetEyeJointNo) {
    DDON_STUB("uFacial::updateEyeJoint")
    /* stub */
}

void uFacial::draw(cDraw* pdraw) {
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

const MtDTI& uFacial::getDTI() const {
    return uFacial::DTI;
}

inline void uFacial::detachModel() {
    mpModel = nullptr;
}

inline s32 uFacial::getFrameNum() {
    if (mpAnimation != nullptr) {
        return mpAnimation->getFrameNum();
    }
    return 0;
}

