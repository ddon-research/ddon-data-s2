// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include "cSoundLimitter.h"
#include "../MT/MtSynchronize.h"
#include "cSoundEffect.h"
#include "../generated/shared/vectormath_aos.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundLimitter::cSoundLimitter() {
    DDON_STUB("cSoundLimitter::cSoundLimitter")
    /* stub */
}

cSoundLimitter::~cSoundLimitter() {
    DDON_STUB("cSoundLimitter::~cSoundLimitter")
    /* stub */
}

__attribute__((weak)) void cSoundLimitter::execute(f32* pBuffer, const u32 sampleNum, const u32 channelNum) {
    DDON_STUB("cSoundLimitter::execute")
    /* stub */
}

void cSoundLimitter::setEnable(const bool enable) {
    // Approximate from the ELF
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

__attribute__((weak)) void cSoundLimitter::setThreshold(const f32 threshold) {
    DDON_STUB("cSoundLimitter::setThreshold")
    /* stub */
}

__attribute__((weak)) void cSoundLimitter::setOutCeiling(const f32 outCeiling) {
    DDON_STUB("cSoundLimitter::setOutCeiling")
    /* stub */
}

