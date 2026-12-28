// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "cSoundMeterRms.h"
#include "../MT/MtSynchronize.h"
#include "../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundMeterRms::cSoundMeterRms() : mChannels(6), mIndexUpdating(0), mFramesResidual(0) {
    mRmsMono.v = -96.0f;
    mRmsStereo.l = -96.0f;
    mRmsStereo.r = -96.0f;
    mRmsSurround51.l = -96.0f;
    mRmsSurround51.r = -96.0f;
    mRmsSurround51.c = -96.0f;
    mRmsSurround51.lf = -96.0f;
    mRmsSurround51.ls = -96.0f;
    mRmsSurround51.rs = -96.0f;
    memset(mBlocks, 0, sizeof(mBlocks));
    memset(mSummation, 0, sizeof(mSummation));
    memset(mRms, 0, sizeof(mRms));
}

cSoundMeterRms::~cSoundMeterRms() {
}

void cSoundMeterRms::initialize(const u8 channels) {
    if (scePthreadMutexLock(&mMutex.mCSection) != 0) {
        abort();
    }
    mChannels = channels;
    memset(static_cast<void*>(&mIndexUpdating), 0, 808ul);
    mRmsMono.v = -96.0f;
    mRmsStereo.l = -96.0f;
    mRmsStereo.r = -96.0f;
    mRmsSurround51.l = -96.0f;
    mRmsSurround51.r = -96.0f;
    mRmsSurround51.c = -96.0f;
    mRmsSurround51.lf = -96.0f;
    mRmsSurround51.ls = -96.0f;
    mRmsSurround51.rs = -96.0f;
    if (scePthreadMutexUnlock(&mMutex.mCSection) != 0) {
        abort();
    }
}

void cSoundMeterRms::measure() {
    mMutex.lock();
    for (size_t ch = 0; ch < mChannels; ch++) {
        mRms[ch] = mSummation[ch] / SamplesRMS_300;
        mRms[ch] = mRms[ch] > 0.0f ? sqrtf(mRms[ch]) : 0.0f;
    }
    switch (mChannels) {
        case 1:
            mRmsMono.v = mRms[0];
            mRmsMono.floattodB();
            break;
        case 2:
            mRmsStereo.l = mRms[0];
            mRmsStereo.r = mRms[1];
            mRmsStereo.floattodB();
            break;
        case 6:
            mRmsSurround51.l = mRms[0];
            mRmsSurround51.r = mRms[1];
            mRmsSurround51.c = mRms[2];
            mRmsSurround51.lf = mRms[3];
            mRmsSurround51.ls = mRms[4];
            mRmsSurround51.rs = mRms[5];
            mRmsSurround51.floattodB();
            break;
    }
    mMutex.unlock();
}

void cSoundMeterRms::VolumeSurround51::floattodB() {
    l = calcFloat2Decibel(l);
    r = calcFloat2Decibel(r);
    c = calcFloat2Decibel(c);
    lf = calcFloat2Decibel(lf);
    ls = calcFloat2Decibel(ls);
    rs = calcFloat2Decibel(rs);
}

void cSoundMeterRms::update(f32* data_ptr, const size_t frames, const u8 channels) {
    mMutex.lock();
    if (mChannels != channels) {
        initialize(channels);
    }
    f32* pointer = data_ptr;
    if (mFramesResidual != 0) {
        const size_t offset = mIndexUpdating * mChannels;
        for (size_t flame = 0; flame < mFramesResidual; flame++) {
            for (size_t ch = 0; ch < mChannels; ch++) {
                mBlocks[offset + ch] += (*pointer) * (*pointer);
                pointer++;
            }
        }
        incrementIndexUpdating();
    }
    const size_t frames_wo_residue_prev = frames - mFramesResidual;
    const size_t counts = frames_wo_residue_prev / SamplesRMS_10;
    for (size_t count = 0; count < counts; count++) {
        const size_t offset = mIndexUpdating * mChannels;
        for (size_t flame = 0; flame < SamplesRMS_10; flame++) {
            for (size_t ch = 0; ch < mChannels; ch++) {
                mBlocks[offset + ch] += (*pointer) * (*pointer);
                pointer++;
            }
        }
        incrementIndexUpdating();
    }
    const size_t frames_residue = frames - mFramesResidual - counts * SamplesRMS_10;
    if (frames_residue != 0) {
        const size_t offset = mIndexUpdating * mChannels;
        for (size_t flame = 0; flame < frames_residue; flame++) {
            for (size_t ch = 0; ch < mChannels; ch++) {
                mBlocks[offset + ch] += (*pointer) * (*pointer);
                pointer++;
            }
        }
    }
    mFramesResidual = (frames_residue != 0) ? (SamplesRMS_10 - frames_residue) : 0;
    mMutex.unlock();
}

const cSoundMeterRms::Volume& cSoundMeterRms::getRmsMono() const {
    return mRmsMono;
}

const cSoundMeterRms::VolumeStereo& cSoundMeterRms::getRmsStereo() const {
    return mRmsStereo;
}

const cSoundMeterRms::VolumeSurround51& cSoundMeterRms::getRmsSurround51() const {
    return mRmsSurround51;
}

inline void cSoundMeterRms::incrementIndexUpdating() {
    // unproven
    const size_t offset_prev = mIndexUpdating * mChannels;
    for (size_t ch = 0; ch < mChannels; ch++) {
        mSummation[ch] += mBlocks[offset_prev + ch];
    }
    mIndexUpdating++;
    if (mIndexUpdating >= BlocksRms_300) {
        mIndexUpdating = 0;
    }
    const size_t offset_next = mIndexUpdating * mChannels;
    for (size_t ch = 0; ch < mChannels; ch++) {
        mSummation[ch] -= mBlocks[offset_next + ch];
        mBlocks[offset_next + ch] = 0.0f;
    }
}

inline void cSoundMeterRms::Volume::floattodB() {
    v = calcFloat2Decibel(v);
}

inline void cSoundMeterRms::VolumeStereo::floattodB() {
    l = calcFloat2Decibel(l);
    r = calcFloat2Decibel(r);
}

