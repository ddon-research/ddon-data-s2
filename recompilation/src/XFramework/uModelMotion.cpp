// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "uModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "nMotion.h"
#include "rModel.h"
#include "rMotionList.h"
#include "uBaseModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uModel::Motion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::Motion::MyDTI uModel::Motion::DTI("uModel::Motion", &::MtObject::DTI, 384ul, 0u, 0u);

MtObject* uModel::Motion::MyDTI::newInstance() const {
    return new (16u) Motion;
}

uModel::Motion::Motion() {
    setMotionNo(0xffffu);
    mBlend = 1.0f;
    mInterCount = 0.0f;
    mInterFrame = 0.0f;
    mInterRate = 0.0f;
    mState = 0u;
    mPrevState = 0u;
    mAttr = 0u;
    mFrame = 0.0f;
    mPrevFrame = 0.0f;
    mCarryFrame = 0.0f;
    mSpeed = 1.0f;
    mFrameMax = 0.0f;
    mStartFrame = 0.0f;
    mJoint = nullptr;
    mPrevDeltaFrame = 1.0f;
    mCarryQuat = MtQuaternion::Identity;
    mCarryTrans = MtVector3::Zero;
    memset(mpSeqInfo, 0, sizeof(mpSeqInfo));
    memset(mSequence, 0, sizeof(mSequence));
    memset(mPrevSequence, 0, sizeof(mPrevSequence));
    mInterCurve = MtEaseCurve::Exponent;
    memset(&mTransParam, 0, sizeof(mTransParam));
    mKeyFrameNum = 0u;
    mpKeyFrameInfo = nullptr;
    mpKeyFrameData = nullptr;
}

void uModel::Motion::setMotionNo(u32 no) {
    mMotionNo = static_cast<unsigned short>(no);
    u16 t0 = mState;
    mState = t0 | 2;
    mInterCount = mInterFrame;
    if (mInterCount == 0.0f) {
        return;
    }
    mState = t0 | 258;
}

static auto ddon_emit_0x01b637f0 __attribute__((used)) = &uModel::Motion::setSpeed;

uModel::Motion::~Motion() {
    MtMemoryAllocator::getAllocator(uModel::Motion::DTI)->memFree(static_cast<void*>(mJoint));
}

MtUI* uModel::Motion::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uModel::Motion::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMotionNo", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getMotionNo), reinterpret_cast<MT_MFUNC>(&::uModel::Motion::setMotionNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMotionNoHex", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getMotionNo), reinterpret_cast<MT_MFUNC>(&::uModel::Motion::setMotionNo), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFrame", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getPrevFrame), reinterpret_cast<MT_MFUNC>(&::uModel::Motion::setFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFrameMax", &mFrameMax, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mSpeed", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getSpeed), reinterpret_cast<MT_MFUNC>(&::uModel::Motion::setSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlend", &mBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterCount", &mInterCount, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterFrame", &mInterFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLoopFrame", &mLoopFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mState", &mState, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterCurve", &mInterCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSequence", &mSequence[0], 2080u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mPrevSequence", &mPrevSequence[0], 2080u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "KeyFrameNum", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrameNum), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "HasKeyFrame", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::hasKeyFrame), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrameNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "KeyFrame", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrame), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrameNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PrevKeyFrame", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getPrevKeyFrame), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrameNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U16, "KeyFrameWork", reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrameWork), static_cast<MT_MFUNC>(0), 163u, reinterpret_cast<MT_MFUNC>(&::uModel::Motion::getKeyFrameNum), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mPrevTrans", &mPrevTrans, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPrevQuat", &mPrevQuat, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseTrans", &mBaseTrans, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBaseQuat", &mBaseQuat, 1u, 0u);
}

static auto ddon_emit_0x01b63800 __attribute__((used)) = &uModel::Motion::getMotionNo;

static auto ddon_emit_0x01b63810 __attribute__((used)) = &uModel::Motion::getPrevFrame;

static auto ddon_emit_0x01b63820 __attribute__((used)) = &uModel::Motion::setFrame;

static auto ddon_emit_0x01b63830 __attribute__((used)) = &uModel::Motion::getSpeed;

static auto ddon_emit_0x01b63840 __attribute__((used)) = &uModel::Motion::getKeyFrameNum;

bool uModel::Motion::hasKeyFrame(u32 idx) const {
    if (idx < mKeyFrameNum) {
        return mpKeyFrameInfo[idx].key_num != 0;
    } else {
        return false;
    }
}

u32 uModel::Motion::getKeyFrame(u32 idx) const {
    if (idx < mKeyFrameNum) {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mpKeyFrameData[idx]) + 4);
    } else {
        return 0;
    }
}

u32 uModel::Motion::getPrevKeyFrame(u32 idx) const {
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mpKeyFrameData[idx]) + 8);
}

u16 uModel::Motion::getKeyFrameWork(u32 idx) const {
    if (idx < mKeyFrameNum) {
        return static_cast<unsigned short>(mpKeyFrameInfo[idx].info >> 8);
    } else {
        return 0;
    }
}

u32 uModel::Motion::calcSequence(u32 page, s32 minframe, s32 maxframe) {
    nMotion::SEQUENCE_INFO* pinfo = mpSeqInfo[page];
    if (pinfo == nullptr) {
        return 0;
    }
    u32 dst = 0;
    s32 frame = 0;
    u32* psrc = pinfo->seq;
    for (s32 i = 0; i < static_cast<s32>(pinfo->seq_num); ++i) {
        u32 seq = psrc[i * 2];
        s32 len = psrc[i * 2 + 1];
        frame += len;
        if (frame > minframe) {
            dst |= seq;
        }
        if (frame > maxframe) {
            break;
        }
    }
    return dst;
}

bool uModel::Motion::isMotionEnd() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 10)) & 4) >> 2);
}

bool uModel::Motion::isMotionNextEnd() const {
    return (mState & 5) != 0;
}

f32 uModel::Motion::getKeyFrameF32(u32 idx) const {
    return mpKeyFrameData[idx].value_f32;
}

void uModel::Motion::calcKeyFrame(f32 frame) {
    if (mpKeyFrameInfo == nullptr) {
        return;
    }
    for (u32 i = 0; i < mKeyFrameNum; i++) {
        nMotion::KEYFRAME_INFO& spi = mpKeyFrameInfo[i];
        KeyFrameData& kfd = mpKeyFrameData[i];
        if (spi.key_num == 0) {
            kfd.value = 0;
            continue;
        }
        if (spi.key_num == 1) {
            kfd.value = spi.key[0].value;
            continue;
        }
        const u32 lastIdx = spi.key_num - 1;
        u32 keyIdx = kfd.index;
        nMotion::KEYINFO_U32* curr;
        nMotion::KEYINFO_U32* next;
        curr = &spi.key[keyIdx];
        if (curr->frame > frame) {
            if (keyIdx == 0) {
                kfd.value = curr->value;
                continue;
            }
            keyIdx = 0;
            curr = &spi.key[keyIdx];
            if (curr->frame > frame) {
                kfd.index = keyIdx;
                kfd.value = curr->value;
                continue;
            }
        } else if (keyIdx == lastIdx) {
            kfd.value = curr->value;
            continue;
        }
        next = &spi.key[keyIdx + 1];
        while (next->frame < frame) {
            keyIdx++;
            if (keyIdx == lastIdx) {
                break;
            }
            next++;
        }
        if (keyIdx == lastIdx) {
            kfd.index = keyIdx;
            kfd.value = next->value;
            continue;
        }
        curr = &spi.key[keyIdx];
        kfd.index = keyIdx;
        f32 d;
        switch (curr->curve) {
        case 1:
            d = (frame - curr->frame) / (next->frame - curr->frame);
            switch (spi.type) {
            case 0:
                kfd.value_s32 = static_cast<s32>(d * (next->valS32 - curr->valS32)) + curr->valS32;
                continue;
            case 1:
                kfd.value_f32 = d * (next->valF32 - curr->valF32) + curr->valF32;
                continue;
            }
            break;
        case 0:
            kfd.value = curr->value;
            continue;
        case 2:
            d = (frame - curr->frame) / (next->frame - curr->frame);
            switch (spi.type) {
            case 0:
                kfd.value_s32 = curr->valS32 + static_cast<s32>((2 * curr->valS32 + curr->paramF[0] - 2 * next->valS32 + curr->paramF[1]) * d * d * d + (-3 * curr->valS32 + -2.0f * curr->paramF[0] + 3 * next->valS32 - curr->paramF[1]) * d * d + curr->paramF[0] * d);
                continue;
            case 1:
                kfd.value_f32 = (2.0f * curr->valF32 + curr->paramF[0] - 2.0f * next->valF32 + curr->paramF[1]) * d * d * d + (-3.0f * curr->valF32 - 2.0f * curr->paramF[0] + 3.0f * next->valF32 - curr->paramF[1]) * d * d + curr->paramF[0] * d + curr->valF32;
                continue;
            }
            break;
        }
        kfd.value = 0;
    }
}

void uModel::interpolateMotion() {
    if (!isInterpolating()) {
        mMotionInterpolateAttr = 0;
        return;
    }
    const u32 jntNum = mJointNum;
    for (u32 i = 0; i < jntNum; i++) {
        InterpolationJoint& im = mpInterpolationJoint[i];
        Joint* pj = &mJoint[i];
        if (im.mMotType == 0xffffffff || (pj->mAttr & (Joint::A_DISABLE_MOTION | Joint::A_DISABLE_INTERPOLATE))) {
            continue;
        }
        f32 rate = mMotion[im.mMotType].mInterRate;
        if (rate == 0.0f) {
            continue;
        }
        pj->mQuat = MtQuaternion::lerp(pj->mQuat, im.mQuat, rate);
        pj->mTrans = MtVector3::lerp(pj->mTrans, im.mTrans, rate);
        pj->mScale = MtVector3::lerp(pj->mScale, im.mScale, rate);
    }
}

bool uModel::isInterpolating() {
    u32 v0_1 = mBlendNum;
    bool b2_0;
    if (v0_1 == 0) {
        b2_0 = false;
    } else {
        for (unsigned int i0_2 = 0;;) {
            if ((mMotion[i0_2].mState & 256) != 0) {
                b2_0 = true;
                return b2_0;
            } else {
                if ((i0_2 + 1u) < v0_1) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
        b2_0 = false;
    }
    return b2_0;
}

void uModel::moveMotion() {
    if (mpModel == nullptr || mBlendNum == 0) {
        return;
    }
    const u32 blendNum = mBlendNum;
    for (u32 i = 0; i != blendNum; i++) {
        if (mMotion[i].mState & Motion::S_SETUP) {
            setupMotion();
            break;
        }
    }
    u32 attr = 0;
    for (u32 i = 0; i != blendNum; i++) {
        attr |= mMotion[i].mAttr;
    }
    mMotionCalcFlag = (mMotionCalcFlag & 0xff000000) | (attr & 0x00ffffff);
    mMotionCalcFlag |= mMotionInterpolateAttr & 0x00ffffff;
    updateMotionParam();
    updateFrame();
}

__attribute__((weak)) void uModel::setupMotion() {
    DDON_STUB("uModel::setupMotion")
    /* stub */
}

__attribute__((weak)) void uModel::updateMotionParam() {
    DDON_STUB("uModel::updateMotionParam")
    /* stub */
}

__attribute__((weak)) void uModel::updateFrame() {
    DDON_STUB("uModel::updateFrame")
    /* stub */
}

void uModel::setupMotionParam(MOT_TYPE src, nMotion::MOTION_INFO* pinfo) {
    if (pinfo == nullptr) {
        return;
    }
    
    const nMotion::MOTION_PARAM* param = pinfo->param;
    const u32 param_num = pinfo->param_num;
    
    uModel::Motion* pmot = &mMotion[static_cast<u32>(src)];
    memset(&pmot->mQuatParam, 0, sizeof(nMotion::MPARAM_WORK));
    memset(&pmot->mTransParam, 0, sizeof(nMotion::MPARAM_WORK));
    
    pmot->mFrameMax = static_cast<f32>(pinfo->frame_num - 1);
    for (s32 i = 0; i < 4; i++) {
        pmot->mpSeqInfo[i] = &pinfo->seq_info[i];
    }
    
    pmot->mKeyFrameNum = mKeyFrameNum <= pinfo->kf_num ? mKeyFrameNum : pinfo->kf_num;
    pmot->mpKeyFrameInfo = pinfo->kf_info;
    
    if (pinfo->loop_frame < 0) {
        pmot->mLoopFrame = 0.0f;
        pmot->mAttr |= uModel::Motion::A_LOOP_OFF;
    } else {
        pmot->mLoopFrame = static_cast<f32>(pinfo->loop_frame);
    }
    
    if (pinfo->attr & nMotion::MOTION_INFO::A_SCALE_GLOBAL) {
        pmot->mAttr |= uModel::Motion::A_SCALE_INHERIT_OFF;
    }
    if (pinfo->attr & nMotion::MOTION_INFO::A_SCALE_INHERIT_WDIR) {
        pmot->mAttr |= uModel::Motion::A_SCALE_INHERIT_WDIR;
    }
    
    for (u32 i = 0; i < param_num; i++) {
        const nMotion::MOTION_PARAM* pp = &param[i];
        u32 index = mJointTable[pp->jnt_no];
        uModel::Joint* pwk = index != 255u ? &mJoint[index] : nullptr;
        uModel::MJOINT_WORK* pmwk = pwk != nullptr ? &pmot->mJoint[index] : nullptr;
    
        switch (pp->usage) {
            case 0:
                if (pmwk != nullptr) {
                    nMotion::setupParam(&pmwk->mQuatParam, pp);
                }
                break;
            case 1:
                if (pmwk != nullptr) {
                    nMotion::setupParam(&pmwk->mTransParam, pp);
                }
                break;
            case 2:
                if (pmwk != nullptr) {
                    nMotion::setupParam(&pmwk->mScaleParam, pp);
                    pmot->mAttr |= uModel::Motion::A_ENABLE_SCALE;
                }
                break;
            case 3:
                nMotion::setupParam(&pmot->mQuatParam, pp);
                break;
            case 4:
                nMotion::setupParam(&pmot->mTransParam, pp);
                break;
        }
    
        if (pwk != nullptr) {
            if (pp->jnt_type != 2 && pwk->mType != pp->jnt_type) {
                pwk->mType = pp->jnt_type;
                pwk->mTrans = pwk->mOffset;
            }
    
            f32 weight = 1.0f;
            if (pwk->mType != 0) {
                mMotionCalcFlag |= 0x2000000u;
            }
    
            switch (pwk->mType) {
                case 3:
                case 4: {
                    s32 index1 = mJointTable[(pp->jnt_no + 1) & 0xFF];
                    s32 index2 = mJointTable[(pp->jnt_no + 2) & 0xFF];
                    s32 index3 = mJointTable[(pp->jnt_no + 3) & 0xFF];
    
                    mJoint[index1].mType = 2;
                    mJoint[index2].mType = 19;
                    mJoint[index3].mType = 2;
    
                    pmot->mJoint[index].mQuatParam.weight = weight;
                    pmot->mJoint[index].mTransParam.weight = weight;
                    pmot->mJoint[index1].mQuatParam.weight = weight;
                    pmot->mJoint[index1].mTransParam.weight = weight;
                    pmot->mJoint[index2].mQuatParam.weight = weight;
                    pmot->mJoint[index2].mTransParam.weight = weight;
                    pmot->mJoint[index3].mQuatParam.weight = weight;
                    pmot->mJoint[index3].mTransParam.weight = weight;
    
                    pmot->mJoint[index].mState |= MJS_USE_BIK;
                    pmot->mJoint[index1].mState |= MJS_USE_BIK;
                    pmot->mJoint[index2].mState |= MJS_USE_BIK;
                    pmot->mJoint[index3].mState |= MJS_USE_BIK;
                    break;
                }
                case 7:
                case 8:
                case 9:
                case 10:
                case 29:
                case 30:
                case 31:
                case 32:
                case 33:
                case 34:
                case 41: {
                    s32 index1 = mJointTable[(pp->jnt_no + 1) & 0xFF];
                    s32 index2 = mJointTable[(pp->jnt_no + 2) & 0xFF];
    
                    mJoint[index1].mType = 2;
                    mJoint[index2].mType = 19;
    
                    pmot->mJoint[index].mQuatParam.weight = weight;
                    pmot->mJoint[index].mTransParam.weight = weight;
                    pmot->mJoint[index1].mQuatParam.weight = weight;
                    pmot->mJoint[index1].mTransParam.weight = weight;
                    pmot->mJoint[index2].mQuatParam.weight = weight;
                    pmot->mJoint[index2].mTransParam.weight = weight;
    
                    pmot->mJoint[index].mState |= MJS_USE_BIK;
                    pmot->mJoint[index1].mState |= MJS_USE_BIK;
                    pmot->mJoint[index2].mState |= MJS_USE_BIK;
                    break;
                }
                case 15:
                case 16:
                case 48:
                case 49: {
                    s32 index1 = mJointTable[(pp->jnt_no + 1) & 0xFF];
                    s32 index2 = mJointTable[(pp->jnt_no + 2) & 0xFF];
                    s32 index3 = mJointTable[(pp->jnt_no + 3) & 0xFF];
    
                    mJoint[index1].mType = 2;
                    mJoint[index2].mType = 2;
                    mJoint[index3].mType = 20;
    
                    pmot->mJoint[index].mQuatParam.weight = weight;
                    pmot->mJoint[index].mTransParam.weight = weight;
                    pmot->mJoint[index1].mQuatParam.weight = weight;
                    pmot->mJoint[index1].mTransParam.weight = weight;
                    pmot->mJoint[index2].mQuatParam.weight = weight;
                    pmot->mJoint[index2].mTransParam.weight = weight;
                    pmot->mJoint[index3].mQuatParam.weight = weight;
                    pmot->mJoint[index3].mTransParam.weight = weight;
    
                    pmot->mJoint[index].mState |= MJS_USE_BIK;
                    pmot->mJoint[index1].mState |= MJS_USE_BIK;
                    pmot->mJoint[index2].mState |= MJS_USE_BIK;
                    pmot->mJoint[index3].mState |= MJS_USE_BIK;
                    break;
                }
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                case 28:
                case 35:
                case 36:
                case 37:
                case 38:
                case 39:
                case 40: {
                    s32 index1 = mJointTable[(pp->jnt_no + 1) & 0xFF];
    
                    pmot->mJoint[index].mQuatParam.weight = weight;
                    pmot->mJoint[index].mTransParam.weight = weight;
    
                    pmot->mJoint[index].mState |= MJS_USE_BIK;
                    pmot->mJoint[index1].mState |= MJS_USE_BIK;
                    break;
                }
                case 5:
                case 6:
                case 17:
                case 18:
                case 21:
                case 22:
                case 44:
                case 45:
                case 46:
                case 47:
                case 50:
                case 51: {
                    s32 index1 = mJointTable[(pp->jnt_no + 1) & 0xFF];
                    s32 index2 = mJointTable[(pp->jnt_no + 2) & 0xFF];
    
                    mJoint[index1].mType = 2;
                    mJoint[index2].mType = 20;
    
                    pmot->mJoint[index].mQuatParam.weight = weight;
                    pmot->mJoint[index].mTransParam.weight = weight;
                    pmot->mJoint[index1].mQuatParam.weight = weight;
                    pmot->mJoint[index1].mTransParam.weight = weight;
                    pmot->mJoint[index2].mQuatParam.weight = weight;
                    pmot->mJoint[index2].mTransParam.weight = weight;
    
                    pmot->mJoint[index].mState |= MJS_USE_BIK;
                    pmot->mJoint[index1].mState |= MJS_USE_BIK;
                    pmot->mJoint[index2].mState |= MJS_USE_BIK;
                    break;
                }
                case 11:
                case 12:
                case 13:
                case 14: {
                    s32 index1 = mJointTable[(pp->jnt_no + 1) & 0xFF];
                    s32 index2 = mJointTable[(pp->jnt_no + 2) & 0xFF];
                    s32 index3 = mJointTable[(pp->jnt_no + 3) & 0xFF];
    
                    mJoint[index1].mType = 2;
                    mJoint[index2].mType = 2;
                    mJoint[index3].mType = 19;
    
                    pmot->mJoint[index].mQuatParam.weight = weight;
                    pmot->mJoint[index].mTransParam.weight = weight;
                    pmot->mJoint[index1].mQuatParam.weight = weight;
                    pmot->mJoint[index1].mTransParam.weight = weight;
                    pmot->mJoint[index2].mQuatParam.weight = weight;
                    pmot->mJoint[index2].mTransParam.weight = weight;
                    pmot->mJoint[index3].mQuatParam.weight = weight;
                    pmot->mJoint[index3].mTransParam.weight = weight;
    
                    pmot->mJoint[index].mState |= MJS_USE_BIK;
                    pmot->mJoint[index1].mState |= MJS_USE_BIK;
                    pmot->mJoint[index2].mState |= MJS_USE_BIK;
                    pmot->mJoint[index3].mState |= MJS_USE_BIK;
                    break;
                }
            }
        }
    
        if (pmwk != nullptr) {
            if (pmwk->mQuatParam.weight != 0.0f) {
                pmwk->mState |= MJS_USE_QUAT;
                if (pmwk->mQuatParam.weight == 1.0f) {
                    pmwk->mState |= MJS_PEAK_QUAT;
                }
            }
            if (pmwk->mTransParam.weight != 0.0f) {
                pmwk->mState |= MJS_USE_TRANS;
                if (pmwk->mTransParam.weight == 1.0f) {
                    pmwk->mState |= MJS_PEAK_TRANS;
                }
            }
            if (pmwk->mScaleParam.weight != 0.0f) {
                pmwk->mState |= MJS_USE_SCALE;
                if (pmwk->mScaleParam.weight == 1.0f) {
                    pmwk->mState |= MJS_PEAK_SCALE;
                }
            }
        }
    }
    
    if (!(pmot->mAttr & uModel::Motion::A_ADD_TRANS_OFF)) {
        if (pmot->mLoopFrame >= 0.0f) {
            const MtVector3 loop = nMotion::calcMotionKey(&pmot->mTransParam, pmot->mLoopFrame);
            pmot->mBaseTrans = nMotion::calcMotionKey(&pmot->mTransParam, pmot->mFrameMax);
            pmot->mBaseTrans -= loop;
        } else {
            pmot->mBaseTrans = pinfo->base_trans;
        }
    } else {
        pmot->mBaseTrans = MtVector4::Zero;
    }
    
    if (!(pmot->mAttr & uModel::Motion::A_ADD_ROT_OFF)) {
        if (pmot->mLoopFrame >= 0.0f) {
            MtQuaternion qloop, qmax;
            qloop = nMotion::calcMotionKey(&pmot->mQuatParam, pmot->mLoopFrame);
            qmax = nMotion::calcMotionKey(&pmot->mQuatParam, pmot->mFrameMax);
            pmot->mBaseQuat = qloop.inverse() * qmax;
        } else {
            pmot->mBaseQuat = pinfo->base_quat;
        }
    } else {
        pmot->mBaseQuat = MtQuaternion::Identity;
    }
    
    if (pmot->mAttr & (uModel::Motion::A_SYMMETRY | uModel::Motion::A_NULL_SYMMETRY)) {
        pmot->mBaseTrans.x = -pmot->mBaseTrans.x;
        pmot->mBaseQuat.y = -pmot->mBaseQuat.y;
        pmot->mBaseQuat.z = -pmot->mBaseQuat.z;
    }
    
    if (pmot->mAttr & uModel::Motion::A_PREV_TRANS_ON) {
        f32 prev_frame = pmot->mFrame - pmot->mSpeed * mDeltaTime;
        if (prev_frame <= 0.0f) {
            pmot->mPrevTrans = MtVector3::Zero;
            pmot->mPrevQuat = MtQuaternion::Identity;
        } else {
            pmot->mPrevTrans = nMotion::calcMotionKey(&pmot->mTransParam, prev_frame);
            pmot->mPrevQuat = nMotion::calcMotionKey(&pmot->mQuatParam, prev_frame);
        }
        if (pmot->mAttr & (uModel::Motion::A_SYMMETRY | uModel::Motion::A_NULL_SYMMETRY)) {
            pmot->mPrevTrans.x = -pmot->mPrevTrans.x;
            pmot->mPrevQuat.y = -pmot->mPrevQuat.y;
            pmot->mPrevQuat.z = -pmot->mPrevQuat.z;
        }
    } else if (pmot->mAttr & uModel::Motion::A_FIRST_TRANS_ON) {
        pmot->mPrevTrans = MtVector3::Zero;
        pmot->mPrevQuat = MtQuaternion::Identity;
    } else if (pmot->mAttr & uModel::Motion::A_CONTINUE_TRANS) {
        MtVector3 StartTrans = nMotion::calcMotionKey(&pmot->mTransParam, pmot->mStartFrame);
        MtQuaternion StartQuat = nMotion::calcMotionKey(&pmot->mQuatParam, pmot->mStartFrame);
        if (pmot->mAttr & (uModel::Motion::A_SYMMETRY | uModel::Motion::A_NULL_SYMMETRY)) {
            StartTrans.x = -StartTrans.x;
            StartQuat.y = -StartQuat.y;
            StartQuat.z = -StartQuat.z;
        }
    
        MtVector3 CarryTrans;
        MtMatrix PrevMat;
        pmot->mPrevQuat = StartQuat * pmot->mCarryQuat.inverse();
        PrevMat.setRotateQuaternion(pmot->mPrevQuat);
        const MtVector3& carry = pmot->mCarryTrans;
        CarryTrans = MtVector3(carry.x * PrevMat.m[0].x + PrevMat.m[1].x * carry.y + carry.z * PrevMat.m[2].x,
                               carry.x * PrevMat.m[0].y + carry.y * PrevMat.m[1].y + carry.z * PrevMat.m[2].y,
                               carry.x * PrevMat.m[0].z + carry.y * PrevMat.m[1].z + carry.z * PrevMat.m[2].z);
        pmot->mPrevTrans = StartTrans - CarryTrans;
    } else {
        const f32 NowFrame = pmot->mFrame;
        pmot->mPrevTrans = nMotion::calcMotionKey(&pmot->mTransParam, NowFrame);
        pmot->mPrevQuat = nMotion::calcMotionKey(&pmot->mQuatParam, NowFrame);
        if (pmot->mAttr & (uModel::Motion::A_SYMMETRY | uModel::Motion::A_NULL_SYMMETRY)) {
            pmot->mPrevTrans.x = -pmot->mPrevTrans.x;
            pmot->mPrevQuat.y = -pmot->mPrevQuat.y;
            pmot->mPrevQuat.z = -pmot->mPrevQuat.z;
        }
    }
}

__attribute__((weak)) void uModel::calcSymmetry(uModel::Joint* pJnt, MtVector3* ptrans, MtQuaternion* pquat) {
    DDON_STUB("uModel::calcSymmetry")
    /* stub */
}

__attribute__((weak)) bool uModel::setMotionEx(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    DDON_STUB("uModel::setMotionEx")
    return {};
}

void uModel::updateMotionFrame() {
    for (u32 j = 0; j < mBlendNum; j++) {
        Motion* pmot = &mMotion[j];
        if (pmot->mMotionNo == 0xffff) {
            continue;
        }
        f32 frame = pmot->mFrame;
        f32 frame_next = pmot->mFrame + pmot->mSpeed * mDeltaTime;
        if (frame >= pmot->mFrameMax) {
            frame = pmot->mFrameMax;
        }
        if (frame < 0.0f) {
            frame = 0.0f;
        }
        if (frame_next >= pmot->mFrameMax) {
            frame_next = pmot->mFrameMax;
        }
        if (frame_next < 0.0f) {
            frame_next = 0.0f;
        }
        if (pmot->mAttr & Motion::A_INTEGER_FRAME) {
            frame = floorf(frame);
        }
        pmot->mNowFrame = frame;
        pmot->mNextFrame = frame_next;
    }
}

__attribute__((weak)) void uModel::updateMotionNullParam() {
    DDON_STUB("uModel::updateMotionNullParam")
    /* stub */
}

__attribute__((weak)) void uModel::updateMotionJointParamEx() {
    DDON_STUB("uModel::updateMotionJointParamEx")
    /* stub */
}

void uModel::updateMotionJointParam() {
    const u32 MOTION_ROOT = 1;
    const u32 MOTION_BASE = 2;
    u32 baseMot = MOTION_ROOT;
    
    const MtMatrix* lmat = mpModel->mLmat;
    const u32 blendNum = mBlendNum;
    const u32 jntnum = mJointNum;
    
    uModel::Motion* pmot = mMotion;
    for (u32 j = 0; j < blendNum; j++, pmot++) {
        if (pmot->getMotionNo() == 0xffff) {
            continue;
        }
        if (pmot->getAttr() & Motion::A_BASE_MOT) {
            baseMot |= MOTION_BASE;
        }
        const f32 frame = pmot->mNowFrame;
        const f32 blend = pmot->getBlendRate();
        const bool isAdd = (pmot->getAttr() & Motion::A_ADD_BLEND) != 0;
        const bool isInitIdentiy = isJointInitIdentity() | isAdd;
    
        uModel::Joint* pwk = mJoint;
        uModel::MJOINT_WORK* mjw = pmot->mJoint;
        for (u32 i = 0; i < jntnum; i++, pwk++, mjw++) {
            if (pwk->getAttr() & Joint::A_DISABLE_MOTION) {
                continue;
            }
            _mm_prefetch(reinterpret_cast<const char*>(pwk), _MM_HINT_T0);
            _mm_prefetch(reinterpret_cast<const char*>(pwk), _MM_HINT_T0);
            if (baseMot != MOTION_ROOT) {
                if ((mjw->mState & MJS_USE_MASK) == 0) {
                    continue;
                }
            }
            nMotion::MPARAM_WORK* pqp = &mjw->mQuatParam;
            nMotion::MPARAM_WORK* ptp = &mjw->mTransParam;
            _mm_prefetch(reinterpret_cast<const char*>(pqp), _MM_HINT_T0);
            _mm_prefetch(reinterpret_cast<const char*>(ptp), _MM_HINT_T0);
    
            const MtQuaternion quat = (pqp->pparam != nullptr) ? MtQuaternion(nMotion::calcMotionKey(pqp, frame))
                                    : (isInitIdentiy ? MtQuaternion::Identity : MtQuaternion(lmat[i]));
            const MtVector3 trans = (ptp->pparam != nullptr) ? MtVector3(nMotion::calcMotionKey(ptp, frame))
                                  : (isInitIdentiy ? MtVector3::Zero : pwk->mOffset);
    
            if (baseMot != 0) {
                pwk->mQuat = quat;
                pwk->mScale = MtVector3::One;
                pwk->mTrans = trans;
            } else {
                const f32 qrate = blend * pqp->weight;
                const f32 trate = blend * ptp->weight;
                if (isAdd) {
                    pwk->mQuat *= MtQuaternion::lerp(MtQuaternion::Identity, quat, qrate);
                    pwk->mTrans += trans * trate;
                } else {
                    pwk->mQuat = MtQuaternion::lerp(pwk->mQuat, quat, qrate);
                    pwk->mTrans = MtVector3::lerp(pwk->mTrans, trans, trate);
                }
            }
        }
        baseMot = 0;
    }
}

void uModel::setMotionList(rMotionList* pmot, u32 bank) {
    if (mpMotionList[bank] != nullptr) {
        mpMotionList[bank]->release();
        mpMotionList[bank] = nullptr;
    }
    if (pmot != nullptr) {
        pmot->addRef();
    }
    mpMotionList[bank] = pmot;
    for (u32 i = 0; i < mBlendNum; i++) {
        if (((mMotion[i].mMotionNo >> 8) & 0xf) == bank) {
            mMotion[i].mState = Motion::S_SETUP;
        }
    }
}

__attribute__((weak)) void uModel::setBlendNum(u32 n) {
    DDON_STUB("uModel::setBlendNum")
    /* stub */
}

const MtDTI& uModel::Motion::getDTI() const {
    return uModel::Motion::DTI;
}

inline void* uModel::Motion::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uModel::Motion::DTI)->memAlloc(sz, align, ::uModel::Motion::DTI.getID());
}

