// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sGrass.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../MT/MtSynchronize.h"
#include "cDraw.h"
#include "cSystem.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawIndexBuffer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "sCamera.h"
#include "sUnit.h"
#include "uCamera.h"
#include "uGrass.h"
#include "uGrassEffect.h"
#include "uGrassMark.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sGrass::getDTI() const {
    return sGrass::DTI;
}

void* sGrass::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sGrass::DTI)->memAlloc(sz, align, sGrass::DTI.mID);
}

sGrass::~sGrass() {
    releaseGeometry();
}

void sGrass::addGrass(MtObject* pgrass) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        u32 t0 = mGrass.mLength;
        u32 t1 = mGrass.mBufsiz;
        if (t0 < t1) {
            mGrass.mLength = t0 + 1u;
            mGrass.mpArray[t0] = pgrass;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mGrass.mpArray), static_cast<size_t>(mGrass.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGrass.mpArray));
            mGrass.mpArray = static_cast<MtObject* *>(t2);
            mGrass.mBufsiz = t1 + 32u;
            u32 t3 = mGrass.mLength;
            mGrass.mLength = t3 + 1u;
            mGrass.mpArray[t3] = pgrass;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        u32 t0 = mGrass.mLength;
        u32 t1 = mGrass.mBufsiz;
        if (t0 < t1) {
            mGrass.mLength = t0 + 1u;
            mGrass.mpArray[t0] = pgrass;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
            memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
            memcpy(t2, static_cast<const void*>(mGrass.mpArray), static_cast<size_t>(mGrass.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGrass.mpArray));
            mGrass.mpArray = static_cast<MtObject* *>(t2);
            mGrass.mBufsiz = t1 + 32u;
            u32 t3 = mGrass.mLength;
            mGrass.mLength = t3 + 1u;
            mGrass.mpArray[t3] = pgrass;
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    }
}

void sGrass::removeGrass(MtObject* pgrass) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 v1_0 = mGrass.mLength;
    if (v1_0 != 0) {
        MtObject* * v1_1 = mGrass.mpArray;
        unsigned int i1_3 = 0;
        u32 v4_0;
        unsigned int v5_1;
        u32 v5_2;
        unsigned int v5_3;
        for (;;) {
            if (pgrass == v1_1[i1_3]) {
                if (!mGrass.mAutoDelete) {
                    v4_0 = v1_0;
                } else {
                    if (pgrass == nullptr) {
                        v4_0 = v1_0;
                    } else {
                        delete pgrass;
                        v4_0 = mGrass.mLength;
                    }
                }
                if ((i1_3 + 1u) < v4_0) {
                    v5_1 = i1_3 + 1u;
                    v5_2 = v4_0;
                    v5_3 = i1_3;
                    for (;;) {
                        mGrass.mpArray[v5_3] = mGrass.mpArray[v5_1];
                        if (v5_2 != (v5_1 + 1u)) {
                            v5_3 = v5_1;
                            v5_1 = v5_1 + 1u;
                        } else {
                            break;
                        }
                    }
                }
                mGrass.mLength = v4_0 - 1u;
                break;
            } else {
                if ((i1_3 + 1u) < v1_0) {
                    i1_3 = i1_3 + 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sGrass::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeBeginDistance", &mFadeBeginDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeEndDistance", &mFadeEndDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedFade", &mForcedFade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeCurve", &mFadeCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedFadeCurve", &mForcedFadeCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisiblePercent", &mVisiblePercent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedVisiblePercent", &mForcedVisiblePercent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoreSmoothFade", &mMoreSmoothFade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLODBeginDistance", &mLODBeginDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLODEndDistance", &mLODEndDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLOD", &mLOD, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceOverrideVisiblePercent", &mResourceOverrideVisiblePercent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceVisiblePercent", &mResourceVisiblePercent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceOverrideClusterSize", &mResourceOverrideClusterSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResourceClusterSize", &mResourceClusterSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseAlphaToCoverage", &mUseAlphaToCoverage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindMask", &mWindMask, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightMaskMargine", &mLightMaskMargine, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightMaskBlendFactor", &mLightMaskBlendFactor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTarget", reinterpret_cast<MtObject* *>(&mpTarget), 19u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoCulling", &mNoCulling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOutputPath", &mOutputPath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSBCOffset", &mSBCOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mIsActiveGrassMulValue", reinterpret_cast<MT_MFUNC>(&::sGrass::isActiveGrassMulValue), reinterpret_cast<MT_MFUNC>(&::sGrass::setActiveGrassMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mGrassVisiblePercentMulValue", reinterpret_cast<MT_MFUNC>(&::sGrass::getGrassVisiblePercentMulValue), reinterpret_cast<MT_MFUNC>(&::sGrass::setGrassVisiblePercentMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGrassModeMinValue", reinterpret_cast<MT_MFUNC>(&::sGrass::getGrassModeMinValue), reinterpret_cast<MT_MFUNC>(&::sGrass::setGrassModeMinValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mGrassFadeBeginDistanceMulValue", reinterpret_cast<MT_MFUNC>(&::sGrass::getGrassFadeBeginDistanceMulValue), reinterpret_cast<MT_MFUNC>(&::sGrass::setGrassFadeBeginDistanceMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mGrassFadeEndDistanceMulValue", reinterpret_cast<MT_MFUNC>(&::sGrass::getGrassFadeEndDistanceMulValue), reinterpret_cast<MT_MFUNC>(&::sGrass::setGrassFadeEndDistanceMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mGrassNearClipDistanceMulValue", reinterpret_cast<MT_MFUNC>(&::sGrass::getGrassNearClipDistanceMulValue), reinterpret_cast<MT_MFUNC>(&::sGrass::setGrassNearClipDistanceMulValue), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* sGrass::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sGrass::begin() {
}

void sGrass::end() {
    u32 end = (u32)mFadeEndDistance;
    MtMatrix proj;
    proj.setOrthoLH(end, end, 1.0f, end * 2.0f);
    for (u32 i = 0; i < 8; i++) {
        if (sCamera::getInstance()->mViewport[i].mVisible) {
            uCamera* p_cam = sCamera::getInstance()->mViewport[i].mpCamera;
            if (p_cam != nullptr) {
                MtVector3 cpos = p_cam->mWorldCameraPos;
                f32 unit = end / 512.0f;
                cpos.x = floorf(cpos.x / unit) * unit;
                cpos.y += end;
                cpos.z = floorf(cpos.z / unit) * unit;
                mPointViewProj[i].setLookAtLH(cpos, cpos - MtVector3::AxisY, MtVector3::AxisX);
                mPointViewProj[i] *= proj;
            }
        }
    }
    mFlush = false;
}

void sGrass::addMark(MtObject* p_obj) {
    if (mMark.size() >= 512) {
        MtObject* p_tmp = mMark[0];
        if (p_tmp->isKindOf(cUnit::DTI)) {
            cUnit* p_unit = static_cast<cUnit*>(p_tmp);
            p_unit->kill();
        }
        mMark.erase(p_tmp);
    }
    mMark.add(p_obj);
}

void sGrass::delMark(MtObject* p_obj) {
    mMark.erase(p_obj);
}

__attribute__((weak)) void sGrass::setMark(cDraw* pdraw, const MtAABB& boundary) {
    DDON_STUB("sGrass::setMark")
    /* stub */
}

__attribute__((weak)) void sGrass::initGeometry() {
    DDON_STUB("sGrass::initGeometry")
    /* stub */
}

void sGrass::releaseGeometry() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    if (mpIndexBuffer != nullptr) {
        mpIndexBuffer->release();
        mpIndexBuffer = nullptr;
    }
    if (mpPointIndexBuffer != nullptr) {
        mpPointIndexBuffer->release();
        mpPointIndexBuffer = nullptr;
    }
    if (mp6IndexBuffer != nullptr) {
        mp6IndexBuffer->release();
        mp6IndexBuffer = nullptr;
    }
    if (mp64IndexBuffer != nullptr) {
        mp64IndexBuffer->release();
        mp64IndexBuffer = nullptr;
    }
    if (mp62IndexBuffer != nullptr) {
        mp62IndexBuffer->release();
        mp62IndexBuffer = nullptr;
    }
    if (mp6PointIndexBuffer != nullptr) {
        mp6PointIndexBuffer->release();
        mp6PointIndexBuffer = nullptr;
    }
    if (mp4VertexBuffer != nullptr) {
        mp4VertexBuffer->release();
        mp4VertexBuffer = nullptr;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

u32 sGrass::getLOD(f32 dist) {
    if (mLOD != 3) {
        return mLOD;
    }
    f32 lod_param = (dist - mLODBeginDistance) / (mLODEndDistance - mLODBeginDistance);
    lod_param = lod_param > 0.0f ? lod_param : 0.0f;
    lod_param = lod_param < 1.0f ? lod_param : 1.0f;
    return (u32)floorf(lod_param * 2.0f);
}

void sGrass::initLightMask() {
    lock();
    if (mpTarget == nullptr) {
        mpTarget = new (16u) nDraw::Texture(mPointMapSize, mPointMapSize, 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    } else {
        mpTarget->addRef();
    }
    if (mpDepth == nullptr) {
        mpDepth = new (16u) nDraw::Texture(mPointMapSize, mPointMapSize, 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    } else {
        mpDepth->addRef();
    }
    f32 halfSize = mPointMapSize * 0.5f;
    mPointMapHalfSize = MtVector4(halfSize, halfSize, 1.0f / halfSize, 1.0f / halfSize);
    f32 halfPixel = -1.0f / mPointMapSize;
    mPointMapHalfPixel = MtVector4(halfPixel, halfPixel, 0.0f, 0.0f);
    unlock();
}

void sGrass::releaseLightMask() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpTarget != nullptr) {
        s32 t0 = mpTarget->mRefCount;
        mpTarget->release();
        if (t0 == 1) {
            mpTarget = nullptr;
        }
        if (mpDepth != nullptr) {
            s32 t1 = mpDepth->mRefCount;
            mpDepth->release();
            if (t1 == 1) {
                mpDepth = nullptr;
            }
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mpDepth != nullptr) {
            s32 t1 = mpDepth->mRefCount;
            mpDepth->release();
            if (t1 == 1) {
                mpDepth = nullptr;
            }
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    }
}

bool sGrass::isActiveGrassMulValue() const {
    return mIsActiveGrassMulValue;
}

void sGrass::setActiveGrassMulValue(bool NewActiveGrassMulValue) {
    if (mIsActiveGrassMulValue != NewActiveGrassMulValue) {
        cSystem::cAutoCriticalSection CriticalSectionStart(this);
        mIsActiveGrassMulValue = NewActiveGrassMulValue;
        const u32 t0 = sUnit::getInstance()->mLineNum;
        for (u32 t1 = 0; t1 < t0; t1++) {
            sUnit* t2 = sUnit::getInstance();
            const u32 t3 = t2->getMoveLineId(t1);
            for (cUnit* t4 = t2->mMoveLine[t3].mpTop; t4 != nullptr; t4 = t4->mpNextUnit) {
                if (t4->isKindOf(uGrass::DTI)) {
                    uGrass* t5 = static_cast<uGrass*>(t4);
                    t5->reflectSystemValueUpdateVisiblePercent();
                    t5->reflectSystemValueUpdateShaderMode();
                    t5->reflectSystemValueUpdateFadeBeginDistance();
                    t5->reflectSystemValueUpdateFadeEndDistance();
                    t5->reflectSystemValueUpdateNearClipDistance();
                }
            }
        }
    }
}

f32 sGrass::getGrassVisiblePercentMulValue() const {
    if (mIsActiveGrassMulValue) {
        return mGrassVisiblePercentMulValue;
    } else {
        return 1.0f;
    }
}

void sGrass::setGrassVisiblePercentMulValue(f32 NewGrassVisiblePercentMulValue) {
    if (mGrassVisiblePercentMulValue != NewGrassVisiblePercentMulValue) {
        cSystem::cAutoCriticalSection CriticalSectionStart(this);
        mGrassVisiblePercentMulValue = NewGrassVisiblePercentMulValue;
        if (mIsActiveGrassMulValue) {
            const u32 t0 = sUnit::getInstance()->mLineNum;
            for (u32 t1 = 0; t1 < t0; t1++) {
                sUnit* t2 = sUnit::getInstance();
                const u32 t3 = t2->getMoveLineId(t1);
                for (cUnit* t4 = t2->mMoveLine[t3].mpTop; t4 != nullptr; t4 = t4->mpNextUnit) {
                    if (t4->isKindOf(uGrass::DTI)) {
                        static_cast<uGrass*>(t4)->reflectSystemValueUpdateVisiblePercent();
                    }
                }
            }
        }
    }
}

u32 sGrass::getGrassModeMinValue() const {
    if (mIsActiveGrassMulValue) {
        return mGrassModeMinValue;
    } else {
        return 0;
    }
}

void sGrass::setGrassModeMinValue(u32 NewGrassModeMinValue) {
    if (mGrassModeMinValue != NewGrassModeMinValue) {
        cSystem::cAutoCriticalSection CriticalSectionStart(this);
        mGrassModeMinValue = NewGrassModeMinValue;
        if (mIsActiveGrassMulValue) {
            const u32 t0 = sUnit::getInstance()->mLineNum;
            for (u32 t1 = 0; t1 < t0; t1++) {
                sUnit* t2 = sUnit::getInstance();
                const u32 t3 = t2->getMoveLineId(t1);
                for (cUnit* t4 = t2->mMoveLine[t3].mpTop; t4 != nullptr; t4 = t4->mpNextUnit) {
                    if (t4->isKindOf(uGrass::DTI)) {
                        static_cast<uGrass*>(t4)->reflectSystemValueUpdateShaderMode();
                    }
                }
            }
        }
    }
}

f32 sGrass::getGrassFadeBeginDistanceMulValue() const {
    if (mIsActiveGrassMulValue) {
        return mGrassFadeBeginDistanceMulValue;
    } else {
        return 1.0f;
    }
}

void sGrass::setGrassFadeBeginDistanceMulValue(f32 NewFadeInDistanceMulValue) {
    if (mGrassFadeBeginDistanceMulValue != NewFadeInDistanceMulValue) {
        cSystem::cAutoCriticalSection CriticalSectionStart(this);
        mGrassFadeBeginDistanceMulValue = NewFadeInDistanceMulValue;
        if (mIsActiveGrassMulValue) {
            const u32 t0 = sUnit::getInstance()->mLineNum;
            for (u32 t1 = 0; t1 < t0; t1++) {
                sUnit* t2 = sUnit::getInstance();
                const u32 t3 = t2->getMoveLineId(t1);
                for (cUnit* t4 = t2->mMoveLine[t3].mpTop; t4 != nullptr; t4 = t4->mpNextUnit) {
                    if (t4->isKindOf(uGrass::DTI)) {
                        static_cast<uGrass*>(t4)->reflectSystemValueUpdateFadeBeginDistance();
                    }
                }
            }
        }
    }
}

f32 sGrass::getGrassFadeEndDistanceMulValue() const {
    if (mIsActiveGrassMulValue) {
        return mGrassFadeEndDistanceMulValue;
    } else {
        return 1.0f;
    }
}

void sGrass::setGrassFadeEndDistanceMulValue(f32 NewFadeOutDistanceMulValue) {
    if (mGrassFadeEndDistanceMulValue != NewFadeOutDistanceMulValue) {
        cSystem::cAutoCriticalSection CriticalSectionStart(this);
        mGrassFadeEndDistanceMulValue = NewFadeOutDistanceMulValue;
        if (mIsActiveGrassMulValue) {
            const u32 t0 = sUnit::getInstance()->mLineNum;
            for (u32 t1 = 0; t1 < t0; t1++) {
                sUnit* t2 = sUnit::getInstance();
                const u32 t3 = t2->getMoveLineId(t1);
                for (cUnit* t4 = t2->mMoveLine[t3].mpTop; t4 != nullptr; t4 = t4->mpNextUnit) {
                    if (t4->isKindOf(uGrass::DTI)) {
                        static_cast<uGrass*>(t4)->reflectSystemValueUpdateFadeEndDistance();
                    }
                }
            }
        }
    }
}

f32 sGrass::getGrassNearClipDistanceMulValue() const {
    if (mIsActiveGrassMulValue) {
        return mGrassNearClipDistanceMulValue;
    } else {
        return 1.0f;
    }
}

void sGrass::setGrassNearClipDistanceMulValue(f32 NewNearClipDistanceMulValue) {
    if (mGrassNearClipDistanceMulValue != NewNearClipDistanceMulValue) {
        cSystem::cAutoCriticalSection CriticalSectionStart(this);
        mGrassNearClipDistanceMulValue = NewNearClipDistanceMulValue;
        if (mIsActiveGrassMulValue) {
            const u32 t0 = sUnit::getInstance()->mLineNum;
            for (u32 t1 = 0; t1 < t0; t1++) {
                sUnit* t2 = sUnit::getInstance();
                const u32 t3 = t2->getMoveLineId(t1);
                for (cUnit* t4 = t2->mMoveLine[t3].mpTop; t4 != nullptr; t4 = t4->mpNextUnit) {
                    if (t4->isKindOf(uGrass::DTI)) {
                        static_cast<uGrass*>(t4)->reflectSystemValueUpdateNearClipDistance();
                    }
                }
            }
        }
    }
}

inline sGrass::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sGrass::MyDTI sGrass::DTI("sGrass", &::cSystem::DTI, 928ul, 0u, 0u);

sGrass* sGrass::mpInstance;

MtObject* sGrass::MyDTI::newInstance() const {
    return new (16u) sGrass;
}

