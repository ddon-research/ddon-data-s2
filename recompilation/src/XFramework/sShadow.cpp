// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sShadow.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cDraw.h"
#include "cLightVolume.h"
#include "cSystem.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawQuery.h"
#include "nDrawScene.h"
#include "sCamera.h"
#include "sRender.h"
#include "sUnit.h"
#include "uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShadowPriorityState::getDTI() const {
    return cShadowPriorityState::DTI;
}

cShadowPriorityState::~cShadowPriorityState() {
    if (mpOcclusionQuery == nullptr) {
        return;
    }
    mpOcclusionQuery->release();
    mpOcclusionQuery = nullptr;
}

void cShadowPriorityState::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationDistance", &mAttenuationDistance, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationFade", &mAttenuationFade, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mState", &mState, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisibleHistory", &mVisibleHistory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOcclusionVisibleHistory", &mOcclusionVisibleHistory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIntersectNearPlaneHistory", &mIntersectNearPlaneHistory, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrameLastOcclusion", &mFrameLastOcclusion, 3u, 0u);
}

MtUI* cShadowPriorityState::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cShadowPriorityState::updatePriority(const sShadow& system, const sShadow::Context& context, uShadow* unit, u32 viewNum) {
    DDON_STUB("cShadowPriorityState::updatePriority")
    /* stub */
}

__attribute__((weak)) void cShadowPriorityState::updateState(const sShadow& system, uShadow* unit) {
    DDON_STUB("cShadowPriorityState::updateState")
    /* stub */
}

__attribute__((weak)) void cShadowPriorityState::issueOcclusionQuery(const sShadow& system, cDraw* pdraw, const uShadow* unit) {
    DDON_STUB("cShadowPriorityState::issueOcclusionQuery")
    /* stub */
}

__attribute__((weak)) f32 cShadowPriorityState::getPriorityProjectionArea(const sShadow::Context& context, const MtAABB& aabb) const {
    DDON_STUB("cShadowPriorityState::getPriorityProjectionArea")
    return {};
}

inline cShadowPriorityState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShadowPriorityState::MyDTI cShadowPriorityState::DTI("cShadowPriorityState", &::MtObject::DTI, 56ul, 0u, 1u);

MtObject* cShadowPriorityState::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& sShadow::getDTI() const {
    return sShadow::DTI;
}

void* sShadow::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sShadow::DTI)->memAlloc(sz, align, sShadow::DTI.mID);
}

void sShadow::reset() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mNodes.mLength != 0) {
        u32 v0_0 = mNodes.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNodes.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNodes.mpArray[i0_3];
                v1_0 = mNodes.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodes.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodes.mpArray));
    }
    mNodes.mpArray = nullptr;
    mNodes.mBufsiz = 0;
    mNodes.mLength = 0;
    void* t0 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(1024ul, 16u);
    memset(t0, 0, 1024ul);
    memcpy(t0, static_cast<const void*>(mNodes.mpArray), static_cast<size_t>(mNodes.mLength) * 8);
    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodes.mpArray));
    mNodes.mpArray = static_cast<MtObject* *>(t0);
    mNodes.mBufsiz = 128;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

__attribute__((weak)) void sShadow::move() {
    DDON_STUB("sShadow::move")
    /* stub */
}

void sShadow::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mManagementEnable", &mManagementEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ShadowMapCacheEnable", reinterpret_cast<MT_MFUNC>(&::sShadow::isShadowMapCacheEnable), reinterpret_cast<MT_MFUNC>(&::sShadow::setShadowMapCacheEnable), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mContinuousShadowMapCacheValidation", &mContinuousShadowMapCacheValidation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mToleranceFrameLengthUpdateShadowMapCache", &mToleranceFrameLengthUpdateShadowMapCache, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "InvalidateAllShadowMapCache", static_cast<MT_MFUNC>(&::sShadow::invalidateAllShadowMapCache), 10u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mCacheEnabledViewNum", reinterpret_cast<MT_MFUNC>(&::sShadow::getCacheEnabledViewNumber), reinterpret_cast<MT_MFUNC>(&::sShadow::setCacheEnabledViewNumber), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SpotShadowMapSize", reinterpret_cast<MT_MFUNC>(&::sShadow::getSpotShadowMapSize), reinterpret_cast<MT_MFUNC>(&::sShadow::setSpotShadowMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SpotShadowMapType", reinterpret_cast<MT_MFUNC>(&::sShadow::getSpotShadowMapType), reinterpret_cast<MT_MFUNC>(&::sShadow::setSpotShadowMapType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PointShadowMapSize", reinterpret_cast<MT_MFUNC>(&::sShadow::getPointShadowMapSize), reinterpret_cast<MT_MFUNC>(&::sShadow::setPointShadowMapSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "PointShadowMapType", reinterpret_cast<MT_MFUNC>(&::sShadow::getPointShadowMapType), reinterpret_cast<MT_MFUNC>(&::sShadow::setPointShadowMapType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mQueryDispEnable", &mQueryDispEnable, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQueryFrameLatencyTolerance", &mQueryFrameLatencyTolerance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQueryVisibleThresholdPixelNumber", &mQueryVisibleThresholdPixelNumber, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFadeDistance", reinterpret_cast<MT_MFUNC>(&::sShadow::getFadeDistance), reinterpret_cast<MT_MFUNC>(&::sShadow::setFadeDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVisibleDistance", reinterpret_cast<MT_MFUNC>(&::sShadow::getVisibleDistance), reinterpret_cast<MT_MFUNC>(&::sShadow::setVisibleDistance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mResourceNum", reinterpret_cast<MT_MFUNC>(&::sShadow::getResourceNumber), reinterpret_cast<MT_MFUNC>(&::sShadow::setResourceNumber), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAttenuationDelta", &mAttenuationDelta, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendWeightPriority", &mBlendWeightPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mThresholdPriorityDelta", &mThresholdPriorityDelta, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceGroup", static_cast<MtObject*>(&mResourceGroup[0]), 33u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Nodes", reinterpret_cast<MT_MFUNC>(&::sShadow::getNode), reinterpret_cast<MT_MFUNC>(&::sShadow::setNode), 163u, reinterpret_cast<MT_MFUNC>(&::sShadow::getNodeNum), reinterpret_cast<MT_MFUNC>(&::sShadow::setNodeNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsActiveShadowMulValue", reinterpret_cast<MT_MFUNC>(&::sShadow::isActiveShadowMulValue), reinterpret_cast<MT_MFUNC>(&::sShadow::setActiveShadowMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShadowSizeMulValue", reinterpret_cast<MT_MFUNC>(&::sShadow::getShadowSizeMulValue), reinterpret_cast<MT_MFUNC>(&::sShadow::setShadowSizeMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mShadowDistanceMulValue", reinterpret_cast<MT_MFUNC>(&::sShadow::getShadowViewDistanceMulValue), reinterpret_cast<MT_MFUNC>(&::sShadow::setShadowViewDistanceMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCommonPointShadowDistanceBias", &mCommonPointShadowDistanceBias, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCommonPointShadowDistanceBiasEnable", &mCommonPointShadowDistanceBiasEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRestoreShadowMapUseResolve", &mRestoreShadowMapUseResolve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRestoreShadowMapCacheEnable", &mRestoreShadowMapCacheEnable, 0u, 0u);
}

MtUI* sShadow::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sShadow::attach(uShadow* unit) {
    DDON_STUB("sShadow::attach")
    /* stub */
}

__attribute__((weak)) void sShadow::detach(uShadow* unit) {
    DDON_STUB("sShadow::detach")
    /* stub */
}

__attribute__((weak)) bool sShadow::requestResource(u32 viewNum, const uShadow* unit, sShadow::Parameter& param) {
    DDON_STUB("sShadow::requestResource")
    return {};
}

__attribute__((weak)) bool sShadow::queryExecution(u32 viewNum, const uShadow* unit, f32& attenuation) {
    DDON_STUB("sShadow::queryExecution")
    return {};
}

__attribute__((weak)) void sShadow::issueOcclusionQuery(cDraw* pdraw, const uShadow* unit) {
    DDON_STUB("sShadow::issueOcclusionQuery")
    /* stub */
}

__attribute__((weak)) void sShadow::setupManagedShadow(cDraw* pdraw) {
    DDON_STUB("sShadow::setupManagedShadow")
    /* stub */
}

void sShadow::setResourceNumber(u32 num) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mResourceNum != ((num <= 16u) ? num : 16u)) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].releaseResources();
        mResourceGroup[1].releaseResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceNum = (num <= 16u) ? num : 16u;
        if (mResourceGroup[0].mResourceNum != ((num <= 16u) ? num : 16u)) {
            mResourceGroup[0].releaseResources();
            mResourceGroup[0].mResourceNum = (num <= 16u) ? num : 16u;
            mResourceGroup[0].acquireResources();
        }
        if (mResourceGroup[1].mResourceNum != ((num <= 16u) ? num : 16u)) {
            mResourceGroup[1].releaseResources();
            mResourceGroup[1].mResourceNum = (num <= 16u) ? num : 16u;
            mResourceGroup[1].acquireResources();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].acquireResources();
        mResourceGroup[1].acquireResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

u32 sShadow::getResourceNumber() const {
    return mResourceNum;
}

void sShadow::setCacheEnabledViewNumber(u32 num) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v1_7;
    if (num > 2u) {
        v1_7 = 2;
    } else {
        v1_7 = (num == 0) ? 1u : num;
    }
    if (mCacheEnabledViewNumber != v1_7) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].releaseResources();
        mResourceGroup[1].releaseResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mCacheEnabledViewNumber = v1_7;
        if (mResourceGroup[0].mCachedViewNum != ((v1_7 <= 2u) ? v1_7 : 2u)) {
            mResourceGroup[0].releaseResources();
            mResourceGroup[0].mCachedViewNum = (v1_7 <= 2u) ? v1_7 : 2u;
            mResourceGroup[0].acquireResources();
        }
        u32 v4_9 = (v1_7 <= 2u) ? v1_7 : 2u;
        if (mResourceGroup[1].mCachedViewNum != v4_9) {
            mResourceGroup[1].releaseResources();
            mResourceGroup[1].mCachedViewNum = v4_9;
            mResourceGroup[1].acquireResources();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].acquireResources();
        mResourceGroup[1].acquireResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

u32 sShadow::getCacheEnabledViewNumber() const {
    return mCacheEnabledViewNumber;
}

void sShadow::setFadeDistance(f32 distance) {
    if (distance >= mVisibleDistance) {
        mFadeDistance = mVisibleDistance + -1.0f;
    } else {
        mFadeDistance = distance;
    }
}

static auto ddon_emit_0x01ba7400 __attribute__((used)) = &sShadow::getFadeDistance;

void sShadow::setVisibleDistance(f32 distance) {
    if (mFadeDistance >= distance) {
        mVisibleDistance = mFadeDistance + 1.0f;
    } else {
        mVisibleDistance = distance;
    }
}

static auto ddon_emit_0x01ba7410 __attribute__((used)) = &sShadow::getVisibleDistance;

__attribute__((weak)) void sShadow::invalidateAllShadowMapCache() {
    DDON_STUB("sShadow::invalidateAllShadowMapCache")
    /* stub */
}

void sShadow::setShadowMapCacheEnable(bool enable) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mShadowMapCacheEnable != enable) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].releaseResources();
        mResourceGroup[1].releaseResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mShadowMapCacheEnable = enable;
        if (mResourceGroup[0].mShadowMapCacheEnable != enable) {
            mResourceGroup[0].releaseResources();
            mResourceGroup[0].mShadowMapCacheEnable = enable;
            mResourceGroup[0].acquireResources();
        }
        if (mResourceGroup[1].mShadowMapCacheEnable != enable) {
            mResourceGroup[1].releaseResources();
            mResourceGroup[1].mShadowMapCacheEnable = enable;
            mResourceGroup[1].acquireResources();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
        mResourceGroup[0].acquireResources();
        mResourceGroup[1].acquireResources();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return;
    abort();
}

static auto ddon_emit_0x01ba7480 __attribute__((used)) = &sShadow::isShadowMapCacheEnable;

__attribute__((weak)) u32 sShadow::getShadowMapCacheSceneHash(u32 viewNum, u32 shadowGroup) {
    DDON_STUB("sShadow::getShadowMapCacheSceneHash")
    return {};
}

__attribute__((weak)) uintptr sShadow::allocShadowCacheID(const uintptr req_cache_id) {
    DDON_STUB("sShadow::allocShadowCacheID")
    return {};
}

void sShadow::freeShadowCacheID(const uintptr cache_id) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v0_0 = (sShadow::mpInstance)->mShadowCacheIDListMax;
    if (v0_0 != 0) {
        uintptr* p0_1 = (sShadow::mpInstance)->mpShadowCacheIDList;
        for (unsigned int i0_2 = 0;;) {
            if (cache_id != (*p0_1)) {
                if ((i0_2 + 1u) < v0_0) {
                    p0_1 += 1;
                    i0_2 += 1u;
                } else {
                    break;
                }
            } else {
                *p0_1 = 0;
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

bool sShadow::isActiveShadowMulValue() const {
    return mIsActiveShadowMulValue;
}

__attribute__((weak)) void sShadow::setActiveShadowMulValue(bool NewIsActiveShadowMulValue) {
    DDON_STUB("sShadow::setActiveShadowMulValue")
    /* stub */
}

f32 sShadow::getShadowSizeMulValue() const {
    if (mIsActiveShadowMulValue) {
        return mShadowSizeMulValue;
    } else {
        return 1.0f;
    }
}

__attribute__((weak)) void sShadow::setShadowSizeMulValue(f32 NewShadowSizeMulValue) {
    DDON_STUB("sShadow::setShadowSizeMulValue")
    /* stub */
}

f32 sShadow::getShadowViewDistanceMulValue() const {
    if (mIsActiveShadowMulValue) {
        return mShadowDistanceMulValue;
    } else {
        return 1.0f;
    }
}

__attribute__((weak)) void sShadow::setShadowViewDistanceMulValue(f32 NewShadowDistanceMulValue) {
    DDON_STUB("sShadow::setShadowViewDistanceMulValue")
    /* stub */
}

__attribute__((noinline)) sShadow::~sShadow() {
    DDON_STUB("sShadow::~sShadow")
    /* stub */
}

__attribute__((weak)) void sShadow::updateShadowMapCache(u32 viewNum) {
    DDON_STUB("sShadow::updateShadowMapCache")
    /* stub */
}

sShadow::Node* sShadow::getNode(u32 index) {
    if (index < mNodes.mLength) {
        return static_cast<Node*>(mNodes.mpArray[index]);
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sShadow::setNode(sShadow::Node* unit, u32 index) {
}

u32 sShadow::getNodeNum() {
    return mNodes.mLength;
}

void sShadow::setNodeNum(u32 num) {
    // Approximate from the ELF
    if (num < mNodes.mLength) {
        u32 v0_0 = mNodes.mLength;
        u32 v0_3 = num;
        u32 v1_0;
        for (;;) {
            if (mNodes.mpArray[v0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNodes.mpArray[v0_3];
                v1_0 = mNodes.mLength;
            }
            if ((v0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                v0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mNodes.resize(num);
}

__attribute__((weak)) void sShadow::setSpotShadowMapSize(u32 size) {
    DDON_STUB("sShadow::setSpotShadowMapSize")
    /* stub */
}

u32 sShadow::getSpotShadowMapSize() const {
    return mResourceGroup[0].mShadowMapSize;
}

void sShadow::setSpotShadowMapType(u32 type) {
    if (mResourceGroup[0].mShadowMapType != type) {
        mResourceGroup[0].mShadowMapType = type;
        mResourceGroup[0].releaseResources();
        mResourceGroup[0].acquireResources();
    }
}

u32 sShadow::getSpotShadowMapType() const {
    return mResourceGroup[0].mShadowMapType;
}

__attribute__((weak)) void sShadow::setPointShadowMapSize(u32 size) {
    DDON_STUB("sShadow::setPointShadowMapSize")
    /* stub */
}

u32 sShadow::getPointShadowMapSize() const {
    return mResourceGroup[1].mShadowMapSize;
}

void sShadow::setPointShadowMapType(u32 type) {
    if (mResourceGroup[1].mShadowMapType != type) {
        mResourceGroup[1].mShadowMapType = type;
        mResourceGroup[1].releaseResources();
        mResourceGroup[1].acquireResources();
    }
}

u32 sShadow::getPointShadowMapType() const {
    return mResourceGroup[1].mShadowMapType;
}

inline sShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::MyDTI sShadow::DTI("sShadow", &::cSystem::DTI, 7968ul, 0u, 0u);

sShadow* sShadow::mpInstance;

__attribute__((weak)) MtObject* sShadow::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(sShadow::DTI)->memAlloc(sizeof(sShadow), 16u, sShadow::DTI.getID())) sShadow(64u);
}

const MtDTI& sShadow::ResourceGroup::getDTI() const {
    return sShadow::ResourceGroup::DTI;
}

sShadow::ResourceGroup::~ResourceGroup() {
    releaseResources();
}

void sShadow::ResourceGroup::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mResourceType", &mResourceType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "resource", reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::getResource), reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::setResource), 163u, reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::getResourceNumber), reinterpret_cast<MT_MFUNC>(&::sShadow::ResourceGroup::setResourceNumber));
}

MtUI* sShadow::ResourceGroup::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void sShadow::ResourceGroup::setResourceNumber(u32 num) {
    if (mResourceNum != ((num <= 16u) ? num : 16u)) {
        releaseResources();
        mResourceNum = (num <= 16u) ? num : 16u;
        acquireResources();
    }
}

u32 sShadow::ResourceGroup::getResourceNumber() const {
    return mResourceNum;
}

__attribute__((weak)) void sShadow::ResourceGroup::acquireResources() {
    DDON_STUB("sShadow::ResourceGroup::acquireResources")
    /* stub */
}

__attribute__((weak)) void sShadow::ResourceGroup::releaseResources() {
    DDON_STUB("sShadow::ResourceGroup::releaseResources")
    /* stub */
}

const sShadow::Resource* sShadow::ResourceGroup::getResource(u32 index) const {
    if (index < mResourceNum) {
        return mResources[index];
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sShadow::ResourceGroup::setResource(sShadow::Resource*, u32 index) {
}

inline sShadow::ResourceGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::ResourceGroup::MyDTI sShadow::ResourceGroup::DTI("sShadow::ResourceGroup", &::MtObject::DTI, 576ul, 0u, 0u);

__attribute__((weak)) MtObject* sShadow::ResourceGroup::MyDTI::newInstance() const {
    DDON_STUB("sShadow::ResourceGroup::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sShadow::Resource::getDTI() const {
    return sShadow::Resource::DTI;
}

void sShadow::Resource::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDepthMap", reinterpret_cast<MtObject* *>(&mDepthMap), 3u, 0u);
}

MtUI* sShadow::Resource::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline sShadow::Resource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::Resource::MyDTI sShadow::Resource::DTI("sShadow::Resource", &::MtObject::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* sShadow::Resource::MyDTI::newInstance() const {
    DDON_STUB("sShadow::Resource::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sShadow::ViewConsistentResource::getDTI() const {
    return sShadow::ViewConsistentResource::DTI;
}

void sShadow::ViewConsistentResource::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mDepthMapCache", reinterpret_cast<MtObject* *>(&mDepthMapCache), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepthStencilMapCache", reinterpret_cast<MtObject* *>(&mDepthStencilMapCache), 3u, 0u);
}

MtUI* sShadow::ViewConsistentResource::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

inline sShadow::ViewConsistentResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::ViewConsistentResource::MyDTI sShadow::ViewConsistentResource::DTI("sShadow::ViewConsistentResource", &::MtObject::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* sShadow::ViewConsistentResource::MyDTI::newInstance() const {
    DDON_STUB("sShadow::ViewConsistentResource::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sShadow::Node::getDTI() const {
    return sShadow::Node::DTI;
}

__attribute__((noinline)) sShadow::Node::~Node() {
    DDON_STUB("sShadow::Node::~Node")
    /* stub */
}

void sShadow::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpShadow", reinterpret_cast<MtObject* *>(&mpShadow), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpState", reinterpret_cast<MtObject* *>(&mpState[0]), 34u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVCResource", reinterpret_cast<MtObject* *>(&mpVCResource), 3u, 0u);
}

MtUI* sShadow::Node::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void sShadow::Node::updatePriority(const sShadow& system, const sShadow::Context& context, u32 viewNum) {
    DDON_STUB("sShadow::Node::updatePriority")
    /* stub */
}

inline sShadow::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sShadow::Node::MyDTI sShadow::Node::DTI("sShadow::Node", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* sShadow::Node::MyDTI::newInstance() const {
    return new (16u) sShadow::Node;
}

__attribute__((weak)) void sShadow::Context::updateView(u32 viewNum) {
    DDON_STUB("sShadow::Context::updateView")
    /* stub */
}

u32 sShadow::Parameter::getShadowMapSize() const {
    if (mpResource != nullptr) {
        return mpResource->mShadowMapSize;
    } else {
        return 128;
    }
}

u32 sShadow::Parameter::getShadowMapType() const {
    if (mpResource != nullptr) {
        return mpResource->mShadowMapType;
    } else {
        return 0;
    }
}

nDraw::Texture* sShadow::Parameter::getDepthMap() const {
    if (mpResource != nullptr) {
        return mpResource->mDepthMap;
    } else {
        return nullptr;
    }
}

nDraw::Texture* sShadow::Parameter::getTempMap() const {
    if (mpResource != nullptr) {
        return mpResource->mTempMap;
    } else {
        return nullptr;
    }
}

nDraw::Texture* sShadow::Parameter::getDepthStencilMap() const {
    if (mpResource != nullptr) {
        return mpResource->mDepthStencilMap;
    } else {
        return nullptr;
    }
}

nDraw::Texture* sShadow::Parameter::getDepthMapCache() const {
    if (mpNode != nullptr) {
        if (mpNode->mpVCResource != nullptr) {
            return mpNode->mpVCResource->mDepthMapCache;
        }
    }
    return nullptr;
}

nDraw::Texture* sShadow::Parameter::getDepthStencilMapCache() const {
    if (mpNode != nullptr) {
        if (mpNode->mpVCResource != nullptr) {
            return mpNode->mpVCResource->mDepthStencilMapCache;
        }
    }
    return nullptr;
}

f32 sShadow::Parameter::getAttenuation() const {
    if (mpNode != nullptr) {
        if (mViewNum <= 7u) {
            if (mpNode->mpState[mViewNum] != nullptr) {
                if (mpNode->mpShadow != nullptr) {
                    if (mpNode->mpShadow->mManagedType != 1) {
                        return mpNode->mpState[mViewNum]->mAttenuationDistance * mpNode->mpState[mViewNum]->mAttenuationFade;
                    } else {
                        return mpNode->mpState[mViewNum]->mAttenuationDistance;
                    }
                } else {
                    return 0.0f;
                }
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

bool sShadow::Parameter::isExecution() const {
    if (mpNode != nullptr) {
        if (mViewNum <= 7u) {
            if (mpNode->mpState[mViewNum] != nullptr) {
                if ((mpNode->mpState[mViewNum]->mVisibleHistory & 1u) != 0) {
                    return (mpNode->mpState[mViewNum]->mOcclusionVisibleHistory & 31u) != 0;
                }
            }
        }
    }
    return false;
}

