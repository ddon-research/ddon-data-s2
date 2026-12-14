// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "uSkyLight.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cUnit.h"
#include "nWeather.h"
#include "rStageCustomPartsEx.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sMain.h"
#include "sWeatherManager.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* cDayNightLightParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDayNightLightParam::DTI)->memAlloc(sz, align, ::cDayNightLightParam::DTI.getID());
}

const MtDTI& cDayNightLightParam::getDTI() const {
    return cDayNightLightParam::DTI;
}

cDayNightLightParam::cDayNightLightParam() {
    mLightColor = MtVector3::One;
    mRevColor = MtVector3::Zero;
    mLightDir = MtVector3::AxisY;
    mLightShadowAtten.x = 1.0f;
    mLightShadowAtten.y = 0.0f;
}

void cDayNightLightParam::lerp(const cDayNightLightParam& a, const cDayNightLightParam& b, f32 rate) {
    const f32 t0 = a.mLightColor.y;
    const f32 t1 = b.mLightColor.y;
    const f32 t2 = a.mLightColor.z;
    const f32 t3 = b.mLightColor.z;
    mLightColor.x = (a.mLightColor.x * (1.0f - rate)) + (b.mLightColor.x * rate);
    mLightColor.y = (t0 * (1.0f - rate)) + (t1 * rate);
    mLightColor.z = (t2 * (1.0f - rate)) + (t3 * rate);
    mLightColor.pad_ = 0.0f;
    const f32 t4 = a.mRevColor.y;
    const f32 t5 = b.mRevColor.y;
    const f32 t6 = a.mRevColor.z;
    const f32 t7 = b.mRevColor.z;
    mRevColor.x = (a.mRevColor.x * (1.0f - rate)) + (b.mRevColor.x * rate);
    mRevColor.y = (t4 * (1.0f - rate)) + (t5 * rate);
    mRevColor.z = (t6 * (1.0f - rate)) + (t7 * rate);
    mRevColor.pad_ = 0.0f;
    const f32 t8 = a.mLightDir.y;
    const f32 t9 = b.mLightDir.y;
    const f32 t10 = a.mLightDir.z;
    const f32 t11 = b.mLightDir.z;
    mLightDir.x = (a.mLightDir.x * (1.0f - rate)) + (b.mLightDir.x * rate);
    mLightDir.y = (t8 * (1.0f - rate)) + (t9 * rate);
    mLightDir.z = (t10 * (1.0f - rate)) + (t11 * rate);
    mLightDir.pad_ = 0.0f;
    if (0.5f > rate) {
        mLightShadowAtten = a.mLightShadowAtten;
    } else {
        mLightShadowAtten = b.mLightShadowAtten;
    }
}

void cDayNightLightParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mLightColor", &mLightColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRevColor", &mRevColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightDir", &mLightDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightShadowGroup0", &mLightShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightShadowGroup1", &mLightShadowAtten.y, 0u, 0u);
}

inline cDayNightLightParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDayNightLightParam::MyDTI cDayNightLightParam::DTI("cDayNightLightParam", &::cWeatherObjectRes::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* cDayNightLightParam::MyDTI::newInstance() const {
    return new (16u) ::cDayNightLightParam;
}

const MtDTI& cLightParamBlink::getDTI() const {
    return cLightParamBlink::DTI;
}

void cLightParamBlink::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkIntensityMax", &mBlinkIntensityMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkIntensityMin", &mBlinkIntensityMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeed", &mBlinkSpeed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkAmpRandom", &mBlinkAmpRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeedRandom", &mBlinkSpeedRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkTimer", &mBlinkTimer, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkAmpScale", &mBlinkAmpScale, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlinkSpeedScale", &mBlinkSpeedScale, 1u, 0u);
}

inline cLightParamBlink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamBlink::MyDTI cLightParamBlink::DTI("cLightParamBlink", &::cLightUnitParam::DTI, 40ul, 0u, 0u);

MtObject* cLightParamBlink::MyDTI::newInstance() const {
    return new (16u) cLightParamBlink;
}

const MtDTI& cLightParamCtrl::getDTI() const {
    return cLightParamCtrl::DTI;
}

__attribute__((weak)) void cLightParamCtrl::createProperty(MtPropertyList& s) {
    DDON_STUB("cLightParamCtrl::createProperty")
    /* stub */
}

inline cLightParamCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamCtrl::MyDTI cLightParamCtrl::DTI("cLightParamCtrl", &::cLightUnitParam::DTI, 208ul, 0u, 0u);

__attribute__((weak)) MtObject* cLightParamCtrl::MyDTI::newInstance() const {
    DDON_STUB("cLightParamCtrl::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cLightParamNightColor::getDTI() const {
    return cLightParamNightColor::DTI;
}

void cLightParamNightColor::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNightColor", &mNightColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNightRevColor", &mNightRevColor, 0u, 0u);
}

inline cLightParamNightColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamNightColor::MyDTI cLightParamNightColor::DTI("cLightParamNightColor", &::cLightUnitParam::DTI, 48ul, 0u, 0u);

MtObject* cLightParamNightColor::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cLightParamNightColor;
}

const MtDTI& cLightParamTimeCtrl::getDTI() const {
    return cLightParamTimeCtrl::DTI;
}

void cLightParamTimeCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "On Hour", reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::getOnHour), reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::setOnHour), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "On Minute", reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::getOnMinute), reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::setOnMinute), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "On Change msec", reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::getOnChgSec), reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::setOnChgSec), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Off Hour", reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::getOffHour), reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::setOffHour), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Off Minute", reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::getOffMinute), reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::setOffMinute), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Off Change msec", reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::getOffChgSec), reinterpret_cast<MT_MFUNC>(&::cLightParamTimeCtrl::setOffChgSec), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cLightParamTimeCtrl::setOnHour(u32 hour) {
    DDON_STUB("cLightParamTimeCtrl::setOnHour")
    /* stub */
}

__attribute__((weak)) void cLightParamTimeCtrl::setOnMinute(u32 minute) {
    DDON_STUB("cLightParamTimeCtrl::setOnMinute")
    /* stub */
}

u32 cLightParamTimeCtrl::getOnHour() {
    // Approximate from the ELF
    return static_cast<u32>((static_cast<unsigned long>(static_cast<unsigned int>(((static_cast<unsigned long>(mOnTime) * 0x10624DD3) >> 38) + (((((static_cast<unsigned long>(mOnTime) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0x1517FFFFEAE80ul))) * 0x91A2B3C5ul) >> 43);
}

u32 cLightParamTimeCtrl::getOnMinute() const {
    // Approximate from the ELF
    return static_cast<u32>((static_cast<unsigned long>(static_cast<unsigned int>((((static_cast<unsigned long>(mOnTime) * 0x10624DD3) >> 38) + (((((static_cast<unsigned long>(mOnTime) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0xFFFEAE80ul)) + (((static_cast<unsigned long>(static_cast<unsigned int>(((static_cast<unsigned long>(mOnTime) * 0x10624DD3) >> 38) + (((((static_cast<unsigned long>(mOnTime) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0x1517FFFFEAE80ul))) * 0x91A2B3C5ul) >> 43) * 0xE0FFFFFF1F0ul))) * 0x88888889ul) >> 37);
}

static auto ddon_emit_0x01b22580 __attribute__((used)) = &cLightParamTimeCtrl::setOnChgSec;

u32 cLightParamTimeCtrl::getOnChgSec() const {
    // Approximate from the ELF
    return static_cast<u32>((static_cast<unsigned long>(mOnChgMSec) * 0x10624DD3) >> 38);
}

__attribute__((weak)) void cLightParamTimeCtrl::setOffHour(u32 hour) {
    DDON_STUB("cLightParamTimeCtrl::setOffHour")
    /* stub */
}

__attribute__((weak)) void cLightParamTimeCtrl::setOffMinute(u32 minute) {
    DDON_STUB("cLightParamTimeCtrl::setOffMinute")
    /* stub */
}

u32 cLightParamTimeCtrl::getOffHour() const {
    // Approximate from the ELF
    return static_cast<u32>((static_cast<unsigned long>(static_cast<unsigned int>(((static_cast<unsigned long>(mOffTime) * 0x10624DD3) >> 38) + (((((static_cast<unsigned long>(mOffTime) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0x1517FFFFEAE80ul))) * 0x91A2B3C5ul) >> 43);
}

u32 cLightParamTimeCtrl::getOffMinute() const {
    // Approximate from the ELF
    return static_cast<u32>((static_cast<unsigned long>(static_cast<unsigned int>((((static_cast<unsigned long>(mOffTime) * 0x10624DD3) >> 38) + (((((static_cast<unsigned long>(mOffTime) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0xFFFEAE80ul)) + (((static_cast<unsigned long>(static_cast<unsigned int>(((static_cast<unsigned long>(mOffTime) * 0x10624DD3) >> 38) + (((((static_cast<unsigned long>(mOffTime) * 0x10624DD3) >> 38) * 0xC22E4507ul) >> 48) * 0x1517FFFFEAE80ul))) * 0x91A2B3C5ul) >> 43) * 0xE0FFFFFF1F0ul))) * 0x88888889ul) >> 37);
}

static auto ddon_emit_0x01b225f0 __attribute__((used)) = &cLightParamTimeCtrl::setOffChgSec;

u32 cLightParamTimeCtrl::getOffChgSec() const {
    // Approximate from the ELF
    return static_cast<u32>((static_cast<unsigned long>(mOffChgMSec) * 0x10624DD3) >> 38);
}

__attribute__((weak)) f32 cLightParamTimeCtrl::calcLightRate() const {
    DDON_STUB("cLightParamTimeCtrl::calcLightRate")
    return {};
}

inline cLightParamTimeCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamTimeCtrl::MyDTI cLightParamTimeCtrl::DTI("cLightParamTimeCtrl", &::cLightUnitParam::DTI, 24ul, 0u, 0u);

MtObject* cLightParamTimeCtrl::MyDTI::newInstance() const {
    return new (16u) cLightParamTimeCtrl;
}

const MtDTI& cLightUnitParam::getDTI() const {
    return cLightUnitParam::DTI;
}

inline cLightUnitParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightUnitParam::MyDTI cLightUnitParam::DTI("cLightUnitParam", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cLightUnitParam::MyDTI::newInstance() const {
    return new (16u) cLightUnitParam;
}

const MtDTI& cStateTransitionFromGameInfo::getDTI() const {
    return cStateTransitionFromGameInfo::DTI;
}

__attribute__((weak)) void cStateTransitionFromGameInfo::createProperty(MtPropertyList& s) {
}

void cStateTransitionFromGameInfo::init() {
    mPassageFrame = 0.0f;
    mStartAfterInit = false;
}

void cStateTransitionFromGameInfo::update() {
    if (mPassageFrame > 0.0f) {
        mPassageFrame = mPassageFrame + sMain::getInstance()->mDeltaTime;
        if (!mStartAfterInit) {
            mStartAfterInit = true;
            startAfterInit();
        }
    }
}

void cStateTransitionFromGameInfo::start() {
    reset();
    mPassageFrame = sMain::getInstance()->mDeltaTime + mPassageFrame;
    mStartAfterInit = false;
}

void cStateTransitionFromGameInfo::reset() {
    mPassageFrame = 0.0f;
    mStartAfterInit = false;
}

void cStateTransitionFromGameInfo::forceEnd() {
    mPassageFrame = 10000.0f;
}

inline cStateTransitionFromGameInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateTransitionFromGameInfo::MyDTI cStateTransitionFromGameInfo::DTI("cStateTransitionFromGameInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cStateTransitionFromGameInfo::MyDTI::newInstance() const {
    return new (16u) cStateTransitionFromGameInfo;
}

const MtDTI& uDayNightInfiniteLight::getDTI() const {
    return uDayNightInfiniteLight::DTI;
}

void* uDayNightInfiniteLight::operator new(size_t sz, u32 align) {
    return uDayNightInfiniteLight::getAllocator()->memAlloc(sz, align, uDayNightInfiniteLight::DTI.getID());
}

uDayNightInfiniteLight::uDayNightInfiniteLight() {
    DDON_STUB("uDayNightInfiniteLight::uDayNightInfiniteLight")
    /* stub */
}

__attribute__((weak)) void uDayNightInfiniteLight::move() {
    DDON_STUB("uDayNightInfiniteLight::move")
    /* stub */
}

void uDayNightInfiniteLight::createProperty(MtPropertyList& s) {
    this->uInfiniteLightExt::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
}

inline uDayNightInfiniteLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDayNightInfiniteLight::MyDTI uDayNightInfiniteLight::DTI("uDayNightInfiniteLight", &::uInfiniteLightExt::DTI, 1280ul, 0u, 0u);

__attribute__((weak)) MtObject* uDayNightInfiniteLight::MyDTI::newInstance() const {
    DDON_STUB("uDayNightInfiniteLight::MyDTI::newInstance")
    return nullptr;
}

