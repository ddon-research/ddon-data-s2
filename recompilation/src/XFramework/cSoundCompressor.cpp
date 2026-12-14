// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundCompressor.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtSynchronize.h"
#include "cSoundEffect.h"
#include "sSound.h"
#include "../generated/shared/vectormath_aos.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundCompressor::cSoundCompressor() {
    DDON_STUB("cSoundCompressor::cSoundCompressor")
    /* stub */
}

cSoundCompressor::~cSoundCompressor() {
    DDON_STUB("cSoundCompressor::~cSoundCompressor")
    /* stub */
}

__attribute__((weak)) void cSoundCompressor::execute(f32* pBuffer, const u32 sampleNum, const u32 channelNum) {
    DDON_STUB("cSoundCompressor::execute")
    /* stub */
}

__attribute__((weak)) void cSoundCompressor::setEnable(const bool enable) {
    DDON_STUB("cSoundCompressor::setEnable")
    /* stub */
}

void cSoundCompressor::setThreshold(const f32 threshold) {
    if (-60.0f > threshold) {
        mThreshold = -60.0f;
    } else {
        mThreshold = !(threshold > 0.0f) ? threshold : 0.0f;
    }
    updateParam();
}

__attribute__((weak)) void cSoundCompressor::setRatio(const f32 ratio) {
    DDON_STUB("cSoundCompressor::setRatio")
    /* stub */
}

__attribute__((weak)) void cSoundCompressor::setAttackTime(const f32 attackTime) {
    DDON_STUB("cSoundCompressor::setAttackTime")
    /* stub */
}

__attribute__((weak)) void cSoundCompressor::setReleaseTime(const f32 releaseTime) {
    DDON_STUB("cSoundCompressor::setReleaseTime")
    /* stub */
}

__attribute__((weak)) void cSoundCompressor::setPostGain(const f32 postGain) {
    DDON_STUB("cSoundCompressor::setPostGain")
    /* stub */
}

__attribute__((weak)) void cSoundCompressor::updateParam() {
    DDON_STUB("cSoundCompressor::updateParam")
    /* stub */
}

