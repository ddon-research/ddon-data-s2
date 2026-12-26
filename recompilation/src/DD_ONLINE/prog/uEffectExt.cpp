// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uEffectExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtCollisionDefine.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cEffect.h"
#include "../../XFramework/cParticle.h"
#include "../../XFramework/cParticleGenerator.h"
#include "../../XFramework/cParticleManager.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerEffect.h"
#include "cZoneListenerMulti.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rEffectList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uBaseEffect.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uEffect.h"
#include "../../XFramework/uEffectLight.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uSky.h"
#include "uSkyExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEffectExt::getDTI() const {
    return uEffectExt::DTI;
}

void* uEffectExt::operator new(size_t sz, u32 align) {
    return uEffectExt::getAllocator()->memAlloc(sz, align, uEffectExt::DTI.getID());
}

uEffectExt::uEffectExt() {
    mpNext = nullptr;
    mUniqueID = static_cast<u64>(-1);
    mpGroupNext = nullptr;
    mGroupID = static_cast<u64>(-1);
    mpHandle = nullptr;
    mGroupNo = 0;
    setParentActor(nullptr, false, false);
    setCustomWorkRateType(2);
    mUnitEndType = 1;
    mDeltaTimeCoefEx = 1.0f;
    mColorUpdateTime = 30.0f;
    mQuakeCancel = false;
    mLanternCancel = false;
    mQuakeType = 0;
    mFollowSunDist = 500000.0f;
    mFollowMoonDist = 500000.0f;
    mZoneCorrectType = 0;
    mTransparencyExt = mTransparencyCoefBuffer = 1.0f;
    mEnableMotSync = 0;
    mMotSyncBlendIndex = 0;
    mMotSyncMotionNo = 0xffff;
    mMotSyncStartFrame = mMotSyncEndFrame = 0.0f;
    mMotSyncLeaveFlag = mMotSyncFreeSpeedFlag = false;
    mParentBaseModelFlag = 0;
    mParentTransparency = 1;
    mFollowSun = 0;
    mFollowMoon = 0;
    mColorUpdate = 0;
    mColorUpdateDistCancel = 0;
    mZoneCheckGenerator = 0;
    mZoneUnitColor = 0;
    mZoneUpdateFlag = 0;
    mFineWeatherOff = 0;
    mCloudyWeatherOff = 0;
    mRainWeatherOff = 0;
    mCameraEventOff = 0;
    mEventKill = 0;
    mDayNightBlendOff = 0;
    mDayNightBlendOffN = 0;
    mParentDrawModeDefault = 1;
    mPrtDrawModeDefaultReq = 0;
    mWeatherOnBit.clear(0xff);
    mInDoorScrlEfcOn = 1;
    mInDoorScrlEfcRate = 1.0f;
    setDrawView(1);
    mbLighting = false;
    for (u32 i = 0; i < LIGHT_INF_NUM; i++) {
        mLightInf[i] = 0x100;
    }
    mLightColor = MtColor::Black;
    mLightInten = 0.0f;
    setCreateCost(0);
    mProcessTransparencyCoef = 1.0f;
    mProcessReduceFlag = 0;
    mFinishFadeOutFrame = 0.0f;
    mFinishFadeOutPassage = 0.0f;
    mOthersTransparencyPercentage = 100.0f;
    mEpvPos = MtVector3::Zero;
    mRDCFC.init(this);
}

__attribute__((noinline)) uEffectExt::~uEffectExt() {
    DDON_STUB("uEffectExt::~uEffectExt")
    /* stub */
}

void uEffectExt::setup() {
    this->cUnit::setup();
    mParentBaseModelFlag = 0;
    if (mpParent != nullptr) {
        const MtDTI& t0 = mpParent->getDTI();
        MT_CTSTR v0_1 = uBaseModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                mParentBaseModelFlag = 1;
                break;
            }
        }
    }
    if ((mUnitGroup & 0x100008000000000ul) == 0) {
        sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), getUnitGroup() | (sUnitExt::GPT_EFFECT));
    }
    buildCorrectColorFromZone();
    setupLightInf();
    setCameraQuake();
    resetEffectKind();
}

__attribute__((weak)) void uEffectExt::move() {
    DDON_STUB("uEffectExt::move")
    /* stub */
}

void uEffectExt::sync() {
    this->uEffect::sync();
}

__attribute__((weak)) void uEffectExt::moveAfter() {
    DDON_STUB("uEffectExt::moveAfter")
    /* stub */
}

void uEffectExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    unsigned int v3_0;
    if (mpParent != nullptr) {
        if (sUnit::getInstance() != nullptr) {
            if (!sUnit::getInstance()->isGroupDraw(static_cast<const cUnit*>(mpParent))) {
                return;
            }
        }
        unsigned int v2_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 652);
        if ((mParentTransparency & 1u) != 0) {
            if (((mpParent->mBeFlag & 7u) != 2) || ((mpParent->mUnitAttr & 18u) != 18)) {
                return;
            } else {
                v3_0 = v2_0;
            }
        } else {
            v3_0 = v2_0;
        }
    } else {
        v3_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 652);
    }
    unsigned int v5_0;
    if ((v3_0 & 32u) != 0) {
        if (sWeatherManager::getInstance() != nullptr) {
            if (0.0f >= sWeatherManager::getInstance()->getTransparencyLensFlare()) {
                return;
            } else {
                v5_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 652);
            }
        } else {
            v5_0 = v3_0;
        }
    } else {
        v5_0 = v3_0;
    }
    unsigned int v7_0;
    if ((v5_0 & 0x40000u) != 0) {
        if (sWeatherManager::getInstance() != nullptr) {
            if (0.0f >= sWeatherManager::getInstance()->getTransparencyMoonEffect()) {
                return;
            } else {
                v7_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 652);
            }
        } else {
            v7_0 = v5_0;
        }
    } else {
        v7_0 = v5_0;
    }
    if (((v7_0 >> 8) & 64u) != 0) {
        static_cast<sCameraExt*>(sCamera::getInstance())->isPlayerTargetCamera();
    }
    this->uEffect::draw(pDraw);
}

void uEffectExt::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uEffectExt::createProperty(MtPropertyList& s) {
    this->uEffect::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpParentActor", reinterpret_cast<MtObject* *>(&mpParentActor), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mHitStopMode", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getHitStopMode), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setHitStopMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mWorkRateMode", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getWorkRateMode), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setWorkRateMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCustomWorkRateType", &mCustomWorkRateType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTimeCoefEx", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getDeltaTimeCoefEx), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setDeltaTimeCoefEx), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "CCTransparency", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getCCTransparency), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setCCTransparency), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "CorrectColorRate", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getCorrectColorRate), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setCorrectColorRate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "CorrectColorAlpha", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getCorrectColorAlpha), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setCorrectColorAlpha), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "CorrectColor", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getCorrectColor), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setCorrectColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Follow Sun", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getFollowSunFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setFollowSunFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFollowSunDist", &mFollowSunDist, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Follow Moon", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getFollowMoon), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setFollowMoon), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "FineWeatherOff", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getFineWeatherOffFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setFineWeatherOffFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "CloudyWeatherOff", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getCloudyWeatherOffFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setCloudyWeatherOffFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "RainWeatherOff", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getRainWeatherOffFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setRainWeatherOffFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Zone Check Generator", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getZoneCheckGeneratorFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setZoneCheckGeneratorFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Color Update", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getColorUpdateFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setColorUpdateFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Color Update Dist Cancel", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getColorUpdateDistCancelFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setColorUpdateDistCancelFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mColorUpdateTime", &mColorUpdateTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mParentBaseModelFlag", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getParentBaseModelFlag), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setParentBaseModelFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mParentTransparency", reinterpret_cast<MT_MFUNC>(&::uEffectExt::getParentTransparency), reinterpret_cast<MT_MFUNC>(&::uEffectExt::setParentTransparency), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRDCFC.mDispCtrlFlag", &mRDCFC.mDispCtrlFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRDCFC.mApplicationRate", &mRDCFC.mApplicationRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEpvPos", &mEpvPos, 0u, 0u);
}

MtUI* uEffectExt::createUI(MtProperty& prop) {
    return this->uEffect::createUI(prop);
}

void uEffectExt::updateDeltaTimeRate() {
    f32 t0 = mBaseFps;
    f32 t1 = mDeltaTimeCoef;
    f32 t2 = mDeltaTime;
    f32 t3 = sEffect::getInstance()->getFps();
    mDeltaTimeRate = !(((t1 * t2) * (t0 / t3)) > 4.99f) ? ((t1 * t2) * (t0 / t3)) : 4.99f;
}

void uEffectExt::updateParentPtr() {
    if (mpParent != nullptr) {
        if (!mpParent->isEnable()) {
            mpParent = nullptr;
        }
    }
    if (mpParentActor == nullptr) {
        return;
    }
    if (mpParentActor->isEnable()) {
        return;
    }
    mpParentActor = nullptr;
}

static auto ddon_emit_0x01ad6170 __attribute__((used)) = &uEffectExt::setHitStopMode;

static auto ddon_emit_0x01ad6160 __attribute__((used)) = &uEffectExt::getHitStopMode;

static auto ddon_emit_0x01ad6190 __attribute__((used)) = &uEffectExt::setWorkRateMode;

static auto ddon_emit_0x01ad6130 __attribute__((used)) = &uEffectExt::getWorkRateMode;

void uEffectExt::setParentActor(uDDOModel* pParent, bool Flg0, bool Flg1) {
    mpParentActor = pParent;
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 652) = static_cast<unsigned int>((static_cast<unsigned long>(static_cast<long>(Flg1) * 2) | static_cast<unsigned long>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 652)) & 0xFFFFFFFCu)) | static_cast<unsigned long>(Flg0));
}

static auto ddon_emit_0x01ad6610 __attribute__((used)) = &uEffectExt::setParentBaseModelFlag;

static auto ddon_emit_0x01ad6600 __attribute__((used)) = &uEffectExt::getParentBaseModelFlag;

static auto ddon_emit_0x01ad6640 __attribute__((used)) = &uEffectExt::setParentTransparency;

static auto ddon_emit_0x01ad6630 __attribute__((used)) = &uEffectExt::getParentTransparency;

__attribute__((weak)) void uEffectExt::setGeneralCorrectColor(const MtColor& color, f32 rate, f32 alpha_rate, u32 mode) {
    DDON_STUB("uEffectExt::setGeneralCorrectColor")
    /* stub */
}

static auto ddon_emit_0x01ad61b0 __attribute__((used)) = &uEffectExt::getDeltaTimeCoefEx;

static auto ddon_emit_0x01ad61c0 __attribute__((used)) = &uEffectExt::setDeltaTimeCoefEx;

static auto ddon_emit_0x01ad61f0 __attribute__((used)) = &uEffectExt::setCCTransparency;

static auto ddon_emit_0x01ad61d0 __attribute__((used)) = &uEffectExt::getCCTransparency;

void uEffectExt::setLanternCancel() {
    mLanternCancel = false;
}

static auto ddon_emit_0x01ad64a0 __attribute__((used)) = &uEffectExt::setFollowSunFlag;

static auto ddon_emit_0x01ad6140 __attribute__((used)) = &uEffectExt::getFollowSunFlag;

static auto ddon_emit_0x01ad64c0 __attribute__((used)) = &uEffectExt::setFollowMoon;

static auto ddon_emit_0x01ad6150 __attribute__((used)) = &uEffectExt::getFollowMoon;

static auto ddon_emit_0x01ad6580 __attribute__((used)) = &uEffectExt::setZoneCheckGeneratorFlag;

static auto ddon_emit_0x01ad6570 __attribute__((used)) = &uEffectExt::getZoneCheckGeneratorFlag;

void uEffectExt::setZoneUnitColorFlag() {
    if (strstr(getEffectListPath(), "\\st\\") != nullptr) {
        mZoneUnitColor = 0;
    } else {
        if (strstr(getEffectListPath(), "\\ev\\") != nullptr) {
            mZoneUnitColor = 0;
        } else {
            if (strstr(getEffectListPath(), "\\ui\\title\\") != nullptr) {
                mZoneUnitColor = 0;
            } else {
                mZoneUnitColor = 1;
            }
        }
    }
}

static auto ddon_emit_0x01ad65b0 __attribute__((used)) = &uEffectExt::setColorUpdateFlag;

static auto ddon_emit_0x01ad65a0 __attribute__((used)) = &uEffectExt::getColorUpdateFlag;

static auto ddon_emit_0x01ad65e0 __attribute__((used)) = &uEffectExt::setColorUpdateDistCancelFlag;

static auto ddon_emit_0x01ad65d0 __attribute__((used)) = &uEffectExt::getColorUpdateDistCancelFlag;

static auto ddon_emit_0x01ad64f0 __attribute__((used)) = &uEffectExt::setFineWeatherOffFlag;

static auto ddon_emit_0x01ad64e0 __attribute__((used)) = &uEffectExt::getFineWeatherOffFlag;

static auto ddon_emit_0x01ad6520 __attribute__((used)) = &uEffectExt::setCloudyWeatherOffFlag;

static auto ddon_emit_0x01ad6510 __attribute__((used)) = &uEffectExt::getCloudyWeatherOffFlag;

static auto ddon_emit_0x01ad6550 __attribute__((used)) = &uEffectExt::setRainWeatherOffFlag;

static auto ddon_emit_0x01ad6540 __attribute__((used)) = &uEffectExt::getRainWeatherOffFlag;

void uEffectExt::setWeatherOnFlag(const cWeatherFlag& flag) {
    mWeatherOnBit = flag;
}

void uEffectExt::setCameraQuake() {
    if (mQuakeCancel) {
        return;
    }
    if (mQuakeType == 0) {
        return;
    }
    uCamera* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
    if (pCamera != nullptr) {
        uCameraGame* pCameraGame = static_cast<uCameraGame*>(pCamera->cast(uCameraGame::DTI));
        if (pCameraGame != nullptr) {
            sEffectExt::cEfcCameraQuakeData ECQ = static_cast<sEffectExt*>(sEffect::getInstance())->getCameraQuakeParam(mQuakeType);
            pCameraGame->setQuake(ECQ.mTaskNo, ECQ.mHeadTime / 30.0f, ECQ.mMainTime / 30.0f, ECQ.mTailTime / 30.0f, ECQ.mMagunitude, getPos(), ECQ.mRadius, ECQ.mSpread, ECQ.mDamping, ECQ.mPeriod, ECQ.mRoll, ECQ.mBalance, ECQ.mbAsync, 0.1f, 0.1f, 0.1f, 0.5f, cCameraQuake::EASE_LINER, cCameraQuake::EASE_LINER);
        }
    }
}

__attribute__((weak)) void uEffectExt::buildCorrectColorFromZone() {
    DDON_STUB("uEffectExt::buildCorrectColorFromZone")
    /* stub */
}

__attribute__((weak)) void uEffectExt::updateCorrectColor() {
    DDON_STUB("uEffectExt::updateCorrectColor")
    /* stub */
}

__attribute__((weak)) void uEffectExt::buildWindParamFromZone() {
    DDON_STUB("uEffectExt::buildWindParamFromZone")
    /* stub */
}

uEffect* uEffectExt::openEffect() {
    uEffectExt* pNewUnit = new (16u) uEffectExt;
    if (pNewUnit != nullptr) {
        pNewUnit->setSucceedParam(this);
    }
    return pNewUnit;
}

bool uEffectExt::createGenerator() {
    mZoneUpdateFlag = 1;
    return this->uEffect::createGenerator();
}

void uEffectExt::initParticleCustom(cParticleGenerator* pGenerator, cParticle* pParticle, f32 LifeRate) {
    rEffectList::EFL_PARTICLE_CUSTOM* pCustomParam = static_cast<rEffectList::EFL_PARTICLE_CUSTOM*>(pGenerator->getParticleParam());
    switch (pCustomParam->CustomType) {
        case 0: {
            if (mQuakeCancel) {
                break;
            }
            s32* pS = pCustomParam->CustomParamS;
            f32* pF = pCustomParam->CustomParamF;
            u32 bFlag = pCustomParam->CustomFlag;
            MtVector3 magnitude(pF[0], pF[1], pF[2]);
            MtVector3 pos = pGenerator->getWorldPos();
            uCamera* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getMainCamera();
            if (pCamera != nullptr) {
                uCameraGame* pCameraCtrl = static_cast<uCameraGame*>(pCamera->cast(uCameraGame::DTI));
                if (pCameraCtrl != nullptr) {
                    pCameraCtrl->setQuake(cCameraQuake::QUAKE_TASK_EFF_0, pS[0] / 30.0f, pS[1] / 30.0f, pS[2] / 30.0f, magnitude, pos, pF[3], pF[4], pF[5], pS[3] / 30.0f, pF[6], pF[7], (bFlag & 1) != 0, 0.1f, 0.1f, 0.1f, 0.5f, cCameraQuake::EASE_LINER, cCameraQuake::EASE_LINER);
                }
            }
            break;
        }
    }
}

bool uEffectExt::moveParticleCustom(cParticleGenerator* pGenerator, cParticle* pParticle) {
    return false;
}

__attribute__((weak)) void uEffectExt::correctColorIntensity(cParticleGenerator* pGenerator, MtColor* pColor, u32 ColorNum, u32* pIntensity) {
    DDON_STUB("uEffectExt::correctColorIntensity")
    /* stub */
}

u32 uEffectExt::updateParticlePosForce(u32 ForceType, f32 ForceRate, const MtVector3& ForceVec, MtVector3& Pos) {
    if (ForceType == 1) {
        CORRECT_WIND_PARAM::ZONE_WIND_PARAM* pZoneParam = mCorrectWindParam.mpZoneWindParam;
        if (pZoneParam != nullptr) {
            if ((pZoneParam->mFlag & 1u) != 0) {
                const f32 t0 = ForceVec.y;
                const f32 t1 = ForceVec.z;
                f32 t2 = pZoneParam->mDirection.y;
                f32 t3 = pZoneParam->mDirection.z;
                Pos.x = Pos.x + (ForceRate * (ForceVec.x + pZoneParam->mDirection.x));
                Pos.y = Pos.y + (ForceRate * (t0 + t2));
                Pos.z = Pos.z + (ForceRate * (t1 + t3));
                Pos.pad_ = 0.0f;
                return 0;
            } else {
                const f32 t4 = ForceVec.y;
                const f32 t5 = ForceVec.z;
                Pos.x = Pos.x + (ForceVec.x * ForceRate);
                Pos.y = Pos.y + (t4 * ForceRate);
                Pos.z = Pos.z + (t5 * ForceRate);
                Pos.pad_ = 0.0f;
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uEffectExt::checkCollisionLine(sCollision::TriangleInfo* pTriangleInfo, u32* pPtclFlag, const MtLineSegment& LineSegment, rEffectList::EFL_PARAM_COLL* pCollParam) {
    if (LineSegment.isDegeneracy(FLT_EPSILON)) {
        return 0;
    }
    u32 hitFlag = static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(LineSegment, false, pTriangleInfo, sEffect::getInstance()->getCollisionParam());
    return hitFlag;
}

u32 uEffectExt::checkCollsionSphere(sCollision::TriangleInfo* pTriangleInfo, u32* pPtclFlag, MtVector3& Pos, const MtVector3& OldPos, f32 Radius, rEffectList::EFL_PARAM_COLL* pCollParam) {
    u32 hitFlag = sCollision::getInstance()->castConvex(Pos, OldPos, MtSphere(MtVector3::Zero, Radius), pTriangleInfo, sEffect::getInstance()->getCollisionParam());
    return hitFlag;
}

u32 uEffectExt::setCollBounceReaction(rEffectList::EFL_PARAM_COLL* pCollParam, sCollision::TriangleInfo* pInfo, u32 Attribute) {
    return 0;
}

u32 uEffectExt::setCollFinishReaction(rEffectList::EFL_PARAM_COLL* pCollParam, sCollision::TriangleInfo* pInfo, u32 Attribute) {
    return 0;
}

u32 uEffectExt::getCollBounceMaterialFlag(sCollision::TriangleInfo* pTriangleInfo) const {
    u32 materialFlag = static_cast<sEffectExt*>(sEffect::getInstance())->getEffectAttributeBit(pTriangleInfo);
    return materialFlag & (~static_cast<sEffectExt*>(sEffect::getInstance())->getCancelEfcAtrBit(materialFlag, static_cast<uDDOModel*>(nullptr), static_cast<rEffectProvider::EffectParam*>(nullptr), pTriangleInfo, false));
}

u32 uEffectExt::getCollFinishMaterialFlag(sCollision::TriangleInfo* pTriangleInfo) const {
    u32 materialFlag = static_cast<sEffectExt*>(sEffect::getInstance())->getEffectAttributeBit(pTriangleInfo);
    return materialFlag & (~static_cast<sEffectExt*>(sEffect::getInstance())->getCancelEfcAtrBit(materialFlag, static_cast<uDDOModel*>(nullptr), static_cast<rEffectProvider::EffectParam*>(nullptr), pTriangleInfo, false));
}

f32 uEffectExt::correctModelEnvMapPower(cParticleGenerator* pGenerator, const MtVector3& Pos, f32 OrgEnvMapPower) {
    if (mCorrectColorParam.mpZoneParam != nullptr) {
        if ((&mCorrectColorParam.mpZoneParam[pGenerator->mManagerNo]) != nullptr) {
            if ((mCorrectColorParam.mpZoneParam[pGenerator->mManagerNo].mFlag & 1u) != 0) {
                return mCorrectColorParam.mpZoneParam[pGenerator->mManagerNo].mEnvMapPowerScale * OrgEnvMapPower;
            }
        }
    }
    return OrgEnvMapPower;
}

MtVector4 uEffectExt::correctFilterColor(cParticleGenerator* pGenerator, const MtVector3& Pos, const MtVector4& OrgColor) {
    MtVector4 color = OrgColor * getTransparency();
    return color;
}

__attribute__((weak)) MtVector3 uEffectExt::correctLightColor(cParticleGenerator* pGenerator, const MtVector3& Pos, const MtVector3& OrgColor) {
    DDON_STUB("uEffectExt::correctLightColor")
    __builtin_unreachable();
}

void uEffectExt::requestSoundSe(cParticleManager* pManager) {
    rSoundRequest* pSoundRequest = pManager->getSoundRequest();
    if (pSoundRequest != nullptr) {
        const bool t5 = (pManager->mSeOptionFlag & rEffectList::SE_OPTION_FLAG_FOLLOW_OFF) != 0;
        sSoundExt* t2 = static_cast<sSoundExt*>(sSound::getInstance());
        const u32 t1 = pManager->mSeReqNo;
        if (t5) {
            const MtVector4& t3 = reinterpret_cast<const MtMatrix*>(pManager->mpJoint)->m[3];
            MtVector3 t4(t3.x, t3.y, t3.z);
            t4.pad_ = t3.w;
            t2->requestSe(pSoundRequest, t1, reinterpret_cast<uintptr>(pManager), t4, 0u, nullptr, nullptr);
        } else {
            t2->requestSe(pSoundRequest, t1, reinterpret_cast<uintptr>(pManager), this, pManager->getJointNo(), 0u, nullptr, nullptr);
        }
    }
}

void uEffectExt::stopSoundSe(cParticleManager* pManager) {
    rSoundRequest* pSoundRequest = pManager->getSoundRequest();
    if (pSoundRequest != nullptr) {
        if ((mStatus & STATUS_SE_STOP) != 0) {
            sSound::getInstance()->stopSe(pSoundRequest, pManager->mSeReqNo, reinterpret_cast<uintptr>(pManager), false);
        } else if (((pManager->mSeOptionFlag & rEffectList::SE_OPTION_FLAG_SYNCHRO_KEY_OFF) != 0) || sSound::getInstance()->getSeIsLoop(pSoundRequest, pManager->mSeReqNo)) {
            static_cast<sSoundExt*>(sSound::getInstance())->keyOffSe(pSoundRequest, pManager->mSeReqNo, reinterpret_cast<uintptr>(pManager), sSoundExt::SE_SEARCH_KEY_ALL);
        }
    }
}

__attribute__((weak)) bool uEffectExt::checkEffectList(u32 ListNo) {
    DDON_STUB("uEffectExt::checkEffectList")
    return {};
}

__attribute__((weak)) void uEffectExt::storeColorParamFromZone(u32 no, const MtVector3& ckPos, u32 correctType) {
    DDON_STUB("uEffectExt::storeColorParamFromZone")
    /* stub */
}

__attribute__((weak)) void uEffectExt::updateCorrectColorParam(u32 no, const MtVector3& ckPos) {
    DDON_STUB("uEffectExt::updateCorrectColorParam")
    /* stub */
}

__attribute__((weak)) void uEffectExt::correctColorIntensitySub(const uEffectExt::stColor16& color, const uEffectExt::stColorAttr& attr, const uEffectExt::stColor16& mixColor, const uEffectExt::stColorAttr& mixAttr, uEffectExt::CORRECT_COLOR_PARAM::ZONE_PARAM* pZoneParam, bool useLantan, MtColor* pColor, u32 colorNum, u32* pIntensity) {
    DDON_STUB("uEffectExt::correctColorIntensitySub")
    /* stub */
}

__attribute__((weak)) f32 uEffectExt::getShadowRate(const MtVector3& ckPos) const {
    DDON_STUB("uEffectExt::getShadowRate")
    return {};
}

__attribute__((weak)) void uEffectExt::setCorrectColor(const MtVector3& color) {
    DDON_STUB("uEffectExt::setCorrectColor")
    /* stub */
}

MtVector3 uEffectExt::getCorrectColor() const {
    u32 rr = mCorrectColorParam.mGeneralParam.mColor.R;
    u32 gg = mCorrectColorParam.mGeneralParam.mColor.G;
    u32 bb = mCorrectColorParam.mGeneralParam.mColor.B;
    u32 rate = mCorrectColorParam.mGeneralParam.mRate;
    if (rate == 0) {
        return MtVector3::Zero;
    }
    MtColorF colF(MtColor(rr / rate, gg / rate, bb / rate));
    MtVector3 col(colF.r, colF.g, colF.b);
    return col;
}

void uEffectExt::setCorrectColorRate(f32 rate) {
    u32 new_rate = static_cast<u32>(rate * 256.0f);
    if (new_rate == mCorrectColorParam.mGeneralParam.mRate) {
        return;
    }
    u32 rr = 0;
    u32 gg = 0;
    u32 bb = 0;
    u32 tmp_rate = mCorrectColorParam.mGeneralParam.mRate;
    if (tmp_rate != 0) {
        rr = mCorrectColorParam.mGeneralParam.mColor.R / tmp_rate;
        gg = mCorrectColorParam.mGeneralParam.mColor.G / tmp_rate;
        bb = mCorrectColorParam.mGeneralParam.mColor.B / tmp_rate;
    }
    mCorrectColorParam.mGeneralParam.mColor.R = rr * new_rate;
    mCorrectColorParam.mGeneralParam.mColor.G = gg * new_rate;
    mCorrectColorParam.mGeneralParam.mColor.B = bb * new_rate;
    mCorrectColorParam.mGeneralParam.mRate = new_rate;
}

f32 uEffectExt::getCorrectColorRate() const {
    return 0.00390625f * static_cast<float>(mCorrectColorParam.mGeneralParam.mRate);
}

void uEffectExt::setCorrectColorAlpha(f32 alpha) {
    mCorrectColorParam.mGeneralParam.mColor.A = static_cast<long>(256.0f * alpha);
}

f32 uEffectExt::getCorrectColorAlpha() const {
    return 0.00390625f * static_cast<float>(mCorrectColorParam.mGeneralParam.mColor.A);
}

void uEffectExt::setupLightInf() {
    rVfxLightInfluence* pr = static_cast<sEffectExt*>(sEffect::getInstance())->getCommonELI();
    if (pr == nullptr) {
        return;
    }
    bool isPointLightSupp = true;
    for (u32 ZoneIdx = 0; ZoneIdx < mCorrectColorParam.mZoneParamNum; ZoneIdx++) {
        CORRECT_COLOR_PARAM::ZONE_PARAM* pZoneParam = mCorrectColorParam.mpZoneParam != nullptr ? &mCorrectColorParam.mpZoneParam[ZoneIdx] : nullptr;
        if (pZoneParam != nullptr) {
            isPointLightSupp = pZoneParam->mUsePointLightSupp;
            if (!isPointLightSupp) {
                break;
            }
        }
    }
    f32 inten = 0.0f;
    MtVector3 light_color(MtVector3::Zero);
    if (isPointLightSupp) {
        MtSphere sh_fx;
        sh_fx.pos = getWorldPos();
        sh_fx.r = 20.0f;
        cUnit* pu_l = sUnit::getInstance()->getTopUnit(LINE_23);
        while (pu_l != nullptr) {
            if (!pu_l->isKindOf(uPointLight::DTI)) {
                pu_l = pu_l->getNextUnit();
                continue;
            }
            uPointLight* pul = static_cast<uPointLight*>(pu_l);
            if (!pul->isDraw()) {
                pu_l = pu_l->getNextUnit();
                continue;
            }
            if ((pul->getGroup() & uLight::GROUP_0) == 0) {
                pu_l = pu_l->getNextUnit();
                continue;
            }
            if (!pul->isLighted(sh_fx)) {
                pu_l = pu_l->getNextUnit();
                continue;
            }
            if (pul->isKindOf(uSynchroPointLight::DTI)) {
                uSynchroPointLight* pEffectLight = static_cast<uSynchroPointLight*>(pul);
                if (!pEffectLight->isRevisionEffectColor()) {
                    pu_l = pu_l->getNextUnit();
                    continue;
                }
            }
            mbLighting = true;
            MtSphere sh = pul->getBoundingSphere();
            MtVector3 v;
            v.x = sh_fx.pos.x - sh.pos.x;
            v.y = sh_fx.pos.y - sh.pos.y;
            v.z = sh_fx.pos.z - sh.pos.z;
            f32 len = v.length();
            f32 decay = 0.0f;
            if (len < sh.r && sh.r > 0.1f) {
                decay = len / sh.r;
                decay = decay > 1.0f ? 1.0f : decay;
                decay = 1.0f - decay;
            }
            MtVector3 color = pul->getColor();
            if (pul->isKindOf(uBlinkPointLight::DTI)) {
                color = static_cast<uBlinkPointLight*>(pul)->getLightColor();
            }
            light_color.x += color.x * decay;
            light_color.y += color.y * decay;
            light_color.z += color.z * decay;
            pu_l = pu_l->getNextUnit();
        }
        if (light_color.x > inten) {
            inten = light_color.x;
        }
        if (light_color.y > inten) {
            inten = light_color.y;
        }
        if (light_color.z > inten) {
            inten = light_color.z;
        }
        if (inten > 1.0f) {
            light_color.x /= inten;
            light_color.y /= inten;
            light_color.z /= inten;
            if (light_color.x > 1.0f) {
                light_color.x = 1.0f;
            }
            if (light_color.y > 1.0f) {
                light_color.y = 1.0f;
            }
            if (light_color.z > 1.0f) {
                light_color.z = 1.0f;
            }
        }
    }
    u32 num = pr->getDataNum();
    for (u32 cnt = 0; cnt < num; cnt++) {
        cVfxLightInfluence* pli = pr->getData(cnt);
        if (pli == nullptr) {
            continue;
        }
        if (inten > pli->mLightIntensity) {
            mLightInf[0] = static_cast<u32>(pli->mCustom1 * 256.0f);
            mLightInf[1] = static_cast<u32>(pli->mCustom2 * 256.0f);
            mLightInf[2] = static_cast<u32>(pli->mCustom3 * 256.0f);
            mLightInf[3] = static_cast<u32>(pli->mCustom4 * 256.0f);
            mLightInf[4] = static_cast<u32>(pli->mCustom6 * 256.0f);
            mLightColor.r = static_cast<u32>(light_color.x * 255.0f);
            mLightColor.g = static_cast<u32>(light_color.y * 255.0f);
            mLightColor.b = static_cast<u32>(light_color.z * 255.0f);
            mLightInten = inten;
            break;
        }
    }
}

void uEffectExt::resetEffectKind() {
    mEffectKind = 0;
    if (strstr(getEffectListPath(), "\\st\\") != nullptr) {
        if (strstr(getEffectListPath(), "\\scm\\") != nullptr) {
            mEffectKind = mEffectKind | 8u;
        } else {
            mEffectKind = mEffectKind | 1u;
        }
    }
    if (strstr(getEffectListPath(), "\\ev\\") != nullptr) {
        mEffectKind = mEffectKind | 2u;
    }
    if (strstr(getEffectListPath(), "\\ui\\title\\") == nullptr) {
        return;
    }
    mEffectKind = mEffectKind | 4u;
}

bool uEffectExt::isEffectSt() {
    return static_cast<bool>(mEffectKind & 1u);
}

void uEffectExt::doFinish() {
    if (mFinishFadeOutFrame > 0.0f) {
        mFinishFadeOutPassage = sMain::getInstance()->mDeltaTime + mFinishFadeOutPassage;
    } else {
        this->uEffect::doFinish();
    }
}

bool uEffectExt::getWorldOffsetDifference(MtVector3* WorldOffsetDifference) {
    if (mpParent == nullptr) {
        if (!(((mFollowSun & 1u) != 0) || ((mFollowMoon & 1u) != 0))) {
            if (sWorldOffset::getInstance() != nullptr) {
                if (sWorldOffset::getInstance()->isWorldOffset()) {
                    if (!static_cast<sAreaExt*>(sArea::getInstance())->isLestaniaStage()) {
                        if ((mStatus & 8u) != 0) {
                            f32 t0 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.y;
                            f32 t1 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.z;
                            WorldOffsetDifference->x = sWorldOffset::getInstance()->mWorldAbsoluteOffset.x;
                            WorldOffsetDifference->y = t0;
                            WorldOffsetDifference->z = t1;
                            WorldOffsetDifference->pad_ = 0.0f;
                            return true;
                        }
                        if (isEffectSt()) {
                            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
                                f32 t2 = mEpvPos.y;
                                f32 t3 = mPos.y;
                                f32 t4 = mEpvPos.z;
                                f32 t5 = mPos.z;
                                f32 t6 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.y;
                                f32 t7 = sWorldOffset::getInstance()->mWorldAbsoluteOffset.z;
                                WorldOffsetDifference->x = sWorldOffset::getInstance()->mWorldAbsoluteOffset.x + (mEpvPos.x - mPos.x);
                                WorldOffsetDifference->y = t6 + (t2 - t3);
                                WorldOffsetDifference->z = t7 + (t4 - t5);
                                WorldOffsetDifference->pad_ = 0.0f;
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

inline uEffectExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffectExt::MyDTI uEffectExt::DTI("uEffectExt", &::uEffect::DTI, 880ul, 0u, 0u);

MtObject* uEffectExt::MyDTI::newInstance() const {
    return new (16u) uEffectExt;
}

bool uEffectExt::cRequestDispCtrlFlagCtrl::isProgressDispOff() {
    // Approximate from the ELF
    if ((mDispCtrlFlag & 1u) == 0) {
        if ((mDispCtrlFlag & 2u) != 0) {
            uDDOModel* pAbnormal = static_cast<uDDOModel*>(mpOwner->mpParent);
            if (pAbnormal != nullptr) {
                cpOcdCtrl* pOcdCtrl = pAbnormal->getOcdCtrlPtr();
                if (pOcdCtrl != nullptr) {
                    if (!pOcdCtrl->isOcdActive(4106u)) {
                        if (!pOcdCtrl->isOcdActive(4107u)) {
                            if (!pOcdCtrl->isOcdActive(4109u)) {
                                if (((mDispCtrlFlag & 4u) != 0) && (sEnemyManager::getInstance()->mEnemyDistanceInfo.getNearestDistanceSuperErosion() > static_cast<sEffectExt*>(sEffect::getInstance())->mSuperErosionDispOffDistance)) {
                                    return true;
                                }
                                if ((mDispCtrlFlag & 8u) != 0) {
                                    bool t0 = static_cast<sEffectExt*>(sEffect::getInstance())->isDrawOnceRequestEffectTypeSuperErosionCamData(mpOwner);
                                    return !t0;
                                } else {
                                    return false;
                                }
                            } else {
                                return true;
                            }
                        } else {
                            return true;
                        }
                    } else {
                        return true;
                    }
                } else {
                    if (((mDispCtrlFlag & 4u) != 0) && (sEnemyManager::getInstance()->mEnemyDistanceInfo.getNearestDistanceSuperErosion() > static_cast<sEffectExt*>(sEffect::getInstance())->mSuperErosionDispOffDistance)) {
                        return true;
                    }
                    if ((mDispCtrlFlag & 8u) != 0) {
                        bool t0 = static_cast<sEffectExt*>(sEffect::getInstance())->isDrawOnceRequestEffectTypeSuperErosionCamData(mpOwner);
                        return !t0;
                    } else {
                        return false;
                    }
                }
            } else {
                if (((mDispCtrlFlag & 4u) != 0) && (sEnemyManager::getInstance()->mEnemyDistanceInfo.getNearestDistanceSuperErosion() > static_cast<sEffectExt*>(sEffect::getInstance())->mSuperErosionDispOffDistance)) {
                    return true;
                }
                if ((mDispCtrlFlag & 8u) != 0) {
                    bool t0 = static_cast<sEffectExt*>(sEffect::getInstance())->isDrawOnceRequestEffectTypeSuperErosionCamData(mpOwner);
                    return !t0;
                } else {
                    return false;
                }
            }
        } else {
            if (((mDispCtrlFlag & 4u) != 0) && (sEnemyManager::getInstance()->mEnemyDistanceInfo.getNearestDistanceSuperErosion() > static_cast<sEffectExt*>(sEffect::getInstance())->mSuperErosionDispOffDistance)) {
                return true;
            }
            if ((mDispCtrlFlag & 8u) != 0) {
                bool t0 = static_cast<sEffectExt*>(sEffect::getInstance())->isDrawOnceRequestEffectTypeSuperErosionCamData(mpOwner);
                return !t0;
            } else {
                return false;
            }
        }
    } else {
        return true;
    }
}

const MtDTI& uEffectExtNoPause::getDTI() const {
    return uEffectExtNoPause::DTI;
}

uEffectExtNoPause::~uEffectExtNoPause() {
    // Approximate from the ELF
}

void uEffectExtNoPause::setup() {
    this->cUnit::setup();
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652)) & 251;
    if (mpParent != nullptr) {
        const MtDTI& t0 = mpParent->getDTI();
        MT_CTSTR v0_1 = uBaseModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 652)) | 4;
                break;
            }
        }
    }
    if ((mUnitGroup & 0x100008000000000ul) == 0) {
        sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), getUnitGroup() | (sUnitExt::GPT_EFFECT_NOPAUSE));
    }
}

inline uEffectExtNoPause::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffectExtNoPause::MyDTI uEffectExtNoPause::DTI("uEffectExtNoPause", &::uEffectExt::DTI, 880ul, 0u, 0u);

__attribute__((weak)) MtObject* uEffectExtNoPause::MyDTI::newInstance() const {
    DDON_STUB("uEffectExtNoPause::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uEffectExtWorldOffset::getDTI() const {
    return uEffectExtWorldOffset::DTI;
}

uEffectExtWorldOffset::~uEffectExtWorldOffset() {
    // Approximate from the ELF
}

void uEffectExtWorldOffset::move() {
    this->uEffectExt::move();
}

inline uEffectExtWorldOffset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffectExtWorldOffset::MyDTI uEffectExtWorldOffset::DTI("uEffectExtWorldOffset", &::uEffectExt::DTI, 880ul, 0u, 0u);

__attribute__((weak)) MtObject* uEffectExtWorldOffset::MyDTI::newInstance() const {
    DDON_STUB("uEffectExtWorldOffset::MyDTI::newInstance")
    return nullptr;
}

