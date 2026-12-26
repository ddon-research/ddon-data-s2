// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rFacialAnimation.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtFCurve.h"
#include "../MT/MtMemory.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rFacialAnimation::getDTI() const {
    return rFacialAnimation::DTI;
}

rFacialAnimation::~rFacialAnimation() {
    DDON_STUB("rFacialAnimation::~rFacialAnimation")
    /* stub */
}

MtUI* rFacialAnimation::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rFacialAnimation::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "マジック", &mHeader.Magic, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "バージョン", &mHeader.Version, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "トラック数", &mHeader.TrackNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "フレーム数", &mHeader.FrameNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "目関節番号(右)", &mHeader.EyeJointNoRight, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "目関節番号(左)", &mHeader.EyeJointNoLeft, 1u, 0u);
}

__attribute__((weak)) bool rFacialAnimation::load(MtStream& in) {
    DDON_STUB("rFacialAnimation::load")
    return {};
}

bool rFacialAnimation::save(MtStream& out) {
    // Approximate from the ELF
    MtDataWriter w(out, 4096u, 4096u);
    w.MtDataWriter::write(static_cast<const void*>(&mHeader), 60u);
    u32 t4 = mHeader.TrackNum;
    if (t4 != 0) {
        u32 v0_0 = t4;
        rFacialAnimation* v0_10 = this;
        unsigned int i0_12 = 0;
        u32 v1_0;
        rFacialAnimation* v1_9;
        for (;;) {
            TrackParam* t5 = v0_10->mpTrackParam;
            u32 t6 = t5[i0_12].FCurveDescKeyNum;
            MtFCurve::DescKey* t7 = t5[i0_12].pFCurveDescKey;
            if (t7 == nullptr) {
                if (t6 != 0) {
                    v1_0 = v0_0;
                    v1_9 = v0_10;
                } else {
                    MtFCurve::DescKey* * spill904 = &t5[i0_12].pFCurveDescKey;
                    (&w)->writeU32(0u);
                    f32 t9 = t5[i0_12].FCurveDefaultValue;
                    (&w)->writeF32(t9);
                    MtFCurve::DescKey* t12 = *spill904;
                    u32 t13 = t5[i0_12].FCurveDescKeyNum;
                    rFacialAnimation* t14 = this;
                    (&w)->write(static_cast<const void*>(t12), t13 * 36u);
                    u32 t16 = t14->mHeader.TrackNum;
                    v1_0 = t16;
                    v1_9 = t14;
                }
            } else {
                MtFCurve::DescKey* * spill904 = &t5[i0_12].pFCurveDescKey;
                (&w)->writeU32(t6);
                f32 t9 = t5[i0_12].FCurveDefaultValue;
                (&w)->writeF32(t9);
                MtFCurve::DescKey* t12 = *spill904;
                u32 t13 = t5[i0_12].FCurveDescKeyNum;
                rFacialAnimation* t14 = this;
                (&w)->write(static_cast<const void*>(t12), t13 * 36u);
                u32 t16 = t14->mHeader.TrackNum;
                v1_0 = t16;
                v1_9 = t14;
            }
            if ((i0_12 + 1u) < v1_0) {
                v0_0 = v1_0;
                v0_10 = v1_9;
                i0_12 += 1u;
            } else {
                break;
            }
        }
    }
    return true;
}

MT_CTSTR rFacialAnimation::getExt() const {
    return "fca";
}

f32 rFacialAnimation::getValue(u32 TrackNo, f32 frame, s32 iKey) {
    if ((iKey + 1) < static_cast<int>(mpTrackParam[TrackNo].FCurveDescKeyNum)) {
        return MtFCurve::getValue(frame, &mpTrackParam[TrackNo].pFCurveDescKey[iKey], &mpTrackParam[TrackNo].pFCurveDescKey[iKey + 1], mpTrackParam[TrackNo].FCurveDefaultValue);
    } else {
        return mpTrackParam[TrackNo].pFCurveDescKey[mpTrackParam[TrackNo].FCurveDescKeyNum - 1u].value;
    }
}

s32 rFacialAnimation::getEyeJointNoRight() {
    return mHeader.EyeJointNoRight;
}

s32 rFacialAnimation::getEyeJointNoLeft() {
    return mHeader.EyeJointNoLeft;
}

bool rFacialAnimation::isEnableExtendEye() {
    return mHeader.FlgEnableExtendEye;
}

u32 rFacialAnimation::getFrameNum() {
    return mHeader.FrameNum;
}

const MtFCurve::DescKey* rFacialAnimation::getKey(u32 TrackNo, s32 TargetTrackKeyIndex) {
    if (static_cast<int>(mpTrackParam[TrackNo].FCurveDescKeyNum) >= TargetTrackKeyIndex) {
        return &mpTrackParam[TrackNo].pFCurveDescKey[TargetTrackKeyIndex];
    } else {
        return nullptr;
    }
}

s32 rFacialAnimation::getKeyIndex(u32 TrackNo, f32 frame, s32 StartKeyIndex) {
    // Approximate from the ELF
    u32 v0_0 = mpTrackParam[TrackNo].FCurveDescKeyNum;
    s32 v1_2;
    if (StartKeyIndex >= static_cast<int>(v0_0)) {
        v1_2 = StartKeyIndex;
    } else {
        MtFCurve::DescKey* p0_1 = &mpTrackParam[TrackNo].pFCurveDescKey[StartKeyIndex];
        for (s32 v0_2 = StartKeyIndex;;) {
            if (static_cast<float>(p0_1->frame) > frame) {
                v1_2 = v0_2;
                break;
            } else {
                if ((v0_2 + 1) < static_cast<int>(v0_0)) {
                    p0_1 += 1;
                    v0_2 = v0_2 + 1;
                } else {
                    v1_2 = v0_2 + 1;
                    break;
                }
            }
        }
    }
    return static_cast<s32>((v1_2 <= 0) ? 0u : static_cast<unsigned int>(v1_2 - 1));
}

inline rFacialAnimation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFacialAnimation::MyDTI rFacialAnimation::DTI("rFacialAnimation", &::cResource::DTI, 184ul, 0u, 0u);

MtObject* rFacialAnimation::MyDTI::newInstance() const {
    return new (16u) rFacialAnimation;
}

