// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundPicolaPitchShift.h"
#include "../MT/MtSynchronize.h"
#include "rSoundSource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void cSoundPicolaPitchShift::executeFundamentalPeriod() {
    DDON_STUB("cSoundPicolaPitchShift::executeFundamentalPeriod")
    /* stub */
}

__attribute__((weak)) void cSoundPicolaPitchShift::executePitchShift() {
    DDON_STUB("cSoundPicolaPitchShift::executePitchShift")
    /* stub */
}

__attribute__((weak)) void cSoundPicolaPitchShift::executeResample() {
    DDON_STUB("cSoundPicolaPitchShift::executeResample")
    /* stub */
}

cSoundPicolaPitchShift::cSoundPicolaPitchShift() {
    DDON_STUB("cSoundPicolaPitchShift::cSoundPicolaPitchShift")
    /* stub */
}

cSoundPicolaPitchShift::~cSoundPicolaPitchShift() {
    DDON_STUB("cSoundPicolaPitchShift::~cSoundPicolaPitchShift")
    /* stub */
}

__attribute__((weak)) void cSoundPicolaPitchShift::executeProcess(f32* pData, const u32 frames, const u32 channels) {
    DDON_STUB("cSoundPicolaPitchShift::executeProcess")
    /* stub */
}

void cSoundPicolaPitchShift::initBuffer() {
    // Approximate from the ELF
    mFundamentalPeriod = 0;
    mFundamentalFrequency = 0.0f;
    mLoopCounter = 0;
    memset(static_cast<void*>(&mInputBuffer[0]), 0, 24576ul);
    mStackingResidueSamples = 0.0f;
    mCrossCount = 0;
    mResidueSamples = 0.0f;
    mGap = 0;
    mCount = 0;
    mL_Shift = 0;
    mTp_Shift = 0;
    mL = 0;
    mTp = 0;
}

__attribute__((weak)) void cSoundPicolaPitchShift::setCent(s32 cent) {
    DDON_STUB("cSoundPicolaPitchShift::setCent")
    /* stub */
}

cSoundPicolaPitchShift::Resample::~Resample() {
}

__attribute__((weak)) void cSoundPicolaPitchShift::Resample::initFIR() {
    DDON_STUB("cSoundPicolaPitchShift::Resample::initFIR")
    /* stub */
}

