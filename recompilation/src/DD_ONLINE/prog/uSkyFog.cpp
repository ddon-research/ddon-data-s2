// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSkyFog.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cZoneIndoor.h"
#include "../../generated/shared/nDDOMath.h"
#include "nWeather.h"
#include "rWeatherInfo.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCommonSkyFogData::getDTI() const {
    return cCommonSkyFogData::DTI;
}

__attribute__((weak)) void cCommonSkyFogData::operator delete(void* p_addr) {
    cCommonSkyFogData::getAllocator()->memFree(p_addr);
}

void cCommonSkyFogData::init() {
    mIsEnable = false;
    mColor = MtVector3::One;
    mIntensity = 1.0f;
    mDensity = 1.0f;
    mExponentDensity = 1.0f;
    mStart = 1000.0f;
    mEnd = 3000.0f;
    mSupplementFrame = 30.0f;
    mKind = 0;
    mId = 0;
}

void cCommonSkyFogData::initFromData(cIndoorSkyFogParam* pData, MtVector3& color, f32 exdensity, f32 frame, bool enable, u32 kind) {
    mIsEnable = enable;
    mSupplementFrame = frame;
    mColor = color;
    mIntensity = pData->getIntensity();
    mDensity = pData->getDensity();
    mExponentDensity = exdensity;
    mStart = pData->getStart();
    mEnd = pData->getEnd();
    mKind = kind;
    mId = pData->getId();
}

__attribute__((weak)) void cCommonSkyFogData::initFromData(cWeatherFogInfo* pData, f32 density, f32 frame, u32 kind) {
    mIsEnable = true;
    mSupplementFrame = frame;
    
    const MT_CHAR* t1 = reinterpret_cast<const MT_CHAR*>(pData);
    // workaround
    mColor = *reinterpret_cast<const MtVector3*>(t1 + 0x20);
    mIntensity = 1.0f;
    mDensity = density;
    mExponentDensity = *reinterpret_cast<const f32*>(t1 + 0x14);
    mStart = *reinterpret_cast<const f32*>(t1 + 0xc);
    mEnd = *reinterpret_cast<const f32*>(t1 + 0x10);
    mKind = kind;
    mId = static_cast<u32>(reinterpret_cast<size_t>(pData));
}

void cCommonSkyFogData::updateDataFromLerp(cCommonSkyFogData* pStart, cCommonSkyFogData* pEnd, f32 rate) {
    mColor.x = nDDOMath::lerp(pStart->mColor.x, pEnd->mColor.x, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mColor.y = nDDOMath::lerp(pStart->mColor.y, pEnd->mColor.y, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mColor.z = nDDOMath::lerp(pStart->mColor.z, pEnd->mColor.z, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mIntensity = nDDOMath::lerp(pStart->mIntensity, pEnd->mIntensity, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mDensity = nDDOMath::lerp(pStart->mDensity, pEnd->mDensity, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mExponentDensity = nDDOMath::lerp(pStart->mExponentDensity, pEnd->mExponentDensity, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mStart = nDDOMath::lerp(pStart->mStart, pEnd->mStart, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mEnd = nDDOMath::lerp(pStart->mEnd, pEnd->mEnd, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
}

inline cCommonSkyFogData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCommonSkyFogData::MyDTI cCommonSkyFogData::DTI("cCommonSkyFogData", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cCommonSkyFogData::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cCommonSkyFogData;
}

const MtDTI& cDayNightColorFogParam::getDTI() const {
    return cDayNightColorFogParam::DTI;
}

cDayNightColorFogParam::cDayNightColorFogParam() {
    // Approximate from the ELF
    mHeightStart = 100.0f;
    mHeightEnd = 0.0f;
    mHeightDensity = 1.0f;
    mHeightColor.x = MtVector3::One.x;
    mHeightColor.y = MtVector3::One.y;
    mHeightColor.z = MtVector3::One.z;
    mHeightColor.pad_ = 0.0f;
    mStart = 1000.0f;
    mEnd = 30000.0f;
    mDensity = 1.0f;
    mColor = MtVector3::One;
    mDiffuseBlendFactor = 1.0f;
    mIsEnable = false;
    mSupplementFrame = 30.0f;
    mId = -1;
    mKind = 0;
}

void cDayNightColorFogParam::lerp(const cDayNightColorFogParam& a, const cDayNightColorFogParam& b, f32 rate) {
    mHeightStart = nDDOMath::lerp(a.mHeightStart, b.mHeightStart, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mHeightEnd = nDDOMath::lerp(a.mHeightEnd, b.mHeightEnd, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mHeightDensity = nDDOMath::lerp(a.mHeightDensity, b.mHeightDensity, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    const f32 t0 = a.mHeightColor.y;
    const f32 t1 = b.mHeightColor.y;
    const f32 t2 = a.mHeightColor.z;
    const f32 t3 = b.mHeightColor.z;
    mHeightColor.x = (a.mHeightColor.x * (1.0f - (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f))) + (b.mHeightColor.x * (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f));
    mHeightColor.y = (t0 * (1.0f - (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f))) + (t1 * (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f));
    mHeightColor.z = (t2 * (1.0f - (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f))) + (t3 * (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f));
    mHeightColor.pad_ = 0.0f;
    mDensity = nDDOMath::lerp(a.mDensity, b.mDensity, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mStart = nDDOMath::lerp(a.mStart, b.mStart, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    mEnd = nDDOMath::lerp(a.mEnd, b.mEnd, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
    const f32 t4 = a.mColor.y;
    const f32 t5 = b.mColor.y;
    const f32 t6 = a.mColor.z;
    const f32 t7 = b.mColor.z;
    mColor.x = (a.mColor.x * (1.0f - (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f))) + (b.mColor.x * (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f));
    mColor.y = (t4 * (1.0f - (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f))) + (t5 * (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f));
    mColor.z = (t6 * (1.0f - (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f))) + (t7 * (!((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f));
    mColor.pad_ = 0.0f;
    mDiffuseBlendFactor = nDDOMath::lerp(a.mDiffuseBlendFactor, b.mDiffuseBlendFactor, !((!(0.0f > rate) ? rate : 0.0f) > 1.0f) ? (!(0.0f > rate) ? rate : 0.0f) : 1.0f);
}

void cDayNightColorFogParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mHeightStart", &mHeightStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightEnd", &mHeightEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightDensity", &mHeightDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeightColor", &mHeightColor, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDensity", &mDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseBlendFactor", &mDiffuseBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 2048u, 0u);
}

inline cDayNightColorFogParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDayNightColorFogParam::MyDTI cDayNightColorFogParam::DTI("cDayNightColorFogParam", &::cWeatherObjectRes::DTI, 112ul, 0u, 0u);

MtObject* cDayNightColorFogParam::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cDayNightColorFogParam;
}

