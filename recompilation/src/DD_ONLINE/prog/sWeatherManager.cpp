// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sWeatherManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCRC.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cWeatherScript.h"
#include "../../XFramework/cZoneContents.h"
#include "cZoneIndoor.h"
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerLight.h"
#include "cZoneListenerMulti.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/nZone.h"
#include "rArchiveListArray.h"
#include "rFreeF32Tbl.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/rSky.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rTexture.h"
#include "rWeatherEffectParam.h"
#include "rWeatherInfo.h"
#include "rWeatherScript.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnvMapManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/sZone.h"
#include "sZoneUnitCtrl.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uScheduler.h"
#include "../../XFramework/uSky.h"
#include "uSkyCloud.h"
#include "uSkyExt.h"
#include "uSkyFog.h"
#include "uSkyGrassWind.h"
#include "uSkyLight.h"
#include "uSkyShadow.h"
#include "uSoundTrigger.h"

f32 MinOver(f32 mn, f32 val) {
    f32 tmp = val + -1.1920929e-07f;
    if (mn <= tmp) {
        return mn;
    }
    return val;
}

f32 MaxOver(f32 mx, f32 val) {
    f32 tmp = val + 1.1920929e-07f;
    if (tmp <= mx) {
        return mx;
    }
    return val;
}

template <typename T>
inline T MT_MIN(T a, T b) {
    return a < b ? a : b;
}
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
bool calcWeatherFogInfoTime(cWeatherFogInfo* pDst, cWeatherParamInfo* pRes, u32 time);
extern const MtVector3 elf_WindDefDirection_25a63e0 __asm__("_ZL16WindDefDirection") __attribute__((visibility("hidden")));
extern const stDumyDirection elf_dumyDirectionTbl_25a63f0[9] __asm__("_ZL16dumyDirectionTbl") __attribute__((visibility("hidden")));
extern cWeatherParamInfo elf_WeatherParamInfoNone_25a6510 __asm__("_ZL20WeatherParamInfoNone") __attribute__((visibility("hidden")));
extern cWeatherParamEfcInfo elf_WeatherParamEfcInfoNone_25a6630 __asm__("_ZL23WeatherParamEfcInfoNone") __attribute__((visibility("hidden")));

sWeatherManager* sWeatherManager::mpInstance;

MtObject* cCustomWeatherParam::MyDTI::newInstance() const {
    return new (16u) cCustomWeatherParam;
}

MtObject* sWeatherManager::MyDTI::newInstance() const {
    return new (16u) sWeatherManager;
}

void* sWeatherManager::operator new(size_t sz, u32 align) {
    return sWeatherManager::getAllocator()->memAlloc(sz, align, sWeatherManager::DTI.getID());
}

void cCustomWeatherParam::setCustomWeatherID(u32 val) {
    mCustomWeatherID = val;
}

void cCustomWeatherParam::setCustomTime(u32 val) {
    mCustomWeatherTime = val;
}

void cCustomWeatherParam::setCustomTimeHour(u32 val) {
    mCustomWeatherTime = (val * 0x36EE80u) + (((((((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((mCustomWeatherTime / 1000u) % 0x15180u)) / 60u) * 60000u);
}

u32 cCustomWeatherParam::getCustomTimeMinite() const {
    return (((((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((mCustomWeatherTime / 1000u) % 0x15180u)) / 60u;
}

void cCustomWeatherParam::setCustomTimeMinite(u32 val) {
    mCustomWeatherTime = (val * 60000u) + ((((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u) * 0x36EE80u);
}

u32 cCustomWeatherParam::getCustomTimeHour() const {
    return ((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u;
}

void cCustomWeatherParam::setCustomShadowViewDistance(f32 val) {
    mCustomShadowViewDistance = val;
}

void cCustomWeatherParam::setCustomShadowDepthBias(f32 val) {
    mCustomShadowDepthBias = val;
}

void cCustomWeatherParam::setCustomShadowSlopeScaledDepthBias(f32 val) {
    mCustomShadowSlopeScaledDepthBias = val;
}

void cCustomWeatherParam::setCustomShadowDistanceScaledDepthBias(f32 val) {
    mCustomShadowDistanceScaledDepthBias = val;
}

void cCustomWeatherParam::setCustomShadowGroup0(f32 val) {
    mCustomShadowAtten.x = val;
}

void cCustomWeatherParam::setCustomShadowGroup1(f32 val) {
    mCustomShadowAtten.y = val;
}

void cCustomWeatherParam::setCustomShadowDir(const MtVector3& val) {
    mCustomShadowDir = val;
}

void cCustomWeatherParam::setCustomSunDir(const MtVector3& val) {
    mCustomSunDir = val;
}

void cCustomWeatherParam::setCustomHemiLightColor(const MtVector3& val) {
    mCustomHemiLightColor = val;
}

void cCustomWeatherParam::setCustomHemiLightRevColor(const MtVector3& val) {
    mCustomHemiLightRevColor = val;
}

void cCustomWeatherParam::setCustomGrassWindDir(const MtVector3& val) {
    mCustomGrassWindDir = val;
}

void cCustomWeatherParam::setCustomGrassFadeBeginDistance(f32 val) {
    mCustomGrassFadeBeginDistance = val;
}

void cCustomWeatherParam::setCustomGrassFadeEndDistance(f32 val) {
    mCustomGrassFadeEndDistance = val;
}

void cCustomWeatherParam::setCustomFogStart(f32 val) {
    mCustomFogStart = val;
}

void cCustomWeatherParam::setCustomFogEnd(f32 val) {
    mCustomFogEnd = val;
}

void cCustomWeatherParam::setCustomFogExponentDensity(f32 val) {
    mCustomFogExponentDensity = val;
}

void cCustomWeatherParam::setCustomFogColor(const MtVector3& val) {
    mCustomFogColor = val;
}

void cCustomWeatherParam::createProperty(MtPropertyList& s) {
    s << MtProperty(this, "CustomFlag", mCustomFlag.toArrayPtr(), MtProperty::ATTR_ARRAY, 1);
    s << MtProperty(this, MtProperty::TYPE_U32, "WeatherID", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomWeatherID), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomWeatherID), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "WeatherTime Full", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomTime), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomTime), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "WeatherTime Hour", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomTimeHour), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomTimeHour), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "WeatherTime Minute", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomTimeMinite), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomTimeMinite), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "ShadowViewDistance", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowViewDistance), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowViewDistance), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "ShadowDepthBias", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowDepthBias), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowDepthBias), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "ShadowSlopeScaledDepthBias", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowSlopeScaledDepthBias), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowSlopeScaledDepthBias), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "ShadowDistanceScaledDepthBias", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowDistanceScaledDepthBias), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowDistanceScaledDepthBias), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "ShadowGroup0", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowGroup0), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowGroup0), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "ShadowGroup1", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowGroup1), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowGroup1), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "ShadowDir", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomShadowDir), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomShadowDir), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "SunDir", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomSunDir), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomSunDir), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "HemiLightColor", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomHemiLightColor), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomHemiLightColor), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "HemiLightRevColor", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomHemiLightRevColor), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomHemiLightRevColor), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "GrassWindDir", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomGrassWindDir), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomGrassWindDir), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "GrassFadeBeginDistance", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomGrassFadeBeginDistance), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomGrassFadeBeginDistance), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "GrassFadeEndDistance", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomGrassFadeEndDistance), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomGrassFadeEndDistance), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "GrassWindDir", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomGrassWindDir), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomGrassWindDir), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "FogStart", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomFogStart), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomFogStart), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "FogEnd", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomFogEnd), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomFogEnd), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "FogExponentDensity", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomFogExponentDensity), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomFogExponentDensity), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_VECTOR3, "FogColor", reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::getCustomFogColor), reinterpret_cast<MT_MFUNC>(&cCustomWeatherParam::setCustomFogColor), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
}

static auto ddon_emit_0x01acff60 __attribute__((used)) = &cCustomWeatherParam::getCustomWeatherID;

static auto ddon_emit_0x01acff70 __attribute__((used)) = &cCustomWeatherParam::getCustomTime;

static auto ddon_emit_0x01acff80 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowViewDistance;

static auto ddon_emit_0x01acff90 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowDepthBias;

static auto ddon_emit_0x01acffa0 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowSlopeScaledDepthBias;

static auto ddon_emit_0x01acffb0 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowDistanceScaledDepthBias;

static auto ddon_emit_0x01acffc0 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowGroup0;

static auto ddon_emit_0x01acffd0 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowGroup1;

static auto ddon_emit_0x01acffe0 __attribute__((used)) = &cCustomWeatherParam::getCustomShadowDir;

static auto ddon_emit_0x01ad0010 __attribute__((used)) = &cCustomWeatherParam::getCustomSunDir;

static auto ddon_emit_0x01ad0040 __attribute__((used)) = &cCustomWeatherParam::getCustomHemiLightColor;

static auto ddon_emit_0x01ad0070 __attribute__((used)) = &cCustomWeatherParam::getCustomHemiLightRevColor;

static auto ddon_emit_0x01ad00a0 __attribute__((used)) = &cCustomWeatherParam::getCustomGrassWindDir;

static auto ddon_emit_0x01ad00e0 __attribute__((used)) = &cCustomWeatherParam::getCustomGrassFadeBeginDistance;

static auto ddon_emit_0x01ad00f0 __attribute__((used)) = &cCustomWeatherParam::getCustomGrassFadeEndDistance;

static auto ddon_emit_0x01ad0100 __attribute__((used)) = &cCustomWeatherParam::getCustomFogStart;

static auto ddon_emit_0x01ad0110 __attribute__((used)) = &cCustomWeatherParam::getCustomFogEnd;

static auto ddon_emit_0x01ad0120 __attribute__((used)) = &cCustomWeatherParam::getCustomFogExponentDensity;

static auto ddon_emit_0x01ad0130 __attribute__((used)) = &cCustomWeatherParam::getCustomFogColor;

sWeatherManager::sWeatherManager() {
    if (mpInstance == nullptr) {
        mpInstance = this;
    }
    mWeatherTime = 0u;
    mTimeScale = 1.0f;
    mIsReqWeatherTime = false;
    mReqWeatherTime = 0u;
    mWeatherSetupRno = 0u;
    mDayNightBlendRate = 0.0f;
    mFollowSunTransparency = 1.0f;
    mFollowMoonTransparency = 1.0f;
    mOutLineCorrectAlpha = 1.0f;
    mLightDirection = MtVector3::AxisY;
    mShadowDirection = MtVector3::AxisY;
    mShadowLimit = 0.5f;
    mpStarModel = nullptr;
    mWeatherBlend = 1.0f;
    mbSyncGameTime = false;
    mbSyncGameWeather = false;
    mbSyncGameMoonAge = false;
    mbWeatherChange = true;
    mbPause = false;
    mWeatherChangeFrame = 200.0f;
    mpSkySchdl = nullptr;
    mpGrassWindNml = nullptr;
    mGrassWindOff = false;
    mGrassWindDirection = ::elf_WindDefDirection_25a63e0;
    mGrassWindAmp = 1.0f;
    mGrassWindFreq = 1.0f;
    mGrassWindPhase = 1.0f;
    clearEventParams();
    clearQuestWeatherParams();
    mOptShadowCascade = 0;
    mpSkyStableShadow = nullptr;
    mpSkyInfiniteLightSub = nullptr;
    mpSkyInfiniteLightMain = nullptr;
    mpSkySpotLight = nullptr;
    resetGrassFadeDistanceStage();
    mGrassFadeBeginDistance = 3000.0f;
    mGrassFadeEndDistance = 5000.0f;
    mGrassReqFadeDistance = false;
    constructWeatherParam();
    mWeatherMoonAge = -1;
    mReqWeatherMoonAge = 7;
    mWeatherSoundVolumeSub = 0.0f;
    settingWeatherDefault();
    resetEffectColorUpdateTime();
    mEnvMapSkyForce = false;
    constructorZoneIndoor();
    mLightAndFogZoneMultiListener.setCallbackFunc(&mLightAndFogZoneListener, &cZoneListenerLight::notified);
}

void sWeatherManager::clearEventParams() {
    mOnEvent = false;
    mEventWeatherTime = 0;
}

void sWeatherManager::clearQuestWeatherParams() {
    mOnQuestWeather = false;
}

void sWeatherManager::resetGrassFadeDistanceStage() {
    mGrassReqFadeDistanceStage = false;
    mGrassFadeBeginDistanceStage = 3000.0f;
    mGrassFadeEndDistancStage = 5000.0f;
}

void sWeatherManager::constructWeatherParam() {
    mpWeatherSky = nullptr;
    mpWeatherRefSky = nullptr;
    mWeatherID = -1;
    mWeatherIdRef = -1;
    mWeatherIDOld = -1;
    mSkyInfiniteLightGroupType = 1;
    mReqWeatherID = -1;
    mReqWeatherRate = 0.0f;
    
    mInfiniteLightMainDayColor = MtVector3::One;
    mInfiniteLightSubDayColor = MtVector3::One;
    mSunScatteredColorLight = MtVector3::One;
    mSunScatteredColorCloud = MtVector3::One;
    mSunScatteredColorWater = MtVector3::One;
    mSunAmbientColorCloud = MtVector3::One;
    mSunAmbientColorWater = MtVector3::One;
    mSunDirection = MtVector3::AxisY;
    
    mLightMainIntensityScaleBlend = 1.0f;
    mLightMainSatuationScaleBlend = 1.0f;
    mDayNightLightChgFrame = 20.0f;
    mDayNightFogChgFrame = 20.0f;
    mHemiMoonAgeRate = 1.0f;
    mHemiLightDayColorBlend = MtVector3::One;
    mHemiLightDayRevColorBlend = MtVector3::One;
    mWaterReflectionRate = 1.0f;
    mWaterLRate = 1.0f;
    
    mLightFogZoneChgFrame = 60.0f;
    mOldWeatherMoonAgeType = MOON_TYPE_OTHER;
    mHemiMoonAgeChgFrame = 30.0f;
    mHemiMoonAgeBlend = 1.0f;
    
    mpWeatherInfoNow = &WeatherInfoNone;
    mpWeatherInfomOld = &WeatherInfoNone;
    mpWeatherParamNow = &::elf_WeatherParamInfoNone_25a6510;
    mpWeatherParamOld = &::elf_WeatherParamInfoNone_25a6510;
    mpWeatherParamEfcNow = &::elf_WeatherParamEfcInfoNone_25a6630;
    mpWeatherParamEfcOld = &::elf_WeatherParamEfcInfoNone_25a6630;
    
    mCloudHeightOffset = 20000.0f;
    
    mpWeatherScriptEfcNow = &mWeatherScript[0];
    mpWeatherScriptEfcOld = &mWeatherScript[1];
    mpWeatherScriptSndNow = &mWeatherScript[2];
    mpWeatherScriptSndOld = &mWeatherScript[3];
}

void sWeatherManager::resetEffectColorUpdateTime() {
    mEffectColorUpdateTime = 30.0f;
}

__attribute__((noinline)) sWeatherManager::~sWeatherManager() {
    DDON_STUB("sWeatherManager::~sWeatherManager")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::clearWeatherStageUnit() {
    DDON_STUB("sWeatherManager::clearWeatherStageUnit")
    /* stub */
}

void sWeatherManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mEventWeather", static_cast<MtObject*>(&mEventWeather), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeatherChangeFrame", &mWeatherChangeFrame, 0u, 0u);
}

void sWeatherManager::reset() {
    mWeatherTime = 0;
    mOnEvent = false;
    mEventWeatherTime = 0;
    mOnQuestWeather = false;
    clearWeatherStageUnit();
}

void sWeatherManager::move() {
    updatePtr();
    updateCustomWeather();
    updateWeatherTime();
    MtVector3 frame56(calcDummySkySunDirection());
    mSunDirection.x = frame56.x;
    mSunDirection.y = frame56.y;
    mSunDirection.z = frame56.z;
    mSunDirection.pad_ = 0.0f;
    updateSkyParam();
    updateWeatherScript();
    updateLightParam();
    updateWeatherParamBlend();
    if (0.5f > mDayNightBlendRate) {
        static_cast<sEffectExt*>(sEffect::getInstance())->mTimeFilter = 1;
    } else {
        static_cast<sEffectExt*>(sEffect::getInstance())->mTimeFilter = 2;
    }
    updateZoneIndoor();
    updateOption();
    if (mWeatherSetupRno <= 2u) {
        mWeatherSetupRno = mWeatherSetupRno + 1u;
    }
}

void sWeatherManager::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpStarModel);
    nDDOUtility::updateUnitPtr(&mpSkySchdl);
    nDDOUtility::updateUnitPtr(&mpGrassWindNml);
    nDDOUtility::updateUnitPtrArrayErase(&mSkyClouds);
    nDDOUtility::updateUnitPtr(&mpWeatherSky);
    nDDOUtility::updateUnitPtr(&mpWeatherRefSky);
    nDDOUtility::updateUnitPtr(&mpSkySpotLight);
    nDDOUtility::updateUnitPtr(&mpSkyInfiniteLightMain);
    nDDOUtility::updateUnitPtr(&mpSkyInfiniteLightSub);
    nDDOUtility::updateUnitPtr(&mpSkyStableShadow);
    for (u32 i = 0; i < 4; i++) {
        mWeatherScript[i].updatePtr();
    }
}

void sWeatherManager::updateCustomWeather() {
    if (mOnEvent || mOnQuestWeather) {
        if (mOnEvent && mOnQuestWeather) {
            mBlendWeather = mQuestWeather;
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_ID)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_ID);
                mBlendWeather.mCustomWeatherID = mEventWeather.mCustomWeatherID;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_TIME)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_TIME);
                mBlendWeather.mCustomWeatherTime = mEventWeather.mCustomWeatherTime;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_SHADOW_PARAM)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_SHADOW_PARAM);
                mBlendWeather.mCustomShadowViewDistance = mEventWeather.mCustomShadowViewDistance;
                mBlendWeather.mCustomShadowDepthBias = mEventWeather.mCustomShadowDepthBias;
                mBlendWeather.mCustomShadowSlopeScaledDepthBias = mEventWeather.mCustomShadowSlopeScaledDepthBias;
                mBlendWeather.mCustomShadowDistanceScaledDepthBias = mEventWeather.mCustomShadowDistanceScaledDepthBias;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_SHADOW_GROUP)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_SHADOW_GROUP);
                mBlendWeather.mCustomShadowAtten = mEventWeather.mCustomShadowAtten;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_SHADOW_DIRECTION)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_SHADOW_DIRECTION);
                mBlendWeather.mCustomShadowDir = mEventWeather.mCustomShadowDir;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_LENSFLARE_OFF)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_LENSFLARE_OFF);
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_LIGHT_DIRECTION)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_LIGHT_DIRECTION);
                mBlendWeather.mCustomSunDir = mEventWeather.mCustomSunDir;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_LIGHT_HEMI_COLOR)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_LIGHT_HEMI_COLOR);
                mBlendWeather.mCustomHemiLightColor = mEventWeather.mCustomHemiLightColor;
                mBlendWeather.mCustomHemiLightRevColor = mEventWeather.mCustomHemiLightRevColor;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_GRASSWIND_PARAM)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_GRASSWIND_PARAM);
                mBlendWeather.mCustomGrassWindDir = mEventWeather.mCustomGrassWindDir;
            }
            if (mEventWeather.mCustomFlag.check(CUSTOM_WEATHER_FLAG_FOG)) {
                mBlendWeather.mCustomFlag.set(CUSTOM_WEATHER_FLAG_FOG);
                mBlendWeather.mCustomFogStart = mEventWeather.mCustomFogStart;
                mBlendWeather.mCustomFogEnd = mEventWeather.mCustomFogEnd;
                mBlendWeather.mCustomFogExponentDensity = mEventWeather.mCustomFogExponentDensity;
                mBlendWeather.mCustomFogColor = mEventWeather.mCustomFogColor;
            }
        } else if (mOnEvent) {
            mBlendWeather = mEventWeather;
        } else {
            mBlendWeather = mQuestWeather;
        }
        if (isCustomWeatherDisableScrlZone()) {
            sZoneUnitCtrl::getInstance()->reqZoneCtrlDisable(ZONE_UNIT_CTRL_TYPE_SCRL);
        }
    
    }
}

void sWeatherManager::updateWeatherTime() {
    if (mIsReqWeatherTime) {
        mWeatherTime = mReqWeatherTime;
    }
    mIsReqWeatherTime = false;
    if (mbSyncGameTime) {
        updateWeatherTimeSync();
    } else {
        updateWeatherTimeNoSync();
    }
    const cCustomWeatherParam* p_custom = getActCustomWeather(CUSTOM_WEATHER_FLAG_TIME);
    if (p_custom != nullptr) {
        mWeatherTime = p_custom->getCustomTime();
    } else if (mOnEvent) {
        mWeatherTime = mEventWeatherTime;
    }
}

MtVector3 sWeatherManager::calcDummySkySunDirection() const {
    f32 w_time = static_cast<f32>(mWeatherTime);
    for (u32 i = 1; i < 9; i++) {
        const stDumyDirection& tmp = ::elf_dumyDirectionTbl_25a63f0[i];
        if (w_time > tmp.time) {
            continue;
        }
        if (tmp.time == w_time) {
            return tmp.dir;
        }
        const stDumyDirection& pre = ::elf_dumyDirectionTbl_25a63f0[i - 1];
        if (pre.time + 1.1920929e-07f >= tmp.time) {
            continue;
        }
        f32 rate = (w_time - pre.time) / (tmp.time - pre.time);
        MtVector3 ret = MtVector3::lerp(pre.dir, tmp.dir, rate);
        return ret;
    }
    return MtVector3(0.0f, 0.916363f, 0.400349f);
}

__attribute__((weak)) void sWeatherManager::updateSkyParam() {
    DDON_STUB("sWeatherManager::updateSkyParam")
    /* stub */
}

void sWeatherManager::updateWeatherScript() {
    u32 w_time = mWeatherTime;
    float t0 = -6.0f;
    if (w_time <= 0x112A87Fu) {
        float t6 = 1.0f;
        f32 t7 = mZoneIndoorEfcBlend;
        mWeatherScript[0].setScriptEffectRate(t6 - t7);
        mWeatherScript[0].setScriptSoundAddVolume(t0);
        mWeatherScript[0].updateScript();
        mWeatherScript[1].setScriptEffectRate(t6 - t7);
        mWeatherScript[1].setScriptSoundAddVolume(t0);
        mWeatherScript[1].updateScript();
        mWeatherScript[2].setScriptEffectRate(t6 - t7);
        mWeatherScript[2].setScriptSoundAddVolume(t0);
        mWeatherScript[2].updateScript();
        mWeatherScript[3].setScriptEffectRate(t6 - t7);
        mWeatherScript[3].setScriptSoundAddVolume(t0);
        mWeatherScript[3].updateScript();
        cWeatherScript* p_snd_now = mpWeatherScriptSndNow;
        if (p_snd_now != nullptr) {
            f32 t13 = p_snd_now->mScriptIO.mRetSoundVolumeSub;
            mWeatherSoundVolumeSub = t13;
        }
    } else {
        if (w_time <= 0x14996FFu) {
            float t1 = 3600000.0f;
            float t2 = -6.0f;
            f32 t5 = nDDOMath::lerp(t2, 0.0f, static_cast<float>(static_cast<int>(w_time - 0x112A880u)) / t1);
            float t6 = 1.0f;
            f32 t7 = mZoneIndoorEfcBlend;
            mWeatherScript[0].setScriptEffectRate(t6 - t7);
            mWeatherScript[0].setScriptSoundAddVolume(t5);
            mWeatherScript[0].updateScript();
            mWeatherScript[1].setScriptEffectRate(t6 - t7);
            mWeatherScript[1].setScriptSoundAddVolume(t5);
            mWeatherScript[1].updateScript();
            mWeatherScript[2].setScriptEffectRate(t6 - t7);
            mWeatherScript[2].setScriptSoundAddVolume(t5);
            mWeatherScript[2].updateScript();
            mWeatherScript[3].setScriptEffectRate(t6 - t7);
            mWeatherScript[3].setScriptSoundAddVolume(t5);
            mWeatherScript[3].updateScript();
            cWeatherScript* p_snd_now = mpWeatherScriptSndNow;
            if (p_snd_now != nullptr) {
                f32 t13 = p_snd_now->mScriptIO.mRetSoundVolumeSub;
                mWeatherSoundVolumeSub = t13;
            }
        } else {
            if (w_time > 0x3A5D67Fu) {
                if (w_time <= 0x3DCC4FFu) {
                    float t3 = 3600000.0f;
                    float t4 = -6.0f;
                    f32 t5 = nDDOMath::lerp(0.0f, t4, static_cast<float>(static_cast<int>(w_time - 0x3A5D680u)) / t3);
                    float t6 = 1.0f;
                    f32 t7 = mZoneIndoorEfcBlend;
                    mWeatherScript[0].setScriptEffectRate(t6 - t7);
                    mWeatherScript[0].setScriptSoundAddVolume(t5);
                    mWeatherScript[0].updateScript();
                    mWeatherScript[1].setScriptEffectRate(t6 - t7);
                    mWeatherScript[1].setScriptSoundAddVolume(t5);
                    mWeatherScript[1].updateScript();
                    mWeatherScript[2].setScriptEffectRate(t6 - t7);
                    mWeatherScript[2].setScriptSoundAddVolume(t5);
                    mWeatherScript[2].updateScript();
                    mWeatherScript[3].setScriptEffectRate(t6 - t7);
                    mWeatherScript[3].setScriptSoundAddVolume(t5);
                    mWeatherScript[3].updateScript();
                    cWeatherScript* p_snd_now = mpWeatherScriptSndNow;
                    if (p_snd_now != nullptr) {
                        f32 t13 = p_snd_now->mScriptIO.mRetSoundVolumeSub;
                        mWeatherSoundVolumeSub = t13;
                    }
                } else {
                    float t6 = 1.0f;
                    f32 t7 = mZoneIndoorEfcBlend;
                    mWeatherScript[0].setScriptEffectRate(t6 - t7);
                    mWeatherScript[0].setScriptSoundAddVolume(t0);
                    mWeatherScript[0].updateScript();
                    mWeatherScript[1].setScriptEffectRate(t6 - t7);
                    mWeatherScript[1].setScriptSoundAddVolume(t0);
                    mWeatherScript[1].updateScript();
                    mWeatherScript[2].setScriptEffectRate(t6 - t7);
                    mWeatherScript[2].setScriptSoundAddVolume(t0);
                    mWeatherScript[2].updateScript();
                    mWeatherScript[3].setScriptEffectRate(t6 - t7);
                    mWeatherScript[3].setScriptSoundAddVolume(t0);
                    mWeatherScript[3].updateScript();
                    cWeatherScript* p_snd_now = mpWeatherScriptSndNow;
                    if (p_snd_now != nullptr) {
                        f32 t13 = p_snd_now->mScriptIO.mRetSoundVolumeSub;
                        mWeatherSoundVolumeSub = t13;
                    }
                }
            } else {
                float t6 = 1.0f;
                f32 t7 = mZoneIndoorEfcBlend;
                mWeatherScript[0].setScriptEffectRate(t6 - t7);
                mWeatherScript[0].setScriptSoundAddVolume(0.0f);
                mWeatherScript[0].updateScript();
                mWeatherScript[1].setScriptEffectRate(t6 - t7);
                mWeatherScript[1].setScriptSoundAddVolume(0.0f);
                mWeatherScript[1].updateScript();
                mWeatherScript[2].setScriptEffectRate(t6 - t7);
                mWeatherScript[2].setScriptSoundAddVolume(0.0f);
                mWeatherScript[2].updateScript();
                mWeatherScript[3].setScriptEffectRate(t6 - t7);
                mWeatherScript[3].setScriptSoundAddVolume(0.0f);
                mWeatherScript[3].updateScript();
                cWeatherScript* p_snd_now = mpWeatherScriptSndNow;
                if (p_snd_now != nullptr) {
                    f32 t13 = p_snd_now->mScriptIO.mRetSoundVolumeSub;
                    mWeatherSoundVolumeSub = t13;
                }
            }
        }
    }
}

void sWeatherManager::updateLightParam() {
    sZone* t0 = sZone::mpInstance;
    if (t0 == nullptr) {
        return;
    }
    sCamera* t1 = sCamera::getInstance();
    uCamera* p_cam = static_cast<sCameraExt*>(t1)->getMainCamera();
    if (p_cam == nullptr) {
        return;
    }
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(p_cam) + 0);
    MtMatrix frame104(p_cam->getViewMat());
    f32 t4 = frame104.m[3].x;
    f32 t5 = frame104.m[3].y;
    f32 t6 = frame104.m[0].x;
    f32 t7 = frame104.m[0].y;
    f32 t8 = frame104.m[3].z;
    f32 t9 = frame104.m[0].z;
    float t10 = -0.0f;
    f32 t11 = frame104.m[1].x;
    f32 t12 = frame104.m[1].y;
    f32 t13 = frame104.m[1].z;
    f32 t14 = frame104.m[2].x;
    f32 t15 = frame104.m[2].y;
    f32 t16 = frame104.m[2].z;
    mLightAndFogZoneMultiListener.mCheckPos.x = -(((t4 * t6) + (t5 * t7)) + (t8 * t9));
    mLightAndFogZoneMultiListener.mCheckPos.y = -(((t4 * t11) + (t5 * t12)) + (t8 * t13));
    mLightAndFogZoneMultiListener.mCheckPos.z = -(((t4 * t14) + (t5 * t15)) + (t8 * t16));
    mLightAndFogZoneMultiListener.mCheckPos.pad_ = 0.0f;
    mLightAndFogZoneMultiListener.mIsLine = false;
    mLightAndFogZoneListener.resetHitParam();
    mLightAndFogZoneMultiListener.cZoneMultiListener::moveMultiListener(&mLightAndFogZoneMultiListener.mStack);
}

void sWeatherManager::updateWeatherParamBlend() {
    uSkyExt* p_sky = mpWeatherSky;
    if (p_sky != nullptr) {
        MtVector3 sun_color_light = p_sky->getSunScatteredColor(100.0f);
        MtVector3 sun_color_cloud = p_sky->getSunScatteredColor(600000.0f);
        MtVector3 sun_color_water = p_sky->getSunScatteredColor(200000.0f);
        MtVector3 sun_ambient_water = p_sky->getAmbientColor(200000.0f, 1.0f);
        MtVector3 sun_ambient_cloud = p_sky->getAmbientColor(200000.0f, 1.0f);
        setSunScatteredColorLight(sun_color_light);
        setSunScatteredColorCloud(sun_color_cloud);
        setSunScatteredColorWater(sun_color_water);
        setSunAmbientColorWater(sun_ambient_water);
        setSunAmbientColorCloud(sun_ambient_cloud);
        mCloudHeightOffset = p_sky->getHeightOffset();
    } else {
        mSunScatteredColorLight = MtVector3::One;
        mSunScatteredColorCloud = MtVector3::One;
        mSunScatteredColorWater = MtVector3::One;
        mSunAmbientColorCloud = MtVector3::One;
        mSunAmbientColorWater = MtVector3::One;
        mCloudHeightOffset = 20000.0f;
    }
    cWeatherParamInfo* p_old = mpWeatherParamOld;
    if (p_old == nullptr) {
        return;
    }
    cWeatherParamInfo* p_now = mpWeatherParamNow;
    if (p_now == nullptr) {
        return;
    }
    mWeatherParamResult.lerp(p_old->mWeatherParam, p_now->mWeatherParam, mWeatherBlend);
    updateWeatherParamMainLightBlend();
    updateWeatherParamSubLightBlend();
    updateWeatherParamHemiLightBlend();
    updateWeatherFogParamBlend();
}

sWeatherManager::WEATHER_PHASE sWeatherManager::getWeatherPhase() const {
    return static_cast<WEATHER_PHASE>(!(0.5f > mDayNightBlendRate));
}

void sWeatherManager::updateZoneIndoor() {
    if (sCamera::getInstance() != nullptr) {
        uCamera* p_camera = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
        if (p_camera != nullptr) {
            MtVector3 tgt_pos(p_camera->getTargetPos());
            MtVector3 cam_pos(p_camera->getCameraPos());
            MtVector3 sub = tgt_pos - cam_pos;
            f32 len = sub.length();
            MtVector3 center_pos;
            if (len <= 1.1920929e-07f) {
                center_pos = cam_pos;
            } else {
                MtVector3 vec = sub.normalizeFast();
                f32 add = MT_MIN(len, mZoneIndoorPosIsCameraToPl);
                center_pos = cam_pos + vec * add;
            }
            mZoneIndoorListenerScr.setMyPos(center_pos);
            mZoneIndoorListenerEfc.setMyPos(center_pos);
            mZoneIndoorListenerSnd.setMyPos(center_pos);
        }
    }
    mZoneIndoorEfcWeatherOff = false;
    mZoneIndoorLightIn = false;
    mZoneIndoorEfcEpvOff = false;
    mZoneIndoorWindCtrlOff = false;
    updateZoneIndoorLightBlendBefore(&mZoneIndoorInfiniteLightRate);
    updateZoneIndoorLightBlendBefore(&mZoneIndoorHemiLightRate);
    updateZoneIndoorLightBlendBefore(&mZoneIndoorHemiLightRevRate);
    updateZoneIndoorLightBlendBefore(&mZoneIndoorSubLightRate);
    mZoneIndoorListenerScr.moveMultiListener();
    mZoneIndoorListenerEfc.moveMultiListener();
    mZoneIndoorListenerSnd.moveMultiListener();
    f32 add_rate = 1.0f / mZoneIndoorBlendFrame * sMain::getInstance()->mDeltaTime;
    if (mZoneIndoorEfcWeatherOff) {
        mZoneIndoorEfcBlend = MinOver(1.0f, mZoneIndoorEfcBlend + add_rate);
    } else {
        mZoneIndoorEfcBlend = MaxOver(0.0f, mZoneIndoorEfcBlend - add_rate);
    }
    mZoneIsUseSkyColorFogOld = mZoneIsUseSkyColorFog;
    mZoneIsUseSkyColorFog = false;
    updateZoneIndoorLightBlendAfter(&mZoneIndoorInfiniteLightRate);
    updateZoneIndoorLightBlendAfter(&mZoneIndoorHemiLightRate);
    updateZoneIndoorLightBlendAfter(&mZoneIndoorHemiLightRevRate);
    updateZoneIndoorLightBlendAfter(&mZoneIndoorSubLightRate);
    updateZoneIndoorSoundChange();
}

void sWeatherManager::updateOption() {
    uScheduler* p_schdl = mpSkySchdl;
    if (p_schdl != nullptr) {
        if (mOptFlag.check(OPT_SKY_SPOT_OFF)) {
            if (mpSkySpotLight == nullptr) {
                cUnit* p_unit = updateOptionSubSkySchdlUnitOff(*p_schdl, uSkySpotLight::DTI, "SkySpotLight");
                mpSkySpotLight = static_cast<uSkySpotLight*>(p_unit);
            }
        }
        if (mOptFlag.check(OPT_SKY_INF_MAIN_OFF)) {
            if (mpSkyInfiniteLightMain == nullptr) {
                cUnit* p_unit = updateOptionSubSkySchdlUnitOff(*p_schdl, uSkyInfiniteLight::DTI, "Light-DMain-SPE");
                mpSkyInfiniteLightMain = static_cast<uSkyInfiniteLight*>(p_unit);
            }
        }
        if (mOptFlag.check(OPT_SKY_INF_SUB_OFF)) {
            if (mpSkyInfiniteLightSub == nullptr) {
                cUnit* p_unit = updateOptionSubSkySchdlUnitOff(*p_schdl, uSkyInfiniteLight::DTI, "Light_sub_SPE");
                mpSkyInfiniteLightSub = static_cast<uSkyInfiniteLight*>(p_unit);
            }
        }
        if (mOptFlag.check(OPT_SKY_SHADOW_OFF)) {
            if (mpSkyStableShadow == nullptr) {
                cUnit* p_unit = updateOptionSubSkySchdlUnitOff(*p_schdl, uSkyStableShadow::DTI, "SkyStableShadow");
                mpSkyStableShadow = static_cast<uSkyStableShadow*>(p_unit);
            }
        }
    }
    if (mOptFlag.check(OPT_SKY_CLOUD_OFF)) {
        for (s32 i = static_cast<s32>(mSkyClouds.length()) - 1; i >= 0; i--) {
            uSkyCloudModel* p_cloud = mSkyClouds[i];
            p_cloud->setDraw(false);
        }
    }
}

u32 sWeatherManager::getWeatherTime() const {
    return mWeatherTime;
}

void sWeatherManager::updateSkyParamNextWeather() {
    if (mbSyncGameWeather) {
        mReqWeatherID = sGame::getInstance()->getWeatherID();
        mReqWeatherRate = 0.0f;
    }
    const cCustomWeatherParam* p_custom = getActCustomWeather(CUSTOM_WEATHER_FLAG_ID);
    if (p_custom != nullptr) {
        mReqWeatherID = p_custom->getCustomWeatherID();
        mReqWeatherRate = 0.0f;
    }
    if (getWeatherParamInfo(mReqWeatherID) == nullptr) {
        s32 req_id = 1;
        rWeatherParamInfoTbl* p_res = mpWeatherParamInfoTbl.getResPtr();
        if (p_res != nullptr) {
            if (p_res->getDataNum() > 0) {
                cWeatherParamInfo* p_data = p_res->getData(0);
                if (p_data != nullptr) {
                    req_id = p_data->mWeatherID;
                }
            }
        }
        mReqWeatherID = req_id;
    }
    if (mReqWeatherID != mWeatherID) {
        f32 blend = mReqWeatherRate;
        if (mWeatherID == -1) {
            blend = 1.0f;
        }
        setWeatherID(mReqWeatherID, blend);
    }
}

__attribute__((weak)) void sWeatherManager::updateWaterReflectionRate() {
    DDON_STUB("sWeatherManager::updateWaterReflectionRate")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::updateEffectColorParam() {
    DDON_STUB("sWeatherManager::updateEffectColorParam")
    /* stub */
}

void sWeatherManager::updateSkyParamEnvMap() {
    if (sEnvMapManager::getInstance() == nullptr) {
        return;
    }
    f32 rate = getDayNightBlendRate();
    rWeatherStageInfo* p_info = mpWeatherStageInfo.getResPtr();
    if (p_info == nullptr) {
        return;
    }
    for (u32 i = 0; i < sEnvMapManager::ENVMAP_MAX_NUM; ++i) {
        sEnvMapManager::cManageEnvMapBase* p_env = sEnvMapManager::getInstance()->mapManagedEnvMap[i];
        if (p_env == nullptr) {
            continue;
        }
        sEnvMapManager::cManageEnvMapField* p_env_unit = static_cast<sEnvMapManager::cManageEnvMapField*>(p_env->cast(sEnvMapManager::cManageEnvMapField::DTI));
        if (p_env_unit == nullptr) {
            continue;
        }
        MtVector3& base_color = p_info->mEnvMapBaseColor[i];
        MtVector3 color = base_color * p_info->mEnvMapBlendColorScale[i];
        MtVector4 color_blend(color.x, color.y, color.z, rate);
        p_env_unit->mBlendColor = color_blend;
        f32 scale = getEnvMapBaseScale(mpWeatherParamNow, i);
        f32 scale_old = getEnvMapBaseScale(mpWeatherParamOld, i);
        p_env_unit->mBaseBlendColor = base_color * nDDOMath::lerp(scale_old, scale, mWeatherBlend);
    }
}

void sWeatherManager::setWeatherID(s32 weatherID, f32 blend) {
    if (!isEnableWeatherIDOnStage(weatherID)) {
        weatherID = 1;
    }
    mWeatherIDOld = mWeatherID;
    mWeatherID = weatherID;
    mWeatherBlend = blend;
    updateWeatherParamNowOld();
    mWeatherChangeFrame = mpWeatherInfoNow->mToFrame;
    bool flash = blend > 0.5f;
    changeWeatherScript(flash);
}

s32 sWeatherManager::getWeatherMoonAge() const {
    return mWeatherMoonAge;
}

f32 sWeatherManager::getWeatherMoonColorRate() const {
    return mWeatherParamResult.mMoonLRate;
}

void sWeatherManager::setWeatherMoonEnable(bool b) {
    if (mpWeatherSky == nullptr) {
        return;
    }
    mpWeatherSky->mMoonEnable = b;
}

void sWeatherManager::setSyncGame(bool sync) {
    mbSyncGameTime = sync;
    mbSyncGameWeather = sync;
    mbSyncGameMoonAge = sync;
}

void sWeatherManager::setupEnvMapTexture() {
    if (mpWeatherSky != nullptr) {
        if (mpWeatherSky->mpResource != nullptr) {
            goto region_86fd4d;
        }
    }
    if (mEnvMapSkyForce) {
        goto region_86fd4d;
    } else {
        ARC_SEARCHID t4 = rArchiveListArray::convSearchId("RES_ID_ENV_RTEX0");
        if ((sEnvMapManager::mpInstance) != nullptr) {
            sArchiveManager* t5 = sArchiveManager::getInstance();
            cResource* v6_3 = t5->createRes(rArchiveListArray::convTagId("weather"), t4, 1u, false);
            if (v6_3 != nullptr) {
                if ((sEnvMapManager::mpInstance)->mapManagedEnvMap[0] != nullptr) {
                    (sEnvMapManager::mpInstance)->mapManagedEnvMap[0]->sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture(static_cast<rRenderTargetTexture*>(v6_3));
                }
                v6_3->release();
            }
        }
    }
    ARC_SEARCHID t6;
    t6 = rArchiveListArray::convSearchId("RES_ID_ENV_RTEX4");
    if ((sEnvMapManager::mpInstance) != nullptr) {
        sArchiveManager* t7 = sArchiveManager::getInstance();
        cResource* v8_3 = t7->createRes(rArchiveListArray::convTagId("weather"), t6, 1u, false);
        if (v8_3 != nullptr) {
            if ((sEnvMapManager::mpInstance)->mapManagedEnvMap[1] != nullptr) {
                (sEnvMapManager::mpInstance)->mapManagedEnvMap[1]->sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture(static_cast<rRenderTargetTexture*>(v8_3));
            }
            v8_3->release();
        }
    }
    const char* v10_5;
    v10_5 = "RES_ID_ENV_DUNGENON_TEX";
    goto region_86fef6;
    region_86fd4d:;
    ARC_SEARCHID t0;
    t0 = rArchiveListArray::convSearchId("RES_ID_ENV_RTEX0");
    if ((sEnvMapManager::mpInstance) != nullptr) {
        sArchiveManager* t1 = sArchiveManager::getInstance();
        cResource* v2_3 = t1->createRes(rArchiveListArray::convTagId("weather"), t0, 1u, false);
        if (v2_3 != nullptr) {
            if ((sEnvMapManager::mpInstance)->mapManagedEnvMap[0] != nullptr) {
                (sEnvMapManager::mpInstance)->mapManagedEnvMap[0]->sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture(static_cast<rRenderTargetTexture*>(v2_3));
            }
            v2_3->release();
        }
    }
    ARC_SEARCHID t2;
    t2 = rArchiveListArray::convSearchId("RES_ID_ENV_RTEX4");
    if ((sEnvMapManager::mpInstance) != nullptr) {
        sArchiveManager* t3 = sArchiveManager::getInstance();
        cResource* v4_3 = t3->createRes(rArchiveListArray::convTagId("weather"), t2, 1u, false);
        if (v4_3 != nullptr) {
            if ((sEnvMapManager::mpInstance)->mapManagedEnvMap[1] != nullptr) {
                (sEnvMapManager::mpInstance)->mapManagedEnvMap[1]->sEnvMapManager::cManageEnvMapBase::setRenderTargetTexture(static_cast<rRenderTargetTexture*>(v4_3));
            }
            v4_3->release();
        }
    }
    v10_5 = "RES_ID_ENV_TEX0";
    region_86fef6:;
    ARC_SEARCHID t8 = rArchiveListArray::convSearchId(v10_5);
    if ((sEnvMapManager::mpInstance) != nullptr) {
        sArchiveManager* t9 = sArchiveManager::getInstance();
        cResource* v11_3 = t9->createRes(rArchiveListArray::convTagId("weather"), t8, 1u, false);
        if (v11_3 != nullptr) {
            if ((sEnvMapManager::mpInstance)->mapManagedEnvMap[0] != nullptr) {
                (sEnvMapManager::mpInstance)->mapManagedEnvMap[0]->sEnvMapManager::cManageEnvMapBase::setTexture(static_cast<rTexture*>(v11_3));
            }
            v11_3->release();
        }
    }
    ARC_SEARCHID t10 = rArchiveListArray::convSearchId("RES_ID_ENV_TEX4");
    if ((sEnvMapManager::mpInstance) != nullptr) {
        sArchiveManager* t11 = sArchiveManager::getInstance();
        cResource* v13_3 = t11->createRes(rArchiveListArray::convTagId("weather"), t10, 1u, false);
        if (v13_3 == nullptr) {
            return;
        } else {
            if ((sEnvMapManager::mpInstance)->mapManagedEnvMap[1] != nullptr) {
                (sEnvMapManager::mpInstance)->mapManagedEnvMap[1]->sEnvMapManager::cManageEnvMapBase::setTexture(static_cast<rTexture*>(v13_3));
            }
            v13_3->release();
            return;
        }
    } else {
        return;
    }
}

bool sWeatherManager::isEnableSky() const {
    if (mpWeatherSky != nullptr) {
        return mpWeatherSky->mpResource != nullptr;
    } else {
        return false;
    }
}

void sWeatherManager::releaseEnvMapTexture() {
    if (sEnvMapManager::getInstance() != nullptr) {
        for (u32 i = 0; i < sEnvMapManager::ENVMAP_MAX_NUM; i++) {
            sEnvMapManager::cManageEnvMapBase* pEnvMap = sEnvMapManager::getInstance()->mapManagedEnvMap[i];
            if (pEnvMap != nullptr) {
                pEnvMap->setTexture(nullptr);
            }
        }
    }
    if (sEnvMapManager::getInstance() != nullptr) {
        for (u32 i = 0; i < sEnvMapManager::ENVMAP_MAX_NUM; i++) {
            sEnvMapManager::cManageEnvMapBase* pEnvMap = sEnvMapManager::getInstance()->mapManagedEnvMap[i];
            if (pEnvMap != nullptr) {
                pEnvMap->setRenderTargetTexture(nullptr);
            }
        }
    }
}

void sWeatherManager::setEnvMapSkyForce(bool on) {
    mEnvMapSkyForce = on;
}

void sWeatherManager::releaseWeatherInfoTbl() {
    mpWeatherInfoTbl.setPtr(static_cast<rWeatherInfoTbl*>(nullptr));
    mpWeatherInfoNow = &WeatherInfoNone;
    mpWeatherInfomOld = mpWeatherInfoNow;
    mWeatherScript[0].endScript();
    mWeatherScript[1].endScript();
    mWeatherScript[2].endScript();
    mWeatherScript[3].endScript();
}

void sWeatherManager::releaseWeatherParamInfoTbl() {
    mpWeatherParamInfoTbl = nullptr;
    mpWeatherParamNow = mpWeatherParamOld = &::elf_WeatherParamInfoNone_25a6510;
}

void sWeatherManager::releaseWeatherStageInfo() {
    mpWeatherStageInfo.setPtr(static_cast<rWeatherStageInfo*>(nullptr));
}

void sWeatherManager::releaseWeatherParamEfcInfo() {
    mpWeatherParamEfcInfo = nullptr;
    mpWeatherParamEfcNow = mpWeatherParamEfcOld = &::elf_WeatherParamEfcInfoNone_25a6630;
}

void sWeatherManager::releaseWeatherEffectParam() {
    mpWeatherEffectParam.setPtr(static_cast<rWeatherEffectParam*>(nullptr));
}

void sWeatherManager::setGrassFadeDistanceStage(f32 begin, f32 end) {
    mGrassReqFadeDistanceStage = true;
    mGrassFadeBeginDistanceStage = begin;
    mGrassFadeEndDistancStage = end;
}

void sWeatherManager::reqWeatherIDFix(u32 id) {
    if (mpWeatherParamInfoTbl.mpPtr != nullptr) {
        mReqWeatherID = static_cast<s32>((mpWeatherParamInfoTbl.mpPtr->getDataNum() == 0) ? 1u : id);
    } else {
        mReqWeatherID = 1;
    }
    mReqWeatherRate = 1.0f;
}

void sWeatherManager::setLightZoneRes(rZone* resource) {
    mpLightAndFogZone.setPtr(resource);
}

void sWeatherManager::releaseLightZoneRes() {
    mpLightAndFogZone.setPtr(static_cast<rZone*>(nullptr));
}

u32 sWeatherManager::addLightZoneRes(rZone* pZone, const MtVector3& pos) {
    return mLightAndFogZoneMultiListener.mStack.addZone(pZone, pos);
}

void sWeatherManager::eraseLightZoneRes(u32 handle) {
    mLightAndFogZoneMultiListener.mStack.releaseZone(handle);
}

s32 sWeatherManager::getCustomDayNightLightID() const {
    return static_cast<const cZoneListenerLight&>(mLightAndFogZoneListener).getHitZoneID(1u);
}

s32 sWeatherManager::getCustomDayNightColorFogID() const {
    return static_cast<const cZoneListenerLight&>(mLightAndFogZoneListener).getHitZoneID(2u);
}

const cDayNightLightParam& sWeatherManager::getCustomDayNightLight() const {
    return mLightAndFogZoneListener.mDayNightLightParam;
}

const cDayNightColorFogParam& sWeatherManager::getCustomDayNightColorFog() const {
    return mLightAndFogZoneListener.mDayNightColorFogParam;
}

void sWeatherManager::setWeatherTimefromHMS(u32 hour, u32 min, u32 sec) {
    mIsReqWeatherTime = true;
    mReqWeatherTime = ((hour * 0x36EE80u) + (min * 60000u)) + (sec * 1000u);
}

u32 sWeatherManager::getWeatherTimeHour() const {
    return ((mWeatherTime / 1000u) % 0x15180u) / 3600u;
}

void sWeatherManager::setGrassWindOff(bool b) {
    mGrassWindOff = b;
}

MtVector3 sWeatherManager::getGrassWindDirection() const {
    if (!mOnEvent) {
        if (mOnQuestWeather) {
            if (mBlendWeather.mCustomFlag.check(9u)) {
                return mBlendWeather.mCustomGrassWindDir;
            }
        }
    } else {
        if (mBlendWeather.mCustomFlag.check(9u)) {
            return mBlendWeather.mCustomGrassWindDir;
        }
    }
    return mGrassWindDirection;
}

f32 sWeatherManager::getGrassWindAmp() const {
    return mGrassWindAmp * 170.0f;
}

f32 sWeatherManager::getGrassWindFreq() const {
    return mGrassWindFreq * 0.1f;
}

f32 sWeatherManager::getGrassWindPhase() const {
    return mGrassWindPhase * 3.5f;
}

f32 sWeatherManager::getEffectColorUpdateTime() const {
    return mEffectColorUpdateTime;
}

void sWeatherManager::setEffectColorUpdateTime(f32 val) {
    mEffectColorUpdateTime = val;
}

const MtColor& sWeatherManager::getEffectColor(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].mEfcColorParam.Color;
}

f32 sWeatherManager::getEffectColorBlend(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getColorBlend();
}

f32 sWeatherManager::getEffectIntensity(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getIntensity();
}

f32 sWeatherManager::getEffectIntensityBlend(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getIntensityBlend();
}

f32 sWeatherManager::getEffectEnvMapPowerScale(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getEnvMapPowerScale();
}

const MtColor& sWeatherManager::getEffectShadowColor(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].mEfcColorParam.ShadowColor;
}

f32 sWeatherManager::getEffectShadowColorBlend(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getShadowColorBlend();
}

f32 sWeatherManager::getEffectShadowIntensity(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getShadowIntensity();
}

f32 sWeatherManager::getEffectShadowIntensityBlend(u32 correctType) const {
    return mEffectColorParam[(correctType <= 6u) ? correctType : 0u].getShadowIntensityBlend();
}

f32 sWeatherManager::getWeatherSoundVolume() const {
    return mWeatherSoundVolumeSub;
}

void sWeatherManager::resetWeather() {
    mWeatherID = -1;
}

bool sWeatherManager::isEnableWeather() const {
    return mWeatherSetupRno > 2u;
}

void sWeatherManager::loadWeatherInfoTbl() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("weather");
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_TBL"), 1u, false);
    mpWeatherInfoTbl.setPtr(static_cast<rWeatherInfoTbl*>(t2));
    if (t2 != nullptr) {
        t2->release();
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("weather");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_PRM"), 1u, false);
        mpWeatherInfoParam.setPtr(static_cast<rFreeF32Tbl*>(t5));
        if (t5 != nullptr) {
            t5->release();
        }
        mpWeatherInfoNow = &WeatherInfoNone;
        mpWeatherInfomOld = mpWeatherInfoNow;
    } else {
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("weather");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_PRM"), 1u, false);
        mpWeatherInfoParam.setPtr(static_cast<rFreeF32Tbl*>(t5));
        if (t5 != nullptr) {
            t5->release();
        }
        mpWeatherInfoNow = &WeatherInfoNone;
        mpWeatherInfomOld = mpWeatherInfoNow;
    }
}

void sWeatherManager::setWeatherParamInfoTbl(rWeatherParamInfoTbl* pRes) {
    mpWeatherParamInfoTbl = pRes;
    mpWeatherParamNow = mpWeatherParamOld = &::elf_WeatherParamInfoNone_25a6510;
}

f32 sWeatherManager::isDisableSun() const {
    if (!mOnEvent) {
        if (mOnQuestWeather && mBlendWeather.mCustomFlag.check(11u)) {
            return 1.0f;
        }
        return 0.0f;
    } else {
        if (!mBlendWeather.mCustomFlag.check(11u)) {
            return 0.0f;
        } else {
            return 1.0f;
        }
    }
}

void sWeatherManager::setWeatherStageInfo(rWeatherStageInfo* pRes) {
    mpWeatherStageInfo.setPtr(pRes);
}

void sWeatherManager::setWeatherParamEfcInfo(rWeatherParamEfcInfo* pRes) {
    mpWeatherParamEfcInfo = pRes;
    mpWeatherParamEfcNow = mpWeatherParamEfcOld = &::elf_WeatherParamEfcInfoNone_25a6630;
}

void sWeatherManager::setWeatherEffectParam(rWeatherEffectParam* pRes) {
    mpWeatherEffectParam.setPtr(pRes);
}

void sWeatherManager::setupWeatherStageUnit() {
    clearWeatherStageUnit();
    rWeatherStageInfo* p_wst_info = mpWeatherStageInfo.getResPtr();
    if (p_wst_info != nullptr) {
        uSkyExt* p_sky = createSkyUnit(p_wst_info->getSkyRes(), 1, 256, 256);
        mpWeatherSky = p_sky;
        loadResStageWeatherSkyStar(p_wst_info, p_sky);
        if (p_sky != nullptr) {
            p_sky->onMoon();
        }
        {
            uSkyExt* p_sky = createSkyUnit(p_wst_info->getRefSkyRes(), 18, 128, 128);
            mpWeatherRefSky = p_sky;
        }
        mpStarModel = createStageWeatherModel(p_wst_info->getStarModel());
        mpSkySchdl = createLightScheduler(p_wst_info->getModelScheduler());
    }
    mGrassWindDirection = ::elf_WindDefDirection_25a63e0;
    mGrassWindAmp = 1.0f;
    mGrassWindFreq = 1.0f;
    mGrassWindPhase = 1.0f;
    createGrassWind();
    setupEnvMapTexture();
    initWeatherCloud();
    initLightZoneRes();
    initZoneIndoorRes();
    initZoneIndoorParam();
    mWeatherParamResult.setupDefault();
    mFogParamBlend.resetParam();
    setWeatherID(mWeatherID, 1.0f);
    updateSkyStar();
    mWeatherSetupRno = 0;
    for (u32 i = 0; i < 4; i++) {
        mWeatherScript[i].setScriptMoveEnable(true);
    }
}

void sWeatherManager::loadResStageWeatherSkyStar(rWeatherStageInfo* pStInfo, uSkyExt* pSky) {
    if (pStInfo == nullptr) {
        return;
    }
    if (pSky == nullptr) {
        return;
    }
    rTexture* p_tex = pStInfo->mpStarTex.mpPtr;
    if (p_tex == nullptr) {
        return;
    }
    rStarCatalog* p_catalog = pStInfo->mpStarCatalog.mpPtr;
    if (p_catalog == nullptr) {
        return;
    }
    pSky->setStarTexture(p_tex);
    pSky->setStarIntensity(30.0f);
    pSky->setStarSize(pStInfo->mStarSize);
    pSky->setStarCount(3000u);
    pSky->setStarrySkyIntensity(pStInfo->mStarrySkyIntensity);
    pSky->setStarTwinkleAmplitude(pStInfo->mStarTwinkleAmplitude);
    pSky->setStarCatalog(p_catalog);
}

void sWeatherManager::initWeatherCloud() {
    clearWeatherCloud();
    rWeatherParamInfoTbl* p_info = mpWeatherParamInfoTbl.getResPtr();
    if (p_info != nullptr) {
        u32 num = p_info->getDataNum();
        for (u32 i = 0; i < num; i++) {
            cWeatherParamInfo* p_w_prm_info = p_info->getData(i);
            initWeatherCloudSub(p_w_prm_info);
        }
    }
}

bool sWeatherManager::isWeatherAttrFlag(u32 attr) {
    if (this->mpWeatherInfoNow != nullptr) {
        return this->mpWeatherInfoNow->mWeatherAttrFlag.check(attr);
    }
    return false;
}

__attribute__((weak)) void sWeatherManager::updateWeatherParamNowOld() {
    DDON_STUB("sWeatherManager::updateWeatherParamNowOld")
    /* stub */
}

void sWeatherManager::changeWeatherScript(bool flash) {
    cWeatherScript* p_efc_now = mpWeatherScriptEfcOld;
    if (p_efc_now != nullptr) {
        cWeatherScript* p_efc_old = mpWeatherScriptEfcNow;
        if (p_efc_old == nullptr) {
            cWeatherScript* p_snd_now = mpWeatherScriptSndOld;
            if (p_snd_now != nullptr) {
                cWeatherScript* p_snd_old = mpWeatherScriptSndNow;
                if (p_snd_old == nullptr) {
                    mWeatherScript[0].releaseScript();
                    mWeatherScript[0].initScript();
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                    mWeatherScript[2].releaseScript();
                    mWeatherScript[2].initScript();
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                    if (flash) {
                        mWeatherScript[1].endScript();
                        mWeatherScript[0].reqStepScript(2u);
                        mpWeatherScriptEfcNow = &mWeatherScript[0];
                        mpWeatherScriptEfcOld = &mWeatherScript[1];
                        if (mZoneIndoorSoundReqNo == 0) {
                            mWeatherScript[3].endScript();
                            mWeatherScript[2].reqStepScript(2u);
                        }
                    } else {
                        mWeatherScript[1].reqStepScript(3u);
                        mWeatherScript[0].reqStepScript(1u);
                        mpWeatherScriptEfcNow = &mWeatherScript[0];
                        mpWeatherScriptEfcOld = &mWeatherScript[1];
                        if (mZoneIndoorSoundReqNo == 0) {
                            mWeatherScript[3].reqStepScript(3u);
                            mWeatherScript[2].reqStepScript(1u);
                        }
                    }
                    mpWeatherScriptSndNow = &mWeatherScript[2];
                    mpWeatherScriptSndOld = &mWeatherScript[3];
                } else {
                    mWeatherScript[0].releaseScript();
                    mWeatherScript[0].initScript();
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                    mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                    p_snd_now->releaseScript();
                    p_snd_now->initScript();
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                    if (flash) {
                        mWeatherScript[1].endScript();
                        mWeatherScript[0].reqStepScript(2u);
                        mpWeatherScriptEfcNow = &mWeatherScript[0];
                        mpWeatherScriptEfcOld = &mWeatherScript[1];
                        if (mZoneIndoorSoundReqNo == 0) {
                            p_snd_old->endScript();
                            p_snd_now->reqStepScript(2u);
                        }
                    } else {
                        mWeatherScript[1].reqStepScript(3u);
                        mWeatherScript[0].reqStepScript(1u);
                        mpWeatherScriptEfcNow = &mWeatherScript[0];
                        mpWeatherScriptEfcOld = &mWeatherScript[1];
                        if (mZoneIndoorSoundReqNo == 0) {
                            p_snd_old->reqStepScript(3u);
                            p_snd_now->reqStepScript(1u);
                        }
                    }
                    mpWeatherScriptSndNow = p_snd_now;
                    mpWeatherScriptSndOld = p_snd_old;
                }
            } else {
                mWeatherScript[0].releaseScript();
                mWeatherScript[0].initScript();
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                mWeatherScript[2].releaseScript();
                mWeatherScript[2].initScript();
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                if (flash) {
                    mWeatherScript[1].endScript();
                    mWeatherScript[0].reqStepScript(2u);
                    mpWeatherScriptEfcNow = &mWeatherScript[0];
                    mpWeatherScriptEfcOld = &mWeatherScript[1];
                    if (mZoneIndoorSoundReqNo == 0) {
                        mWeatherScript[3].endScript();
                        mWeatherScript[2].reqStepScript(2u);
                    }
                } else {
                    mWeatherScript[1].reqStepScript(3u);
                    mWeatherScript[0].reqStepScript(1u);
                    mpWeatherScriptEfcNow = &mWeatherScript[0];
                    mpWeatherScriptEfcOld = &mWeatherScript[1];
                    if (mZoneIndoorSoundReqNo == 0) {
                        mWeatherScript[3].reqStepScript(3u);
                        mWeatherScript[2].reqStepScript(1u);
                    }
                }
                mpWeatherScriptSndNow = &mWeatherScript[2];
                mpWeatherScriptSndOld = &mWeatherScript[3];
            }
        } else {
            cWeatherScript* p_snd_now = mpWeatherScriptSndOld;
            if (p_snd_now != nullptr) {
                cWeatherScript* p_snd_old = mpWeatherScriptSndNow;
                if (p_snd_old == nullptr) {
                    p_efc_now->releaseScript();
                    p_efc_now->initScript();
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                    mWeatherScript[2].releaseScript();
                    mWeatherScript[2].initScript();
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                    mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                    if (flash) {
                        p_efc_old->endScript();
                        p_efc_now->reqStepScript(2u);
                        mpWeatherScriptEfcNow = p_efc_now;
                        mpWeatherScriptEfcOld = p_efc_old;
                        if (mZoneIndoorSoundReqNo == 0) {
                            mWeatherScript[3].endScript();
                            mWeatherScript[2].reqStepScript(2u);
                        }
                    } else {
                        p_efc_old->reqStepScript(3u);
                        p_efc_now->reqStepScript(1u);
                        mpWeatherScriptEfcNow = p_efc_now;
                        mpWeatherScriptEfcOld = p_efc_old;
                        if (mZoneIndoorSoundReqNo == 0) {
                            mWeatherScript[3].reqStepScript(3u);
                            mWeatherScript[2].reqStepScript(1u);
                        }
                    }
                    mpWeatherScriptSndNow = &mWeatherScript[2];
                    mpWeatherScriptSndOld = &mWeatherScript[3];
                } else {
                    p_efc_now->releaseScript();
                    p_efc_now->initScript();
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                    p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                    p_snd_now->releaseScript();
                    p_snd_now->initScript();
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                    p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                    if (flash) {
                        p_efc_old->endScript();
                        p_efc_now->reqStepScript(2u);
                        mpWeatherScriptEfcNow = p_efc_now;
                        mpWeatherScriptEfcOld = p_efc_old;
                        if (mZoneIndoorSoundReqNo == 0) {
                            p_snd_old->endScript();
                            p_snd_now->reqStepScript(2u);
                        }
                    } else {
                        p_efc_old->reqStepScript(3u);
                        p_efc_now->reqStepScript(1u);
                        mpWeatherScriptEfcNow = p_efc_now;
                        mpWeatherScriptEfcOld = p_efc_old;
                        if (mZoneIndoorSoundReqNo == 0) {
                            p_snd_old->reqStepScript(3u);
                            p_snd_now->reqStepScript(1u);
                        }
                    }
                    mpWeatherScriptSndNow = p_snd_now;
                    mpWeatherScriptSndOld = p_snd_old;
                }
            } else {
                p_efc_now->releaseScript();
                p_efc_now->initScript();
                p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                p_efc_now->setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                mWeatherScript[2].releaseScript();
                mWeatherScript[2].initScript();
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                if (flash) {
                    p_efc_old->endScript();
                    p_efc_now->reqStepScript(2u);
                    mpWeatherScriptEfcNow = p_efc_now;
                    mpWeatherScriptEfcOld = p_efc_old;
                    if (mZoneIndoorSoundReqNo == 0) {
                        mWeatherScript[3].endScript();
                        mWeatherScript[2].reqStepScript(2u);
                    }
                } else {
                    p_efc_old->reqStepScript(3u);
                    p_efc_now->reqStepScript(1u);
                    mpWeatherScriptEfcNow = p_efc_now;
                    mpWeatherScriptEfcOld = p_efc_old;
                    if (mZoneIndoorSoundReqNo == 0) {
                        mWeatherScript[3].reqStepScript(3u);
                        mWeatherScript[2].reqStepScript(1u);
                    }
                }
                mpWeatherScriptSndNow = &mWeatherScript[2];
                mpWeatherScriptSndOld = &mWeatherScript[3];
            }
        }
    } else {
        cWeatherScript* p_snd_now = mpWeatherScriptSndOld;
        if (p_snd_now != nullptr) {
            cWeatherScript* p_snd_old = mpWeatherScriptSndNow;
            if (p_snd_old == nullptr) {
                mWeatherScript[0].releaseScript();
                mWeatherScript[0].initScript();
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                mWeatherScript[2].releaseScript();
                mWeatherScript[2].initScript();
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                if (flash) {
                    mWeatherScript[1].endScript();
                    mWeatherScript[0].reqStepScript(2u);
                    mpWeatherScriptEfcNow = &mWeatherScript[0];
                    mpWeatherScriptEfcOld = &mWeatherScript[1];
                    if (mZoneIndoorSoundReqNo == 0) {
                        mWeatherScript[3].endScript();
                        mWeatherScript[2].reqStepScript(2u);
                    }
                } else {
                    mWeatherScript[1].reqStepScript(3u);
                    mWeatherScript[0].reqStepScript(1u);
                    mpWeatherScriptEfcNow = &mWeatherScript[0];
                    mpWeatherScriptEfcOld = &mWeatherScript[1];
                    if (mZoneIndoorSoundReqNo == 0) {
                        mWeatherScript[3].reqStepScript(3u);
                        mWeatherScript[2].reqStepScript(1u);
                    }
                }
                mpWeatherScriptSndNow = &mWeatherScript[2];
                mpWeatherScriptSndOld = &mWeatherScript[3];
            } else {
                mWeatherScript[0].releaseScript();
                mWeatherScript[0].initScript();
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
                mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
                p_snd_now->releaseScript();
                p_snd_now->initScript();
                p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
                p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
                p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
                p_snd_now->setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
                if (flash) {
                    mWeatherScript[1].endScript();
                    mWeatherScript[0].reqStepScript(2u);
                    mpWeatherScriptEfcNow = &mWeatherScript[0];
                    mpWeatherScriptEfcOld = &mWeatherScript[1];
                    if (mZoneIndoorSoundReqNo == 0) {
                        p_snd_old->endScript();
                        p_snd_now->reqStepScript(2u);
                    }
                } else {
                    mWeatherScript[1].reqStepScript(3u);
                    mWeatherScript[0].reqStepScript(1u);
                    mpWeatherScriptEfcNow = &mWeatherScript[0];
                    mpWeatherScriptEfcOld = &mWeatherScript[1];
                    if (mZoneIndoorSoundReqNo == 0) {
                        p_snd_old->reqStepScript(3u);
                        p_snd_now->reqStepScript(1u);
                    }
                }
                mpWeatherScriptSndNow = p_snd_now;
                mpWeatherScriptSndOld = p_snd_old;
            }
        } else {
            mWeatherScript[0].releaseScript();
            mWeatherScript[0].initScript();
            mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[0], 0u);
            mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[1], 1u);
            mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[2], 2u);
            mWeatherScript[0].setupScript(mpWeatherInfoNow->mScriptsEfc.mScripts.elems[3], 3u);
            mWeatherScript[2].releaseScript();
            mWeatherScript[2].initScript();
            mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[0], 0u);
            mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[1], 1u);
            mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[2], 2u);
            mWeatherScript[2].setupScript(mpWeatherInfoNow->mScriptsSound.mScripts.elems[3], 3u);
            if (flash) {
                mWeatherScript[1].endScript();
                mWeatherScript[0].reqStepScript(2u);
                mpWeatherScriptEfcNow = &mWeatherScript[0];
                mpWeatherScriptEfcOld = &mWeatherScript[1];
                if (mZoneIndoorSoundReqNo == 0) {
                    mWeatherScript[3].endScript();
                    mWeatherScript[2].reqStepScript(2u);
                }
            } else {
                mWeatherScript[1].reqStepScript(3u);
                mWeatherScript[0].reqStepScript(1u);
                mpWeatherScriptEfcNow = &mWeatherScript[0];
                mpWeatherScriptEfcOld = &mWeatherScript[1];
                if (mZoneIndoorSoundReqNo == 0) {
                    mWeatherScript[3].reqStepScript(3u);
                    mWeatherScript[2].reqStepScript(1u);
                }
            }
            mpWeatherScriptSndNow = &mWeatherScript[2];
            mpWeatherScriptSndOld = &mWeatherScript[3];
        }
    }
}

void sWeatherManager::updateWeatherParamHemiLightBlend() {
    MtVector3 now_day_color(0.039f, 0.1118f, 0.221f);
    MtVector3 now_day_rev_color(0.09f, 0.108f, 0.11f);
    MtVector3 old_day_color(0.039f, 0.1118f, 0.221f);
    MtVector3 old_day_rev_color(0.09f, 0.108f, 0.11f);
    cWeatherParamInfo* p_now = mpWeatherParamNow;
    if (p_now != nullptr) {
        now_day_color = p_now->mLightHemiDayColor;
        now_day_rev_color = p_now->mLightHemiDayRevColor;
    }
    cWeatherParamInfo* p_old = mpWeatherParamOld;
    if (p_old != nullptr) {
        old_day_color = p_old->mLightHemiDayColor;
        old_day_rev_color = p_old->mLightHemiDayRevColor;
    }
    MtVector3 day_color = MtVector3::lerp(old_day_color, now_day_color, mWeatherBlend);
    mHemiLightDayColorBlend = day_color;
    MtVector3 day_rev_color = MtVector3::lerp(old_day_rev_color, now_day_rev_color, mWeatherBlend);
    mHemiLightDayRevColorBlend = day_rev_color;
    rFreeF32Tbl* p_info = mpWeatherInfoParam.getResPtr();
    if (p_info != nullptr) {
        u32 type = 2;
        if (!mZoneIndoorLightIn) {
            if (isWeatherMoonAgeNew()) {
                type = 0;
            }
            if (isWeatherMoonAgeFullMoon()) {
                type = 1;
            }
        }
        if (mOldWeatherMoonAgeType != type) {
            mHemiMoonAgeBlend = 0.0f;
            mOldWeatherMoonAgeType = type;
        }
        f32 moon_rate = p_info->getTagF32("MOON_HEMI_MOON_OTHER", 0.0f);
        if (!mZoneIndoorLightIn) {
            if (isWeatherMoonAgeNew()) {
                moon_rate = p_info->getTagF32("MOON_HEMI_RATE_NEW", 0.0f);
            } else if (isWeatherMoonAgeFullMoon()) {
                moon_rate = p_info->getTagF32("MOON_HEMI_RATE_FULL", 0.0f);
            } else {
                moon_rate = p_info->getTagF32("MOON_HEMI_RATE_OTHER", 0.0f);
            }
        } else {
            moon_rate = p_info->getTagF32("MOON_HEMI_RATE_OTHER", 0.0f);
        }
        f32 chg_spd = 1.0f / mHemiMoonAgeChgFrame;
        f32 rate = mHemiMoonAgeBlend;
        if (rate < 1.0f) {
            moon_rate = MtMath::lerp(mHemiMoonAgeRate, moon_rate, rate);
            rate += chg_spd * sMain::getInstance()->mDeltaTime;
            mHemiMoonAgeBlend = rate;
        }
        mHemiMoonAgeRate = moon_rate;
        mOldWeatherMoonAgeType = type;
    }
}

void sWeatherManager::updateWeatherFogParamBlend() {
    const cCustomWeatherParam* p_custom = getActCustomWeather(CUSTOM_WEATHER_FLAG_FOG);
    if (p_custom != nullptr) {
        mFogParamBlend.mStart = p_custom->mCustomFogStart;
        mFogParamBlend.mEnd = p_custom->mCustomFogEnd;
        mFogParamBlend.mExponentDensity = p_custom->mCustomFogExponentDensity;
        mFogParamBlend.mColor = p_custom->mCustomFogColor;
    } else if (::calcWeatherFogInfoTime(&mFogParamBlend, mpWeatherParamNow, getWeatherTime())) {
        if (mWeatherID != mWeatherIDOld) {
            f32 blend = mWeatherBlend;
            if (blend < 1.0f) {
                cWeatherFogInfo old_fog;
                if (::calcWeatherFogInfoTime(&old_fog, mpWeatherParamOld, getWeatherTime())) {
                    mFogParamBlend.lerp(old_fog, mFogParamBlend, blend);
                }
            }
        }
    }
}

f32 sWeatherManager::calcShadowViewDistance(f32 val) const {
    const cCustomWeatherParam* p_custom = this->getActCustomWeather(CUSTOM_WEATHER_FLAG_SHADOW_PARAM);
    if (p_custom != nullptr) {
        return p_custom->getCustomShadowViewDistance();
    }
    return val;
}

f32 sWeatherManager::calcShadowDepthBias(f32 val) const {
    const cCustomWeatherParam* p_custom = this->getActCustomWeather(CUSTOM_WEATHER_FLAG_SHADOW_PARAM);
    if (p_custom != nullptr) {
        return p_custom->getCustomShadowDepthBias();
    }
    return val;
}

f32 sWeatherManager::calcShadowSlopeScaledDepthBias(f32 val) const {
    const cCustomWeatherParam* p_custom = this->getActCustomWeather(CUSTOM_WEATHER_FLAG_SHADOW_PARAM);
    if (p_custom != nullptr) {
        return p_custom->getCustomShadowSlopeScaledDepthBias();
    }
    return val;
}

f32 sWeatherManager::calcShadowDistanceScaledDepthBias(f32 val) const {
    const cCustomWeatherParam* p_custom = this->getActCustomWeather(CUSTOM_WEATHER_FLAG_SHADOW_PARAM);
    if (p_custom != nullptr) {
        return p_custom->getCustomShadowDistanceScaledDepthBias();
    }
    return val;
}

MtVector3 sWeatherManager::getShadowDirection() const {
    if (!mOnEvent) {
        if (mOnQuestWeather) {
            if (mBlendWeather.mCustomFlag.check(5u)) {
                return mBlendWeather.mCustomShadowDir;
            }
        }
    } else {
        if (mBlendWeather.mCustomFlag.check(5u)) {
            return mBlendWeather.mCustomShadowDir;
        }
    }
    return mShadowDirection;
}

f32 sWeatherManager::getTransparencyLensFlare() const {
    const cCustomWeatherParam* p_custom = this->getActCustomWeather(CUSTOM_WEATHER_FLAG_LENSFLARE_OFF);
    if (p_custom != nullptr) {
        return 0.0f;
    }
    return this->mFollowSunTransparency;
}

f32 sWeatherManager::getTransparencyMoonEffect() const {
    return mFollowMoonTransparency;
}

void sWeatherManager::beginEventWeather() {
    mOnEvent = true;
    mEventWeatherTime = mWeatherTime;
    mEventWeather.resetCustomWeatherParam();
}

void sWeatherManager::endEventWeather() {
    mOnEvent = false;
}

void sWeatherManager::beginQuestWeather() {
    mOnQuestWeather = true;
    mQuestWeather.resetCustomWeatherParam();
}

void sWeatherManager::endQuestWeather() {
    mOnQuestWeather = false;
}

void sWeatherManager::initWeatherCloudSub(cWeatherParamInfo* pInfo) {
    if (pInfo == nullptr) {
        return;
    }
    u32 cloud_num = pInfo->mClouds.length();
    for (u32 i = 0; i < cloud_num; i++) {
        cWeatherCloudModel* p_cloud_info = pInfo->mClouds[i];
        uSkyCloudModel* p_cloud = createWeatherSkyCloud(pInfo, p_cloud_info);
        if (p_cloud != nullptr) {
            mSkyClouds.add(p_cloud);
        }
    }
}

void sWeatherManager::setWeatherSkyStableShadowCascadeSmoothOff(bool b) {
    this->mOptFlag.onoff(sWeatherManager::OPT_SKY_SHADOW_SMOOTH_OFF, b);
}

void sWeatherManager::setWeatherSkyStableShadowCascade(s32 val) {
    mOptShadowCascade = val;
}

bool sWeatherManager::isWeatherSkyStableShadowCascadeSmoothOff() const {
    return mOptFlag.check(5u);
}

s32 sWeatherManager::getWeatherSkyStableShadowCascade() const {
    return mOptShadowCascade;
}

void sWeatherManager::setWeatherSkyStableShadowBackforwardViewDistance(f32 val) {
    mOptShadowBackforwardViewDistance = val;
}

f32 sWeatherManager::getWeatherSkyStableShadowBackforwardViewDistance() const {
    return mOptShadowBackforwardViewDistance;
}

void sWeatherManager::calcMainLightColor(MtVector3* pDstColor, f32* pDstColorScale, const MtVector3& nightColor, f32 lightScale, f32 colorScale, bool enableNight) {
    MtVector3 color_day = mSunScatteredColorLight;
    color_day *= lightScale;
    MtColorF rgb(color_day.x, color_day.y, color_day.z);
    MtColorHLS hls(rgb);
    hls.s *= mLightMainSatuationScaleBlend;
    rgb = hls.toRGB();
    color_day.x = rgb.r;
    color_day.y = rgb.g;
    color_day.z = rgb.b;
    color_day *= mLightMainIntensityScaleBlend;
    MtVector3 color;
    f32 scale = 1.0f - mDayNightBlendRate;
    if (enableNight) {
        color = MtVector3::lerp(color_day, nightColor, mDayNightBlendRate);
        scale = 1.0f;
    } else {
        color = color_day * colorScale;
    }
    scale *= mZoneIndoorInfiniteLightRate.now;
    *pDstColor = color;
    *pDstColorScale = scale;
}

MtFloat2 sWeatherManager::calcMainLightShadowAtten(const MtFloat2& dayAtten, const MtFloat2& nightAtten, bool enableNight) {
    const cCustomWeatherParam* p_custom = getActCustomWeather(CUSTOM_WEATHER_FLAG_SHADOW_GROUP);
    if (p_custom != nullptr) {
        return MtFloat2(p_custom->getCustomShadowGroup0(), p_custom->getCustomShadowGroup1());
    }
    MtFloat2 ret;
    if (enableNight) {
        MtVector2 atten_d(dayAtten);
        MtVector2 atten_n(nightAtten);
        MtVector2 atten_dn = MtVector2::lerp(atten_d, atten_n, mDayNightBlendRate);
        ret = MtFloat2(atten_dn.x, atten_dn.y);
    } else {
        MtVector2 atten_d(dayAtten);
        ret = MtFloat2(atten_d.x, atten_d.y);
    }
    return ret;
}

MtVector3 sWeatherManager::calcMainLightDir(bool enableNight) {
    const cCustomWeatherParam* p_custom = getActCustomWeather(CUSTOM_WEATHER_FLAG_LIGHT_DIRECTION);
    if (p_custom != nullptr) {
        return p_custom->getCustomSunDir();
    }
    MtVector3 dir;
    if (enableNight) {
        dir = mLightDirection;
    } else {
        dir = mSunDirection;
    }
    return dir;
}

MtVector3 sWeatherManager::calcSubLightColor(const MtVector3& nightColor) {
    MtVector3 ret_color;
    f32 t0 = mDayNightBlendRate;
    ret_color.pad_ = 0.0f;
    f32 t1 = mInfiniteLightSubDayColor.y;
    const f32 t2 = nightColor.y;
    f32 t3 = mInfiniteLightSubDayColor.z;
    const f32 t4 = nightColor.z;
    f32 t5 = mZoneIndoorSubLightRate.now;
    ret_color.x = t5 * ((t0 * nightColor.x) + (mInfiniteLightSubDayColor.x * (1.0f - t0)));
    ret_color.y = t5 * ((t0 * t2) + (t1 * (1.0f - t0)));
    ret_color.z = t5 * ((t0 * t4) + (t3 * (1.0f - t0)));
    return ret_color;
}

MtVector3 sWeatherManager::calcHemiLightColor(const MtVector3& nightColor) {
    if (!mOnEvent) {
        if (mOnQuestWeather) {
            if (mBlendWeather.mCustomFlag.check(8u)) {
                return mBlendWeather.mCustomHemiLightColor;
            }
        }
    } else {
        if (mBlendWeather.mCustomFlag.check(8u)) {
            return mBlendWeather.mCustomHemiLightColor;
        }
    }
    return MtVector3(mZoneIndoorHemiLightRate.now * ((mDayNightBlendRate * (mHemiMoonAgeRate * nightColor.x)) + (mHemiLightDayColorBlend.x * (1.0f - mDayNightBlendRate))), mZoneIndoorHemiLightRate.now * ((mDayNightBlendRate * (mHemiMoonAgeRate * nightColor.y)) + (mHemiLightDayColorBlend.y * (1.0f - mDayNightBlendRate))), mZoneIndoorHemiLightRate.now * ((mDayNightBlendRate * (mHemiMoonAgeRate * nightColor.z)) + (mHemiLightDayColorBlend.z * (1.0f - mDayNightBlendRate))));
}

MtVector3 sWeatherManager::calcHemiLightRevColor(const MtVector3& nightColor) {
    if (!mOnEvent) {
        if (mOnQuestWeather) {
            if (mBlendWeather.mCustomFlag.check(8u)) {
                return mBlendWeather.mCustomHemiLightRevColor;
            }
        }
    } else {
        if (mBlendWeather.mCustomFlag.check(8u)) {
            return mBlendWeather.mCustomHemiLightRevColor;
        }
    }
    return MtVector3(mZoneIndoorHemiLightRevRate.now * ((mDayNightBlendRate * (mHemiMoonAgeRate * nightColor.x)) + (mHemiLightDayRevColorBlend.x * (1.0f - mDayNightBlendRate))), mZoneIndoorHemiLightRevRate.now * ((mDayNightBlendRate * (mHemiMoonAgeRate * nightColor.y)) + (mHemiLightDayRevColorBlend.y * (1.0f - mDayNightBlendRate))), mZoneIndoorHemiLightRevRate.now * ((mDayNightBlendRate * (mHemiMoonAgeRate * nightColor.z)) + (mHemiLightDayRevColorBlend.z * (1.0f - mDayNightBlendRate))));
}

cCommonSkyFogData sWeatherManager::getWeatherFogInfoBlend() {
    f32 SupplimentFrame = mZoneSkyColorFogUseFrame;
    if (mWeatherBlend != 1.0f) {
        SupplimentFrame = mWeatherChangeFrame;
    }
    u32 SkyFogKind = 1;
    if (mOnEvent) {
        SkyFogKind = 3;
    }
    cCommonSkyFogData Ret;
    Ret.initFromData(&mFogParamBlend, getWeatherFogDensity(), SupplimentFrame, SkyFogKind);
    return Ret;
}

cCommonSkyFogData sWeatherManager::getIndoorSkyColorFogData() {
    cIndoorSkyFogParam Buf;
    Buf.setupFromLerp(&mZoneSkyColorFogDayParam, &mZoneSkyColorFogNightParam, getDayNightBlendRate());
    cCommonSkyFogData Ret;
    Ret.initFromData(&Buf, mFogParamBlend.mColor, mFogParamBlend.mExponentDensity, mZoneSkyColorFogUseFrame, mZoneIsUseSkyColorFogOld, 2);
    return Ret;
}

MtVector3 sWeatherManager::getSkyAmbientColor(f32 height, f32 scale) {
    return MtVector3(mSunAmbientColorCloud.x * scale, mSunAmbientColorCloud.y * scale, mSunAmbientColorCloud.z * scale);
}

void sWeatherManager::callbackZoneIndoorNotifiedScr(const nZone::cLayoutElement& e) {
    u32 hit_contents_num = e.getContentsNum();
    if (hit_contents_num != 0) {
        for (unsigned int i0_3 = 0;;) {
            cZoneContents* t0 = e.getContents(i0_3);
            if (t0 != nullptr) {
                if (t0->isUse()) {
                    callbackZoneIndoorAnalyzeScr(*t0);
                }
            }
            if (hit_contents_num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void sWeatherManager::callbackZoneIndoorNotifiedEfc(const nZone::cLayoutElement& e) {
    u32 hit_contents_num = e.getContentsNum();
    if (hit_contents_num != 0) {
        for (unsigned int i0_3 = 0;;) {
            cZoneContents* t0 = e.getContents(i0_3);
            if (t0 != nullptr) {
                if (t0->isUse()) {
                    const MtDTI& t1 = t0->getDTI();
                    if (t1.getID() == cZoneIndoorWeatherEffectOff::DTI.mID) {
                        mZoneIndoorEfcWeatherOff = true;
                    } else {
                        if (t1.getID() == cZoneIndoorScrlEfcOff::DTI.mID) {
                            mZoneIndoorEfcEpvOff = true;
                        }
                    }
                }
            }
            if (hit_contents_num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void sWeatherManager::callbackZoneIndoorNotifiedSnd(const nZone::cLayoutElement& e) {
    u32 hit_contents_num = e.getContentsNum();
    if (hit_contents_num != 0) {
        for (unsigned int i0_3 = 0;;) {
            cZoneContents* t0 = e.getContents(i0_3);
            if (t0 != nullptr) {
                if (t0->isUse()) {
                    const MtDTI& t1 = t0->getDTI();
                    if (t1.getID() == nSoundTrigger::cFreeWorkContents::DTI.mID) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 28)) == 1) {
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                                    abort();
                                    return;
                                }
                            }
                            mZoneIndoorSoundReqNo = static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 32));
                            if (mThreadSafe || (cSystem::mJobSafe)) {
                                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                    abort();
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            if ((i0_3 + 1u) < hit_contents_num) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

cZoneIndoorHandle sWeatherManager::addZoneIndoorRes(rZone* pComZone, rZone* pScrZone, rZone* pEfcZone, const MtVector3& pos) {
    cZoneIndoorHandle ret;
    if (pComZone != nullptr) {
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_COM_SCR] = mZoneIndoorListenerScr.addZone(pComZone, pos);
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_COM_EFC] = mZoneIndoorListenerEfc.addZone(pComZone, pos);
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_COM_SND] = mZoneIndoorListenerSnd.addZone(pComZone, pos);
    }
    if (pScrZone != nullptr) {
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_SP_SCR] = mZoneIndoorListenerScr.addZone(pScrZone, pos);
    }
    if (pEfcZone != nullptr) {
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_SP_EFC] = mZoneIndoorListenerEfc.addZone(pEfcZone, pos);
    }
    return ret;
}

cZoneIndoorHandle sWeatherManager::addZoneIndoorRes(rZone* pComZone, rZone* pScrZone, rZone* pEfcZone, const MtVector3& pos, const MtQuaternion& quat) {
    cZoneIndoorHandle ret;
    if (pComZone != nullptr) {
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_COM_SCR] = mZoneIndoorListenerScr.addZone(pComZone, pos, quat);
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_COM_EFC] = mZoneIndoorListenerEfc.addZone(pComZone, pos, quat);
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_COM_SND] = mZoneIndoorListenerSnd.addZone(pComZone, pos, quat);
    }
    if (pScrZone != nullptr) {
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_SP_SCR] = mZoneIndoorListenerScr.addZone(pScrZone, pos, quat);
    }
    if (pEfcZone != nullptr) {
        ret.mHandles[cZoneIndoorHandle::INZN_IDX_SP_EFC] = mZoneIndoorListenerEfc.addZone(pEfcZone, pos, quat);
    }
    return ret;
}

void sWeatherManager::eraseZoneIndoorRes(cZoneIndoorHandle& handle) {
    mZoneIndoorListenerScr.mStack.releaseZone(handle.mHandles.elems[0]);
    mZoneIndoorListenerEfc.mStack.releaseZone(handle.mHandles.elems[1]);
    mZoneIndoorListenerSnd.mStack.releaseZone(handle.mHandles.elems[2]);
    mZoneIndoorListenerScr.mStack.releaseZone(handle.mHandles.elems[3]);
    mZoneIndoorListenerEfc.mStack.releaseZone(handle.mHandles.elems[4]);
    handle.clear();
}

void sWeatherManager::releaseZoneIndoorRes() {
}

void sWeatherManager::updateZoneIndoorSoundChange() {
    s32 req_no = mZoneIndoorSoundReqNo;
    s32 req_no_old = mZoneIndoorSoundReqNoOld;
    if (req_no != req_no_old) {
        rSoundRequest* p_snd_req = mpZoneIndoorSoundAmbientRes.mpPtr;
        if (req_no > 0) {
            if (p_snd_req != nullptr) {
                if (req_no_old > 0) {
                    sSound::getInstance()->stopSe(p_snd_req, static_cast<const u32>(req_no_old), reinterpret_cast<const uintptr>(this), false);
                }
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(p_snd_req, static_cast<u32>(req_no), reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
            }
            if (mpWeatherScriptSndNow != nullptr) {
                mpWeatherScriptSndNow->reqStepScript(3u);
            }
        } else {
            if (p_snd_req != nullptr) {
                if (req_no_old > 0) {
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(p_snd_req, 315u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            }
            if (mpWeatherScriptSndNow != nullptr) {
                mpWeatherScriptSndNow->reqStepScript(2u);
            }
        }
        mZoneIndoorSoundReqNoOld = req_no;
        mZoneIndoorSoundReqNo = 0;
    } else {
        mZoneIndoorSoundReqNo = 0;
    }
}

bool sWeatherManager::callbackZoneIndoorAnalyzeScr(cZoneContents& contents) {
    u32 dti_id = contents.getDTI().getID();
    if (dti_id == cZoneIndoorLight::DTI.mID) {
        f32 rate = mDayNightBlendRate;
        cZoneIndoorLight* p_param = static_cast<cZoneIndoorLight*>(&contents);
        mZoneIndoorInfiniteLightRate.to = p_param->getLightInfiniteRate();
        mZoneIndoorHemiLightRate.to = nDDOMath::lerp(p_param->getLightHemiRateDay(), p_param->getLightHemiRateNight(), rate);
        mZoneIndoorHemiLightRevRate.to = nDDOMath::lerp(p_param->getLightHemiRateDayRev(), p_param->getLightHemiRateNightRev(), rate);
        mZoneIndoorSubLightRate.to = nDDOMath::lerp(p_param->getLightSubRateDay(), p_param->getLightSubRateNight(), rate);
        mZoneIndoorLightIn = true;
        bool t0 = p_param->isUseSkyFogParam();
        mZoneIsUseSkyColorFog = t0;
        if (t0) {
            const cIndoorSkyFogParam* DayDataPtr = p_param->getDayFogParam(static_cast<u32>(getWeatherID()));
            const cIndoorSkyFogParam* NightDataPtr = p_param->getNightFogParam(static_cast<u32>(getWeatherID()));
            if (DayDataPtr != nullptr) {
                if (NightDataPtr != nullptr) {
                    mZoneSkyColorFogDayParam.setupFromCopy(DayDataPtr);
                    mZoneSkyColorFogNightParam.setupFromCopy(NightDataPtr);
                    mZoneSkyColorFogUseFrame = p_param->getSkyColorFogUseFrame();
                } else {
                    mZoneIsUseSkyColorFog = false;
                }
            } else {
                mZoneIsUseSkyColorFog = false;
            }
        }
        return true;
    } else {
        if (dti_id != cZoneIndoorGrassOff::DTI.mID) {
            if (dti_id == cZoneIndoorWindCtrl::DTI.mID) {
                mZoneIndoorWindCtrlOff = true;
                return true;
            } else {
                return false;
            }
        } else {
            return true;
        }
    }
}

void sWeatherManager::setSoundAmbientRes(rSoundRequest* pRes) {
    mpZoneIndoorSoundAmbientRes.setPtr(pRes);
}

void sWeatherManager::releaseSoundAmbientRes() {
    mpZoneIndoorSoundAmbientRes.setPtr(static_cast<rSoundRequest*>(nullptr));
}

const MtDTI& cCustomWeatherParam::getDTI() const {
    return cCustomWeatherParam::DTI;
}

const MtDTI& sWeatherManager::getDTI() const {
    return sWeatherManager::DTI;
}

inline cCustomWeatherParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCustomWeatherParam::MyDTI cCustomWeatherParam::DTI("cCustomWeatherParam", &::MtObject::DTI, 160ul, 0u, 0u);

inline sWeatherManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sWeatherManager::MyDTI sWeatherManager::DTI("sWeatherManager", &::cSystem::DTI, 8240ul, 0u, 0u);

static const MtVector3 WindDefDirection(-0.7071f, 0.0f, -0.7071f);

static const stDumyDirection dumyDirectionTbl[9] = {
    {MtVector3(0.0f, -0.335452f, -0.942057f), 0},
    {MtVector3(0.648951f, -0.152128f, -0.745467f), 10800000},
    {MtVector3(0.917755f, 0.290456f, -0.270854f), 21600000},
    {MtVector3(0.648951f, 0.733039f, -0.203758f), 32400000},
    {MtVector3(0.0f, 0.916363f, 0.400349f), 43200000},
    {MtVector3(-0.648951f, 0.733039f, 0.203758f), 54000000},
    {MtVector3(-0.917755f, 0.290456f, -0.270854f), 64800000},
    {MtVector3(-0.64895f, -0.152128f, -0.745467f), 75600000},
    {MtVector3(0.0f, -0.335452f, -0.942057f), 86400000},
};

template MtTypedArray<uSkyCloudModel>::~MtTypedArray();

