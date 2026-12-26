// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rSoundCurveSet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rSoundCurveSet::getDTI() const {
    return rSoundCurveSet::DTI;
}

rSoundCurveSet::~rSoundCurveSet() {
    void* t0 = mpRawData;
    MtMemoryAllocator::getAllocator(rSoundCurveSet::DTI)->memFree(t0);
}

bool rSoundCurveSet::load(MtStream& in) {
    MtDataReader r(in, 4096);
    u32 size = r.getLength();
    void* pData = MtMemoryAllocator::getAllocator(rSoundCurveSet::DTI)->memAlloc(size, 16, rSoundCurveSet::DTI.getID());
    if (pData == nullptr) {
        return false;
    }
    if (r.read(pData, size) != size) {
        MtMemoryAllocator::getAllocator(rSoundCurveSet::DTI)->memFree(pData);
        return false;
    }
    NATIVE_FILE_HEADER* header = static_cast<NATIVE_FILE_HEADER*>(pData);
    if (header->Magic != NativeFileMagic || header->Version != NativeFileVersion) {
        MtMemoryAllocator::getAllocator(rSoundCurveSet::DTI)->memFree(pData);
        return false;
    }
    void* pRawData = mpRawData;
    MtMemoryAllocator::getAllocator(rSoundCurveSet::DTI)->memFree(pRawData);
    mpRawData = pData;
    mpLists = reinterpret_cast<List*>(header + 1);
    mpCurveRefs = reinterpret_cast<Curve**>(mpLists + header->ListNum);
    for (u32 i = 0; i < header->CurveNum; i++) {
        mpCurveRefs[i] = reinterpret_cast<Curve*>(reinterpret_cast<size_t>(mpCurveRefs[i]) + reinterpret_cast<size_t>(mpRawData));
    }
    mpCurves = reinterpret_cast<Curve*>(&mpCurveRefs[header->CurveNum]);
    mCurveNum = header->CurveNum;
    mListNum = header->ListNum;
    return true;
}

bool rSoundCurveSet::save(MtStream& out) {
    MtDataWriter w(out, 4096, 4096);
    NATIVE_FILE_HEADER header;
    header.Magic = NativeFileMagic;
    header.Version = NativeFileVersion;
    header.ListNum = mListNum;
    header.CurveNum = mCurveNum;
    w.write(&header, sizeof(header));
    w.write(mpLists, mListNum * sizeof(List));
    for (u32 i = 0; i < mCurveNum; i++) {
        w.writeLabel(mpCurveRefs[i]);
    }
    for (u32 i = 0; i < mCurveNum; i++) {
        Curve* pCurve = mpCurveRefs[i];
        w.addLabel(pCurve);
        w.write(pCurve, sizeof(Curve));
        f32* pData = reinterpret_cast<f32*>(pCurve + 1);
        for (u32 j = 0; j < pCurve->mElementNum; j++) {
            w.writeF32(*pData++);
            w.writeF32(*pData++);
        }
    }
    return true;
}

MT_CTSTR rSoundCurveSet::getExt() const {
    return "scsr";
}

f32 rSoundCurveSet::getVolume(u32 index, f32 dist) const {
    if (mpRawData != nullptr && index < mListNum) {
        List* pList = mpLists + index;
        if (pList->mVolumeCurve >= 0) {
            Curve* pCurve = mpCurveRefs[pList->mVolumeCurve];
            return getIntensity(pCurve, dist);
        }
    }
    return 1.0f;
}

f32 rSoundCurveSet::getEffectSend(u32 index, f32 dist) const {
    if (mpRawData != nullptr && index < mListNum) {
        List* pList = mpLists + index;
        if (pList->mEffectSendCurve >= 0) {
            Curve* pCurve = mpCurveRefs[pList->mEffectSendCurve];
            return getIntensity(pCurve, dist);
        }
    }
    return 1.0f;
}

f32 rSoundCurveSet::getLFE(u32 index, f32 dist) const {
    if (mpRawData != nullptr && index < mListNum) {
        List* pList = mpLists + index;
        if (pList->mLFECurve >= 0) {
            Curve* pCurve = mpCurveRefs[pList->mLFECurve];
            return getIntensity(pCurve, dist);
        }
    }
    return 1.0f;
}

inline rSoundCurveSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundCurveSet::MyDTI rSoundCurveSet::DTI("rSoundCurveSet", &::cResource::DTI, 160ul, 0u, 0u);

MtObject* rSoundCurveSet::MyDTI::newInstance() const {
    return new (16u) rSoundCurveSet;
}

inline f32 rSoundCurveSet::getIntensity(const rSoundCurveSet::Curve* pCurve, f32 dist) const {
    if (dist >= pCurve->mMaxDistance) {
        return pCurve->mMaxDistValue;
    }
    const Element* pElem = reinterpret_cast<const Element*>(pCurve + 1);
    u32 num = pCurve->mElementNum;
    f32 d0 = 0.0f;
    f32 d1 = 1.0f;
    f32 v0 = pCurve->mZeroDistValue;
    f32 v1 = pCurve->mMaxDistValue;
    f32 d = dist / pCurve->mMaxDistance;
    for (u32 i = 0; i < num; i++) {
        f32 a = pElem[i].mDistance;
        f32 v = pElem[i].mValue;
        if (a > d) {
            d1 = a;
            v1 = v;
            break;
        }
        d0 = a;
        v0 = v;
    }
    f32 t = (d - d0) / (d1 - d0);
    return v0 + (v1 - v0) * t;
}

