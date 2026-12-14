// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sEffect.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#include "cWind.h"
#include "nDrawMaterial.h"
#include "nDrawMaterialStd.h"
#include "rTexture.h"
#include "sCollision.h"
#include "sMain.h"
#include "sUnit.h"
#include "uEffect.h"
#include "uEffect2D.h"
#include "uEffectFilter.h"
#include "uSimpleEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sEffect::getDTI() const {
    return sEffect::DTI;
}

sEffect::~sEffect() {
    sEffect::mpInstance = nullptr;
    if (mpTempBuff == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(sEffect::DTI)->memFree(static_cast<void*>(mpTempBuff));
    mpTempBuff = nullptr;
    mTempBuffSize = 0;
}

__attribute__((weak)) void sEffect::reset() {
    DDON_STUB("sEffect::reset")
    /* stub */
}

__attribute__((weak)) void sEffect::move() {
    DDON_STUB("sEffect::move")
    /* stub */
}

void sEffect::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mKillNoMin", reinterpret_cast<MT_MFUNC>(&::sEffect::getKillNoMin), reinterpret_cast<MT_MFUNC>(&::sEffect::setKillNoMin), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mKillNoMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getKillNoMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setKillNoMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFPass", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBlurFilterPass), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBlurFilterPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFNum", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBlurFilterNum), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBlurFilterNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFDrawMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBlurFilterDrawMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBlurFilterDrawMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFDrawPriority", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBlurFilterDrawPriority), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBlurFilterDrawPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMCCFPass", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiColorCorrectFilterPass), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiColorCorrectFilterPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMCCFNum", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiColorCorrectFilterNum), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiColorCorrectFilterNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMCCFDrawMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiColorCorrectFilterDrawMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiColorCorrectFilterDrawMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMCCFDrawPriority", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiColorCorrectFilterDrawPriority), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiColorCorrectFilterDrawPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMGRFPass", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiGodRaysFilterPass), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiGodRaysFilterPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMGRFNum", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiGodRaysFilterNum), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiGodRaysFilterNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMGRFDrawMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiGodRaysFilterDrawMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiGodRaysFilterDrawMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMGRFDrawPriority", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiGodRaysFilterDrawPriority), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiGodRaysFilterDrawPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFPass", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBloomFilterPass), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBloomFilterPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFNum", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBloomFilterNum), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBloomFilterNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFDrawMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBloomFilterDrawMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBloomFilterDrawMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mMBFDrawPriority", reinterpret_cast<MT_MFUNC>(&::sEffect::getMultiBloomFilterDrawPriority), reinterpret_cast<MT_MFUNC>(&::sEffect::setMultiBloomFilterDrawPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAdhesionLimitMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getAdhesionLimitMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setAdhesionLimitMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAdhesionLimitCount", &mAdhesionLimitCount, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mExclusionTrait", &mExclusionTrait, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLifeRateCurveFlag", &mLifeRateCurveFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVibrationEnable", &mVibrationEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChildUnitLevel", &mChildUnitLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_RANGEF, "mHMLDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getLODHMLDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setLODHMLDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_RANGEF, "mHMMDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getLODHMMDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setLODHMMDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_RANGEF, "mHHMDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getLODHHMDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setLODHHMDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_RANGEF, "mLMHDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getLODLMHDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setLODLMHDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_RANGEF, "mMMHDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getLODMMHDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setLODMMHDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_RANGEF, "mMHHDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getLODMHHDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setLODMHHDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultLODType", &mDefaultLODType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mCullDist", reinterpret_cast<MT_MFUNC>(&::sEffect::getCullingDist), reinterpret_cast<MT_MFUNC>(&::sEffect::setCullingDist), 160u, reinterpret_cast<MT_MFUNC>(&::sEffect::getCullingDistTblNum), reinterpret_cast<MT_MFUNC>(&::sEffect::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), "mLensFlareScale", &mLensFlareScale[0], 32u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAdhesionDivideMax", reinterpret_cast<MT_MFUNC>(&::sEffect::getAdhesionDivideMax), reinterpret_cast<MT_MFUNC>(&::sEffect::setAdhesionDivideMax), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEffectFps", &mEffectFps, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectFpsEnable", &mEffectFpsEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "EventRandomSeed", reinterpret_cast<MT_MFUNC>(&::sEffect::getEventRandomSeed), reinterpret_cast<MT_MFUNC>(&::sEffect::setEventRandomSeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTempBuffSize", &mTempBuffSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultSizeAdjustType", &mDefaultSizeAdjustType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDefaultScreenSize", &mDefaultScreenSize, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mOcclusionParticleDraw", reinterpret_cast<MT_MFUNC>(&::sEffect::isOcclusionParticleDraw), reinterpret_cast<MT_MFUNC>(&::sEffect::setOcclusionParticleDraw), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mForceVec", reinterpret_cast<MT_MFUNC>(&::sEffect::getForceVec), reinterpret_cast<MT_MFUNC>(&::sEffect::setForceVec), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mForceDir", reinterpret_cast<MT_MFUNC>(&::sEffect::getForceDir), reinterpret_cast<MT_MFUNC>(&::sEffect::setForceDir), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mForcePower", reinterpret_cast<MT_MFUNC>(&::sEffect::getForcePower), reinterpret_cast<MT_MFUNC>(&::sEffect::setForcePower), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mWindMove", &mWindMove, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindDeltaTimeActive", &mWindDeltaTimeActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindDeltaTime", &mWindDeltaTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWind", static_cast<MtObject*>(&mWind), 0u, 0u);
}

MtUI* sEffect::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sEffect::setup() {
    mMultiBlurFilterControl.setup();
    mMultiColorCorrectFilterControl.setup();
    mMultiGodRaysFilterControl.setup();
    mMultiBloomFilterControl.setup();
}

u32 sEffect::getRandomU32(u32 EventMode) {
    // Approximate from the ELF
    if (EventMode != 0) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            u32 random = mEventRandom.nrand();
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return random;
        } else {
            u32 random = mEventRandom.nrand();
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return random;
        }
    } else {
        return MtRandom::instance.nrand();
    }
}

static auto ddon_emit_0x01b9ef70 __attribute__((used)) = &sEffect::getEventRandomSeed;

void sEffect::setEventRandomSeed(u32 Seed) {
    mEventRandomSeed = Seed;
    mEventRandom.init(Seed);
}

MOVE_LINE sEffect::getEffectMoveLine() const {
    return LINE_8;
}

MOVE_LINE sEffect::getEffectEventMoveLine() const {
    return LINE_16;
}

MOVE_LINE sEffect::getEffectToolUnitMoveLine() const {
    return LINE_7;
}

MOVE_LINE sEffect::getEffectToolUnitEventMoveLine() const {
    return LINE_15;
}

MOVE_LINE sEffect::getEffectModelMoveLine() const {
    return LINE_30;
}

MOVE_LINE sEffect::getEffectModelEventMoveLine() const {
    return LINE_31;
}

MOVE_LINE sEffect::getEffectMultiFilterMoveLine() const {
    return LINE_29;
}

MOVE_LINE sEffect::getEffectFilterMoveLine() const {
    return LINE_30;
}

MOVE_LINE sEffect::getEffectFilterEventMoveLine() const {
    return LINE_31;
}

u64 sEffect::getEffectFilterUnitGroupBit() const {
    return 16;
}

MOVE_LINE sEffect::getEffectLightMoveLine() const {
    return LINE_30;
}

MOVE_LINE sEffect::getEffectLightEventMoveLine() const {
    return LINE_31;
}

MOVE_LINE sEffect::getEffectAdhesionMoveLine() const {
    return LINE_30;
}

MOVE_LINE sEffect::getEffectAdhesionEventMoveLine() const {
    return LINE_31;
}

MOVE_LINE sEffect::getEffectForceMoveLine() const {
    return LINE_30;
}

MOVE_LINE sEffect::getEffectForceEventMoveLine() const {
    return LINE_31;
}

bool sEffect::isValidMaterial(const nDraw::Material* pMaterial) const {
    // Approximate from the ELF
    const MtDTI& t0 = pMaterial->getDTI();
    MT_CTSTR v0_1 = nDraw::MaterialStd::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            return true;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    return false;
}

static auto ddon_emit_0x01b9efa0 __attribute__((used)) = &sEffect::getForceVec;

__attribute__((weak)) void sEffect::setForceVec(const MtVector3& ForceVec) {
    DDON_STUB("sEffect::setForceVec")
    /* stub */
}

static auto ddon_emit_0x01b9efd0 __attribute__((used)) = &sEffect::getForceDir;

void sEffect::setForceDir(const MtVector3& ForceDir) {
    // Approximate from the ELF
    mForceDir.x = ForceDir.x;
    mForceDir.y = ForceDir.y;
    mForceDir.z = ForceDir.z;
    mForceDir.pad_ = 0.0f;
    const f32 t0 = ForceDir.y;
    const f32 t1 = ForceDir.z;
    mForceVec.x = mForcePower * ForceDir.x;
    mForceVec.y = mForcePower * t0;
    mForceVec.z = mForcePower * t1;
    mForceVec.pad_ = 0.0f;
}

static auto ddon_emit_0x01b9f000 __attribute__((used)) = &sEffect::getForcePower;

void sEffect::setForcePower(f32 ForcePower) {
    mForceVec.x = mForceDir.x * ForcePower;
    mForceVec.y = mForceDir.y * ForcePower;
    mForceVec.z = mForceDir.z * ForcePower;
    mForceVec.pad_ = 0.0f;
    mForcePower = ForcePower;
}

u32 sEffect::getAdhesionCollisionType() const {
    return mCollisionParam.type;
}

u32 sEffect::getAdhesionCollisionFilter() const {
    return mCollisionParam.filter;
}

u8* sEffect::getTempBuff(u32 ThreadIndex) {
    if (mTempBuffSize != 0) {
        return &mpTempBuff[ThreadIndex * mTempBuffSize];
    } else {
        return nullptr;
    }
}

u8* sEffect::getTempBuff(u32 ThreadIndex, u32 TempBuffSize) {
    if (mpTempBuff != nullptr) {
        if (TempBuffSize != 0) {
            if (mTempBuffSize >= TempBuffSize) {
                return &mpTempBuff[ThreadIndex * mTempBuffSize];
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) void sEffect::setDummyU32(u32) {
}

f32 sEffect::getFps() {
    if (mEffectFpsEnable) {
        return mEffectFps;
    } else {
        return (sMain::mpInstance)->mFps;
    }
}

static auto ddon_emit_0x01b9ef80 __attribute__((used)) = &sEffect::isOcclusionParticleDraw;

static auto ddon_emit_0x01b9ef90 __attribute__((used)) = &sEffect::setOcclusionParticleDraw;

static auto ddon_emit_0x01b9eaa0 __attribute__((used)) = &sEffect::setEffectVolume;

static auto ddon_emit_0x01b9ea90 __attribute__((used)) = &sEffect::getEffectVolume;

uEffect* sEffect::newEffect() {
    return new (16u) uEffect;
}

uEffect2D* sEffect::newEffect2D() {
    return new (16u) uEffect2D;
}

uSimpleEffect* sEffect::newSimpleEffect() {
    return new (16u) uSimpleEffect;
}

static auto ddon_emit_0x01b9eab0 __attribute__((used)) = &sEffect::getKillNoMin;

static auto ddon_emit_0x01b9eac0 __attribute__((used)) = &sEffect::getKillNoMax;

void sEffect::setKillNoMin(u32 KillNoMin) {
    // Approximate from the ELF
    if (KillNoMin == 0) {
        return;
    }
    if (KillNoMin <= 0xFFFFu) {
        mKillNoMin = KillNoMin;
        if (mKillNoMax < static_cast<unsigned short>(KillNoMin)) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 560) = static_cast<unsigned int>(static_cast<unsigned long>(KillNoMin * 0x10000u) | static_cast<unsigned long>(static_cast<unsigned short>(KillNoMin)));
        }
    }
}

void sEffect::setKillNoMax(u32 KillNoMax) {
    // Approximate from the ELF
    if (KillNoMax == 0) {
        return;
    }
    if (KillNoMax <= 0xFFFFu) {
        u32 t0 = mKillNoMin;
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 560) = (KillNoMax * 0x10000u) + t0;
        if (static_cast<unsigned short>(KillNoMax) < t0) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 560) = static_cast<unsigned int>(static_cast<unsigned long>(KillNoMax * 0x10000u) | static_cast<unsigned long>(static_cast<unsigned short>(KillNoMax)));
        }
    }
}

MtRangeF sEffect::getLODHMLDist() const {
    MtRangeF result;
    const float t0 = mLODDist[0][0];
    const float t1 = mLODDist[0][1];
    if (t1 > t0) {
        result.s = t0;
        result.r = t1 - t0;
    } else {
        result.s = t1;
        result.r = t0 - t1;
    }
    return result;
}

MtRangeF sEffect::getLODHMMDist() const {
    MtRangeF result;
    const float t0 = mLODDist[1][0];
    const float t1 = mLODDist[1][1];
    if (t1 > t0) {
        result.s = t0;
        result.r = t1 - t0;
    } else {
        result.s = t1;
        result.r = t0 - t1;
    }
    return result;
}

MtRangeF sEffect::getLODHHMDist() const {
    MtRangeF result;
    const float t0 = mLODDist[2][0];
    const float t1 = mLODDist[2][1];
    if (t1 > t0) {
        result.s = t0;
        result.r = t1 - t0;
    } else {
        result.s = t1;
        result.r = t0 - t1;
    }
    return result;
}

MtRangeF sEffect::getLODLMHDist() const {
    MtRangeF result;
    const float t0 = mLODDist[3][0];
    const float t1 = mLODDist[3][1];
    if (t1 > t0) {
        result.s = t0;
        result.r = t1 - t0;
    } else {
        result.s = t1;
        result.r = t0 - t1;
    }
    return result;
}

MtRangeF sEffect::getLODMMHDist() const {
    MtRangeF result;
    const float t0 = mLODDist[4][0];
    const float t1 = mLODDist[4][1];
    if (t1 > t0) {
        result.s = t0;
        result.r = t1 - t0;
    } else {
        result.s = t1;
        result.r = t0 - t1;
    }
    return result;
}

MtRangeF sEffect::getLODMHHDist() const {
    MtRangeF result;
    const float t0 = mLODDist[5][0];
    const float t1 = mLODDist[5][1];
    if (t1 > t0) {
        result.s = t0;
        result.r = t1 - t0;
    } else {
        result.s = t1;
        result.r = t0 - t1;
    }
    return result;
}

void sEffect::setLODHMLDist(const MtRangeF& Dist) {
    mLODDist[0][0] = Dist.s;
    mLODDist[0][1] = Dist.s + Dist.r;
}

void sEffect::setLODHMMDist(const MtRangeF& Dist) {
    mLODDist[1][0] = Dist.s;
    mLODDist[1][1] = Dist.s + Dist.r;
}

void sEffect::setLODHHMDist(const MtRangeF& Dist) {
    mLODDist[2][0] = Dist.s;
    mLODDist[2][1] = Dist.s + Dist.r;
}

void sEffect::setLODLMHDist(const MtRangeF& Dist) {
    mLODDist[3][0] = Dist.s;
    mLODDist[3][1] = Dist.s + Dist.r;
}

void sEffect::setLODMMHDist(const MtRangeF& Dist) {
    mLODDist[4][0] = Dist.s;
    mLODDist[4][1] = Dist.s + Dist.r;
}

void sEffect::setLODMHHDist(const MtRangeF& Dist) {
    mLODDist[5][0] = Dist.s;
    mLODDist[5][1] = Dist.s + Dist.r;
}

__attribute__((weak)) u32 sEffect::getLODSkipMask(u32 LODType, f32 Dist) const {
    DDON_STUB("sEffect::getLODSkipMask")
    return {};
}

u32 sEffect::getUnitNo() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 no = mUnitNo;
        mUnitNo = no + 1u;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return no;
    } else {
        u32 no = mUnitNo;
        mUnitNo = no + 1u;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return no;
    }
}

__attribute__((weak)) f32 sEffect::getCullingDist(u32 No) const {
    DDON_STUB("sEffect::getCullingDist")
    return {};
}

__attribute__((weak)) void sEffect::setCullingDist(f32 Dist, u32 No) {
    DDON_STUB("sEffect::setCullingDist")
    /* stub */
}

static auto ddon_emit_0x01b9ef20 __attribute__((used)) = &sEffect::getCullingDistTblNum;

static auto ddon_emit_0x01b9eb30 __attribute__((used)) = &sEffect::getMultiBlurFilterDrawPriority;

static auto ddon_emit_0x01b9eb40 __attribute__((used)) = &sEffect::setMultiBlurFilterDrawPriority;

u32 sEffect::getMultiBlurFilterPass() const {
    // Approximate from the ELF
    return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 760)) >> 8) & 255u;
}

void sEffect::setMultiBlurFilterPass(u32 FilterPass) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 761) = static_cast<unsigned char>(FilterPass);
}

u32 sEffect::getMultiBlurFilterNum() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 762);
}

void sEffect::setMultiBlurFilterNum(u32 FilterNum) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 762) = static_cast<unsigned char>(FilterNum);
}

u32 sEffect::getMultiBlurFilterDrawMax() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 763);
}

void sEffect::setMultiBlurFilterDrawMax(u32 FilterDrawMax) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 763) = static_cast<unsigned char>(FilterDrawMax);
}

void sEffect::setMultiBlurFilter(void* pParam, rTexture* pAlphaMap) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mMultiBlurFilterControl.setFilter(pParam, pAlphaMap);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

static auto ddon_emit_0x01b9ebb0 __attribute__((used)) = &sEffect::getMultiColorCorrectFilterDrawPriority;

static auto ddon_emit_0x01b9ebc0 __attribute__((used)) = &sEffect::setMultiColorCorrectFilterDrawPriority;

u32 sEffect::getMultiColorCorrectFilterPass() const {
    // Approximate from the ELF
    return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 832)) >> 8) & 255u;
}

void sEffect::setMultiColorCorrectFilterPass(u32 FilterPass) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 833) = static_cast<unsigned char>(FilterPass);
}

u32 sEffect::getMultiColorCorrectFilterNum() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 834);
}

void sEffect::setMultiColorCorrectFilterNum(u32 FilterNum) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 834) = static_cast<unsigned char>(FilterNum);
}

u32 sEffect::getMultiColorCorrectFilterDrawMax() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 835);
}

void sEffect::setMultiColorCorrectFilterDrawMax(u32 FilterDrawMax) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 835) = static_cast<unsigned char>(FilterDrawMax);
}

void sEffect::setMultiColorCorrectFilter(void* pParam) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mMultiColorCorrectFilterControl.setFilter(pParam, static_cast<rTexture*>(nullptr));
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

static auto ddon_emit_0x01b9ec30 __attribute__((used)) = &sEffect::getMultiGodRaysFilterDrawPriority;

static auto ddon_emit_0x01b9ec40 __attribute__((used)) = &sEffect::setMultiGodRaysFilterDrawPriority;

u32 sEffect::getMultiGodRaysFilterPass() const {
    // Approximate from the ELF
    return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 904)) >> 8) & 255u;
}

void sEffect::setMultiGodRaysFilterPass(u32 FilterPass) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 905) = static_cast<unsigned char>(FilterPass);
}

u32 sEffect::getMultiGodRaysFilterNum() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 906);
}

void sEffect::setMultiGodRaysFilterNum(u32 FilterNum) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 906) = static_cast<unsigned char>(FilterNum);
}

u32 sEffect::getMultiGodRaysFilterDrawMax() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 907);
}

void sEffect::setMultiGodRaysFilterDrawMax(u32 FilterDrawMax) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 907) = static_cast<unsigned char>(FilterDrawMax);
}

void sEffect::setMultiGodRaysFilter(void* pParam) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mMultiGodRaysFilterControl.setFilter(pParam, static_cast<rTexture*>(nullptr));
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

static auto ddon_emit_0x01b9ecb0 __attribute__((used)) = &sEffect::getMultiBloomFilterDrawPriority;

static auto ddon_emit_0x01b9ecc0 __attribute__((used)) = &sEffect::setMultiBloomFilterDrawPriority;

u32 sEffect::getMultiBloomFilterPass() const {
    // Approximate from the ELF
    return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 976)) >> 8) & 255u;
}

void sEffect::setMultiBloomFilterPass(u32 FilterPass) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 977) = static_cast<unsigned char>(FilterPass);
}

u32 sEffect::getMultiBloomFilterNum() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 978);
}

void sEffect::setMultiBloomFilterNum(u32 FilterNum) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 978) = static_cast<unsigned char>(FilterNum);
}

u32 sEffect::getMultiBloomFilterDrawMax() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 979);
}

void sEffect::setMultiBloomFilterDrawMax(u32 FilterDrawMax) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 979) = static_cast<unsigned char>(FilterDrawMax);
}

void sEffect::setMultiBloomFilter(void* pParam) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mMultiBloomFilterControl.setFilter(pParam, static_cast<rTexture*>(nullptr));
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sEffect::getAdhesionLimitMax() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 max = mAdhesionLimitMax;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return max;
    } else {
        u32 max = mAdhesionLimitMax;
        return max;
    }
}

void sEffect::setAdhesionLimitMax(u32 Max) {
    // Approximate from the ELF
    if (Max <= 256u) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mAdhesionLimitMax = Max;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sEffect::addAdhesionLimitCount() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mAdhesionLimitCount = mAdhesionLimitCount + 1u;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sEffect::subtractAdhesionLimitCount() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mAdhesionLimitCount != 0) {
        mAdhesionLimitCount = mAdhesionLimitCount - 1u;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

u32 sEffect::isCreateAdhesion() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mAdhesionLimitMax;
        u32 t1 = mAdhesionLimitCount;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        return t1 < t0;
    } else {
        u32 t0 = mAdhesionLimitMax;
        u32 t1 = mAdhesionLimitCount;
        return t1 < t0;
    }
}

void sEffect::setAdhesionDivideMax(u32 Max) {
    // Approximate from the ELF
    if (Max == 0) {
        return;
    }
    if (Max <= 255u) {
        mAdhesionDivideMax = Max;
    }
}

static auto ddon_emit_0x01b9ef40 __attribute__((used)) = &sEffect::getAdhesionDivideMax;

inline sEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sEffect::MyDTI sEffect::DTI("sEffect", &::cSystem::DTI, 1040ul, 0u, 0u);

sEffect* sEffect::mpInstance;

MtObject* sEffect::MyDTI::newInstance() const {
    return new (16u) sEffect;
}

__attribute__((weak)) void sEffect::MultiFilterControl::setup() {
    // Approximate from the ELF
    if (mpFilter[0] != nullptr) {
        if ((mpFilter[0]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[0] = nullptr;
        }
    }
    if (mpFilter[1] != nullptr) {
        if ((mpFilter[1]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[1] = nullptr;
        }
    }
    if (mpFilter[2] != nullptr) {
        if ((mpFilter[2]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[2] = nullptr;
        }
    }
    if (mpFilter[3] != nullptr) {
        if ((mpFilter[3]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[3] = nullptr;
        }
    }
    if (mpFilter[4] != nullptr) {
        if ((mpFilter[4]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[4] = nullptr;
        }
    }
    if (mpFilter[5] != nullptr) {
        if ((mpFilter[5]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[5] = nullptr;
        }
    }
    if (mpFilter[6] != nullptr) {
        if ((mpFilter[6]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[6] = nullptr;
        }
    }
    if (mpFilter[7] != nullptr) {
        if ((mpFilter[7]->::cUnit::mBeFlag - 1u) > 1u) {
            mpFilter[7] = nullptr;
        }
    }
}

__attribute__((weak)) void sEffect::MultiFilterControl::setFilter(void* pParam, rTexture* pTexture) {
    DDON_STUB("sEffect::MultiFilterControl::setFilter")
    /* stub */
}

__attribute__((weak)) bool sEffect::MultiFilterControl::setupMultiFilter(uMultiFilter* pFilter, u32 No) {
    DDON_STUB("sEffect::MultiFilterControl::setupMultiFilter")
    return {};
}

