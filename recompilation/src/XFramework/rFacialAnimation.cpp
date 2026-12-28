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

inline rFacialAnimation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rFacialAnimation::MyDTI rFacialAnimation::DTI("rFacialAnimation", &::cResource::DTI, 184ul, 0u, 0u);

MtObject* rFacialAnimation::MyDTI::newInstance() const {
    return new (16u) rFacialAnimation;
}

rFacialAnimation::~rFacialAnimation() {
    if (mpTrackParam != nullptr) {
        delete[] mpTrackParam;
        mpTrackParam = nullptr;
    }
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

bool rFacialAnimation::load(MtStream& in) {
    MtDataReader r(in, 4096);
    r.read(&mHeader, sizeof(mHeader));
    if (mHeader.Magic != 0x414346 || mHeader.Version != 0x77cef6cc) {
        memset(&mHeader, 0, sizeof(mHeader));
        return false;
    }
    if (mpTrackParam != nullptr) {
        delete[] mpTrackParam;
        mpTrackParam = nullptr;
    }
    mpTrackParam = new TrackParam[mHeader.TrackNum];
    for (u32 i = 0; i < mHeader.TrackNum; i++) {
        if (!mpTrackParam[i].load(r)) {
            memset(&mHeader, 0, sizeof(mHeader));
            if (mpTrackParam != nullptr) {
                delete[] mpTrackParam;
                mpTrackParam = nullptr;
            }
            return false;
        }
    }
    return true;
}

bool rFacialAnimation::save(MtStream& out) {
    MtDataWriter w(out, 4096, 4096);
    w.write(&mHeader, sizeof(Header));
    for (u32 i = 0; i < mHeader.TrackNum; i++) {
        mpTrackParam[i].save(w);
    }
    return true;
}

u32 rFacialAnimation::getFrameNum() {
    return mHeader.FrameNum;
}

s32 rFacialAnimation::getEyeJointNoRight() {
    return mHeader.EyeJointNoRight;
}

s32 rFacialAnimation::getEyeJointNoLeft() {
    return mHeader.EyeJointNoLeft;
}

f32 rFacialAnimation::getValue(u32 TrackNo, f32 frame, s32 iKey) {
    if ((iKey + 1) < static_cast<int>(mpTrackParam[TrackNo].FCurveDescKeyNum)) {
        return MtFCurve::getValue(frame, &mpTrackParam[TrackNo].pFCurveDescKey[iKey], &mpTrackParam[TrackNo].pFCurveDescKey[iKey + 1], mpTrackParam[TrackNo].FCurveDefaultValue);
    } else {
        return mpTrackParam[TrackNo].pFCurveDescKey[mpTrackParam[TrackNo].FCurveDescKeyNum - 1u].value;
    }
}

bool rFacialAnimation::isEnableExtendEye() {
    return mHeader.FlgEnableExtendEye;
}

const MtFCurve::DescKey* rFacialAnimation::getKey(u32 TrackNo, s32 TargetTrackKeyIndex) {
    if (static_cast<int>(mpTrackParam[TrackNo].FCurveDescKeyNum) >= TargetTrackKeyIndex) {
        return &mpTrackParam[TrackNo].pFCurveDescKey[TargetTrackKeyIndex];
    } else {
        return nullptr;
    }
}

s32 rFacialAnimation::getKeyIndex(u32 TrackNo, f32 frame, s32 StartKeyIndex) {
    TrackParam* pParam = &mpTrackParam[TrackNo];
    s32 iKey = StartKeyIndex;
    for (s32 i = StartKeyIndex; i < static_cast<s32>(pParam->FCurveDescKeyNum); i++) {
        const MtFCurve::DescKey* pKey = &pParam->pFCurveDescKey[i];
        if (pKey->frame > frame) {
            break;
        }
        iKey = i + 1;
    }
    return (iKey > 0) ? (iKey - 1) : 0;
}

const MtDTI& rFacialAnimation::getDTI() const {
    return rFacialAnimation::DTI;
}

MT_CTSTR rFacialAnimation::getExt() const {
    return "fca";
}

inline rFacialAnimation::TrackParam::TrackParam() : FCurveDescKeyNum(0), FCurveDefaultValue(0), pFCurveDescKey(nullptr) {
    // unproven
}

inline bool rFacialAnimation::TrackParam::load(MtDataReader& r) {
    u32 count = r.readU32();
    if (pFCurveDescKey != nullptr) {
        memFree(pFCurveDescKey);
        pFCurveDescKey = nullptr;
    }
    FCurveDescKeyNum = count;
    pFCurveDescKey = static_cast<MtFCurve::DescKey*>(memAlloc(sizeof(MtFCurve::DescKey) * count));
    FCurveDefaultValue = r.readF32();
    if (pFCurveDescKey == nullptr) {
        return false;
    }
    r.read(pFCurveDescKey, sizeof(MtFCurve::DescKey) * FCurveDescKeyNum);
    return true;
}

inline bool rFacialAnimation::TrackParam::save(MtDataWriter& w) {
    if (pFCurveDescKey == nullptr && FCurveDescKeyNum != 0) {
        return false;
    }
    w.writeU32(FCurveDescKeyNum);
    w.writeF32(FCurveDefaultValue);
    w.write(pFCurveDescKey, sizeof(MtFCurve::DescKey) * FCurveDescKeyNum);
    return true;
}

inline rFacialAnimation::TrackParam::~TrackParam() {
    // unproven
    if (pFCurveDescKey != nullptr) {
        memFree(pFCurveDescKey);
        pFCurveDescKey = nullptr;
    }
}

