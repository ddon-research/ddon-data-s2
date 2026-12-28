// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyFog.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoor.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nWeather.h"
#include "rWeatherInfo.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sMain.h"
#include "sWeatherManager.h"
#include "../../XFramework/uFog.h"
#include "uFogExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cCommonSkyFogData::MyDTI::newInstance() const {
    return new (16u) cCommonSkyFogData;
}

void cCommonSkyFogData::operator delete(void* p_addr) {
    cCommonSkyFogData::getAllocator()->memFree(p_addr);
}

MtObject* cDayNightColorFogParam::MyDTI::newInstance() const {
    return new (16u) cDayNightColorFogParam;
}

cDayNightColorFogParam::cDayNightColorFogParam() {
    mHeightStart = 100.0f;
    mHeightEnd = 0.0f;
    mHeightDensity = 1.0f;
    mHeightColor = MtVector3::One;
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

__attribute__((weak)) MtObject* uSkyColorFog::MyDTI::newInstance() const {
    DDON_STUB("uSkyColorFog::MyDTI::newInstance")
    return nullptr;
}

uSkyColorFog::~uSkyColorFog() {
}

void uSkyColorFog::createProperty(MtPropertyList& s) {
    this->uColorFog::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendPassage", &mBlendPassage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartData", static_cast<MtObject*>(&mStartData), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndData", static_cast<MtObject*>(&mEndData), 0u, 0u);
}

void uSkyColorFog::move() {
    uFog::move();
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    mBlendPassage += sMain::getInstance()->getDeltaTime();
    cCommonSkyFogData lEndData;
    cCommonSkyFogData Indoor = sWeatherManager::getInstance()->getIndoorSkyColorFogData();
    cCommonSkyFogData Weather = sWeatherManager::getInstance()->getWeatherFogInfoBlend();
    if (Indoor.isEnable() && Weather.getKind() == cCommonSkyFogData::CSFK_WEATHER) {
        lEndData.initFromData(&Indoor);
    } else {
        lEndData.initFromData(&Weather);
    }
    updateEndData(&lEndData);
    mReflectData.updateDataFromLerp(&mStartData, &mEndData, mBlendPassage / mEndData.getSupplementFrame());
    setColor(mReflectData.getColor() * mReflectData.getIntensity());
    setDensity(mReflectData.getDensity());
    setExponentDensity(mReflectData.getExponentDensity());
    setStart(mReflectData.getStart());
    setEnd(mReflectData.getEnd());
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

MtObject* uDayNightColorFog::MyDTI::newInstance() const {
    return new (16u) uDayNightColorFog;
}

uDayNightColorFog::uDayNightColorFog() {
    mChgSpeed = 0.05f;
    mBlendRatemBlendPassage = 0.0f;
}

uDayNightColorFog::~uDayNightColorFog() {
}

void uDayNightColorFog::setup() {
    uColorFogExt::setup();
    setHeightStart(mBase.mHeightStart);
    setHeightEnd(mBase.mHeightEnd);
    setHeightDensity(mBase.mHeightDensity);
    setHeightColor(mBase.mHeightColor);
    setStart(mBase.mStart);
    setEnd(mBase.mEnd);
    setDensity(mBase.mDensity);
    setColor(mBase.mColor);
    mDiffuseBlendFactor = mBase.mDiffuseBlendFactor;
    mStartData = mBase;
}

__attribute__((weak)) void uDayNightColorFog::move() {
    DDON_STUB("uDayNightColorFog::move")
    /* stub */
}

void uDayNightColorFog::createProperty(MtPropertyList& s) {
    this->uColorFog::createProperty(s);
    mBase.cDayNightColorFogParam::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "NightHeightStart", &mNight.mHeightStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightHeightEnd", &mNight.mHeightEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightHeightDensity", &mNight.mHeightDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightHeightColor", &mNight.mHeightColor, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightDensity", &mNight.mDensity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightStart", &mNight.mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightEnd", &mNight.mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightDiffuseBlendFactor", &mNight.mDiffuseBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightColor", &mNight.mColor, 2048u, 0u);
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

void cCommonSkyFogData::initFromData(cWeatherFogInfo* pData, f32 density, f32 frame, u32 kind) {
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

const MtDTI& cDayNightColorFogParam::getDTI() const {
    return cDayNightColorFogParam::DTI;
}

const MtDTI& uSkyColorFog::getDTI() const {
    return uSkyColorFog::DTI;
}

const MtDTI& uDayNightColorFog::getDTI() const {
    return uDayNightColorFog::DTI;
}

const MtDTI& cCommonSkyFogData::getDTI() const {
    return cCommonSkyFogData::DTI;
}

inline cCommonSkyFogData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCommonSkyFogData::MyDTI cCommonSkyFogData::DTI("cCommonSkyFogData", &::MtObject::DTI, 64ul, 0u, 0u);

inline cDayNightColorFogParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDayNightColorFogParam::MyDTI cDayNightColorFogParam::DTI("cDayNightColorFogParam", &::cWeatherObjectRes::DTI, 112ul, 0u, 0u);

inline uSkyColorFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyColorFog::MyDTI uSkyColorFog::DTI("uSkyColorFog", &::uColorFogExt::DTI, 976ul, 0u, 0u);

inline uDayNightColorFog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDayNightColorFog::MyDTI uDayNightColorFog::DTI("uDayNightColorFog", &::uColorFogExt::DTI, 1376ul, 0u, 0u);

