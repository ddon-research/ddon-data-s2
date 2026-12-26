// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include "cSoundLimitter.h"
#include "../MT/MtSynchronize.h"
#include "cSoundEffect.h"
#include "../generated/shared/nSound.constants.h"
#include "../generated/shared/vectormath_aos.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundLimitter::cSoundLimitter() {
    mEnable = false;
    mThreshold = 0.0f;
    mOutCeiling = 0.0f;
    updateParam();
}

cSoundLimitter::~cSoundLimitter() {
}

void cSoundLimitter::execute(f32* pBuffer, const u32 sampleNum, const u32 channelNum) {
    if (!mEnable) {
        return;
    }
    MtAutoCriticalSection acs(&mParamSection);
    const SoundVector v_outceiling = replicate(mOutCeilingRatio);
    SoundVector* pv_buffer = reinterpret_cast<SoundVector*>(pBuffer);
    for (u32 i = 0; i < sampleNum * channelNum / 4; i++) {
        *pv_buffer = cSoundEffect::clamp(*pv_buffer, replicate(-mThresholdRatio), replicate(mThresholdRatio));
        *pv_buffer = multiple(*pv_buffer, v_outceiling);
        pv_buffer++;
    }
}

void cSoundLimitter::setEnable(const bool enable) {
    mEnable = enable;
    if (scePthreadMutexLock(&mParamSection.mCSection) != 0) {
        abort();
    }
    f32 t0 = mThreshold;
    if (-96.0f >= t0) {
        mThresholdRatio = 0.0f;
    } else {
        mThresholdRatio = powf(10.0f, t0 / 20.0f);
    }
    if (-96.0f >= (mOutCeiling - t0)) {
        mOutCeilingRatio = 0.0f;
    } else {
        mOutCeilingRatio = powf(10.0f, (mOutCeiling - t0) / 20.0f);
    }
    if (scePthreadMutexUnlock(&mParamSection.mCSection) != 0) {
        abort();
    }
}

void cSoundLimitter::setThreshold(const f32 threshold) {
    if (-60.0f > threshold) {
        mThreshold = -60.0f;
        if (scePthreadMutexLock(&mParamSection.mCSection) != 0) {
            abort();
        }
        f32 t0 = mThreshold;
        if (-96.0f >= t0) {
            mThresholdRatio = 0.0f;
        } else {
            mThresholdRatio = powf(10.0f, t0 / 20.0f);
        }
        if (-96.0f >= (mOutCeiling - t0)) {
            mOutCeilingRatio = 0.0f;
        } else {
            mOutCeilingRatio = powf(10.0f, (mOutCeiling - t0) / 20.0f);
        }
        if (scePthreadMutexUnlock(&mParamSection.mCSection) != 0) {
            abort();
        }
    } else {
        mThreshold = !(threshold > 0.0f) ? threshold : 0.0f;
        if (scePthreadMutexLock(&mParamSection.mCSection) != 0) {
            abort();
        }
        f32 t0 = mThreshold;
        if (-96.0f >= t0) {
            mThresholdRatio = 0.0f;
        } else {
            mThresholdRatio = powf(10.0f, t0 / 20.0f);
        }
        if (-96.0f >= (mOutCeiling - t0)) {
            mOutCeilingRatio = 0.0f;
        } else {
            mOutCeilingRatio = powf(10.0f, (mOutCeiling - t0) / 20.0f);
        }
        if (scePthreadMutexUnlock(&mParamSection.mCSection) != 0) {
            abort();
        }
    }
}

void cSoundLimitter::setOutCeiling(const f32 outCeiling) {
    if (-30.0f > outCeiling) {
        mOutCeiling = -30.0f;
        if (scePthreadMutexLock(&mParamSection.mCSection) != 0) {
            abort();
        }
        f32 t0 = mThreshold;
        if (-96.0f >= t0) {
            mThresholdRatio = 0.0f;
        } else {
            mThresholdRatio = powf(10.0f, t0 / 20.0f);
        }
        if (-96.0f >= (mOutCeiling - t0)) {
            mOutCeilingRatio = 0.0f;
        } else {
            mOutCeilingRatio = powf(10.0f, (mOutCeiling - t0) / 20.0f);
        }
        if (scePthreadMutexUnlock(&mParamSection.mCSection) != 0) {
            abort();
        }
    } else {
        mOutCeiling = !(outCeiling > 0.0f) ? outCeiling : 0.0f;
        if (scePthreadMutexLock(&mParamSection.mCSection) != 0) {
            abort();
        }
        f32 t0 = mThreshold;
        if (-96.0f >= t0) {
            mThresholdRatio = 0.0f;
        } else {
            mThresholdRatio = powf(10.0f, t0 / 20.0f);
        }
        if (-96.0f >= (mOutCeiling - t0)) {
            mOutCeilingRatio = 0.0f;
        } else {
            mOutCeilingRatio = powf(10.0f, (mOutCeiling - t0) / 20.0f);
        }
        if (scePthreadMutexUnlock(&mParamSection.mCSection) != 0) {
            abort();
        }
    }
}

inline void cSoundLimitter::updateParam() {
    mParamSection.lock();
    if (mThreshold <= -96.0f) {
        mThresholdRatio = 0.0f;
    } else {
        mThresholdRatio = powf(10.0f, mThreshold / 20.0f);
    }
    if (mOutCeiling - mThreshold <= -96.0f) {
        mOutCeilingRatio = 0.0f;
    } else {
        mOutCeilingRatio = powf(10.0f, (mOutCeiling - mThreshold) / 20.0f);
    }
    mParamSection.unlock();
}

