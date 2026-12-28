// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundCompressor.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtSynchronize.h"
#include "cSoundEffect.h"
#include "../generated/shared/nSound.constants.h"
#include "sSound.h"
#include "../generated/shared/vectormath_aos.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundCompressor::cSoundCompressor() {
    mIsInitialize = false;
    mEnable = false;
    mThreshold = 0.0f;
    mRatio = 1.0f;
    mAttackTime = 0.01f;
    mReleaseTime = 5.0f;
    mPostGain = 0.0f;
    mCalcGainSkipCount = 0;
    mPeak = 0.0f;
    mpLookaheadBuffer = nullptr;
    mLookaheadBufferPos = 0;
    mGain = 1.0f;
    memset(mGainArray, 0, 128ul);
    updateParam();
}

void cSoundCompressor::updateParam() {
    MtAutoCriticalSection acs(&mParamSection);
    mPostGainRatio = mPostGain <= -96.0f ? 0.0f : powf(10.0f, mPostGain / 20.0f);
    mThresholdRatio = mThreshold <= -96.0f ? 0.0f : powf(10.0f, mThreshold / 20.0f);
    if (mAttackTime > 0.01f) {
        f32 ad = 1.0f / (-(mAttackTime * 48000.0f) / 1000.0f) * 5.0f;
        mAttackDelta = ad + 1.0f;
    } else {
        mAttackDelta = 0.0f;
    }
    if (mReleaseTime > 0.01f) {
        f32 rd = 1.0f / (-(mReleaseTime * 48000.0f) / 1000.0f) * (1.0f - mThresholdRatio);
        mReleaseDelta = rd + 1.0f;
    } else {
        mReleaseDelta = 0.0f;
    }
    mEnvelope = mThresholdRatio;
}

cSoundCompressor::~cSoundCompressor() {
    if (mpLookaheadBuffer != nullptr) {
        ::MtMemoryAllocator::getAllocator(::sSound::DTI)->memFree(mpLookaheadBuffer);
    }
}

__attribute__((weak)) void cSoundCompressor::execute(f32* pBuffer, const u32 sampleNum, const u32 channelNum) {
    DDON_STUB("cSoundCompressor::execute")
    /* stub */
}

void cSoundCompressor::setEnable(const bool enable) {
    if (enable) {
        if (!mIsInitialize) {
            if (!mpLookaheadBuffer) {
                mpLookaheadBuffer = static_cast<f32*>(MtMemoryAllocator::getAllocator(sSound::DTI)->memAlloc(8192, 16));
                if (mpLookaheadBuffer) {
                    memset(mpLookaheadBuffer, 0, 8192);
                }
            }
            mIsInitialize = true;
        }
    } else {
        mLookaheadBufferPos = 0;
        mPeak = 0.0f;
        if (mpLookaheadBuffer) {
            memset(mpLookaheadBuffer, 0, 8192);
        }
        mCalcGainSkipCount = 0;
        mGain = 1.0f;
        memset(mGainArray, 0, 128);
    }
    mEnable = enable;
    updateParam();
}

void cSoundCompressor::setThreshold(const f32 threshold) {
    if (-60.0f > threshold) {
        mThreshold = -60.0f;
    } else {
        mThreshold = !(threshold > 0.0f) ? threshold : 0.0f;
    }
    updateParam();
}

void cSoundCompressor::setRatio(const f32 ratio) {
    mRatio = ratio < 1.0f ? 1.0f : ratio > 100.0f ? 100.0f : ratio;
    updateParam();
}

void cSoundCompressor::setAttackTime(const f32 attackTime) {
    mAttackTime = attackTime < 0.01f ? 0.01f : attackTime > 500.0f ? 500.0f : attackTime;
    updateParam();
}

void cSoundCompressor::setReleaseTime(const f32 releaseTime) {
    mReleaseTime = releaseTime < 5.0f ? 5.0f : releaseTime > 5000.0f ? 5000.0f : releaseTime;
    updateParam();
}

void cSoundCompressor::setPostGain(const f32 postGain) {
    mPostGain = (postGain < 0.0f) ? 0.0f : (postGain > 40.0f) ? 40.0f : postGain;
    updateParam();
}

