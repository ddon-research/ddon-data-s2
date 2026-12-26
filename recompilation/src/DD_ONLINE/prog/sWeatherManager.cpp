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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const MtVector3 elf_WindDefDirection_25a63e0 __asm__("_ZL16WindDefDirection") __attribute__((visibility("hidden")));
extern const stDumyDirection elf_dumyDirectionTbl_25a63f0[9] __asm__("_ZL16dumyDirectionTbl") __attribute__((visibility("hidden")));
extern cWeatherParamInfo elf_WeatherParamInfoNone_25a6510 __asm__("_ZL20WeatherParamInfoNone") __attribute__((visibility("hidden")));
extern cWeatherParamEfcInfo elf_WeatherParamEfcInfoNone_25a6630 __asm__("_ZL23WeatherParamEfcInfoNone") __attribute__((visibility("hidden")));

const MtDTI& cCustomWeatherParam::getDTI() const {
    return cCustomWeatherParam::DTI;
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

void cCustomWeatherParam::setCustomTimeMinite(u32 val) {
    mCustomWeatherTime = (val * 60000u) + ((((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u) * 0x36EE80u);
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

void cCustomWeatherParam::setCustomGrassFadeBeginDistance(f32 val) {
    mCustomGrassFadeBeginDistance = val;
}

void cCustomWeatherParam::setCustomGrassFadeEndDistance(f32 val) {
    mCustomGrassFadeEndDistance = val;
}

static auto ddon_emit_0x01acff60 __attribute__((used)) = &cCustomWeatherParam::getCustomWeatherID;

static auto ddon_emit_0x01acff70 __attribute__((used)) = &cCustomWeatherParam::getCustomTime;

u32 cCustomWeatherParam::getCustomTimeHour() const {
    return ((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u;
}

u32 cCustomWeatherParam::getCustomTimeMinite() const {
    return (((((mCustomWeatherTime / 1000u) % 0x15180u) / 3600u) * 0xFFFFF1F0u) + ((mCustomWeatherTime / 1000u) % 0x15180u)) / 60u;
}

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

__attribute__((weak)) void cCustomWeatherParam::createProperty(MtPropertyList& s) {
    DDON_STUB("cCustomWeatherParam::createProperty")
    /* stub */
}

inline cCustomWeatherParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCustomWeatherParam::MyDTI cCustomWeatherParam::DTI("cCustomWeatherParam", &::MtObject::DTI, 160ul, 0u, 0u);

MtObject* cCustomWeatherParam::MyDTI::newInstance() const {
    return new (16u) cCustomWeatherParam;
}

const MtDTI& sWeatherManager::getDTI() const {
    return sWeatherManager::DTI;
}

void* sWeatherManager::operator new(size_t sz, u32 align) {
    return sWeatherManager::getAllocator()->memAlloc(sz, align, sWeatherManager::DTI.getID());
}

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

__attribute__((noinline)) sWeatherManager::~sWeatherManager() {
    DDON_STUB("sWeatherManager::~sWeatherManager")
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

void sWeatherManager::setSyncGame(bool sync) {
    mbSyncGameTime = sync;
    mbSyncGameWeather = sync;
    mbSyncGameMoonAge = sync;
}

__attribute__((weak)) void sWeatherManager::updatePtr() {
    DDON_STUB("sWeatherManager::updatePtr")
    /* stub */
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

void sWeatherManager::releaseEnvMapTexture() {
    // Approximate from the ELF
    sEnvMapManager* t0 = sEnvMapManager::mpInstance;
    if (t0 == nullptr) {
        return;
    }
    sEnvMapManager::cManageEnvMapBase* t1 = t0->mapManagedEnvMap[0];
    if (t1 != nullptr) {
        t1->setTexture(static_cast<rTexture*>(nullptr));
        sEnvMapManager* t3 = sEnvMapManager::mpInstance;
        sEnvMapManager::cManageEnvMapBase* t4 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
        if (t4 != nullptr) {
            t4->setTexture(static_cast<rTexture*>(nullptr));
            sEnvMapManager* t6 = sEnvMapManager::mpInstance;
            if (t6 != nullptr) {
                sEnvMapManager::cManageEnvMapBase* t7 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[0];
                if (t7 != nullptr) {
                    t7->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    sEnvMapManager* t9 = sEnvMapManager::mpInstance;
                    sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                    if (t10 != nullptr) {
                        t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    }
                } else {
                    sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                    if (t10 != nullptr) {
                        t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    }
                }
            }
        } else {
            if (t3 != nullptr) {
                sEnvMapManager::cManageEnvMapBase* t7 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[0];
                if (t7 != nullptr) {
                    t7->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    sEnvMapManager* t9 = sEnvMapManager::mpInstance;
                    sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                    if (t10 != nullptr) {
                        t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    }
                } else {
                    sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                    if (t10 != nullptr) {
                        t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    }
                }
            }
        }
    } else {
        sEnvMapManager::cManageEnvMapBase* t4 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
        if (t4 != nullptr) {
            t4->setTexture(static_cast<rTexture*>(nullptr));
            sEnvMapManager* t6 = sEnvMapManager::mpInstance;
            if (t6 != nullptr) {
                sEnvMapManager::cManageEnvMapBase* t7 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[0];
                if (t7 != nullptr) {
                    t7->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    sEnvMapManager* t9 = sEnvMapManager::mpInstance;
                    sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                    if (t10 != nullptr) {
                        t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    }
                } else {
                    sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                    if (t10 != nullptr) {
                        t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                    }
                }
            }
        } else {
            sEnvMapManager::cManageEnvMapBase* t7 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[0];
            if (t7 != nullptr) {
                t7->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                sEnvMapManager* t9 = sEnvMapManager::mpInstance;
                sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                if (t10 != nullptr) {
                    t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                }
            } else {
                sEnvMapManager::cManageEnvMapBase* t10 = (sEnvMapManager::mpInstance)->mapManagedEnvMap[1];
                if (t10 != nullptr) {
                    t10->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(nullptr));
                }
            }
        }
    }
}

void sWeatherManager::setEnvMapSkyForce(bool on) {
    mEnvMapSkyForce = on;
}

u32 sWeatherManager::getWeatherTime() const {
    return mWeatherTime;
}

u32 sWeatherManager::getWeatherTimeHour() const {
    return ((mWeatherTime / 1000u) % 0x15180u) / 3600u;
}

void sWeatherManager::setWeatherTimefromHMS(u32 hour, u32 min, u32 sec) {
    mIsReqWeatherTime = true;
    mReqWeatherTime = ((hour * 0x36EE80u) + (min * 60000u)) + (sec * 1000u);
}

__attribute__((weak)) void sWeatherManager::updateWeatherTime() {
    DDON_STUB("sWeatherManager::updateWeatherTime")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::updateSkyParam() {
    DDON_STUB("sWeatherManager::updateSkyParam")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::updateSkyParamNextWeather() {
    DDON_STUB("sWeatherManager::updateSkyParamNextWeather")
    /* stub */
}

bool sWeatherManager::isEnableSky() const {
    if (mpWeatherSky != nullptr) {
        return mpWeatherSky->mpResource != nullptr;
    } else {
        return false;
    }
}

sWeatherManager::WEATHER_PHASE sWeatherManager::getWeatherPhase() const {
    return static_cast<WEATHER_PHASE>(!(0.5f > mDayNightBlendRate));
}

void sWeatherManager::reqWeatherIDFix(u32 id) {
    if (mpWeatherParamInfoTbl.mpPtr != nullptr) {
        mReqWeatherID = static_cast<s32>((mpWeatherParamInfoTbl.mpPtr->getDataNum() == 0) ? 1u : id);
    } else {
        mReqWeatherID = 1;
    }
    mReqWeatherRate = 1.0f;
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

void sWeatherManager::setGrassFadeDistanceStage(f32 begin, f32 end) {
    mGrassReqFadeDistanceStage = true;
    mGrassFadeBeginDistanceStage = begin;
    mGrassFadeEndDistancStage = end;
}

void sWeatherManager::resetGrassFadeDistanceStage() {
    mGrassReqFadeDistanceStage = false;
    mGrassFadeBeginDistanceStage = 3000.0f;
    mGrassFadeEndDistancStage = 5000.0f;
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

f32 sWeatherManager::getEffectColorUpdateTime() const {
    return mEffectColorUpdateTime;
}

void sWeatherManager::setEffectColorUpdateTime(f32 val) {
    mEffectColorUpdateTime = val;
}

void sWeatherManager::resetEffectColorUpdateTime() {
    mEffectColorUpdateTime = 30.0f;
}

void sWeatherManager::resetWeather() {
    mWeatherID = -1;
}

__attribute__((weak)) void sWeatherManager::constructWeatherParam() {
    DDON_STUB("sWeatherManager::constructWeatherParam")
    /* stub */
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

void sWeatherManager::setWeatherID(s32 weatherID, f32 blend) {
    unsigned int v3_9;
    if (mpWeatherParamInfoTbl.mpPtr == nullptr) {
        v3_9 = 1;
    } else {
        if (mpWeatherParamInfoTbl.mpPtr->getDataNum() == 0) {
            v3_9 = 1;
        } else {
            rWeatherParamInfoTbl* v0_10 = mpWeatherParamInfoTbl.mpPtr;
            if (v0_10 == nullptr) {
                v3_9 = 1;
            } else {
                if (v0_10->getDataNum() == 0) {
                    v3_9 = 1;
                } else {
                    for (unsigned int i0_3 = 0;;) {
                        cWeatherParamInfo* t0 = v0_10->getData(i0_3);
                        if (t0 != nullptr) {
                            if (t0->mWeatherID == weatherID) {
                                v3_9 = weatherID;
                                mWeatherIDOld = mWeatherID;
                                mWeatherID = static_cast<s32>(v3_9);
                                mWeatherBlend = blend;
                                updateWeatherParamNowOld();
                                mWeatherChangeFrame = mpWeatherInfoNow->mToFrame;
                                changeWeatherScript(blend > 0.5f);
                                return;
                            }
                        }
                        if ((i0_3 + 1u) < v0_10->getDataNum()) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_9 = 1;
                }
            }
        }
    }
    mWeatherIDOld = mWeatherID;
    mWeatherID = static_cast<s32>(v3_9);
    mWeatherBlend = blend;
    updateWeatherParamNowOld();
    mWeatherChangeFrame = mpWeatherInfoNow->mToFrame;
    changeWeatherScript(blend > 0.5f);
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

__attribute__((weak)) void sWeatherManager::initWeatherCloud() {
    DDON_STUB("sWeatherManager::initWeatherCloud")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::initWeatherCloudSub(cWeatherParamInfo* pInfo) {
    DDON_STUB("sWeatherManager::initWeatherCloudSub")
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

f32 sWeatherManager::getWeatherSoundVolume() const {
    return mWeatherSoundVolumeSub;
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

__attribute__((weak)) void sWeatherManager::updateCustomWeather() {
    DDON_STUB("sWeatherManager::updateCustomWeather")
    /* stub */
}

void sWeatherManager::clearEventParams() {
    mOnEvent = false;
    mEventWeatherTime = 0;
}

__attribute__((weak)) void sWeatherManager::beginEventWeather() {
    DDON_STUB("sWeatherManager::beginEventWeather")
    /* stub */
}

void sWeatherManager::endEventWeather() {
    mOnEvent = false;
}

void sWeatherManager::clearQuestWeatherParams() {
    mOnQuestWeather = false;
}

__attribute__((weak)) void sWeatherManager::beginQuestWeather() {
    DDON_STUB("sWeatherManager::beginQuestWeather")
    /* stub */
}

void sWeatherManager::endQuestWeather() {
    mOnQuestWeather = false;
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

__attribute__((weak)) void sWeatherManager::setupWeatherStageUnit() {
    DDON_STUB("sWeatherManager::setupWeatherStageUnit")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::clearWeatherStageUnit() {
    DDON_STUB("sWeatherManager::clearWeatherStageUnit")
    /* stub */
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

void sWeatherManager::updateWeatherParamHemiLightBlend() {
    // Approximate from the ELF
    cWeatherParamInfo* p_now = mpWeatherParamNow;
    float t0 = 0.09f;
    float t1 = 0.108f;
    float t2 = 0.11f;
    float t3 = 0.039f;
    float t4 = 0.1118f;
    float t5 = 0.221f;
    if (p_now == nullptr) {
        cWeatherParamInfo* p_old = mpWeatherParamOld;
        if (p_old == nullptr) {
            f32 t18 = mWeatherBlend;
            float t19 = 1.0f;
            mHemiLightDayColorBlend.x = (t3 * t18) + (t3 * (t19 - t18));
            mHemiLightDayColorBlend.y = (t4 * t18) + (t4 * (t19 - t18));
            mHemiLightDayColorBlend.z = (t5 * t18) + (t5 * (t19 - t18));
            mHemiLightDayColorBlend.pad_ = 0.0f;
            mHemiLightDayRevColorBlend.x = (t0 * t18) + (t0 * (t19 - t18));
            mHemiLightDayRevColorBlend.y = (t1 * t18) + (t1 * (t19 - t18));
            mHemiLightDayRevColorBlend.z = (t2 * t18) + (t2 * (t19 - t18));
            mHemiLightDayRevColorBlend.pad_ = 0.0f;
            rFreeF32Tbl* p_info = mpWeatherInfoParam.mpPtr;
            if (p_info != nullptr) {
                bool t20 = mZoneIndoorLightIn;
                if (t20) {
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == 2) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = 2;
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    }
                } else {
                    s32 t21 = mWeatherMoonAge;
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == ((t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2))) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    }
                }
            }
        } else {
            f32 t12 = p_old->mLightHemiDayColor.x;
            f32 t13 = p_old->mLightHemiDayColor.y;
            f32 t14 = p_old->mLightHemiDayColor.z;
            f32 t15 = p_old->mLightHemiDayRevColor.x;
            f32 t16 = p_old->mLightHemiDayRevColor.y;
            f32 t17 = p_old->mLightHemiDayRevColor.z;
            f32 t18 = mWeatherBlend;
            float t19 = 1.0f;
            mHemiLightDayColorBlend.x = (t3 * t18) + (t12 * (t19 - t18));
            mHemiLightDayColorBlend.y = (t4 * t18) + (t13 * (t19 - t18));
            mHemiLightDayColorBlend.z = (t5 * t18) + (t14 * (t19 - t18));
            mHemiLightDayColorBlend.pad_ = 0.0f;
            mHemiLightDayRevColorBlend.x = (t0 * t18) + (t15 * (t19 - t18));
            mHemiLightDayRevColorBlend.y = (t1 * t18) + (t16 * (t19 - t18));
            mHemiLightDayRevColorBlend.z = (t2 * t18) + (t17 * (t19 - t18));
            mHemiLightDayRevColorBlend.pad_ = 0.0f;
            rFreeF32Tbl* p_info = mpWeatherInfoParam.mpPtr;
            if (p_info != nullptr) {
                bool t20 = mZoneIndoorLightIn;
                if (t20) {
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == 2) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = 2;
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    }
                } else {
                    s32 t21 = mWeatherMoonAge;
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == ((t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2))) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    }
                }
            }
        }
    } else {
        f32 t6 = p_now->mLightHemiDayColor.x;
        f32 t7 = p_now->mLightHemiDayColor.y;
        f32 t8 = p_now->mLightHemiDayColor.z;
        f32 t9 = p_now->mLightHemiDayRevColor.x;
        f32 t10 = p_now->mLightHemiDayRevColor.y;
        f32 t11 = p_now->mLightHemiDayRevColor.z;
        cWeatherParamInfo* p_old = mpWeatherParamOld;
        if (p_old == nullptr) {
            f32 t18 = mWeatherBlend;
            float t19 = 1.0f;
            mHemiLightDayColorBlend.x = (t3 * (t19 - t18)) + (t6 * t18);
            mHemiLightDayColorBlend.y = (t4 * (t19 - t18)) + (t7 * t18);
            mHemiLightDayColorBlend.z = (t5 * (t19 - t18)) + (t8 * t18);
            mHemiLightDayColorBlend.pad_ = 0.0f;
            mHemiLightDayRevColorBlend.x = (t0 * (t19 - t18)) + (t9 * t18);
            mHemiLightDayRevColorBlend.y = (t1 * (t19 - t18)) + (t10 * t18);
            mHemiLightDayRevColorBlend.z = (t2 * (t19 - t18)) + (t11 * t18);
            mHemiLightDayRevColorBlend.pad_ = 0.0f;
            rFreeF32Tbl* p_info = mpWeatherInfoParam.mpPtr;
            if (p_info != nullptr) {
                bool t20 = mZoneIndoorLightIn;
                if (t20) {
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == 2) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = 2;
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    }
                } else {
                    s32 t21 = mWeatherMoonAge;
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == ((t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2))) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    }
                }
            }
        } else {
            f32 t12 = p_old->mLightHemiDayColor.x;
            f32 t13 = p_old->mLightHemiDayColor.y;
            f32 t14 = p_old->mLightHemiDayColor.z;
            f32 t15 = p_old->mLightHemiDayRevColor.x;
            f32 t16 = p_old->mLightHemiDayRevColor.y;
            f32 t17 = p_old->mLightHemiDayRevColor.z;
            f32 t18 = mWeatherBlend;
            float t19 = 1.0f;
            mHemiLightDayColorBlend.x = (t6 * t18) + (t12 * (t19 - t18));
            mHemiLightDayColorBlend.y = (t7 * t18) + (t13 * (t19 - t18));
            mHemiLightDayColorBlend.z = (t8 * t18) + (t14 * (t19 - t18));
            mHemiLightDayColorBlend.pad_ = 0.0f;
            mHemiLightDayRevColorBlend.x = (t9 * t18) + (t15 * (t19 - t18));
            mHemiLightDayRevColorBlend.y = (t10 * t18) + (t16 * (t19 - t18));
            mHemiLightDayRevColorBlend.z = (t11 * t18) + (t17 * (t19 - t18));
            mHemiLightDayRevColorBlend.pad_ = 0.0f;
            rFreeF32Tbl* p_info = mpWeatherInfoParam.mpPtr;
            if (p_info != nullptr) {
                bool t20 = mZoneIndoorLightIn;
                if (t20) {
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == 2) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = 2;
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = 2;
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = 2;
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = 2;
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = 2;
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = 2;
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = 2;
                            }
                        }
                    }
                } else {
                    s32 t21 = mWeatherMoonAge;
                    u32 t22 = mOldWeatherMoonAgeType;
                    if (t22 == ((t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2))) {
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    } else {
                        mHemiMoonAgeBlend = 0.0f;
                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                        u32 t23 = MtCRC::getCRC("MOON_HEMI_MOON_OTHER", 0xFFFFFFFFu);
                        f32 t24 = p_info->getTagF32(t23, 0.0f);
                        bool t25 = mZoneIndoorLightIn;
                        if (!t25) {
                            s32 t26 = mWeatherMoonAge;
                            if (t26 == 15) {
                                u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_FULL", 0xFFFFFFFFu);
                                f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                float t29 = 1.0f;
                                f32 rate = mHemiMoonAgeBlend;
                                if (t29 > rate) {
                                    f32 t30 = mHemiMoonAgeChgFrame;
                                    f32 t31 = mHemiMoonAgeRate;
                                    sMain* t32 = sMain::getInstance();
                                    f32 t33 = t32->mDeltaTime;
                                    mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                    mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                } else {
                                    mHemiMoonAgeRate = moon_rate;
                                    mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                }
                            } else {
                                if (t26 == 0) {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_NEW", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                } else {
                                    u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                                    f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                                    float t29 = 1.0f;
                                    f32 rate = mHemiMoonAgeBlend;
                                    if (t29 > rate) {
                                        f32 t30 = mHemiMoonAgeChgFrame;
                                        f32 t31 = mHemiMoonAgeRate;
                                        sMain* t32 = sMain::getInstance();
                                        f32 t33 = t32->mDeltaTime;
                                        mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                        mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    } else {
                                        mHemiMoonAgeRate = moon_rate;
                                        mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                                    }
                                }
                            }
                        } else {
                            u32 t27 = MtCRC::getCRC("MOON_HEMI_RATE_OTHER", 0xFFFFFFFFu);
                            f32 moon_rate = p_info->getTagF32(t27, 0.0f);
                            float t29 = 1.0f;
                            f32 rate = mHemiMoonAgeBlend;
                            if (t29 > rate) {
                                f32 t30 = mHemiMoonAgeChgFrame;
                                f32 t31 = mHemiMoonAgeRate;
                                sMain* t32 = sMain::getInstance();
                                f32 t33 = t32->mDeltaTime;
                                mHemiMoonAgeBlend = rate + (t33 * (t29 / t30));
                                mHemiMoonAgeRate = t31 + (rate * (moon_rate - t31));
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            } else {
                                mHemiMoonAgeRate = moon_rate;
                                mOldWeatherMoonAgeType = (t21 == 15) ? 1u : static_cast<unsigned int>((t21 != 0) * 2);
                            }
                        }
                    }
                }
            }
        }
    }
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
    // Approximate from the ELF
    if (!mOnEvent) {
        if (mOnQuestWeather && mBlendWeather.mCustomFlag.check(4u)) {
            MtFloat2 ret;
            ret.x = mBlendWeather.mCustomShadowAtten.x;
            ret.y = mBlendWeather.mCustomShadowAtten.y;
            return ret;
        }
        if (enableNight) {
            MtFloat2 ret;
            ret.x = dayAtten.x + (mDayNightBlendRate * (nightAtten.x - dayAtten.x));
            ret.y = dayAtten.y + (mDayNightBlendRate * (nightAtten.y - dayAtten.y));
            return ret;
        } else {
            MtFloat2 ret;
            ret.x = dayAtten.x;
            ret.y = dayAtten.y;
            return ret;
        }
    } else {
        if (mBlendWeather.mCustomFlag.check(4u)) {
            MtFloat2 ret;
            ret.x = mBlendWeather.mCustomShadowAtten.x;
            ret.y = mBlendWeather.mCustomShadowAtten.y;
            return ret;
        } else {
            if (enableNight) {
                MtFloat2 ret;
                ret.x = dayAtten.x + (mDayNightBlendRate * (nightAtten.x - dayAtten.x));
                ret.y = dayAtten.y + (mDayNightBlendRate * (nightAtten.y - dayAtten.y));
                return ret;
            } else {
                MtFloat2 ret;
                ret.x = dayAtten.x;
                ret.y = dayAtten.y;
                return ret;
            }
        }
    }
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

__attribute__((weak)) void sWeatherManager::updateSkyParamEnvMap() {
    DDON_STUB("sWeatherManager::updateSkyParamEnvMap")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::updateWeatherFogParamBlend() {
    DDON_STUB("sWeatherManager::updateWeatherFogParamBlend")
    /* stub */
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

__attribute__((weak)) void sWeatherManager::updateWaterReflectionRate() {
    DDON_STUB("sWeatherManager::updateWaterReflectionRate")
    /* stub */
}

__attribute__((weak)) void sWeatherManager::updateEffectColorParam() {
    DDON_STUB("sWeatherManager::updateEffectColorParam")
    /* stub */
}

__attribute__((weak)) cZoneIndoorHandle sWeatherManager::addZoneIndoorRes(rZone* pComZone, rZone* pScrZone, rZone* pEfcZone, const MtVector3& pos) {
    DDON_STUB("sWeatherManager::addZoneIndoorRes")
    __builtin_unreachable();
}

__attribute__((weak)) cZoneIndoorHandle sWeatherManager::addZoneIndoorRes(rZone* pComZone, rZone* pScrZone, rZone* pEfcZone, const MtVector3& pos, const MtQuaternion& quat) {
    DDON_STUB("sWeatherManager::addZoneIndoorRes")
    __builtin_unreachable();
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

__attribute__((weak)) void sWeatherManager::updateZoneIndoor() {
    DDON_STUB("sWeatherManager::updateZoneIndoor")
    /* stub */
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

void sWeatherManager::setSoundAmbientRes(rSoundRequest* pRes) {
    mpZoneIndoorSoundAmbientRes.setPtr(pRes);
}

void sWeatherManager::releaseSoundAmbientRes() {
    mpZoneIndoorSoundAmbientRes.setPtr(static_cast<rSoundRequest*>(nullptr));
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

inline sWeatherManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sWeatherManager::MyDTI sWeatherManager::DTI("sWeatherManager", &::cSystem::DTI, 8240ul, 0u, 0u);

sWeatherManager* sWeatherManager::mpInstance;

MtObject* sWeatherManager::MyDTI::newInstance() const {
    return new (16u) sWeatherManager;
}

template MtTypedArray<uSkyCloudModel>::~MtTypedArray();

