// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <libsysmodule.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_service.h>
#include <ymath.h>
#include "sSound.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtFile.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPerformance.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtSynchronize.h"
#include "../MT/MtThread.h"
#include "../generated/shared/audioout.h"
#include "cResource.h"
#include "cSoundCompressor.h"
#include "cSoundLimitter.h"
#include "cSoundMultiBandEQ.h"
#include "cSoundPanner.h"
#include "cSoundPicolaPitchShift.h"
#include "cSoundSilentDetectFilter.h"
#include "cSystem.h"
#include "../generated/shared/nSound.h"
#include "../generated/shared/nSound.constants.h"
#include "../generated/shared/ngs2_sce_mastering.h"
#include "../generated/shared/ngs2_sce_reverb.h"
#include "../generated/shared/ngs2_sce_sampler.h"
#include "../generated/shared/ngs2_sce_submixer.h"
#include "../generated/shared/ngs2_system.h"
#include "rSoundBank.h"
#include "rSoundCurveSet.h"
#include "rSoundDirectionalSet.h"
#include "rSoundEQ.h"
#include "rSoundRequest.h"
#include "rSoundReverb.h"
#include "rSoundSource.h"
#include "rSoundSourcePS4_h.h"
#include "rSoundSpeakerSet.h"
#include "rSoundStreamRequest.h"
#include "rSoundStreamSourcePackage.h"
#include "sMain.h"
#include "sResource.h"
#include "uCoord.h"
#include "../generated/shared/user_service_api.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAudioOutClose(int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAudioOutInit();
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceAudioOutOutput(int32_t, const void*);
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uintptr_t = __uintptr_t;
using SceNgs2Handle = uintptr_t;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNgs2RackDestroy(SceNgs2Handle, SceNgs2ContextBufferInfo*);
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uintptr_t = __uintptr_t;
using SceNgs2Handle = uintptr_t;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNgs2SystemDestroy(SceNgs2Handle, SceNgs2ContextBufferInfo*);
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uintptr_t = __uintptr_t;
using SceNgs2Handle = uintptr_t;
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNgs2VoiceControl(SceNgs2Handle, const SceNgs2VoiceParamHeader*);
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using uintptr_t = __uintptr_t;
using SceNgs2Handle = uintptr_t;
using __int32_t = int;
using __uint32_t = unsigned int;
using int32_t = __int32_t;
using uint32_t = __uint32_t;
extern "C" int32_t sceNgs2VoiceGetStateFlags(SceNgs2Handle, uint32_t*);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceUserServiceGetLoginUserIdList(SceUserServiceLoginUserIdList*);

namespace nSound {
static const f32 AmplitudeInteriorPanning71ch[8] = {
    0x1.c71c72p-4f,
    0x1.c71c72p-4f,
    0x1.c71c72p-4f,
    0x0p+0f,
    0x1.555556p-3f,
    0x1.555556p-3f,
    0x1.555556p-3f,
    0x1.555556p-3f,
};
}

namespace nSound {
static const f32 AmplitudeInteriorPanning51ch[6] = {
    0x1.555556p-3f,
    0x1.555556p-3f,
    0x1.555556p-3f,
    0x0p+0f,
    0x1p-2f,
    0x1p-2f,
};
}

namespace nSound {
static const f32 AmplitudeInteriorPanning2ch[2] = {
    0x1p-1f,
    0x1p-1f,
};
}

inline sSound::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSound::MyDTI sSound::DTI("sSound", &::cSystem::DTI, 0x48010ul, 0u, 0u);

sSound* sSound::mpInstance;

const f32 sSound::I3DL2_REVERB_MIN_OUTPUT_LEVEL = 0.0f;
const f32 sSound::I3DL2_REVERB_MAX_OUTPUT_LEVEL = 1.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_OUTPUT_LEVEL = 1.0f;
const s32 sSound::I3DL2_REVERB_DEFAULT_ROOM = -10000;
const s32 sSound::I3DL2_REVERB_DEFAULT_ROOM_HF = 0;
const f32 sSound::I3DL2_REVERB_DEFAULT_DECAY_TIME = 1.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_DECAY_HF_RATIO = 0.5f;
const s32 sSound::I3DL2_REVERB_DEFAULT_REFLECTIONS = -10000;
const f32 sSound::I3DL2_REVERB_DEFAULT_REFLECTIONS_DELAY = 0.02f;
const s32 sSound::I3DL2_REVERB_DEFAULT_REVERB = -10000;
const f32 sSound::I3DL2_REVERB_DEFAULT_REVERB_DELAY = 0.04f;
const f32 sSound::I3DL2_REVERB_DEFAULT_DIFFUSION = 100.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_DENSITY = 100.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_HF_REFERENCE = 5000.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_EARLYREFLECTIONSCALER = 100.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_LF_REFERENCE = 20000.0f;
const f32 sSound::I3DL2_REVERB_DEFAULT_ROOM_LF = -400.0f;

const f32 sSound::EQ_DEFAULT_LOW_FREQ = 100.0f;
const f32 sSound::EQ_DEFAULT_MID_LOW_FREQ = 400.0f;
const f32 sSound::EQ_DEFAULT_MID_HIGH_FREQ = 1000.0f;
const f32 sSound::EQ_DEFAULT_HIGH_FREQ = 4000.0f;
const f32 sSound::EQ_DEFAULT_GAIN = 0.0f;
const f32 sSound::EQ_DEFAULT_Q = 0.707107f;

inline sSound::NativeSystemPS4::PS4Property::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSound::NativeSystemPS4::PS4Property::MyDTI sSound::NativeSystemPS4::PS4Property::DTI("sSound::NativeSystemPS4::PS4Property", &::MtObject::DTI, 8ul, 0u, 0u);

u32 sSound::AudioOut::REQUEST_RESTRICTED = 16;

sSound::Voice::~Voice() {
    if (mpSource == nullptr) {
        return;
    }
    mpSource->release();
    mpSource = nullptr;
}

void sSound::Voice::init() {
    mStatus = VOICE_STATUS_STOP;
    mReqNo = 0xffffffff;
    mThisId = 0xffffffffffffffff;
    mPosition = MtVector3::Zero;
    mPositionOffset = MtVector3::Zero;
    mQuaternion = MtQuaternion::Identity;
    mpCoord = nullptr;
    mJointNo = -1;
    mVolume = 1.0f;
    mPan = -1;
    mPitch = 0;
    mPriority = 0;
    mPrioMode = 0;
    mExtraVolume = 1.0f;
    mExtraPitch = 0.0f;
    mExtraPan = 0;
    mReverbSendLevel = 0.0f;
    mRatioVolume = 1.0f;
    mRatioEffectVolume = 1.0f;
    mChannelNum = 0;
    mVolumeCurveId = -1;
    mEffectCurveId = -1;
    mDirectionalCurveId = -1;
    mBookingTimer = 0;
    mGlobal = 0;
    mID_1 = 0;
    mID_2 = 0;
    mID_3 = 0;
    mLimit = 0;
    mLink = -1;
    mRequestId = 0;
    mPauseStatus = 0;
    mVoiceCommand = VOICE_COMMAND_INIT;
    mRequestType = REQUEST_TYPE_NO_POSITION;
    mFinalPitch = 1.0f;
    mWorkArea[0] = 0;
    mWorkArea[1] = 0;
    mExternalVolume = 1.0f;
    mExternalEffectVolume = 1.0f;
    mpCallbackFunc = nullptr;
    mpCallbackArg = nullptr;
    mRequestCount = 0xffffffff;
    mStartTime = 0;
    mDelayTime = 0;
    mPlay = 0;
    mForceUpdate = 1;
    mDynamicVolume = 0;
    mDynamicPitch = 0;
    mFilterEnable = 0;
    mFilterType = 0;
    mFilterFreq = 0.0f;
    mFilterGain = 0.0f;
    mFilterQ = 0.0f;
    mExtraFilterFreq = 1.0f;
    mFinalFilterFreq = 0.0f;
    mEffectNo = 0;
    mpNativeVoice = nullptr;
    mMidi = 0;
    mVSurroundBypass = 0;
    mEqNo = -1;
    mIsUpdateVolume = true;
    mUpdateVolumeTrigger = true;
    mLFEVolume = 0.0f;
    mRatioLFEVolume = 1.0f;
    mCenterVolume = 100;
    mLFECurveId = -1;
    mEqEffectNo = -1;
    mListeningIndexBit = 0;
    mExternalLFEVolume = 1.0f;
    mDopplerScaler = 0.0f;
    mDopplerEffect = 0;
    mInteriorDistance = 0.0f;
    for (size_t ch_outer = 0; ch_outer < 8; ++ch_outer) {
        for (size_t listener = 0; listener < 4; ++listener) {
            for (size_t ch_inner = 0; ch_inner < 8; ++ch_inner) {
                mPannerGains[ch_outer][listener][ch_inner] = 0.0f;
                mSurroundVolume[ch_outer][ch_inner] = 0.0f;
            }
            mDistance[listener][ch_outer] = 0.0f;
            mIntersectVolume[listener][ch_outer] = 0.0f;
            mSpeakerPosition[listener][ch_outer] = MtVector3::Zero;
            mSpeakerDirectionalIntensity[listener][ch_outer] = 0.0f;
        }
        mEffectSendLevel[ch_outer] = 0.0f;
        mInterleavedDataVolume[ch_outer] = nSound::ZeroDecibelInAmplitude;
    }
    mpSpeakerSet = nullptr;
    mpNativeParam = nullptr;
}

void sSound::Voice::play() {
    if (mStatus == VOICE_STATUS_STOP) {
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyVolume();
        }
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyPitch();
        }
        mStatus = VOICE_STATUS_PLAY;
        if (mPauseStatus != 0) {
            mStatus = VOICE_STATUS_PAUSE;
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->pause();
            }
            MtPerformanceTimer pfTimer;
            pfTimer.start();
            mPauseStartTime = pfTimer.getAppTime();
        }
        mStartTime = sSound::mpInstance->mUpdateTime;
    }
}

void sSound::Voice::pause() {
    if (mStatus == VOICE_STATUS_PLAY) {
        mStatus = VOICE_STATUS_PAUSE;
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->pause();
        }
        MtPerformanceTimer pfTimer;
        pfTimer.start();
        mPauseStartTime = pfTimer.getAppTime();
    }
}

void sSound::Voice::stop() {
    if (static_cast<unsigned int>(mStatus - 1) <= 2) {
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->stop();
        }
        mStatus = sSound::VOICE_STATUS_STOPPING;
    }
}

void sSound::Voice::resume() {
    if (mStatus == sSound::VOICE_STATUS_PAUSE) {
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyVolume();
        }
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyPitch();
        }
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyFilter();
        }
        mStatus = sSound::VOICE_STATUS_PLAY;
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->resume();
        }
        // workaround
        MtPerformanceTimer pfTimer(pfTimer);
        pfTimer.start();
        // workaround
        mStartTime += reinterpret_cast<const MtPerformanceTimer::PerfTime*>(
            reinterpret_cast<const unsigned char*>(&pfTimer) + sizeof(MtObject))->app_ticks - mPauseStartTime;
    }
}

void sSound::Voice::update() {
    switch (mStatus) {
    case VOICE_STATUS_PLAY:
    case VOICE_STATUS_PAUSE:
        if (mForceUpdate || sSound::getInstance()->mFrameCount != sSound::getInstance()->mUpdateFrame) {
            updateVolume();
            updatePitch();
            updateFilter();
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->updateVoiceParams(this);
            }
            applyVolume();
            applyPitch();
            applyFilter();
            mForceUpdate = 0;
        } else {
            if (mDynamicVolume) {
                applyVolume();
            }
            if (mDynamicPitch) {
                updatePitch();
                applyPitch();
            }
        }
        break;
    case VOICE_STATUS_STOP:
        if (mpSource != nullptr) {
            mpSource->release();
            mpSource = nullptr;
        }
        break;
    default:
        break;
    }
}

void sSound::Voice::updateVolume() {
    if (!mUpdateVolumeTrigger) {
        return;
    }
    f32 com_vol = getCategoryMasterVolume() * mExtraVolume;
    f32 dry_vol = mVolume * mRatioVolume * com_vol;
    f32 efc_vol = mReverbSendLevel * mRatioEffectVolume * com_vol;
    f32 lfe_vol = mLFEVolume * mRatioLFEVolume * com_vol * sSound::getInstance()->mLFEMasterVolume;
    for (size_t i = 0; i < 8; i++) {
        for (size_t j = 0; j < 8; j++) {
            mSurroundVolume[i][j] = 0.0f;
        }
        mEffectSendLevel[i] = 0.0f;
    }
    if (mpSpeakerSet != nullptr) {
        updateVolumeSpeakerSet(dry_vol, efc_vol, lfe_vol);
    } else {
        switch (mChannelNum) {
        case CHANNEL_NUM_MONAURAL:
            updateVolume1ch(dry_vol, efc_vol, lfe_vol);
            break;
        case CHANNEL_NUM_STEREO:
            updateVolume2ch(dry_vol, efc_vol, lfe_vol);
            break;
        case CHANNEL_NUM_SURROUND_51:
            updateVolume6ch(dry_vol, efc_vol, lfe_vol);
            break;
        }
    }
    if (!mIsUpdateVolume) {
        mUpdateVolumeTrigger = false;
    }
}

void sSound::Voice::freeVoice() {
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->stop();
        mpNativeVoice->freeVoice();
        mpNativeVoice->init();
    }
    if (mpSource != nullptr) {
        Voice* t1 = this;
        mpSource->releaseSource(static_cast<void*>(&t1));
    }
    mPlay = 0;
    mpNativeVoice = nullptr;
    init();
}

__attribute__((weak)) void sSound::Voice::updatePosition() {
    DDON_STUB("sSound::Voice::updatePosition")
    /* stub */
}

static auto ddon_emit_0x01ba7840 __attribute__((used)) = &sSound::getDopplerMasterScaler;

__attribute__((weak)) void sSound::Voice::updateVolumeSpeakerSet(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolumeSpeakerSet")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::updateVolume1ch(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolume1ch")
    /* stub */
}

void sSound::Voice::updateVolume2ch(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    if (mRequestType == sSound::REQUEST_TYPE_NO_POSITION) {
        const f32 attenuation_dry = dry_vol * mExternalVolume;
        mEffectSendLevel[0] = efc_vol * mExternalEffectVolume;
        const f32 attenuation_lfe = lfe_vol * mExternalVolume;
        for (size_t i = 0; i < 2; i++) {
            mSurroundVolume[0][i] = attenuation_dry * mInterleavedDataVolume[i];
        }
        if (sSound::getInstance()->mIsStereoLFE) {
            mSurroundVolume[0][3] = attenuation_lfe * mInterleavedDataVolume[3];
        }
    } else {
        size_t listener_index_bit = mListeningIndexBit != 0 ? mListeningIndexBit : sSound::getInstance()->mActiveListeningIndexBit;
        size_t active_listener_number = 0;
        mEffectSendLevel[0] = 0.0f;
        for (size_t i = 0; i < 4; ++i) {
            if ((listener_index_bit >> i) & 1) {
                mDistance[i][0] = (mPosition - MtVector3(sSound::getInstance()->mListening[i].ListeningMatrix.m[3])).length();
                const f32 attenuation_distance = (sSound::getInstance()->mpCurveSet != nullptr) & (mVolumeCurveId != -1) ? sSound::getInstance()->mpCurveSet->getVolume(mVolumeCurveId, mDistance[i][0]) : 1.0f;
                const f32 attenuation_effect_distance = (sSound::getInstance()->mpCurveSet != nullptr) & (mEffectCurveId != -1) ? sSound::getInstance()->mpCurveSet->getEffectSend(mEffectCurveId, mDistance[i][0]) : 1.0f;
                const f32 attenuation_lfe_distance = (sSound::getInstance()->mpCurveSet != nullptr) & (mLFECurveId != -1) ? sSound::getInstance()->mpCurveSet->getLFE(mLFECurveId, mDistance[i][0]) : 1.0f;
                const f32 attenuation_dry = attenuation_distance * dry_vol * mExternalVolume;
                const f32 attenuation_wet = attenuation_effect_distance * efc_vol * mExternalEffectVolume;
                const f32 attenuation_lfe = attenuation_lfe_distance * lfe_vol * mExternalVolume;
                f32 gain[8] = {};
                for (size_t j = 0; j < 4; j++) {
                    switch (j) {
                    case 0:
                    case 1:
                        gain[j] = attenuation_dry * mInterleavedDataVolume[j];
                        break;
                    case 3:
                        if (sSound::getInstance()->mIsStereoLFE) {
                            gain[j] = attenuation_lfe * mInterleavedDataVolume[j];
                        }
                        break;
                    default:
                        break;
                    }
                    mSurroundVolume[0][j] += gain[j];
                }
                if (attenuation_wet > mEffectSendLevel[0]) {
                    mEffectSendLevel[0] = attenuation_wet;
                }
                active_listener_number++;
            }
        }
        if (active_listener_number >= 2) {
            const f32 attenuation = sqrtf(1.0f / active_listener_number);
            for (size_t i = 0; i < 8; i++) {
                mSurroundVolume[0][i] *= attenuation;
            }
        }
    }
    checkSurroundVolume(mSurroundVolume[0], mEffectSendLevel);
}

__attribute__((weak)) void sSound::Voice::updateVolume6ch(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolume6ch")
    /* stub */
}

static auto ddon_emit_0x01ba7850 __attribute__((used)) = &sSound::getIsStereoLFE;

static auto ddon_emit_0x01ba7860 __attribute__((used)) = &sSound::getIs51SourceDiffuse;

sSound::SeVoice::~SeVoice() {
    if (mpRequest != nullptr) {
        mpRequest->release();
        mpRequest = nullptr;
    }
    if (mpBank != nullptr) {
        mpBank->release();
        mpBank = nullptr;
    }
    if (mpSource != nullptr) {
        mpSource->release();
        mpSource = nullptr;
    }
}

void sSound::SeVoice::prepare(u32 prog_no, u32 elem_index, u32 vel, u32 key) {
    if (mpBank == nullptr) {
        return;
    }
    const rSoundBank::Element* pelem = mpBank->getElement(elem_index);
    mOscillator = pelem->mOscillator;
    if (mOscillator != 0) {
        if (pelem->mAttribute & (1 << 0)) {
            key = pelem->mOriginalKey;
            mKey = key;
        } else {
            mKey = key;
        }
        if (mOscillator == 7) {
            mElementPitch = (mKey - 33) * 100 + sSound::getInstance()->mSampleHoldFrequencyRatio;
        } else if (mKey < 48) {
            mElementPitch = (mKey - 57) * 100 + sSound::getInstance()->mPresetFrequencyRatio;
        } else if (mKey >= 96) {
            mElementPitch = (mKey - 93) * 100 + sSound::getInstance()->mPresetFrequencyRatio;
        } else {
            mElementPitch = (mKey % 12 - 9) * 100 + sSound::getInstance()->mPresetFrequencyRatio;
        }
    } else {
        if (mpSource == nullptr || mpSource->getBuffer() == nullptr) {
            return;
        }
        if (!(pelem->mAttribute & (1 << 0))) {
            s32 key_sub = key - pelem->mOriginalKey;
            mElementPitch = key_sub * 100.0f;
        }
        mKey = key;
    }
    setupWithBank(prog_no, elem_index, vel, key);
}

__attribute__((weak)) void sSound::SeVoice::setupWithBank(u32 prog_no, u32 elem_index, u32 vel, u32 key) {
    DDON_STUB("sSound::SeVoice::setupWithBank")
    /* stub */
}

bool sSound::SeVoice::setup() {
    mpNativeVoice = sSound::getInstance()->mpNativeVoicePool->getNativeVoice(VOICE_TYPE_SE, mVoiceIndex);
    if (mpNativeVoice == nullptr) {
        return false;
    }
    if (mOscillator != 0) {
        mpNativeVoice->setupVoice(this);
        mpNativeVoice->setupForPresetOscillator();
    } else if (mpSource != nullptr && mpSource->getBuffer() != nullptr) {
        if (mpNativeVoice == nullptr) {
            return false;
        }
        mpNativeVoice->setupVoice(this);
        mpNativeVoice->setupForWaveOscillator();
    }
    if (mpNativeVoice == nullptr) {
        return false;
    }
    mpNativeVoice->updateVoiceParams(this);
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->applyPitch();
    }
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->applyVolume();
    }
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->applyFilter();
    }
    return true;
}

void sSound::SeVoice::play() {
    Voice::play();
}

void sSound::SeVoice::stop() {
    if (static_cast<unsigned int>(mStatus - 1) <= 2) {
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->stop();
        }
        mStatus = sSound::VOICE_STATUS_STOPPING;
    }
    mStatus = sSound::VOICE_STATUS_STOP;
    freeVoice();
    if (mpRequest != nullptr) {
        mpRequest->release();
        mpRequest = nullptr;
    }
    if (mpBank != nullptr) {
        mpBank->release();
        mpBank = nullptr;
    }
    if (mpSource == nullptr) {
        return;
    }
    mpSource->release();
    mpSource = nullptr;
}

void sSound::SeVoice::update() {
    if (mStatus == sSound::VOICE_STATUS_PLAY) {
        if (!(((mDynamicVolume & 1u) == 0) && ((mDynamicPitch & 1u) == 0))) {
            applyEnvelope();
            mExtraVolume = mElementVolume * mAmpEnvelope;
            mExtraPitch = mElementPitch + mPitchEnvelope;
        }
        mExtraFilterFreq = mExternalFilterFreq;
    }
    this->sSound::Voice::update();
    if (mStatus == sSound::VOICE_STATUS_PLAY) {
        if ((mPlay & 1u) != 0) {
            if (mpSource != nullptr) {
                if (mpNativeVoice != nullptr) {
                    mpNativeVoice->updatePCMStream();
                    if (mpSource == nullptr) {
                        return;
                    }
                }
                rSoundSource* v2_0 = mpSource;
                if (v2_0->mDescriptor.mLoopStart == v2_0->mDescriptor.mLoopEnd) {
                    if (mpNativeVoice != nullptr) {
                        if (!mpNativeVoice->isEnd()) {
                            return;
                        }
                    }
                    if ((mDelayTime + mBookingTimer) >= ((sSound::mpInstance)->mUpdateTime - mStartTime)) {
                        return;
                    } else {
                        mStatus = sSound::VOICE_STATUS_STOP;
                        freeVoice();
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            if (((sSound::mpInstance)->mUpdateTime - mStartTime) < mDelayTime) {
                return;
            } else {
                (sSound::mpInstance)->sSound::stopExclusiveSeVoice(mpBank, mProgramNumber, (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 2640)) >> 16);
                if (setup()) {
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->play();
                    }
                    mPlay = 1;
                    return;
                } else {
                    mStatus = sSound::VOICE_STATUS_STOP;
                }
            }
        }
    } else {
        return;
    }
    if (mpRequest != nullptr) {
        mpRequest->release();
        mpRequest = nullptr;
    }
    if (mpBank != nullptr) {
        mpBank->release();
        mpBank = nullptr;
    }
    if (mpSource != nullptr) {
        mpSource->release();
        mpSource = nullptr;
    }
}

void sSound::SeVoice::applyEnvelope() {
    if (mpBank == nullptr) {
        return;
    }
    const rSoundBank::Element* pe = mpBank->getElement(mElementIndex);
    if (mPlay) {
        u32 absolute_time = sSound::getInstance()->mUpdateTime;
        u32 time = absolute_time - mStartTime - mDelayTime;
        if (pe->mAttribute & (1 << 4)) {
            if (!applyAmpEnvelope(pe, absolute_time, time)) {
                return;
            }
        }
        if (pe->mAttribute & (1 << 5)) {
            applyPitchEnvelope(pe, absolute_time, time);
        }
        if (mKeyOff && !mRelease) {
            mNoteOffAmpLevel = mAmpEnvelope;
            mNoteOffPitchLevel = mPitchEnvelope;
            mNoteOffStartTime = absolute_time;
            mRelease = 1;
        }
    }
}

void sSound::stopExclusiveSeVoice(const rSoundBank* pBank, u32 prog_no, u32 elem_index) {
    const rSoundBank::Program* pprog = pBank->findProgram(prog_no);
    const rSoundBank::Element* pelem = pBank->getElement(elem_index);
    bool mono = pprog->mMonophonic;
    u32 alt_grp = pelem->mAlternateGroup;
    if (mono || alt_grp != 0) {
        for (u32 i = 0; i < mSeVoiceNum; i++) {
            if (mSeVoice[i].mPlay && mSeVoice[i].getStatus() != VOICE_STATUS_STOP) {
                if (mSeVoice[i].getBank() == pBank && mSeVoice[i].mProgramNumber == prog_no) {
                    if (mono || pBank->getElement(mSeVoice[i].mElementIndex)->mAlternateGroup == alt_grp) {
                        mSeVoice[i].keyOff();
                    }
                }
            }
        }
    }
}

rSoundRequest* sSound::SeVoice::getRequest() const {
    return mpRequest;
}

void sSound::SeVoice::freeVoice() {
    Voice::freeVoice();
}

bool sSound::SeVoice::applyAmpEnvelope(const rSoundBank::Element* pe, u32 absolute_time, u32 time) {
    f32 v0_3;
    f32 v1_3;
    if ((mRelease & 1u) == 0) {
        if (time < mAmpAttackTime) {
            mAmpEnvelope = mInvAmpAttackTime * static_cast<float>(time);
            if (mAmpEnvelope == 0.0f) {
                mAmpEnvelope = 0.001f;
                return true;
            } else {
                v1_3 = mInvAmpAttackTime * static_cast<float>(time);
                goto region_128dd05;
            }
        } else {
            if ((time - mAmpAttackTime) < mAmpDecayTime) {
                v0_3 = 1.0f + ((mAmpSustainLevel + -1.0f) * (mInvAmpDecayTime * static_cast<float>(time - mAmpAttackTime)));
            } else {
                v0_3 = mAmpSustainLevel - (mAmpSustainRate * static_cast<float>((time - mAmpAttackTime) - mAmpDecayTime));
            }
        }
    } else {
        v0_3 = mNoteOffAmpLevel * (1.0f - (mInvAmpReleaseTime * static_cast<float>(absolute_time - mNoteOffStartTime)));
    }
    mAmpEnvelope = v0_3;
    v1_3 = v0_3;
    region_128dd05:;
    if (0.0f >= v1_3) {
        mAmpEnvelope = 0.0f;
        mStatus = sSound::VOICE_STATUS_STOP;
        freeVoice();
        if (mpRequest != nullptr) {
            mpRequest->release();
            mpRequest = nullptr;
        }
        if (mpBank != nullptr) {
            mpBank->release();
            mpBank = nullptr;
        }
        if (mpSource != nullptr) {
            mpSource->release();
            mpSource = nullptr;
        }
        return false;
    } else {
        return true;
    }
}

sSound::StreamVoice::~StreamVoice() {
    if (mpStreamRequest != nullptr) {
        mpStreamRequest->release();
        mpStreamRequest = nullptr;
    }
    if (mpSource != nullptr) {
        mpSource->release();
        mpSource = nullptr;
    }
    if (mpSource != nullptr) {
        mpSource->release();
        mpSource = nullptr;
    }
}

void sSound::StreamVoice::setup() {
    if (mMarkerValue != 0xFFFFFFFFu) {
        switch (mMarkerType) {
        case MARKER_PLAY_TYPE_ID:
            mMarkerIndex = mpSource->getMarkerIndexFromID(mMarkerValue);
            break;
        case MARKER_PLAY_TYPE_SAMPLE:
            mMarkerIndex = mpSource->getMarkerIndexFromSamplePos(mMarkerValue);
            break;
        case MARKER_PLAY_TYPE_INDEX:
            mMarkerIndex = mMarkerValue;
            break;
        }
        mStartPosition = mpSource->getSamplePosFromMarkerIndex(mMarkerIndex);
    }
    mCurrentPlayPosition = mStartPosition;
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->setupVoice(this);
        mpNativeVoice->updateVoiceParams(this);
        applyVolume();
        applyPitch();
        applyFilter();
    }
    mIsStopped = false;
}

void sSound::StreamVoice::play() {
    if (mStatus == VOICE_STATUS_STOP) {
        if (mpStreamSource != nullptr) {
            if (getNativeVoice()) {
                applyVolume();
                applyPitch();
            }
        }
        Voice::play();
    }
    if (mStatus == VOICE_STATUS_PLAY) {
        mIsPreparePause = false;
    }
}

void sSound::StreamVoice::stop() {
    if (mStatus == VOICE_STATUS_PLAY || mStatus == VOICE_STATUS_PAUSE || mStatus == VOICE_STATUS_PREPARE) {
        for (size_t i = 0; i < 8; i++) {
            for (size_t j = 0; j < 8; j++) {
                mSurroundVolume[i][j] = 0.0f;
            }
            mEffectSendLevel[i] = 0.0f;
        }
        applyVolume();
        mStatus = VOICE_STATUS_STOPPING;
    }
}

void sSound::StreamVoice::resume() {
    Voice::resume();
    if (mStatus == VOICE_STATUS_PLAY) {
        mIsPreparePause = false;
    }
}

__attribute__((weak)) void sSound::StreamVoice::update() {
    DDON_STUB("sSound::StreamVoice::update")
    /* stub */
}

void sSound::StreamVoice::fadeControl() {
    switch (mFadeStatus) {
    case FADE_STATUS_FADEIN:
    case FADE_STATUS_VOLUME_MOVE:
        mFadeVolume += mFadeVolumeRatio * mFrameTime;
        mFadeEffectVolume += mFadeEffectVolumeRatio * mFrameTime;
        mFadeLFEVolume += mFadeLFEVolumeRatio * mFrameTime;
        if ((mFadeVolumeRatio > 0.0f && mFadeVolume >= mFadeTargetVolume) ||
            (mFadeEffectVolumeRatio > 0.0f && mFadeEffectVolume >= mFadeTargetEffectVolume) ||
            (mFadeLFEVolumeRatio > 0.0f && mFadeLFEVolume >= mFadeTargetLFEVolume) ||
            (mFadeVolumeRatio < 0.0f && mFadeVolume <= mFadeTargetVolume) ||
            (mFadeEffectVolumeRatio < 0.0f && mFadeEffectVolume <= mFadeTargetEffectVolume) ||
            (mFadeLFEVolumeRatio < 0.0f && mFadeLFEVolume <= mFadeTargetLFEVolume)) {
            mFadeVolume = mFadeTargetVolume;
            mFadeEffectVolume = mFadeTargetEffectVolume;
            mFadeLFEVolume = mFadeTargetLFEVolume;
            mFadeStatus = FADE_STATUS_IDLE;
        }
        if (mFadeVolume > 1.99530005f) {
            mFadeVolume = 1.99530005f;
        } else if (mFadeVolume < 0.0f) {
            mFadeVolume = 0.0f;
        }
        if (mFadeEffectVolume > 1.99530005f) {
            mFadeEffectVolume = 1.99530005f;
        } else if (mFadeEffectVolume < 0.0f) {
            mFadeEffectVolume = 0.0f;
        }
        if (mFadeLFEVolume > 1.99530005f) {
            mFadeLFEVolume = 1.99530005f;
        } else if (mFadeLFEVolume < 0.0f) {
            mFadeLFEVolume = 0.0f;
        }
        break;
    case FADE_STATUS_FADEOUT:
        mFadeVolume += mFadeVolumeRatio * mFrameTime;
        mFadeEffectVolume += mFadeEffectVolumeRatio * mFrameTime;
        mFadeLFEVolume += mFadeLFEVolumeRatio * mFrameTime;
        if ((mFadeVolumeRatio < 0.0f && mFadeVolume <= 0.0f) ||
            (mFadeEffectVolumeRatio < 0.0f && mFadeEffectVolume <= 0.0f) ||
            (mFadeLFEVolumeRatio < 0.0f && mFadeLFEVolume <= 0.0f)) {
            mFadeVolume = 0.0f;
            mFadeEffectVolume = 0.0f;
            mFadeLFEVolume = 0.0f;
            mFadeStatus = FADE_STATUS_IDLE;
            mVoiceCommand = VOICE_COMMAND_STOP;
        }
        break;
    default:
        return;
    }
    mVolume = mFadeVolume;
    mReverbSendLevel = mFadeEffectVolume;
    mLFEVolume = mFadeLFEVolume;
}

__attribute__((weak)) void sSound::StreamVoice::setFadeParam(u32 fadeType, u32 fadeTime, f32 volume, f32 effectSend, f32 lfeSend) {
    DDON_STUB("sSound::StreamVoice::setFadeParam")
    /* stub */
}

rSoundStreamRequest* sSound::StreamVoice::getRequest() const {
    return mpStreamRequest;
}

void sSound::StreamVoice::freeVoice() {
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->stop();
        mpNativeVoice->freeVoice();
        mpNativeVoice->init();
    }
    if (mpSource != nullptr) {
        Voice* t1 = this;
        mpSource->releaseSource(static_cast<void*>(&t1));
    }
    mPlay = 0;
    mpNativeVoice = nullptr;
    this->sSound::Voice::init();
}

void sSound::StreamVoice::loadBuffer() {
    mStreamLoadSection.lock();
    if (mAbort == 0 && mpNativeVoice != nullptr) {
        u32 status = mStatus;
        if (status == VOICE_STATUS_PLAY || status == VOICE_STATUS_PAUSE || status == VOICE_STATUS_PREPARE) {
            if (mpSource == nullptr) {
                if (mpStreamSource == nullptr) {
                    mAbort = 1;
                    mStreamLoadSection.unlock();
                    return;
                }
                mpSource = mpStreamSource->createResource();
                if (mpSource == nullptr) {
                    mAbort = 1;
                    mStreamLoadSection.unlock();
                    return;
                }
                mpSource->addRef();
                setup();
                if (mAbort != 0) {
                    mStreamLoadSection.unlock();
                    return;
                }
            }
            if (!mpNativeVoice->isPrepared()) {
                if (!mpNativeVoice->openSource()) {
                    mAbort = 1;
                    mStreamLoadSection.unlock();
                    return;
                }
                mpNativeVoice->prepare();
            }
            mpNativeVoice->loadBuffer();
        }
        if (status == VOICE_STATUS_STOPPING && !mIsStopped) {
            mpNativeVoice->stop();
            mIsStopped = true;
        }
    }
    if (mShutdownStatus == SHUTDOWN_STATUS_CLOSE) {
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->closeSource();
        }
        mIsSourceOpen = false;
        mShutdownStatus = SHUTDOWN_STATUS_FREE;
    }
    mStreamLoadSection.unlock();
}

sSound::UpdateThread::~UpdateThread() {
}

void sSound::UpdateThread::execute(void*) {
    if (!isRequestedTermination()) {
        for (;;) {
            (sSound::mpInstance)->mpNativeSystem->updateExecute();
            if (isRequestedTermination()) {
                break;
            }
        }
    }
}

sSound::LoadThread::~LoadThread() {
}

void sSound::LoadThread::execute(void*) {
    if (!isRequestedTermination()) {
        for (;;) {
            (sSound::mpInstance)->mpNativeSystem->loadExecute();
            if (isRequestedTermination()) {
                break;
            }
        }
    }
}

sSound::ReverbResource::ReverbResource() {
    mpReverb = nullptr;
    for (u32 i = 0; i < 4; i++) {
        mpReverbResourceWork[i] = new sSound::NativeSystemPS4::ReverbResourceWorkPS4();
        mpReverbResourceWork[i]->mEffectIndex = i;
    }
}

sSound::EQResource::EQResource() {
    mpEQ = nullptr;
    for (u32 i = 0; i < 9; i++) {
        mpEQResourceWork[i] = new sSound::NativeSystemPS4::EQResourceWorkPS4();
    }
}

sSound::EQResource::~EQResource() {
    if (mpEQ != nullptr) {
        mpEQ->release();
        mpEQ = nullptr;
    }
    for (u32 i = 0; i < 9; i++) {
        if (mpEQResourceWork[i] != nullptr) {
            delete mpEQResourceWork[i];
        }
    }
}

sSound::NativeSystemPS4::~NativeSystemPS4() {
    DDON_STUB("sSound::NativeSystemPS4::~NativeSystemPS4")
    /* stub */
}

sSound::NativeSystem::~NativeSystem() {
    for (u32 i = 0; i < 4; i++) {
        delete mpPICOLAPitchShift[i];
    }
}

void sSound::NativeSystem::updateVoice() {
    (sSound::mpInstance)->sSound::resolveEntry();
    sSound* v0_12 = sSound::mpInstance;
    sSound* v2_12;
    if (v0_12->mSeVoiceNum == 0) {
        v2_12 = v0_12;
    } else {
        for (unsigned int i0_3 = 0;;) {
            v0_12->mSeVoice[i0_3].executeCommand();
            v0_12->mSeVoice[i0_3].update();
            if ((i0_3 + 1u) < v0_12->mSeVoiceNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        v2_12 = sSound::mpInstance;
    }
    sSound* v5_12;
    if (v2_12->mStreamVoiceNum == 0) {
        v5_12 = v2_12;
    } else {
        for (unsigned int i3_3 = 0;;) {
            v2_12->mStreamVoice[i3_3].executeCommand();
            v2_12->mStreamVoice[i3_3].update();
            if ((i3_3 + 1u) < v2_12->mStreamVoiceNum) {
                i3_3 += 1u;
            } else {
                break;
            }
        }
        v5_12 = sSound::mpInstance;
    }
    if (scePthreadMutexLock(&v5_12->mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
        return;
    }
    if (v5_12->mExtVoice.mpNativeVoice != nullptr) {
        v5_12->mExtVoice.mpNativeVoice->updateExternal();
    }
    if (scePthreadMutexUnlock(&v5_12->mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
        return;
    }
    (sSound::mpInstance)->sSound::updateStreamBuffer();
}

void sSound::resolveEntry() {
    {
        sSound::SeEntry* pEndMarker = mpSeEntryEndMarker;
        sSound::SeEntry* pEntry = mpSeEntryReadPtr;
        while (pEntry != pEndMarker) {
            switch (pEntry->mEntryCommand) {
            case ENTRY_COMMAND_REQUEST:
                extractRequestSe(pEntry);
                break;
            case ENTRY_COMMAND_PLAY:
                extractPlaySe(pEntry);
                break;
            case ENTRY_COMMAND_STOP:
                extractStopSe(pEntry);
                break;
            case ENTRY_COMMAND_PAUSE:
                extractPauseSe(pEntry);
                break;
            case ENTRY_COMMAND_RESUME:
                extractResumeSe(pEntry);
                break;
            case ENTRY_COMMAND_CONTROL:
                extractControlSe(pEntry);
                break;
            default:
                break;
            }
            pEntry++;
            if (pEntry - mpSeEntry == static_cast<s32>(mSeEntryNum)) {
                pEntry = mpSeEntry;
            }
        }
        pEndMarker = mpSeEntryEndMarker;
        pEntry = mpSeEntryReadPtr;
        while (pEntry != pEndMarker) {
            pEntry->init();
            pEntry++;
            if (pEntry - mpSeEntry == static_cast<s32>(mSeEntryNum)) {
                pEntry = mpSeEntry;
            }
        }
        mpSeEntryReadPtr = pEntry;
    }
    {
        sSound::StreamEntry* pEndMarker = mpStreamEntryEndMarker;
        sSound::StreamEntry* pEntry = mpStreamEntryReadPtr;
        while (pEntry != pEndMarker) {
            switch (pEntry->mEntryCommand) {
            case ENTRY_COMMAND_REQUEST:
                extractRequestStream(pEntry);
                break;
            case ENTRY_COMMAND_STOP:
                extractStopStream(pEntry);
                break;
            case ENTRY_COMMAND_PAUSE:
                extractPauseStream(pEntry);
                break;
            case ENTRY_COMMAND_RESUME:
                extractResumeStream(pEntry);
                break;
            case ENTRY_COMMAND_CONTROL:
                extractControlStream(pEntry);
                break;
            case ENTRY_COMMAND_FADE:
                extractFadeStream(pEntry);
                break;
            default:
                break;
            }
            pEntry++;
            if (pEntry - mpStreamEntry == static_cast<s32>(mStreamEntryNum)) {
                pEntry = mpStreamEntry;
            }
        }
        pEndMarker = mpStreamEntryEndMarker;
        pEntry = mpStreamEntryReadPtr;
        while (pEntry != pEndMarker) {
            pEntry->init();
            pEntry++;
            if (pEntry - mpStreamEntry == static_cast<s32>(mStreamEntryNum)) {
                pEntry = mpStreamEntry;
            }
        }
        mpStreamEntryReadPtr = pEntry;
    }
}

void sSound::updateStreamBuffer() {
    if (mStreamVoice[0].mpNativeVoice != nullptr) {
        mStreamVoice[0].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[1].mpNativeVoice != nullptr) {
        mStreamVoice[1].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[2].mpNativeVoice != nullptr) {
        mStreamVoice[2].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[3].mpNativeVoice != nullptr) {
        mStreamVoice[3].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[4].mpNativeVoice != nullptr) {
        mStreamVoice[4].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[5].mpNativeVoice != nullptr) {
        mStreamVoice[5].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[6].mpNativeVoice != nullptr) {
        mStreamVoice[6].mpNativeVoice->updateBuffer();
    }
    if (mStreamVoice[7].mpNativeVoice == nullptr) {
        return;
    }
    mStreamVoice[7].mpNativeVoice->updateBuffer();
}

f32 sSound::NativeSystem::getCategoryMasterVolume(u32 category, const sSound::Voice* pVoice) {
    switch (category) {
        case 0:
        {
            return (sSound::mpInstance)->mSeMasterVolume * (sSound::mpInstance)->mTotalMasterVolume;
        }
        case 1:
        {
            return (sSound::mpInstance)->mBgmMasterVolume * (sSound::mpInstance)->mTotalMasterVolume;
        }
        case 2:
        {
            return (sSound::mpInstance)->mEnvMasterVolume * (sSound::mpInstance)->mTotalMasterVolume;
        }
        case 3:
        {
            return (sSound::mpInstance)->mVoiceMasterVolume * (sSound::mpInstance)->mTotalMasterVolume;
        }
        case 4:
        {
            return (sSound::mpInstance)->mSystemMasterVolume * (sSound::mpInstance)->mTotalMasterVolume;
        }
        case 5:
        {
            return (sSound::mpInstance)->mEventMasterVolume * (sSound::mpInstance)->mTotalMasterVolume;
        }
        default:
        {
            return 0.0f * (sSound::mpInstance)->mTotalMasterVolume;
        }
    }
}

void sSound::NativeSystem::initPICOLAPitchShift() {
    mPICOLAPitchShiftEnable = false;
    mPICOLAPitchShiftFreeAreaNo = -1;
    mpPICOLAPitchShift[3] = nullptr;
    mpPICOLAPitchShift[2] = nullptr;
    mpPICOLAPitchShift[1] = nullptr;
    mpPICOLAPitchShift[0] = nullptr;
}

void sSound::NativeSystem::releasePICOLAPitchShift() {
    for (u32 i = 0; i < 4; i++) {
        delete mpPICOLAPitchShift[i];
    }
}

bool sSound::NativeSystem::preparePICOLAPitchShift(s32 picolaPitchShiftNo, rSoundSource* pSource, u32 startPosition) {
    if (pSource != nullptr) {
        if (pSource->mDescriptor.mpPeriod != nullptr) {
            if (pSource->mDescriptor.mPeriodNum != 0) {
                if (mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)] != nullptr) {
                    mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->mPeriodNum = pSource->mDescriptor.mPeriodNum;
                    mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->mpPeriod = pSource->mDescriptor.mpPeriod;
                }
                if (pSource->mDescriptor.mLoopStart != 0xFFFFFFFFu) {
                    u32 t0 = pSource->mDescriptor.mLoopEnd;
                    if (t0 != 0xFFFFFFFFu) {
                        if (mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)] != nullptr) {
                            mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->mLoop = true;
                            mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->mLoopStart = pSource->mDescriptor.mLoopStart;
                            mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->mLoopEnd = t0;
                            mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->mSamples = static_cast<s32>(startPosition);
                            mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)]->cSoundPicolaPitchShift::initBuffer();
                        }
                        return true;
                    } else {
                        cSoundPicolaPitchShift* t1 = mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)];
                        if (t1 != nullptr) {
                            t1->mLoop = false;
                            t1->mLoopStart = 0;
                            t1->mLoopEnd = 0;
                            t1->mSamples = static_cast<s32>(startPosition);
                            t1->initBuffer();
                        }
                        return true;
                    }
                } else {
                    cSoundPicolaPitchShift* t1 = mpPICOLAPitchShift[static_cast<unsigned int>(picolaPitchShiftNo)];
                    if (t1 != nullptr) {
                        t1->mLoop = false;
                        t1->mLoopStart = 0;
                        t1->mLoopEnd = 0;
                        t1->mSamples = static_cast<s32>(startPosition);
                        t1->initBuffer();
                    }
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sSound::NativeSystem::checkPICOLAPitchShift(s32 picolaPitchShiftNo, rSoundSource* pSource) {
    if (pSource != nullptr) {
        if (pSource->getChannelNum() == 1) {
            const rSoundSource::Descriptor& t0 = pSource->getDescriptor();
            if (t0.mPeriodNum != 0) {
                if (t0.mpPeriod != nullptr) {
                    return true;
                }
            }
            return false;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

void sSound::NativeSystem::setupPICOLAPitchShift(sSound::StreamVoice* pStreamVoice) {
    if (pStreamVoice->mPicolaPitchShiftCent == 0) {
        if (mPICOLAPitchShiftFreeAreaNo == -1) {
            return;
        }
        pStreamVoice->mPicolaPitchShiftCent = sSound::getInstance()->getStreamFreeArea(pStreamVoice->mpStreamRequest, pStreamVoice->mReqNo, mPICOLAPitchShiftFreeAreaNo);
        if (pStreamVoice->mPicolaPitchShiftCent == 0) {
            return;
        }
    }
    if (!mPICOLAPitchShiftEnable) {
        return;
    }
    u32 i;
    u32 j;
    for (i = 0; i < 4; i++) {
        if (mpPICOLAPitchShift[i] == nullptr) {
            continue;
        }
        for (j = 0; j < sSound::getInstance()->mStreamVoiceNum; j++) {
            if (sSound::getInstance()->mStreamVoice[j].mpNativeVoice != nullptr) {
                if (sSound::getInstance()->mStreamVoice[j].mpNativeVoice->getPicolaPitchShiftNo() == static_cast<s32>(i)) {
                    break;
                }
            }
        }
        if (j == sSound::getInstance()->mStreamVoiceNum && !mpPICOLAPitchShift[i]->getIsProcess()) {
            if (pStreamVoice->mpNativeVoice != nullptr) {
                pStreamVoice->mpNativeVoice->setPicolaPitchShiftNo(i);
            }
            mpPICOLAPitchShift[i]->processLock();
            mpPICOLAPitchShift[i]->setCent(pStreamVoice->mPicolaPitchShiftCent);
            mpPICOLAPitchShift[i]->processUnLock();
            break;
        }
    }
}

s32 sSound::getStreamFreeArea(rSoundStreamRequest* pRequest, const u32 reqNo, const u32 freeAreaNo) {
    s32 retVal = 0;
    if (pRequest != nullptr) {
        rSoundStreamRequest::Element* pElm = pRequest->getElement(reqNo);
        if (pElm != nullptr) {
            if (freeAreaNo < 8) {
                retVal = (pElm->mFreeArea00_07 >> (freeAreaNo * 4)) & 0xF;
            } else if (freeAreaNo < 12) {
                retVal = *(&pElm->mFreeArea08 + freeAreaNo - 8);
            } else if (freeAreaNo < 16) {
                retVal = *(&pElm->mFreeArea12 + freeAreaNo - 12);
            }
        }
    }
    return retVal;
}

void sSound::NativeSystem::setPICOLAPitchShiftEnable(bool b) {
    if (mpPICOLAPitchShift[0] == nullptr) {
        cSoundPicolaPitchShift* t0 = new cSoundPicolaPitchShift;
        mpPICOLAPitchShift[0] = t0;
        t0->mIndex = 0;
        if (mpPICOLAPitchShift[1] == nullptr) {
            cSoundPicolaPitchShift* t1 = new cSoundPicolaPitchShift;
            mpPICOLAPitchShift[1] = t1;
            t1->mIndex = 1;
            if (mpPICOLAPitchShift[2] == nullptr) {
                cSoundPicolaPitchShift* t2 = new cSoundPicolaPitchShift;
                mpPICOLAPitchShift[2] = t2;
                t2->mIndex = 2;
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            } else {
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            }
        } else {
            if (mpPICOLAPitchShift[2] == nullptr) {
                cSoundPicolaPitchShift* t2 = new cSoundPicolaPitchShift;
                mpPICOLAPitchShift[2] = t2;
                t2->mIndex = 2;
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            } else {
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            }
        }
    } else {
        if (mpPICOLAPitchShift[1] == nullptr) {
            cSoundPicolaPitchShift* t1 = new cSoundPicolaPitchShift;
            mpPICOLAPitchShift[1] = t1;
            t1->mIndex = 1;
            if (mpPICOLAPitchShift[2] == nullptr) {
                cSoundPicolaPitchShift* t2 = new cSoundPicolaPitchShift;
                mpPICOLAPitchShift[2] = t2;
                t2->mIndex = 2;
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            } else {
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            }
        } else {
            if (mpPICOLAPitchShift[2] == nullptr) {
                cSoundPicolaPitchShift* t2 = new cSoundPicolaPitchShift;
                mpPICOLAPitchShift[2] = t2;
                t2->mIndex = 2;
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            } else {
                if (mpPICOLAPitchShift[3] == nullptr) {
                    cSoundPicolaPitchShift* t3 = new cSoundPicolaPitchShift;
                    mpPICOLAPitchShift[3] = t3;
                    t3->mIndex = 3;
                    mPICOLAPitchShiftEnable = b;
                } else {
                    mPICOLAPitchShiftEnable = b;
                }
            }
        }
    }
}

sSound::NativeVoice* sSound::NativeVoicePool::getNativeVoice(sSound::Voice::VOICE_TYPE voiceType, u32 index) {
    if (voiceType != sSound::Voice::VOICE_TYPE_EXTERNAL) {
        if (voiceType == sSound::Voice::VOICE_TYPE_STREAM) {
            return mppNativeVoiceStream[index];
        } else {
            if (voiceType == sSound::Voice::VOICE_TYPE_SE) {
                return mppNativeVoiceSe[index];
            } else {
                return nullptr;
            }
        }
    } else {
        return mppNativeVoiceExternal[index];
    }
}

sSound::ExternalVoice::~ExternalVoice() {
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->freeVoice();
    }
}

bool sSound::ExternalVoice::setup() {
    bool t1 = false;
    init();
    if (sSound::getInstance() != nullptr) {
        mpNativeVoice = sSound::getInstance()->mpNativeVoicePool->getNativeVoice(VOICE_TYPE_EXTERNAL, 0);
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->init();
            mpNativeVoice->setupVoice(this);
            t1 = true;
        }
    }
    return t1;
}

void sSound::ExternalVoice::init() {
    this->sSound::Voice::init();
    freeResource();
    mWritePosition = 0;
    mReadPosition = 0;
    mBitsPerSample = 16;
    mSampleRate = 48000;
    mCategory = 1;
    mpNativeVoice = nullptr;
}

void sSound::ExternalVoice::freeResource() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->freeVoice();
}

void sSound::ExternalVoice::play() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->playExternal();
}

void sSound::ExternalVoice::stop() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->stopExternal();
}

void sSound::ExternalVoice::pause() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->pauseExternal();
}

void sSound::ExternalVoice::resume() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->resumeExternal();
}

void sSound::ExternalVoice::update() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->updateExternal();
}

MtObject* sSound::MyDTI::newInstance() const {
    return new (16u) sSound(0u, 0u, static_cast<sSound::SOUNDDRIVER_INIT_PARAM*>(nullptr));
}

void sSound::updateSpeakerAngle() {
    if (mChannelsProcess == 8) {
        mPanner.setSpeakerAngleL(0.017453294f * mSpeakerAngle71.frontAngle);
        mPanner.setSpeakerAngleR(-(0.017453294f * mSpeakerAngle71.frontAngle));
        mPanner.setSpeakerAngleLs(0.017453294f * mSpeakerAngle71.surroundAngle);
        mPanner.setSpeakerAngleRs(-(0.017453294f * mSpeakerAngle71.surroundAngle));
        mPanner.setSpeakerAngleLe(0.017453294f * mSpeakerAngle71.enhanceAngle);
        mPanner.setSpeakerAngleRe(-(0.017453294f * mSpeakerAngle71.enhanceAngle));
    } else {
        if (mChannelsProcess == 6) {
            mPanner.setSpeakerAngleL(0.017453294f * mSpeakerAngle51.frontAngle);
            mPanner.setSpeakerAngleR(-(0.017453294f * mSpeakerAngle51.frontAngle));
            mPanner.setSpeakerAngleLs(0.017453294f * mSpeakerAngle51.surroundAngle);
            mPanner.setSpeakerAngleRs(-(0.017453294f * mSpeakerAngle51.surroundAngle));
        }
    }
}

void sSound::setSeEntryNum(const u32 seEntryNum) {
    if (mSeEntryNum == seEntryNum) {
        return;
    }
    clearSeEntry();
    mSeEntrySection.lock();
    mUpdateSection.lock();
    if (mpSeEntry != nullptr) {
        delete[] mpSeEntry;
    }
    mpSeEntry = new SeEntry[seEntryNum];
    mSeEntryEndMarkerSection.lock();
    mpSeEntryReadPtr = mpSeEntryWritePtr = mpSeEntryEndMarker = mpSeEntry;
    mSeEntryEndMarkerSection.unlock();
    mSeEntryNum = seEntryNum;
    mUpdateSection.unlock();
    mSeEntrySection.unlock();
}

void sSound::setStreamEntryNum(const u32 streamEntryNum) {
    if (mStreamEntryNum == streamEntryNum) {
        return;
    }
    clearStreamEntry();
    mStreamEntrySection.lock();
    mUpdateSection.lock();
    if (mpStreamEntry != nullptr) {
        delete[] mpStreamEntry;
    }
    mpStreamEntry = new StreamEntry[streamEntryNum];
    mStreamEntryEndMarkerSection.lock();
    mpStreamEntryReadPtr = mpStreamEntryWritePtr = mpStreamEntryEndMarker = mpStreamEntry;
    mStreamEntryEndMarkerSection.unlock();
    mStreamEntryNum = streamEntryNum;
    mUpdateSection.unlock();
    mStreamEntrySection.unlock();
}

void sSound::setUpDownMixDefaultGains() {
    mUpDownMixGains[0] = 0.70794576f;
    mUpDownMixGains[1] = 0.70794576f;
    mUpDownMixGains[2] = 0.70794576f;
    mUpDownMixGains[3] = 0.70794576f;
    mUpDownMixGains[4] = 0.70794576f;
    mUpDownMixGains[5] = 0.70794576f;
    mpNativeSystem->updateUpDownMixGains();
}

void sSound::init() {
    mpNativeSystem->init();
    mUpdateSection.lock();
    clearSeEntry();
    clearStreamEntry();
    mTotalMasterVolume = 1.0f;
    mSeMasterVolume = 1.0f;
    mBgmMasterVolume = 1.0f;
    mEnvMasterVolume = 1.0f;
    mVoiceMasterVolume = 1.0f;
    mSystemMasterVolume = 1.0f;
    mEventMasterVolume = 1.0f;
    mLFEMasterVolume = 1.0f;
    for (u32 i = 0; i < 96; i++) {
        mSeVoice[i].init();
        mSeVoice[i].mVoiceIndex = i;
    }
    for (u32 i = 0; i < 8; i++) {
        mStreamVoice[i].init();
        mStreamVoice[i].mVoiceIndex = i;
    }
    for (size_t i = 0; i < 4; i++) {
        mListening[i].OldPosition = MtVector3::Zero;
        mListening[i].ListeningMatrix = MtMatrix::Identity;
        mListening[i].ListeningMatrixInverse = MtMatrix::Identity;
        mPanner.updateListenerMatrix(i, mListening[i].ListeningMatrix);
    }
    mActiveListeningIndexBit = 1;
    mpCurrentRandomHistory = mRandomHistory;
    for (u32 i = 0; i < 16; i++) {
        mRandomHistory[i].mpBank = nullptr;
    }
    mpCurveSet = nullptr;
    mpDirectionalSet = nullptr;
    mUpdateSection.unlock();
    mFrameCallbackSection.lock();
    for (u32 i = 0; i < 8; i++) {
        mpSoundFrameCallback[i].mpObject = nullptr;
        mpSoundFrameCallback[i].mpFunction = nullptr;
    }
    mFrameCallbackSection.unlock();
    memset(&mSeEntryParameter, 0, sizeof(mSeEntryParameter));
    memset(&mStreamEntryParameter, 0, sizeof(mStreamEntryParameter));
    for (size_t i = 0; i < 4; i++) {
        mListening[i].ListeningMatrix = MtMatrix::Identity;
        mListening[i].ListeningMatrixInverse = MtMatrix::Identity;
    }
    mActiveListeningIndexBit = 1;
    mSonicSpeed = 340029.0f;
    mDopplerMasterScaler = 1.0f;
}

sSound::~sSound() {
    finalize();
    if (mpNativeVoicePool != nullptr) {
        delete mpNativeVoicePool;
        mpNativeVoicePool = nullptr;
    }
    if (mpNativeSystem != nullptr) {
        delete mpNativeSystem;
        mpNativeSystem = nullptr;
    }
    mpInstance = nullptr;
}

void sSound::finalize() {
    if (mFinalizeDone) {
        return;
    }
    mUpdateThread.terminate();
    clearSeEntry();
    clearStreamEntry();
    delete[] mpSeEntry;
    delete[] mpStreamEntry;
    for (u32 i = 0; i < 96; i++) {
        mSeVoice[i].mStatus = VOICE_STATUS_STOP;
        if (mSeVoice[i].mpRequest) {
            mSeVoice[i].mpRequest->release();
            mSeVoice[i].mpRequest = nullptr;
        }
        if (mSeVoice[i].mpBank) {
            mSeVoice[i].mpBank->release();
            mSeVoice[i].mpBank = nullptr;
        }
        if (mSeVoice[i].mpSource) {
            mSeVoice[i].mpSource->release();
            mSeVoice[i].mpSource = nullptr;
        }
        mSeVoice[i].freeVoice();
        if (mSeVoice[i].mpSource) {
            mSeVoice[i].mpSource->release();
            mSeVoice[i].mpSource = nullptr;
        }
    }
    for (u32 i = 0; i < 8; i++) {
        mStreamVoice[i].stop();
        if (mStreamVoice[i].getStatus() != VOICE_STATUS_STOP) {
            do {
                mStreamVoice[i].update();
                sceKernelUsleep(1000);
            } while (mStreamVoice[i].getStatus() != VOICE_STATUS_STOP);
        }
        mStreamVoice[i].freeVoice();
        if (mStreamVoice[i].mpSource) {
            mStreamVoice[i].mpSource->release();
            mStreamVoice[i].mpSource = nullptr;
        }
    }
    mExtVoice.freeVoice();
    if (mExtVoice.mpSource) {
        mExtVoice.mpSource->release();
        mExtVoice.mpSource = nullptr;
    }
    mLoadThread.terminate();
    if (mpCurveSet) {
        mpCurveSet->release();
        mpCurveSet = nullptr;
    }
    if (mpDirectionalSet) {
        mpDirectionalSet->release();
        mpDirectionalSet = nullptr;
    }
    mpNativeSystem->finalAudio();
    mFinalizeDone = true;
}

void sSound::clearSeEntry() {
    mSeEntrySection.lock();
    mSeEntryEndMarkerSection.lock();
    SeEntry* pEntry = mpSeEntryReadPtr;
    while (pEntry != mpSeEntryWritePtr) {
        pEntry->mRequestId = 0;
        pEntry->mReqNo = 0;
        pEntry->mThisId = 0;
        pEntry->mEntryCommand = ENTRY_COMMAND_INIT;
        pEntry->mEntryType = 0;
        memset(&pEntry->mParam, 0, sizeof(pEntry->mParam));
        pEntry->mIsLink = false;
        pEntry->mpNativeParam = nullptr;
        if (pEntry->mpRequest != nullptr) {
            pEntry->mpRequest->release();
            pEntry->mpRequest = nullptr;
        }
        if (pEntry->mpBank != nullptr) {
            pEntry->mpBank->release();
            pEntry->mpBank = nullptr;
        }
        pEntry->mProgramNo = 0;
        ++pEntry;
        if (pEntry - mpSeEntry == static_cast<s32>(mSeEntryNum)) {
            pEntry = mpSeEntry;
        }
    }
    mpSeEntryEndMarker = pEntry;
    mpSeEntryWritePtr = pEntry;
    mpSeEntryReadPtr = pEntry;
    mSeEntryEndMarkerSection.unlock();
    mSeEntrySection.unlock();
}

void sSound::clearStreamEntry() {
    mStreamEntrySection.lock();
    mStreamEntryEndMarkerSection.lock();
    StreamEntry* pEntry = mpStreamEntryReadPtr;
    while (pEntry != mpStreamEntryWritePtr) {
        pEntry->init();
        pEntry++;
        if ((pEntry - mpStreamEntry) == static_cast<s32>(mStreamEntryNum)) {
            pEntry = mpStreamEntry;
        }
    }
    mpStreamEntryReadPtr = mpStreamEntryWritePtr = mpStreamEntryEndMarker = pEntry;
    mStreamEntryEndMarkerSection.unlock();
    mStreamEntrySection.unlock();
}

void sSound::freeAllResources() {
    mUpdateSection.lock();
    clearSeEntry();
    clearStreamEntry();
    for (u32 i = 0; i < SE_VOICE_MAX; i++) {
        mSeVoice[i].stop();
    }
    for (u32 i = 0; i < STREAM_VOICE_MAX; i++) {
        mStreamVoice[i].stopCompel();
    }
    if (mpCurveSet != nullptr) {
        mpCurveSet->release();
        mpCurveSet = nullptr;
    }
    if (mpDirectionalSet != nullptr) {
        mpDirectionalSet->release();
        mpDirectionalSet = nullptr;
    }
    mUpdateSection.unlock();
}

void sSound::move() {
    mFrameMsec = 1000.0f / sMain::getInstance()->getFps() * sMain::getInstance()->getDeltaTime();
    mUpdateSection.lock();
    moveSystemPause();
    if (isPause()) {
        clearSeEntry();
        clearStreamEntry();
    } else {
        setSeEntryEndMarker();
        setStreamEntryEndMarker();
        updateSeEntryCoord();
        updateStreamEntryCoord();
        moveSe();
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            Voice& voice = mStreamVoice[i];
            if (voice.mStatus == VOICE_STATUS_PLAY || voice.mStatus == VOICE_STATUS_PAUSE) {
                if (voice.mpCallbackFunc != nullptr) {
                    if (voice.mVoiceType == Voice::VOICE_TYPE_SE) {
                        SeVoiceAccessor accessor(&voice);
                        voice.mpCallbackFunc(accessor, voice.mpCallbackArg);
                    } else {
                        StreamVoiceAccessor accessor(&voice);
                        voice.mpCallbackFunc(accessor, voice.mpCallbackArg);
                    }
                }
            }
        }
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            mStreamVoice[i].updatePosition();
        }
        moveEffect();
    }
    mpNativeSystem->move();
    mFrameCount++;
    mUpdateSection.unlock();
}

void sSound::updateSeEntryCoord() {
    mSeEntrySection.lock();
    SeEntry* pEndMarker = mpSeEntryEndMarker;
    SeEntry* pEntry = mpSeEntryReadPtr;
    while (pEntry != pEndMarker) {
        if (pEntry != nullptr) {
            if (pEntry->mEntryCommand == ENTRY_COMMAND_REQUEST && pEntry->mEntryType == REQUEST_TYPE_PURSUE) {
                uCoord* pCoord = static_cast<uCoord*>(pEntry->mParam.pParam[3]);
                if (pCoord != nullptr) {
                    if (!pCoord->isEnable()) {
                        pEntry->mParam.pParam[3] = nullptr;
                    }
                }
            }
        }
        pEntry++;
        if (pEntry - mpSeEntry == static_cast<s32>(mSeEntryNum)) {
            pEntry = mpSeEntry;
        }
    }
    mSeEntrySection.unlock();
}

void sSound::updateStreamEntryCoord() {
    mStreamEntrySection.lock();
    StreamEntry* pEndMarker = mpStreamEntryEndMarker;
    StreamEntry* pEntry = mpStreamEntryReadPtr;
    while (pEntry != pEndMarker) {
        if (pEntry != nullptr) {
            if (pEntry->mEntryCommand == ENTRY_COMMAND_REQUEST && pEntry->mEntryType == REQUEST_TYPE_PURSUE) {
                uCoord* pCoord = static_cast<uCoord*>(pEntry->mParam.pParam[3]);
                if (pCoord != nullptr) {
                    if (!pCoord->isEnable()) {
                        pEntry->mParam.pParam[3] = nullptr;
                    }
                }
            }
        }
        pEntry++;
        if (pEntry - mpStreamEntry == static_cast<s32>(mStreamEntryNum)) {
            pEntry = mpStreamEntry;
        }
    }
    mStreamEntrySection.unlock();
}

void sSound::moveEffect() {
    if (mReverbResource.mpReverbResourceWork[0] != nullptr) {
        mReverbResource.mpReverbResourceWork[0]->move(mReverbResource.mpReverb);
    }
    if (mReverbResource.mpReverbResourceWork[1] != nullptr) {
        mReverbResource.mpReverbResourceWork[1]->move(mReverbResource.mpReverb);
    }
    if (mReverbResource.mpReverbResourceWork[2] != nullptr) {
        mReverbResource.mpReverbResourceWork[2]->move(mReverbResource.mpReverb);
    }
    if (mReverbResource.mpReverbResourceWork[3] != nullptr) {
        mReverbResource.mpReverbResourceWork[3]->move(mReverbResource.mpReverb);
    }
    mEQResource.mpEQResourceWork[0]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[1]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[2]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[3]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[4]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[5]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[6]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[7]->move(mEQResource.mpEQ);
    mEQResource.mpEQResourceWork[8]->move(mEQResource.mpEQ);
}

void sSound::setup() {
}

void sSound::reset() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    freeAllResources();
    init();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sSound::createProperty(MtPropertyList& s) {
    cSystem::createProperty(s);
    s << MtProperty(this, "NativeSystemPS4", static_cast<MtObject*>(&static_cast<NativeSystemPS4*>(mpNativeSystem)->mPS4Property), 0, 0);
    s << MtProperty(this, MtProperty::TYPE_MATRIX, "ListeningMatrix[0]", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMatrix0), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMatrix0), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&sSound::getActiveListening0), reinterpret_cast<MT_MFUNC>(&sSound::setActiveListening0), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Mute", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMuteFlag0), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMuteFlag0), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_MATRIX, "ListeningMatrix[1]", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMatrix1), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMatrix1), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&sSound::getActiveListening1), reinterpret_cast<MT_MFUNC>(&sSound::setActiveListening1), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Mute", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMuteFlag1), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMuteFlag1), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_MATRIX, "ListeningMatrix[2]", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMatrix2), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMatrix2), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&sSound::getActiveListening2), reinterpret_cast<MT_MFUNC>(&sSound::setActiveListening2), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Mute", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMuteFlag2), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMuteFlag2), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_MATRIX, "ListeningMatrix[3]", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMatrix3), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMatrix3), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&sSound::getActiveListening3), reinterpret_cast<MT_MFUNC>(&sSound::setActiveListening3), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Mute", reinterpret_cast<MT_MFUNC>(&sSound::getListeningMuteFlag3), reinterpret_cast<MT_MFUNC>(&sSound::setListeningMuteFlag3), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "TotalMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getTotalMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setTotalMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "SeMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getSeMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setSeMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "BgmMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getBgmMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setBgmMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "EnvMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getEnvMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setEnvMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "VoiceMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getVoiceMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setVoiceMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "SystemMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getSystemMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setSystemMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "EventMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getEventMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setEventMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "LFEMasterVol", reinterpret_cast<MT_MFUNC>(&sSound::getLFEMasterVolumeDecibel), reinterpret_cast<MT_MFUNC>(&sSound::setLFEMasterVolumeDecibel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mpCurveSet", "resource", reinterpret_cast<MT_MFUNC>(&sSound::getSoundCurveSet), reinterpret_cast<MT_MFUNC>(&sSound::setSoundCurveSet), 0, nullptr, nullptr);
    s << MtProperty(this, "mpDirectionalSet", "resource", reinterpret_cast<MT_MFUNC>(&sSound::getSoundDirectionalSet), reinterpret_cast<MT_MFUNC>(&sSound::setSoundDirectionalSet), 0, nullptr, nullptr);
    s << MtProperty(this, "Reverb", "resource", reinterpret_cast<MT_MFUNC>(&sSound::getReverbResource), reinterpret_cast<MT_MFUNC>(&sSound::setReverbResource), 0, nullptr, nullptr);
    s << MtProperty(this, "EQ", "resource", reinterpret_cast<MT_MFUNC>(&sSound::getEQ), reinterpret_cast<MT_MFUNC>(&sSound::setEQ), 0, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "DopplerMasterScaler", reinterpret_cast<MT_MFUNC>(&sSound::getDopplerMasterScaler), reinterpret_cast<MT_MFUNC>(&sSound::setDopplerMasterScaler), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mSonicSpeed", &mSonicSpeed, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_F32, "Front", reinterpret_cast<MT_MFUNC>(&sSound::getSpeakerAngle51Front), reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle51Front), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "Surround", reinterpret_cast<MT_MFUNC>(&sSound::getSpeakerAngle51Surround), reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle51Surround), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "Default Angle", reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle51Default), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, "ITU-R Angle", reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle51ItuR), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, MtProperty::TYPE_F32, "Front", reinterpret_cast<MT_MFUNC>(&sSound::getSpeakerAngle71Front), reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle71Front), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "Surround", reinterpret_cast<MT_MFUNC>(&sSound::getSpeakerAngle71Surround), reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle71Surround), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "Enhance", reinterpret_cast<MT_MFUNC>(&sSound::getSpeakerAngle71Enhance), reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle71Enhance), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "Default Angle", reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle71Default), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, "ITU-R Angle", reinterpret_cast<MT_MFUNC>(&sSound::setSpeakerAngle71ItuR), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, MtProperty::TYPE_F32, "CenterGain", reinterpret_cast<MT_MFUNC>(&sSound::getUpDownMixCenterGain), reinterpret_cast<MT_MFUNC>(&sSound::setUpDownMixCenterGain), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "LFEGain", reinterpret_cast<MT_MFUNC>(&sSound::getUpDownMixLFEGain), reinterpret_cast<MT_MFUNC>(&sSound::setUpDownMixLFEGain), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "SurroundGain", reinterpret_cast<MT_MFUNC>(&sSound::getUpDownMixSurroundGain), reinterpret_cast<MT_MFUNC>(&sSound::setUpDownMixSurroundGain), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_F32, "EnhanceGain", reinterpret_cast<MT_MFUNC>(&sSound::getUpDownMixEnhanceGain), reinterpret_cast<MT_MFUNC>(&sSound::setUpDownMixEnhanceGain), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "DefaultGains", reinterpret_cast<MT_MFUNC>(&sSound::setUpDownMixDefaultGains), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "SeRequestKill", reinterpret_cast<MT_MFUNC>(&sSound::getSeRequestKill), reinterpret_cast<MT_MFUNC>(&sSound::setSeRequestKill), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "StreamRequestKill", reinterpret_cast<MT_MFUNC>(&sSound::getStreamRequestKill), reinterpret_cast<MT_MFUNC>(&sSound::setStreamRequestKill), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "SE All Stop", reinterpret_cast<MT_MFUNC>(&sSound::stopAllSe), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, "Stream All Stop", reinterpret_cast<MT_MFUNC>(&sSound::stopAllStream), MtProperty::ATTR_EVENT | MtProperty::ATTR_NOSERIALIZE);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Dry", reinterpret_cast<MT_MFUNC>(&sSound::getDryMute), reinterpret_cast<MT_MFUNC>(&sSound::setDryMute), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Wet", reinterpret_cast<MT_MFUNC>(&sSound::getWetMute), reinterpret_cast<MT_MFUNC>(&sSound::setWetMute), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "SeLinkMax", reinterpret_cast<MT_MFUNC>(&sSound::getSeLinkMax), reinterpret_cast<MT_MFUNC>(&sSound::setSeLinkMax), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "StreamLinkMax", reinterpret_cast<MT_MFUNC>(&sSound::getStreamLinkMax), reinterpret_cast<MT_MFUNC>(&sSound::setStreamLinkMax), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "SeVoiceNum", reinterpret_cast<MT_MFUNC>(&sSound::getSeVoiceNum), reinterpret_cast<MT_MFUNC>(&sSound::setSeVoiceNum), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "StreamVoiceNum", reinterpret_cast<MT_MFUNC>(&sSound::getStreamVoiceNum), reinterpret_cast<MT_MFUNC>(&sSound::setStreamVoiceNum), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "SeEntryNum", reinterpret_cast<MT_MFUNC>(&sSound::getSeEntryNum), reinterpret_cast<MT_MFUNC>(&sSound::setSeEntryNum), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "StreamEntryNum", reinterpret_cast<MT_MFUNC>(&sSound::getStreamEntryNum), reinterpret_cast<MT_MFUNC>(&sSound::setStreamEntryNum), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "IsStereoLFE", reinterpret_cast<MT_MFUNC>(&sSound::getIsStereoLFE), reinterpret_cast<MT_MFUNC>(&sSound::setIsStereoLFE), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Is51SourceDiffuse", reinterpret_cast<MT_MFUNC>(&sSound::getIs51SourceDiffuse), reinterpret_cast<MT_MFUNC>(&sSound::setIs51SourceDiffuse), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mIsPanDepthMinus3dB", &mIsPanDepthMinus3dB, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_F32, "StreamSilentDetectThreshold", reinterpret_cast<MT_MFUNC>(&sSound::getStreamSilentDecectionThreshold), reinterpret_cast<MT_MFUNC>(&sSound::setStreamSilentDecectionThreshold), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mReverbChannelNum", &mReverbChannelNum, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
}

MtMatrix sSound::getListeningMatrix0() {
    return mListening[0].ListeningMatrix;
}

void sSound::setListeningMatrix0(const MtMatrix& listeningMatrix) {
    mListening[0].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[0].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[0].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[0].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[0].ListeningMatrix.m[1] = listeningMatrix.m[1];
    mListening[0].ListeningMatrix.m[2] = listeningMatrix.m[2];
    mListening[0].ListeningMatrix.m[3] = listeningMatrix.m[3];
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[0].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[0].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[0].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[0].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[0].ListeningMatrixInverse.m[1] = frame104.m[1];
    mListening[0].ListeningMatrixInverse.m[2] = frame104.m[2];
    mListening[0].ListeningMatrixInverse.m[3] = frame104.m[3];
    mPanner.updateListenerMatrix(0ul, listeningMatrix);
}

bool sSound::getActiveListening0() {
    return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 291696)) & 1u);
}

void sSound::setActiveListening0(bool b) {
    if (b) {
        mActiveListeningIndexBit |= 1;
    } else {
        u64 t0 = mActiveListeningIndexBit & ~static_cast<u64>(1);
        mActiveListeningIndexBit = t0 != 0 ? t0 : 1;
    }
}

bool sSound::getListeningMuteFlag0() {
    return false;
}

void sSound::setListeningMuteFlag0(bool b) {
}

MtMatrix sSound::getListeningMatrix1() {
    return mListening[1].ListeningMatrix;
}

void sSound::setListeningMatrix1(const MtMatrix& listeningMatrix) {
    mListening[1].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[1].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[1].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[1].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[1].ListeningMatrix.m[1] = listeningMatrix.m[1];
    mListening[1].ListeningMatrix.m[2] = listeningMatrix.m[2];
    mListening[1].ListeningMatrix.m[3] = listeningMatrix.m[3];
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[1].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[1].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[1].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[1].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[1].ListeningMatrixInverse.m[1] = frame104.m[1];
    mListening[1].ListeningMatrixInverse.m[2] = frame104.m[2];
    mListening[1].ListeningMatrixInverse.m[3] = frame104.m[3];
    mPanner.updateListenerMatrix(1ul, listeningMatrix);
}

bool sSound::getActiveListening1() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 291696)) & 2) >> 1);
}

void sSound::setActiveListening1(bool b) {
    if (b) {
        mActiveListeningIndexBit |= 2;
    } else {
        mActiveListeningIndexBit &= ~static_cast<size_t>(2);
        if (mActiveListeningIndexBit == 0) {
            mActiveListeningIndexBit = 1;
        }
    }
}

bool sSound::getListeningMuteFlag1() {
    return false;
}

void sSound::setListeningMuteFlag1(bool b) {
}

MtMatrix sSound::getListeningMatrix2() {
    return mListening[2].ListeningMatrix;
}

void sSound::setListeningMatrix2(const MtMatrix& listeningMatrix) {
    mListening[2].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[2].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[2].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[2].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[2].ListeningMatrix.m[1] = listeningMatrix.m[1];
    mListening[2].ListeningMatrix.m[2] = listeningMatrix.m[2];
    mListening[2].ListeningMatrix.m[3] = listeningMatrix.m[3];
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[2].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[2].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[2].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[2].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[2].ListeningMatrixInverse.m[1] = frame104.m[1];
    mListening[2].ListeningMatrixInverse.m[2] = frame104.m[2];
    mListening[2].ListeningMatrixInverse.m[3] = frame104.m[3];
    mPanner.updateListenerMatrix(2ul, listeningMatrix);
}

bool sSound::getActiveListening2() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 291696)) & 4) >> 2);
}

void sSound::setActiveListening2(bool b) {
    if (b) {
        mActiveListeningIndexBit |= 4;
    } else {
        u64 bit = mActiveListeningIndexBit & ~static_cast<u64>(4);
        mActiveListeningIndexBit = bit != 0 ? bit : 1;
    }
}

bool sSound::getListeningMuteFlag2() {
    return false;
}

void sSound::setListeningMuteFlag2(bool b) {
}

MtMatrix sSound::getListeningMatrix3() {
    return mListening[3].ListeningMatrix;
}

void sSound::setListeningMatrix3(const MtMatrix& listeningMatrix) {
    mListening[3].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[3].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[3].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[3].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[3].ListeningMatrix.m[1] = listeningMatrix.m[1];
    mListening[3].ListeningMatrix.m[2] = listeningMatrix.m[2];
    mListening[3].ListeningMatrix.m[3] = listeningMatrix.m[3];
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[3].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[3].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[3].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[3].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[3].ListeningMatrixInverse.m[1] = frame104.m[1];
    mListening[3].ListeningMatrixInverse.m[2] = frame104.m[2];
    mListening[3].ListeningMatrixInverse.m[3] = frame104.m[3];
    mPanner.updateListenerMatrix(3ul, listeningMatrix);
}

bool sSound::getActiveListening3() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 291696)) & 8) >> 3);
}

void sSound::setActiveListening3(bool b) {
    if (b) {
        mActiveListeningIndexBit |= 8;
    } else {
        u64 bit = mActiveListeningIndexBit & ~static_cast<u64>(8);
        mActiveListeningIndexBit = bit != 0 ? bit : 1;
    }
}

bool sSound::getListeningMuteFlag3() {
    return false;
}

void sSound::setListeningMuteFlag3(bool b) {
}

f32 sSound::getTotalMasterVolumeDecibel() {
    if (mTotalMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mTotalMasterVolume, 1);
    }
}

void sSound::setTotalMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mTotalMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mTotalMasterVolume = t4;
        if (0.0f > mTotalMasterVolume) {
            mTotalMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mTotalMasterVolume > t5) {
                mTotalMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getSeMasterVolumeDecibel() {
    if (mSeMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mSeMasterVolume, 1);
    }
}

void sSound::setSeMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mSeMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mSeMasterVolume = t4;
        if (0.0f > mSeMasterVolume) {
            mSeMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mSeMasterVolume > t5) {
                mSeMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getBgmMasterVolumeDecibel() {
    if (mBgmMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mBgmMasterVolume, 1);
    }
}

void sSound::setBgmMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mBgmMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mBgmMasterVolume = t4;
        if (0.0f > mBgmMasterVolume) {
            mBgmMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mBgmMasterVolume > t5) {
                mBgmMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getEnvMasterVolumeDecibel() {
    if (mEnvMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mEnvMasterVolume, 1);
    }
}

void sSound::setEnvMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mEnvMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mEnvMasterVolume = t4;
        if (0.0f > mEnvMasterVolume) {
            mEnvMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mEnvMasterVolume > t5) {
                mEnvMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getVoiceMasterVolumeDecibel() {
    if (mVoiceMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mVoiceMasterVolume, 1);
    }
}

void sSound::setVoiceMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mVoiceMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mVoiceMasterVolume = t4;
        if (0.0f > mVoiceMasterVolume) {
            mVoiceMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mVoiceMasterVolume > t5) {
                mVoiceMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getSystemMasterVolumeDecibel() {
    if (mSystemMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mSystemMasterVolume, 1);
    }
}

void sSound::setSystemMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mSystemMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mSystemMasterVolume = t4;
        if (0.0f > mSystemMasterVolume) {
            mSystemMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mSystemMasterVolume > t5) {
                mSystemMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getEventMasterVolumeDecibel() {
    if (mEventMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mEventMasterVolume, 1);
    }
}

void sSound::setEventMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mEventMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mEventMasterVolume = t4;
        if (0.0f > mEventMasterVolume) {
            mEventMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mEventMasterVolume > t5) {
                mEventMasterVolume = 1.9953f;
            }
        }
    }
}

f32 sSound::getLFEMasterVolumeDecibel() {
    if (mLFEMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mLFEMasterVolume, 1);
    }
}

void sSound::setLFEMasterVolumeDecibel(f32 vol_dB) {
    float t0 = -96.0f;
    if (t0 >= vol_dB) {
        mLFEMasterVolume = 0.0f;
    } else {
        float t1 = 20.0f;
        float t2 = 10.0f;
        float t4 = powf(t2, vol_dB / t1);
        mLFEMasterVolume = t4;
        if (0.0f > mLFEMasterVolume) {
            mLFEMasterVolume = 0.0f;
        } else {
            float t5 = 1.9953f;
            if (mLFEMasterVolume > t5) {
                mLFEMasterVolume = 1.9953f;
            }
        }
    }
}

static auto ddon_emit_0x01ba8440 __attribute__((used)) = &sSound::getSoundCurveSet;

void sSound::setSoundCurveSet(rSoundCurveSet* pSoundCurve) {
    if (mpCurveSet != nullptr) {
        mpCurveSet->release();
        mpCurveSet = nullptr;
    }
    mpCurveSet = pSoundCurve;
    if (pSoundCurve == nullptr) {
        return;
    }
    pSoundCurve->addRef();
}

static auto ddon_emit_0x01ba8450 __attribute__((used)) = &sSound::getSoundDirectionalSet;

void sSound::setSoundDirectionalSet(rSoundDirectionalSet* pSoundDirectionalSet) {
    if (mpDirectionalSet != nullptr) {
        mpDirectionalSet->release();
        mpDirectionalSet = nullptr;
    }
    mpDirectionalSet = pSoundDirectionalSet;
    if (pSoundDirectionalSet == nullptr) {
        return;
    }
    pSoundDirectionalSet->addRef();
}

rSoundReverb* sSound::getReverbResource() {
    return mReverbResource.mpReverb;
}

void sSound::setReverbResource(rSoundReverb* pReverb) {
    if (mReverbResource.mpReverb != nullptr) {
        mReverbResource.mpReverb->release();
        mReverbResource.mpReverb = nullptr;
    }
    mReverbResource.mpReverb = pReverb;
    if (pReverb == nullptr) {
        return;
    }
    pReverb->addRef();
}

static auto ddon_emit_0x01ba84c0 __attribute__((used)) = &sSound::getEQ;

void sSound::setEQ(rSoundEQ* pEQ) {
    if (mEQResource.mpEQ != nullptr) {
        mEQResource.mpEQ->release();
        mEQResource.mpEQ = nullptr;
    }
    mEQResource.mpEQ = pEQ;
    if (pEQ == nullptr) {
        return;
    }
    pEQ->addRef();
}

void sSound::setDopplerMasterScaler(f32 scale) {
    if (0.0f > scale) {
        mDopplerMasterScaler = 0.0f;
    } else {
        if (scale > 1.0f) {
            mDopplerMasterScaler = 1.0f;
        } else {
            mDopplerMasterScaler = scale;
        }
    }
}

static auto ddon_emit_0x01ba84d0 __attribute__((used)) = &sSound::getSpeakerAngle51Front;

void sSound::setSpeakerAngle51Front(const f32 degree) {
    if (degree >= 0.0f) {
        if (89.9f > degree) {
            mSpeakerAngle51.frontAngle = degree;
            updateSpeakerAngle();
        }
    }
}

static auto ddon_emit_0x01ba84e0 __attribute__((used)) = &sSound::getSpeakerAngle51Surround;

void sSound::setSpeakerAngle51Surround(const f32 degree) {
    if (degree >= 90.0f) {
        if (179.9f > degree) {
            mSpeakerAngle51.surroundAngle = degree;
            updateSpeakerAngle();
        }
    }
}

static auto ddon_emit_0x01ba84f0 __attribute__((used)) = &sSound::setSpeakerAngle51Default;

void sSound::setSpeakerAngle51ItuR() {
    if ((57.295776f * (cSoundPanner::DefaultSpeakerAngleL)) >= 0.0f) {
        if (89.9f > (57.295776f * (cSoundPanner::DefaultSpeakerAngleL))) {
            mSpeakerAngle51.frontAngle = 57.295776f * (cSoundPanner::DefaultSpeakerAngleL);
            updateSpeakerAngle();
        }
    }
    if ((57.295776f * (cSoundPanner::DefaultSpeakerAngleLs)) >= 90.0f) {
        if (179.9f > (57.295776f * (cSoundPanner::DefaultSpeakerAngleLs))) {
            mSpeakerAngle51.surroundAngle = 57.295776f * (cSoundPanner::DefaultSpeakerAngleLs);
            updateSpeakerAngle();
        }
    }
}

static auto ddon_emit_0x01ba85b0 __attribute__((used)) = &sSound::getSpeakerAngle71Front;

void sSound::setSpeakerAngle71Front(const f32 degree) {
    if (degree >= 0.0f) {
        if (89.9f > degree) {
            mSpeakerAngle71.frontAngle = degree;
            updateSpeakerAngle();
        }
    }
}

static auto ddon_emit_0x01ba85c0 __attribute__((used)) = &sSound::getSpeakerAngle71Surround;

void sSound::setSpeakerAngle71Surround(const f32 degree) {
    if (degree >= 90.0f && degree < 179.9f) {
        const f32 enhance_degree = mSpeakerAngle71.enhanceAngle;
        const f32 fix_degree = degree >= enhance_degree ? enhance_degree : degree;
        mSpeakerAngle71.surroundAngle = fix_degree;
        updateSpeakerAngle();
    }
}

static auto ddon_emit_0x01ba85d0 __attribute__((used)) = &sSound::getSpeakerAngle71Enhance;

void sSound::setSpeakerAngle71Enhance(const f32 degree) {
    if (degree >= 90.0f && degree < 179.9f) {
        const f32 suround_degree = mSpeakerAngle71.surroundAngle;
        const f32 fix_degree = degree <= suround_degree ? suround_degree : degree;
        mSpeakerAngle71.enhanceAngle = fix_degree;
        updateSpeakerAngle();
    }
}

static auto ddon_emit_0x01ba85e0 __attribute__((used)) = &sSound::setSpeakerAngle71Default;

void sSound::setSpeakerAngle71ItuR() {
    setSpeakerAngle71(57.295776f * cSoundPanner::DefaultSpeakerAngleL, 57.295776f * cSoundPanner::DefaultSpeakerAngleLs, 57.295776f * cSoundPanner::DefaultSpeakerAngleLe);
}

f32 sSound::getUpDownMixCenterGain() {
    if (mUpDownMixGains[0] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[0], 1);
    } else {
        return -96.0f;
    }
}

void sSound::setUpDownMixCenterGain(const f32 gain_decibel) {
    if (gain_decibel > -96.0f) {
        mUpDownMixGains[0] = powf(10.0f, gain_decibel / 20.0f);
    } else {
        mUpDownMixGains[0] = 0.0f;
    }
    mpNativeSystem->updateUpDownMixGains();
}

f32 sSound::getUpDownMixLFEGain() {
    if (mUpDownMixGains[1] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[1], 1);
    } else {
        return -96.0f;
    }
}

void sSound::setUpDownMixLFEGain(const f32 gain_decibel) {
    if (gain_decibel > -96.0f) {
        mUpDownMixGains[1] = powf(10.0f, gain_decibel / 20.0f);
    } else {
        mUpDownMixGains[1] = 0.0f;
    }
    mpNativeSystem->updateUpDownMixGains();
}

f32 sSound::getUpDownMixSurroundGain() {
    if (mUpDownMixGains[2] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[2], 1);
    } else {
        return -96.0f;
    }
}

void sSound::setUpDownMixSurroundGain(const f32 gain_decibel) {
    if (gain_decibel > -96.0f) {
        mUpDownMixGains[2] = powf(10.0f, gain_decibel / 20.0f);
        mUpDownMixGains[3] = mUpDownMixGains[2];
    } else {
        mUpDownMixGains[2] = 0.0f;
        mUpDownMixGains[3] = 0.0f;
    }
    mpNativeSystem->updateUpDownMixGains();
}

f32 sSound::getUpDownMixEnhanceGain() {
    if (mUpDownMixGains[4] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[4], 1);
    } else {
        return -96.0f;
    }
}

void sSound::setUpDownMixEnhanceGain(const f32 gain_decibel) {
    if (gain_decibel > -96.0f) {
        mUpDownMixGains[4] = powf(10.0f, gain_decibel / 20.0f);
        mUpDownMixGains[5] = mUpDownMixGains[4];
    } else {
        mUpDownMixGains[4] = 0.0f;
        mUpDownMixGains[5] = 0.0f;
    }
    mpNativeSystem->updateUpDownMixGains();
}

bool sSound::getSeRequestKill() {
    return false;
}

void sSound::setSeRequestKill(bool b) {
}

bool sSound::getStreamRequestKill() {
    return false;
}

void sSound::setStreamRequestKill(bool b) {
}

void sSound::stopAllSe() {
    stopSeCompel(static_cast<rSoundRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

void sSound::stopAllStream() {
    stopStreamCompel(static_cast<rSoundStreamRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

bool sSound::getDryMute() {
    return false;
}

void sSound::setDryMute(bool b) {
}

bool sSound::getWetMute() {
    return false;
}

void sSound::setWetMute(bool b) {
}

static auto ddon_emit_0x01ba8780 __attribute__((used)) = &sSound::getSeLinkMax;

static auto ddon_emit_0x01ba8790 __attribute__((used)) = &sSound::setSeLinkMax;

static auto ddon_emit_0x01ba87a0 __attribute__((used)) = &sSound::getStreamLinkMax;

static auto ddon_emit_0x01ba87b0 __attribute__((used)) = &sSound::setStreamLinkMax;

static auto ddon_emit_0x01ba87c0 __attribute__((used)) = &sSound::getSeVoiceNum;

void sSound::setSeVoiceNum(const u32 seVoiceNum) {
    if (mSeVoiceNum == seVoiceNum) {
        return;
    }
    if (mSeVoiceNum == 0) {
        if (scePthreadMutexLock(&mUpdateSection.mCSection) != 0) {
            abort();
            return;
        }
        if (scePthreadMutexLock(&mSeEntrySection.mCSection) != 0) {
            abort();
            return;
        }
        if (seVoiceNum != 0) {
            if (mSeVoiceNum > 96u) {
                mSeVoiceNum = 96;
            } else {
                mSeVoiceNum = seVoiceNum;
            }
        } else {
            mSeVoiceNum = 1;
        }
        if (scePthreadMutexUnlock(&mSeEntrySection.mCSection) != 0) {
            abort();
            return;
        }
        if (scePthreadMutexUnlock(&mUpdateSection.mCSection) != 0) {
            abort();
            return;
        }
        return;
    }
    u32 i = 0;
    do {
        mSeVoice[i].stop();
        i += 1u;
    } while (i < mSeVoiceNum);
    if (scePthreadMutexLock(&mUpdateSection.mCSection) != 0) {
        abort();
    }
    if (scePthreadMutexLock(&mSeEntrySection.mCSection) != 0) {
        abort();
    }
    if (seVoiceNum != 0) {
        if (mSeVoiceNum > 96u) {
            mSeVoiceNum = 96;
        } else {
            mSeVoiceNum = seVoiceNum;
        }
    } else {
        mSeVoiceNum = 1;
    }
    if (scePthreadMutexUnlock(&mSeEntrySection.mCSection) != 0) {
        abort();
    }
    if (scePthreadMutexUnlock(&mUpdateSection.mCSection) != 0) {
        abort();
    }
}

static auto ddon_emit_0x01ba87d0 __attribute__((used)) = &sSound::getStreamVoiceNum;

void sSound::setStreamVoiceNum(const u32 streamVoiceNum) {
    if (mStreamVoiceNum == streamVoiceNum) {
        return;
    } else {
        if (mStreamVoiceNum != 0) {
            for (unsigned int i0_9 = 0;;) {
                mStreamVoice[i0_9].stop();
                if (mStreamVoice[i0_9].mStatus != VOICE_STATUS_STOP) {
                    for (;;) {
                        mStreamVoice[i0_9].update();
                        sceKernelUsleep(1000u);
                        if (mStreamVoice[i0_9].mStatus == VOICE_STATUS_STOP) {
                            break;
                        }
                    }
                }
                if ((i0_9 + 1u) < mStreamVoiceNum) {
                    i0_9 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (scePthreadMutexLock(&mUpdateSection.mCSection) != 0) {
        abort();
        return;
    }
    if (scePthreadMutexLock(&mStreamEntrySection.mCSection) != 0) {
        abort();
        return;
    }
    if (streamVoiceNum != 0) {
        if (mSeVoiceNum > 96u) {
            mStreamVoiceNum = 96;
        } else {
            mStreamVoiceNum = streamVoiceNum;
        }
    } else {
        mStreamVoiceNum = 1;
    }
    if (scePthreadMutexUnlock(&mStreamEntrySection.mCSection) != 0) {
        abort();
        return;
    }
    if (scePthreadMutexUnlock(&mUpdateSection.mCSection) != 0) {
        abort();
        return;
    }
}

static auto ddon_emit_0x01ba87e0 __attribute__((used)) = &sSound::getSeEntryNum;

static auto ddon_emit_0x01ba87f0 __attribute__((used)) = &sSound::getStreamEntryNum;

static auto ddon_emit_0x01ba8800 __attribute__((used)) = &sSound::setIsStereoLFE;

static auto ddon_emit_0x01ba8810 __attribute__((used)) = &sSound::setIs51SourceDiffuse;

static auto ddon_emit_0x01ba8820 __attribute__((used)) = &sSound::getStreamSilentDecectionThreshold;

static auto ddon_emit_0x01ba8840 __attribute__((used)) = &sSound::setStreamSilentDecectionThreshold;

MtUI* sSound::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sSound::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (!((offset.x == MtVector3::Zero.x) && ((offset.y == MtVector3::Zero.y) && (offset.z == MtVector3::Zero.z)))) {
        if (mSeVoiceNum != 0) {
            unsigned int i0_0 = 0;
            u32 v0_1 = mSeVoiceNum;
            u32 v1_0;
            for (;;) {
                if (mSeVoice[i0_0].mRequestType != REQUEST_TYPE_POSITION) {
                    v1_0 = v0_1;
                } else {
                    mSeVoice[i0_0].mPosition.x = offset.x + mSeVoice[i0_0].mPosition.x;
                    mSeVoice[i0_0].mPosition.y = offset.y + mSeVoice[i0_0].mPosition.y;
                    mSeVoice[i0_0].mPosition.z = offset.z + mSeVoice[i0_0].mPosition.z;
                    v1_0 = mSeVoiceNum;
                }
                if ((i0_0 + 1u) < v1_0) {
                    i0_0 += 1u;
                    v0_1 = v1_0;
                } else {
                    break;
                }
            }
        }
        if (mStreamVoiceNum != 0) {
            unsigned int i3_0 = 0;
            u32 v3_1 = mStreamVoiceNum;
            u32 v4_0;
            for (;;) {
                if (mStreamVoice[i3_0].mRequestType != REQUEST_TYPE_POSITION) {
                    v4_0 = v3_1;
                } else {
                    mStreamVoice[i3_0].mPosition.x = offset.x + mStreamVoice[i3_0].mPosition.x;
                    mStreamVoice[i3_0].mPosition.y = offset.y + mStreamVoice[i3_0].mPosition.y;
                    mStreamVoice[i3_0].mPosition.z = offset.z + mStreamVoice[i3_0].mPosition.z;
                    v4_0 = mStreamVoiceNum;
                }
                if ((i3_0 + 1u) < v4_0) {
                    i3_0 += 1u;
                    v3_1 = v4_0;
                } else {
                    break;
                }
            }
        }
    }
}

bool sSound::setListeningMatrix(const MtMatrix& listeningMatrix, size_t index) {
    if (index > 3ul) {
        return false;
    } else {
        mListening[index].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
        mListening[index].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
        mListening[index].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
        mListening[index].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
        mListening[index].ListeningMatrix.m[1] = listeningMatrix.m[1];
        mListening[index].ListeningMatrix.m[2] = listeningMatrix.m[2];
        mListening[index].ListeningMatrix.m[3] = listeningMatrix.m[3];
        MtMatrix frame120(listeningMatrix.inverse());
        mListening[index].ListeningMatrixInverse.m[0].x = frame120.m[0].x;
        mListening[index].ListeningMatrixInverse.m[0].y = frame120.m[0].y;
        mListening[index].ListeningMatrixInverse.m[0].z = frame120.m[0].z;
        mListening[index].ListeningMatrixInverse.m[0].w = frame120.m[0].w;
        mListening[index].ListeningMatrixInverse.m[1] = frame120.m[1];
        mListening[index].ListeningMatrixInverse.m[2] = frame120.m[2];
        mListening[index].ListeningMatrixInverse.m[3] = frame120.m[3];
        mPanner.updateListenerMatrix(index, listeningMatrix);
        return true;
    }
}

void sSound::setSpeakerAngle51(const f32 front_degree, const f32 surround_degree) {
    if (front_degree >= 0.0f) {
        if (89.9f > front_degree) {
            mSpeakerAngle51.frontAngle = front_degree;
            updateSpeakerAngle();
        }
    }
    if (surround_degree >= 90.0f) {
        if (179.9f > surround_degree) {
            mSpeakerAngle51.surroundAngle = surround_degree;
            updateSpeakerAngle();
        }
    }
}

void sSound::setReverb(rSoundReverb* pReverb) {
    if (mReverbResource.mpReverb != nullptr) {
        mReverbResource.mpReverb->release();
        mReverbResource.mpReverb = nullptr;
    }
    mReverbResource.mpReverb = pReverb;
    if (pReverb == nullptr) {
        return;
    }
    pReverb->addRef();
}

void sSound::setReverbId(u32 id, u32 reverbIndex, u32 fadeTimeMsec) {
    if (mReverbResource.mpReverb == nullptr) {
        return;
    }
    if (reverbIndex <= 3u) {
        if (mReverbResource.mpReverbResourceWork[reverbIndex] != nullptr) {
            mReverbResource.mpReverbResourceWork[reverbIndex]->::sSound::EffectResourceWork::mId = id;
            mReverbResource.mpReverbResourceWork[reverbIndex]->::sSound::EffectResourceWork::mFadeTime = static_cast<float>(fadeTimeMsec);
            mReverbResource.mpReverbResourceWork[reverbIndex]->::sSound::EffectResourceWork::mFadeStatus = sSound::EffectResourceWork::FADE_STATUS_START;
        }
    }
}

void sSound::setEQId(u32 id, u32 fadeTimeMsec) {
    rSoundEQ* t0 = mEQResource.mpEQ;
    if (t0 == nullptr) {
        return;
    }
    rSoundEQ::cEQData* t1 = t0->getEQDataFromId(static_cast<s32>(id));
    if (t1 == nullptr) {
        return;
    }
    u32 t3 = t1->mCategory;
    EQResource::EQResourceWork* t4 = mEQResource.mpEQResourceWork[t3];
    t4->mId = id;
    t4->mFadeTime = static_cast<float>(fadeTimeMsec);
    t4->mFadeStatus = sSound::EffectResourceWork::FADE_STATUS_START;
}

void sSound::pauseAll() {
    mUpdateSection.lock();
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        mSeVoice[i].pause();
        if (mIsAllPause) {
            mSeVoice[i].mPauseStatus |= PAUSE_STATUS_ALL;
        }
        if (mIsSystemPause) {
            mSeVoice[i].mPauseStatus |= PAUSE_STATUS_SYSTEM;
        }
    }
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        mStreamVoice[i].pause();
        if (mIsAllPause) {
            mStreamVoice[i].mPauseStatus |= PAUSE_STATUS_ALL;
        }
        if (mIsSystemPause) {
            mStreamVoice[i].mPauseStatus |= PAUSE_STATUS_SYSTEM;
        }
    }
    mUpdateSection.unlock();
}

void sSound::resumeAll() {
    mUpdateSection.lock();
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        if (!mIsAllPause) {
            mSeVoice[i].mPauseStatus &= ~static_cast<u32>(PAUSE_STATUS_ALL);
        }
        if (!mIsSystemPause) {
            mSeVoice[i].mPauseStatus &= ~static_cast<u32>(PAUSE_STATUS_SYSTEM);
        }
        if (mSeVoice[i].mPauseStatus == 0) {
            mSeVoice[i].resume();
        }
    }
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        if (!mIsAllPause) {
            mStreamVoice[i].mPauseStatus &= ~static_cast<u32>(PAUSE_STATUS_ALL);
        }
        if (!mIsSystemPause) {
            mStreamVoice[i].mPauseStatus &= ~static_cast<u32>(PAUSE_STATUS_SYSTEM);
        }
        if (mStreamVoice[i].mPauseStatus == 0) {
            mStreamVoice[i].resume();
        }
    }
    mUpdateSection.unlock();
}

void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    ControlParam param = {};
    setSeEntry(pRequest, reqNo, thisId, param, false, ENTRY_COMMAND_REQUEST, 0u, cb, arg, nullptr);
}

void sSound::setSeEntry(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, sSound::ControlParam& param, bool isLink, sSound::ENTRY_COMMAND entryCommand, u32 entryType, sSound::CALLBACK_FUNC cb, void* arg, void* pNativeParam) {
    mSeEntrySection.lock();
    SeEntry* pEntry = mpSeEntryWritePtr;
    SeEntry* pNextEntry = pEntry + 1;
    if (pNextEntry - mpSeEntry == static_cast<s32>(mSeEntryNum)) {
        pNextEntry = mpSeEntry;
    }
    if (pNextEntry == mpSeEntryReadPtr) {
        mSeEntrySection.unlock();
        return;
    }
    mpSeEntryWritePtr = pNextEntry;
    mSeEntrySection.unlock();
    pEntry->init();
    pEntry->setRequest(pRequest);
    pEntry->mRequestId = reinterpret_cast<uintptr>(pRequest);
    pEntry->mReqNo = reqNo;
    pEntry->mThisId = thisId;
    pEntry->mEntryCommand = entryCommand;
    pEntry->mEntryType = entryType;
    pEntry->mParam = param;
    pEntry->mpCallbackFunc = cb;
    pEntry->mpCallbackArg = arg;
    pEntry->mIsLink = isLink;
    pEntry->mpNativeParam = pNativeParam;
}

void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, sSound::CALLBACK_FUNC cb, void* arg) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(position)), false, ENTRY_COMMAND_REQUEST, 1u, cb, arg, static_cast<void*>(nullptr));
}

void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, sSound::CALLBACK_FUNC cb, void* arg) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(position)), false, ENTRY_COMMAND_REQUEST, 1u, cb, arg, static_cast<void*>(nullptr));
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtQuaternion&>(quaternion)), true, ENTRY_COMMAND_CONTROL, 24u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const uCoord* pCoord, s32 jointNo, sSound::CALLBACK_FUNC cb, void* arg) {
    ControlParam param = {};
    if (pCoord != nullptr) {
        MtVector3 pos = pCoord->getWorldMatrix(jointNo).m[3];
        param.Position[0] = pos.x;
        param.Position[1] = pos.y;
        param.Position[2] = pos.z;
        param.pParam[3] = const_cast<uCoord*>(pCoord);
    }
    param.sParam[4] = jointNo;
    setSeEntry(pRequest, reqNo, thisId, param, false, ENTRY_COMMAND_REQUEST, REQUEST_TYPE_PURSUE, cb, arg, nullptr);
}

void sSound::setSePosition(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(position)), isLink, ENTRY_COMMAND_CONTROL, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeVolumeRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink, u32 volMode) {
    f32 floatVol = volMode == 0 ? volume
        : (volume <= -96.0f ? 0.0f : powf(10.0f, volume / 20.0f));
    
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(floatVol),
        isLink, static_cast<ENTRY_COMMAND>(6), 3, nullptr, nullptr, nullptr);
}

void sSound::setSeVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&volume), isLink, ENTRY_COMMAND_CONTROL, 4u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeEffectVolumeRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink, u32 volMode) {
    f32 floatVol = (volMode == VOLUME_MODE_FLOAT) ? volume : ((volume <= -96.0f) ? 0.0f : powf(10.0f, volume / 20.0f));
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(floatVol), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EFFECT_VOLUME_REL, nullptr, nullptr, nullptr);
}

void sSound::setSeEffectVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EFFECT_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

void sSound::setSeVolumeOfAllRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_SET_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

void sSound::setSePitchAbs(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&pitch), isLink, ENTRY_COMMAND_CONTROL, 10u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSePitchRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(pitch),
        isLink, static_cast<ENTRY_COMMAND>(6), 11, nullptr, nullptr, nullptr);
}

void sSound::setSeMultiListeningIndex(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 indexBit, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(indexBit), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_MULTI_LISTENING, nullptr, nullptr, nullptr);
}

void sSound::setSeWorkArea(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 no, intptr val, bool isLink) {
    ControlParam param = {};
    param.uParam[0] = no;
    param.sParam[1] = val;
    setSeEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_WORK_AREA, nullptr, nullptr, nullptr);
}

void sSound::setSeExtractParam(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::SOUND_EXTRACT_PARAM param, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(param), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EXTRACT_PARAM, nullptr, nullptr, nullptr);
}

void sSound::setSeCenterVolume(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 centervol, bool isLink) {
    ControlParam param = {};
    param.uParam[0] = centervol;
    setSeEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_CENTERVOLUME, nullptr, nullptr, nullptr);
}

void sSound::setSePositionOffset(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& offset, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(offset)), isLink, ENTRY_COMMAND_CONTROL, 30u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeVolumeCurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 id, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&id), isLink, ENTRY_COMMAND_CONTROL, 31u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeEffectCurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 id, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&id), isLink, ENTRY_COMMAND_CONTROL, 32u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeDirectionalCurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 id, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&id), isLink, ENTRY_COMMAND_CONTROL, 33u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeEqIndex(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 index, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&index), isLink, ENTRY_COMMAND_CONTROL, 35u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setSeLFEVolumeRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink, u32 volMode) {
    f32 floatVol = volMode == 0 ? volume
        : (volume <= -96.0f ? 0.0f : powf(10.0f, volume / 20.0f));
    
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(floatVol),
        isLink, static_cast<ENTRY_COMMAND>(6), 0x29, nullptr, nullptr, nullptr);
}

void sSound::setSeLFEVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_LFE_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

void sSound::setSeLFECurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 index, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(index), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_LFECURVEID, nullptr, nullptr, nullptr);
}

s32 sSound::getSeFreeArea(rSoundRequest* pRequest, const u32 reqNo, const u32 freeAreaNo) {
    s32 retVal = 0;
    if (pRequest != nullptr) {
        rSoundRequest::Element* pElm = pRequest->getElement(reqNo);
        if (pElm != nullptr) {
            if (freeAreaNo < 8) {
                retVal = (pElm->mFreeArea00_07 >> (freeAreaNo * 4)) & 0xF;
            } else if (freeAreaNo < 12) {
                retVal = *(&pElm->mFreeArea08 + freeAreaNo - 8);
            } else if (freeAreaNo < 16) {
                retVal = *(&pElm->mFreeArea12 + freeAreaNo - 12);
            }
        }
    }
    return retVal;
}

void sSound::stopSe(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    ControlParam param = {};
    setSeEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_STOP, STOP_TYPE_NORMAL, nullptr, nullptr, nullptr);
}

void sSound::keyOffSe(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    ControlParam param = {};
    setSeEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_STOP, STOP_TYPE_KEYOFF, nullptr, nullptr, nullptr);
}

void sSound::stopSeCompel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    lock();
    mUpdateSection.lock();
    u32 rn = reqNo;
    for (u32 linkCount = 0; linkCount <= mSeLinkMax; linkCount++) {
        for (u32 i = 0; i < mSeVoiceNum; i++) {
            if (mSeVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pRequest), rn, thisId)) {
                mSeVoice[i].stop();
            }
        }
        rn = getSeLinkRequestNo(pRequest, rn);
        if (rn == 0xFFFFFFFFu || !isLink) {
            break;
        }
    }
    mUpdateSection.unlock();
    unlock();
}

u32 sSound::getSeStatus(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    if (pRequest == nullptr && reqNo == 0xFFFFFFFFu && thisId == 0xFFFFFFFFFFFFFFFFul) {
        return VOICE_STATUS_STOP;
    }
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        if (mSeVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pRequest), reqNo, thisId)) {
            return mSeVoice[i].getStatus();
        }
    }
    return VOICE_STATUS_STOP;
}

bool sSound::getSeIsLoop(rSoundRequest* pRequest, const u32 reqNo) {
    if (pRequest != nullptr) {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement != nullptr) {
            if (pElement->mpBank != nullptr) {
                const rSoundBank* pBank = pElement->mpBank;
                const rSoundBank::Program* pProg = pBank->findProgram(pElement->mProgramNo);
                if (pProg != nullptr) {
                    const u32 bankElementIndex = pProg->mpElements - pBank->getElement(0);
                    const rSoundBank::Element* pBankElement = pBank->getElement(bankElementIndex);
                    if (pBankElement->mpSource != nullptr) {
                        return pBankElement->mpSource->isLoop();
                    }
                }
            }
        }
    }
    return false;
}

void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    ControlParam param = {};
    setStreamEntry(pRequest, reqNo, thisId, param, false, ENTRY_COMMAND_REQUEST, 0u, cb, arg, nullptr);
}

void sSound::setStreamEntry(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId, sSound::ControlParam& param, bool isLink, sSound::ENTRY_COMMAND entryCommand, u32 entryType, sSound::CALLBACK_FUNC cb, void* arg, void* pNativeParam) {
    mStreamEntrySection.lock();
    StreamEntry* pEntry = mpStreamEntryWritePtr;
    StreamEntry* pNextEntry = pEntry + 1;
    if (pNextEntry - mpStreamEntry == static_cast<s32>(mStreamEntryNum)) {
        pNextEntry = mpStreamEntry;
    }
    if (pNextEntry == mpStreamEntryReadPtr) {
        mStreamEntrySection.unlock();
        return;
    }
    mpStreamEntryWritePtr = pNextEntry;
    mStreamEntrySection.unlock();
    pEntry->init();
    pEntry->setStreamRequest(pRequest);
    pEntry->mRequestId = reinterpret_cast<uintptr>(pRequest);
    pEntry->mReqNo = reqNo;
    pEntry->mThisId = thisId;
    pEntry->mEntryCommand = entryCommand;
    pEntry->mEntryType = entryType;
    pEntry->mParam = param;
    pEntry->mpCallbackFunc = cb;
    pEntry->mpCallbackArg = arg;
    pEntry->mIsLink = isLink;
    pEntry->mpNativeParam = pNativeParam;
}

void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, sSound::CALLBACK_FUNC cb, void* arg) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(position)), false, ENTRY_COMMAND_REQUEST, 1u, cb, arg, static_cast<void*>(nullptr));
}

void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, sSound::CALLBACK_FUNC cb, void* arg) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(position)), false, ENTRY_COMMAND_REQUEST, 1u, cb, arg, static_cast<void*>(nullptr));
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtQuaternion&>(quaternion)), true, ENTRY_COMMAND_CONTROL, 24u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const uCoord* pCoord, s32 jointNo, sSound::CALLBACK_FUNC cb, void* arg) {
    ControlParam param = {};
    if (pCoord != nullptr) {
        MtVector3 pos = pCoord->getWorldMatrix(jointNo).m[3];
        param.Position[0] = pos.x;
        param.Position[1] = pos.y;
        param.Position[2] = pos.z;
        param.pParam[3] = const_cast<uCoord*>(pCoord);
    }
    param.sParam[4] = jointNo;
    setStreamEntry(pRequest, reqNo, thisId, param, false, ENTRY_COMMAND_REQUEST, REQUEST_TYPE_PURSUE, cb, arg, nullptr);
}

void sSound::setStreamPosition(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(position)), isLink, ENTRY_COMMAND_CONTROL, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setStreamVolumeRatio(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, *reinterpret_cast<ControlParam*>(&volume), isLink, ENTRY_COMMAND_CONTROL, 4u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setStreamEffectVolumeRatio(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EFFECT_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

void sSound::setStreamFadeIn(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeInTime, f32 volume, f32 efcSend, f32 lfeSend, bool isLink, u32 volMode) {
    ControlParam param = {};
    param.uParam[0] = fadeInTime;
    if (volMode == 0) {
        param.fParam[1] = volume;
        param.fParam[2] = efcSend;
        param.fParam[3] = lfeSend;
    } else {
        param.fParam[1] = calcDecibel2Float(volume);
        param.fParam[2] = calcDecibel2Float(efcSend);
        param.fParam[3] = calcDecibel2Float(lfeSend);
    }
    setStreamEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_FADE, FADE_TYPE_FADEIN, nullptr, nullptr, nullptr);
}

void sSound::setStreamPitchRel(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(pitch),
        isLink, static_cast<ENTRY_COMMAND>(6), 11, nullptr, nullptr, nullptr);
}

void sSound::setStreamPlayPosition(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 playPositionSample, bool isLink) {
    ControlParam param = {};
    param.uParam[0] = playPositionSample;
    setStreamEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_PLAY_POSITION, nullptr, nullptr, nullptr);
}

void sSound::setStreamPositionOffset(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& offset, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(const_cast<MtVector3&>(offset)), isLink, ENTRY_COMMAND_CONTROL, 30u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr), static_cast<void*>(nullptr));
}

void sSound::setStreamLFEVolumeRatio(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_LFE_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

void sSound::stopStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    ControlParam param = {};
    setStreamEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_STOP, STOP_TYPE_NORMAL, nullptr, nullptr, nullptr);
}

void sSound::stopStreamCompel(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    lock();
    mUpdateSection.lock();
    u32 rn = reqNo;
    for (u32 linkCount = 0; linkCount <= mStreamLinkMax; linkCount++) {
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            if (mStreamVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pRequest), rn, thisId)) {
                mStreamVoice[i].stopCompel();
            }
        }
        rn = getStreamLinkRequestNo(pRequest, rn);
        if (rn == 0xFFFFFFFFu || !isLink) {
            break;
        }
    }
    mUpdateSection.unlock();
    unlock();
}

void sSound::fadeOutStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeOutTime, bool isLink) {
    ControlParam param = {};
    param.uParam[0] = fadeOutTime;
    setStreamEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_FADE, FADE_TYPE_FADEOUT, nullptr, nullptr, nullptr);
}

void sSound::pauseStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    ControlParam param = {};
    setStreamEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_PAUSE, 0xffffffffu, nullptr, nullptr, nullptr);
}

void sSound::resumeStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    ControlParam param = {};
    setStreamEntry(pRequest, reqNo, thisId, param, isLink, ENTRY_COMMAND_RESUME, 0xffffffffu, nullptr, nullptr, nullptr);
}

u32 sSound::getStreamStatus(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    if (pRequest == nullptr && reqNo == 0xFFFFFFFFu && thisId == 0xFFFFFFFFFFFFFFFFul) {
        return VOICE_STATUS_STOP;
    }
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        if (mStreamVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pRequest), reqNo, thisId)) {
            return mStreamVoice[i].getStatus();
        }
    }
    return VOICE_STATUS_STOP;
}

u32 sSound::getStreamCurrentPlayPosition(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    StreamVoice* pStreamVoice = getNewestStreamVoice(pRequest, reqNo, thisId);
    return pStreamVoice != nullptr ? pStreamVoice->mCurrentPlayPosition : 0;
}

void sSound::enumSeVoice(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, sSound::CALLBACK_FUNC cb, void* pDat) {
    cSystem::cAutoCriticalSection acs(this);
    mUpdateSection.lock();
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        if (mSeVoice[i].mStatus != VOICE_STATUS_STOP) {
            if (pRequest != nullptr) {
                if (mSeVoice[i].mpRequest != pRequest) {
                    continue;
                }
            }
            if (reqNo != 0xFFFFFFFFu) {
                if (mSeVoice[i].mReqNo != reqNo) {
                    continue;
                }
            }
            if (thisId != 0xFFFFFFFFFFFFFFFFul) {
                if (mSeVoice[i].mThisId != thisId) {
                    continue;
                }
            }
            SeVoiceAccessor va(&mSeVoice[i]);
            cb(va, pDat);
        }
    }
    mUpdateSection.unlock();
}

void sSound::enumStreamVoice(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId, sSound::CALLBACK_FUNC cb, void* pDat) {
    lock();
    mUpdateSection.lock();
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        if (mStreamVoice[i].mStatus != VOICE_STATUS_STOP) {
            if (pRequest != nullptr) {
                if (mStreamVoice[i].mpStreamRequest != pRequest) {
                    continue;
                }
            }
            if (reqNo != 0xffffffffu) {
                if (mStreamVoice[i].mReqNo != reqNo) {
                    continue;
                }
            }
            if (thisId != 0xfffffffffffffffful) {
                if (mStreamVoice[i].mThisId != thisId) {
                    continue;
                }
            }
            StreamVoiceAccessor va(&mStreamVoice[i]);
            cb(va, pDat);
        }
    }
    mUpdateSection.unlock();
    unlock();
}

void sSound::registerExtractPlayCallback(sSound::CALLBACK_FUNC pFunc, void* pArg, uintptr id) {
    if (scePthreadMutexLock(&mUpdateSection.mCSection) != 0) {
        abort();
    }
    mpExtractPlayCallback = pFunc;
    mpExtrackPlayCallbackArg = pArg;
    mExtrackPlayCallbackID = id;
    if (scePthreadMutexUnlock(&mUpdateSection.mCSection) != 0) {
        abort();
    }
}

void sSound::unregisterExtractPlayCallback(uintptr id) {
    if (scePthreadMutexLock(&mUpdateSection.mCSection) != 0) {
        abort();
    }
    if (id == mExtrackPlayCallbackID) {
        mpExtrackPlayCallbackArg = nullptr;
        mpExtractPlayCallback = nullptr;
        mExtrackPlayCallbackID = 0xFFFFFFFFFFFFFFFFul;
    }
    if (scePthreadMutexUnlock(&mUpdateSection.mCSection) != 0) {
        abort();
    }
}

void sSound::extractRequestSe(sSound::SeEntry* pEntry) {
    s32 reqNo = pEntry->mReqNo;
    s32 entryReqNo = reqNo;
    rSoundRequest* pRequest = pEntry->getRequest();
    SeEntryControlParam seEntryControlParam;
    if (pRequest == nullptr) {
        return;
    }
    getSeEntryControlParamEx(&seEntryControlParam, pEntry);
    u32 linkCount = 0;
    while (linkCount <= mSeLinkMax) {
        rSoundRequest::Element* pRequestElement = pRequest->getElement(reqNo);
        if (pRequestElement == nullptr) {
            return;
        }
        switch (pRequestElement->mCommand) {
        case 1:
            extractPlaySe(pEntry, pRequest, pRequestElement, entryReqNo, &seEntryControlParam);
            break;
        case 2:
            extractStopSe(pRequest, pRequestElement, pEntry->mThisId, STOP_TYPE_KEYOFF, seEntryControlParam);
            break;
        case 3: {
            uintptr thisId = pEntry->mThisId;
            u8 global = seEntryControlParam.mGlobalID != 0xff ? seEntryControlParam.mGlobalID : pRequestElement->mGlobal;
            s16 id1 = seEntryControlParam.mID_1 != -1 ? seEntryControlParam.mID_1 : pRequestElement->mID_1;
            s16 id2 = seEntryControlParam.mID_2 != -2 ? seEntryControlParam.mID_2 : pRequestElement->mID_2;
            s16 id3 = seEntryControlParam.mID_3 != -2 ? seEntryControlParam.mID_3 : pRequestElement->mID_3;
            for (u32 i = 0; i < mSeVoiceNum; i++) {
                if (mSeVoice[i].isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), global, id1, id2, id3, thisId)) {
                    mSeVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                }
            }
            break;
        }
        default:
            return;
        }
        s32 linkReqNo = pRequestElement->mLink;
        if (linkReqNo == -1 || linkReqNo == reqNo) {
            return;
        }
        if (!seEntryControlParam.mPriorityIsLink) {
            seEntryControlParam.mPriority = 0xff;
        }
        if (!seEntryControlParam.mPrioModeIsLink) {
            seEntryControlParam.mPrioMode = 0xff;
        }
        if (!seEntryControlParam.mExtractParamIsLink) {
            seEntryControlParam.mGlobalID = 0xff;
            seEntryControlParam.mID_1 = -1;
            seEntryControlParam.mID_2 = -2;
            seEntryControlParam.mID_3 = -2;
            seEntryControlParam.mBookingTimer = 0xffff;
            seEntryControlParam.mLimit = 0xff;
        }
        if (!seEntryControlParam.mProgramNoIsLink) {
            seEntryControlParam.mProgramNo = -1;
        }
        reqNo = linkReqNo;
        linkCount++;
    }
}

void sSound::getSeEntryControlParamEx(sSound::SeEntryControlParam* pSeEntryControlParam, sSound::SeEntry* pOriginalEntry) {
    SeEntry* pEndMarker = mpSeEntryEndMarker;
    SeEntry* pEntry = mpSeEntryReadPtr;
    while (pEntry != pEndMarker) {
        if (pEntry->mEntryCommand == ENTRY_COMMAND_CONTROL && pEntry->isControlKeyMatching(pOriginalEntry->mRequestId, pOriginalEntry->mReqNo, pOriginalEntry->mThisId)) {
            switch (pEntry->mEntryType) {
            case CONTROL_TYPE_PRIORITY:
                pSeEntryControlParam->mPriority = pEntry->mParam.uParam[0];
                pSeEntryControlParam->mPriorityIsLink = pEntry->mIsLink;
                break;
            case CONTROL_TYPE_PRIORITY_MODE:
                pSeEntryControlParam->mPrioMode = pEntry->mParam.uParam[0];
                pSeEntryControlParam->mPrioModeIsLink = pEntry->mIsLink;
                break;
            case CONTROL_TYPE_EXTRACT_PARAM:
                pSeEntryControlParam->mID_1 = pEntry->mParam.exParam.ID_1;
                pSeEntryControlParam->mID_2 = pEntry->mParam.exParam.ID_2;
                pSeEntryControlParam->mID_3 = pEntry->mParam.exParam.ID_3;
                if (pSeEntryControlParam->mID_1 < 0) {
                    pSeEntryControlParam->mID_1 = 0;
                } else if (pSeEntryControlParam->mID_1 > 255) {
                    pSeEntryControlParam->mID_1 = 255;
                }
                if (pSeEntryControlParam->mID_2 < -1) {
                    pSeEntryControlParam->mID_2 = -1;
                } else if (pSeEntryControlParam->mID_2 > 255) {
                    pSeEntryControlParam->mID_2 = 255;
                }
                if (pSeEntryControlParam->mID_3 < -1) {
                    pSeEntryControlParam->mID_3 = -1;
                } else if (pSeEntryControlParam->mID_3 > 255) {
                    pSeEntryControlParam->mID_3 = 255;
                }
                pSeEntryControlParam->mBookingTimer = pEntry->mParam.exParam.BookingTimer > 0x3FFF ? 0x3FFF : pEntry->mParam.exParam.BookingTimer;
                pSeEntryControlParam->mGlobalID = pEntry->mParam.exParam.GlobalID > 3 ? 3 : pEntry->mParam.exParam.GlobalID;
                pSeEntryControlParam->mLimit = pEntry->mParam.exParam.Limit;
                pSeEntryControlParam->mPriority = pEntry->mParam.exParam.Priority <= 127 ? pEntry->mParam.exParam.Priority : 127;
                pSeEntryControlParam->mPrioMode = pEntry->mParam.exParam.PriorityMode != 0 ? 1 : 0;
                pSeEntryControlParam->mExtractParamIsLink = pEntry->mIsLink;
                pSeEntryControlParam->mPriorityIsLink = pEntry->mIsLink;
                pSeEntryControlParam->mPrioModeIsLink = pEntry->mIsLink;
                break;
            case CONTROL_TYPE_SE_PROGRAM_NO:
                pSeEntryControlParam->mProgramNo = pEntry->mParam.sParam[0] >= -1 ? pEntry->mParam.sParam[0] : -1;
                pSeEntryControlParam->mProgramNoIsLink = pEntry->mIsLink;
                break;
            }
        }
        pEntry++;
        if (pEntry - mpSeEntry == static_cast<s32>(mSeEntryNum)) {
            pEntry = mpSeEntry;
        }
    }
}

void sSound::extractStopSe(rSoundRequest* pRequest, rSoundRequest::Element* pRequestElement, uintptr thisId, sSound::STOP_TYPE stopType, const sSound::SeEntryControlParam& SeEntryControlParam) {
    const u8 globalId = (SeEntryControlParam.mGlobalID == 0xff) ? pRequestElement->mGlobal : SeEntryControlParam.mGlobalID;
    const s16 id1 = (SeEntryControlParam.mID_1 == -1) ? pRequestElement->mID_1 : SeEntryControlParam.mID_1;
    const s16 id2 = (SeEntryControlParam.mID_2 == -2) ? pRequestElement->mID_2 : SeEntryControlParam.mID_2;
    const s16 id3 = (SeEntryControlParam.mID_3 == -2) ? pRequestElement->mID_3 : SeEntryControlParam.mID_3;
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        if (mSeVoice[i].isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), globalId, id1, id2, id3, thisId)) {
            if (stopType == STOP_TYPE_KEYOFF) {
                if (mSeVoice[i].mAmpReleaseTime != 0 && mSeVoice[i].mPlay) {
                    const rSoundBank::Element* pe = mSeVoice[i].mpBank ? mSeVoice[i].mpBank->getElement(mSeVoice[i].mElementIndex) : nullptr;
                    if (pe != nullptr && (pe->mAttribute & rSoundBank::AMP_ENVELOPE) == 0) {
                        mSeVoice[i].stop();
                    } else if (mSeVoice[i].mPlay && !mSeVoice[i].mKeyOff) {
                        mSeVoice[i].mKeyOff = 1;
                    }
                } else {
                    mSeVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                }
            } else if (stopType == STOP_TYPE_NORMAL) {
                mSeVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
            }
        }
    }
}

bool sSound::checkFlanging(const rSoundBank* pBank, u32 elem_index) const {
    const rSoundBank::Element* pelem = pBank->getElement(elem_index);
    if ((pelem->mAttribute & rSoundBank::FIXED_KEY) == 0) {
        return false;
    }
    
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        if (mSeVoice[i].mStatus != VOICE_STATUS_STOP && mSeVoice[i].mPlay) {
            if (mSeVoice[i].mpBank == pBank && mSeVoice[i].mElementIndex == elem_index) {
                if (mSeVoice[i].mFlangingTime + mSeVoice[i].mDelayTime > mUpdateTime - mSeVoice[i].mStartTime) {
                    return true;
                }
            }
        } else if (mSeVoice[i].mVoiceCommand == VOICE_COMMAND_REQUEST) {
            if (mSeVoice[i].mpBank == pBank && mSeVoice[i].mElementIndex == elem_index && mSeVoice[i].mFlangingTime > 0) {
                return true;
            }
        }
    }
    
    return false;
}

sSound::SeVoice* sSound::getAvailableSeVoice(u8 playPriority, u8 playPrioMode) {
    SeVoice* pSeVoice;
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        pSeVoice = &mSeVoice[i];
        if (pSeVoice->getStatus() == VOICE_STATUS_STOP && pSeVoice->mVoiceCommand == VOICE_COMMAND_INIT) {
            return pSeVoice;
        }
    }
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        pSeVoice = &mSeVoice[i];
        if (pSeVoice->mVoiceCommand == VOICE_COMMAND_STOP) {
            pSeVoice->stop();
            return pSeVoice;
        }
    }
    SeVoice* pLowSev = getLowPrioritySeVoice(nullptr, 1, -1, -1, -1, 0xFFFFFFFFFFFFFFFFul, true);
    if (pLowSev != nullptr) {
        if (pLowSev->mPriority < playPriority || (pLowSev->mPriority == playPriority && playPrioMode == 1)) {
            pLowSev->mVoiceCommand = VOICE_COMMAND_STOP;
            pLowSev->stop();
            return pLowSev;
        }
    }
    return nullptr;
}

sSound::SeVoice* sSound::getLowPrioritySeVoice(rSoundRequest* pRequest, u32 global, s32 ID_1, s32 ID_2, s32 ID_3, uintptr thisId, bool isRelease) {
    SeVoice* pLowPrioSeVoice = nullptr;
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        if (mSeVoice[i].isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), global, ID_1, ID_2, ID_3, thisId)) {
            if (!isRelease) {
                if (mSeVoice[i].mKeyOff || mSeVoice[i].mRelease) {
                    continue;
                }
            }
            if (pLowPrioSeVoice == nullptr) {
                pLowPrioSeVoice = &mSeVoice[i];
            } else {
                if (pLowPrioSeVoice->mPriority > mSeVoice[i].mPriority) {
                    pLowPrioSeVoice = &mSeVoice[i];
                } else if (pLowPrioSeVoice->mPriority == mSeVoice[i].mPriority) {
                    f32 lowPrioDist = 0.0f;
                    f32 voiceDist = 0.0f;
                    u32 lowLisNum = 0;
                    u32 voiceLisNum = 0;
                    size_t lowLisBit = pLowPrioSeVoice->mListeningIndexBit != 0 ? pLowPrioSeVoice->mListeningIndexBit : sSound::getInstance()->mActiveListeningIndexBit;
                    size_t voiceLisBit = mSeVoice[i].mListeningIndexBit != 0 ? mSeVoice[i].mListeningIndexBit : sSound::getInstance()->mActiveListeningIndexBit;
                    for (size_t j = 0; j < LISTENING_MAX; j++) {
                        if ((lowLisBit & (static_cast<size_t>(1) << j)) != 0) {
                            lowPrioDist += pLowPrioSeVoice->mDistance[j][0];
                            lowLisNum++;
                        }
                        if ((voiceLisBit & (static_cast<size_t>(1) << j)) != 0) {
                            voiceDist += mSeVoice[i].mDistance[j][0];
                            voiceLisNum++;
                        }
                    }
                    lowPrioDist /= lowLisNum;
                    voiceDist /= voiceLisNum;
                    if (voiceDist > lowPrioDist) {
                        pLowPrioSeVoice = &mSeVoice[i];
                    } else if (lowPrioDist == voiceDist) {
                        if (pLowPrioSeVoice->mRequestCount > mSeVoice[i].mRequestCount) {
                            pLowPrioSeVoice = &mSeVoice[i];
                        }
                    }
                }
            }
        }
    }
    return pLowPrioSeVoice;
}

void sSound::extractPlaySe(sSound::SeEntry* pEntry) {
    rSoundBank* pbank = pEntry->getBank();
    u32 prog_no = pEntry->mParam.uParam[2] & 0xffff;
    if (pbank->findProgram(prog_no) == nullptr) {
        return;
    }
    u32 elem_index = static_cast<u32>(pEntry->mParam.uParam[2] >> 16);
    const rSoundBank::Element* pelem = pbank->getElement(elem_index);
    if ((pelem->mAttribute2 & rSoundBank::BLANK) != 0) {
        return;
    }
    if (pelem->mpSource == nullptr) {
        if (pelem->mOscillator == rSoundBank::OT_WAVE) {
            return;
        }
    } else {
        if (pelem->mpSource->getLength() == 0) {
            return;
        }
    }
    u8 prio = static_cast<u8>(pEntry->mRequestId);
    sSound::SeVoice* pSeVoice = getAvailableSeVoice(prio, 1);
    if (pSeVoice == nullptr) {
        return;
    }
    pSeVoice->init();
    if (pSeVoice->mpBank == nullptr) {
        pSeVoice->mpBank = pbank;
        if (pbank != nullptr) {
            pbank->addRef();
        }
    }
    pSeVoice->mpSource = pelem->mpSource;
    if (pelem->mpSource != nullptr) {
        pelem->mpSource->addRef();
    }
    pSeVoice->mPan = static_cast<s32>((pEntry->mParam.uParam[3] >> 16) & 0xff);
    pSeVoice->mVolume = calcDecibel2Float(pEntry->mParam.fParam[0]);
    pSeVoice->mPitch = static_cast<s32>(pEntry->mParam.fParam[1]);
    pSeVoice->mReqNo = pEntry->mReqNo;
    pSeVoice->mThisId = pEntry->mThisId;
    pSeVoice->mChannelNum = (pelem->mpSource != nullptr) ? pelem->mpSource->getChannelNum() : 1;
    rSoundRequest* pRequest = pEntry->getRequest();
    if (pRequest != nullptr) {
        rSoundRequest::Element* pElement = pRequest->getElement(pEntry->mReqNo);
        if (pElement != nullptr) {
            pSeVoice->mVolumeCurveId = pElement->mVolumeCurveID;
            pSeVoice->mEffectCurveId = pElement->mEffectCurveID;
        }
    }
    pSeVoice->mPriority = prio;
    pSeVoice->mPrioMode = 1;
    pSeVoice->mVoiceCommand = sSound::VOICE_COMMAND_REQUEST;
    pSeVoice->mDelayTime = pelem->mDelayTime;
    uintptr ex = pEntry->mParam.uParam[3];
    pSeVoice->mCategory = static_cast<u32>((ex >> 24) & 0xf);
    pSeVoice->mMidi = static_cast<u32>((ex >> 28) & 1);
    pSeVoice->mVSurroundBypass = ((ex >> 24) & 0x10) ? 1 : 0;
    pSeVoice->mEffectNo = 3;
    pSeVoice->mpNativeParam = pEntry->mpNativeParam;
    const f32 vol = nSound::ZeroDecibelInAmplitude;
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < 8; j++) {
            pSeVoice->mIntersectVolume[i][j] = vol;
        }
    }
    u32 vel = static_cast<u32>(pEntry->mParam.uParam[3] & 0xff);
    u32 key = pEntry->mReqNo;
    pSeVoice->prepare(prog_no, elem_index, vel, key);
    if (pSeVoice->mpSource != nullptr) {
        sSound::VoiceAccessor va(pSeVoice);
        pSeVoice->mpSource->setupSource(&va);
    }
    if (mpExtractPlayCallback != nullptr) {
        sSound::SeVoiceAccessor va(pSeVoice);
        mpExtractPlayCallback(va, mpExtrackPlayCallbackArg);
    }
    mRequestCount++;
    pSeVoice->mRequestCount = mRequestCount;
    pSeVoice->updatePosition();
    pSeVoice->updateVolume();
}

bool sSound::extractPlaySeCallback(const rSoundBank::Element* pBankElement, void* p, const u32 count) {
    return mpInstance->executeExtractPlaySe(pBankElement, static_cast<SeExtractParam*>(p), count);
}

__attribute__((weak)) bool sSound::executeExtractPlaySe(const rSoundBank::Element* pBankElement, sSound::SeExtractParam* pParam, const u32 count) {
    DDON_STUB("sSound::executeExtractPlaySe")
    return {};
}

bool sSound::Voice::isRequestIdMatching(uintptr requestID, u32 global, s32 ID_1, s32 ID_2, s32 ID_3, uintptr thisId) {
    if ((mStatus != VOICE_STATUS_STOP && mVoiceCommand != VOICE_COMMAND_STOP) || (mStatus == VOICE_STATUS_STOP && (mVoiceCommand == VOICE_COMMAND_REQUEST || mVoiceCommand == VOICE_COMMAND_PREPARE))) {
        u32 check = 0;
        if (global != 0 && mGlobal != 0) {
            switch (global) {
            case 1:
                check += ((ID_1 == mID_1) || (ID_1 == -1));
                check += ((ID_2 == mID_2) || (ID_2 == -1));
                check += ((ID_3 == mID_3) || (ID_3 == -1));
                return check == 3;
            case 2:
                check += ((ID_1 == mID_1) || (ID_1 == -1));
                check += ((ID_2 == mID_2) || (ID_2 == -1));
                check += ((ID_3 == mID_3) || (ID_3 == -1));
                check += ((thisId == mThisId) || (thisId == 0xFFFFFFFFFFFFFFFFul));
                return check == 4;
            case 3:
                if (mGlobal == 3) {
                    check += ((requestID == mRequestId) || (requestID == 0));
                    check += ((ID_1 == mID_1) || (ID_1 == -1));
                    check += ((ID_2 == mID_2) || (ID_2 == -1));
                    check += ((ID_3 == mID_3) || (ID_3 == -1));
                    return check == 4;
                }
                break;
            }
        } else {
            check += ((requestID == mRequestId) || (requestID == 0));
            check += ((ID_1 == mID_1) || (ID_1 == -1));
            check += ((ID_2 == mID_2) || (ID_2 == -1));
            check += ((ID_3 == mID_3) || (ID_3 == -1));
            check += ((thisId == mThisId) || (thisId == 0xFFFFFFFFFFFFFFFFul));
            return check == 5;
        }
    }
    return false;
}

void sSound::setVoiceParam(sSound::Voice* pVoice, sSound::Entry* pEntry) {
    switch (pEntry->mEntryType) {
    case CONTROL_TYPE_POSITION:
        pVoice->mPosition.x = pEntry->mParam.Position[0];
        pVoice->mPosition.y = pEntry->mParam.Position[1];
        pVoice->mPosition.z = pEntry->mParam.Position[2];
        break;
    case CONTROL_TYPE_FADEIN:
        if (pVoice->mVoiceType == Voice::VOICE_TYPE_SE) {
            SeVoice* pSv = static_cast<SeVoice*>(pVoice);
            pSv->mAmpAttackTime = static_cast<u32>(pEntry->mParam.uParam[0]);
            pSv->mInvAmpAttackTime = pSv->mAmpAttackTime != 0 ? 1.0f / pSv->mAmpAttackTime : 1.0f;
            pSv->mAmpEnvelope = 0.0f;
        }
        break;
    case CONTROL_TYPE_VOLUME_ABS:
        pVoice->mVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_VOLUME_REL:
        pVoice->mVolume *= pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_VOLUME_RATIO:
        pVoice->mRatioVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_EFFECT_VOLUME_ABS:
        pVoice->mReverbSendLevel = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_EFFECT_VOLUME_REL:
        pVoice->mReverbSendLevel *= pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_EFFECT_VOLUME_RATIO:
        pVoice->mRatioEffectVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_PAN_ABS:
        pVoice->mPan = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_PAN_REL:
        pVoice->mPan += static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_PITCH_ABS:
        pVoice->mPitch = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_PITCH_REL:
        pVoice->mPitch += static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_LISTENING:
        pVoice->mListeningIndexBit = 1 << pEntry->mParam.uParam[0];
        break;
    case CONTROL_TYPE_MULTI_LISTENING:
        pVoice->mListeningIndexBit = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_UPDATE_VOLUME_ONCE:
        pVoice->mIsUpdateVolume = false;
        pVoice->mUpdateVolumeTrigger = true;
        break;
    case CONTROL_TYPE_WORK_AREA:
        if (pEntry->mParam.uParam[0] < 2) {
            pVoice->mWorkArea[pEntry->mParam.uParam[0]] = pEntry->mParam.sParam[1];
        }
        break;
    case CONTROL_TYPE_DELAYTIMER:
        if (pVoice->mStatus == VOICE_STATUS_STOP && !pVoice->mPlay && pVoice->mVoiceCommand != VOICE_COMMAND_PREPARE) {
            pVoice->mDelayTime = static_cast<u32>(pEntry->mParam.uParam[0]);
        }
        break;
    case CONTROL_TYPE_EXTERNAL_VOLUME:
        pVoice->mExternalVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_EXTERNAL_EFFECT_VOLUME:
        pVoice->mExternalEffectVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_PRIORITY:
        pVoice->mPriority = static_cast<u32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_PRIORITY_MODE:
        pVoice->mPrioMode = static_cast<u32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_EXTRACT_PARAM:
        break;
    case CONTROL_TYPE_CENTERVOLUME:
        pVoice->mCenterVolume = static_cast<u32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_SE_PROGRAM_NO:
        break;
    case CONTROL_TYPE_QUATERNION:
        pVoice->mQuaternion.x = pEntry->mParam.fParam[0];
        pVoice->mQuaternion.y = pEntry->mParam.fParam[1];
        pVoice->mQuaternion.z = pEntry->mParam.fParam[2];
        pVoice->mQuaternion.w = pEntry->mParam.fParam[3];
        break;
    case CONTROL_TYPE_COORD:
        pVoice->mpCoord = static_cast<uCoord*>(pEntry->mParam.pParam[0]);
        break;
    case CONTROL_TYPE_PLAY_POSITION:
        if (pVoice->mVoiceType == Voice::VOICE_TYPE_STREAM && pVoice->mStatus == VOICE_STATUS_STOP) {
            StreamVoice* pSv = static_cast<StreamVoice*>(pVoice);
            pSv->mStartPosition = static_cast<u32>(pEntry->mParam.uParam[0]);
            pSv->mCurrentPlayPosition = pSv->mStartPosition;
        }
        break;
    case CONTROL_TYPE_PLAY_MARKER:
        if (pVoice->mVoiceType == Voice::VOICE_TYPE_STREAM && pVoice->mStatus == VOICE_STATUS_STOP) {
            StreamVoice* pSv = static_cast<StreamVoice*>(pVoice);
            pSv->mMarkerValue = static_cast<u32>(pEntry->mParam.uParam[0]);
            pSv->mMarkerType = static_cast<u16>(pEntry->mParam.uParam[1]);
        }
        break;
    case CONTROL_TYPE_REVERB_SEND_ABS:
        pVoice->mReverbSendLevel = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_FILTER_FREQ_ABS:
        if (pVoice->mVoiceType == Voice::VOICE_TYPE_SE) {
            static_cast<SeVoice*>(pVoice)->mExternalFilterFreq = exp2f(pEntry->mParam.fParam[0]);
        }
        break;
    case CONTROL_TYPE_POSITION_OFFSET:
        memcpy(&pVoice->mPositionOffset, pEntry->mParam.Position, sizeof(pVoice->mPositionOffset));
        break;
    case CONTROL_TYPE_VOLUMECURVEID:
        pVoice->mVolumeCurveId = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_EFFECTCURVEID:
        pVoice->mEffectCurveId = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_DIRECTIONALCURVEID:
        pVoice->mDirectionalCurveId = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_EQ:
        if (pVoice->mStatus == VOICE_STATUS_STOP && !pVoice->mPlay) {
            pVoice->mEqNo = static_cast<s32>(pEntry->mParam.uParam[0]);
        }
        break;
    case CONTROL_TYPE_EFFECT:
        if (pVoice->mStatus == VOICE_STATUS_STOP && !pVoice->mPlay) {
            pVoice->mEffectNo = static_cast<u32>(pEntry->mParam.uParam[0]);
        }
        break;
    case CONTROL_TYPE_SET_VOLUME_ABS:
        pVoice->mVolume = pEntry->mParam.fParam[0];
        pVoice->mReverbSendLevel = pEntry->mParam.fParam[0];
        pVoice->mLFEVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_SET_VOLUME_REL:
        pVoice->mVolume *= pEntry->mParam.fParam[0];
        pVoice->mReverbSendLevel *= pEntry->mParam.fParam[0];
        pVoice->mLFEVolume *= pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_SET_VOLUME_RATIO:
        pVoice->mRatioVolume = pEntry->mParam.fParam[0];
        pVoice->mRatioEffectVolume = pEntry->mParam.fParam[0];
        pVoice->mRatioLFEVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_VSURROUND_BYPASS:
        if (!pVoice->mMidi && pVoice->mStatus == VOICE_STATUS_STOP && !pVoice->mPlay) {
            pVoice->mVSurroundBypass = static_cast<u32>(pEntry->mParam.uParam[0]);
        }
        break;
    case CONTROL_TYPE_LFE_VOLUME_ABS:
        pVoice->mLFEVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_LFE_VOLUME_REL:
        pVoice->mLFEVolume *= pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_LFE_VOLUME_RATIO:
        pVoice->mRatioLFEVolume = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_LFECURVEID:
        pVoice->mLFECurveId = static_cast<s32>(pEntry->mParam.uParam[0]);
        break;
    case CONTROL_TYPE_EQ_EFFECT:
        if (pVoice->mStatus == VOICE_STATUS_STOP) {
            pVoice->mEqEffectNo = static_cast<s32>(pEntry->mParam.uParam[0]);
        }
        break;
    case CONTROL_TYPE_DOPPLERSCALER:
        pVoice->mDopplerScaler = pEntry->mParam.fParam[0];
        break;
    case CONTROL_TYPE_INTERLEAVED_DATA_VOLUME:
        if (pEntry->mParam.uParam[0] < 8) {
            pVoice->mInterleavedDataVolume[pEntry->mParam.uParam[0]] = pEntry->mParam.fParam[1];
        }
        break;
    case CONTROL_TYPE_PICOLA_PITCHSHIFT:
        if (pVoice->mVoiceType == Voice::VOICE_TYPE_STREAM && pVoice->mStatus == VOICE_STATUS_STOP) {
            StreamVoice* pSv = static_cast<StreamVoice*>(pVoice);
            pSv->mPicolaPitchShiftCent = static_cast<s32>(pEntry->mParam.uParam[0]);
        }
        break;
    case CONTROL_TYPE_NAITVEPARAM:
        pVoice->mpNativeParam = pEntry->mpNativeParam;
        break;
    case CONTROL_TYPE_STREAM_SILENT_DETECT:
        if (pVoice->mVoiceType == Voice::VOICE_TYPE_STREAM && pVoice->mStatus == VOICE_STATUS_STOP) {
            StreamVoice* pSv = static_cast<StreamVoice*>(pVoice);
            pSv->mEnableSilentDetection = pEntry->mParam.uParam[0] == 1;
        }
        break;
    }
    if (pVoice->mReverbSendLevel > 1.9953f) {
        pVoice->mReverbSendLevel = 1.9953f;
    } else if (pVoice->mReverbSendLevel < 0.0f) {
        pVoice->mReverbSendLevel = 0.0f;
    }
    if (static_cast<f32>(static_cast<s32>(pVoice->mLFEVolume)) < 0.0f) {
        pVoice->mLFEVolume = 0.0f;
    } else if (pVoice->mLFEVolume > 1.9953f) {
        pVoice->mLFEVolume = 1.9953f;
    }
    if (pVoice->mListeningIndexBit >= 16) {
        pVoice->mListeningIndexBit = 0;
    }
    if (pVoice->mEqNo < 0 || pVoice->mEqNo >= 4) {
        pVoice->mEqNo = -1;
    }
    if (pVoice->mEqEffectNo < 0 || pVoice->mEqEffectNo >= 4) {
        pVoice->mEqEffectNo = -1;
    }
    if (pVoice->mEffectNo >= 4) {
        pVoice->mEffectNo = 0;
    }
    if (pVoice->mDopplerScaler < 0.0f) {
        pVoice->mDopplerScaler = 0.0f;
    } else if (pVoice->mDopplerScaler > 40.0f) {
        pVoice->mDopplerScaler = 40.0f;
    }
    if (pVoice->mPriority >= 128) {
        pVoice->mPriority = 127;
    }
    pVoice->mPrioMode = pVoice->mPrioMode != 0 ? 1 : 0;
    pVoice->mForceUpdate = true;
    if (pVoice->mCenterVolume > 100) {
        pVoice->mCenterVolume = 100;
    }
}

void sSound::extractStopSe(sSound::SeEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mSeVoiceNum; i++) {
            if (mSeVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getRequest()), reqNo, pEntry->mThisId)) {
                switch (pEntry->mEntryType) {
                    case STOP_TYPE_NORMAL:
                        mSeVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                        break;
                    case STOP_TYPE_KEYOFF_WITH_RELEASETIME:
                        mSeVoice[i].mAmpReleaseTime = static_cast<u32>(pEntry->mParam.uParam[0]);
                        mSeVoice[i].mInvAmpReleaseTime = (mSeVoice[i].mAmpReleaseTime != 0) ? (1.0f / static_cast<f32>(mSeVoice[i].mAmpReleaseTime)) : 1.0f;
                    case STOP_TYPE_KEYOFF:
                        if (mSeVoice[i].mAmpReleaseTime && mSeVoice[i].mPlay) {
                            mSeVoice[i].keyOff();
                        } else {
                            mSeVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                        }
                        break;
                }
            }
        }
        rSoundRequest::Element* pElement = (pEntry->getRequest() != nullptr) ? pEntry->getRequest()->getElement(reqNo) : nullptr;
        if (pElement == nullptr) {
            break;
        }
        reqNo = (pElement->mLink == reqNo) ? static_cast<u32>(-1) : static_cast<u32>(pElement->mLink);
        if (!pEntry->mIsLink || reqNo == static_cast<u32>(-1)) {
            break;
        }
        linkCount++;
    } while (linkCount <= mSeLinkMax);
}

void sSound::extractPauseSe(sSound::SeEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mSeVoiceNum; i++) {
            if (mSeVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getRequest()), reqNo, pEntry->mThisId)) {
                if (mSeVoice[i].mStatus == VOICE_STATUS_PLAY) {
                    mSeVoice[i].mVoiceCommand = VOICE_COMMAND_PAUSE;
                }
                mSeVoice[i].mPauseStatus |= PAUSE_STATUS_NORMAL;
            }
        }
        reqNo = getSeLinkRequestNo(pEntry->getRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mSeLinkMax);
}

void sSound::extractResumeSe(sSound::SeEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mSeVoiceNum; i++) {
            if (mSeVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getRequest()), reqNo, pEntry->mThisId)) {
                if (mSeVoice[i].mStatus == VOICE_STATUS_PAUSE) {
                    mSeVoice[i].mVoiceCommand = VOICE_COMMAND_RESUME;
                }
                mSeVoice[i].mPauseStatus &= ~static_cast<u32>(PAUSE_STATUS_NORMAL);
            }
        }
        reqNo = getSeLinkRequestNo(pEntry->getRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mSeLinkMax);
}

void sSound::extractControlSe(sSound::SeEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mSeVoiceNum; i++) {
            if (mSeVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getRequest()), reqNo, pEntry->mThisId)) {
                setVoiceParam(&mSeVoice[i], pEntry);
            }
        }
        reqNo = getSeLinkRequestNo(pEntry->getRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mSeLinkMax);
}

__attribute__((weak)) void sSound::extractRequestStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractRequestStream")
    /* stub */
}

void sSound::getStreamEntryControlParamEx(sSound::StreamEntryControlParam* pStreamEntryControlParam, sSound::StreamEntry* pOriginalEntry) {
    StreamEntry* pEndMarker = mpStreamEntryEndMarker;
    StreamEntry* pEntry = mpStreamEntryReadPtr;
    while (pEntry != pEndMarker) {
        if (pEntry->mEntryCommand == ENTRY_COMMAND_CONTROL && pEntry->isControlKeyMatching(pOriginalEntry->mRequestId, pOriginalEntry->mReqNo, pOriginalEntry->mThisId)) {
            switch (pEntry->mEntryType) {
            case CONTROL_TYPE_PRIORITY:
                pStreamEntryControlParam->mPriority = pEntry->mParam.uParam[0];
                pStreamEntryControlParam->mPriorityIsLink = pEntry->mIsLink;
                break;
            case CONTROL_TYPE_PRIORITY_MODE:
                pStreamEntryControlParam->mPrioMode = pEntry->mParam.uParam[0];
                pStreamEntryControlParam->mPrioModeIsLink = pEntry->mIsLink;
                break;
            case CONTROL_TYPE_EXTRACT_PARAM:
                pStreamEntryControlParam->mID_1 = pEntry->mParam.exParam.ID_1;
                pStreamEntryControlParam->mID_2 = pEntry->mParam.exParam.ID_2;
                pStreamEntryControlParam->mID_3 = pEntry->mParam.exParam.ID_3;
                if (pStreamEntryControlParam->mID_1 < 0) {
                    pStreamEntryControlParam->mID_1 = 0;
                } else if (pStreamEntryControlParam->mID_1 > 0xff) {
                    pStreamEntryControlParam->mID_1 = 0xff;
                }
                if (pStreamEntryControlParam->mID_2 < -1) {
                    pStreamEntryControlParam->mID_2 = -1;
                } else if (pStreamEntryControlParam->mID_2 > 0xff) {
                    pStreamEntryControlParam->mID_2 = 0xff;
                }
                if (pStreamEntryControlParam->mID_3 < -1) {
                    pStreamEntryControlParam->mID_3 = -1;
                } else if (pStreamEntryControlParam->mID_3 > 0xff) {
                    pStreamEntryControlParam->mID_3 = 0xff;
                }
                pStreamEntryControlParam->mBookingTimer = pEntry->mParam.exParam.BookingTimer > 0x3fff ? 0x3fff : pEntry->mParam.exParam.BookingTimer;
                pStreamEntryControlParam->mGlobalID = pEntry->mParam.exParam.GlobalID > 3 ? 3 : pEntry->mParam.exParam.GlobalID;
                pStreamEntryControlParam->mLimit = pEntry->mParam.exParam.Limit;
                pStreamEntryControlParam->mPriority = pEntry->mParam.exParam.Priority <= 0x7f ? pEntry->mParam.exParam.Priority : 0x7f;
                pStreamEntryControlParam->mPrioMode = pEntry->mParam.exParam.PriorityMode != 0 ? 1 : 0;
                pStreamEntryControlParam->mExtractParamIsLink = pEntry->mIsLink;
                pStreamEntryControlParam->mPriorityIsLink = pEntry->mIsLink;
                pStreamEntryControlParam->mPrioModeIsLink = pEntry->mIsLink;
                break;
            }
        }
        pEntry++;
        if (pEntry - mpStreamEntry == static_cast<s32>(mStreamEntryNum)) {
            pEntry = mpStreamEntry;
        }
    }
}

__attribute__((weak)) s32 sSound::extractPlayStream(sSound::StreamEntry* pEntry, rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, s32 entryReqNo, sSound::StreamEntryControlParam* pStreamEntryControlParam) {
    DDON_STUB("sSound::extractPlayStream")
    return {};
}

void sSound::extractStopStream(rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, uintptr thisId, sSound::STOP_TYPE stopType, const sSound::StreamEntryControlParam& StreamEntryControlParam) {
    const u8 globalId = StreamEntryControlParam.mGlobalID != 0xFF ? StreamEntryControlParam.mGlobalID : pRequestElement->mGlobal;
    const s16 id1 = StreamEntryControlParam.mID_1 != -1 ? StreamEntryControlParam.mID_1 : pRequestElement->mID_1;
    const s16 id2 = StreamEntryControlParam.mID_2 != -2 ? StreamEntryControlParam.mID_2 : pRequestElement->mID_2;
    const s16 id3 = StreamEntryControlParam.mID_3 != -2 ? StreamEntryControlParam.mID_3 : pRequestElement->mID_3;
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        if (mStreamVoice[i].isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), globalId, id1, id2, id3, thisId)) {
            if (stopType == STOP_TYPE_NORMAL) {
                if (pRequestElement->mTime != 0) {
                    if (mStreamVoice[i].mFadeStatus != StreamVoice::FADE_STATUS_FADEOUT) {
                        if (mStreamVoice[i].mPlay) {
                            mStreamVoice[i].mFadeStatus = StreamVoice::FADE_STATUS_FADEOUT;
                            mStreamVoice[i].mFadeTime = pRequestElement->mTime;
                            mStreamVoice[i].mFadeTargetVolume = 0.0f;
                            mStreamVoice[i].mFadeTargetEffectVolume = 0.0f;
                            mStreamVoice[i].mFadeTargetLFEVolume = 0.0f;
                            mStreamVoice[i].mFadeVolume = mStreamVoice[i].mVolume;
                            mStreamVoice[i].mFadeEffectVolume = mStreamVoice[i].mReverbSendLevel;
                            mStreamVoice[i].mFadeLFEVolume = mStreamVoice[i].mLFEVolume;
                            if (static_cast<f32>(mStreamVoice[i].mFadeTime) == 0.0f) {
                                mStreamVoice[i].mFadeVolumeRatio = -1.0f;
                                mStreamVoice[i].mFadeEffectVolumeRatio = -1.0f;
                                mStreamVoice[i].mFadeLFEVolumeRatio = -1.0f;
                            } else {
                                mStreamVoice[i].mFadeVolumeRatio = -(mStreamVoice[i].mFadeVolume / static_cast<f32>(mStreamVoice[i].mFadeTime));
                                mStreamVoice[i].mFadeEffectVolumeRatio = -(mStreamVoice[i].mFadeEffectVolume / static_cast<f32>(mStreamVoice[i].mFadeTime));
                                mStreamVoice[i].mFadeLFEVolumeRatio = -(mStreamVoice[i].mFadeLFEVolume / static_cast<f32>(mStreamVoice[i].mFadeTime));
                                if (mStreamVoice[i].mFadeVolumeRatio == 0.0f && mStreamVoice[i].mFadeEffectVolumeRatio == 0.0f && mStreamVoice[i].mFadeLFEVolumeRatio == 0.0f) {
                                    mStreamVoice[i].mFadeVolumeRatio = -1.0f;
                                    mStreamVoice[i].mFadeEffectVolumeRatio = -1.0f;
                                    mStreamVoice[i].mFadeLFEVolumeRatio = -1.0f;
                                }
                            }
                        } else {
                            mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                        }
                    }
                } else {
                    mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                }
            }
        }
    }
}

void sSound::extractResumeStream(rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, uintptr thisId, const sSound::StreamEntryControlParam& StreamEntryControlParam) {
    const u8 globalId = (StreamEntryControlParam.mGlobalID == 0xff) ? pRequestElement->mGlobal : StreamEntryControlParam.mGlobalID;
    const s16 id1 = (StreamEntryControlParam.mID_1 == -1) ? pRequestElement->mID_1 : StreamEntryControlParam.mID_1;
    const s16 id2 = (StreamEntryControlParam.mID_2 == -2) ? pRequestElement->mID_2 : StreamEntryControlParam.mID_2;
    const s16 id3 = (StreamEntryControlParam.mID_3 == -2) ? pRequestElement->mID_3 : StreamEntryControlParam.mID_3;
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        if (mStreamVoice[i].isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), globalId, id1, id2, id3, thisId)) {
            if (mStreamVoice[i].mStatus == VOICE_STATUS_PAUSE || mStreamVoice[i].mStatus == VOICE_STATUS_PREPARE) {
                mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_RESUME;
            } else if (mStreamVoice[i].mVoiceCommand == VOICE_COMMAND_PREPARE) {
                mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_REQUEST;
            }
            mStreamVoice[i].mPauseStatus &= ~PAUSE_STATUS_NORMAL;
            if (mStreamVoice[i].mIsPreparePause) {
                rSoundStreamRequest* pStr = mStreamVoice[i].mpStreamRequest;
                if (pStr != nullptr) {
                    rSoundStreamRequest::Element* pElm = pStr->getElement(mStreamVoice[i].mReqNo);
                    if (pElm != nullptr) {
                        if (pElm->mTime != 0) {
                            if (mStreamVoice[i].mFadeStatus != StreamVoice::FADE_STATUS_FADEOUT) {
                                const f32 vol = mStreamVoice[i].mVolume;
                                const f32 eff = mStreamVoice[i].mReverbSendLevel;
                                const f32 lfe = mStreamVoice[i].mLFEVolume;
                                mStreamVoice[i].mFadeStatus = StreamVoice::FADE_STATUS_FADEIN;
                                mStreamVoice[i].mFadeTime = pElm->mTime;
                                mStreamVoice[i].mFadeVolumeRatio = vol / static_cast<f32>(pElm->mTime);
                                mStreamVoice[i].mFadeEffectVolumeRatio = eff / static_cast<f32>(pElm->mTime);
                                mStreamVoice[i].mFadeLFEVolumeRatio = lfe / static_cast<f32>(pElm->mTime);
                                mStreamVoice[i].mFadeTargetVolume = vol;
                                mStreamVoice[i].mFadeTargetEffectVolume = eff;
                                mStreamVoice[i].mFadeTargetLFEVolume = lfe;
                                mStreamVoice[i].mVolume = 0.0f;
                                mStreamVoice[i].mReverbSendLevel = 0.0f;
                                mStreamVoice[i].mLFEVolume = 0.0f;
                                mStreamVoice[i].mFadeVolume = 0.0f;
                                mStreamVoice[i].mFadeEffectVolume = 0.0f;
                                mStreamVoice[i].mFadeLFEVolume = 0.0f;
                            }
                        }
                    }
                }
            }
        }
    }
}

void sSound::extractFadeStream(rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, uintptr thisId, u32 fadeType, const sSound::StreamEntryControlParam& StreamEntryControlParam) {
    const u8 globalId = StreamEntryControlParam.mGlobalID == 0xff ? pRequestElement->mGlobal : StreamEntryControlParam.mGlobalID;
    const s16 id1 = StreamEntryControlParam.mID_1 == -1 ? pRequestElement->mID_1 : StreamEntryControlParam.mID_1;
    const s16 id2 = StreamEntryControlParam.mID_2 == -2 ? pRequestElement->mID_2 : StreamEntryControlParam.mID_2;
    const s16 id3 = StreamEntryControlParam.mID_3 == -2 ? pRequestElement->mID_3 : StreamEntryControlParam.mID_3;
    for (u32 i = 0; i < mStreamVoiceNum; i++) {
        StreamVoice* pStreamVoice = &mStreamVoice[i];
        if (pStreamVoice->isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), globalId, id1, id2, id3, thisId)) {
            if (fadeType == rSoundStreamRequest::SOUND_COMMAND_STREAM_MOVE_VOL_RAT) {
                pStreamVoice->setFadeParam(fadeType, pRequestElement->mTime, pRequestElement->mVol, pRequestElement->mEffectSend, pRequestElement->mLFESend);
            } else {
                pStreamVoice->setFadeParam(fadeType, pRequestElement->mTime,
                    pRequestElement->mVol <= -96.0f ? 0.0f : powf(10.0f, pRequestElement->mVol / 20.0f),
                    pRequestElement->mEffectSend <= -96.0f ? 0.0f : powf(10.0f, pRequestElement->mEffectSend / 20.0f),
                    pRequestElement->mLFESend <= -96.0f ? 0.0f : powf(10.0f, pRequestElement->mLFESend / 20.0f));
            }
        }
    }
}

sSound::StreamVoice* sSound::getLowPriorityStreamVoice(rSoundStreamRequest* pRequest, u32 global, s32 ID_1, s32 ID_2, s32 ID_3, uintptr thisId, bool isRelease) {
    sSound::StreamVoice* pLowPrioStreamVoice = nullptr;
    for (u32 i = 0; i < mStreamVoiceNum; ++i) {
        if (!mStreamVoice[i].isRequestIdMatching(reinterpret_cast<uintptr>(pRequest), global, ID_1, ID_2, ID_3, thisId)) {
            continue;
        }
        if (!isRelease) {
            if (mStreamVoice[i].mIsRelease) {
                continue;
            }
        }
        if (pLowPrioStreamVoice == nullptr) {
            pLowPrioStreamVoice = &mStreamVoice[i];
        } else {
            if (pLowPrioStreamVoice->mPriority > mStreamVoice[i].mPriority) {
                pLowPrioStreamVoice = &mStreamVoice[i];
            } else if (pLowPrioStreamVoice->mPriority == mStreamVoice[i].mPriority) {
                f32 lowPrioDist = 0.0f;
                f32 voiceDist = 0.0f;
                u32 lowLisNum = 0;
                u32 voiceLisNum = 0;
                size_t lowLisBit = pLowPrioStreamVoice->mListeningIndexBit;
                if (lowLisBit == 0) {
                    lowLisBit = sSound::getInstance()->mActiveListeningIndexBit;
                }
                size_t voiceLisBit = mStreamVoice[i].mListeningIndexBit;
                if (voiceLisBit == 0) {
                    voiceLisBit = sSound::getInstance()->mActiveListeningIndexBit;
                }
                for (size_t j = 0; j < 4; ++j) {
                    if (lowLisBit & (static_cast<size_t>(1) << j)) {
                        lowPrioDist += pLowPrioStreamVoice->mDistance[j][0];
                        ++lowLisNum;
                    }
                    if (voiceLisBit & (static_cast<size_t>(1) << j)) {
                        voiceDist += mStreamVoice[i].mDistance[j][0];
                        ++voiceLisNum;
                    }
                }
                lowPrioDist /= static_cast<f32>(lowLisNum);
                voiceDist /= static_cast<f32>(voiceLisNum);
                if (voiceDist > lowPrioDist) {
                    pLowPrioStreamVoice = &mStreamVoice[i];
                } else if (lowPrioDist == voiceDist) {
                    if (pLowPrioStreamVoice->mRequestCount > mStreamVoice[i].mRequestCount) {
                        pLowPrioStreamVoice = &mStreamVoice[i];
                    }
                }
            }
        }
    }
    return pLowPrioStreamVoice;
}

void sSound::extractStopStream(sSound::StreamEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            if (mStreamVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getStreamRequest()), reqNo, pEntry->mThisId)) {
                if (pEntry->mEntryType == STOP_TYPE_NORMAL) {
                    mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_STOP;
                }
            }
        }
        reqNo = getStreamLinkRequestNo(pEntry->getStreamRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mStreamLinkMax);
}

void sSound::extractPauseStream(sSound::StreamEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            if (mStreamVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getStreamRequest()), reqNo, pEntry->mThisId)) {
                if (mStreamVoice[i].mStatus == VOICE_STATUS_PLAY) {
                    mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_PAUSE;
                }
                mStreamVoice[i].mPauseStatus |= PAUSE_STATUS_NORMAL;
            }
        }
        reqNo = getStreamLinkRequestNo(pEntry->getStreamRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mStreamLinkMax);
}

void sSound::extractResumeStream(sSound::StreamEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            if (mStreamVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getStreamRequest()), reqNo, pEntry->mThisId)) {
                if (mStreamVoice[i].mStatus == VOICE_STATUS_PAUSE || mStreamVoice[i].mStatus == VOICE_STATUS_PREPARE) {
                    mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_RESUME;
                } else if (mStreamVoice[i].mVoiceCommand == VOICE_COMMAND_PREPARE) {
                    mStreamVoice[i].mVoiceCommand = VOICE_COMMAND_REQUEST;
                }
                mStreamVoice[i].mPauseStatus &= ~static_cast<u32>(PAUSE_STATUS_NORMAL);
            }
        }
        reqNo = getStreamLinkRequestNo(pEntry->getStreamRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mStreamLinkMax);
}

void sSound::extractControlStream(sSound::StreamEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            if (mStreamVoice[i].isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->getStreamRequest()), reqNo, pEntry->mThisId)) {
                setVoiceParam(&mStreamVoice[i], pEntry);
            }
        }
        reqNo = getStreamLinkRequestNo(pEntry->getStreamRequest(), reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mStreamLinkMax);
}

void sSound::extractFadeStream(sSound::StreamEntry* pEntry) {
    u32 reqNo = pEntry->mReqNo;
    u32 fadeType = 0;
    switch (pEntry->mEntryType) {
    case FADE_TYPE_FADEIN:
        fadeType = rSoundStreamRequest::SOUND_COMMAND_STREAM_FADE_IN;
        break;
    case FADE_TYPE_MOVEVOL_ABS:
        fadeType = rSoundStreamRequest::SOUND_COMMAND_STREAM_MOVE_VOL_ABS;
        break;
    case FADE_TYPE_MOVEVOL_REL:
        fadeType = rSoundStreamRequest::SOUND_COMMAND_STREAM_MOVE_VOL_REL;
        break;
    case FADE_TYPE_MOVEVOL_RAT:
        fadeType = rSoundStreamRequest::SOUND_COMMAND_STREAM_MOVE_VOL_RAT;
        break;
    case FADE_TYPE_FADEOUT:
        fadeType = rSoundStreamRequest::SOUND_COMMAND_STREAM_FADE_OUT;
        break;
    default:
        return;
    }
    u32 linkCount = 0;
    do {
        for (u32 i = 0; i < mStreamVoiceNum; i++) {
            StreamVoice* pStreamVoice = &mStreamVoice[i];
            if (pStreamVoice->isRequestKeyMatching(reinterpret_cast<uintptr>(pEntry->mpStreamRequest), reqNo, pEntry->mThisId)) {
                pStreamVoice->setFadeParam(fadeType, pEntry->mParam.uParam[0], pEntry->mParam.fParam[1], pEntry->mParam.fParam[2], pEntry->mParam.fParam[3]);
            }
        }
        reqNo = getStreamLinkRequestNo(pEntry->mpStreamRequest, reqNo);
        if (!pEntry->mIsLink || reqNo == 0xFFFFFFFFu) {
            break;
        }
    } while (++linkCount <= mStreamLinkMax);
}

f32 sSound::getDistanceCurveVolume(sSound::DISTANCE_CURVE_TYPE curveType, u32 curveId, MtVector3& soundPosition, s32 listeningIndex, u32 volMode) {
    if (static_cast<u32>(listeningIndex) >= LISTENING_MAX) {
        return 0.0f;
    }
    Listening* pLn = &mListening[listeningIndex];
    f32 distance = (soundPosition - MtVector3(pLn->ListeningMatrix.m[3])).length();
    f32 curveVol = calculateSurroundCurveVolume(distance, curveType, curveId);
    return volMode != 0 ? calcFloat2Decibel(curveVol) : curveVol;
}

void sSound::setEncPath(MT_CHAR* pchar, sSound::ENC_SOUND_KIND encKind) {
}

bool sSound::getIsStreamSourcePackage() {
    return mIsStreamSourcePackage;
}

void sSound::executeSoundFrame() {
    mFrameCallbackSection.lock();
    for (u32 i = 0; i < 8; i++) {
        if (mpSoundFrameCallback[i].mpObject != nullptr) {
            (mpSoundFrameCallback[i].mpObject->*mpSoundFrameCallback[i].mpFunction)();
        }
    }
    mFrameCallbackSection.unlock();
    
    if (scePthreadMutexTrylock(&mUpdateSection.mCSection) == 0) {
        u32 cur_time = sceKernelGetProcessTime() / 1000;
        mPerfCount.mPerfTime.last_ticks = cur_time;
        mPerfCount.mPerfTime.app_d_ticks = cur_time - mPerfCount.mPerfTime.app_ticks;
        mPerfCount.mPerfTime.app_ticks = cur_time;
        mUpdateTime += mPerfCount.mPerfTime.app_d_ticks;
        mpNativeSystem->updateVoice();
        mUpdateFrame = mFrameCount;
        mUpdateSection.unlock();
    }
}

void sSound::SeVoice::executeCommand() {
    switch (mVoiceCommand) {
    case VOICE_COMMAND_REQUEST:
        play();
        break;
    case VOICE_COMMAND_STOP:
        stop();
        break;
    case VOICE_COMMAND_RESUME:
        if (mStatus == VOICE_STATUS_PAUSE) {
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->applyVolume();
                if (mpNativeVoice != nullptr) {
                    mpNativeVoice->applyPitch();
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->applyFilter();
                    }
                }
            }
            mStatus = VOICE_STATUS_PLAY;
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->resume();
            }
            // workaround
            MtPerformanceTimer t2(t2);
            t2.start();
            // workaround
            mStartTime += reinterpret_cast<const MtPerformanceTimer::PerfTime*>(
                reinterpret_cast<const unsigned char*>(&t2) + sizeof(MtObject))->app_ticks - mPauseStartTime;
        }
        break;
    case VOICE_COMMAND_PAUSE:
        if (mStatus == VOICE_STATUS_PLAY) {
            mStatus = VOICE_STATUS_PAUSE;
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->pause();
            }
            // workaround
            MtPerformanceTimer t1(t1);
            t1.start();
            // workaround
            mPauseStartTime = reinterpret_cast<const MtPerformanceTimer::PerfTime*>(
                reinterpret_cast<const unsigned char*>(&t1) + sizeof(MtObject))->app_ticks;
        }
        break;
    default:
        break;
    }
    mVoiceCommand = VOICE_COMMAND_INIT;
}

void sSound::StreamVoice::executeCommand() {
    VOICE_COMMAND voiceCommand = mVoiceCommand;
    mVoiceCommand = VOICE_COMMAND_INIT;
    switch (voiceCommand) {
    case VOICE_COMMAND_PREPARE:
        prepare();
        break;
    case VOICE_COMMAND_REQUEST:
        play();
        break;
    case VOICE_COMMAND_STOP:
        stop();
        break;
    case VOICE_COMMAND_PAUSE:
        pause();
        break;
    case VOICE_COMMAND_RESUME:
        resume();
        break;
    default:
        break;
    }
}

s32 sSound::findRandomHistory(const rSoundBank* pBank, u16 prog) const {
    const RandomHistory* phis;
    if (mpCurrentRandomHistory == &mRandomHistory[0]) {
        phis = &mRandomHistory[15];
    } else {
        phis = mpCurrentRandomHistory - 1;
    }
    while (phis != mpCurrentRandomHistory) {
        if (phis->mpBank == nullptr) {
            break;
        }
        if (phis->mpBank == pBank && phis->mProgramNumber == prog) {
            return phis->mElementIndex;
        }
        if (phis == &mRandomHistory[0]) {
            phis = &mRandomHistory[15];
        } else {
            phis--;
        }
    }
    return -1;
}

void sSound::removeRandomHistory(const rSoundBank* pBank, u16 prog) {
    for (u32 i = 0; i < 16; i++) {
        if (mRandomHistory[i].mpBank == pBank && mRandomHistory[i].mProgramNumber == prog) {
            mRandomHistory[i].mpBank = nullptr;
        }
    }
}

void sSound::requestExternalVoice(uintptr thisId, u32 bits) {
    mExtVoice.mExtVoiceCS.lock();
    if (mExtVoice.mStatus == VOICE_STATUS_STOP && mExtVoice.setup()) {
        mExtVoice.mThisId = thisId;
        switch (bits) {
        case 16:
        case 24:
        case 32:
            mExtVoice.mBitsPerSample = bits;
            break;
        }
    }
    mExtVoice.mExtVoiceCS.unlock();
}

bool sSound::isAvailableWriteExternalVoice(uintptr thisId, u32 threshold) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            bool t0 = mExtVoice.mpNativeVoice->isAvailableWrite(threshold);
            int t1 = scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return t0;
        } else {
            int t1 = scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection);
            if (t1 != 0) {
                abort();
            }
            return false;
        }
    } else {
        int t1 = scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection);
        if (t1 != 0) {
            abort();
        }
        return true;
    }
}

void sSound::setExternalVoiceChannelNum(uintptr thisId, u32 channel_num) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        mExtVoice.mChannelNum = channel_num;
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->setVoiceChannelNum(channel_num);
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::setExternalVoiceVolume(uintptr thisId, f32 volume, u32 volMode) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (volMode != 0) {
            if (-96.0f >= volume) {
                mExtVoice.mVolume = 0.0f;
            } else {
                mExtVoice.mVolume = powf(10.0f, volume / 20.0f);
            }
        } else {
            mExtVoice.mVolume = volume;
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::playExternalVoice(uintptr thisId) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->playExternal();
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::stopExternalVoice(uintptr thisId) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->stopExternal();
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::pauseExternalVoice(uintptr thisId) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->pauseExternal();
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::resumeExternalVoice(uintptr thisId) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->resumeExternal();
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::destroyExternalVoice(uintptr thisId) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->freeVoice();
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::writeExternalVoice(uintptr thisId, void* pbuf, u32 size) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->write(pbuf, size);
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::setExternalVoiceCategory(uintptr thisId, u32 category) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        mExtVoice.mCategory = category;
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

u32 sSound::VoiceAccessor::getChannelNum() const {
    return mpVoice->mChannelNum;
}

void sSound::VoiceAccessor::setVolumeRatio(f32 vol) {
    mpVoice->mRatioVolume = vol;
}

void sSound::VoiceAccessor::setEffectVolumeRatio(f32 vol) {
    mpVoice->mRatioEffectVolume = vol;
}

MtVector3 sSound::VoiceAccessor::getPosition() const {
    return mpVoice->mPosition;
}

s32 sSound::VoiceAccessor::getFreeArea(u32 no) const {
    if (no > 15) {
        return 0;
    }
    s32 retNo = 0;
    switch (mpVoice->mVoiceType) {
    case Voice::VOICE_TYPE_SE:
        retNo = sSound::getInstance()->getSeFreeArea(reinterpret_cast<rSoundRequest*>(mpVoice->mRequestId), mpVoice->mReqNo, no);
        break;
    case Voice::VOICE_TYPE_STREAM:
        retNo = sSound::getInstance()->getStreamFreeArea(reinterpret_cast<rSoundStreamRequest*>(mpVoice->mRequestId), mpVoice->mReqNo, no);
        break;
    default:
        break;
    }
    return retNo;
}

intptr sSound::VoiceAccessor::getWorkArea(u32 no) const {
    if (no <= 1u) {
        return mpVoice->mWorkArea[no];
    } else {
        return 0;
    }
}

void sSound::VoiceAccessor::setWorkArea(u32 no, intptr value) {
    if (no <= 1u) {
        mpVoice->mWorkArea[no] = value;
    }
}

void sSound::VoiceAccessor::setExternalVolume(f32 volume, u32 volMode) {
    if (volMode != 0) {
        if (-96.0f >= volume) {
            mpVoice->mExternalVolume = 0.0f;
        } else {
            float t0 = powf(10.0f, volume / 20.0f);
            mpVoice->mExternalVolume = t0;
        }
    } else {
        mpVoice->mExternalVolume = volume;
    }
}

void sSound::VoiceAccessor::setExternalEffectVolume(f32 volume, u32 volMode) {
    if (volMode != 0) {
        if (-96.0f >= volume) {
            mpVoice->mExternalEffectVolume = 0.0f;
        } else {
            float t0 = powf(10.0f, volume / 20.0f);
            mpVoice->mExternalEffectVolume = t0;
        }
    } else {
        mpVoice->mExternalEffectVolume = volume;
    }
}

bool sSound::VoiceAccessor::isSeVoice() const {
    return mpVoice->mVoiceType == sSound::Voice::VOICE_TYPE_SE;
}

bool sSound::VoiceAccessor::isStreamVoice() const {
    return mpVoice->mVoiceType == sSound::Voice::VOICE_TYPE_STREAM;
}

void sSound::VoiceAccessor::setEffectIndex(s32 index) {
    if (mpVoice->mStatus != sSound::VOICE_STATUS_STOP) {
        return;
    }
    mpVoice->mEffectNo = index;
}

void sSound::VoiceAccessor::setLFEVolumeRatio(f32 vol) {
    mpVoice->mRatioLFEVolume = vol;
}

void sSound::VoiceAccessor::setEqIndex(s32 index) {
    if (mpVoice->mStatus != sSound::VOICE_STATUS_STOP) {
        return;
    }
    mpVoice->mEqNo = index;
}

bool sSound::VoiceAccessor::doesHaveSpeakerSet() const {
    return mpVoice->mpSpeakerSet != nullptr;
}

MtVector3 sSound::VoiceAccessor::getWorldSpeakerPosition(u32 spk_num, s32 listeningIndex) const {
    rSoundSpeakerSetXml::SpeakerSet* pset = static_cast<rSoundSpeakerSetXml::SpeakerSet*>(mpVoice->mpSpeakerSet);
    MtVector3 pos = MtVector3::Zero;
    if (listeningIndex == -1) {
        size_t listeningIndexBit = mpVoice->mListeningIndexBit;
        if (listeningIndexBit == 0) {
            listeningIndexBit = sSound::getInstance()->mActiveListeningIndexBit;
        }
        u32 listeningNum = 0;
        for (size_t i = 0; i < 4; i++) {
            if (listeningIndexBit & (1ul << i)) {
                pos += mpVoice->mSpeakerPosition[i][spk_num];
                listeningNum++;
            }
        }
        if (listeningNum != 0) {
            pos.x /= listeningNum;
            pos.y /= listeningNum;
            pos.z /= listeningNum;
        }
    } else if (static_cast<size_t>(listeningIndex) < 4) {
        pos = mpVoice->mSpeakerPosition[listeningIndex][spk_num];
    } else {
        return pos;
    }
    if (pset->mCoordinate == rSoundSpeakerSetXml::C_LOCAL || pset->mCoordinate == rSoundSpeakerSetXml::C_FIXED_ORIENTATION) {
        if (mpVoice->mpCoord != nullptr) {
            pos = pos.transform(mpVoice->mpCoord->getWorldMatrix(mpVoice->mJointNo));
        }
    }
    return pos;
}

void sSound::VoiceAccessor::setIntersectVolume(f32 intersectVolume, s32 listeningIndex, u32 volMode) {
    f32 floatIntersectVol = volMode == 0 ? intersectVolume : calcDecibel2Float(intersectVolume);
    if (listeningIndex == -1) {
        size_t listeningIndexBit = mpVoice->mListeningIndexBit != 0 ? mpVoice->mListeningIndexBit : sSound::getInstance()->mActiveListeningIndexBit;
        for (size_t i = 0; i < 4; i++) {
            if (listeningIndexBit & (1 << i)) {
                mpVoice->mIntersectVolume[i][0] = floatIntersectVol;
            }
        }
    } else if (static_cast<u32>(listeningIndex) < 4) {
        mpVoice->mIntersectVolume[listeningIndex][0] = floatIntersectVol;
    }
}

f32 sSound::VoiceAccessor::getSpeakerIntersectVolume(u32 speakerIndex, s32 listeningIndex, u32 volMode) {
    f32 intersectVolume = 1.0f;
    if (speakerIndex < 8) {
        if (listeningIndex == -1) {
            size_t listeningIndexBit = mpVoice->mListeningIndexBit != 0 ? mpVoice->mListeningIndexBit : sSound::getInstance()->mActiveListeningIndexBit;
            for (size_t i = 0; i < 4; i++) {
                if (listeningIndexBit & (1 << i)) {
                    intersectVolume *= mpVoice->mIntersectVolume[i][speakerIndex];
                }
            }
        } else if (static_cast<u32>(listeningIndex) < 4) {
            intersectVolume = mpVoice->mIntersectVolume[listeningIndex][speakerIndex];
        }
    }
    return volMode == 0 ? intersectVolume : calcFloat2Decibel(intersectVolume);
}

void sSound::VoiceAccessor::setSpeakerIntersectVolume(f32 intersectVolume, u32 speakerIndex, s32 listeningIndex, u32 volMode) {
    f32 floatIntersectVol = volMode == 0 ? intersectVolume : calcDecibel2Float(intersectVolume);
    if (speakerIndex < 8) {
        if (listeningIndex == -1) {
            size_t listeningIndexBit = mpVoice->mListeningIndexBit != 0 ? mpVoice->mListeningIndexBit : sSound::getInstance()->mActiveListeningIndexBit;
            for (size_t i = 0; i < 4; i++) {
                if (listeningIndexBit & (1 << i)) {
                    mpVoice->mIntersectVolume[i][speakerIndex] = floatIntersectVol;
                }
            }
        } else if (static_cast<u32>(listeningIndex) < 4) {
            mpVoice->mIntersectVolume[listeningIndex][speakerIndex] = floatIntersectVol;
        }
    }
}

const rSoundRequest* sSound::SeVoiceAccessor::getRequest() const {
    return static_cast<sSound::SeVoice*>(mpVoice)->mpRequest;
}

sSound::AudioOutPort::~AudioOutPort() {
}

sSound::AudioOutThread::~AudioOutThread() {
}

void sSound::AudioOutThread::execute(void* pContext) {
    if (pContext == nullptr) {
        return;
    }
    sSound::AudioOut* pAudioOut = static_cast<sSound::AudioOut*>(pContext);
    while (!isRequestedTermination()) {
        pAudioOut->executeAudioOut();
    }
}

void sSound::AudioOut::executeAudioOut() {
    render();
    upDownMix();
    output();
    NativeSystem* t0 = (sSound::mpInstance)->mpNativeSystem;
    if (scePthreadMutexLock(&static_cast<sSound::NativeSystemPS4*>(t0)->mNGS2System.mAudioOut.mAudioOutProcessSection.mCSection) != 0) {
        abort();
    }
    if (scePthreadMutexUnlock(&static_cast<sSound::NativeSystemPS4*>(t0)->mNGS2System.mAudioOut.mAudioOutProcessSection.mCSection) != 0) {
        abort();
    }
    mBufferIndex = (~mBufferIndex) & 1u;
}

sSound::AudioOut::~AudioOut() {
}

bool sSound::AudioOut::init() {
    s32 result;
    result = ::sceAudioOutInit();
    if (result < 0) {
        return false;
    }
    mAudioOutPortMain.init(AUDIO_OUT_PORT_TYPE_MAIN, 0xFF, false);
    if (mBgmPortEnable) {
        mAudioOutPortBgm.init(AUDIO_OUT_PORT_TYPE_BGM, 0xFF, false);
    } else {
        ::sceSystemServiceDisableMusicPlayer();
    }
    if (mPadSpeakerPortNum != 0) {
        SceUserServiceLoginUserIdList userIdList;
        result = ::sceUserServiceGetLoginUserIdList(&userIdList);
        if (result < 0) {
            mPadSpeakerPortNum = 0;
        }
        u32 loginUserNum = 0;
        for (u32 i = 0; i < 4; i++) {
            if (userIdList.userId[i] == -1) {
                loginUserNum = i;
                break;
            }
        }
        if (mPadSpeakerPortNum > loginUserNum) {
            mPadSpeakerPortNum = loginUserNum;
        }
        for (u32 i = 0; i < mPadSpeakerPortNum; i++) {
            mAudioOutPortPadSpeaker[i].init(AUDIO_OUT_PORT_TYPE_PAD_SPEAKER, userIdList.userId[i], false);
        }
    }
    if (mRestrictedPortEnable) {
        mAudioOutPortRestricted.init(AUDIO_OUT_PORT_TYPE_MAIN, 0xFF, true);
    }
    mAudioOutThread.setPriority(AUDIO_OUT_THREAD_PRIORITY);
    mAudioOutThread.setProcessor(UPDATE_THREAD_AFFINITY_MASK);
    mAudioOutThread.resume();
    return true;
}

bool sSound::AudioOut::final() {
    mAudioOutThread.terminate();
    MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mAudioOutPortMain.mpBuffer));
    mAudioOutPortMain.mpBuffer = nullptr;
    if (mAudioOutPortMain.mPortHandle > -1) {
        sceAudioOutOutput(mAudioOutPortMain.mPortHandle, static_cast<const void*>(nullptr));
        sceAudioOutClose(mAudioOutPortMain.mPortHandle);
        mAudioOutPortMain.mPortHandle = 0;
    }
    if (mBgmPortEnable) {
        MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mAudioOutPortBgm.mpBuffer));
        mAudioOutPortBgm.mpBuffer = nullptr;
        if (mAudioOutPortBgm.mPortHandle > -1) {
            sceAudioOutOutput(mAudioOutPortBgm.mPortHandle, static_cast<const void*>(nullptr));
            sceAudioOutClose(mAudioOutPortBgm.mPortHandle);
            mAudioOutPortBgm.mPortHandle = 0;
        }
    } else {
        sceSystemServiceReenableMusicPlayer();
    }
    if (mPadSpeakerPortNum == 0) {
        if (mRestrictedPortEnable) {
            MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mAudioOutPortRestricted.mpBuffer));
            mAudioOutPortRestricted.mpBuffer = nullptr;
            if (mAudioOutPortRestricted.mPortHandle > -1) {
                sceAudioOutOutput(mAudioOutPortRestricted.mPortHandle, static_cast<const void*>(nullptr));
                sceAudioOutClose(mAudioOutPortRestricted.mPortHandle);
                mAudioOutPortRestricted.mPortHandle = 0;
            }
        }
        return true;
    }
    u32 i = 0;
    do {
        MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mAudioOutPortPadSpeaker[i].mpBuffer));
        mAudioOutPortPadSpeaker[i].mpBuffer = nullptr;
        if (mAudioOutPortPadSpeaker[i].mPortHandle > -1) {
            sceAudioOutOutput(mAudioOutPortPadSpeaker[i].mPortHandle, static_cast<const void*>(nullptr));
            sceAudioOutClose(mAudioOutPortPadSpeaker[i].mPortHandle);
            mAudioOutPortPadSpeaker[i].mPortHandle = 0;
        }
        i += 1u;
    } while (i < mPadSpeakerPortNum);
    if (mRestrictedPortEnable) {
        MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mAudioOutPortRestricted.mpBuffer));
        mAudioOutPortRestricted.mpBuffer = nullptr;
        if (mAudioOutPortRestricted.mPortHandle > -1) {
            sceAudioOutOutput(mAudioOutPortRestricted.mPortHandle, static_cast<const void*>(nullptr));
            sceAudioOutClose(mAudioOutPortRestricted.mPortHandle);
            mAudioOutPortRestricted.mPortHandle = 0;
        }
    }
    return true;
}

__attribute__((weak)) void sSound::AudioOut::render() {
    DDON_STUB("sSound::AudioOut::render")
    /* stub */
}

void sSound::AudioOut::upDownMix() {
    const u32 systemChannelNum = sSound::getInstance()->getSystemChannelNum();
    const u32 channelsProcess = sSound::getInstance()->mChannelsProcess;
    f32* pUpDownMixGains = sSound::getInstance()->mUpDownMixGains;
    f32* pBufferMain = mAudioOutPortMain.getBufferBlock(mBufferIndex);
    for (u32 i = 0; i < NUM_GRAIN_SAMPLES; i++) {
        nSound::upDownMix(channelsProcess, systemChannelNum, pUpDownMixGains, pBufferMain);
        pBufferMain += 8;
    }
    if (mBgmPortEnable) {
        f32* pBufferBgm = mAudioOutPortBgm.getBufferBlock(mBufferIndex);
        for (u32 i = 0; i < NUM_GRAIN_SAMPLES; i++) {
            nSound::upDownMix(channelsProcess, systemChannelNum, pUpDownMixGains, pBufferBgm);
            pBufferBgm += 8;
        }
    }
    if (mRestrictedPortEnable) {
        f32* pBufferRestricted = mAudioOutPortRestricted.getBufferBlock(mBufferIndex);
        for (u32 i = 0; i < NUM_GRAIN_SAMPLES; i++) {
            nSound::upDownMix(channelsProcess, systemChannelNum, pUpDownMixGains, pBufferRestricted);
            pBufferRestricted += 8;
        }
    }
}

void sSound::AudioOut::output() {
    if (mAudioOutPortMain.mpBuffer != nullptr) {
        sceAudioOutOutput(mAudioOutPortMain.mPortHandle, static_cast<const void*>(&mAudioOutPortMain.mpBuffer[(mBufferIndex * mAudioOutPortMain.mChannelNum) * 256u]));
    } else {
        sceAudioOutOutput(mAudioOutPortMain.mPortHandle, static_cast<const void*>(nullptr));
    }
    if (mBgmPortEnable) {
        if (mAudioOutPortBgm.mpBuffer != nullptr) {
            sceAudioOutOutput(mAudioOutPortBgm.mPortHandle, static_cast<const void*>(&mAudioOutPortBgm.mpBuffer[(mBufferIndex * mAudioOutPortBgm.mChannelNum) * 256u]));
        } else {
            sceAudioOutOutput(mAudioOutPortBgm.mPortHandle, static_cast<const void*>(nullptr));
        }
    }
    if (mPadSpeakerPortNum == 0) {
        if (mRestrictedPortEnable) {
            if (mAudioOutPortRestricted.mpBuffer != nullptr) {
                sceAudioOutOutput(mAudioOutPortRestricted.mPortHandle, static_cast<const void*>(&mAudioOutPortRestricted.mpBuffer[(mBufferIndex * mAudioOutPortRestricted.mChannelNum) * 256u]));
            } else {
                sceAudioOutOutput(mAudioOutPortRestricted.mPortHandle, static_cast<const void*>(nullptr));
            }
        }
        return;
    }
    u32 i = 0;
    do {
        if (mAudioOutPortPadSpeaker[i].mpBuffer != nullptr) {
            sceAudioOutOutput(mAudioOutPortPadSpeaker[i].mPortHandle, static_cast<const void*>(&mAudioOutPortPadSpeaker[i].mpBuffer[(mBufferIndex * mAudioOutPortPadSpeaker[i].mChannelNum) * 256u]));
        } else {
            sceAudioOutOutput(mAudioOutPortPadSpeaker[i].mPortHandle, static_cast<const void*>(nullptr));
        }
        i += 1u;
    } while (i < mPadSpeakerPortNum);
    if (mRestrictedPortEnable) {
        if (mAudioOutPortRestricted.mpBuffer != nullptr) {
            sceAudioOutOutput(mAudioOutPortRestricted.mPortHandle, static_cast<const void*>(&mAudioOutPortRestricted.mpBuffer[(mBufferIndex * mAudioOutPortRestricted.mChannelNum) * 256u]));
        } else {
            sceAudioOutOutput(mAudioOutPortRestricted.mPortHandle, static_cast<const void*>(nullptr));
        }
    }
}

void sSound::NGS2Voice::init() {
    mVoiceHandle = 0;
}

bool sSound::NGS2Voice::play() {
    SceNgs2VoiceEventParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 6;
    param.eventId = 0;
    const s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

bool sSound::NGS2Voice::stop() {
    SceNgs2VoiceEventParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 6;
    param.eventId = 1;
    const s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

bool sSound::NGS2Voice::pause() {
    SceNgs2VoiceEventParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 6;
    param.eventId = 4;
    const s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

bool sSound::NGS2Voice::resume() {
    SceNgs2VoiceEventParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 6;
    param.eventId = 5;
    const s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

bool sSound::NGS2Voice::patch(const SceNgs2Handle destHandle, const u32 port) {
    SceNgs2VoicePatchParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 5;
    param.port = port;
    param.destHandle = destHandle;
    param.destInputId = 0;
    s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

bool sSound::NGS2Voice::setPitch(const f32 pitch) {
    SceNgs2SamplerVoicePitchParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 0x10000005;
    param.ratio = pitch;
    param.reserved = 0;
    const s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

u32 sSound::NGS2Voice::getStateFlags() {
    u32 stateFlags = 0;
    sceNgs2VoiceGetStateFlags(mVoiceHandle, &stateFlags);
    return stateFlags;
}

sSound::NGS2VoiceSampler::~NGS2VoiceSampler() {
}

void sSound::NGS2VoiceSampler::init() {
    memset(static_cast<void*>(&mVoiceHandle), 0, 216ul);
}

s32 sSound::NGS2VoiceSampler::userFxHandlerByUserFunc(SceNgs2UserFxProcessContext* pContext) {
    const u32 samples = pContext->numGrainSamples;
    const u32 channels = pContext->numChannels;
    f32** ppData = pContext->aChannelData;
    NGS2VoiceSampler* pVoiceSampler = reinterpret_cast<NGS2VoiceSampler*>(pContext->userData0);
    void* pArg = reinterpret_cast<void*>(pContext->userData1);
    return pVoiceSampler->mpUserFxFunc(ppData, samples, channels, pArg);
}

s32 sSound::NGS2VoiceSampler::process(f32* * ppData, const u32 samples, const u32 channels, void* pArg) {
    return 0;
}

s32 sSound::NGS2VoiceSubmixer::userFxHandlerByProcessFunc(SceNgs2UserFxProcessContext* pContext) {
    const u32 samples = pContext->numGrainSamples;
    const u32 channels = pContext->numChannels;
    f32** ppData = pContext->aChannelData;
    NGS2VoiceSubmixer* pVoiceSubmixer = reinterpret_cast<NGS2VoiceSubmixer*>(pContext->userData0);
    void* pArg = reinterpret_cast<void*>(pContext->userData1);
    return pVoiceSubmixer->process(ppData, samples, channels, pArg);
}

sSound::NGS2VoiceReverb::~NGS2VoiceReverb() {
}

sSound::NGS2VoiceMastering::~NGS2VoiceMastering() {
}

bool sSound::NGS2VoiceMastering::setupVoice(const SceNgs2Handle voiceHandle) {
    mVoiceHandle = voiceHandle;
    SceNgs2MasteringVoiceSetupParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 0x30000000;
    param.numInputChannels = 8;
    param.flags = 0;
    const s32 result = ::sceNgs2VoiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

__attribute__((weak)) bool sSound::NGS2Rack::create(const SceNgs2RackOption* pRackOption) {
    DDON_STUB("sSound::NGS2Rack::create")
    return {};
}

s32 sSound::NGS2System::memAlloc(SceNgs2ContextBufferInfo* pInfo) {
    if (pInfo != nullptr) {
        void* t0 = MtMemoryAllocator::getAllocator(sSound::DTI)->memAlloc(pInfo->hostBufferSize, 16u);
        pInfo->hostBuffer = t0;
        return (t0 == nullptr) ? (-2142633460) : 0;
    } else {
        return -2142633460;
    }
}

s32 sSound::NGS2System::memFree(SceNgs2ContextBufferInfo* pInfo) {
    if (pInfo != nullptr) {
        MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(pInfo->hostBuffer);
    }
    return 0;
}

bool sSound::NGS2Rack::destroy() {
    return sceNgs2RackDestroy(mRackHandle, static_cast<SceNgs2ContextBufferInfo*>(nullptr)) > -1;
}

sSound::NGS2RackSampler::~NGS2RackSampler() {
}

sSound::NGS2RackSubmixer::~NGS2RackSubmixer() {
}

sSound::NGS2RackReverb::~NGS2RackReverb() {
}

sSound::NGS2RackMastering::~NGS2RackMastering() {
}

sSound::NGS2VoiceSubmixerEQ::~NGS2VoiceSubmixerEQ() {
}

s32 sSound::NGS2VoiceSubmixerEQ::process(f32* * pData, const u32 samples, const u32 channels, void* pArg) {
    if (mRefCount != 0) {
        if (mMultiBandEQ.isAnyEnable()) {
            if (cSoundMultiBandEQ::mEnableUnitTable[mMultiBandEQ.mUnitEnable] > -1) {
                mMultiBandEQ.computeSingleUnit(pData, samples, static_cast<u32>(cSoundMultiBandEQ::mEnableUnitTable[mMultiBandEQ.mUnitEnable]));
            } else {
                mMultiBandEQ.computeAllUnit(pData, samples);
            }
        }
    }
    return 0;
}

sSound::NGS2VoiceSubmixerCompLimitter::~NGS2VoiceSubmixerCompLimitter() {
    MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mpInterleaveBuffer));
    mpInterleaveBuffer = nullptr;
}

__attribute__((weak)) s32 sSound::NGS2VoiceSubmixerCompLimitter::process(f32* * pData, const u32 samples, const u32 channels, void* pArg) {
    DDON_STUB("sSound::NGS2VoiceSubmixerCompLimitter::process")
    return {};
}

sSound::NGS2VoiceSubmixerSilentDetectFilter::~NGS2VoiceSubmixerSilentDetectFilter() {
    MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(static_cast<void*>(mpMixBuffer));
}

s32 sSound::NGS2VoiceSubmixerSilentDetectFilter::process(f32* * ppData, const u32 samples, const u32 channels, void* pArg) {
    f32* t0 = mpMixBuffer;
    if (t0 != nullptr) {
        for (u32 t1 = 0; t1 < samples; t1++) {
            t0[t1] = 0.0f;
            for (u32 t2 = 0; t2 < channels; t2++) {
                t0[t1] += ppData[t2][t1];
            }
        }
    }
    mSilentDetectFilter.executeProcess(t0, samples, 1);
    return 0;
}

sSound::NGS2Routing::~NGS2Routing() {
}

bool sSound::NGS2Routing::init(const u32 outputPort) {
    // workaround
    extern const SceNgs2MasteringRackOption option __asm__("_ZZ31sceNgs2MasteringRackResetOptionP26SceNgs2MasteringRackOptionE6option") __attribute__((visibility("hidden")));
    SceNgs2MasteringRackOption masteringRackOption;
    masteringRackOption = option;
    snprintf(masteringRackOption.rackOption.name, sizeof(masteringRackOption.rackOption.name), "Master");
    mRackMastering.create(&masteringRackOption.rackOption);
    mVoiceMastering.setupVoice(mRackMastering.getVoiceHandle(0));
    mVoiceMastering.setOutputPort(outputPort);
    mVoiceMastering.play();
    return true;
}

bool sSound::NGS2Routing::final() {
    (&mRackMastering)->destroy();
    return true;
}

bool sSound::NGS2Routing::getReverbOutputChannel(const u32 reverbIndex, const u32 speakerIndex) {
    return false;
}

SceNgs2Handle sSound::NGS2Routing::getDstVoiceHandleDry(void* pParam) {
    return mVoiceMastering.mVoiceHandle;
}

SceNgs2Handle sSound::NGS2Routing::getDstVoiceHandleWet(void* pParam) {
    return 0;
}

sSound::NGS2RoutingNoEffect::~NGS2RoutingNoEffect() {
}

bool sSound::NGS2RoutingNoEffect::init(const u32 outputPort) {
    return NGS2Routing::init(outputPort);
}

bool sSound::NGS2RoutingNoEffect::final() {
    (&mRackMastering)->destroy();
    return true;
}

sSound::NGS2RoutingReverbEQ::NGS2RoutingReverbEQ() {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::NGS2RoutingReverbEQ")
    /* stub */
}

sSound::NGS2RoutingReverbEQ::~NGS2RoutingReverbEQ() {
}

bool sSound::NGS2RoutingReverbEQ::init(const u32 outputPort) {
    mReverbOutputLevel[0] = nSound::ZeroDecibelInAmplitude;
    mReverbOutputLevel[1] = nSound::ZeroDecibelInAmplitude;
    mReverbOutputLevel[2] = 0.0f;
    mReverbOutputLevel[3] = 0.0f;
    mReverbOutputLevel[4] = nSound::ZeroDecibelInAmplitude;
    mReverbOutputLevel[5] = nSound::ZeroDecibelInAmplitude;
    mReverbOutputLevel[6] = nSound::ZeroDecibelInAmplitude;
    mReverbOutputLevel[7] = nSound::ZeroDecibelInAmplitude;
    NGS2Routing::init(outputPort);
    setRouting();
    return true;
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::setRouting() {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::setRouting")
    /* stub */
}

bool sSound::NGS2RoutingReverbEQ::final() {
    (&mRackEQ)->destroy();
    (&mRackEQReverb)->destroy();
    (&mRackReverb)->destroy();
    (&mRackReverbSilentDetectFilter)->destroy();
    (&mRackMasterEQ)->destroy();
    (&mRackCompLimitter)->destroy();
    (&mRackMastering)->destroy();
    return true;
}

void sSound::NGS2RoutingReverbEQ::update() {
    if (mVoiceReverb[0].mRefCount == 0) {
        if (((&mVoiceReverb[0])->getStateFlags() & 2u) != 0) {
            if (mVoiceReverbSilentDetectFilter[0].mSilentDetectFilter.isSilent(mVoiceReverbSilentDetectFilter[0].mSilentThreshold)) {
                (&mVoiceReverb[0])->stop();
            }
        }
    }
    if (mVoiceReverb[1].mRefCount == 0) {
        if (((&mVoiceReverb[1])->getStateFlags() & 2u) != 0) {
            if (mVoiceReverbSilentDetectFilter[1].mSilentDetectFilter.isSilent(mVoiceReverbSilentDetectFilter[1].mSilentThreshold)) {
                (&mVoiceReverb[1])->stop();
            }
        }
    }
    if (mVoiceReverb[2].mRefCount == 0) {
        if (((&mVoiceReverb[2])->getStateFlags() & 2u) != 0) {
            if (mVoiceReverbSilentDetectFilter[2].mSilentDetectFilter.isSilent(mVoiceReverbSilentDetectFilter[2].mSilentThreshold)) {
                (&mVoiceReverb[2])->stop();
            }
        }
    }
    if (mVoiceReverb[3].mRefCount != 0) {
        return;
    }
    if (((&mVoiceReverb[3])->getStateFlags() & 2u) == 0) {
        return;
    }
    if (!mVoiceReverbSilentDetectFilter[3].mSilentDetectFilter.isSilent(mVoiceReverbSilentDetectFilter[3].mSilentThreshold)) {
        return;
    }
    (&mVoiceReverb[3])->stop();
}

void sSound::NGS2RoutingReverbEQ::getFX(void* pParam) {
    const u32 type = *static_cast<u32*>(pParam);
    switch (type) {
    case FX_REVERB: {
        REVERB_PARAMETER* param = static_cast<REVERB_PARAMETER*>(pParam);
        const u32 index = param->mIndex;
        SceNgs2ReverbI3DL2Param paramGet;
        mVoiceReverb[index].getReverbParamI3DL2(paramGet);
        param->mEnable = true;
        param->mOutputLevel = paramGet.wet;
        param->mReverbParameter.mRoom = paramGet.room;
        param->mReverbParameter.mRoomHF = paramGet.roomHF;
        param->mReverbParameter.mDecayTime = paramGet.decayTime;
        param->mReverbParameter.mDecayHFRatio = paramGet.decayHFRatio;
        param->mReverbParameter.mReflections = paramGet.reflections;
        param->mReverbParameter.mReflectionsDelay = paramGet.reflectionsDelay;
        param->mReverbParameter.mReverb = paramGet.reverb;
        param->mReverbParameter.mReverbDelay = paramGet.reverbDelay;
        param->mReverbParameter.mDiffusion = paramGet.diffusion;
        param->mReverbParameter.mDensity = paramGet.density;
        param->mReverbParameter.mHFReference = paramGet.HFReference;
        param->mReverbParameter.mEarlyReflectionScaler = 100.0f;
        param->mReverbParameter.mLFreference = 20000.0f;
        param->mReverbParameter.mRoomLF = -400.0f;
        break;
    }
    case FX_EQ: {
        EQ_PARAMETER* param = static_cast<EQ_PARAMETER*>(pParam);
        cSoundMultiBandEQ* pEQ = nullptr;
        switch (param->mCategory) {
        case EQC_CATEGORY0:
        case EQC_CATEGORY1:
        case EQC_CATEGORY2:
        case EQC_CATEGORY3:
            pEQ = mVoiceEQ[param->mCategory].getMultiBandEQ();
            break;
        case EQC_CATEGORY_R0:
        case EQC_CATEGORY_R1:
        case EQC_CATEGORY_R2:
        case EQC_CATEGORY_R3:
            pEQ = mVoiceEQReverb[0][param->mCategory - EQC_CATEGORY_R0].getMultiBandEQ();
            break;
        case EQC_MASTER:
            pEQ = mVoiceMasterEQ.getMultiBandEQ();
            break;
        default:
            return;
        }
        EQParameter* pEQParam = &param->mEQParameter;
        pEQParam->mEnable = pEQ->getEnable();
        pEQParam->mLowType = pEQ->getLowType();
        pEQParam->mHighType = pEQ->getHighType();
        pEQParam->mLowFreq = pEQ->getLowFreq();
        pEQParam->mLowGain = pEQ->getLowGain();
        pEQParam->mLowQ = pEQ->getLowQ();
        pEQParam->mMidLowFreq = pEQ->getMidLowFreq();
        pEQParam->mMidLowGain = pEQ->getMidLowGain();
        pEQParam->mMidLowQ = pEQ->getMidLowQ();
        pEQParam->mMidHighFreq = pEQ->getMidHighFreq();
        pEQParam->mMidHighGain = pEQ->getMidHighGain();
        pEQParam->mMidHighQ = pEQ->getMidHighQ();
        pEQParam->mHighFreq = pEQ->getHighFreq();
        pEQParam->mHighGain = pEQ->getHighGain();
        pEQParam->mHighQ = pEQ->getHighQ();
        break;
    }
    default:
        break;
    }
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::setFX(const void* pParam) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::setFX")
    /* stub */
}

void sSound::NGS2RoutingReverbEQ::addRef(const void* pParam) {
    if (pParam == nullptr) {
        return;
    }
    mRefCountSection.lock();
    const REFERENCE_COUNT_PARAM* pRefCount = static_cast<const REFERENCE_COUNT_PARAM*>(pParam);
    const s32 eqIndex = pRefCount->mEQIndex;
    const s32 reverbIndex = pRefCount->mReverbIndex;
    const s32 eqReverbIndex = pRefCount->mEQReverbIndex;
    mVoiceCompLimitter.addRef();
    mVoiceMasterEQ.addRef();
    const u32 stateFlag = mVoiceReverb[reverbIndex].getStateFlags();
    if ((stateFlag & (1 << 1)) == 0) {
        mVoiceReverb[reverbIndex].play();
    }
    mVoiceReverb[reverbIndex].addRef();
    if (eqIndex != -1) {
        mVoiceEQ[eqIndex].addRef();
    }
    if (eqReverbIndex != -1) {
        for (u32 i = 0; i < 4; i++) {
            mVoiceEQReverb[eqReverbIndex][i].addRef();
        }
    }
    mRefCountSection.unlock();
}

void sSound::NGS2RoutingReverbEQ::releaseRef(const void* pParam) {
    if (pParam == nullptr) {
        return;
    }
    mRefCountSection.lock();
    const REFERENCE_COUNT_PARAM* pRefCount = static_cast<const REFERENCE_COUNT_PARAM*>(pParam);
    const s32 eqIndex = pRefCount->mEQIndex;
    const s32 reverbIndex = pRefCount->mReverbIndex;
    const s32 eqReverbIndex = pRefCount->mEQReverbIndex;
    mVoiceCompLimitter.releaseRef();
    mVoiceMasterEQ.releaseRef();
    mVoiceReverb[reverbIndex].releaseRef();
    if (eqIndex != -1) {
        mVoiceEQ[eqIndex].releaseRef();
    }
    if (eqReverbIndex != -1) {
        for (u32 i = 0; i < 4; i++) {
            mVoiceEQReverb[eqReverbIndex][i].releaseRef();
        }
    }
    mRefCountSection.unlock();
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::setReverbOutputChannel(const u32 reverbIndex, const u32 speakerIndex, const bool b) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::setReverbOutputChannel")
    /* stub */
}

bool sSound::NGS2RoutingReverbEQ::getReverbOutputChannel(const u32 reverbIndex, const u32 speakerIndex) {
    return mReverbOutputLevel[speakerIndex] != 0.0f;
}

SceNgs2Handle sSound::NGS2RoutingReverbEQ::getDstVoiceHandleDry(void* pParam) {
    if (pParam != nullptr) {
        DST_PARAM_DRY* pParamDry = static_cast<DST_PARAM_DRY*>(pParam);
        if (pParamDry->mEQIndex != -1) {
            return mVoiceEQ[pParamDry->mEQIndex].mVoiceHandle;
        } else {
            return mVoiceMasterEQ.mVoiceHandle;
        }
    } else {
        return 0;
    }
}

SceNgs2Handle sSound::NGS2RoutingReverbEQ::getDstVoiceHandleWet(void* pParam) {
    const s32* t0 = static_cast<const s32*>(pParam);
    if (!t0) {
        return 0;
    }
    s32 t1 = t0[1];
    s32 t2 = t0[0];
    if (t1 == -1) {
        return mVoiceReverb[t2].mVoiceHandle;
    }
    return mVoiceEQReverb[t1][t2].mVoiceHandle;
}

sSound::NGS2System::~NGS2System() {
}

bool sSound::NGS2System::init(const sSound::NGS2System::ROUTING routingIndex) {
    // workaround
    extern const SceNgs2SystemOption defaultSystemOption __asm__("_ZZ24sceNgs2SystemResetOptionP19SceNgs2SystemOptionE6option") __attribute__((visibility("hidden")));
    extern const SceNgs2SamplerRackOption defaultSamplerOption __asm__("_ZZ29sceNgs2SamplerRackResetOptionP24SceNgs2SamplerRackOptionE6option") __attribute__((visibility("hidden")));
    extern s32 systemCreateWithAllocator(const SceNgs2SystemOption*, const SceNgs2BufferAllocator*, SceNgs2Handle*) __asm__("sceNgs2SystemCreateWithAllocator");
    s32 result = ::sceSysmoduleLoadModule(0xb);
    if (result < 0) {
        return false;
    }
    SceNgs2SystemOption systemOption;
    SceNgs2BufferAllocator bufferAllocator;
    systemOption = defaultSystemOption;
    systemOption.flags = 0x80000000;
    systemOption.maxGrainSamples = AudioOut::MAX_GRAIN_SAMPLES;
    systemOption.numGrainSamples = AudioOut::NUM_GRAIN_SAMPLES;
    systemOption.sampleRate = BASE_FREQUENCY;
    bufferAllocator.allocHandler = memAlloc;
    bufferAllocator.freeHandler = memFree;
    bufferAllocator.userData = 0;
    result = systemCreateWithAllocator(&systemOption, &bufferAllocator, &mSystemHandle);
    if (result < 0) {
        return false;
    }
    mAudioOut.init();
    setRouting(routingIndex);
    SceNgs2SamplerRackOption samplerOption;
    samplerOption = defaultSamplerOption;
    samplerOption.rackOption.maxMatrices = 2;
    snprintf(samplerOption.rackOption.name, sizeof(samplerOption.rackOption.name), "SeVoice");
    mRackSamplerSe.create(&samplerOption.rackOption);
    snprintf(samplerOption.rackOption.name, sizeof(samplerOption.rackOption.name), "StreamVoice");
    mRackSamplerStream.create(&samplerOption.rackOption);
    snprintf(samplerOption.rackOption.name, sizeof(samplerOption.rackOption.name), "ExternalVoice");
    mRackSamplerExternal.create(&samplerOption.rackOption);
    return true;
}

__attribute__((weak)) void sSound::NGS2System::setRouting(const u32 routingIndex) {
    DDON_STUB("sSound::NGS2System::setRouting")
    /* stub */
}

bool sSound::NGS2System::final() {
    (&mRackSamplerSe)->destroy();
    (&mRackSamplerStream)->destroy();
    (&mRackSamplerExternal)->destroy();
    if (mpNGS2RoutingMain != nullptr) {
        mpNGS2RoutingMain->final();
        if (mpNGS2RoutingMain != nullptr) {
            delete mpNGS2RoutingMain;
        }
        mpNGS2RoutingMain = nullptr;
    }
    if (mpNGS2RoutingBgm != nullptr) {
        mpNGS2RoutingBgm->final();
        if (mpNGS2RoutingBgm != nullptr) {
            delete mpNGS2RoutingBgm;
        }
        mpNGS2RoutingBgm = nullptr;
    }
    if (mpNGS2RoutingPadSpeaker[0] != nullptr) {
        delete mpNGS2RoutingPadSpeaker[0];
        mpNGS2RoutingPadSpeaker[0] = nullptr;
    }
    if (mpNGS2RoutingPadSpeaker[1] != nullptr) {
        delete mpNGS2RoutingPadSpeaker[1];
        mpNGS2RoutingPadSpeaker[1] = nullptr;
    }
    if (mpNGS2RoutingPadSpeaker[2] != nullptr) {
        delete mpNGS2RoutingPadSpeaker[2];
        mpNGS2RoutingPadSpeaker[2] = nullptr;
    }
    if (mpNGS2RoutingPadSpeaker[3] != nullptr) {
        delete mpNGS2RoutingPadSpeaker[3];
        mpNGS2RoutingPadSpeaker[3] = nullptr;
    }
    if (mpNGS2RoutingRestricted != nullptr) {
        mpNGS2RoutingRestricted->final();
        if (mpNGS2RoutingRestricted != nullptr) {
            delete mpNGS2RoutingRestricted;
        }
        mpNGS2RoutingRestricted = nullptr;
    }
    mAudioOut.final();
    bool b10_3;
    if (sceNgs2SystemDestroy(mSystemHandle, static_cast<SceNgs2ContextBufferInfo*>(nullptr)) <= -1) {
        b10_3 = false;
    } else {
        b10_3 = sceSysmoduleUnloadModule(static_cast<uint16_t>(11)) > -1;
    }
    return b10_3;
}

void sSound::NGS2System::update() {
    if (scePthreadMutexLock(&mRoutingSection.mCSection) == 0) {
        if (mpNGS2RoutingMain != nullptr) {
            mpNGS2RoutingMain->update();
        }
        if (mpNGS2RoutingBgm != nullptr) {
            mpNGS2RoutingBgm->update();
        }
        if (mpNGS2RoutingPadSpeaker[0] != nullptr) {
            mpNGS2RoutingPadSpeaker[0]->update();
        }
        if (mpNGS2RoutingPadSpeaker[1] != nullptr) {
            mpNGS2RoutingPadSpeaker[1]->update();
        }
        if (mpNGS2RoutingPadSpeaker[2] != nullptr) {
            mpNGS2RoutingPadSpeaker[2]->update();
        }
        if (mpNGS2RoutingPadSpeaker[3] != nullptr) {
            mpNGS2RoutingPadSpeaker[3]->update();
        }
        if (mpNGS2RoutingRestricted != nullptr) {
            mpNGS2RoutingRestricted->update();
        }
        if (scePthreadMutexUnlock(&mRoutingSection.mCSection) == 0) {
            return;
        }
    }
    abort();
}

void sSound::NativeSystemPS4::initAudio() {
    mNGS2System.init(mRoutingIndex);
    mSystemChannelNum = mNGS2System.getSystemChannels();
    sSound::getInstance()->mUpdateThread.setProcessor(MtThread::AffinityMaskCore4);
    sSound::getInstance()->mLoadThread.setProcessor(MtThread::AffinityMaskCore4);
}

void sSound::NativeSystemPS4::finalAudio() {
    mNGS2System.final();
}

void sSound::NativeSystemPS4::setUpdateThreadPriority() {
    (sSound::mpInstance)->mUpdateThread.MtThread::setPriority(640);
}

void sSound::NativeSystemPS4::setLoadThreadPriority() {
    (sSound::mpInstance)->mLoadThread.MtThread::setPriority(700);
}

void sSound::NativeSystemPS4::updateExecute() {
    sceKernelUsleep(mUpdateThreadInterval * 1000u);
    (sSound::mpInstance)->sSound::executeSoundFrame();
    mNGS2System.update();
}

void sSound::NativeSystemPS4::loadExecute() {
    sceKernelUsleep(50000u);
    sSound* v0_12 = sSound::mpInstance;
    StreamVoice* p0_3 = &v0_12->mStreamVoice[0];
    for (unsigned int i0_10 = 0; i0_10 <= 7u; p0_3 += 1, i0_10 += 1u) {
        if (scePthreadMutexLock(&p0_3->mStreamLoadSection.mCSection) != 0) {
            abort();
            return;
        }
        if (v0_12->mpNativeSystem->checkFileAccessEnable()) {
            p0_3->loadBuffer();
        }
        if (scePthreadMutexUnlock(&p0_3->mStreamLoadSection.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sSound::NativeSystemPS4::getFX(void* pParam) {
    if (mNGS2System.mpNGS2RoutingMain == nullptr) {
        return;
    }
    mNGS2System.mpNGS2RoutingMain->getFX(pParam);
}

void sSound::NativeSystemPS4::setFX(const void* pParam) {
    if (mNGS2System.mpNGS2RoutingMain != nullptr) {
        mNGS2System.mpNGS2RoutingMain->setFX(pParam);
    }
    if (mNGS2System.mAudioOut.mBgmPortEnable) {
        if (mNGS2System.mpNGS2RoutingBgm != nullptr) {
            mNGS2System.mpNGS2RoutingBgm->setFX(pParam);
        }
    }
    if (mNGS2System.mAudioOut.mPadSpeakerPortNum != 0) {
        u32 v0_0 = mNGS2System.mAudioOut.mPadSpeakerPortNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNGS2System.mpNGS2RoutingPadSpeaker[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                mNGS2System.mpNGS2RoutingPadSpeaker[i0_3]->setFX(pParam);
                v1_0 = mNGS2System.mAudioOut.mPadSpeakerPortNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNGS2System.mAudioOut.mRestrictedPortEnable) {
        if (mNGS2System.mpNGS2RoutingRestricted != nullptr) {
            mNGS2System.mpNGS2RoutingRestricted->setFX(pParam);
        }
    }
}

void sSound::NativeSystemPS4::setReverbOutputChannel(u32 reverbIndex, u32 speakerIndex, bool b) {
    if (mNGS2System.mpNGS2RoutingMain != nullptr) {
        mNGS2System.mpNGS2RoutingMain->setReverbOutputChannel(reverbIndex, speakerIndex, b);
    }
    if (mNGS2System.mAudioOut.mBgmPortEnable) {
        if (mNGS2System.mpNGS2RoutingBgm != nullptr) {
            mNGS2System.mpNGS2RoutingBgm->setReverbOutputChannel(reverbIndex, speakerIndex, b);
        }
    }
    if (mNGS2System.mAudioOut.mPadSpeakerPortNum != 0) {
        u32 v0_0 = mNGS2System.mAudioOut.mPadSpeakerPortNum;
        unsigned int i0_7 = 0;
        u32 v1_0;
        for (;;) {
            if (mNGS2System.mpNGS2RoutingPadSpeaker[i0_7] == nullptr) {
                v1_0 = v0_0;
            } else {
                mNGS2System.mpNGS2RoutingPadSpeaker[i0_7]->setReverbOutputChannel(reverbIndex, speakerIndex, b);
                v1_0 = mNGS2System.mAudioOut.mPadSpeakerPortNum;
            }
            if ((i0_7 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_7 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNGS2System.mAudioOut.mRestrictedPortEnable) {
        if (mNGS2System.mpNGS2RoutingRestricted != nullptr) {
            mNGS2System.mpNGS2RoutingRestricted->setReverbOutputChannel(reverbIndex, speakerIndex, b);
        }
    }
}

bool sSound::NativeSystemPS4::getReverbOutputChannel(u32 reverbIndex, u32 speakerIndex) {
    if (mNGS2System.mpNGS2RoutingMain != nullptr) {
        return mNGS2System.mpNGS2RoutingMain->getReverbOutputChannel(reverbIndex, speakerIndex);
    } else {
        return false;
    }
}

void sSound::NativeSystemPS4::setRouting(const u32 routing) {
    sSound::getInstance()->mUpdateSection.lock();
    for (size_t i = 0; i < SE_VOICE_MAX; i++) {
        sSound::getInstance()->mSeVoice[i].stop();
    }
    for (size_t i = 0; i < STREAM_VOICE_MAX; i++) {
        sSound::getInstance()->mStreamVoice[i].stopCompel();
    }
    sSound::getInstance()->mUpdateSection.unlock();
    sSound::getInstance()->clearSeEntry();
    sSound::getInstance()->clearStreamEntry();
    mNGS2System.setRouting(routing);
}

u32 sSound::NativeSystemPS4::getRouting() const {
    return static_cast<u32>(mNGS2System.mRoutingIndex);
}

u16 sSound::NativeSystemPS4::getPlatform() {
    return 512;
}

f32 sSound::NativeSystemPS4::getStreamSilentDecectionThreshold() {
    if (mSilentDetectThreshold == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mSilentDetectThreshold, 1);
    }
}

void sSound::NativeSystemPS4::setStreamSilentDecectionThreshold(f32 dB) {
    if (-96.0f >= dB) {
        mSilentDetectThreshold = 0.0f;
    } else {
        mSilentDetectThreshold = powf(10.0f, dB / 20.0f);
    }
}

void sSound::NativeSystemPS4::ReverbResourceWorkPS4::init() {
    mFadeReverbParam.mEffectType = 0;
    mFadeReverbParam.mEnable = false;
    mFadeReverbParam.mIndex = 0;
    mFadeReverbParam.mOutputLevel = 1.0f;
    mFadeReverbParam.mReverbParameter.mRoom = -10000;
    mFadeReverbParam.mReverbParameter.mRoomHF = 0;
    mFadeReverbParam.mReverbParameter.mDecayTime = 1.0f;
    mFadeReverbParam.mReverbParameter.mDecayHFRatio = 0.5f;
    mFadeReverbParam.mReverbParameter.mReflections = -10000;
    mFadeReverbParam.mReverbParameter.mReflectionsDelay = 0.02f;
    mFadeReverbParam.mReverbParameter.mReverb = -10000;
    mFadeReverbParam.mReverbParameter.mReverbDelay = 0.04f;
    mFadeReverbParam.mReverbParameter.mDiffusion = 100.0f;
    mFadeReverbParam.mReverbParameter.mDensity = 100.0f;
    mFadeReverbParam.mReverbParameter.mHFReference = 5000.0f;
    mFadeReverbParam.mReverbParameter.mLFreference = 20000.0f;
    mFadeReverbParam.mReverbParameter.mRoomLF = -400.0f;
    mReverbParameterOrg.mRoom = -10000;
    mReverbParameterOrg.mRoomHF = 0;
    mReverbParameterOrg.mDecayTime = 1.0f;
    mReverbParameterOrg.mDecayHFRatio = 0.5f;
    mReverbParameterOrg.mReflections = -10000;
    mReverbParameterOrg.mReflectionsDelay = 0.02f;
    mReverbParameterOrg.mReverb = -10000;
    mReverbParameterOrg.mReverbDelay = 0.04f;
    mReverbParameterOrg.mDiffusion = 100.0f;
    mReverbParameterOrg.mDensity = 100.0f;
    mReverbParameterOrg.mHFReference = 5000.0f;
    mReverbParameterOrg.mEarlyReflectionScaler = 100.0f;
    mReverbParameterOrg.mLFreference = 20000.0f;
    mReverbParameterOrg.mRoomLF = -400.0f;
    mReverbParameterWork.mRoom = -10000.0f;
    mReverbParameterWork.mRoomHF = 0.0f;
    mReverbParameterWork.mDecayTime = 1.0f;
    mReverbParameterWork.mDecayHFRatio = 0.5f;
    mReverbParameterWork.mReflections = -10000.0f;
    mReverbParameterWork.mReflectionsDelay = 0.02f;
    mReverbParameterWork.mReverb = -10000.0f;
    mReverbParameterWork.mReverbDelay = 0.04f;
    mReverbParameterWork.mDiffusion = 100.0f;
    mReverbParameterWork.mDensity = 100.0f;
    mReverbParameterWork.mHFReference = 5000.0f;
    mReverbParameterWork.mEarlyReflectionScaler = 100.0f;
    mReverbParameterWork.mLFreference = 20000.0f;
    mReverbParameterWork.mRoomLF = -400.0f;
    mReverbParamSet.mEffectType = 0;
    mReverbParamSet.mEnable = false;
    mReverbParamSet.mIndex = 0;
    mReverbParamSet.mOutputLevel = 1.0f;
    mReverbParamSet.mReverbParameter.mRoom = -10000;
    mReverbParamSet.mReverbParameter.mRoomHF = 0;
    mReverbParamSet.mReverbParameter.mDecayTime = 1.0f;
    mReverbParamSet.mReverbParameter.mDecayHFRatio = 0.5f;
    mReverbParamSet.mReverbParameter.mReflections = -10000;
    mReverbParamSet.mReverbParameter.mReflectionsDelay = 0.02f;
    mReverbParamSet.mReverbParameter.mReverb = -10000;
    mReverbParamSet.mReverbParameter.mReverbDelay = 0.04f;
    mReverbParamSet.mReverbParameter.mDiffusion = 100.0f;
    mReverbParamSet.mReverbParameter.mDensity = 100.0f;
    mReverbParamSet.mReverbParameter.mHFReference = 5000.0f;
    mFadeReverbParam.mReverbParameter.mEarlyReflectionScaler = 100.0f;
    mReverbParamSet.mReverbParameter.mLFreference = 20000.0f;
    mReverbParamSet.mReverbParameter.mRoomLF = -400.0f;
    mIsParamSet = false;
}

void sSound::NativeSystemPS4::ReverbResourceWorkPS4::move(rSoundReverb* pReverb) {
    if (pReverb == nullptr) {
        return;
    }
    switch (mFadeStatus) {
    case FADE_STATUS_START:
        mFadeStatus = FADE_STATUS_MOVE;
        mFadeElapsedTime = 0.0f;
        if (mFadeTime > 0.0f) {
            rSoundReverb::cSoundReverbData* pRevData = pReverb->getReverbDataFromId(mId);
            if (pRevData == nullptr) {
                init();
                break;
            }
            mFadeReverbParam.mEffectType = 0;
            mFadeReverbParam.mIndex = mEffectIndex;
            sSound::getInstance()->mpNativeSystem->getFX(&mFadeReverbParam);
            mReverbParameterOrg = mFadeReverbParam.mReverbParameter;
            mOutputLevelOrg = mFadeReverbParam.mOutputLevel;
            mOutputLevelWork = (pRevData->getOutputLevelRatio() - mOutputLevelOrg) / mFadeTime;
            sSound::ReverbParameter* pRevParam = pRevData->getReverbData();
            mReverbParameterWork.mRoom = (pRevParam->mRoom - mFadeReverbParam.mReverbParameter.mRoom) / mFadeTime;
            mReverbParameterWork.mRoomHF = (pRevParam->mRoomHF - mFadeReverbParam.mReverbParameter.mRoomHF) / mFadeTime;
            mReverbParameterWork.mDecayTime = (pRevParam->mDecayTime - mFadeReverbParam.mReverbParameter.mDecayTime) / mFadeTime;
            mReverbParameterWork.mDecayHFRatio = (pRevParam->mDecayHFRatio - mFadeReverbParam.mReverbParameter.mDecayHFRatio) / mFadeTime;
            mReverbParameterWork.mReflections = (pRevParam->mReflections - mFadeReverbParam.mReverbParameter.mReflections) / mFadeTime;
            mReverbParameterWork.mReflectionsDelay = (pRevParam->mReflectionsDelay - mFadeReverbParam.mReverbParameter.mReflectionsDelay) / mFadeTime;
            mReverbParameterWork.mReverb = (pRevParam->mReverb - mFadeReverbParam.mReverbParameter.mReverb) / mFadeTime;
            mReverbParameterWork.mReverbDelay = (pRevParam->mReverbDelay - mFadeReverbParam.mReverbParameter.mReverbDelay) / mFadeTime;
            mReverbParameterWork.mDiffusion = (pRevParam->mDiffusion - mFadeReverbParam.mReverbParameter.mDiffusion) / mFadeTime;
            mReverbParameterWork.mDensity = (pRevParam->mDensity - mFadeReverbParam.mReverbParameter.mDensity) / mFadeTime;
            mReverbParameterWork.mHFReference = (pRevParam->mHFReference - mFadeReverbParam.mReverbParameter.mHFReference) / mFadeTime;
            mReverbParameterWork.mEarlyReflectionScaler = (pRevParam->mEarlyReflectionScaler - mFadeReverbParam.mReverbParameter.mEarlyReflectionScaler) / mFadeTime;
            mReverbParameterWork.mLFreference = (pRevParam->mLFreference - mFadeReverbParam.mReverbParameter.mLFreference) / mFadeTime;
            mReverbParameterWork.mRoomLF = (pRevParam->mRoomLF - mFadeReverbParam.mReverbParameter.mRoomLF) / mFadeTime;
            break;
        }
        sSound::getInstance()->mpNativeSystem->getFX(&mFadeReverbParam);
    case FADE_STATUS_MOVE:
        mFadeElapsedTime += sSound::getInstance()->mFrameMsec;
        if (mFadeTime - mFadeElapsedTime > 0.0f) {
            mFadeReverbParam.mIndex = mEffectIndex;
            mFadeReverbParam.mOutputLevel = mOutputLevelOrg + mOutputLevelWork * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mRoom = mReverbParameterOrg.mRoom + static_cast<s32>(mReverbParameterWork.mRoom * mFadeElapsedTime);
            mFadeReverbParam.mReverbParameter.mRoomHF = mReverbParameterOrg.mRoomHF + static_cast<s32>(mReverbParameterWork.mRoomHF * mFadeElapsedTime);
            mFadeReverbParam.mReverbParameter.mDecayTime = mReverbParameterOrg.mDecayTime + mReverbParameterWork.mDecayTime * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mDecayHFRatio = mReverbParameterOrg.mDecayHFRatio + mReverbParameterWork.mDecayHFRatio * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mReflections = mReverbParameterOrg.mReflections + static_cast<s32>(mReverbParameterWork.mReflections * mFadeElapsedTime);
            mFadeReverbParam.mReverbParameter.mReflectionsDelay = mReverbParameterOrg.mReflectionsDelay + mReverbParameterWork.mReflectionsDelay * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mReverb = mReverbParameterOrg.mReverb + static_cast<s32>(mReverbParameterWork.mReverb * mFadeElapsedTime);
            mFadeReverbParam.mReverbParameter.mReverbDelay = mReverbParameterOrg.mReverbDelay + mReverbParameterWork.mReverbDelay * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mDiffusion = mReverbParameterOrg.mDiffusion + mReverbParameterWork.mDiffusion * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mDensity = mReverbParameterOrg.mDensity + mReverbParameterWork.mDensity * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mHFReference = mReverbParameterOrg.mHFReference + mReverbParameterWork.mHFReference * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mEarlyReflectionScaler = mReverbParameterOrg.mEarlyReflectionScaler + mReverbParameterWork.mEarlyReflectionScaler * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mLFreference = mReverbParameterOrg.mLFreference + mReverbParameterWork.mLFreference * mFadeElapsedTime;
            mFadeReverbParam.mReverbParameter.mRoomLF = mReverbParameterOrg.mRoomLF + mReverbParameterWork.mRoomLF * mFadeElapsedTime;
            mReverbParamSet = mFadeReverbParam;
            mIsParamSet = true;
        } else {
            rSoundReverb::cSoundReverbData* pRevData = pReverb->getReverbDataFromId(mId);
            if (pRevData == nullptr) {
                init();
                break;
            }
            mReverbParamSet.mEffectType = 0;
            mReverbParamSet.mIndex = mEffectIndex;
            mReverbParamSet.mEnable = mFadeReverbParam.mEnable;
            mReverbParamSet.mOutputLevel = pRevData->getOutputLevelRatio();
            sSound::ReverbParameter* pRevParam = pRevData->getReverbData();
            mReverbParamSet.mReverbParameter.mRoom = pRevParam->mRoom;
            mReverbParamSet.mReverbParameter.mRoomHF = pRevParam->mRoomHF;
            mReverbParamSet.mReverbParameter.mDecayTime = pRevParam->mDecayTime;
            mReverbParamSet.mReverbParameter.mDecayHFRatio = pRevParam->mDecayHFRatio;
            mReverbParamSet.mReverbParameter.mReflections = pRevParam->mReflections;
            mReverbParamSet.mReverbParameter.mReflectionsDelay = pRevParam->mReflectionsDelay;
            mReverbParamSet.mReverbParameter.mReverb = pRevParam->mReverb;
            mReverbParamSet.mReverbParameter.mReverbDelay = pRevParam->mReverbDelay;
            mReverbParamSet.mReverbParameter.mDiffusion = pRevParam->mDiffusion;
            mReverbParamSet.mReverbParameter.mDensity = pRevParam->mDensity;
            mReverbParamSet.mReverbParameter.mHFReference = pRevParam->mHFReference;
            mReverbParamSet.mReverbParameter.mEarlyReflectionScaler = pRevParam->mEarlyReflectionScaler;
            mReverbParamSet.mReverbParameter.mLFreference = pRevParam->mLFreference;
            mReverbParamSet.mReverbParameter.mRoomLF = pRevParam->mRoomLF;
            mIsParamSet = true;
            mFadeStatus = FADE_STATUS_IDLE;
            mFadeTime = 0.0f;
            mFadeElapsedTime = 0.0f;
        }
        break;
    default:
        break;
    }
    if (mIsParamSet) {
        sSound::getInstance()->mpNativeSystem->setFX(&mReverbParamSet);
        mIsParamSet = false;
    }
}

void sSound::NativeSystemPS4::EQResourceWorkPS4::init() {
    mFadeEQParam.mEffectType = 1;
    mFadeEQParam.mEQParameter.mLowType = 0;
    mFadeEQParam.mEQParameter.mHighType = 0;
    mFadeEQParam.mCategory = 0;
    mFadeEQParam.mEQParameter.mEnable = 0;
    mFadeEQParam.mEQParameter.mLowFreq = 100.0f;
    mFadeEQParam.mEQParameter.mLowGain = 0.0f;
    mFadeEQParam.mEQParameter.mLowQ = 0.707107f;
    mFadeEQParam.mEQParameter.mMidLowFreq = 400.0f;
    mFadeEQParam.mEQParameter.mMidLowGain = 0.0f;
    mFadeEQParam.mEQParameter.mMidLowQ = 0.707107f;
    mFadeEQParam.mEQParameter.mMidHighFreq = 1000.0f;
    mFadeEQParam.mEQParameter.mMidHighGain = 0.0f;
    mFadeEQParam.mEQParameter.mMidHighQ = 0.707107f;
    mFadeEQParam.mEQParameter.mHighFreq = 4000.0f;
    mFadeEQParam.mEQParameter.mHighGain = 0.0f;
    mFadeEQParam.mEQParameter.mHighQ = 0.707107f;
    mEQParameterOrg.mEnable = 0;
    mEQParameterOrg.mLowType = 0;
    mEQParameterOrg.mHighType = 0;
    mEQParameterOrg.mLowFreq = 100.0f;
    mEQParameterOrg.mLowGain = 0.0f;
    mEQParameterOrg.mLowQ = 0.707107f;
    mEQParameterOrg.mMidLowFreq = 400.0f;
    mEQParameterOrg.mMidLowGain = 0.0f;
    mEQParameterOrg.mMidLowQ = 0.707107f;
    mEQParameterOrg.mMidHighFreq = 1000.0f;
    mEQParameterOrg.mMidHighGain = 0.0f;
    mEQParameterOrg.mMidHighQ = 0.707107f;
    mEQParameterOrg.mHighFreq = 4000.0f;
    mEQParameterOrg.mHighGain = 0.0f;
    mEQParameterOrg.mHighQ = 0.707107f;
    mEQParameterWork.mEnable = 0;
    mEQParameterWork.mLowType = 0;
    mEQParameterWork.mHighType = 0;
    mEQParameterWork.mLowFreq = 100.0f;
    mEQParameterWork.mLowGain = 0.0f;
    mEQParameterWork.mLowQ = 0.707107f;
    mEQParameterWork.mMidLowFreq = 400.0f;
    mEQParameterWork.mMidLowGain = 0.0f;
    mEQParameterWork.mMidLowQ = 0.707107f;
    mEQParameterWork.mMidHighFreq = 1000.0f;
    mEQParameterWork.mMidHighGain = 0.0f;
    mEQParameterWork.mMidHighQ = 0.707107f;
    mEQParameterWork.mHighFreq = 4000.0f;
    mEQParameterWork.mHighGain = 0.0f;
    mEQParameterWork.mHighQ = 0.707107f;
    mEQParamSet.mEffectType = 1;
    mEQParamSet.mEQParameter.mLowType = 0;
    mEQParamSet.mEQParameter.mHighType = 0;
    mEQParamSet.mCategory = 0;
    mEQParamSet.mEQParameter.mEnable = 0;
    mEQParamSet.mEQParameter.mLowFreq = 100.0f;
    mEQParamSet.mEQParameter.mLowGain = 0.0f;
    mEQParamSet.mEQParameter.mLowQ = 0.707107f;
    mEQParamSet.mEQParameter.mMidLowFreq = 400.0f;
    mEQParamSet.mEQParameter.mMidLowGain = 0.0f;
    mEQParamSet.mEQParameter.mMidLowQ = 0.707107f;
    mEQParamSet.mEQParameter.mMidHighFreq = 1000.0f;
    mEQParamSet.mEQParameter.mMidHighGain = 0.0f;
    mEQParamSet.mEQParameter.mMidHighQ = 0.707107f;
    mEQParamSet.mEQParameter.mHighFreq = 4000.0f;
    mEQParamSet.mEQParameter.mHighGain = 0.0f;
    mEQParamSet.mEQParameter.mHighQ = 0.707107f;
    mIsParamSet = false;
}

void sSound::NativeSystemPS4::EQResourceWorkPS4::move(rSoundEQ* pEQ) {
    if (pEQ == nullptr) {
        return;
    }
    switch (mFadeStatus) {
    case FADE_STATUS_START:
        mFadeStatus = FADE_STATUS_MOVE;
        mFadeElapsedTime = 0.0f;
        if (mFadeTime > 0.0f) {
            rSoundEQ::cEQData* pEQData = pEQ->getEQDataFromId(mId);
            if (pEQData == nullptr) {
                init();
                break;
            }
            mFadeEQParam.mEffectType = sSound::FX_EQ;
            mFadeEQParam.mCategory = pEQData->getEQCategory();
            sSound::getInstance()->mpNativeSystem->getFX(&mFadeEQParam);
            mEQParameterOrg = mFadeEQParam.mEQParameter;
            sSound::EQParameter* pEQParam = pEQData->getEQData();
            mFadeEQParam.mEQParameter.mLowType = pEQParam->mLowType;
            mFadeEQParam.mEQParameter.mHighType = pEQParam->mHighType;
            mFadeEQParam.mEQParameter.mEnable = pEQParam->mEnable;
            mEQParameterWork.mEnable = pEQParam->mEnable;
            mEQParameterWork.mLowFreq = (pEQParam->mLowFreq - mEQParameterOrg.mLowFreq) / mFadeTime;
            mEQParameterWork.mLowGain = (pEQParam->mLowGain - mEQParameterOrg.mLowGain) / mFadeTime;
            mEQParameterWork.mLowQ = (pEQParam->mLowQ - mEQParameterOrg.mLowQ) / mFadeTime;
            mEQParameterWork.mMidLowFreq = (pEQParam->mMidLowFreq - mEQParameterOrg.mMidLowFreq) / mFadeTime;
            mEQParameterWork.mMidLowGain = (pEQParam->mMidLowGain - mEQParameterOrg.mMidLowGain) / mFadeTime;
            mEQParameterWork.mMidLowQ = (pEQParam->mMidLowQ - mEQParameterOrg.mMidLowQ) / mFadeTime;
            mEQParameterWork.mMidHighFreq = (pEQParam->mMidHighFreq - mEQParameterOrg.mMidHighFreq) / mFadeTime;
            mEQParameterWork.mMidHighGain = (pEQParam->mMidHighGain - mEQParameterOrg.mMidHighGain) / mFadeTime;
            mEQParameterWork.mMidHighQ = (pEQParam->mMidHighQ - mEQParameterOrg.mMidHighQ) / mFadeTime;
            mEQParameterWork.mHighFreq = (pEQParam->mHighFreq - mEQParameterOrg.mHighFreq) / mFadeTime;
            mEQParameterWork.mHighGain = (pEQParam->mHighGain - mEQParameterOrg.mHighGain) / mFadeTime;
            mEQParameterWork.mHighQ = (pEQParam->mHighQ - mEQParameterOrg.mHighQ) / mFadeTime;
        }
        break;
    case FADE_STATUS_MOVE:
        mFadeElapsedTime += sSound::getInstance()->mFrameMsec;
        if (mFadeTime - mFadeElapsedTime > 0.0f) {
            mFadeEQParam.mEQParameter.mLowFreq = mEQParameterOrg.mLowFreq + mEQParameterWork.mLowFreq * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mLowGain = mEQParameterOrg.mLowGain + mEQParameterWork.mLowGain * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mLowQ = mEQParameterOrg.mLowQ + mEQParameterWork.mLowQ * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mMidLowFreq = mEQParameterOrg.mMidLowFreq + mEQParameterWork.mMidLowFreq * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mMidLowGain = mEQParameterOrg.mMidLowGain + mEQParameterWork.mMidLowGain * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mMidLowQ = mEQParameterOrg.mMidLowQ + mEQParameterWork.mMidLowQ * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mMidHighFreq = mEQParameterOrg.mMidHighFreq + mEQParameterWork.mMidHighFreq * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mMidHighGain = mEQParameterOrg.mMidHighGain + mEQParameterWork.mMidHighGain * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mMidHighQ = mEQParameterOrg.mMidHighQ + mEQParameterWork.mMidHighQ * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mHighFreq = mEQParameterOrg.mHighFreq + mEQParameterWork.mHighFreq * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mHighGain = mEQParameterOrg.mHighGain + mEQParameterWork.mHighGain * mFadeElapsedTime;
            mFadeEQParam.mEQParameter.mHighQ = mEQParameterOrg.mHighQ + mEQParameterWork.mHighQ * mFadeElapsedTime;
            mEQParamSet = mFadeEQParam;
            mIsParamSet = true;
        } else {
            rSoundEQ::cEQData* pEQData = pEQ->getEQDataFromId(mId);
            if (pEQData == nullptr) {
                init();
                break;
            }
            mEQParamSet.mEffectType = sSound::FX_EQ;
            mEQParamSet.mCategory = pEQData->getEQCategory();
            sSound::EQParameter* pEQParam = pEQData->getEQData();
            mEQParamSet.mEQParameter = *pEQParam;
            mIsParamSet = true;
            mFadeStatus = FADE_STATUS_IDLE;
            mFadeTime = 0.0f;
            mFadeElapsedTime = 0.0f;
        }
        break;
    default:
        break;
    }
    if (mIsParamSet) {
        sSound::getInstance()->mpNativeSystem->setFX(&mEQParamSet);
        mIsParamSet = false;
    }
}

MtObject* sSound::NativeSystemPS4::PS4Property::MyDTI::newInstance() const {
    return new (16u) sSound::NativeSystemPS4::PS4Property;
}

void sSound::NativeSystemPS4::PS4Property::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Routing", reinterpret_cast<MT_MFUNC>(&::sSound::NativeSystemPS4::PS4Property::getRouting), reinterpret_cast<MT_MFUNC>(&::sSound::NativeSystemPS4::PS4Property::setRouting), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 sSound::NativeSystemPS4::PS4Property::getRouting() {
    return (sSound::mpInstance)->mpNativeSystem->getRouting();
}

void sSound::NativeSystemPS4::PS4Property::setRouting(const u32 routing) {
    (sSound::mpInstance)->mpNativeSystem->setRouting(routing);
}

MtUI* sSound::NativeSystemPS4::PS4Property::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

sSound::NativeVoicePS4::~NativeVoicePS4() {
}

void sSound::NativeVoicePS4::play() {
    (&mVoiceSampler)->play();
}

void sSound::NativeVoicePS4::stop() {
    (&mVoiceSampler)->stop();
}

void sSound::NativeVoicePS4::pause() {
    (&mVoiceSampler)->pause();
}

void sSound::NativeVoicePS4::resume() {
    (&mVoiceSampler)->resume();
}

void sSound::NativeVoicePS4::updateVoiceParams(sSound::Voice* pVoice) {
    if (pVoice != nullptr) {
        updateMatrixLevels();
        if (mpVoice != nullptr) {
            if (mpVoice->mpSpeakerSet == nullptr) {
                mEffectSendLevel = mpVoice->mEffectSendLevel[0];
            } else {
                f32 t0 = mpVoice->mChannelNum != 0 ? static_cast<f32>(mpVoice->mChannelNum) : 1.0f;
                f32 t1 = 0.0f;
                for (u32 t2 = 0; t2 < 8; t2++) {
                    t1 += mpVoice->mEffectSendLevel[t2];
                }
                mEffectSendLevel = t1 / t0;
            }
        }
        mPitch = pVoice->mFinalPitch;
    }
}

void sSound::NativeVoicePS4::updateMatrixLevels() {
    if (mpVoice == nullptr) {
        return;
    }
    if (mpVoice->mpSpeakerSet != nullptr) {
        for (size_t i = 0; i < 8; i++) {
            for (size_t j = 0; j < mChannelNum; j++) {
                mMatrixLevels[mChannelNum * i + j] = mpVoice->mSurroundVolume[j][i];
            }
        }
        return;
    }
    switch (mChannelNum) {
    case 1: {
        const u32 channelsProcess = sSound::getInstance()->mChannelsProcess;
        for (size_t i = 0; i < channelsProcess; i++) {
            mMatrixLevels[i] = mpVoice->mSurroundVolume[0][i];
        }
        break;
    }
    case 2:
        mMatrixLevels[0] = mpVoice->mSurroundVolume[0][0];
        mMatrixLevels[3] = mpVoice->mSurroundVolume[0][1];
        mMatrixLevels[6] = mpVoice->mSurroundVolume[0][3];
        mMatrixLevels[7] = mpVoice->mSurroundVolume[0][3];
        break;
    case 6:
        mMatrixLevels[0] = mpVoice->mSurroundVolume[0][0];
        mMatrixLevels[7] = mpVoice->mSurroundVolume[0][1];
        mMatrixLevels[14] = mpVoice->mSurroundVolume[0][2];
        mMatrixLevels[21] = mpVoice->mSurroundVolume[0][3];
        mMatrixLevels[28] = mpVoice->mSurroundVolume[0][4];
        mMatrixLevels[35] = mpVoice->mSurroundVolume[0][5];
        mMatrixLevels[40] = mpVoice->mSurroundVolume[0][6];
        mMatrixLevels[47] = mpVoice->mSurroundVolume[0][7];
        break;
    default:
        break;
    }
}

__attribute__((weak)) void sSound::NativeVoicePS4::applyVolume() {
    DDON_STUB("sSound::NativeVoicePS4::applyVolume")
    /* stub */
}

void sSound::NativeVoicePS4::applyPitch() {
    (&mVoiceSampler)->setPitch(mPitch);
}

bool sSound::NativeVoicePS4::isEnd() {
    return (&mVoiceSampler)->getStateFlags() == 0;
}

void sSound::NativeVoicePS4::freeVoice() {
    disconnectRouting();
}

void sSound::NativeVoicePS4::connectRouting() {
    if (mpVoice == nullptr) {
        return;
    }
    NGS2System* pNGS2System = &static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->mNGS2System;
    NGS2Routing* pRouting = getRouting();
    if (pRouting == nullptr) {
        return;
    }
    const u32 routingIndex = pNGS2System->mRoutingIndex;
    switch (routingIndex) {
    case NGS2System::ROUTING_NO_EFFECT: {
        const SceNgs2Handle dstVoiceHandleDry = pRouting->getDstVoiceHandleDry(nullptr);
        mVoiceSampler.patch(dstVoiceHandleDry, 0);
        pRouting->addRef(nullptr);
        break;
    }
    case NGS2System::ROUTING_REVERB_EQ: {
        const s32 eqIndex = mpVoice->mEqNo;
        const s32 reverbIndex = mpVoice->mEffectNo;
        const s32 eqReverbIndex = mpVoice->mEqEffectNo;
        NGS2RoutingReverbEQ::DST_PARAM_DRY dstDry;
        dstDry.mEQIndex = eqIndex;
        NGS2RoutingReverbEQ::DST_PARAM_WET dstWet;
        dstWet.mReverbIndex = reverbIndex;
        dstWet.mEQReverbIndex = eqReverbIndex;
        NGS2RoutingReverbEQ::REFERENCE_COUNT_PARAM refCnt;
        refCnt.mEQIndex = eqIndex;
        refCnt.mReverbIndex = reverbIndex;
        refCnt.mEQReverbIndex = eqReverbIndex;
        const SceNgs2Handle dstVoiceHandleDry = pRouting->getDstVoiceHandleDry(&dstDry);
        const SceNgs2Handle dstVoiceHandleWet = pRouting->getDstVoiceHandleWet(&dstWet);
        mVoiceSampler.patch(dstVoiceHandleDry, 0);
        mVoiceSampler.patch(dstVoiceHandleWet, 1);
        pRouting->addRef(&refCnt);
        break;
    }
    default:
        break;
    }
}

sSound::NativeVoiceSePS4::~NativeVoiceSePS4() {
}

void sSound::NativeVoiceSePS4::init() {
    memset(static_cast<void*>(mMatrixLevels), 0, sizeof(mMatrixLevels) + sizeof(mEffectSendLevel) + sizeof(mChannelNum));
    mPitch = 1.0f;
    memset(static_cast<void*>(&mVoiceSampler.mVoiceHandle), 0, 216ul);
    mpVoice = nullptr;
    mAudioOutPort = AudioOut::AUDIO_OUT_PORT_MAIN;
}

void sSound::NativeVoiceSePS4::setupVoice(sSound::Voice* pVoice) {
    if (pVoice != nullptr) {
        const rSoundSource* pSource = pVoice->getSource();
        if (pSource != nullptr) {
            if (!getAudioOutPort(pVoice)) {
                return;
            }
            mpVoice = pVoice;
            mChannelNum = pSource->getChannelNum();
            NGS2System* pNGS2System = static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->getNGS2System();
            const SceNgs2Handle voiceHandle = pNGS2System->getVoiceHandleSe(mIndex);
            const void* pData = pSource->getBuffer();
            const u32 dataSize = pSource->getLength();
            mVoiceSampler.parseWaveformData(pData, dataSize);
            mVoiceSampler.setupVoice(voiceHandle);
            mVoiceSampler.addWaveformBlocks(pData);
            connectRouting();
        }
    }
}

sSound::NativeVoiceStreamPS4::~NativeVoiceStreamPS4() {
    MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(mpInterleaveBuffer);
    MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(mpBuffer);
}

void sSound::NativeVoiceStreamPS4::init() {
    mDecodedDataSize = 0;
    mReserveSize = 0;
    mWritePosition = 0;
    mReadPosition = 0;
    mUpdateBlockFileOffset = 0;
    mLoadBlockFileOffset = 0;
    mUpdateWaveformBlockIndex = 0;
    mLoadWaveformBlockIndex = 0;
    mRemainSize = 0;
    mpSource = nullptr;
    mSourceID = 0;
    mIsPrepared = false;
    mPicolaPitchShiftNo = -1;
    mDecodedSamples = 0;
    
    memset(static_cast<void*>(mMatrixLevels), 0, sizeof(mMatrixLevels) + sizeof(mEffectSendLevel) + sizeof(mChannelNum));
    mPitch = 1.0f;
    memset(static_cast<void*>(&mVoiceSampler.mVoiceHandle), 0, 216ul);
    mpVoice = nullptr;
    mAudioOutPort = AudioOut::AUDIO_OUT_PORT_MAIN;
}

void sSound::NativeVoiceStreamPS4::setupVoice(sSound::Voice* pVoice) {
    if (pVoice == nullptr) {
        return;
    }
    rSoundSource* t0 = pVoice->mpSource;
    if (t0 == nullptr) {
        return;
    }
    if (pVoice->mpNativeParam != nullptr) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVoice->mpNativeParam) + 0)) == (sSound::AudioOut::REQUEST_RESTRICTED)) {
            if (static_cast<sSound::NativeSystemPS4*>((sSound::mpInstance)->mpNativeSystem)->mNGS2System.mAudioOut.mRestrictedPortEnable) {
                mAudioOutPort = sSound::AudioOut::AUDIO_OUT_PORT_RESTRICTED;
                mpVoice = pVoice;
                mpSource = static_cast<rSoundSourceStreamAT9*>(t0);
                t0->initIdentifier(&mSourceID);
                u32 t1 = mpSource->getChannelNum();
                mChannelNum = t1;
                NativeSystem* t2 = (sSound::mpInstance)->mpNativeSystem;
                if (t2 != nullptr) {
                    t2->setupPICOLAPitchShift(static_cast<StreamVoice*>(mpVoice));
                    if (mPicolaPitchShiftNo != -1) {
                        if (!t2->checkPICOLAPitchShift(mPicolaPitchShiftNo, static_cast<rSoundSource*>(mpSource))) {
                            mPicolaPitchShiftNo = -1;
                        }
                    }
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), mChannelNum);
                } else {
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), t1);
                }
            }
        } else {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVoice->mpNativeParam) + 0)) < static_cast<sSound::NativeSystemPS4*>((sSound::mpInstance)->mpNativeSystem)->mNGS2System.mAudioOut.mPadSpeakerPortNum) {
                mAudioOutPort = static_cast<AudioOut::AUDIO_OUT_PORT>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVoice->mpNativeParam) + 0)) + 2u);
                mpVoice = pVoice;
                mpSource = static_cast<rSoundSourceStreamAT9*>(t0);
                t0->initIdentifier(&mSourceID);
                u32 t1 = mpSource->getChannelNum();
                mChannelNum = t1;
                NativeSystem* t2 = (sSound::mpInstance)->mpNativeSystem;
                if (t2 != nullptr) {
                    t2->setupPICOLAPitchShift(static_cast<StreamVoice*>(mpVoice));
                    if (mPicolaPitchShiftNo != -1) {
                        if (!t2->checkPICOLAPitchShift(mPicolaPitchShiftNo, static_cast<rSoundSource*>(mpSource))) {
                            mPicolaPitchShiftNo = -1;
                        }
                    }
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), mChannelNum);
                } else {
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), t1);
                }
            }
        }
    } else {
        if (pVoice->mVoiceType == sSound::Voice::VOICE_TYPE_STREAM) {
            if (pVoice->mCategory == 1) {
                mAudioOutPort = sSound::AudioOut::AUDIO_OUT_PORT_BGM;
                mpVoice = pVoice;
                mpSource = static_cast<rSoundSourceStreamAT9*>(t0);
                t0->initIdentifier(&mSourceID);
                u32 t1 = mpSource->getChannelNum();
                mChannelNum = t1;
                NativeSystem* t2 = (sSound::mpInstance)->mpNativeSystem;
                if (t2 != nullptr) {
                    t2->setupPICOLAPitchShift(static_cast<StreamVoice*>(mpVoice));
                    if (mPicolaPitchShiftNo != -1) {
                        if (!t2->checkPICOLAPitchShift(mPicolaPitchShiftNo, static_cast<rSoundSource*>(mpSource))) {
                            mPicolaPitchShiftNo = -1;
                        }
                    }
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), mChannelNum);
                } else {
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), t1);
                }
            } else {
                mAudioOutPort = sSound::AudioOut::AUDIO_OUT_PORT_MAIN;
                mpVoice = pVoice;
                mpSource = static_cast<rSoundSourceStreamAT9*>(t0);
                t0->initIdentifier(&mSourceID);
                u32 t1 = mpSource->getChannelNum();
                mChannelNum = t1;
                NativeSystem* t2 = (sSound::mpInstance)->mpNativeSystem;
                if (t2 != nullptr) {
                    t2->setupPICOLAPitchShift(static_cast<StreamVoice*>(mpVoice));
                    if (mPicolaPitchShiftNo != -1) {
                        if (!t2->checkPICOLAPitchShift(mPicolaPitchShiftNo, static_cast<rSoundSource*>(mpSource))) {
                            mPicolaPitchShiftNo = -1;
                        }
                    }
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), mChannelNum);
                } else {
                    mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), t1);
                }
            }
        } else {
            mAudioOutPort = sSound::AudioOut::AUDIO_OUT_PORT_MAIN;
            mpVoice = pVoice;
            mpSource = static_cast<rSoundSourceStreamAT9*>(t0);
            t0->initIdentifier(&mSourceID);
            u32 t1 = mpSource->getChannelNum();
            mChannelNum = t1;
            NativeSystem* t2 = (sSound::mpInstance)->mpNativeSystem;
            if (t2 != nullptr) {
                t2->setupPICOLAPitchShift(static_cast<StreamVoice*>(mpVoice));
                if (mPicolaPitchShiftNo != -1) {
                    if (!t2->checkPICOLAPitchShift(mPicolaPitchShiftNo, static_cast<rSoundSource*>(mpSource))) {
                        mPicolaPitchShiftNo = -1;
                    }
                }
                mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), mChannelNum);
            } else {
                mSilentDetectFilter.init(*reinterpret_cast<const bool*>(reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpVoice) + 2732)), t1);
            }
        }
    }
}

void sSound::NativeVoiceStreamPS4::applyVolume() {
    if (!mIsPrepared) {
        return;
    }
    this->sSound::NativeVoicePS4::applyVolume();
}

void sSound::NativeVoiceStreamPS4::applyPitch() {
    if (!mIsPrepared) {
        return;
    }
    (&mVoiceSampler)->setPitch(mPitch);
}

bool sSound::NativeVoiceStreamPS4::isPrepared() {
    return mIsPrepared;
}

bool sSound::NativeVoiceStreamPS4::openSource() {
    if (mpSource != nullptr) {
        return mpSource->open();
    } else {
        return false;
    }
}

bool sSound::NativeVoiceStreamPS4::closeSource() {
    if (mpSource != nullptr) {
        return mpSource->close();
    } else {
        return false;
    }
}

__attribute__((weak)) void sSound::NativeVoiceStreamPS4::prepare() {
    DDON_STUB("sSound::NativeVoiceStreamPS4::prepare")
    /* stub */
}

s32 sSound::NativeVoiceStreamPS4::process(f32* * ppData, const u32 samples, const u32 channels, void* pArg) {
    NativeSystemPS4* pSystem = static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem);
    NativeVoiceStreamPS4* pStreamVoice = static_cast<NativeVoiceStreamPS4*>(pArg);
    pSystem->interleave(ppData, pStreamVoice->mpInterleaveBuffer, samples, channels);
    if (pStreamVoice->mPicolaPitchShiftNo != -1) {
        cSoundPicolaPitchShift* pPicola = pSystem->getPICOLAPitchShift(pStreamVoice->mPicolaPitchShiftNo);
        if (pPicola != nullptr) {
            pPicola->executeProcess(pStreamVoice->mpInterleaveBuffer, samples, channels);
        }
    }
    if (pStreamVoice->mSilentDetectFilter.isEnable()) {
        pStreamVoice->mSilentDetectFilter.executeProcess(pStreamVoice->mpInterleaveBuffer, samples, channels);
    }
    pSystem->deinterleave(pStreamVoice->mpInterleaveBuffer, ppData, samples, channels);
    return 0;
}

void sSound::NativeVoiceStreamPS4::loadBuffer() {
    if (mpSource == nullptr || mpBuffer == nullptr) {
        return;
    }
    SceNgs2WaveformInfo waveformInfo;
    mVoiceSampler.getWaveformInfo(waveformInfo);
    while (mRemainSize < STREAM_BUFFER_LOWER_SIZE) {
        if (mLoadWaveformBlockIndex >= waveformInfo.numBlocks) {
            break;
        }
        const SceNgs2WaveformBlock* pWaveformBlock = &waveformInfo.aBlock[mLoadWaveformBlockIndex];
        const u32 fileOffset = pWaveformBlock->dataOffset + mLoadBlockFileOffset;
        void* pData = mpBuffer + mWritePosition;
        u32 readSize = STREAM_BUFFER_SIZE - mRemainSize;
        readSize = readSize < STREAM_BUFFER_SIZE - mWritePosition ? readSize : STREAM_BUFFER_SIZE - mWritePosition;
        readSize = readSize < pWaveformBlock->dataSize - mLoadBlockFileOffset ? readSize : pWaveformBlock->dataSize - mLoadBlockFileOffset;
        mpSource->seek(fileOffset, &mSourceID);
        mpSource->read(pData, readSize, &mSourceID);
        mLoadBlockFileOffset += readSize;
        if (pWaveformBlock->dataSize <= mLoadBlockFileOffset) {
            if (static_cast<s32>(pWaveformBlock->numRepeats) >= 0) {
                mLoadWaveformBlockIndex++;
            }
            mLoadBlockFileOffset = 0;
        }
        mWritePosition = (mWritePosition + readSize) % STREAM_BUFFER_SIZE;
        mLoadUpdateSection.lock();
        mRemainSize += readSize;
        mLoadUpdateSection.unlock();
    }
}

void sSound::NativeVoiceStreamPS4::updateBuffer() {
    if (!mIsPrepared || mpBuffer == nullptr || mpVoice == nullptr || mpSource == nullptr) {
        return;
    }
    StreamVoice* pStreamVoice = static_cast<StreamVoice*>(mpVoice);
    SceNgs2WaveformInfo waveformInfo;
    mVoiceSampler.getWaveformInfo(waveformInfo);
    while (mUpdateWaveformBlockIndex < waveformInfo.numBlocks) {
        const SceNgs2WaveformBlock* pWaveformBlock = &waveformInfo.aBlock[mUpdateWaveformBlockIndex];
        const u32 bufferPos = (mReadPosition + mReserveSize) % STREAM_BUFFER_SIZE;
        const void* pData = mpBuffer + bufferPos;
        u32 addDataSize;
        mLoadUpdateSection.lock();
        addDataSize = mRemainSize - mReserveSize;
        addDataSize = addDataSize < pWaveformBlock->dataSize - mUpdateBlockFileOffset ? addDataSize : pWaveformBlock->dataSize - mUpdateBlockFileOffset;
        addDataSize = addDataSize < STREAM_BUFFER_SIZE - bufferPos ? addDataSize : STREAM_BUFFER_SIZE - bufferPos;
        mLoadUpdateSection.unlock();
        if (static_cast<s32>(addDataSize) <= 0) {
            break;
        }
        bool isOnlyData = true;
        bool isEnd = false;
        if (mUpdateBlockFileOffset == 0) {
            isOnlyData = false;
        }
        if (pWaveformBlock->dataSize <= mUpdateBlockFileOffset + addDataSize) {
            if (static_cast<s32>(pWaveformBlock->numRepeats) >= 0) {
                if (mUpdateWaveformBlockIndex + 1 >= waveformInfo.numBlocks) {
                    isEnd = true;
                }
            }
        }
        mVoiceSampler.addWaveformBlocks(pData, addDataSize, pWaveformBlock->numSamples, pWaveformBlock->numSkipSamples, isOnlyData, isEnd);
        mReserveSize += addDataSize;
        mUpdateBlockFileOffset += addDataSize;
        if (pWaveformBlock->dataSize <= mUpdateBlockFileOffset) {
            if (static_cast<s32>(pWaveformBlock->numRepeats) >= 0) {
                mUpdateWaveformBlockIndex++;
            }
            mUpdateBlockFileOffset = 0;
        }
    }
    SceNgs2SamplerVoiceState voiceState;
    mVoiceSampler.getVoiceState(voiceState);
    const u32 currentDecodedDataSize = voiceState.decodedDataSize;
    if (currentDecodedDataSize > mDecodedDataSize) {
        const u32 diffDecodedDataSize = currentDecodedDataSize - mDecodedDataSize;
        mDecodedDataSize = currentDecodedDataSize;
        mReadPosition = (mReadPosition + diffDecodedDataSize) % STREAM_BUFFER_SIZE;
        mReserveSize -= diffDecodedDataSize;
        mLoadUpdateSection.lock();
        mRemainSize -= diffDecodedDataSize;
        mLoadUpdateSection.unlock();
    }
    const u32 currentDecodedSamples = voiceState.numDecodedSamples;
    const u32 progressSamples = voiceState.numDecodedSamples - mDecodedSamples;
    if (progressSamples != 0) {
        const u32 loopStart = mpSource->mDescriptor.mLoopStart;
        const u32 loopEnd = mpSource->mDescriptor.mLoopEnd;
        if (loopEnd != 0 && pStreamVoice->mCurrentPlayPosition + progressSamples > loopEnd) {
            pStreamVoice->mCurrentPlayPosition = loopStart + (pStreamVoice->mCurrentPlayPosition + progressSamples) % loopEnd;
        } else {
            pStreamVoice->mCurrentPlayPosition += progressSamples;
        }
    }
    mDecodedSamples = voiceState.numDecodedSamples;
}

s32 sSound::NativeVoiceStreamPS4::getSilentDetect(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId) {
    StreamVoice* pStreamVoice = static_cast<StreamVoice*>(mpVoice);
    if (pStreamVoice != nullptr) {
        u32 t0 = pStreamVoice->mCurrentPlayPosition;
        if (t0 >= mSilentDetectFilter.getAudioGranularitySamples()) {
            if (mSilentDetectFilter.isEnable()) {
                if ((sSound::mpInstance)->mpNativeSystem != nullptr) {
                    return !mSilentDetectFilter.isSilent((sSound::mpInstance)->mpNativeSystem->getStreamSilentDecectionThreshold());
                } else {
                    return !mSilentDetectFilter.isSilent(-96.0f);
                }
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

sSound::NativeVoiceExternalPS4::~NativeVoiceExternalPS4() {
    MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(mpBuffer);
}

void sSound::NativeVoiceExternalPS4::init() {
    mIsRestricted = false;
    mDecodedDataSizeBlock = 0;
    mDecodedDataSize = 0;
    mRemainSize = 0;
    mReadPosition = 0;
    mWritePosition = 0;
    memset(mpBuffer, 0, EXTERNAL_BUFFER_SIZE);
    
    memset(static_cast<void*>(mMatrixLevels), 0, sizeof(mMatrixLevels) + sizeof(mEffectSendLevel) + sizeof(mChannelNum));
    mPitch = 1.0f;
    memset(static_cast<void*>(&mVoiceSampler.mVoiceHandle), 0, 216ul);
    NativeVoicePS4::mpVoice = nullptr;
    mAudioOutPort = AudioOut::AUDIO_OUT_PORT_MAIN;
    
    if (mpVoice != nullptr) {
        mpVoice->init();
        mpVoice = nullptr;
    }
}

void sSound::NativeVoiceExternalPS4::setupVoice(sSound::Voice* pVoice) {
    if (pVoice == nullptr) {
        return;
    }
    mpVoice = pVoice;
}

void sSound::NativeVoiceExternalPS4::playExternal() {
    if (mpVoice == nullptr) {
        return;
    }
    if (mpVoice->mChannelNum == 0) {
        return;
    }
    NGS2System* pNGS2System = &static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->mNGS2System;
    const SceNgs2Handle voiceHandle = pNGS2System->getVoiceHandleExternal(mIndex);
    SceNgs2WaveformFormat waveformFormat;
    memset(&waveformFormat, 0, sizeof(waveformFormat));
    waveformFormat.waveformType = 0x12;
    waveformFormat.numChannels = mpVoice->mChannelNum;
    waveformFormat.sampleRate = 48000;
    const u32 firstAddSize = mRemainSize - (mRemainSize % EXTERNAL_ADD_BLOCK_SIZE);
    const u32 addSamples = firstAddSize / waveformFormat.numChannels / sizeof(s16);
    mVoiceSampler.setWaveformFormat(waveformFormat);
    mVoiceSampler.setupVoice(voiceHandle);
    mVoiceSampler.addWaveformBlocks(mpBuffer, firstAddSize, addSamples, 0, false, false);
    mReadPosition = firstAddSize % EXTERNAL_BUFFER_SIZE;
    mRemainSection.lock();
    mRemainSize -= firstAddSize;
    mRemainSection.unlock();
    SceNgs2Handle dstVoiceHandle = 0;
    if (mIsRestricted) {
        dstVoiceHandle = pNGS2System->mpNGS2RoutingRestricted->getVoiceHandleMastering();
    } else {
        dstVoiceHandle = pNGS2System->mpNGS2RoutingMain->getVoiceHandleMastering();
    }
    mVoiceSampler.patch(dstVoiceHandle, 0);
    mVoiceSampler.setPortVolume(mpVoice->mVolume, 0);
    mVoiceSampler.play();
    mpVoice->mStatus = VOICE_STATUS_PLAY;
}

void sSound::NativeVoiceExternalPS4::stopExternal() {
    if (mpVoice == nullptr) {
        return;
    }
    (&mVoiceSampler)->stop();
    mpVoice->mStatus = sSound::VOICE_STATUS_STOP;
    init();
}

void sSound::NativeVoiceExternalPS4::pauseExternal() {
    if (mpVoice == nullptr) {
        return;
    }
    if (mpVoice->mStatus != sSound::VOICE_STATUS_PLAY) {
        return;
    }
    (&mVoiceSampler)->pause();
    mpVoice->mStatus = sSound::VOICE_STATUS_PAUSE;
}

void sSound::NativeVoiceExternalPS4::resumeExternal() {
    if (mpVoice == nullptr) {
        return;
    }
    if (mpVoice->mStatus != sSound::VOICE_STATUS_PAUSE) {
        return;
    }
    (&mVoiceSampler)->resume();
    mpVoice->mStatus = sSound::VOICE_STATUS_PLAY;
}

void sSound::NativeVoiceExternalPS4::updateExternal() {
    if (mpVoice != nullptr && mpVoice->getStatus() != VOICE_STATUS_STOP && mpVoice->mChannelNum != 0) {
        SceNgs2SamplerVoiceState voiceState;
        mVoiceSampler.getVoiceState(voiceState);
        const u32 currentDecodedDataSize = voiceState.decodedDataSize;
        if (currentDecodedDataSize > mDecodedDataSize) {
            const u32 diffDecodedDataSize = currentDecodedDataSize - mDecodedDataSize;
            mDecodedDataSizeBlock += diffDecodedDataSize;
        }
        if (mDecodedDataSizeBlock >= EXTERNAL_ADD_BLOCK_SIZE) {
            if (mRemainSize > EXTERNAL_ADD_BLOCK_SIZE) {
                const u32 addSamples = EXTERNAL_ADD_BLOCK_SIZE / mpVoice->mChannelNum / sizeof(s16);
                mVoiceSampler.addWaveformBlocks(static_cast<u8*>(mpBuffer) + mReadPosition, EXTERNAL_ADD_BLOCK_SIZE, addSamples, 0, false, false);
                mReadPosition = (mReadPosition + EXTERNAL_ADD_BLOCK_SIZE) % EXTERNAL_BUFFER_SIZE;
                mDecodedDataSizeBlock -= EXTERNAL_ADD_BLOCK_SIZE;
                mRemainSection.lock();
                mRemainSize -= EXTERNAL_ADD_BLOCK_SIZE;
                mRemainSection.unlock();
            }
        }
        mDecodedDataSize = currentDecodedDataSize;
        mVoiceSampler.setPortVolume(mpVoice->mVolume, 0);
    }
}

bool sSound::NativeVoiceExternalPS4::isAvailableWrite(u32 threshold) const {
    return mRemainSize < EXTERNAL_BUFFER_LOWER_SIZE;
}

void sSound::NativeVoiceExternalPS4::write(void* pbuf, u32 size) {
    if (mpBuffer == nullptr) {
        return;
    }
    u32 second_size;
    if (mWritePosition + size >= EXTERNAL_BUFFER_SIZE) {
        u32 first_size = EXTERNAL_BUFFER_SIZE - mWritePosition;
        second_size = size - first_size;
        memcpy(static_cast<char*>(mpBuffer) + mWritePosition, pbuf, first_size);
        memcpy(mpBuffer, static_cast<char*>(pbuf) + first_size, second_size);
    } else {
        memcpy(static_cast<char*>(mpBuffer) + mWritePosition, pbuf, size);
        mWritePosition += size;
        second_size = mWritePosition == EXTERNAL_BUFFER_SIZE ? 0 : mWritePosition;
    }
    mWritePosition = second_size;
    mRemainSection.lock();
    mRemainSize += size;
    mRemainSection.unlock();
}

void sSound::NativeVoiceExternalPS4::fill() {
    if (mpBuffer == nullptr) {
        return;
    }
    
    u32 diff = 0;
    if (mWritePosition < mReadPosition) {
        diff = mReadPosition - mWritePosition;
    } else {
        diff = EXTERNAL_BUFFER_SIZE - mWritePosition + mReadPosition;
    }
    
    if (diff < (EXTERNAL_BUFFER_SIZE >> 2)) {
        return;
    }
    
    u32 size = 2880;
    u32 first_size = 0;
    u32 second_size = 0;
    
    if (mWritePosition + size >= EXTERNAL_BUFFER_SIZE) {
        first_size = EXTERNAL_BUFFER_SIZE - mWritePosition;
        second_size = size - first_size;
        memset(static_cast<u8*>(mpBuffer) + mWritePosition, 0, first_size);
        memset(mpBuffer, 0, second_size);
        mWritePosition = second_size;
    } else {
        memset(static_cast<u8*>(mpBuffer) + mWritePosition, 0, size);
        mWritePosition += size;
        if (mWritePosition == EXTERNAL_BUFFER_SIZE) {
            mWritePosition = 0;
        }
    }
}

void sSound::NativeVoiceExternalPS4::setVoiceChannelNum(u32 channelNum) {
    if (mpVoice == nullptr) {
        return;
    }
    mpVoice->mChannelNum = channelNum;
}

void sSound::NativeVoiceExternalPS4::setRestrictedExternal(bool restricted) {
    mIsRestricted = restricted;
}

sSound::NativeVoicePoolPS4::NativeVoicePoolPS4() {
    DDON_STUB("sSound::NativeVoicePoolPS4::NativeVoicePoolPS4")
    /* stub */
}

sSound::NativeVoicePoolPS4::~NativeVoicePoolPS4() {
    for (u32 i = 0; i < 96; i++) {
        delete mppNativeVoiceSe[i];
    }
    for (u32 i = 0; i < 8; i++) {
        delete mppNativeVoiceStream[i];
    }
    for (u32 i = 0; i < 1; i++) {
        delete mppNativeVoiceExternal[i];
    }
}

void sSound::setExternalVoiceRestricted(uintptr thisId, bool restricted) {
    if (scePthreadMutexLock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
    if (thisId == mExtVoice.mThisId) {
        if (mExtVoice.mpNativeVoice != nullptr) {
            mExtVoice.mpNativeVoice->setRestrictedExternal(restricted);
        }
    }
    if (scePthreadMutexUnlock(&mExtVoice.mExtVoiceCS.mCSection) != 0) {
        abort();
    }
}

void sSound::NativeSystem::updateExecute() {
    sceKernelUsleep(20000u);
}

void sSound::NativeSystem::loadExecute() {
    sceKernelUsleep(50000u);
}

u32 sSound::NativeSystem::getRouting() const {
    return 0;
}

u32 sSound::NativeSystem::getWarningUpdateInterval() const {
    return 100;
}

sSound::EFFECT_TYPE sSound::NativeSystem::getFxType(u32 index) const {
    return sSound::FX_NONE;
}

u16 sSound::NativeSystem::getPlatform() {
    return 0;
}

bool sSound::NativeSystem::checkFileAccessEnable() const {
    return true;
}

bool sSound::NativeSystem::getReverbOutputChannel(u32 reverbIndex, u32 speakerIndex) {
    return false;
}

u32 sSound::NativeSystem::getSystemChannelNum() const {
    return 0;
}

void sSound::NativeSystem::picolaProcessLock(u32 index) {
    if (mpPICOLAPitchShift[index] == nullptr) {
        return;
    }
    if (scePthreadMutexLock(&mpPICOLAPitchShift[index]->mProcessSection.mCSection) != 0) {
        abort();
    }
}

void sSound::NativeSystem::picolaProcessUnLock(u32 index) {
    if (mpPICOLAPitchShift[index] == nullptr) {
        return;
    }
    if (scePthreadMutexUnlock(&mpPICOLAPitchShift[index]->mProcessSection.mCSection) != 0) {
        abort();
    }
}

cSoundPicolaPitchShift* sSound::NativeSystem::getPICOLAPitchShift(const s32 index) {
    if (static_cast<unsigned int>(index) <= 3) {
        return mpPICOLAPitchShift[index];
    } else {
        return nullptr;
    }
}

f32 sSound::NativeSystem::getStreamSilentDecectionThreshold() {
    return -96.0f;
}

const MtDTI& sSound::NativeSystemPS4::PS4Property::getDTI() const {
    return sSound::NativeSystemPS4::PS4Property::DTI;
}

const MtDTI& sSound::getDTI() const {
    return sSound::DTI;
}

sSound::EFFECT_TYPE sSound::NativeSystemPS4::getFxType(u32 index) const {
    return sSound::FX_REVERB;
}

u32 sSound::NativeSystemPS4::getSystemChannelNum() const {
    return mSystemChannelNum;
}

void sSound::NativeVoice::freeBuffer() {
}

void sSound::NativeVoice::prepare() {
}

void sSound::NativeVoice::stopCompel() {
    stop();
}

void sSound::NativeVoice::playExternal() {
}

void sSound::NativeVoice::stopExternal() {
}

void sSound::NativeVoice::pauseExternal() {
}

void sSound::NativeVoice::resumeExternal() {
}

void sSound::NativeVoice::updateExternal() {
}

void sSound::NativeVoice::applyFilter() {
}

void sSound::NativeVoice::updateVolume(sSound::Voice* pVoice) {
}

void sSound::NativeVoice::updatePan(sSound::Voice* pVoice) {
}

bool sSound::NativeVoice::isPrepared() {
    return true;
}

void sSound::NativeVoice::shutdown() {
}

void sSound::NativeVoice::loadBuffer() {
}

void sSound::NativeVoice::updateBuffer() {
}

void sSound::NativeVoice::updateCurrentPlayPosition() {
}

void sSound::NativeVoice::setupForPresetOscillator() {
}

void sSound::NativeVoice::setupForWaveOscillator() {
}

bool sSound::NativeVoice::openSource() {
    return true;
}

bool sSound::NativeVoice::closeSource() {
    return true;
}

void sSound::NativeVoice::updatePCMStream() {
}

bool sSound::NativeVoice::isAvailableWrite(u32 threshold) const {
    return false;
}

void sSound::NativeVoice::write(void* pbuf, u32 size) {
}

void sSound::NativeVoice::fill() {
}

bool sSound::NativeVoice::isBufferFill() {
    return true;
}

void sSound::NativeVoice::setVoiceChannelNum(u32 channelNum) {
}

void sSound::NativeVoice::setWaveInputTypeExternal(s32 type) {
}

void sSound::NativeVoice::setRestrictedExternal(bool restricted) {
}

s32 sSound::NativeVoice::getPicolaPitchShiftNo() const {
    return -1;
}

void sSound::NativeVoice::setPicolaPitchShiftNo(s32 no) {
}

s32 sSound::NativeVoice::getSilentDetect(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId) {
    return -1;
}

s32 sSound::NativeVoiceStreamPS4::getPicolaPitchShiftNo() const {
    return mPicolaPitchShiftNo;
}

void sSound::NativeVoiceStreamPS4::setPicolaPitchShiftNo(s32 no) {
    mPicolaPitchShiftNo = no;
}

inline f32 sSound::calculateSurroundCurveVolume(f32 distance, sSound::DISTANCE_CURVE_TYPE curveType, s32 curveId) {
    f32 volume = 1.0f;
    if (mpCurveSet != nullptr && curveId != -1) {
        volume = 0.0f;
        switch (curveType) {
        case DISTANCE_CURVE_TYPE_VOLUME:
            volume = mpCurveSet->getVolume(curveId, distance);
            break;
        case DISTANCE_CURVE_TYPE_REVERB:
            volume = mpCurveSet->getEffectSend(curveId, distance);
            break;
        case DISTANCE_CURVE_TYPE_LFE:
            volume = mpCurveSet->getLFE(curveId, distance);
            break;
        }
    }
    return volume;
}

inline void sSound::extractPlaySe(sSound::SeEntry* pEntry, rSoundRequest* pRequest, rSoundRequest::Element* pRequestElement, s32 entryReqNo, sSound::SeEntryControlParam* pSeEntryControlParam) {
    // unproven
    rSoundBank* pBank = pRequestElement->mpBank;
    if (pBank != nullptr) {
        s16 programNo = pSeEntryControlParam->mProgramNo != -1 ? pSeEntryControlParam->mProgramNo : pRequestElement->mProgramNo;
        if (pBank->findProgram(programNo) != nullptr) {
            SeExtractParam param;
            param.pEntry = pEntry;
            param.pRequest = pRequest;
            param.pRequestElement = pRequestElement;
            param.entryReqNo = entryReqNo;
            param.priority = pSeEntryControlParam->mPriority;
            param.prioMode = pSeEntryControlParam->mPrioMode;
            param.id1 = pSeEntryControlParam->mID_1;
            param.id2 = pSeEntryControlParam->mID_2;
            param.id3 = pSeEntryControlParam->mID_3;
            param.bookingTimer = pSeEntryControlParam->mBookingTimer;
            param.globalID = pSeEntryControlParam->mGlobalID;
            param.limit = pSeEntryControlParam->mLimit;
            param.parogramNo = programNo;
            pBank->enumAdaptedElement(extractPlaySeCallback, &param, programNo, pRequestElement->mKey, pRequestElement->mVelocity < 0x7f ? pRequestElement->mVelocity : 0x7f);
        }
    }
}

inline sSound::NativeVoice* sSound::getNativeVoice(sSound::Voice::VOICE_TYPE type, u32 index) {
    return mpNativeVoicePool->getNativeVoice(type, index);
}

inline sSound::StreamVoice* sSound::getNewestStreamVoice(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    StreamVoice* pNewest = nullptr;
    u32 requestCount = 0;
    for (u32 i = 0; i < mStreamVoiceNum; ++i) {
        StreamVoice* pStreamVoice = &mStreamVoice[i];
        if (pStreamVoice->isRequestKeyMatching(reinterpret_cast<uintptr>(pRequest), reqNo, thisId)) {
            if (requestCount < pStreamVoice->mRequestCount) {
                requestCount = pStreamVoice->mRequestCount;
                pNewest = pStreamVoice;
            }
        }
    }
    return pNewest;
}

inline s32 sSound::getSeLinkRequestNo(rSoundRequest* pRequest, const u32 reqNo) {
    s32 linkReqNo = -1;
    if (pRequest != nullptr) {
        const rSoundRequest::Element* pElm = pRequest->getElement(reqNo);
        if (pElm != nullptr) {
            linkReqNo = pElm->mLink;
            if (linkReqNo == static_cast<s32>(reqNo)) {
                linkReqNo = -1;
            }
        }
    }
    return linkReqNo;
}

inline s32 sSound::getStreamLinkRequestNo(rSoundStreamRequest* pRequest, const u32 reqNo) {
    s32 linkReqNo = -1;
    if (pRequest != nullptr) {
        const rSoundStreamRequest::Element* pElm = pRequest->getElement(reqNo);
        if (pElm != nullptr) {
            linkReqNo = pElm->mLink;
            if (linkReqNo == static_cast<s32>(reqNo)) {
                linkReqNo = -1;
            }
        }
    }
    return linkReqNo;
}

inline void sSound::moveSe() {
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        mSeVoice[i].callback();
    }
    for (u32 i = 0; i < mSeVoiceNum; i++) {
        mSeVoice[i].updatePosition();
    }
}

inline void sSound::moveSystemPause() {
    if (sMain::getInstance()->isPause()) {
        if (!mIsSystemPause) {
            mIsSystemPause = true;
            pauseAll();
        }
    } else {
        if (mIsSystemPause) {
            mIsSystemPause = false;
            resumeAll();
        }
    }
}

inline void sSound::setSeEntryEndMarker() {
    if (isPause()) {
        return;
    }
    mSeEntryEndMarkerSection.lock();
    mpSeEntryEndMarker = mpSeEntryWritePtr;
    mSeEntryEndMarkerSection.unlock();
}

inline void sSound::setSpeakerAngle71(const f32 front_degree, const f32 surround_degree, const f32 enhance_degree) {
    setSpeakerAngle71Front(front_degree);
    setSpeakerAngle71Surround(surround_degree);
    setSpeakerAngle71Enhance(enhance_degree);
}

inline void sSound::setStreamEntryEndMarker() {
    if (isPause()) {
        return;
    }
    mStreamEntryEndMarkerSection.lock();
    mpStreamEntryEndMarker = mpStreamEntryWritePtr;
    mStreamEntryEndMarkerSection.unlock();
}

inline u32 sSound::AudioOut::getAudioOutChannels() {
    // unproven
    SceAudioOutPortState portState;
    mAudioOutPortMain.getPortState(portState);
    return portState.channel;
}

inline u32 sSound::AudioOut::getPadSpeakerPortNum() {
    // unproven
    return mPadSpeakerPortNum;
}

inline bool sSound::AudioOut::getRestrictedPortEnable() {
    // unproven
    return mRestrictedPortEnable;
}

inline f32* sSound::AudioOutPort::getBufferBlock(const u32 bufferIndex) {
    if (mpBuffer == nullptr) {
        return nullptr;
    }
    return mpBuffer + bufferIndex * mChannelNum * AudioOut::NUM_GRAIN_SAMPLES;
}

inline u32 sSound::AudioOutPort::getBufferBlockSize() {
    // unproven
    return mChannelNum * AudioOut::NUM_GRAIN_SAMPLES * sizeof(f32);
}

inline bool sSound::AudioOutPort::getPortState(SceAudioOutPortState& portState) {
    // unproven
    // workaround
    extern s32 audioOutGetPortState(s32, SceAudioOutPortState*) __asm__("sceAudioOutGetPortState");
    return audioOutGetPortState(mPortHandle, &portState) >= 0;
}

inline bool sSound::AudioOutPort::init(const u32 audioOutPortType, const SceUserServiceUserId userId, const bool restricted) {
    // unproven
    mAudioOutPortType = audioOutPortType;
    s32 portType = 0;
    u32 param = 0;
    switch (audioOutPortType) {
    case AudioOut::AUDIO_OUT_PORT_TYPE_MAIN:
        mChannelNum = 8;
        portType = 0;
        param = 5;
        break;
    case AudioOut::AUDIO_OUT_PORT_TYPE_BGM:
        mChannelNum = 8;
        portType = 1;
        param = 5;
        break;
    case AudioOut::AUDIO_OUT_PORT_TYPE_PAD_SPEAKER:
        mChannelNum = 1;
        portType = 4;
        param = 3;
        break;
    }
    if (restricted) {
        param |= 0x10000;
    }
    extern int32_t sceAudioOutOpen(int32_t, int32_t, int32_t, uint32_t, uint32_t, uint32_t) __asm__("sceAudioOutOpen");
    extern int32_t sceAudioOutSetVolume(int32_t, int32_t, int32_t*) __asm__("sceAudioOutSetVolume");
    mPortHandle = sceAudioOutOpen(userId, portType, 0, AudioOut::NUM_GRAIN_SAMPLES, 48000, param);
    if (mPortHandle < 0) {
        return false;
    }
    const u32 bufferSize = getBufferBlockSize() * AudioOut::BUFFER_BLOCK_NUM;
    mpBuffer = static_cast<f32*>(MtMemoryAllocator::getAllocator(sSound::DTI)->memAlloc(bufferSize, 16));
    if (mpBuffer == nullptr) {
        return false;
    }
    s32 volume[8];
    for (u32 i = 0; i < 8; i++) {
        volume[i] = 32768;
    }
    s32 flag = 0;
    switch (mChannelNum) {
    case 1:
        flag = 1;
        break;
    case 8:
        flag = 0xFF;
        break;
    }
    sceAudioOutSetVolume(mPortHandle, flag, volume);
    return true;
}

inline sSound::EQResource::EQResourceWork::EQResourceWork() {
    // unproven
    EffectResourceWork::init();
}

inline void sSound::EffectResourceWork::init() {
    // unproven
    mId = 0xffffffff;
    mFadeStatus = FADE_STATUS_IDLE;
    mFadeTime = 0.0f;
    mFadeElapsedTime = 0.0f;
    mResourceIndex = 0;
}

inline sSound::Entry::Entry() {
    // unproven
    init();
}

inline void sSound::Entry::init() {
    mRequestId = 0;
    mReqNo = 0;
    mIsLink = false;
    mpNativeParam = nullptr;
    mParam.uParam[4] = 0;
    mParam.uParam[3] = 0;
    mParam.uParam[2] = 0;
    mParam.uParam[1] = 0;
    mParam.uParam[0] = 0;
    mEntryCommand = ENTRY_COMMAND_INIT;
    mEntryType = 0;
    mThisId = 0;
}

inline bool sSound::Entry::isControlKeyMatching(uintptr requestID, u32 reqNo, uintptr thisID) {
    // unproven
    return ((mRequestId == requestID) || (mRequestId == 0)) + ((mReqNo == reqNo) || (mReqNo == 0xFFFFFFFFu)) + ((mThisId == thisID) || (mThisId == 0xFFFFFFFFFFFFFFFFul)) == 3;
}

inline sSound::Entry::~Entry() {
    // unproven
}

inline void sSound::EntryControlParam::init() {
    // unproven
    mPriority = 0xff;
    mPriorityIsLink = false;
    mPrioMode = 0xff;
    mPrioModeIsLink = false;
    mID_1 = -1;
    mID_2 = -2;
    mID_3 = -2;
    mBookingTimer = 0xffff;
    mGlobalID = 0xff;
    mLimit = 0xff;
    mExtractParamIsLink = false;
}

inline sSound::EntryControlParam::~EntryControlParam() {
    // unproven
}

inline SceNgs2Handle sSound::NGS2Rack::getVoiceHandle(const u32 voiceIndex) {
    // unproven
    // workaround
    extern s32 rackGetVoiceHandle(SceNgs2Handle, u32, SceNgs2Handle*) __asm__("sceNgs2RackGetVoiceHandle");
    SceNgs2Handle handle = 0;
    return rackGetVoiceHandle(mRackHandle, voiceIndex, &handle) >= 0 ? handle : 0;
}

inline SceNgs2Handle sSound::NGS2Routing::getVoiceHandleMastering() {
    // unproven
    return mVoiceMastering.mVoiceHandle;
}

inline u32 sSound::NGS2System::getPadSpeakerPortNum() {
    // unproven
    return mAudioOut.getPadSpeakerPortNum();
}

inline bool sSound::NGS2System::getRestrictedPortEnable() {
    // unproven
    return mAudioOut.getRestrictedPortEnable();
}

inline u32 sSound::NGS2System::getSystemChannels() {
    return mAudioOut.getAudioOutChannels();
}

inline SceNgs2Handle sSound::NGS2System::getVoiceHandleExternal(const u32 voiceIndex) {
    // unproven
    return mRackSamplerExternal.getVoiceHandle(voiceIndex);
}

inline SceNgs2Handle sSound::NGS2System::getVoiceHandleSe(const u32 voiceIndex) {
    return mRackSamplerSe.getVoiceHandle(voiceIndex);
}

inline bool sSound::NGS2Voice::setPortVolume(const f32 volume, const u32 port) {
    // workaround
    extern s32 voiceControl(SceNgs2Handle, const SceNgs2VoiceParamHeader*) __asm__("sceNgs2VoiceControl");
    SceNgs2VoicePortVolumeParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 2;
    param.port = port;
    param.level = volume;
    s32 result = voiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

inline bool sSound::NGS2VoiceMastering::setOutputPort(const u32 index) {
    // unproven
    // workaround
    extern int32_t elf_sceNgs2VoiceControl(SceNgs2Handle, const SceNgs2VoiceParamHeader*) __asm__("sceNgs2VoiceControl");
    const SceNgs2Handle voiceHandle = mVoiceHandle;
    SceNgs2MasteringVoiceOutputParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 0x30000005;
    param.outputId = index;
    param.reserved = 0;
    return elf_sceNgs2VoiceControl(voiceHandle, &param.header) >= 0;
}

inline void sSound::NGS2VoiceReverb::addRef() {
    ++mRefCount;
}

inline void sSound::NGS2VoiceReverb::getReverbParamI3DL2(SceNgs2ReverbI3DL2Param& param) {
    param = mReverbI3DL2Param;
}

inline void sSound::NGS2VoiceReverb::releaseRef() {
    --mRefCount;
}

inline bool sSound::NGS2VoiceSampler::addWaveformBlocks(const void* pData) {
    // unproven
    // workaround
    extern s32 voiceControl(SceNgs2Handle, const SceNgs2VoiceParamHeader*) __asm__("sceNgs2VoiceControl");
    SceNgs2SamplerVoiceWaveformBlocksParam param;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 0x10000001;
    param.flags = 0;
    param.data = pData;
    param.numBlocks = mWaveformInfo.numBlocks;
    param.aBlock = mWaveformInfo.aBlock;
    s32 result = voiceControl(mVoiceHandle, &param.header);
    return result >= 0;
}

inline bool sSound::NGS2VoiceSampler::addWaveformBlocks(const void* pData, const u32 dataSize, const u32 numSamples, const u32 numSkipSamples, const bool isOnlyData, const bool isEnd) {
    // workaround
    extern s32 voiceControl(SceNgs2Handle, const SceNgs2VoiceParamHeader*) __asm__("sceNgs2VoiceControl");
    SceNgs2SamplerVoiceWaveformBlocksParam param;
    u32 flags = isEnd ? 0 : 1;
    if (isOnlyData) {
        flags |= 2;
    }
    SceNgs2WaveformBlock block;
    block.dataOffset = 0;
    block.dataSize = dataSize;
    block.numSamples = numSamples;
    block.numSkipSamples = numSkipSamples;
    block.numRepeats = 0;
    block.userData = 0;
    const SceNgs2Handle voiceHandle = mVoiceHandle;
    param.header.size = sizeof(param);
    param.header.next = 0;
    param.header.id = 0x10000001;
    param.flags = flags;
    param.data = pData;
    param.numBlocks = 1;
    param.aBlock = &block;
    return voiceControl(voiceHandle, &param.header) >= 0;
}

inline bool sSound::NGS2VoiceSampler::getVoiceState(SceNgs2SamplerVoiceState& voiceState) {
    // workaround
    extern s32 voiceGetState(SceNgs2Handle, SceNgs2VoiceState*, size_t) __asm__("sceNgs2VoiceGetState");
    return voiceGetState(mVoiceHandle, &voiceState.voiceState, sizeof(voiceState)) >= 0;
}

inline bool sSound::NGS2VoiceSampler::getWaveformInfo(SceNgs2WaveformInfo& waveformInfo) {
    waveformInfo = mWaveformInfo;
    return true;
}

inline bool sSound::NGS2VoiceSampler::parseWaveformData(const void* pData, const u32 dataSize) {
    // workaround
    extern s32 parseData(const void*, size_t, SceNgs2WaveformInfo*) __asm__("sceNgs2ParseWaveformData");
    return parseData(pData, dataSize, &mWaveformInfo) >= 0;
}

inline void sSound::NGS2VoiceSampler::setWaveformFormat(const SceNgs2WaveformFormat& waveformFormat) {
    // unproven
    mWaveformInfo.format = waveformFormat;
}

inline bool sSound::NGS2VoiceSampler::setupVoice(const SceNgs2Handle voiceHandle) {
    // workaround
    struct SamplerVoiceSetupParam {
        u16 size;
        s16 next;
        u32 id;
        SceNgs2WaveformFormat format;
        u32 flags;
        u32 reserved;
    };
    extern s32 voiceControl(SceNgs2Handle, const void*) __asm__("sceNgs2VoiceControl");
    mVoiceHandle = voiceHandle;
    SamplerVoiceSetupParam param;
    param.size = sizeof(param);
    param.next = 0;
    param.id = 0x10000000u;
    param.format = mWaveformInfo.format;
    param.flags = 0;
    param.reserved = 0;
    return voiceControl(mVoiceHandle, &param) >= 0;
}

inline void sSound::NGS2VoiceSubmixer::addRef() {
    ++mRefCount;
}

inline void sSound::NGS2VoiceSubmixer::releaseRef() {
    --mRefCount;
}

inline cSoundMultiBandEQ* sSound::NGS2VoiceSubmixerEQ::getMultiBandEQ() {
    return &mMultiBandEQ;
}

inline void sSound::NativeSystemPS4::deinterleave(f32* pIn, f32* * ppOut, const u32 samples, const u32 channels) {
    // unproven
    for (u32 i = 0; i < samples; i++) {
        for (u32 j = 0; j < channels; j++) {
            ppOut[j][i] = pIn[i * channels + j];
        }
    }
}

inline sSound::NGS2System* sSound::NativeSystemPS4::getNGS2System() {
    return &mNGS2System;
}

inline void sSound::NativeSystemPS4::interleave(f32* * ppIn, f32* pOut, const u32 samples, const u32 channels) {
    // unproven
    for (u32 i = 0; i < samples; i++) {
        for (u32 j = 0; j < channels; j++) {
            pOut[i * channels + j] = ppIn[j][i];
        }
    }
}

inline sSound::NativeSystemPS4::EQResourceWorkPS4::EQResourceWorkPS4() {
    init();
}

inline sSound::NativeSystemPS4::ReverbResourceWorkPS4::ReverbResourceWorkPS4() {
    init();
}

inline void sSound::NativeVoicePS4::disconnectRouting() {
    if (mpVoice == nullptr) {
        return;
    }
    NGS2System* pNGS2System = &static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->mNGS2System;
    NGS2Routing* pRouting = nullptr;
    switch (mAudioOutPort) {
    case AudioOut::AUDIO_OUT_PORT_MAIN:
        pRouting = pNGS2System->mpNGS2RoutingMain;
        break;
    case AudioOut::AUDIO_OUT_PORT_BGM:
        pRouting = pNGS2System->mpNGS2RoutingBgm;
        break;
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER0:
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER1:
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER2:
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER3:
        pRouting = pNGS2System->mpNGS2RoutingPadSpeaker[static_cast<u32>(mAudioOutPort - AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER0)];
        break;
    case AudioOut::AUDIO_OUT_PORT_RESTRICTED:
        pRouting = pNGS2System->mpNGS2RoutingRestricted;
        break;
    default:
        break;
    }
    if (pRouting == nullptr) {
        pRouting = pNGS2System->mpNGS2RoutingMain;
    }
    if (pRouting == nullptr) {
        return;
    }
    switch (static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->mNGS2System.mRoutingIndex) {
    case NGS2System::ROUTING_NO_EFFECT:
        pRouting->releaseRef(nullptr);
        break;
    case NGS2System::ROUTING_REVERB_EQ: {
        const s32 reverbIndex = mpVoice->mEffectNo;
        const s32 eqIndex = mpVoice->mEqNo;
        const s32 eqReverbIndex = mpVoice->mEqEffectNo;
        NGS2RoutingReverbEQ::REFERENCE_COUNT_PARAM refCnt;
        refCnt.mEQIndex = eqIndex;
        refCnt.mReverbIndex = reverbIndex;
        refCnt.mEQReverbIndex = eqReverbIndex;
        pRouting->releaseRef(&refCnt);
        break;
    }
    default:
        break;
    }
}

inline bool sSound::NativeVoicePS4::getAudioOutPort(const sSound::Voice* pVoice) {
    // unproven
    if (pVoice->mpNativeParam != nullptr) {
        const u32 request = *static_cast<const u32*>(pVoice->mpNativeParam);
        if (request == AudioOut::REQUEST_RESTRICTED) {
            if (!static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->getNGS2System()->getRestrictedPortEnable()) {
                return false;
            }
            mAudioOutPort = AudioOut::AUDIO_OUT_PORT_RESTRICTED;
        } else {
            if (request >= static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->getNGS2System()->getPadSpeakerPortNum()) {
                return false;
            }
            mAudioOutPort = static_cast<AudioOut::AUDIO_OUT_PORT>(AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER0 + request);
        }
    } else if (pVoice->mVoiceType == Voice::VOICE_TYPE_STREAM && pVoice->mCategory == 1) {
        mAudioOutPort = AudioOut::AUDIO_OUT_PORT_BGM;
    } else {
        mAudioOutPort = AudioOut::AUDIO_OUT_PORT_MAIN;
    }
    return true;
}

inline sSound::NGS2Routing* sSound::NativeVoicePS4::getRouting() {
    NGS2System* pNGS2System = &static_cast<NativeSystemPS4*>(sSound::getInstance()->mpNativeSystem)->mNGS2System;
    NGS2Routing* pRouting = nullptr;
    switch (mAudioOutPort) {
    case AudioOut::AUDIO_OUT_PORT_MAIN:
        pRouting = pNGS2System->mpNGS2RoutingMain;
        break;
    case AudioOut::AUDIO_OUT_PORT_BGM:
        pRouting = pNGS2System->mpNGS2RoutingBgm;
        break;
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER0:
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER1:
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER2:
    case AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER3:
        pRouting = pNGS2System->mpNGS2RoutingPadSpeaker[static_cast<u32>(mAudioOutPort - AudioOut::AUDIO_OUT_PORT_PAD_SPEAKER0)];
        break;
    case AudioOut::AUDIO_OUT_PORT_RESTRICTED:
        pRouting = pNGS2System->mpNGS2RoutingRestricted;
        break;
    default:
        break;
    }
    if (pRouting == nullptr) {
        pRouting = pNGS2System->mpNGS2RoutingMain;
    }
    return pRouting;
}

inline sSound::ReverbResource::~ReverbResource() {
    // unproven
    if (mpReverb != nullptr) {
        mpReverb->release();
        mpReverb = nullptr;
    }
    for (u32 i = 0; i < 4; ++i) {
        delete mpReverbResourceWork[i];
    }
}

inline sSound::ReverbResource::ReverbResourceWork::ReverbResourceWork() {
    // unproven
    mEffectIndex = 0;
    mOutputLevelOrg = 0.0f;
    mOutputLevelWork = 0.0f;
    EffectResourceWork::init();
}

inline sSound::SeEntry::SeEntry() : mpRequest(nullptr), mpBank(nullptr) {
    // unproven
    init();
}

inline rSoundBank* sSound::SeEntry::getBank() const {
    return mpBank;
}

inline rSoundRequest* sSound::SeEntry::getRequest() const {
    return mpRequest;
}

inline void sSound::SeEntry::init() {
    Entry::init();
    if (mpRequest != nullptr) {
        mpRequest->release();
        mpRequest = nullptr;
    }
    if (mpBank != nullptr) {
        mpBank->release();
        mpBank = nullptr;
    }
    mProgramNo = 0;
}

inline void sSound::SeEntry::setRequest(rSoundRequest* pResource) {
    if (mpRequest != nullptr) {
        mpRequest->release();
        mpRequest = nullptr;
    }
    mpRequest = pResource;
    if (mpRequest != nullptr) {
        mpRequest->addRef();
    }
}

inline sSound::SeEntryControlParam::SeEntryControlParam() {
    // unproven
    init();
}

inline void sSound::SeEntryControlParam::init() {
    // unproven
    mProgramNo = -1;
    mProgramNoIsLink = false;
    EntryControlParam::init();
}

inline void sSound::SeVoice::applyPitchEnvelope(const rSoundBank::Element* pe, u32 absolute_time, u32 time) {
    // unproven
    if (mRelease) {
        f32 t = (absolute_time - mNoteOffStartTime) * mInvPitchReleaseTime;
        mPitchEnvelope = mNoteOffPitchLevel + t * (mPitchReleaseLevel - mNoteOffPitchLevel);
        return;
    }
    if (time < mPitchAttackTime) {
        f32 t = time * mInvPitchAttackTime;
        mPitchEnvelope = mPitchInitialLevel + t * (mPitchAttackLevel - mPitchInitialLevel);
        return;
    }
    time -= mPitchAttackTime;
    if (time < mPitchDecayTime) {
        f32 t = time * mInvPitchDecayTime;
        mPitchEnvelope = mPitchAttackLevel + t * (mPitchSustainLevel - mPitchAttackLevel);
        return;
    }
    time -= mPitchDecayTime;
    mPitchEnvelope = mPitchSustainLevel + time * mPitchSustainRate;
}

inline rSoundBank* sSound::SeVoice::getBank() const {
    // unproven
    return mpBank;
}

inline void sSound::SeVoice::init() {
    sSound::Voice::init();
    mAmpAttackTime = 0;
    mAmpEnvelope = 1.0f;
    mPitchEnvelope = 0.0f;
    mPlay = 0;
    mKeyOff = 0;
    mRelease = 0;
    mDelayTime = 0;
    mNoteOffStartTime = 0;
    mProgramNumber = 0;
    mElementVolume = 1.0f;
    mElementPitch = 0.0f;
    mElementIndex = 0;
    mKey = 0xff;
    mFlangingTime = 0;
    mExternalFilterFreq = 1.0f;
}

inline void sSound::SeVoice::keyOff() {
    if (mpBank != nullptr) {
        const rSoundBank::Element* pe = mpBank->getElement(mElementIndex);
        if (pe != nullptr && (pe->mAttribute & rSoundBank::AMP_ENVELOPE) == 0) {
            stop();
            return;
        }
    }
    if (mPlay && !mKeyOff) {
        mKeyOff = 1;
    }
}

inline sSound::StreamEntry::StreamEntry() : mpStreamRequest(nullptr) {
    // unproven
    init();
}

inline rSoundStreamRequest* sSound::StreamEntry::getStreamRequest() const {
    return mpStreamRequest;
}

inline void sSound::StreamEntry::init() {
    Entry::init();
    if (mpStreamRequest != nullptr) {
        mpStreamRequest->release();
        mpStreamRequest = nullptr;
    }
    mEnableSilentDetection = false;
}

inline void sSound::StreamEntry::setStreamRequest(rSoundStreamRequest* pResource) {
    if (mpStreamRequest != nullptr) {
        mpStreamRequest->release();
        mpStreamRequest = nullptr;
    }
    mpStreamRequest = pResource;
    if (mpStreamRequest != nullptr) {
        mpStreamRequest->addRef();
    }
}

inline sSound::StreamEntryControlParam::StreamEntryControlParam() {
    // unproven
    mPriority = 0xff;
    mPriorityIsLink = false;
    mPrioMode = 0xff;
    mPrioModeIsLink = false;
    mID_1 = -1;
    mID_2 = -2;
    mID_3 = -2;
    mBookingTimer = 0xffff;
    mGlobalID = 0xff;
    mLimit = 0xff;
    mExtractParamIsLink = false;
}

inline bool sSound::StreamVoice::getNativeVoice() {
    // unproven
    mpNativeVoice = sSound::getInstance()->getNativeVoice(VOICE_TYPE_STREAM, mVoiceIndex);
    return mpNativeVoice != nullptr;
}

inline void sSound::StreamVoice::init() {
    sSound::Voice::init();
    mIdentifier = 0;
    mAbort = 0;
    mFadeStatus = FADE_STATUS_IDLE;
    mFadeTargetVolume = 0.0f;
    mFadeTargetEffectVolume = 0.0f;
    mFadeVolume = 0.0f;
    mFadeEffectVolume = 0.0f;
    mFadeVolumeRatio = 0.0f;
    mFadeEffectVolumeRatio = 0.0f;
    mFadeTime = 0;
    mStartPosition = 0;
    mFrameTime = 0;
    mAbsoluteTime = 0;
    mReadType = rSoundStreamRequest::SOUND_STREAM_READ_MEMORY;
    mSourceID = 0;
    mCategory = 1;
    mpStreamSource = nullptr;
    mIsPreparePause = false;
    mIsRelease = false;
    mIsEnd = false;
    mIsStreamActive = false;
    mIsSourceOpen = false;
    mMarkerValue = 0xffffffffu;
    mMarkerType = 0xffffu;
    mMarkerIndex = 0xffffu;
    mCurrentPlayPosition = 0;
    mShutdownStatus = SHUTDOWN_STATUS_IDLE;
    mEnableSilentDetection = false;
    mFadeTargetLFEVolume = 0.0f;
    mFadeLFEVolume = 0.0f;
    mFadeLFEVolumeRatio = 0.0f;
    mPicolaPitchShiftCent = 0;
}

inline void sSound::StreamVoice::prepare() {
    if (mStatus == VOICE_STATUS_STOP) {
        mStatus = VOICE_STATUS_PREPARE;
        if (mpStreamSource != nullptr) {
            if (getNativeVoice()) {
                applyVolume();
                applyPitch();
            }
        }
    }
}

inline void sSound::StreamVoice::stopCompel() {
    stop();
    while (mStatus != VOICE_STATUS_STOP) {
        update();
        sceKernelUsleep(1000);
    }
}

inline void sSound::Voice::applyFilter() {
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->applyFilter();
    }
}

inline void sSound::Voice::applyPitch() {
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->applyPitch();
    }
}

inline void sSound::Voice::applyVolume() {
    if (mpNativeVoice != nullptr) {
        mpNativeVoice->applyVolume();
    }
}

inline void sSound::Voice::callback() {
    // unproven
    if (mStatus == VOICE_STATUS_PLAY || mStatus == VOICE_STATUS_PAUSE) {
        if (mpCallbackFunc != nullptr) {
            if (mVoiceType == VOICE_TYPE_SE) {
                SeVoiceAccessor accessor(this);
                mpCallbackFunc(accessor, mpCallbackArg);
            } else {
                StreamVoiceAccessor accessor(this);
                mpCallbackFunc(accessor, mpCallbackArg);
            }
        }
    }
}

inline void sSound::Voice::checkSurroundVolume(f32* surroundVol, f32* effectSendLevel) {
    for (u32 i = 0; i < 8; i++) {
        if (surroundVol[i] != 0.0f) {
            if (fpclassify(surroundVol[i]) != FP_NORMAL) {
                surroundVol[i] = 0.0f;
            } else if (surroundVol[i] > 2.0f) {
                surroundVol[i] = 2.0f;
            }
        }
    }
    if (*effectSendLevel != 0.0f) {
        if (fpclassify(*effectSendLevel) != FP_NORMAL) {
            *effectSendLevel = 0.0f;
        } else if (*effectSendLevel > 2.0f) {
            *effectSendLevel = 2.0f;
        }
    }
}

inline f32 sSound::Voice::getCategoryMasterVolume() const {
    NativeSystem* pNativeSystem = sSound::getInstance()->mpNativeSystem;
    return pNativeSystem != nullptr ? pNativeSystem->getCategoryMasterVolume(mCategory, this) : 1.0f;
}

inline void sSound::Voice::updateFilter() {
    if (mFilterEnable) {
        mFinalFilterFreq = mFilterFreq * mExtraFilterFreq;
    }
}

inline void sSound::Voice::updatePitch() {
    mFinalPitch = exp2f((mPitch + mDopplerEffect + mExtraPitch) / 1200.0f);
}

inline sSound::VoiceAccessor::VoiceAccessor(sSound::Voice* pVoice) : mpVoice(pVoice) {
    // unproven
}

inline sSound::VoiceAccessor::~VoiceAccessor() {
    // unproven
}

