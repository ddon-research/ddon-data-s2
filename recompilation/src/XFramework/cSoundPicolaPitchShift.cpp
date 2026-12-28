// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundPicolaPitchShift.h"
#include "../MT/MtSynchronize.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundSource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundPicolaPitchShift::Resample::~Resample() {
}

void cSoundPicolaPitchShift::Resample::initFIR() {
    mUnit = static_cast<f32>(mOutputSamples) / static_cast<f32>(mInputSamples);
    if (mDegree % 2 != 0) {
        return;
    }
    memset(mFIR, 0, sizeof(mFIR));
    memset(mKaiser, 0, sizeof(mKaiser));
    u32 count = 1;
    mFIR[mDegree / 2] = 1.0f;
    for (u32 i = mDegree / 2 + 1; i < mDegree + 1; i++) {
        mFIR[i] = sin(3.14159265358979323846f * (static_cast<f32>(count) / mUnit)) / (3.14159265358979323846f * (static_cast<f32>(count) / mUnit));
        mFIR[mDegree / 2 - count] = mFIR[i];
        count++;
    }
    f32 numerator = 1.0f;
    f32 denominator = 1.0f;
    f32 tmp = 0.0f;
    f32 M = static_cast<f32>(mDegree) * 0.5f;
    f32 factorial = 0.0f;
    for (u32 i = 0; i < mDegree / 2 + 1; i++) {
        tmp = static_cast<f32>(i) / M;
        tmp = mAlpha * sqrtf(1.0f - tmp * tmp);
        numerator = 1.0f;
        denominator = 1.0f;
        for (u32 j = 1; j < mR; j++) {
            factorial = static_cast<f32>(j);
            for (u32 k = j - 1; k > 0; k--) {
                factorial *= static_cast<f32>(k);
            }
            numerator += powf(powf(tmp * 0.5f, static_cast<f32>(j)) / factorial, 2.0f);
            denominator += powf(powf(mAlpha * 0.5f, static_cast<f32>(j)) / factorial, 2.0f);
        }
        mKaiser[mDegree / 2 + i] = numerator / denominator;
        mKaiser[mDegree / 2 - i] = mKaiser[mDegree / 2 + i];
    }
    for (u32 i = 0; i < mFIRSize; i++) {
        mFIR[i] = mFIR[i] * mKaiser[i];
    }
    f32 norm = 0.0f;
    for (u32 i = 0; i < mFIRSize; i++) {
        norm += mFIR[i];
    }
    for (u32 i = 0; i < mFIRSize; i++) {
        mFIR[i] /= norm;
    }
}

cSoundPicolaPitchShift::cSoundPicolaPitchShift() {
    mMinFreq = DEFAULT_MIN_FREQ;
    mMaxFreq = DEFAULT_MAX_FREQ;
    mAmdfWindow = DEFAULT_FS / DEFAULT_MIN_FREQ;
    mMinPeriod = DEFAULT_FS / DEFAULT_MAX_FREQ;
    mMaxPeriod = DEFAULT_FS / DEFAULT_MIN_FREQ;
    mChannels = DEFAULT_CHANNELS;
    mSamplesPerFrame = DEFAULT_SAMPLES_PER_FRAME;
    mRatio = 1.0f;
    mCent = 0;
    mSamplesPerFrameForResample = DEFAULT_SAMPLES_PER_FRAME;
    mOffsetShift = DEFAULT_SAMPLES_PER_FRAME * DEFAULT_OFFSET_SHIFT_NUM;
    mDegree = DEFAULT_DEGREE;
    mBessel = DEFAULT_BESSEL;
    mAlpha = DEFAULT_ALPHA;
    mOffsetInput = DEFAULT_SAMPLES_PER_FRAME * DEFAULT_OFFSET_INPUT_NUM;
    mOffsetCalc = DEFAULT_SAMPLES_PER_FRAME * DEFAULT_OFFSET_CALC_NUM;
    mSamples = 0;
    mPeriodNum = 0;
    mpPeriod = nullptr;
    mLoop = false;
    mLoopStart = 0;
    mLoopEnd = 0;
    mFundamentalPeriod = 0;
    mFundamentalFrequency = 0.0f;
    memset(mInputBuffer, 0, sizeof(mInputBuffer));
    memset(mShiftedBuffer, 0, sizeof(mShiftedBuffer));
    mL = 0;
    mTp = 0;
    mL_Shift = 0;
    mTp_Shift = 0;
    mGap = 0;
    mCount = 0;
    mCrossCount = 0;
    mResidueSamples = 0.0f;
    mStackingResidueSamples = 0.0f;
    s32 cent = -CENT_PER_OCTAVE;
    f32 trueRatio = 0.5f;
    u32 outputSample = floorf(trueRatio * mSamplesPerFrame + 0.5f);
    for (short i = 0; i < 25; i++) {
        mpResampleArray[i] = new Resample(outputSample, mShiftedBuffer, mSamplesPerFrame, DEFAULT_FS, mDegree, mBessel, mAlpha);
        mpResampleArray[i]->initFIR();
        cent += 100;
        trueRatio = powf(2.0f, cent / static_cast<f32>(CENT_PER_OCTAVE));
        outputSample = floorf(trueRatio * mSamplesPerFrame + 0.5f);
    }
    mpResample = mpResampleArray[12];
    mLatencyFlames = 0;
    mIsProcess = false;
}

cSoundPicolaPitchShift::~cSoundPicolaPitchShift() {
    for (short i = 0; i < 25; i++) {
        if (mpResampleArray[i] != nullptr) {
            delete mpResampleArray[i];
        }
    }
}

void cSoundPicolaPitchShift::setCent(s32 cent) {
    if (cent >= -CENT_PER_OCTAVE && cent <= CENT_PER_OCTAVE) {
        mCent = cent / 100 * 100;
        if (abs((cent - mCent) * 2) >= 100) {
            if (cent >= 0) {
                mCent += 100;
            } else {
                mCent -= 100;
            }
        }
    } else if (cent < -CENT_PER_OCTAVE) {
        mCent = -CENT_PER_OCTAVE;
    } else {
        mCent = CENT_PER_OCTAVE;
    }
    f32 trueRatio = powf(2.0f, mCent / static_cast<f32>(CENT_PER_OCTAVE));
    mSamplesPerFrameForResample = floorf(trueRatio * mSamplesPerFrame + 0.5f);
    mRatio = static_cast<f32>(mSamplesPerFrameForResample) / mSamplesPerFrame;
    mOffsetShift = mSamplesPerFrameForResample * DEFAULT_OFFSET_SHIFT_NUM;
    mpResample = nullptr;
    for (u16 i = 0; i < 25; i++) {
        if (mpResampleArray[i]->mInputSamples == mSamplesPerFrameForResample) {
            mpResample = mpResampleArray[i];
            break;
        }
    }
}

void cSoundPicolaPitchShift::executeProcess(f32* pData, const u32 frames, const u32 channels) {
    mProcessSection.lock();
    mChannels = channels;
    mSamplesPerFrame = frames;
    if (mLoopCounter == 0) {
        memset(mInputBuffer, 0, sizeof(mInputBuffer) + sizeof(mShiftedBuffer));
        mIsProcess = true;
    }
    setInputBuffer(pData);
    if (mLoopCounter == 1) {
        executeFundamentalPeriod();
    }
    if (mLoopCounter < PITCH_SHIFT_LATENCY_FLAMES) {
        mProcessSection.unlock();
        return;
    }
    executePitchShift();
    if (mLoopCounter < PITCH_SHIFT_LATENCY_FLAMES + 1) {
        mProcessSection.unlock();
        return;
    }
    executeResample();
    setOutputBuffer(pData);
    mProcessSection.unlock();
}

void cSoundPicolaPitchShift::executeFundamentalPeriod() {
    u32 samples = mSamples;
    for (u32 j = 0; j < mPeriodNum - 1; j++) {
        if (mpPeriod[j].samples <= samples && samples <= mpPeriod[j + 1].samples) {
            mFundamentalPeriod = mpPeriod[j].period;
            break;
        }
    }
    if (mMinPeriod > mFundamentalPeriod) {
        mFundamentalPeriod = mMinPeriod;
    } else if (mFundamentalPeriod > mMaxPeriod) {
        mFundamentalPeriod = mMaxPeriod;
    }
    if (mFundamentalPeriod != 0) {
        mFundamentalFrequency = static_cast<f32>(DEFAULT_FS) / mFundamentalPeriod;
    }
    mTp = mFundamentalPeriod;
    if (mRatio > 1.0f) {
        mL = floorf(mTp / (mRatio - 1.0f) + 0.5f);
        mResidueSamples = mTp / (mRatio - 1.0f) - mL;
    } else {
        mL = floorf(mRatio * mTp / (1.0f - mRatio) + 0.5f);
        mResidueSamples = mRatio * mTp / (1.0f - mRatio) - mL;
    }
}

__attribute__((weak)) void cSoundPicolaPitchShift::executePitchShift() {
    DDON_STUB("cSoundPicolaPitchShift::executePitchShift")
    /* stub */
}

void cSoundPicolaPitchShift::executeResample() {
    if (mpResample) {
        mpResample->setInputData(&mShiftedBuffer[mSamplesPerFrameForResample]);
        mpResample->executeResample();
    }
}

void cSoundPicolaPitchShift::initBuffer() {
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

inline void cSoundPicolaPitchShift::setInputBuffer(f32* pData) {
    memmove(mInputBuffer, &mInputBuffer[mSamplesPerFrame], sizeof(f32) * mSamplesPerFrame * DEFAULT_OFFSET_INPUT_NUM);
    memcpy(&mInputBuffer[mOffsetInput], pData, sizeof(f32) * mSamplesPerFrame);
    memset(pData, 0, sizeof(f32) * mSamplesPerFrame);
    mLoopCounter++;
}

inline void cSoundPicolaPitchShift::setOutputBuffer(f32* pData) {
    if (mpResample) {
        memcpy(pData, mpResample->getOutputData(), sizeof(f32) * mSamplesPerFrame);
    }
}

inline cSoundPicolaPitchShift::Resample::Resample(u32 inputSample, f32* inputData, u32 outputSample, u32 fs, u32 degree, u32 bessel, u32 alpha) {
    mCh = 0;
    mAlpha = alpha;
    mR = bessel;
    mFIRSize = degree + 1;
    mInputSamples = inputSample;
    mpInput = inputData;
    mOutputSamples = outputSample;
    memset(mFIR, 0, sizeof(mFIR));
    memset(mKaiser, 0, sizeof(mKaiser));
    memset(mOutput, 0, sizeof(mOutput));
    mUnit = static_cast<f32>(mOutputSamples) / mInputSamples;
    mDegree = degree;
}

inline void cSoundPicolaPitchShift::Resample::executeResample() {
    s32 limit = mDegree / 2;
    s32 pp = 0;
    s32 lp = 0;
    f32 convolution = 0.0f;
    s32 suffix_min = 0;
    s32 suffix_max = 0;
    f32 distance = 0.0f;
    f32 coef = 0.0f;
    u32 count = 0;
    for (s32 i = 0; i < static_cast<s32>(mOutputSamples); i++) {
        convolution = 0.0f;
        count = 0;
        for (s32 j = i - limit; j <= i + limit; j++) {
            f32 position = static_cast<f32>(j) / mUnit;
            pp = static_cast<s32>(position + 1.0f) > 0 ? static_cast<s32>(position) : static_cast<s32>(position) - 1;
            suffix_max = pp + 1;
            distance = position - static_cast<f32>(pp);
            coef = mFIR[count];
            if (i - 1 <= j && j <= i + 1) {
                convolution += coef * (mpInput[pp] + distance * ((mpInput[suffix_max] - mpInput[pp]) * distance));
            } else {
                convolution += coef * (mpInput[pp] + (mpInput[suffix_max] - mpInput[pp]) * distance);
            }
            count++;
        }
        mOutput[i] = convolution;
    }
}

