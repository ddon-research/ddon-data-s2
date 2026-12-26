// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtOscillator.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtOscillator::updateSine(f32 dt) {
    const f32 pi2 = 6.28318548f;
    mCurrentTime += dt;
    f32 ratio = mCurrentTime / mFrameTime * mFrequency;
    if (ratio >= 1.0f) {
        if (mTriggerMode) {
            mTriggerEnd = true;
            mCurrentAmp = 0.0f;
            mCurrentValue = mDefaultValue;
            mCurrentTime = 0.0f;
            return;
        }
        ratio -= 1.0f;
        mCurrentTime = mFrameTime * ratio / mFrequency;
    }
    ratio *= pi2;
    mCurrentAmp = mAmplitude * MtMath::sinT(ratio);
    mCurrentValue = mCurrentAmp + mDefaultValue;
}

