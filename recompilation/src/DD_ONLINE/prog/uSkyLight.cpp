// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <system_error>
#include <ymath.h>
#include "uSkyLight.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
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
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nWeather.h"
#include "rStageCustomPartsEx.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sLightExt.h"
#include "../../XFramework/sMain.h"
#include "sWeatherManager.h"
#include "../../XFramework/uCamera.h"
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

MtObject* cDayNightLightParam::MyDTI::newInstance() const {
    return new (16u) cDayNightLightParam;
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

MtObject* cLightParamBlink::MyDTI::newInstance() const {
    return new (16u) cLightParamBlink;
}

const MtDTI& cLightParamCtrl::getDTI() const {
    return cLightParamCtrl::DTI;
}

void cLightParamCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mEnableTimeCtrl", &mEnableTimeCtrl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableBlink", &mEnableBlink, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableNightColor", &mEnableNightColor, 0u, 0u);
    mBaseParam.createProperty(s);
    mTimeCtrl.createProperty(s);
    mBlinkCtrl.createProperty(s);
    mNightColorCtrl.createProperty(s);
}

MtObject* cLightParamCtrl::MyDTI::newInstance() const {
    return new (16u) cLightParamCtrl;
}

const MtDTI& cLightParamNightColor::getDTI() const {
    return cLightParamNightColor::DTI;
}

void cLightParamNightColor::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNightColor", &mNightColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNightRevColor", &mNightRevColor, 0u, 0u);
}

MtObject* cLightParamNightColor::MyDTI::newInstance() const {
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

static auto ddon_emit_0x01b22520 __attribute__((used)) = &cLightParamTimeCtrl::setOnHour;

static auto ddon_emit_0x01b22690 __attribute__((used)) = &cLightParamTimeCtrl::setOnMinute;

static auto ddon_emit_0x01b22600 __attribute__((used)) = &cLightParamTimeCtrl::getOnHour;

static auto ddon_emit_0x01b22640 __attribute__((used)) = &cLightParamTimeCtrl::getOnMinute;

static auto ddon_emit_0x01b22580 __attribute__((used)) = &cLightParamTimeCtrl::setOnChgSec;

static auto ddon_emit_0x01b226e0 __attribute__((used)) = &cLightParamTimeCtrl::getOnChgSec;

static auto ddon_emit_0x01b22590 __attribute__((used)) = &cLightParamTimeCtrl::setOffHour;

static auto ddon_emit_0x01b22780 __attribute__((used)) = &cLightParamTimeCtrl::setOffMinute;

static auto ddon_emit_0x01b226f0 __attribute__((used)) = &cLightParamTimeCtrl::getOffHour;

static auto ddon_emit_0x01b22730 __attribute__((used)) = &cLightParamTimeCtrl::getOffMinute;

static auto ddon_emit_0x01b225f0 __attribute__((used)) = &cLightParamTimeCtrl::setOffChgSec;

static auto ddon_emit_0x01b227d0 __attribute__((used)) = &cLightParamTimeCtrl::getOffChgSec;

f32 cLightParamTimeCtrl::calcLightRate() const {
    u32 time = sWeatherManager::getInstance()->getWeatherTime();
    f32 rate = 0.0f;
    u32 on_time = mOnTime;
    u32 on_frame = mOnChgMSec;
    u32 off_time = mOffTime;
    u32 off_frame = mOffChgMSec;
    if (on_time < off_time) {
        if (time >= on_time) {
            if (time < on_time + on_frame) {
                rate = static_cast<f32>(time - on_time) / static_cast<f32>(on_frame);
            } else if (time < off_time) {
                rate = 1.0f;
            } else if (time < off_time + off_frame) {
                rate = 1.0f - static_cast<f32>(time - off_time) / static_cast<f32>(off_frame);
            }
        }
    } else {
        if (time < on_time && time < off_time + off_frame) {
            time += 86400000;
        }
        off_time += 86400000;
        if (time >= on_time) {
            if (time < on_time + on_frame) {
                rate = static_cast<f32>(time - on_time) / static_cast<f32>(on_frame);
            } else if (time < off_time) {
                rate = 1.0f;
            } else if (time < off_time + off_frame) {
                rate = 1.0f - static_cast<f32>(time - off_time) / static_cast<f32>(off_frame);
            }
        }
    }
    return rate;
}

MtObject* cLightParamTimeCtrl::MyDTI::newInstance() const {
    return new (16u) cLightParamTimeCtrl;
}

const MtDTI& cLightUnitParam::getDTI() const {
    return cLightUnitParam::DTI;
}

MtObject* cLightUnitParam::MyDTI::newInstance() const {
    return new (16u) cLightUnitParam;
}

const MtDTI& cSTFInfLEnemyActionSpritDragon::getDTI() const {
    return cSTFInfLEnemyActionSpritDragon::DTI;
}

cSTFInfLEnemyActionSpritDragon::~cSTFInfLEnemyActionSpritDragon() {
    if (sLightExt::getInstance() == nullptr) {
        return;
    }
    sLightExt::getInstance()->relStateTransSpritDragon(static_cast<cStateTransitionFromGameInfo*>(this));
}

void cSTFInfLEnemyActionSpritDragon::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mWaitFrame_SP", &mWaitFrame_SP, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInterpolationFrame_SP", &mInterpolationFrame_SP, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDayColor_SP", &mDayColor_SP, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNightColor_SP", &mNightColor_SP, 0u, 0u);
}

void cSTFInfLEnemyActionSpritDragon::init() {
    mPassageFrame = 0.0f;
    mStartAfterInit = false;
    mWaitFrame_SP = 0.0f;
    mInterpolationFrame_SP = 1.0f;
    mDayColor_SP = MtVector3::Zero;
    mNightColor_SP = MtVector3::Zero;
    mDefaultColor_SP = MtVector3::Zero;
    mReflectColor_SP = MtVector3::Zero;
}

void cSTFInfLEnemyActionSpritDragon::start() {
    reset();
    mPassageFrame = sMain::getInstance()->mDeltaTime + mPassageFrame;
    mStartAfterInit = false;
}

__attribute__((weak)) void cSTFInfLEnemyActionSpritDragon::update() {
    DDON_STUB("cSTFInfLEnemyActionSpritDragon::update")
    /* stub */
}

void cSTFInfLEnemyActionSpritDragon::reflect() {
    if (mPassageFrame > mWaitFrame_SP) {
        if (mInterpolationFrame_SP > 0.0f) {
            if (((mPassageFrame - mWaitFrame_SP) / mInterpolationFrame_SP) > 1.0f) {
                uLight* t0 = getOwner();
                t0->mColor.x = mReflectColor_SP.x;
                t0->mColor.y = mReflectColor_SP.y;
                t0->mColor.z = mReflectColor_SP.z;
                t0->mColor.pad_ = 0.0f;
            } else {
                if (((mPassageFrame - mWaitFrame_SP) / mInterpolationFrame_SP) > 0.0f) {
                    uLight* t0 = getOwner();
                    t0->mColor.x = mReflectColor_SP.x;
                    t0->mColor.y = mReflectColor_SP.y;
                    t0->mColor.z = mReflectColor_SP.z;
                    t0->mColor.pad_ = 0.0f;
                }
            }
        }
    }
}

void cSTFInfLEnemyActionSpritDragon::startAfterInit() {
    uLight* t0 = getOwner();
    f32 t1 = t0->mColor.y;
    f32 t2 = t0->mColor.z;
    mDefaultColor_SP.x = t0->mColor.x;
    mDefaultColor_SP.y = t1;
    mDefaultColor_SP.z = t2;
    mDefaultColor_SP.pad_ = 0.0f;
}

void cSTFInfLEnemyActionSpritDragon::forceEnd() {
    mPassageFrame = 1.0f + (mWaitFrame_SP + mInterpolationFrame_SP);
}

__attribute__((weak)) MtObject* cSTFInfLEnemyActionSpritDragon::MyDTI::newInstance() const {
    DDON_STUB("cSTFInfLEnemyActionSpritDragon::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cSTFLight::getDTI() const {
    return cSTFLight::DTI;
}

void cSTFLight::setOwner(uLight* set) {
    mpOwner = set;
}

uLight* cSTFLight::getOwner() {
    return mpOwner;
}

MtObject* cSTFLight::MyDTI::newInstance() const {
    return new (16u) cSTFLight;
}

const MtDTI& cSTFSpotLEnemyActionSpritDragon::getDTI() const {
    return cSTFSpotLEnemyActionSpritDragon::DTI;
}

void cSTFSpotLEnemyActionSpritDragon::createProperty(MtPropertyList& s) {
    this->cSTFInfLEnemyActionSpritDragon::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mResource.mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mResource.mEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCone", &mResource.mCone, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpread", &mResource.mSpread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFalloff", &mResource.mFalloff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowGroup0", &mResource.mShadowGroup0, 0u, 0u);
}

void cSTFSpotLEnemyActionSpritDragon::init() {
    mPassageFrame = 0.0f;
    mStartAfterInit = false;
    mWaitFrame_SP = 0.0f;
    mInterpolationFrame_SP = 1.0f;
    mDayColor_SP.x = MtVector3::Zero.x;
    mDayColor_SP.y = MtVector3::Zero.y;
    mDayColor_SP.z = MtVector3::Zero.z;
    mDayColor_SP.pad_ = 0.0f;
    mNightColor_SP.x = MtVector3::Zero.x;
    mNightColor_SP.y = MtVector3::Zero.y;
    mNightColor_SP.z = MtVector3::Zero.z;
    mNightColor_SP.pad_ = 0.0f;
    mDefaultColor_SP.x = MtVector3::Zero.x;
    mDefaultColor_SP.y = MtVector3::Zero.y;
    mDefaultColor_SP.z = MtVector3::Zero.z;
    mDefaultColor_SP.pad_ = 0.0f;
    mReflectColor_SP.x = MtVector3::Zero.x;
    mReflectColor_SP.y = MtVector3::Zero.y;
    mReflectColor_SP.z = MtVector3::Zero.z;
    mReflectColor_SP.pad_ = 0.0f;
}

void cSTFSpotLEnemyActionSpritDragon::start() {
    reset();
    mPassageFrame = sMain::getInstance()->mDeltaTime + mPassageFrame;
    mStartAfterInit = false;
    mDefault.mStart = static_cast<uSpotLightExt*>(mpOwner)->mStart;
    mDefault.mEnd = static_cast<uSpotLightExt*>(mpOwner)->mEnd;
    mDefault.mCone = static_cast<uSpotLightExt*>(mpOwner)->mCone;
    mDefault.mSpread = static_cast<uSpotLightExt*>(mpOwner)->mSpread;
    mDefault.mFalloff = static_cast<uSpotLightExt*>(mpOwner)->getFalloff();
    mDefault.mShadowGroup0 = static_cast<uSpotLightExt*>(mpOwner)->mShadowAtten.x;
}

void cSTFSpotLEnemyActionSpritDragon::update() {
    this->cSTFInfLEnemyActionSpritDragon::update();
    f32 t0 = mPassageFrame;
    f32 t1 = mWaitFrame_SP;
    if (t0 > t1) {
        f32 t2 = mInterpolationFrame_SP;
        if (t2 > 0.0f) {
            f32 t3 = nDDOMath::lerp(mDefault.mStart, mResource.mStart, !(((t0 - t1) / t2) > 1.0f) ? ((t0 - t1) / t2) : 1.0f);
            f32 t4 = nDDOMath::lerp(mDefault.mEnd, mResource.mEnd, !(((t0 - t1) / t2) > 1.0f) ? ((t0 - t1) / t2) : 1.0f);
            f32 t5 = nDDOMath::lerp(mDefault.mCone, mResource.mCone, !(((t0 - t1) / t2) > 1.0f) ? ((t0 - t1) / t2) : 1.0f);
            f32 t6 = nDDOMath::lerp(mDefault.mSpread, mResource.mSpread, !(((t0 - t1) / t2) > 1.0f) ? ((t0 - t1) / t2) : 1.0f);
            f32 t7 = nDDOMath::lerp(mDefault.mFalloff, mResource.mFalloff, !(((t0 - t1) / t2) > 1.0f) ? ((t0 - t1) / t2) : 1.0f);
            f32 t8 = nDDOMath::lerp(mDefault.mShadowGroup0, mResource.mShadowGroup0, !(((t0 - t1) / t2) > 1.0f) ? ((t0 - t1) / t2) : 1.0f);
            mReflect.mStart = t3;
            mReflect.mEnd = t4;
            mReflect.mCone = t5;
            mReflect.mSpread = t6;
            mReflect.mFalloff = t7;
            mReflect.mShadowGroup0 = t8;
        } else {
            f32 t3 = nDDOMath::lerp(mDefault.mStart, mResource.mStart, 0.0f);
            f32 t4 = nDDOMath::lerp(mDefault.mEnd, mResource.mEnd, 0.0f);
            f32 t5 = nDDOMath::lerp(mDefault.mCone, mResource.mCone, 0.0f);
            f32 t6 = nDDOMath::lerp(mDefault.mSpread, mResource.mSpread, 0.0f);
            f32 t7 = nDDOMath::lerp(mDefault.mFalloff, mResource.mFalloff, 0.0f);
            f32 t8 = nDDOMath::lerp(mDefault.mShadowGroup0, mResource.mShadowGroup0, 0.0f);
            mReflect.mStart = t3;
            mReflect.mEnd = t4;
            mReflect.mCone = t5;
            mReflect.mSpread = t6;
            mReflect.mFalloff = t7;
            mReflect.mShadowGroup0 = t8;
        }
    } else {
        f32 t3 = nDDOMath::lerp(mDefault.mStart, mResource.mStart, 0.0f);
        f32 t4 = nDDOMath::lerp(mDefault.mEnd, mResource.mEnd, 0.0f);
        f32 t5 = nDDOMath::lerp(mDefault.mCone, mResource.mCone, 0.0f);
        f32 t6 = nDDOMath::lerp(mDefault.mSpread, mResource.mSpread, 0.0f);
        f32 t7 = nDDOMath::lerp(mDefault.mFalloff, mResource.mFalloff, 0.0f);
        f32 t8 = nDDOMath::lerp(mDefault.mShadowGroup0, mResource.mShadowGroup0, 0.0f);
        mReflect.mStart = t3;
        mReflect.mEnd = t4;
        mReflect.mCone = t5;
        mReflect.mSpread = t6;
        mReflect.mFalloff = t7;
        mReflect.mShadowGroup0 = t8;
    }
}

__attribute__((weak)) void cSTFSpotLEnemyActionSpritDragon::reflect() {
    DDON_STUB("cSTFSpotLEnemyActionSpritDragon::reflect")
    /* stub */
}

MtObject* cSTFSpotLEnemyActionSpritDragon::MyDTI::newInstance() const {
    return new (16u) cSTFSpotLEnemyActionSpritDragon;
}

const MtDTI& cStateTransitionFromGameInfo::getDTI() const {
    return cStateTransitionFromGameInfo::DTI;
}

void cStateTransitionFromGameInfo::createProperty(MtPropertyList& s) {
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

MtObject* cStateTransitionFromGameInfo::MyDTI::newInstance() const {
    return new (16u) cStateTransitionFromGameInfo;
}

const MtDTI& uDNInfLightStateTransSpritDragon::getDTI() const {
    return uDNInfLightStateTransSpritDragon::DTI;
}

void uDNInfLightStateTransSpritDragon::createProperty(MtPropertyList& s) {
    this->uInfiniteLightExt::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStateTransSpritDragon", static_cast<MtObject*>(&mStateTransSpritDragon), 0u, 0u);
}

void uDNInfLightStateTransSpritDragon::move() {
    this->uDayNightInfiniteLight::move();
    mStateTransSpritDragon.cSTFInfLEnemyActionSpritDragon::update();
    if (mStateTransSpritDragon.mPassageFrame > mStateTransSpritDragon.mWaitFrame_SP) {
        if (mStateTransSpritDragon.mInterpolationFrame_SP > 0.0f) {
            if (((mStateTransSpritDragon.mPassageFrame - mStateTransSpritDragon.mWaitFrame_SP) / mStateTransSpritDragon.mInterpolationFrame_SP) > 1.0f) {
                uLight* t0 = (&mStateTransSpritDragon)->getOwner();
                t0->mColor.x = mStateTransSpritDragon.mReflectColor_SP.x;
                t0->mColor.y = mStateTransSpritDragon.mReflectColor_SP.y;
                t0->mColor.z = mStateTransSpritDragon.mReflectColor_SP.z;
                t0->mColor.pad_ = 0.0f;
            } else {
                if (((mStateTransSpritDragon.mPassageFrame - mStateTransSpritDragon.mWaitFrame_SP) / mStateTransSpritDragon.mInterpolationFrame_SP) > 0.0f) {
                    uLight* t0 = (&mStateTransSpritDragon)->getOwner();
                    t0->mColor.x = mStateTransSpritDragon.mReflectColor_SP.x;
                    t0->mColor.y = mStateTransSpritDragon.mReflectColor_SP.y;
                    t0->mColor.z = mStateTransSpritDragon.mReflectColor_SP.z;
                    t0->mColor.pad_ = 0.0f;
                }
            }
        }
    }
}

MtObject* uDNInfLightStateTransSpritDragon::MyDTI::newInstance() const {
    return new (16u) uDNInfLightStateTransSpritDragon;
}

const MtDTI& uDNSpotLightStateTransSpritDragon::getDTI() const {
    return uDNSpotLightStateTransSpritDragon::DTI;
}

void uDNSpotLightStateTransSpritDragon::createProperty(MtPropertyList& s) {
    this->uSpotLightExt::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mStateTransSpritDragon", static_cast<MtObject*>(&mStateTransSpritDragon), 0u, 0u);
}

void uDNSpotLightStateTransSpritDragon::move() {
    this->uDayNightSpotLight::move();
    mStateTransSpritDragon.cSTFSpotLEnemyActionSpritDragon::update();
    mStateTransSpritDragon.cSTFSpotLEnemyActionSpritDragon::reflect();
}

__attribute__((weak)) MtObject* uDNSpotLightStateTransSpritDragon::MyDTI::newInstance() const {
    DDON_STUB("uDNSpotLightStateTransSpritDragon::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uDayNightHemiSphereLight::getDTI() const {
    return uDayNightHemiSphereLight::DTI;
}

void uDayNightHemiSphereLight::setup() {
    uHemiSphereLightExt::setup();
    struct Local {
        // workaround
        __attribute__((used)) static inline MtVector3 calcBlendColor(const cLightParamNightColor& self, const MtVector3& dayColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayColor, self.mNightColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcLightColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendColor(self.mNightColorCtrl, self.mBaseParam.mLightColor);
            } else {
                color = self.mBaseParam.mLightColor;
            }
            return color;
        }
        __attribute__((used)) static inline MtVector3 calcBlendRevColor(const cLightParamNightColor& self, const MtVector3& dayRevColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayRevColor, self.mNightRevColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcRevColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendRevColor(self.mNightColorCtrl, self.mBaseParam.mRevColor);
            } else {
                color = self.mBaseParam.mRevColor;
            }
            return color;
        }
    };
    f32 intensity = mLightParamCtrl.calcIntensity();
    MtVector3 color = Local::calcLightColor(mLightParamCtrl) * intensity;
    setColor(color);
    MtVector3 dir = mLightParamCtrl.calcLightDir();
    setDir(dir);
    MtVector3 rev_color = Local::calcRevColor(mLightParamCtrl);
    setRevDiffuse(rev_color);
}

void uDayNightHemiSphereLight::move() {
    uHemiSphereLightExt::move();
    mLightParamCtrl.update(getDeltaTime());
    rStageCustomPartsEx::HemiSphLight* p_param = nullptr;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && sArea::getInstance()->getArea(2) != nullptr) {
        p_param = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getHemiSphLightPD();
    }
    struct Local {
        // workaround
        __attribute__((used)) static inline MtVector3 calcBlendColor(const cLightParamNightColor& self, const MtVector3& dayColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayColor, self.mNightColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcLightColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendColor(self.mNightColorCtrl, self.mBaseParam.mLightColor);
            } else {
                color = self.mBaseParam.mLightColor;
            }
            return color;
        }
        __attribute__((used)) static inline MtVector3 calcBlendRevColor(const cLightParamNightColor& self, const MtVector3& dayRevColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayRevColor, self.mNightRevColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcRevColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendRevColor(self.mNightColorCtrl, self.mBaseParam.mRevColor);
            } else {
                color = self.mBaseParam.mRevColor;
            }
            return color;
        }
    };
    f32 intensity = mLightParamCtrl.calcIntensity();
    MtVector3 color = Local::calcLightColor(mLightParamCtrl) * intensity;
    MtVector3 dir = mLightParamCtrl.calcLightDir();
    MtVector3 rev_color = Local::calcRevColor(mLightParamCtrl);
    if (sWeatherManager::getInstance() != nullptr) {
        s32 id = sWeatherManager::getInstance()->getCustomDayNightLightID();
        if (id != mOldCustomId) {
            mBlendRate = 0.0f;
            mOldCustomId = id;
        }
        if (mOldHemiSphLight != reinterpret_cast<uintptr>(p_param)) {
            mBlendRate = 0.0f;
            mOldHemiSphLight = reinterpret_cast<uintptr>(p_param);
        }
        if (p_param != nullptr) {
            intensity = mLightParamCtrl.calcIntensity();
            color = MtVector3::lerp(p_param->mLightColor, p_param->mNightColor, sWeatherManager::getInstance()->getDayNightBlendRate()) * intensity;
            dir = mLightParamCtrl.calcLightDir();
            rev_color = MtVector3::lerp(p_param->mRevColor, p_param->mNightRevColor, sWeatherManager::getInstance()->getDayNightBlendRate());
            mChgSpeed = 1.0f / sWeatherManager::getInstance()->getLightFogZoneChgFrame();
        } else if (id != -1) {
            const cDayNightLightParam& custom_param = sWeatherManager::getInstance()->getCustomDayNightLight();
            intensity = 1.0f;
            color = custom_param.mLightColor;
            dir = custom_param.mLightDir;
            rev_color = custom_param.mRevColor;
            mChgSpeed = 1.0f / sWeatherManager::getInstance()->getDayNightFogChgFrame();
        }
    }
    f32 rate = mBlendRate;
    if (rate < 1.0f) {
        color = MtVector3::lerp(mColor, color, rate);
        dir = MtVector3::lerp(mDir, dir, rate);
        rev_color = MtVector3::lerp(mRevColor, rev_color, rate);
        mBlendRate = rate + getDeltaTime() * mChgSpeed;
    }
    setColor(color);
    setDir(dir);
    setRevDiffuse(rev_color);
    setDraw(intensity > FLT_EPSILON);
}

void uDayNightHemiSphereLight::createProperty(MtPropertyList& s) {
    this->uHemiSphereLight::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
}

__attribute__((weak)) MtObject* uDayNightHemiSphereLight::MyDTI::newInstance() const {
    DDON_STUB("uDayNightHemiSphereLight::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uDayNightInfiniteLight::getDTI() const {
    return uDayNightInfiniteLight::DTI;
}

void* uDayNightInfiniteLight::operator new(size_t sz, u32 align) {
    return uDayNightInfiniteLight::getAllocator()->memAlloc(sz, align, uDayNightInfiniteLight::DTI.getID());
}

uDayNightInfiniteLight::uDayNightInfiniteLight() {
    mBlendRate = 1.0f;
    mOldInfiLight = 0;
}

void uDayNightInfiniteLight::move() {
    uInfiniteLightExt::move();
    mLightParamCtrl.update(getDeltaTime());
    struct Local {
        // workaround
        __attribute__((used)) static inline MtVector3 calcBlendColor(const cLightParamNightColor& self, const MtVector3& dayColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayColor, self.mNightColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcLightColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendColor(self.mNightColorCtrl, self.mBaseParam.mLightColor);
            } else {
                color = self.mBaseParam.mLightColor;
            }
            return color;
        }
    };
    f32 intensity;
    MtVector3 color;
    if ((mGroup & 2) != 0) {
        intensity = mLightParamCtrl.calcIntensity();
        color = Local::calcLightColor(mLightParamCtrl);
    } else {
        rStageCustomPartsEx::InfiLight* p_param = nullptr;
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && sArea::getInstance()->getArea(2) != nullptr) {
            p_param = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getInfiLightPD();
        }
        f32 chg_spd;
        intensity = mLightParamCtrl.calcIntensity();
        if (mOldInfiLight != reinterpret_cast<uintptr>(p_param)) {
            mBlendRate = 0.0f;
            mOldInfiLight = reinterpret_cast<uintptr>(p_param);
        }
        if (sWeatherManager::getInstance() != nullptr && p_param != nullptr) {
            color = MtVector3::lerp(p_param->mLightColor, p_param->mNightColor, sWeatherManager::getInstance()->getDayNightBlendRate());
        } else {
            color = Local::calcLightColor(mLightParamCtrl);
        }
        chg_spd = 1.0f / sWeatherManager::getInstance()->getLightFogZoneChgFrame();
        f32 rate = mBlendRate;
        if (rate < 1.0f) {
            color = MtVector3::lerp(mColor, color, rate);
            mBlendRate = rate + chg_spd * getDeltaTime();
        }
    }
    setColor(color * intensity);
    setDir(mLightParamCtrl.calcLightDir());
    setShadowAtten(mLightParamCtrl.calcLightShadowAtten());
    setDraw(intensity > FLT_EPSILON);
}

void uDayNightInfiniteLight::createProperty(MtPropertyList& s) {
    this->uInfiniteLightExt::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
}

MtObject* uDayNightInfiniteLight::MyDTI::newInstance() const {
    return new (16u) uDayNightInfiniteLight;
}

const MtDTI& uDayNightPointLight::getDTI() const {
    return uDayNightPointLight::DTI;
}

void uDayNightPointLight::move() {
    uPointLightExt::move();
    mLightParamCtrl.update(getDeltaTime());
    struct Local {
        // workaround
        __attribute__((used)) static inline MtVector3 calcBlendColor(const cLightParamNightColor& self, const MtVector3& dayColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayColor, self.mNightColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcLightColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendColor(self.mNightColorCtrl, self.mBaseParam.mLightColor);
            } else {
                color = self.mBaseParam.mLightColor;
            }
            return color;
        }
    };
    f32 intensity = mLightParamCtrl.calcIntensity();
    MtVector3 color = Local::calcLightColor(mLightParamCtrl);
    setBaseLightColor(color * intensity);
    setShadowAtten(mLightParamCtrl.calcLightShadowAtten());
    setDraw(intensity > FLT_EPSILON);
}

void uDayNightPointLight::createProperty(MtPropertyList& s) {
    this->uPointLightExt::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
}

__attribute__((weak)) MtObject* uDayNightPointLight::MyDTI::newInstance() const {
    DDON_STUB("uDayNightPointLight::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uDayNightSpotLight::getDTI() const {
    return uDayNightSpotLight::DTI;
}

void uDayNightSpotLight::move() {
    uSpotLightExt::move();
    mLightParamCtrl.update(getDeltaTime());
    struct Local {
        // workaround
        __attribute__((used)) static inline MtVector3 calcBlendColor(const cLightParamNightColor& self, const MtVector3& dayColor) {
            f32 day_rate = sWeatherManager::getInstance()->getDayNightBlendRate();
            return MtVector3::lerp(dayColor, self.mNightColor, day_rate);
        }
        __attribute__((used)) static inline MtVector3 calcLightColor(const cLightParamCtrl& self) {
            MtVector3 color;
            if (self.mEnableNightColor) {
                color = calcBlendColor(self.mNightColorCtrl, self.mBaseParam.mLightColor);
            } else {
                color = self.mBaseParam.mLightColor;
            }
            return color;
        }
    };
    f32 intensity = mLightParamCtrl.calcIntensity();
    MtVector3 color = Local::calcLightColor(mLightParamCtrl);
    setBaseLightColor(color * intensity);
    setDir(mLightParamCtrl.calcLightDir());
    setShadowAtten(mLightParamCtrl.calcLightShadowAtten());
    setDraw(intensity > FLT_EPSILON);
}

void uDayNightSpotLight::createProperty(MtPropertyList& s) {
    this->uSpotLightExt::createProperty(s);
    mLightParamCtrl.cLightParamCtrl::createProperty(s);
}

__attribute__((weak)) MtObject* uDayNightSpotLight::MyDTI::newInstance() const {
    DDON_STUB("uDayNightSpotLight::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uSkyHemiSphereLight::getDTI() const {
    return uSkyHemiSphereLight::DTI;
}

uSkyHemiSphereLight::~uSkyHemiSphereLight() {
}

void uSkyHemiSphereLight::createProperty(MtPropertyList& s) {
    this->uHemiSphereLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "NightColor", reinterpret_cast<MT_MFUNC>(&::uSkyHemiSphereLight::getNightColor), reinterpret_cast<MT_MFUNC>(&::uSkyHemiSphereLight::setNightColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "NightRevColor", reinterpret_cast<MT_MFUNC>(&::uSkyHemiSphereLight::getNightRevColor), reinterpret_cast<MT_MFUNC>(&::uSkyHemiSphereLight::setNightRevColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEnableRev", &mEnableRev, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightDir", &mLightDir, 0u, 0u);
}

MtUI* uSkyHemiSphereLight::createUI(MtProperty& prop) {
    return this->uHemiSphereLight::createUI(prop);
}

void uSkyHemiSphereLight::move() {
    // Approximate from the ELF
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    mDir.x = mLightDir.x;
    mDir.y = mLightDir.y;
    mDir.z = mLightDir.z;
    mDir.pad_ = 0.0f;
    MtVector3 frame72;
    frame72.x = mLightColorNight.x;
    frame72.y = mLightColorNight.y;
    frame72.z = mLightColorNight.z;
    frame72.pad_ = 0.0f;
    MtVector3 frame56(sWeatherManager::getInstance()->calcHemiLightColor(frame72));
    mColor.x = frame56.x;
    mColor.y = frame56.y;
    mColor.z = frame56.z;
    mColor.pad_ = 0.0f;
    if (!mEnableRev) {
        return;
    }
    MtVector3 frame104;
    frame104.x = mLightRevColorNight.x;
    frame104.y = mLightRevColorNight.y;
    frame104.z = mLightRevColorNight.z;
    frame104.pad_ = 0.0f;
    MtVector3 frame88(sWeatherManager::getInstance()->calcHemiLightRevColor(frame104));
    mRevColor.x = frame88.x;
    mRevColor.y = frame88.y;
    mRevColor.z = frame88.z;
    mRevColor.pad_ = 0.0f;
}

static auto ddon_emit_0x01b22400 __attribute__((used)) = &uSkyHemiSphereLight::getNightColor;

void uSkyHemiSphereLight::setNightColor(const MtVector3& v) {
    mLightColorNight = v;
}

static auto ddon_emit_0x01b22480 __attribute__((used)) = &uSkyHemiSphereLight::getNightRevColor;

void uSkyHemiSphereLight::setNightRevColor(const MtVector3& v) {
    mLightRevColorNight = v;
}

MtObject* uSkyHemiSphereLight::MyDTI::newInstance() const {
    return new (16u) uSkyHemiSphereLight;
}

const MtDTI& uSkyInfiniteLight::getDTI() const {
    return uSkyInfiniteLight::DTI;
}

uSkyInfiniteLight::~uSkyInfiniteLight() {
}

void uSkyInfiniteLight::createProperty(MtPropertyList& s) {
    this->uInfiniteLight::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mLightType", &mLightType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableNight", &mEnableNight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightScale", &mLightScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "NightColor", reinterpret_cast<MT_MFUNC>(&::uSkyInfiniteLight::getNightColor), reinterpret_cast<MT_MFUNC>(&::uSkyInfiniteLight::setNightColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "LightDir", &mLightDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0_Ex", &mShadowAttenEx.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1_Ex", &mShadowAttenEx.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "DayShadowGroup0_Ex", &mDayShadowAttenEx.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "DayShadowGroup1_Ex", &mDayShadowAttenEx.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightShadowGroup0_Ex", &mNightShadowAttenEx.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "NightShadowGroup1_Ex", &mNightShadowAttenEx.y, 0u, 0u);
}

MtUI* uSkyInfiniteLight::createUI(MtProperty& prop) {
    return this->uInfiniteLight::createUI(prop);
}

void uSkyInfiniteLight::move() {
    // Approximate from the ELF
    this->uLight::move();
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    if (mLightType != 0) {
        if (mLightType == 1) {
            mDir.x = mLightDir.x;
            mDir.y = mLightDir.y;
            mDir.z = mLightDir.z;
            mDir.pad_ = 0.0f;
            MtVector3 frame72;
            frame72.x = mLightColorNight.x;
            frame72.y = mLightColorNight.y;
            frame72.z = mLightColorNight.z;
            frame72.pad_ = 0.0f;
            MtVector3 frame56(sWeatherManager::getInstance()->calcSubLightColor(frame72));
            mColor.x = frame56.x;
            mColor.y = frame56.y;
            mColor.z = frame56.z;
            mColor.pad_ = 0.0f;
        } else {
            if (mLightType == 2) {
                moveMain();
            }
        }
    } else {
        moveMain();
    }
}

void uSkyInfiniteLight::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uSkyInfiniteLight::draw(cDraw* pdraw) {
    this->uLight::draw(pdraw);
}

static auto ddon_emit_0x01b22260 __attribute__((used)) = &uSkyInfiniteLight::getNightColor;

void uSkyInfiniteLight::setNightColor(const MtVector3& v) {
    mLightColorNight = v;
}

__attribute__((weak)) void uSkyInfiniteLight::moveMain() {
    DDON_STUB("uSkyInfiniteLight::moveMain")
    /* stub */
}

__attribute__((weak)) MtObject* uSkyInfiniteLight::MyDTI::newInstance() const {
    DDON_STUB("uSkyInfiniteLight::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uSkySpotLight::getDTI() const {
    return uSkySpotLight::DTI;
}

uSkySpotLight::~uSkySpotLight() {
}

void uSkySpotLight::createProperty(MtPropertyList& s) {
    this->uSpotLightExt::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "LightColor", reinterpret_cast<MT_MFUNC>(&::uSkySpotLight::getLightColor), reinterpret_cast<MT_MFUNC>(&::uSkySpotLight::setLightColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "LightOffset", reinterpret_cast<MT_MFUNC>(&::uSkySpotLight::getLightOffset), reinterpret_cast<MT_MFUNC>(&::uSkySpotLight::setLightOffset), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0_Ex", &mShadowAttenEx.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1_Ex", &mShadowAttenEx.y, 0u, 0u);
}

MtUI* uSkySpotLight::createUI(MtProperty& prop) {
    return this->uSpotLight::createUI(prop);
}

__attribute__((weak)) void uSkySpotLight::move() {
    DDON_STUB("uSkySpotLight::move")
    /* stub */
}

void uSkySpotLight::moveAfter() {
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = !(mColorScale > 1.1920929e-7f) ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u);
    if ((t0 & 18439u) == 18434) {
        if (((!(mColorScale > 1.1920929e-7f) ? (t0 & 0xFFFFF7FFu) : (t0 | 2048u)) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    if (1.1920929e-7f >= mColorScale) {
    } else {
        if (sCamera::getInstance() != nullptr) {
            uCamera* p_camera = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
            if (p_camera != nullptr) {
                f32 t1 = p_camera->mCameraPos.y;
                f32 t2 = p_camera->mCameraPos.z;
                mPos.x = mLightOffset.x + p_camera->mCameraPos.x;
                mPos.y = mLightOffset.y + t1;
                mPos.z = mLightOffset.z + t2;
                mPos.pad_ = 0.0f;
                mShadowAtten.x = mShadowAttenEx.x;
                mShadowAtten.y = mShadowAttenEx.y;
                this->uSpotLightExt::moveAfter();
            } else {
                mShadowAtten.x = mShadowAttenEx.x;
                mShadowAtten.y = mShadowAttenEx.y;
                this->uSpotLightExt::moveAfter();
            }
        } else {
            mShadowAtten.x = mShadowAttenEx.x;
            mShadowAtten.y = mShadowAttenEx.y;
            this->uSpotLightExt::moveAfter();
        }
    }
}

void uSkySpotLight::draw(cDraw* pdraw) {
    if (1.1920929e-7f >= mColorScale) {
    } else {
        this->uLight::draw(pdraw);
    }
}

static auto ddon_emit_0x01b22370 __attribute__((used)) = &uSkySpotLight::getLightColor;

void uSkySpotLight::setLightColor(const MtVector3& v) {
    mLightColor = v;
}

static auto ddon_emit_0x01b223b0 __attribute__((used)) = &uSkySpotLight::getLightOffset;

void uSkySpotLight::setLightOffset(const MtVector3& v) {
    mLightOffset = v;
}

__attribute__((weak)) MtObject* uSkySpotLight::MyDTI::newInstance() const {
    DDON_STUB("uSkySpotLight::MyDTI::newInstance")
    return nullptr;
}

inline uSkyInfiniteLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyInfiniteLight::MyDTI uSkyInfiniteLight::DTI("uSkyInfiniteLight", &::uInfiniteLight::DTI, 1088ul, 0u, 0u);

inline uSkySpotLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkySpotLight::MyDTI uSkySpotLight::DTI("uSkySpotLight", &::uSpotLightExt::DTI, 1408ul, 0u, 0u);

inline uSkyHemiSphereLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyHemiSphereLight::MyDTI uSkyHemiSphereLight::DTI("uSkyHemiSphereLight", &::uHemiSphereLight::DTI, 1088ul, 0u, 0u);

inline cLightUnitParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightUnitParam::MyDTI cLightUnitParam::DTI("cLightUnitParam", &::MtObject::DTI, 8ul, 0u, 0u);

inline cLightParamTimeCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamTimeCtrl::MyDTI cLightParamTimeCtrl::DTI("cLightParamTimeCtrl", &::cLightUnitParam::DTI, 24ul, 0u, 0u);

inline cLightParamBlink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamBlink::MyDTI cLightParamBlink::DTI("cLightParamBlink", &::cLightUnitParam::DTI, 40ul, 0u, 0u);

inline cLightParamNightColor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamNightColor::MyDTI cLightParamNightColor::DTI("cLightParamNightColor", &::cLightUnitParam::DTI, 48ul, 0u, 0u);

inline cDayNightLightParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDayNightLightParam::MyDTI cDayNightLightParam::DTI("cDayNightLightParam", &::cWeatherObjectRes::DTI, 80ul, 0u, 0u);

inline cLightParamCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLightParamCtrl::MyDTI cLightParamCtrl::DTI("cLightParamCtrl", &::cLightUnitParam::DTI, 208ul, 0u, 0u);

inline uDayNightPointLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDayNightPointLight::MyDTI uDayNightPointLight::DTI("uDayNightPointLight", &::uPointLightExt::DTI, 1488ul, 0u, 0u);

inline uDayNightSpotLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDayNightSpotLight::MyDTI uDayNightSpotLight::DTI("uDayNightSpotLight", &::uSpotLightExt::DTI, 1552ul, 0u, 0u);

inline uDayNightInfiniteLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDayNightInfiniteLight::MyDTI uDayNightInfiniteLight::DTI("uDayNightInfiniteLight", &::uInfiniteLightExt::DTI, 1280ul, 0u, 0u);

inline uDayNightHemiSphereLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDayNightHemiSphereLight::MyDTI uDayNightHemiSphereLight::DTI("uDayNightHemiSphereLight", &::uHemiSphereLightExt::DTI, 1264ul, 0u, 0u);

inline uDNInfLightStateTransSpritDragon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDNInfLightStateTransSpritDragon::MyDTI uDNInfLightStateTransSpritDragon::DTI("uDNInfLightStateTransSpritDragon", &::uDayNightInfiniteLight::DTI, 1376ul, 0u, 0u);

inline uDNSpotLightStateTransSpritDragon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDNSpotLightStateTransSpritDragon::MyDTI uDNSpotLightStateTransSpritDragon::DTI("uDNSpotLightStateTransSpritDragon", &::uDayNightSpotLight::DTI, 1728ul, 0u, 0u);

inline cStateTransitionFromGameInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateTransitionFromGameInfo::MyDTI cStateTransitionFromGameInfo::DTI("cStateTransitionFromGameInfo", &::MtObject::DTI, 16ul, 0u, 0u);

inline cSTFLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSTFLight::MyDTI cSTFLight::DTI("cSTFLight", &::cStateTransitionFromGameInfo::DTI, 24ul, 0u, 0u);

inline cSTFInfLEnemyActionSpritDragon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSTFInfLEnemyActionSpritDragon::MyDTI cSTFInfLEnemyActionSpritDragon::DTI("cSTFInfLEnemyActionSpritDragon", &::cSTFLight::DTI, 96ul, 0u, 0u);

inline cSTFSpotLEnemyActionSpritDragon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSTFSpotLEnemyActionSpritDragon::MyDTI cSTFSpotLEnemyActionSpritDragon::DTI("cSTFSpotLEnemyActionSpritDragon", &::cSTFInfLEnemyActionSpritDragon::DTI, 176ul, 0u, 0u);

