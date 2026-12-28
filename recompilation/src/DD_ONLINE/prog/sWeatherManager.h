#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cSystem.h"
#include "cWeatherScript.h"
#include "cZoneIndoor.h"
#include "cZoneListenerLight.h"
#include "cZoneListenerMulti.h"
#include "nDDOUtility.h"
#include "rFreeF32Tbl.h"
#include "../../XFramework/rSoundRequest.h"
#include "rWeatherEffectParam.h"
#include "rWeatherInfo.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "sEnvMapManager.h"
#include "uSkyCloud.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
class MtObject;
class MtPropertyList;
class MtQuaternion;
class MtVector3;
class MtVector4;
class aStage;
class aTitle;
class cCommonSkyFogData;
class cDDMaterialCtrl;
class cDayNightColorFogParam;
class cDayNightLightParam;
class cEffectCorrectParam;
class cIndoorSkyFogParam;
class cOmControl;
class cUnit;
class cWeatherCloudModel;
class cWeatherFogInfo;
class cWeatherInfo;
class cWeatherParam;
class cWeatherParamEfcInfo;
class cWeatherParamInfo;
class cWeatherScript;
class cZoneContents;
class cZoneIndoorHandle;
class cZoneListenerLight;
class cZoneListenerMulti;
namespace nZone { class cLayoutElement; }
class rFreeF32Tbl;
class rModel;
class rScheduler;
class rSky;
class rSoundRequest;
class rWeatherEffectParam;
class rWeatherInfoTbl;
class rWeatherParamEfcInfo;
class rWeatherParamInfoTbl;
class rWeatherStageInfo;
class rZone;
struct stEffectColorParam;
class uBaseModel;
class uScheduler;
class uSkyCloudModel;
class uSkyExt;
class uSkyGrass;
class uSkyGrassWind;
class uSkyHemiSphereLight;
class uSkyInfiniteLight;
class uSkySpotLight;
class uSkyStableShadow;
class uTimeCtrlGodRaysFilter;

enum CUSTOM_WEATHER_FLAG
{
    CUSTOM_WEATHER_FLAG_ENABLE = 0,
    CUSTOM_WEATHER_FLAG_ID = 1,
    CUSTOM_WEATHER_FLAG_TIME = 2,
    CUSTOM_WEATHER_FLAG_SHADOW_PARAM = 3,
    CUSTOM_WEATHER_FLAG_SHADOW_GROUP = 4,
    CUSTOM_WEATHER_FLAG_SHADOW_DIRECTION = 5,
    CUSTOM_WEATHER_FLAG_LENSFLARE_OFF = 6,
    CUSTOM_WEATHER_FLAG_LIGHT_DIRECTION = 7,
    CUSTOM_WEATHER_FLAG_LIGHT_HEMI_COLOR = 8,
    CUSTOM_WEATHER_FLAG_GRASSWIND_PARAM = 9,
    CUSTOM_WEATHER_FLAG_FOG = 10,
    CUSTOM_WEATHER_FLAG_SUN_OFF = 11,
    CUSTOM_WEATHER_FLAG_GRASS_FADE = 12,
    CUSTOM_WEATHER_FLAG_DISABLE_SCRL_ZONE = 13,
    CUSTOM_WEATHER_FLAG_NUM = 14,
};

// Declarations
class cCustomWeatherParam;
class sWeatherManager;
struct stDumyDirection;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cCustomWeatherFlag = nDDOUtility::cBitSet<14>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cCustomWeatherParam : public MtObject
{
    friend class sWeatherManager;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cCustomWeatherParam();
    void setCustomWeatherID(u32 val);
    void setCustomTime(u32 val);
    void setCustomTimeHour(u32 val);
    void setCustomTimeMinite(u32 val);
    void setCustomShadowViewDistance(f32 val);
    void setCustomShadowDepthBias(f32 val);
    void setCustomShadowSlopeScaledDepthBias(f32 val);
    void setCustomShadowDistanceScaledDepthBias(f32 val);
    void setCustomShadowGroup0(f32 val);
    void setCustomShadowGroup1(f32 val);
    void setCustomShadowDir(const MtVector3& val);
    void setCustomSunDir(const MtVector3& val);
    void setCustomHemiLightColor(const MtVector3& val);
    void setCustomHemiLightRevColor(const MtVector3& val);
    void setCustomGrassWindDir(const MtVector3& val);
    void setCustomFogStart(f32 val);
    void setCustomFogEnd(f32 val);
    void setCustomFogExponentDensity(f32 val);
    void setCustomFogColor(const MtVector3& val);
    void setCustomGrassFadeBeginDistance(f32 val);
    void setCustomGrassFadeEndDistance(f32 val);
    void resetCustomWeatherParam();
    const cCustomWeatherFlag& getCustomFlag() const;
    u32 getCustomWeatherID() const;
    u32 getCustomTime() const;
    u32 getCustomTimeHour() const;
    u32 getCustomTimeMinite() const;
    f32 getCustomShadowViewDistance() const;
    f32 getCustomShadowDepthBias() const;
    f32 getCustomShadowSlopeScaledDepthBias() const;
    f32 getCustomShadowDistanceScaledDepthBias() const;
    f32 getCustomShadowGroup0() const;
    f32 getCustomShadowGroup1() const;
    MtVector3 getCustomShadowDir() const;
    MtVector3 getCustomSunDir() const;
    MtVector3 getCustomHemiLightColor() const;
    MtVector3 getCustomHemiLightRevColor() const;
    MtVector3 getCustomGrassWindDir() const;
    f32 getCustomGrassFadeBeginDistance() const;
    f32 getCustomGrassFadeEndDistance() const;
    f32 getCustomFogStart() const;
    f32 getCustomFogEnd() const;
    f32 getCustomFogExponentDensity() const;
    MtVector3 getCustomFogColor() const;
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    cCustomWeatherFlag mCustomFlag;  // offset: 0x8
    u32 mCustomWeatherID;  // offset: 0xc
    u32 mCustomWeatherTime;  // offset: 0x10
    f32 mCustomShadowViewDistance;  // offset: 0x14
    f32 mCustomShadowDepthBias;  // offset: 0x18
    f32 mCustomShadowSlopeScaledDepthBias;  // offset: 0x1c
    f32 mCustomShadowDistanceScaledDepthBias;  // offset: 0x20
    f32 mCustomFogStart;  // offset: 0x24
    f32 mCustomFogEnd;  // offset: 0x28
    f32 mCustomFogExponentDensity;  // offset: 0x2c
    f32 mCustomGrassFadeBeginDistance;  // offset: 0x30
    f32 mCustomGrassFadeEndDistance;  // offset: 0x34
    MtFloat2 mCustomShadowAtten;  // offset: 0x38
    MtVector3 mCustomShadowDir;  // offset: 0x40
    MtVector3 mCustomSunDir;  // offset: 0x50
    MtVector3 mCustomHemiLightColor;  // offset: 0x60
    MtVector3 mCustomHemiLightRevColor;  // offset: 0x70
    MtVector3 mCustomGrassWindDir;  // offset: 0x80
    MtVector3 mCustomFogColor;  // offset: 0x90
    static MyDTI DTI;
};

class sWeatherManager : public cSystem
{
    friend class aStage;
    friend class aTitle;
    friend class cDDMaterialCtrl;
    friend class cOmControl;
    friend class uSkyGrass;
    friend class uSkyHemiSphereLight;
    friend class uSkyInfiniteLight;
    friend class uTimeCtrlGodRaysFilter;
public:
    enum WEATHER_PHASE
    {
        WEATHER_PHASE_DAY = 0,
        WEATHER_PHASE_NIGHT = 1,
        WEATHER_PHASE_NUM = 2,
    };
    enum
    {
        MOON_TYPE_NEW = 0,
        MOON_TYPE_FULL = 1,
        MOON_TYPE_OTHER = 2,
    };
    enum
    {
        OPT_SKY_SPOT_OFF = 0,
        OPT_SKY_INF_MAIN_OFF = 1,
        OPT_SKY_INF_SUB_OFF = 2,
        OPT_SKY_SHADOW_OFF = 3,
        OPT_SKY_CLOUD_OFF = 4,
        OPT_SKY_SHADOW_SMOOTH_OFF = 5,
        OPT_NUM = 6,
    };
public:
    class MyDTI;
    struct stZoneIndoorLightBlend;
public:
    using cOptFlag = nDDOUtility::cBitSet<6>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stZoneIndoorLightBlend
    {
    public:
        f32 now;  // offset: 0x0
        f32 to;  // offset: 0x4
        f32 toOld;  // offset: 0x8
        f32 rate;  // offset: 0xc
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    sWeatherManager();
    virtual ~sWeatherManager();
    static sWeatherManager* getInstance();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    void callNewGame();
    void callLoadGame();
    void setSyncGame(bool sync);
private:
    void updatePtr();
public:
    void setupEnvMapTexture();
    void releaseEnvMapTexture();
    void setEnvMapSkyForce(bool on);
private:
    void settingWeatherDefault();
    void createGrassWind();
    void setEnvMapRenderTarget(u32 redId, sEnvMapManager::MANAGE_ENVMAP manageEnvMap);
    void setEnvMapTexture(u32 redId, sEnvMapManager::MANAGE_ENVMAP manageEnvMap);
public:
    void setPause(bool flag);
    u32 getWeatherTime() const;
    u32 getWeatherTimeHour() const;
    u32 getWeatherTimeMinute() const;
    u32 getWeatherTimeSecond() const;
    void setWeatherTimefromHMS(u32 hour, u32 min, u32 sec);
private:
    void updateWeatherTime();
    void updateWeatherTimeSync();
    void updateWeatherTimeNoSync();
    void reqWeatherTime(u32 time);
    void setWeatherTimeHour(u32 hour);
    void setWeatherTimeMinute(u32 min);
    void setWeatherTimeSecond(u32 sec);
    bool isWeatherPause() const;
    void updateSkyParam();
    void updateSkyParamNextWeather();
    void updateNextMoonAge();
    void updateSkyParamLightDirection();
    void updateSkyStar();
public:
    bool isEnableSky() const;
    MtVector3 getSunDirection() const;
    WEATHER_PHASE getWeatherPhase() const;
    f32 getDayNightBlendRate() const;
    MtVector3 getFollowSunDirection() const;
    MtVector3 getFollowMoonDirection() const;
private:
    f32 calcDayNightBlendRate(f32 range);
    f32 calcStarTransparency();
    f32 calcFollowSunTransparency();
    f32 calcFollowMoonTransparency();
public:
    void reqWeatherID(u32 id);
    void reqWeatherIDFix(u32 id);
    void reqWeatherIDEx(u32 id, f32 rate);
    f32 getWeatherBlend() const;
    f32 getOutLineCorrectAlpha() const;
    void reqWeatherMoonAge(s32 age);
    s32 getWeatherMoonAge() const;
    bool isWeatherMoonAgeNew() const;
    bool isWeatherMoonAgeFullMoon() const;
    bool isWeatherMoonAgeOther() const;
    f32 getWeatherMoonColorRate() const;
    void setWeatherMoonEnable(bool b);
    f32 getGrassAmbientOcclusionScale() const;
    f32 getGrassAmbientOcclusionOffset() const;
    f32 getGrassLightMapScale() const;
    f32 getGrassLightMapOffset() const;
    void setGrassFadeDistanceStage(f32 begin, f32 end);
    void resetGrassFadeDistanceStage();
    bool isGrassReqFadeDistance() const;
    f32 getGrassFadeBeginDistance() const;
    f32 getGrassFadeEndDistance() const;
    void initGrassWindParam();
    void setGrassWindOff(bool b);
    MtVector3 getGrassWindDirection() const;
    f32 getGrassWindAmp() const;
    f32 getGrassWindFreq() const;
    f32 getGrassWindPhase() const;
    const MtColor& getEffectColor(u32 correctType) const;
    f32 getEffectColorBlend(u32 correctType) const;
    f32 getEffectIntensity(u32 correctType) const;
    f32 getEffectIntensityBlend(u32 correctType) const;
    f32 getEffectEnvMapPowerScale(u32 correctType) const;
    const MtColor& getEffectShadowColor(u32 correctType) const;
    f32 getEffectShadowColorBlend(u32 correctType) const;
    f32 getEffectShadowIntensity(u32 correctType) const;
    f32 getEffectShadowIntensityBlend(u32 correctType) const;
    f32 getEffectColorUpdateTime() const;
    void setEffectColorUpdateTime(f32 val);
    void resetEffectColorUpdateTime();
private:
    void updateWeatherParam();
    void updateWindParam();
    void updateGrassParam();
public:
    s32 getWeatherID() const;
    s32 getWeatherIDOld() const;
    void resetWeather();
    bool isWeatherOnSky() const;
    void constructWeatherParam();
    bool isEnableWeatherID(s32 weatherID);
    bool isEnableWeatherIDOnStage(s32 weatherID);
    bool isWeatherAttrFlag(u32 attr);
    cWeatherInfo* getWeatherInfo(s32 weatherID);
    cWeatherParamInfo* getWeatherParamInfo(s32 weatherID);
    cWeatherParamEfcInfo* getWeatherParamEfcInfo(s32 weatherID);
    void updateWeatherParamNowOld();
private:
    void setWeatherID(s32 weatherID, f32 blend);
    void changeWeatherScript(bool flash);
    void initWeatherCloud();
    void initWeatherCloudSub(cWeatherParamInfo* pInfo);
    void updateWeatherScript();
public:
    f32 getWeatherSoundVolume() const;
    void setSkyInfiniteLightGroupType(s32 type);
    s32 getSkyInfiniteLightGroupType() const;
    void updateWeatherParamBlend();
    f32 calcShadowViewDistance(f32 val) const;
    f32 calcShadowDepthBias(f32 val) const;
    f32 calcShadowSlopeScaledDepthBias(f32 val) const;
    f32 calcShadowDistanceScaledDepthBias(f32 val) const;
    MtVector3 getShadowDirection() const;
    f32 getTransparencyLensFlare() const;
    f32 getTransparencyMoonEffect() const;
    void updateCustomWeather();
    void clearEventParams();
    void beginEventWeather();
    void endEventWeather();
    void clearQuestWeatherParams();
    void beginQuestWeather();
    void endQuestWeather();
    cCustomWeatherParam& questWeather();
    void copyActiveWeatherParam(cCustomWeatherParam& dst);
    bool isCustomWeatherDisableScrlZone();
private:
    const cCustomWeatherParam* getActCustomWeather() const;
    const cCustomWeatherParam* getActCustomWeather(CUSTOM_WEATHER_FLAG flag) const;
public:
    uSkyCloudModel* createWeatherSkyCloud(cWeatherParamInfo* pParamInfo, cWeatherCloudModel* pCloudInfo);
    void clearWeatherCloud();
    void loadResStageWeatherSkyStar(rWeatherStageInfo* pStInfo, uSkyExt* pSky);
    bool isEnableWeather() const;
    void loadWeatherInfoTbl();
    void setWeatherParamInfoTbl(rWeatherParamInfoTbl* pRes);
    void setWeatherStageInfo(rWeatherStageInfo* pRes);
    void setWeatherParamEfcInfo(rWeatherParamEfcInfo* pRes);
    void setWeatherEffectParam(rWeatherEffectParam* pRes);
    void setupWeatherStageUnit();
    void clearWeatherStageUnit();
    void releaseWeatherInfoTbl();
    void releaseWeatherParamInfoTbl();
    void releaseWeatherStageInfo();
    void releaseWeatherParamEfcInfo();
    void releaseWeatherEffectParam();
    uSkyExt* createSkyUnit(rSky* pRes, u32 drawMode, u32 depth_map_width, u32 depth_map_height);
    uScheduler* createLightScheduler(rScheduler* pRes);
    uBaseModel* createStageWeatherModel(rModel* pRes);
    void setSunScatteredColorLight(const MtVector3& color);
    void setSunScatteredColorCloud(const MtVector3& color);
    void setSunScatteredColorWater(const MtVector3& color);
    void setSunAmbientColorCloud(const MtVector3& color);
    void setSunAmbientColorWater(const MtVector3& color);
    const MtVector3& getSunScatteredColorLight() const;
    const MtVector3& getSunScatteredColorCloud() const;
    const MtVector3& getSunScatteredColorWater() const;
    const MtVector3& getSunAmbientColorCloud() const;
    const MtVector3& getSunAmbientColorWater() const;
    const cWeatherParam getWeatherParamResult() const;
    f32 isDisableSun() const;
private:
    MtVector3 calcDummySkySunDirection() const;
public:
    void updateWeatherParamMainLightBlend();
    void updateWeatherParamSubLightBlend();
    void updateWeatherParamHemiLightBlend();
    f32 getLightMainIntensityScale() const;
    f32 getLightMainSatuationScale() const;
    f32 getDayNightFogChgFrame() const;
    void setDayNightLightChgFrame(f32 frame);
    void setDayNightFogChgFrame(f32 frame);
    f32 getLightMainIntensityScale(s32 weatherID);
    f32 getLightMainSatuationScale(s32 weatherID);
    MtVector3 getLightSubDayColor(s32 weatherID);
    f32 getLightFogZoneChgFrame() const;
    void setLightFogZoneChgFrame(f32 frame);
    void calcMainLightColor(MtVector3* pDstColor, f32* pDstColorScale, const MtVector3& nightColor, f32 lightScale, f32 colorScale, bool enableNight);
    MtFloat2 calcMainLightShadowAtten(const MtFloat2& dayAtten, const MtFloat2& nightAtten, bool enableNight);
    MtVector3 calcMainLightDir(bool enableNight);
    MtVector3 calcSubLightColor(const MtVector3& nightColor);
    MtVector3 calcHemiLightColor(const MtVector3& nightColor);
    MtVector3 calcHemiLightRevColor(const MtVector3& nightColor);
    void setLightZoneRes(rZone* resource);
    void releaseLightZoneRes();
    u32 addLightZoneRes(rZone* pZone, const MtVector3& pos);
    void eraseLightZoneRes(u32 handle);
    void initLightZoneRes();
    void eraseLightZoneRes();
    void updateLightParam();
    s32 getCustomDayNightLightID() const;
    s32 getCustomDayNightColorFogID() const;
    const cDayNightLightParam& getCustomDayNightLight() const;
    const cDayNightColorFogParam& getCustomDayNightColorFog() const;
    void updateSkyParamEnvMap();
    f32 getEnvMapBaseScale(cWeatherParamInfo* pInfo, u32 i);
    void updateWeatherFogParamBlend();
    cCommonSkyFogData getWeatherFogInfoBlend();
    f32 getWeatherFogDensity() const;
    cCommonSkyFogData getIndoorSkyColorFogData();
    MtVector3 getSkyAmbientColor(f32 height, f32 scale);
    f32 getCloudHeightOffset() const;
    void updateWaterLRate();
    void updateWaterReflectionRate();
    f32 calcWaterReflectionRate(const MtVector3& sunColor) const;
    f32 getWaterLRate() const;
    f32 getWaterReflectionRate() const;
    void updateEffectColorParam();
    bool calcEffectColorParam(stEffectColorParam* pDst, rWeatherEffectParam* pRes, u32 ctype, u32 wtTime);
    bool isZoneIndoorEfcEpvOff() const;
    void constructorZoneIndoor();
    void initZoneIndoorParam();
    void eraseZoneIndoor();
    cZoneIndoorHandle addZoneIndoorRes(rZone* pComZone, rZone* pScrZone, rZone* pEfcZone, const MtVector3& pos);
    cZoneIndoorHandle addZoneIndoorRes(rZone* pComZone, rZone* pScrZone, rZone* pEfcZone, const MtVector3& pos, const MtQuaternion& quat);
    void eraseZoneIndoorRes(cZoneIndoorHandle& handle);
    void releaseZoneIndoorRes();
    void initZoneIndoorRes();
    void updateZoneIndoor();
    void updateZoneIndoorSoundChange();
    void setSoundAmbientRes(rSoundRequest* pRes);
    void releaseSoundAmbientRes();
    void callbackZoneIndoorNotifiedScr(const nZone::cLayoutElement& e);
    void callbackZoneIndoorNotifiedEfc(const nZone::cLayoutElement& e);
    void callbackZoneIndoorNotifiedSnd(const nZone::cLayoutElement& e);
    bool callbackZoneIndoorAnalyzeScr(cZoneContents& contents);
    bool callbackZoneIndoorAnalyzeEfc(cZoneContents& contents);
    bool callbackZoneIndoorAnalyzeSnd(cZoneContents& contents);
    void initZoneIndoorLightBlend(stZoneIndoorLightBlend* pDst);
    void updateZoneIndoorLightBlendBefore(stZoneIndoorLightBlend* pDst);
    void updateZoneIndoorLightBlendAfter(stZoneIndoorLightBlend* pDst);
    void updateOption();
    cUnit* updateOptionSubSkySchdlUnitOff(uScheduler& schlr, const MtDTI& dti, MT_CTSTR name);
    void setWeatherSkySpotLightOff(bool b);
    void setWeatherSkyInfiniteLightMainOff(bool b);
    void setWeatherSkyInfiniteLightSubOff(bool b);
    void setWeatherSkyStableShadow(bool b);
    void setWeatherSkyCloudOff(bool b);
    void setWeatherSkyStableShadowCascadeSmoothOff(bool b);
    void setWeatherSkyStableShadowCascade(s32 val);
    bool isWeatherSkySpotLightOff() const;
    bool isWeatherSkyInfiniteLightMainOff() const;
    bool isWeatherSkyInfiniteLightSubOff() const;
    bool isWeatherSkyStableShadow() const;
    bool isWeatherSkyCloudOff() const;
    bool isWeatherSkyStableShadowCascadeSmoothOff() const;
    s32 getWeatherSkyStableShadowCascade() const;
    void setWeatherSkyStableShadowBackforwardViewDistance(f32 val);
    f32 getWeatherSkyStableShadowBackforwardViewDistance() const;
protected:
    cWeatherInfo WeatherInfoNone;  // offset: 0x18
private:
    uScheduler* mpSkySchdl;  // offset: 0x148
    uBaseModel* mpStarModel;  // offset: 0x150
    uSkyGrassWind* mpGrassWindNml;  // offset: 0x158
    uSkyExt* mpWeatherSky;  // offset: 0x160
    uSkyExt* mpWeatherRefSky;  // offset: 0x168
    MtTypedArray<uSkyCloudModel> mSkyClouds;  // offset: 0x170
    uSkySpotLight* mpSkySpotLight;  // offset: 0x190
    uSkyInfiniteLight* mpSkyInfiniteLightMain;  // offset: 0x198
    uSkyInfiniteLight* mpSkyInfiniteLightSub;  // offset: 0x1a0
    uSkyStableShadow* mpSkyStableShadow;  // offset: 0x1a8
    res_ptr<rWeatherInfoTbl> mpWeatherInfoTbl;  // offset: 0x1b0
    res_ptr<rFreeF32Tbl> mpWeatherInfoParam;  // offset: 0x1b8
    res_ptr<rWeatherParamInfoTbl> mpWeatherParamInfoTbl;  // offset: 0x1c0
    res_ptr<rWeatherStageInfo> mpWeatherStageInfo;  // offset: 0x1c8
    res_ptr<rWeatherParamEfcInfo> mpWeatherParamEfcInfo;  // offset: 0x1d0
    res_ptr<rWeatherEffectParam> mpWeatherEffectParam;  // offset: 0x1d8
    bool mbSyncGameTime;  // offset: 0x1e0
    bool mbPause;  // offset: 0x1e1
    bool mIsReqWeatherTime;  // offset: 0x1e2
    u32 mWeatherTime;  // offset: 0x1e4
    u32 mReqWeatherTime;  // offset: 0x1e8
    f32 mTimeScale;  // offset: 0x1ec
    f32 mDayNightBlendRate;  // offset: 0x1f0
    f32 mFollowSunTransparency;  // offset: 0x1f4
    f32 mFollowMoonTransparency;  // offset: 0x1f8
    MtVector3 mLightDirection;  // offset: 0x200
    MtVector3 mShadowDirection;  // offset: 0x210
    f32 mShadowLimit;  // offset: 0x220
    f32 mOutLineCorrectAlpha;  // offset: 0x224
    bool mbSyncGameWeather;  // offset: 0x228
    bool mbWeatherChange;  // offset: 0x229
    bool mbSyncGameMoonAge;  // offset: 0x22a
    bool mGrassWindOff;  // offset: 0x22b
    f32 mWeatherBlend;  // offset: 0x22c
    f32 mWeatherChangeFrame;  // offset: 0x230
    s32 mWeatherMoonAge;  // offset: 0x234
    s32 mReqWeatherMoonAge;  // offset: 0x238
    f32 mWeatherSoundVolumeSub;  // offset: 0x23c
    cWeatherParam mWeatherParamResult;  // offset: 0x240
    cWeatherInfo* mpWeatherInfoNow;  // offset: 0x2a0
    cWeatherInfo* mpWeatherInfomOld;  // offset: 0x2a8
    s32 mReqWeatherID;  // offset: 0x2b0
    f32 mReqWeatherRate;  // offset: 0x2b4
    s32 mWeatherID;  // offset: 0x2b8
    s32 mWeatherIdRef;  // offset: 0x2bc
    s32 mWeatherIDOld;  // offset: 0x2c0
    cWeatherParamInfo* mpWeatherParamNow;  // offset: 0x2c8
    cWeatherParamInfo* mpWeatherParamOld;  // offset: 0x2d0
    cWeatherParamEfcInfo* mpWeatherParamEfcNow;  // offset: 0x2d8
    cWeatherParamEfcInfo* mpWeatherParamEfcOld;  // offset: 0x2e0
    cWeatherFogInfo mFogParamBlend;  // offset: 0x2f0
    s32 mSkyInfiniteLightGroupType;  // offset: 0x320
    f32 mWaterReflectionRate;  // offset: 0x324
    f32 mWaterLRate;  // offset: 0x328
    u32 mWeatherSetupRno;  // offset: 0x32c
    f32 mCloudHeightOffset;  // offset: 0x330
    bool mEnvMapSkyForce;  // offset: 0x334
    cWeatherScript mWeatherScript[4];  // offset: 0x338
    cWeatherScript* mpWeatherScriptEfcNow;  // offset: 0x698
    cWeatherScript* mpWeatherScriptEfcOld;  // offset: 0x6a0
    cWeatherScript* mpWeatherScriptSndNow;  // offset: 0x6a8
    cWeatherScript* mpWeatherScriptSndOld;  // offset: 0x6b0
    MtVector4 mGrassAmbientOcclusion;  // offset: 0x6c0
    MtVector4 mGrassDayAmbientOcclusion;  // offset: 0x6d0
    MtVector4 mGrassNightAmbientOcclusion;  // offset: 0x6e0
    f32 mGrassFadeBeginDistance;  // offset: 0x6f0
    f32 mGrassFadeEndDistance;  // offset: 0x6f4
    f32 mGrassFadeBeginDistanceStage;  // offset: 0x6f8
    f32 mGrassFadeEndDistancStage;  // offset: 0x6fc
    bool mGrassReqFadeDistance;  // offset: 0x700
    bool mGrassReqFadeDistanceStage;  // offset: 0x701
    MtVector3 mGrassWindDirection;  // offset: 0x710
    f32 mGrassWindAmp;  // offset: 0x720
    f32 mGrassWindFreq;  // offset: 0x724
    f32 mGrassWindPhase;  // offset: 0x728
    cEffectCorrectParam mEffectColorParam[7];  // offset: 0x730
    f32 mEffectColorUpdateTime;  // offset: 0x880
    cCustomWeatherParam mBlendWeather;  // offset: 0x890
    cCustomWeatherParam mEventWeather;  // offset: 0x930
    cCustomWeatherParam mQuestWeather;  // offset: 0x9d0
    u32 mEventWeatherTime;  // offset: 0xa70
    bool mOnEvent;  // offset: 0xa74
    bool mOnQuestWeather;  // offset: 0xa75
    cOptFlag mOptFlag;  // offset: 0xa78
    s32 mOptShadowCascade;  // offset: 0xa7c
    f32 mOptShadowBackforwardViewDistance;  // offset: 0xa80
    MtVector3 mSunScatteredColorLight;  // offset: 0xa90
    MtVector3 mSunScatteredColorCloud;  // offset: 0xaa0
    MtVector3 mSunScatteredColorWater;  // offset: 0xab0
    MtVector3 mSunAmbientColorCloud;  // offset: 0xac0
    MtVector3 mSunAmbientColorWater;  // offset: 0xad0
    MtVector3 mSunDirection;  // offset: 0xae0
    MtVector3 mInfiniteLightMainDayColor;  // offset: 0xaf0
    MtVector3 mInfiniteLightSubDayColor;  // offset: 0xb00
    MtVector3 mHemiLightDayColorBlend;  // offset: 0xb10
    MtVector3 mHemiLightDayRevColorBlend;  // offset: 0xb20
    f32 mLightMainIntensityScaleBlend;  // offset: 0xb30
    f32 mLightMainSatuationScaleBlend;  // offset: 0xb34
    f32 mDayNightLightChgFrame;  // offset: 0xb38
    f32 mDayNightFogChgFrame;  // offset: 0xb3c
    f32 mHemiMoonAgeRate;  // offset: 0xb40
    f32 mLightFogZoneChgFrame;  // offset: 0xb44
    u32 mOldWeatherMoonAgeType;  // offset: 0xb48
    f32 mHemiMoonAgeChgFrame;  // offset: 0xb4c
    f32 mHemiMoonAgeBlend;  // offset: 0xb50
    cZoneListenerMulti mZoneIndoorListenerScr;  // offset: 0xb60
    cZoneListenerMulti mZoneIndoorListenerEfc;  // offset: 0x1020
    cZoneListenerMulti mZoneIndoorListenerSnd;  // offset: 0x14e0
    f32 mZoneIndoorEfcBlend;  // offset: 0x19a0
    stZoneIndoorLightBlend mZoneIndoorInfiniteLightRate;  // offset: 0x19a4
    stZoneIndoorLightBlend mZoneIndoorHemiLightRate;  // offset: 0x19b4
    stZoneIndoorLightBlend mZoneIndoorHemiLightRevRate;  // offset: 0x19c4
    stZoneIndoorLightBlend mZoneIndoorSubLightRate;  // offset: 0x19d4
    bool mZoneIndoorEfcWeatherOff;  // offset: 0x19e4
    bool mZoneIndoorLightIn;  // offset: 0x19e5
    bool mZoneIndoorEfcEpvOff;  // offset: 0x19e6
    bool mZoneIndoorWindCtrlOff;  // offset: 0x19e7
    f32 mZoneIndoorPosIsCameraToPl;  // offset: 0x19e8
    f32 mZoneIndoorBlendFrame;  // offset: 0x19ec
    s32 mZoneIndoorSoundReqNo;  // offset: 0x19f0
    s32 mZoneIndoorSoundReqNoOld;  // offset: 0x19f4
    res_ptr<rSoundRequest> mpZoneIndoorSoundAmbientRes;  // offset: 0x19f8
    bool mZoneIsUseSkyColorFog;  // offset: 0x1a00
    bool mZoneIsUseSkyColorFogOld;  // offset: 0x1a01
    cIndoorSkyFogParam mZoneSkyColorFogDayParam;  // offset: 0x1a08
    cIndoorSkyFogParam mZoneSkyColorFogNightParam;  // offset: 0x1a28
    f32 mZoneSkyColorFogUseFrame;  // offset: 0x1a48
    res_ptr<rZone> mpLightAndFogZone;  // offset: 0x1a50
    cZoneListenerLight mLightAndFogZoneListener;  // offset: 0x1a60
    cZoneListenerMulti mLightAndFogZoneMultiListener;  // offset: 0x1b70
public:
    static MyDTI DTI;
protected:
    static sWeatherManager* mpInstance;
};

struct stDumyDirection
{
public:
    MtVector3 dir;  // offset: 0x0
    u32 time;  // offset: 0x10
};

inline void* cCustomWeatherParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cCustomWeatherParam::getCustomWeatherID() const {
    return this->mCustomWeatherID;
}

inline u32 cCustomWeatherParam::getCustomTime() const {
    return this->mCustomWeatherTime;
}

inline f32 cCustomWeatherParam::getCustomShadowViewDistance() const {
    return this->mCustomShadowViewDistance;
}

inline f32 cCustomWeatherParam::getCustomShadowDepthBias() const {
    return this->mCustomShadowDepthBias;
}

inline f32 cCustomWeatherParam::getCustomShadowSlopeScaledDepthBias() const {
    return this->mCustomShadowSlopeScaledDepthBias;
}

inline f32 cCustomWeatherParam::getCustomShadowDistanceScaledDepthBias() const {
    return this->mCustomShadowDistanceScaledDepthBias;
}

inline f32 cCustomWeatherParam::getCustomShadowGroup0() const {
    return this->mCustomShadowAtten.x;
}

inline f32 cCustomWeatherParam::getCustomShadowGroup1() const {
    return this->mCustomShadowAtten.y;
}

inline MtVector3 cCustomWeatherParam::getCustomShadowDir() const {
    return this->mCustomShadowDir;
}

inline MtVector3 cCustomWeatherParam::getCustomSunDir() const {
    return this->mCustomSunDir;
}

inline MtVector3 cCustomWeatherParam::getCustomHemiLightColor() const {
    return this->mCustomHemiLightColor;
}

inline MtVector3 cCustomWeatherParam::getCustomHemiLightRevColor() const {
    return this->mCustomHemiLightRevColor;
}

inline MtVector3 cCustomWeatherParam::getCustomGrassWindDir() const {
    return this->mCustomGrassWindDir;
}

inline f32 cCustomWeatherParam::getCustomGrassFadeBeginDistance() const {
    return this->mCustomGrassFadeBeginDistance;
}

inline f32 cCustomWeatherParam::getCustomGrassFadeEndDistance() const {
    return this->mCustomGrassFadeEndDistance;
}

inline f32 cCustomWeatherParam::getCustomFogStart() const {
    return this->mCustomFogStart;
}

inline f32 cCustomWeatherParam::getCustomFogEnd() const {
    return this->mCustomFogEnd;
}

inline f32 cCustomWeatherParam::getCustomFogExponentDensity() const {
    return this->mCustomFogExponentDensity;
}

inline MtVector3 cCustomWeatherParam::getCustomFogColor() const {
    return this->mCustomFogColor;
}

inline void* sWeatherManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sWeatherManager* sWeatherManager::getInstance() {
    return ::sWeatherManager::mpInstance;
}

inline void sWeatherManager::reqWeatherTime(u32 time) {
    this->mIsReqWeatherTime = true;
    this->mReqWeatherTime = time;
}

inline f32 sWeatherManager::getDayNightBlendRate() const {
    return this->mDayNightBlendRate;
}

inline f32 sWeatherManager::getWeatherBlend() const {
    return this->mWeatherBlend;
}

inline f32 sWeatherManager::getGrassAmbientOcclusionScale() const {
    return this->mGrassAmbientOcclusion.x;
}

inline bool sWeatherManager::isGrassReqFadeDistance() const {
    return this->mGrassReqFadeDistance;
}

inline f32 sWeatherManager::getGrassFadeBeginDistance() const {
    return this->mGrassFadeBeginDistance;
}

inline f32 sWeatherManager::getGrassFadeEndDistance() const {
    return this->mGrassFadeEndDistance;
}

inline s32 sWeatherManager::getWeatherID() const {
    return this->mWeatherID;
}

inline s32 sWeatherManager::getWeatherIDOld() const {
    return this->mWeatherIDOld;
}

inline void sWeatherManager::setSkyInfiniteLightGroupType(s32 type) {
    this->mSkyInfiniteLightGroupType = type;
}

inline s32 sWeatherManager::getSkyInfiniteLightGroupType() const {
    return this->mSkyInfiniteLightGroupType;
}

inline cCustomWeatherParam& sWeatherManager::questWeather() {
    return this->mQuestWeather;
}

inline f32 sWeatherManager::getDayNightFogChgFrame() const {
    return this->mDayNightFogChgFrame;
}

inline void sWeatherManager::setDayNightLightChgFrame(f32 frame) {
    this->mDayNightLightChgFrame = frame;
}

inline void sWeatherManager::setDayNightFogChgFrame(f32 frame) {
    this->mDayNightFogChgFrame = frame;
}

inline f32 sWeatherManager::getLightFogZoneChgFrame() const {
    return this->mLightFogZoneChgFrame;
}

inline void sWeatherManager::setLightFogZoneChgFrame(f32 frame) {
    this->mLightFogZoneChgFrame = frame;
}

inline f32 sWeatherManager::getWeatherFogDensity() const {
    return this->mWeatherParamResult.mFogDensity;
}

inline f32 sWeatherManager::getCloudHeightOffset() const {
    return this->mCloudHeightOffset;
}

inline void sWeatherManager::initZoneIndoorParam() {
    this->mZoneIndoorInfiniteLightRate.now = 1.0f;
    this->mZoneIndoorInfiniteLightRate.to = 1.0f;
    this->mZoneIndoorInfiniteLightRate.toOld = 1.0f;
    this->mZoneIndoorInfiniteLightRate.rate = 0.0f;
    this->mZoneIndoorHemiLightRate.now = 1.0f;
    this->mZoneIndoorHemiLightRate.to = 1.0f;
    this->mZoneIndoorHemiLightRate.toOld = 1.0f;
    this->mZoneIndoorHemiLightRate.rate = 0.0f;
    this->mZoneIndoorHemiLightRevRate.now = 1.0f;
    this->mZoneIndoorHemiLightRevRate.to = 1.0f;
    this->mZoneIndoorHemiLightRevRate.toOld = 1.0f;
    this->mZoneIndoorHemiLightRevRate.rate = 0.0f;
    this->mZoneIndoorSubLightRate.now = 1.0f;
    this->mZoneIndoorSubLightRate.to = 1.0f;
    this->mZoneIndoorSubLightRate.toOld = 1.0f;
    this->mZoneIndoorEfcBlend = 0.0f;
    this->mZoneIndoorSubLightRate.rate = 0.0f;
    this->mZoneIndoorEfcWeatherOff = false;
    this->mZoneIndoorLightIn = false;
    this->mZoneIndoorEfcEpvOff = false;
    this->mZoneIndoorWindCtrlOff = false;
    this->mZoneIndoorPosIsCameraToPl = 200.0f;
    this->mZoneIndoorBlendFrame = 30.0f;
    this->mZoneIndoorSoundReqNo = 0;
    this->mZoneIndoorSoundReqNoOld = 0;
    this->mZoneIsUseSkyColorFog = false;
    this->mZoneIsUseSkyColorFogOld = false;
    this->mZoneSkyColorFogUseFrame = 30.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../generated/shared/nDDOMath.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uScheduler.h"
#include "uSkyExt.h"
#include "uSkyGrassWind.h"

inline cCustomWeatherParam::cCustomWeatherParam() {
    resetCustomWeatherParam();
}

inline MtAllocator* cCustomWeatherParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCustomWeatherParam::DTI);
}

inline void* cCustomWeatherParam::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cCustomWeatherParam::DTI.getID());
}

inline void cCustomWeatherParam::resetCustomWeatherParam() {
    mCustomFlag.clear();
    mCustomWeatherID = 0;
    mCustomWeatherTime = 0;
    mCustomShadowViewDistance = 10.0f;
    mCustomShadowDepthBias = 0.0f;
    mCustomShadowSlopeScaledDepthBias = 0.0f;
    mCustomShadowDistanceScaledDepthBias = 0.0f;
    mCustomShadowDir = MtVector3::AxisX;
    mCustomSunDir = MtVector3::AxisY;
    mCustomHemiLightColor = MtVector3::One;
    mCustomHemiLightRevColor = MtVector3::One;
    mCustomGrassWindDir = MtVector3::AxisX;
    mCustomShadowAtten.x = 1.0f;
    mCustomShadowAtten.y = 0.0f;
    mCustomFogStart = 5000.0f;
    mCustomFogEnd = 6000.0f;
    mCustomFogExponentDensity = 16.0f;
    mCustomFogColor = MtVector3::One;
    mCustomGrassFadeBeginDistance = 3000.0f;
    mCustomGrassFadeEndDistance = 5000.0f;
}

inline void sWeatherManager::clearWeatherCloud() {
    for (s32 i = mSkyClouds.length(); i > 0; i--) {
        uSkyCloudModel* p_cloud = mSkyClouds[i - 1];
        if (p_cloud != nullptr) {
            p_cloud->kill();
        }
    }
    mSkyClouds.clear(true);
}

inline void sWeatherManager::createGrassWind() {
    uSkyGrassWind* p_wnd = new (16u) uSkyGrassWind;
    if (p_wnd != nullptr) {
        sUnit::getInstance()->addBottom(LINE_4, p_wnd, sUnitExt::GPT_SCR);
    }
    mpGrassWindNml = p_wnd;
}

inline uScheduler* sWeatherManager::createLightScheduler(rScheduler* pRes) {
    if (pRes == nullptr) {
        return nullptr;
    }
    uScheduler* p_sdr = new (16u) uScheduler;
    if (p_sdr == nullptr) {
        return nullptr;
    }
    p_sdr->setData(pRes);
    p_sdr->setPause(true);
    p_sdr->setPauseToFullStop(true);
    sUnit::getInstance()->addBottom(LINE_1, p_sdr, sUnitExt::GPT_SCHEDULER);
    return p_sdr;
}

inline uSkyExt* sWeatherManager::createSkyUnit(rSky* pRes, u32 drawMode, u32 depth_map_width, u32 depth_map_height) {
    if (pRes == nullptr) {
        return nullptr;
    }
    uSkyExt* p_sky = new (16u) uSkyExt(depth_map_width, depth_map_height);
    if (p_sky == nullptr) {
        return nullptr;
    }
    p_sky->setResource(pRes);
    sUnit::getInstance()->addBottom(LINE_28, p_sky, sUnitExt::GPT_EFFECT_CTRL);
    p_sky->setFogUnitLine(3);
    p_sky->setDrawMode(drawMode);
    p_sky->setNorthAxis(uSky::NA_MINUS_Z);
    p_sky->setHeightOffset(30000.0f);
    return p_sky;
}

inline uBaseModel* sWeatherManager::createStageWeatherModel(rModel* pRes) {
    if (pRes == nullptr) {
        return nullptr;
    }
    uBaseModel* p_model = new (16u) uBaseModel;
    if (p_model == nullptr) {
        return nullptr;
    }
    p_model->setModel(pRes);
    p_model->setDrawMode(19);
    sUnit::getInstance()->addBottom(LINE_5, p_model, sUnitExt::GPT_SCR);
    return p_model;
}

inline uSkyCloudModel* sWeatherManager::createWeatherSkyCloud(cWeatherParamInfo* pParamInfo, cWeatherCloudModel* pCloudInfo) {
    if (pCloudInfo == nullptr) {
        return nullptr;
    }
    uSkyCloudModel* p_cloud = new (16u) uSkyCloudModel();
    if (p_cloud == nullptr) {
        return nullptr;
    }
    p_cloud->setWeatherID(pParamInfo->mWeatherID);
    p_cloud->setModel(pCloudInfo->mpModel.getResPtr());
    p_cloud->setColorType(pCloudInfo->mColorType);
    p_cloud->setSunColorScale(pCloudInfo->mSunColorScale);
    p_cloud->setSaturationScale(pCloudInfo->mSaturationScale);
    p_cloud->setIntensityScale(pCloudInfo->mIntensityScale);
    p_cloud->setFogMulRate(pCloudInfo->mFogMulRate);
    p_cloud->setFogAddRate(pCloudInfo->mFogAddRate);
    p_cloud->setViewType(pCloudInfo->mViewType);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_EFFECT_CTRL), p_cloud, sUnitExt::GPT_EFFECT_CTRL);
    return p_cloud;
}

inline const cCustomWeatherParam* sWeatherManager::getActCustomWeather() const {
    if (this->mOnEvent || this->mOnQuestWeather) {
        return &this->mBlendWeather;
    }
    return nullptr;
}

inline const cCustomWeatherParam* sWeatherManager::getActCustomWeather(CUSTOM_WEATHER_FLAG flag) const {
    const cCustomWeatherParam* pParam = this->getActCustomWeather();
    if (pParam != nullptr && pParam->mCustomFlag.check(flag)) {
        return pParam;
    }
    return nullptr;
}

inline f32 sWeatherManager::getEnvMapBaseScale(cWeatherParamInfo* pInfo, u32 i) {
    if (pInfo == nullptr) {
        return 1.0f;
    }
    return pInfo->mWeatherParam.mEnvMapBaseScale;
}

inline MtVector3 sWeatherManager::getFollowSunDirection() const {
    uSkyExt* p_sky = mpWeatherSky;
    if (p_sky) {
        return p_sky->getSunDirection();
    }
    return MtVector3::AxisY;
}

inline const MtVector3& sWeatherManager::getSunAmbientColorWater() const {
    return mSunAmbientColorWater;
}

inline MtVector3 sWeatherManager::getSunDirection() const {
    return mSunDirection;
}

inline const MtVector3& sWeatherManager::getSunScatteredColorCloud() const {
    return mSunScatteredColorCloud;
}

inline const MtVector3& sWeatherManager::getSunScatteredColorWater() const {
    return mSunScatteredColorWater;
}

inline f32 sWeatherManager::getWaterLRate() const {
    return mWaterLRate;
}

inline cWeatherParamInfo* sWeatherManager::getWeatherParamInfo(s32 weatherID) {
    rWeatherParamInfoTbl* p_res = mpWeatherParamInfoTbl.getResPtr();
    if (p_res == nullptr) {
        return nullptr;
    }
    for (u32 i = 0; i < p_res->getDataNum(); i++) {
        cWeatherParamInfo* p_data = p_res->getData(i);
        if (p_data == nullptr) {
            continue;
        }
        if (p_data->mWeatherID == weatherID) {
            return p_data;
        }
    }
    return nullptr;
}

inline const cWeatherParam sWeatherManager::getWeatherParamResult() const {
    return mWeatherParamResult;
}

inline void sWeatherManager::initZoneIndoorLightBlend(sWeatherManager::stZoneIndoorLightBlend* pDst) {
    // unproven
    pDst->now = 1.0f;
    pDst->to = 1.0f;
    pDst->toOld = 1.0f;
    pDst->rate = 0.0f;
}

inline bool sWeatherManager::isCustomWeatherDisableScrlZone() {
    return getActCustomWeather(CUSTOM_WEATHER_FLAG_DISABLE_SCRL_ZONE) != nullptr;
}

inline bool sWeatherManager::isEnableWeatherID(s32 weatherID) {
    rWeatherParamInfoTbl* p_res = mpWeatherParamInfoTbl.getResPtr();
    if (p_res == nullptr) {
        return false;
    }
    if (p_res->getDataNum() == 0) {
        return false;
    }
    return true;
}

inline bool sWeatherManager::isEnableWeatherIDOnStage(s32 weatherID) {
    if (!isEnableWeatherID(weatherID)) {
        return false;
    }
    rWeatherParamInfoTbl* p_res = mpWeatherParamInfoTbl.getResPtr();
    if (p_res == nullptr) {
        return false;
    }
    for (u32 i = 0; i < p_res->getDataNum(); i++) {
        cWeatherParamInfo* p_data = p_res->getData(i);
        if (p_data == nullptr) {
            continue;
        }
        if (p_data->mWeatherID == weatherID) {
            return true;
        }
    }
    return false;
}

inline bool sWeatherManager::isWeatherMoonAgeFullMoon() const {
    return getWeatherMoonAge() == 15;
}

inline bool sWeatherManager::isWeatherMoonAgeNew() const {
    return getWeatherMoonAge() == 0;
}

inline void sWeatherManager::setPause(bool flag) {
    mbPause = flag;
}

inline void sWeatherManager::setSunAmbientColorCloud(const MtVector3& color) {
    mSunAmbientColorCloud = color;
}

inline void sWeatherManager::setSunAmbientColorWater(const MtVector3& color) {
    mSunAmbientColorWater = color;
}

inline void sWeatherManager::setSunScatteredColorCloud(const MtVector3& color) {
    mSunScatteredColorCloud = color;
}

inline void sWeatherManager::setSunScatteredColorLight(const MtVector3& color) {
    mSunScatteredColorLight = color;
}

inline void sWeatherManager::setSunScatteredColorWater(const MtVector3& color) {
    mSunScatteredColorWater = color;
}

inline void sWeatherManager::settingWeatherDefault() {
    mGrassDayAmbientOcclusion = MtVector4(1.0f, 0.4f, 0.0f, 0.0f);
    mGrassNightAmbientOcclusion = MtVector4(1.0f, 0.4f, 0.0f, 0.0f);
    mGrassAmbientOcclusion = MtVector4(1.0f, 0.4f, 0.0f, 0.0f);
}

inline cUnit* sWeatherManager::updateOptionSubSkySchdlUnitOff(uScheduler& schlr, const MtDTI& dti, MT_CTSTR name) {
    s32 idx = schlr.getUnitIndex(dti, name);
    if (idx > 0) {
        cUnit* p_unit = schlr.getUnit(idx);
        if (p_unit != nullptr) {
            if (p_unit->isEnable()) {
                p_unit->setDraw(false);
                return p_unit;
            }
        }
    }
    return nullptr;
}

inline void sWeatherManager::updateSkyStar() {
    uSkyExt* p_sky = mpWeatherSky;
    if (p_sky == nullptr) {
        return;
    }
    f32 intensity = 30.0f;
    cWeatherParamInfo* p_now = mpWeatherParamNow;
    if (p_now != nullptr) {
        intensity = p_now->mWeatherStarIntensity;
    }
    cWeatherParamInfo* p_old = mpWeatherParamOld;
    if (p_old != nullptr) {
        intensity = nDDOMath::lerp(p_old->mWeatherStarIntensity, intensity, mWeatherBlend);
    }
    p_sky->setStarIntensity(intensity);
}

inline void sWeatherManager::updateWeatherParamMainLightBlend() {
    f32 now_intensity_scale = 1.0f;
    f32 now_satuation_scale = 1.0f;
    f32 old_intensity_scale = 1.0f;
    f32 old_satuation_scale = 1.0f;
    cWeatherParamInfo* p_now = mpWeatherParamNow;
    if (p_now != nullptr) {
        now_intensity_scale = p_now->mLightMainIntensityScale;
        now_satuation_scale = p_now->mLightMainSatuationScale;
    }
    cWeatherParamInfo* p_old = mpWeatherParamOld;
    if (p_old != nullptr) {
        old_intensity_scale = p_old->mLightMainIntensityScale;
        old_satuation_scale = p_old->mLightMainSatuationScale;
    }
    mLightMainIntensityScaleBlend = nDDOMath::lerp(old_intensity_scale, now_intensity_scale, mWeatherBlend);
    mLightMainSatuationScaleBlend = nDDOMath::lerp(old_satuation_scale, now_satuation_scale, mWeatherBlend);
}

inline void sWeatherManager::updateWeatherParamSubLightBlend() {
    MtVector3 t0(MtVector3::One);
    MtVector3 t1(MtVector3::One);
    cWeatherParamInfo* p_now = mpWeatherParamNow;
    if (p_now != nullptr) {
        t0 = p_now->mLightSubDayColor;
    }
    cWeatherParamInfo* p_old = mpWeatherParamOld;
    if (p_old != nullptr) {
        t1 = p_old->mLightSubDayColor;
    }
    mInfiniteLightSubDayColor = MtVector3::lerp(t1, t0, mWeatherBlend);
}

inline void sWeatherManager::updateWeatherTimeNoSync() {
    f32 add_time = 0.0f;
    if (!mbPause) {
        if (sMain::getInstance()->getFps() > FLT_EPSILON) {
            add_time = sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps() * 16000.0f;
            add_time *= mTimeScale;
        }
    }
    u32 now_time = getWeatherTime();
    if (add_time >= 0.0f) {
        if (static_cast<f32>(now_time) >= 86400000.0f - add_time) {
            now_time -= 86400000;
        }
    } else {
        if (static_cast<f32>(now_time) < -add_time) {
            now_time += 86400000;
        }
    }
    mWeatherTime = now_time + static_cast<u32>(add_time);
}

inline void sWeatherManager::updateZoneIndoorLightBlendAfter(sWeatherManager::stZoneIndoorLightBlend* pDst) {
    if (pDst->toOld != pDst->to) {
        pDst->rate = 0.0f;
        pDst->toOld = pDst->to;
    }
    f32 add_rate = 1.0f / mZoneIndoorBlendFrame * sMain::getInstance()->mDeltaTime;
    f32 now_rate = pDst->rate + add_rate;
    if (now_rate < 1.0f) {
        f32 limit_rate = 1.0f - pDst->rate;
        if (limit_rate > 1.1920929e-07f) {
            f32 sub_val = pDst->to - pDst->now;
            f32 total_val = sub_val / limit_rate;
            f32 add_val = add_rate * total_val;
            pDst->now += add_val;
            pDst->rate = now_rate;
        } else {
            pDst->now = pDst->to;
            pDst->rate = 1.0f;
        }
    } else {
        pDst->now = pDst->to;
        pDst->rate = 1.0f;
    }
}

inline void sWeatherManager::updateZoneIndoorLightBlendBefore(sWeatherManager::stZoneIndoorLightBlend* pDst) {
    pDst->to = 1.0f;
}

inline void cCustomWeatherParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCustomWeatherParam::DTI)->memFree(p_addr);
}

inline MtAllocator* sWeatherManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sWeatherManager::DTI);
}

inline void sWeatherManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sWeatherManager::DTI)->memFree(p_addr);
}

inline void sWeatherManager::updateWeatherTimeSync() {
    this->mWeatherTime = (::sGame::mpInstance)->::sGame::getGameTime();
}

inline void sWeatherManager::initLightZoneRes() {
    this->mLightAndFogZoneMultiListener.mStack.::cZoneMultiStack::releaseZoneAll();
    this->mLightAndFogZoneMultiListener.mStack.::cZoneMultiStack::addZone(this->mpLightAndFogZone.mpPtr, ::MtVector3::Zero);
}

inline void sWeatherManager::eraseLightZoneRes() {
    this->mLightAndFogZoneMultiListener.mStack.::cZoneMultiStack::releaseZoneAll();
}

inline void sWeatherManager::updateWaterLRate() {
    this->mWaterLRate = ::nDDOMath::lerp(((this->mpWeatherInfomOld == nullptr) ? (&this->WeatherInfoNone) : this->mpWeatherInfomOld)->mWaterLRate, ((this->mpWeatherInfoNow == nullptr) ? (&this->WeatherInfoNone) : this->mpWeatherInfoNow)->mWaterLRate, this->mWeatherBlend);
}

inline void sWeatherManager::constructorZoneIndoor() {
    this->mZoneIndoorListenerScr.::cZoneMultiListener::mpCallbackOwner = static_cast<MtObject*>(this);
    this->mZoneIndoorListenerScr.::cZoneMultiListener::mpCallbackFunc = static_cast<cZoneMultiListener::CallbackFunc>(&::sWeatherManager::callbackZoneIndoorNotifiedScr);
    this->mZoneIndoorListenerEfc.::cZoneMultiListener::mpCallbackOwner = static_cast<MtObject*>(this);
    this->mZoneIndoorListenerEfc.::cZoneMultiListener::mpCallbackFunc = static_cast<cZoneMultiListener::CallbackFunc>(&::sWeatherManager::callbackZoneIndoorNotifiedEfc);
    this->mZoneIndoorListenerSnd.::cZoneMultiListener::mpCallbackOwner = static_cast<MtObject*>(this);
    this->mZoneIndoorListenerSnd.::cZoneMultiListener::mpCallbackFunc = static_cast<cZoneMultiListener::CallbackFunc>(&::sWeatherManager::callbackZoneIndoorNotifiedSnd);
    this->mZoneIndoorInfiniteLightRate.now = 1.0f;
    this->mZoneIndoorInfiniteLightRate.to = 1.0f;
    this->mZoneIndoorInfiniteLightRate.toOld = 1.0f;
    this->mZoneIndoorInfiniteLightRate.rate = 0.0f;
    this->mZoneIndoorHemiLightRate.now = 1.0f;
    this->mZoneIndoorHemiLightRate.to = 1.0f;
    this->mZoneIndoorHemiLightRate.toOld = 1.0f;
    this->mZoneIndoorHemiLightRate.rate = 0.0f;
    this->mZoneIndoorHemiLightRevRate.now = 1.0f;
    this->mZoneIndoorHemiLightRevRate.to = 1.0f;
    this->mZoneIndoorHemiLightRevRate.toOld = 1.0f;
    this->mZoneIndoorHemiLightRevRate.rate = 0.0f;
    this->mZoneIndoorSubLightRate.now = 1.0f;
    this->mZoneIndoorSubLightRate.to = 1.0f;
    this->mZoneIndoorSubLightRate.toOld = 1.0f;
    this->mZoneIndoorEfcBlend = 0.0f;
    this->mZoneIndoorSubLightRate.rate = 0.0f;
    this->mZoneIndoorEfcWeatherOff = false;
    this->mZoneIndoorLightIn = false;
    this->mZoneIndoorEfcEpvOff = false;
    this->mZoneIndoorWindCtrlOff = false;
    this->mZoneIndoorPosIsCameraToPl = 200.0f;
    this->mZoneIndoorBlendFrame = 30.0f;
    this->mZoneIndoorSoundReqNo = 0;
    this->mZoneIndoorSoundReqNoOld = 0;
    this->mZoneIsUseSkyColorFog = false;
    this->mZoneIsUseSkyColorFogOld = false;
    this->mZoneSkyColorFogUseFrame = 30.0f;
}

inline void sWeatherManager::eraseZoneIndoor() {
    this->mZoneIndoorListenerScr.mStack.::cZoneMultiStack::releaseZoneAll();
    this->mZoneIndoorListenerEfc.mStack.::cZoneMultiStack::releaseZoneAll();
    this->mZoneIndoorListenerSnd.mStack.::cZoneMultiStack::releaseZoneAll();
}

inline void sWeatherManager::initZoneIndoorRes() {
    this->mZoneIndoorListenerScr.mStack.::cZoneMultiStack::releaseZoneAll();
    this->mZoneIndoorListenerEfc.mStack.::cZoneMultiStack::releaseZoneAll();
    this->mZoneIndoorListenerSnd.mStack.::cZoneMultiStack::releaseZoneAll();
}
