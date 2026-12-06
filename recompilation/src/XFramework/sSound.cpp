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

const MtDTI& sSound::getDTI() const {
    return sSound::DTI;
}

sSound::sSound(u32 efx0, u32 efx1, sSound::SOUNDDRIVER_INIT_PARAM* pParams) {
    DDON_STUB("sSound::sSound")
    /* stub */
}

__attribute__((noinline)) sSound::~sSound() {
    DDON_STUB("sSound::~sSound")
    /* stub */
}

__attribute__((weak)) void sSound::finalize() {
    DDON_STUB("sSound::finalize")
    /* stub */
}

__attribute__((weak)) void sSound::freeAllResources() {
    DDON_STUB("sSound::freeAllResources")
    /* stub */
}

__attribute__((weak)) void sSound::init() {
    DDON_STUB("sSound::init")
    /* stub */
}

__attribute__((weak)) void sSound::move() {
    DDON_STUB("sSound::move")
    /* stub */
}

__attribute__((weak)) void sSound::setup() {
}

void sSound::reset() {
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::createProperty(MtPropertyList& s) {
    DDON_STUB("sSound::createProperty")
    /* stub */
}

MtUI* sSound::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sSound::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("sSound::applyWorldOffset")
    /* stub */
}

bool sSound::setListeningMatrix(const MtMatrix& listeningMatrix, size_t index) {
    // Approximate from the ELF
    if (index > 3ul) {
        return false;
    } else {
        mListening[index].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
        mListening[index].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
        mListening[index].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
        mListening[index].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
        mListening[index].ListeningMatrix.m[1].x = listeningMatrix.m[1].x;
        mListening[index].ListeningMatrix.m[1].y = listeningMatrix.m[1].y;
        mListening[index].ListeningMatrix.m[1].z = listeningMatrix.m[1].z;
        mListening[index].ListeningMatrix.m[1].w = listeningMatrix.m[1].w;
        mListening[index].ListeningMatrix.m[2].x = listeningMatrix.m[2].x;
        mListening[index].ListeningMatrix.m[2].y = listeningMatrix.m[2].y;
        mListening[index].ListeningMatrix.m[2].z = listeningMatrix.m[2].z;
        mListening[index].ListeningMatrix.m[2].w = listeningMatrix.m[2].w;
        mListening[index].ListeningMatrix.m[3].x = listeningMatrix.m[3].x;
        mListening[index].ListeningMatrix.m[3].y = listeningMatrix.m[3].y;
        mListening[index].ListeningMatrix.m[3].z = listeningMatrix.m[3].z;
        mListening[index].ListeningMatrix.m[3].w = listeningMatrix.m[3].w;
        MtMatrix frame120(listeningMatrix.inverse());
        mListening[index].ListeningMatrixInverse.m[0].x = frame120.m[0].x;
        mListening[index].ListeningMatrixInverse.m[0].y = frame120.m[0].y;
        mListening[index].ListeningMatrixInverse.m[0].z = frame120.m[0].z;
        mListening[index].ListeningMatrixInverse.m[0].w = frame120.m[0].w;
        mListening[index].ListeningMatrixInverse.m[1].x = frame120.m[1].x;
        mListening[index].ListeningMatrixInverse.m[1].y = frame120.m[1].y;
        mListening[index].ListeningMatrixInverse.m[1].z = frame120.m[1].z;
        mListening[index].ListeningMatrixInverse.m[1].w = frame120.m[1].w;
        mListening[index].ListeningMatrixInverse.m[2].x = frame120.m[2].x;
        mListening[index].ListeningMatrixInverse.m[2].y = frame120.m[2].y;
        mListening[index].ListeningMatrixInverse.m[2].z = frame120.m[2].z;
        mListening[index].ListeningMatrixInverse.m[2].w = frame120.m[2].w;
        mListening[index].ListeningMatrixInverse.m[3].x = frame120.m[3].x;
        mListening[index].ListeningMatrixInverse.m[3].y = frame120.m[3].y;
        mListening[index].ListeningMatrixInverse.m[3].z = frame120.m[3].z;
        mListening[index].ListeningMatrixInverse.m[3].w = frame120.m[3].w;
        mPanner.updateListenerMatrix(index, listeningMatrix);
        return true;
    }
}

void sSound::setSpeakerAngle51Front(const f32 degree) {
    if (degree >= 0.0f) {
        if (89.9f > degree) {
            mSpeakerAngle51.frontAngle = degree;
            updateSpeakerAngle();
        }
    }
}

void sSound::setSpeakerAngle51Surround(const f32 degree) {
    if (degree >= 90.0f) {
        if (179.9f > degree) {
            mSpeakerAngle51.surroundAngle = degree;
            updateSpeakerAngle();
        }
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

static auto ddon_emit_0x01ba84d0 __attribute__((used)) = &sSound::getSpeakerAngle51Front;

static auto ddon_emit_0x01ba84e0 __attribute__((used)) = &sSound::getSpeakerAngle51Surround;

void sSound::setSpeakerAngle71Front(const f32 degree) {
    if (degree >= 0.0f) {
        if (89.9f > degree) {
            mSpeakerAngle71.frontAngle = degree;
            updateSpeakerAngle();
        }
    }
}

__attribute__((weak)) void sSound::setSpeakerAngle71Surround(const f32 degree) {
    DDON_STUB("sSound::setSpeakerAngle71Surround")
    /* stub */
}

__attribute__((weak)) void sSound::setSpeakerAngle71Enhance(const f32 degree) {
    DDON_STUB("sSound::setSpeakerAngle71Enhance")
    /* stub */
}

__attribute__((weak)) void sSound::setSpeakerAngle71Default() {
    DDON_STUB("sSound::setSpeakerAngle71Default")
    /* stub */
}

__attribute__((weak)) void sSound::setSpeakerAngle71ItuR() {
    DDON_STUB("sSound::setSpeakerAngle71ItuR")
    /* stub */
}

static auto ddon_emit_0x01ba85b0 __attribute__((used)) = &sSound::getSpeakerAngle71Front;

static auto ddon_emit_0x01ba85c0 __attribute__((used)) = &sSound::getSpeakerAngle71Surround;

static auto ddon_emit_0x01ba85d0 __attribute__((used)) = &sSound::getSpeakerAngle71Enhance;

__attribute__((weak)) void sSound::setEQ(rSoundEQ* pEQ) {
    DDON_STUB("sSound::setEQ")
    /* stub */
}

static auto ddon_emit_0x01ba84c0 __attribute__((used)) = &sSound::getEQ;

void sSound::setEQId(u32 id, u32 fadeTimeMsec) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::setReverb(rSoundReverb* pReverb) {
    DDON_STUB("sSound::setReverb")
    /* stub */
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

f32 sSound::getUpDownMixCenterGain() {
    if (mUpDownMixGains[0] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[0], 1);
    } else {
        return -96.0f;
    }
}

f32 sSound::getUpDownMixLFEGain() {
    if (mUpDownMixGains[1] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[1], 1);
    } else {
        return -96.0f;
    }
}

f32 sSound::getUpDownMixSurroundGain() {
    if (mUpDownMixGains[2] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[2], 1);
    } else {
        return -96.0f;
    }
}

f32 sSound::getUpDownMixEnhanceGain() {
    if (mUpDownMixGains[4] > 0.0f) {
        return 20.0f * _FLog(mUpDownMixGains[4], 1);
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

void sSound::setUpDownMixLFEGain(const f32 gain_decibel) {
    if (gain_decibel > -96.0f) {
        mUpDownMixGains[1] = powf(10.0f, gain_decibel / 20.0f);
    } else {
        mUpDownMixGains[1] = 0.0f;
    }
    mpNativeSystem->updateUpDownMixGains();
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

__attribute__((weak)) void sSound::setUpDownMixDefaultGains() {
    DDON_STUB("sSound::setUpDownMixDefaultGains")
    /* stub */
}

__attribute__((weak)) void sSound::setSeRequestKill(bool b) {
}

bool sSound::getSeRequestKill() {
    return false;
}

__attribute__((weak)) void sSound::setStreamRequestKill(bool b) {
}

bool sSound::getStreamRequestKill() {
    return false;
}

__attribute__((weak)) void sSound::setDryMute(bool b) {
}

bool sSound::getDryMute() {
    return false;
}

__attribute__((weak)) void sSound::setWetMute(bool b) {
}

bool sSound::getWetMute() {
    return false;
}

__attribute__((weak)) void sSound::setSoundCurveSet(rSoundCurveSet* pSoundCurve) {
    DDON_STUB("sSound::setSoundCurveSet")
    /* stub */
}

static auto ddon_emit_0x01ba8440 __attribute__((used)) = &sSound::getSoundCurveSet;

__attribute__((weak)) void sSound::setSoundDirectionalSet(rSoundDirectionalSet* pSoundDirectionalSet) {
    DDON_STUB("sSound::setSoundDirectionalSet")
    /* stub */
}

static auto ddon_emit_0x01ba8450 __attribute__((used)) = &sSound::getSoundDirectionalSet;

__attribute__((weak)) f32 sSound::getDistanceCurveVolume(sSound::DISTANCE_CURVE_TYPE curveType, u32 curveId, MtVector3& soundPosition, s32 listeningIndex, u32 volMode) {
    DDON_STUB("sSound::getDistanceCurveVolume")
    return {};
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

static auto ddon_emit_0x01ba7840 __attribute__((used)) = &sSound::getDopplerMasterScaler;

static auto ddon_emit_0x01ba7850 __attribute__((used)) = &sSound::getIsStereoLFE;

static auto ddon_emit_0x01ba8800 __attribute__((used)) = &sSound::setIsStereoLFE;

static auto ddon_emit_0x01ba7860 __attribute__((used)) = &sSound::getIs51SourceDiffuse;

static auto ddon_emit_0x01ba8810 __attribute__((used)) = &sSound::setIs51SourceDiffuse;

static auto ddon_emit_0x01ba8820 __attribute__((used)) = &sSound::getStreamSilentDecectionThreshold;

static auto ddon_emit_0x01ba8840 __attribute__((used)) = &sSound::setStreamSilentDecectionThreshold;

__attribute__((weak)) void sSound::setEncPath(MT_CHAR* pchar, sSound::ENC_SOUND_KIND encKind) {
}

bool sSound::getIsStreamSourcePackage() {
    return mIsStreamSourcePackage;
}

__attribute__((weak)) void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestSe")
    /* stub */
}

__attribute__((weak)) void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestSe")
    /* stub */
}

__attribute__((weak)) void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestSe")
    /* stub */
}

__attribute__((weak)) void sSound::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const uCoord* pCoord, s32 jointNo, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestSe")
    /* stub */
}

__attribute__((weak)) void sSound::stopSe(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::stopSe")
    /* stub */
}

__attribute__((weak)) void sSound::keyOffSe(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::keyOffSe")
    /* stub */
}

__attribute__((weak)) void sSound::stopSeCompel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::stopSeCompel")
    /* stub */
}

__attribute__((weak)) void sSound::setSePosition(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, bool isLink) {
    DDON_STUB("sSound::setSePosition")
    /* stub */
}

__attribute__((weak)) void sSound::setSeVolumeRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink, u32 volMode) {
    f32 floatVol = volMode == 0 ? volume
        : (volume <= -96.0f ? 0.0f : powf(10.0f, volume / 20.0f));
    
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(floatVol),
        isLink, static_cast<ENTRY_COMMAND>(6), 3, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSeVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    DDON_STUB("sSound::setSeVolumeRatio")
    /* stub */
}

__attribute__((weak)) void sSound::setSeEffectVolumeRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink, u32 volMode) {
    f32 floatVol = (volMode == VOLUME_MODE_FLOAT) ? volume : ((volume <= -96.0f) ? 0.0f : powf(10.0f, volume / 20.0f));
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(floatVol), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EFFECT_VOLUME_REL, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSeEffectVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EFFECT_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSeVolumeOfAllRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_SET_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSePitchAbs(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch, bool isLink) {
    DDON_STUB("sSound::setSePitchAbs")
    /* stub */
}

__attribute__((weak)) void sSound::setSePitchRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(pitch),
        isLink, static_cast<ENTRY_COMMAND>(6), 11, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSeMultiListeningIndex(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 indexBit, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(indexBit), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_MULTI_LISTENING, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSeWorkArea(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 no, intptr val, bool isLink) {
    DDON_STUB("sSound::setSeWorkArea")
    /* stub */
}

__attribute__((weak)) void sSound::setSeExtractParam(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::SOUND_EXTRACT_PARAM param, bool isLink) {
    DDON_STUB("sSound::setSeExtractParam")
    /* stub */
}

__attribute__((weak)) void sSound::setSeCenterVolume(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 centervol, bool isLink) {
    DDON_STUB("sSound::setSeCenterVolume")
    /* stub */
}

__attribute__((weak)) s32 sSound::getSeFreeArea(rSoundRequest* pRequest, const u32 reqNo, const u32 freeAreaNo) {
    DDON_STUB("sSound::getSeFreeArea")
    return {};
}

__attribute__((weak)) void sSound::setSePositionOffset(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& offset, bool isLink) {
    DDON_STUB("sSound::setSePositionOffset")
    /* stub */
}

__attribute__((weak)) void sSound::setSeVolumeCurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 id, bool isLink) {
    DDON_STUB("sSound::setSeVolumeCurveID")
    /* stub */
}

__attribute__((weak)) void sSound::setSeEffectCurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 id, bool isLink) {
    DDON_STUB("sSound::setSeEffectCurveID")
    /* stub */
}

__attribute__((weak)) void sSound::setSeDirectionalCurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 id, bool isLink) {
    DDON_STUB("sSound::setSeDirectionalCurveID")
    /* stub */
}

__attribute__((weak)) void sSound::setSeEqIndex(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 index, bool isLink) {
    DDON_STUB("sSound::setSeEqIndex")
    /* stub */
}

__attribute__((weak)) void sSound::setSeLFEVolumeRel(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink, u32 volMode) {
    DDON_STUB("sSound::setSeLFEVolumeRel")
    /* stub */
}

__attribute__((weak)) void sSound::setSeLFEVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_LFE_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setSeLFECurveID(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 index, bool isLink) {
    setSeEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(index), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_LFECURVEID, nullptr, nullptr, nullptr);
}

__attribute__((weak)) u32 sSound::getSeStatus(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    DDON_STUB("sSound::getSeStatus")
    return {};
}

__attribute__((weak)) bool sSound::getSeIsLoop(rSoundRequest* pRequest, const u32 reqNo) {
    DDON_STUB("sSound::getSeIsLoop")
    return {};
}

static auto ddon_emit_0x01ba87c0 __attribute__((used)) = &sSound::getSeVoiceNum;

void sSound::setSeVoiceNum(const u32 seVoiceNum) {
    // Approximate from the ELF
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

static auto ddon_emit_0x01ba8780 __attribute__((used)) = &sSound::getSeLinkMax;

static auto ddon_emit_0x01ba8790 __attribute__((used)) = &sSound::setSeLinkMax;

static auto ddon_emit_0x01ba87e0 __attribute__((used)) = &sSound::getSeEntryNum;

__attribute__((weak)) void sSound::setSeEntryNum(const u32 seEntryNum) {
    DDON_STUB("sSound::setSeEntryNum")
    /* stub */
}

__attribute__((weak)) void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestStream")
    /* stub */
}

__attribute__((weak)) void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestStream")
    /* stub */
}

__attribute__((weak)) void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestStream")
    /* stub */
}

__attribute__((weak)) void sSound::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const uCoord* pCoord, s32 jointNo, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSound::requestStream")
    /* stub */
}

__attribute__((weak)) void sSound::stopStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::stopStream")
    /* stub */
}

__attribute__((weak)) void sSound::stopStreamCompel(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::stopStreamCompel")
    /* stub */
}

__attribute__((weak)) void sSound::fadeOutStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeOutTime, bool isLink) {
    DDON_STUB("sSound::fadeOutStream")
    /* stub */
}

__attribute__((weak)) void sSound::pauseStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::pauseStream")
    /* stub */
}

__attribute__((weak)) void sSound::resumeStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, bool isLink) {
    DDON_STUB("sSound::resumeStream")
    /* stub */
}

__attribute__((weak)) void sSound::setStreamPosition(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, bool isLink) {
    DDON_STUB("sSound::setStreamPosition")
    /* stub */
}

__attribute__((weak)) void sSound::setStreamVolumeRatio(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    DDON_STUB("sSound::setStreamVolumeRatio")
    /* stub */
}

__attribute__((weak)) void sSound::setStreamEffectVolumeRatio(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_EFFECT_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setStreamFadeIn(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeInTime, f32 volume, f32 efcSend, f32 lfeSend, bool isLink, u32 volMode) {
    DDON_STUB("sSound::setStreamFadeIn")
    /* stub */
}

__attribute__((weak)) void sSound::setStreamPitchRel(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(pitch),
        isLink, static_cast<ENTRY_COMMAND>(6), 11, nullptr, nullptr, nullptr);
}

__attribute__((weak)) void sSound::setStreamPlayPosition(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 playPositionSample, bool isLink) {
    DDON_STUB("sSound::setStreamPlayPosition")
    /* stub */
}

__attribute__((weak)) s32 sSound::getStreamFreeArea(rSoundStreamRequest* pRequest, const u32 reqNo, const u32 freeAreaNo) {
    DDON_STUB("sSound::getStreamFreeArea")
    return {};
}

__attribute__((weak)) u32 sSound::getStreamCurrentPlayPosition(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    DDON_STUB("sSound::getStreamCurrentPlayPosition")
    return {};
}

__attribute__((weak)) void sSound::setStreamPositionOffset(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& offset, bool isLink) {
    DDON_STUB("sSound::setStreamPositionOffset")
    /* stub */
}

__attribute__((weak)) void sSound::setStreamLFEVolumeRatio(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    setStreamEntry(pRequest, reqNo, thisId, reinterpret_cast<ControlParam&>(volume), isLink, ENTRY_COMMAND_CONTROL, CONTROL_TYPE_LFE_VOLUME_RATIO, nullptr, nullptr, nullptr);
}

__attribute__((weak)) u32 sSound::getStreamStatus(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId) {
    DDON_STUB("sSound::getStreamStatus")
    return {};
}

static auto ddon_emit_0x01ba87d0 __attribute__((used)) = &sSound::getStreamVoiceNum;

__attribute__((weak)) void sSound::setStreamVoiceNum(const u32 streamVoiceNum) {
    DDON_STUB("sSound::setStreamVoiceNum")
    /* stub */
}

static auto ddon_emit_0x01ba87a0 __attribute__((used)) = &sSound::getStreamLinkMax;

static auto ddon_emit_0x01ba87b0 __attribute__((used)) = &sSound::setStreamLinkMax;

static auto ddon_emit_0x01ba87f0 __attribute__((used)) = &sSound::getStreamEntryNum;

__attribute__((weak)) void sSound::setStreamEntryNum(const u32 streamEntryNum) {
    DDON_STUB("sSound::setStreamEntryNum")
    /* stub */
}

__attribute__((weak)) void sSound::requestExternalVoice(uintptr thisId, u32 bits) {
    DDON_STUB("sSound::requestExternalVoice")
    /* stub */
}

bool sSound::isAvailableWriteExternalVoice(uintptr thisId, u32 threshold) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::enumSeVoice(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, sSound::CALLBACK_FUNC cb, void* pDat) {
    DDON_STUB("sSound::enumSeVoice")
    /* stub */
}

__attribute__((weak)) void sSound::enumStreamVoice(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId, sSound::CALLBACK_FUNC cb, void* pDat) {
    DDON_STUB("sSound::enumStreamVoice")
    /* stub */
}

void sSound::registerExtractPlayCallback(sSound::CALLBACK_FUNC pFunc, void* pArg, uintptr id) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) s32 sSound::findRandomHistory(const rSoundBank* pBank, u16 prog) const {
    DDON_STUB("sSound::findRandomHistory")
    return {};
}

__attribute__((weak)) void sSound::removeRandomHistory(const rSoundBank* pBank, u16 prog) {
    DDON_STUB("sSound::removeRandomHistory")
    /* stub */
}

__attribute__((weak)) void sSound::executeSoundFrame() {
    DDON_STUB("sSound::executeSoundFrame")
    /* stub */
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

__attribute__((weak)) void sSound::extractRequestSe(sSound::SeEntry* pEntry) {
    DDON_STUB("sSound::extractRequestSe")
    /* stub */
}

__attribute__((weak)) void sSound::extractPlaySe(sSound::SeEntry* pEntry) {
    DDON_STUB("sSound::extractPlaySe")
    /* stub */
}

__attribute__((weak)) void sSound::stopExclusiveSeVoice(const rSoundBank* pBank, u32 prog_no, u32 elem_index) {
    DDON_STUB("sSound::stopExclusiveSeVoice")
    /* stub */
}

__attribute__((weak)) bool sSound::checkFlanging(const rSoundBank* pBank, u32 elem_index) const {
    DDON_STUB("sSound::checkFlanging")
    return {};
}

sSound::SeVoice* sSound::getAvailableSeVoice(u8 playPriority, u8 playPrioMode) {
    // Approximate from the ELF
    u32 v0_0 = mSeVoiceNum;
    if (v0_0 != 0) {
        for (unsigned int i0_1 = 0;;) {
            if (mSeVoice[i0_1].mStatus == VOICE_STATUS_STOP) {
                if (mSeVoice[i0_1].mVoiceCommand == VOICE_COMMAND_INIT) {
                    return &mSeVoice[i0_1];
                }
            }
            if ((i0_1 + 1u) < v0_0) {
                i0_1 = i0_1 + 1u;
            } else {
                break;
            }
        }
        if (v0_0 != 0) {
            for (unsigned int i3_1 = 0;;) {
                if (mSeVoice[i3_1].mVoiceCommand == VOICE_COMMAND_STOP) {
                    mSeVoice[i3_1].stop();
                    return &mSeVoice[i3_1];
                } else {
                    if ((i3_1 + 1u) < v0_0) {
                        i3_1 = i3_1 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    SeVoice* t0 = getLowPrioritySeVoice(static_cast<rSoundRequest*>(nullptr), 1u, -1, -1, -1, 0xFFFFFFFFFFFFFFFFul, true);
    if (t0 != nullptr) {
        if (t0->mPriority >= playPriority) {
            if (t0->mPriority == playPriority) {
                if (playPrioMode == 1) {
                    t0->mVoiceCommand = VOICE_COMMAND_STOP;
                    t0->stop();
                    return t0;
                }
            }
            return nullptr;
        } else {
            t0->mVoiceCommand = VOICE_COMMAND_STOP;
            t0->stop();
            return t0;
        }
    } else {
        return nullptr;
    }
}

__attribute__((weak)) bool sSound::extractPlaySeCallback(const rSoundBank::Element* pBankElement, void* p, const u32 count) {
    return mpInstance->executeExtractPlaySe(pBankElement, static_cast<SeExtractParam*>(p), count);
}

__attribute__((weak)) bool sSound::executeExtractPlaySe(const rSoundBank::Element* pBankElement, sSound::SeExtractParam* pParam, const u32 count) {
    DDON_STUB("sSound::executeExtractPlaySe")
    return {};
}

__attribute__((weak)) void sSound::extractStopSe(rSoundRequest* pRequest, rSoundRequest::Element* pRequestElement, uintptr thisId, sSound::STOP_TYPE stopType, const sSound::SeEntryControlParam& SeEntryControlParam) {
    DDON_STUB("sSound::extractStopSe")
    /* stub */
}

__attribute__((weak)) void sSound::extractStopSe(sSound::SeEntry* pEntry) {
    DDON_STUB("sSound::extractStopSe")
    /* stub */
}

__attribute__((weak)) void sSound::extractPauseSe(sSound::SeEntry* pEntry) {
    DDON_STUB("sSound::extractPauseSe")
    /* stub */
}

__attribute__((weak)) void sSound::extractResumeSe(sSound::SeEntry* pEntry) {
    DDON_STUB("sSound::extractResumeSe")
    /* stub */
}

__attribute__((weak)) void sSound::extractControlSe(sSound::SeEntry* pEntry) {
    DDON_STUB("sSound::extractControlSe")
    /* stub */
}

__attribute__((weak)) void sSound::extractRequestStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractRequestStream")
    /* stub */
}

__attribute__((weak)) s32 sSound::extractPlayStream(sSound::StreamEntry* pEntry, rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, s32 entryReqNo, sSound::StreamEntryControlParam* pStreamEntryControlParam) {
    DDON_STUB("sSound::extractPlayStream")
    return {};
}

__attribute__((weak)) void sSound::extractStopStream(rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, uintptr thisId, sSound::STOP_TYPE stopType, const sSound::StreamEntryControlParam& StreamEntryControlParam) {
    DDON_STUB("sSound::extractStopStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractStopStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractStopStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractPauseStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractPauseStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractResumeStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractResumeStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractResumeStream(rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, uintptr thisId, const sSound::StreamEntryControlParam& StreamEntryControlParam) {
    DDON_STUB("sSound::extractResumeStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractControlStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractControlStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractFadeStream(sSound::StreamEntry* pEntry) {
    DDON_STUB("sSound::extractFadeStream")
    /* stub */
}

__attribute__((weak)) void sSound::extractFadeStream(rSoundStreamRequest* pRequest, rSoundStreamRequest::Element* pRequestElement, uintptr thisId, u32 fadeType, const sSound::StreamEntryControlParam& StreamEntryControlParam) {
    DDON_STUB("sSound::extractFadeStream")
    /* stub */
}

__attribute__((weak)) void sSound::updateSpeakerAngle() {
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

__attribute__((weak)) sSound::SeVoice* sSound::getLowPrioritySeVoice(rSoundRequest* pRequest, u32 global, s32 ID_1, s32 ID_2, s32 ID_3, uintptr thisId, bool isRelease) {
    DDON_STUB("sSound::getLowPrioritySeVoice")
    return nullptr;
}

__attribute__((weak)) sSound::StreamVoice* sSound::getLowPriorityStreamVoice(rSoundStreamRequest* pRequest, u32 global, s32 ID_1, s32 ID_2, s32 ID_3, uintptr thisId, bool isRelease) {
    DDON_STUB("sSound::getLowPriorityStreamVoice")
    return nullptr;
}

__attribute__((weak)) void sSound::setSeEntry(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, sSound::ControlParam& param, bool isLink, sSound::ENTRY_COMMAND entryCommand, u32 entryType, sSound::CALLBACK_FUNC cb, void* arg, void* pNativeParam) {
    DDON_STUB("sSound::setSeEntry")
    /* stub */
}

__attribute__((weak)) void sSound::setStreamEntry(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId, sSound::ControlParam& param, bool isLink, sSound::ENTRY_COMMAND entryCommand, u32 entryType, sSound::CALLBACK_FUNC cb, void* arg, void* pNativeParam) {
    DDON_STUB("sSound::setStreamEntry")
    /* stub */
}

__attribute__((weak)) void sSound::clearSeEntry() {
    DDON_STUB("sSound::clearSeEntry")
    /* stub */
}

__attribute__((weak)) void sSound::clearStreamEntry() {
    DDON_STUB("sSound::clearStreamEntry")
    /* stub */
}

__attribute__((weak)) void sSound::setVoiceParam(sSound::Voice* pVoice, sSound::Entry* pEntry) {
    DDON_STUB("sSound::setVoiceParam")
    /* stub */
}

__attribute__((weak)) void sSound::getSeEntryControlParamEx(sSound::SeEntryControlParam* pSeEntryControlParam, sSound::SeEntry* pOriginalEntry) {
    DDON_STUB("sSound::getSeEntryControlParamEx")
    /* stub */
}

__attribute__((weak)) void sSound::getStreamEntryControlParamEx(sSound::StreamEntryControlParam* pStreamEntryControlParam, sSound::StreamEntry* pOriginalEntry) {
    DDON_STUB("sSound::getStreamEntryControlParamEx")
    /* stub */
}

__attribute__((weak)) void sSound::updateSeEntryCoord() {
    DDON_STUB("sSound::updateSeEntryCoord")
    /* stub */
}

__attribute__((weak)) void sSound::updateStreamEntryCoord() {
    DDON_STUB("sSound::updateStreamEntryCoord")
    /* stub */
}

rSoundReverb* sSound::getReverbResource() {
    return mReverbResource.mpReverb;
}

__attribute__((weak)) void sSound::setReverbResource(rSoundReverb* pReverb) {
    DDON_STUB("sSound::setReverbResource")
    /* stub */
}

void sSound::setListeningMatrix0(const MtMatrix& listeningMatrix) {
    // Approximate from the ELF
    mListening[0].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[0].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[0].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[0].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[0].ListeningMatrix.m[1].x = listeningMatrix.m[1].x;
    mListening[0].ListeningMatrix.m[1].y = listeningMatrix.m[1].y;
    mListening[0].ListeningMatrix.m[1].z = listeningMatrix.m[1].z;
    mListening[0].ListeningMatrix.m[1].w = listeningMatrix.m[1].w;
    mListening[0].ListeningMatrix.m[2].x = listeningMatrix.m[2].x;
    mListening[0].ListeningMatrix.m[2].y = listeningMatrix.m[2].y;
    mListening[0].ListeningMatrix.m[2].z = listeningMatrix.m[2].z;
    mListening[0].ListeningMatrix.m[2].w = listeningMatrix.m[2].w;
    mListening[0].ListeningMatrix.m[3].x = listeningMatrix.m[3].x;
    mListening[0].ListeningMatrix.m[3].y = listeningMatrix.m[3].y;
    mListening[0].ListeningMatrix.m[3].z = listeningMatrix.m[3].z;
    mListening[0].ListeningMatrix.m[3].w = listeningMatrix.m[3].w;
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[0].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[0].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[0].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[0].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[0].ListeningMatrixInverse.m[1].x = frame104.m[1].x;
    mListening[0].ListeningMatrixInverse.m[1].y = frame104.m[1].y;
    mListening[0].ListeningMatrixInverse.m[1].z = frame104.m[1].z;
    mListening[0].ListeningMatrixInverse.m[1].w = frame104.m[1].w;
    mListening[0].ListeningMatrixInverse.m[2].x = frame104.m[2].x;
    mListening[0].ListeningMatrixInverse.m[2].y = frame104.m[2].y;
    mListening[0].ListeningMatrixInverse.m[2].z = frame104.m[2].z;
    mListening[0].ListeningMatrixInverse.m[2].w = frame104.m[2].w;
    mListening[0].ListeningMatrixInverse.m[3].x = frame104.m[3].x;
    mListening[0].ListeningMatrixInverse.m[3].y = frame104.m[3].y;
    mListening[0].ListeningMatrixInverse.m[3].z = frame104.m[3].z;
    mListening[0].ListeningMatrixInverse.m[3].w = frame104.m[3].w;
    mPanner.updateListenerMatrix(0ul, listeningMatrix);
}

void sSound::setListeningMatrix1(const MtMatrix& listeningMatrix) {
    // Approximate from the ELF
    mListening[1].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[1].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[1].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[1].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[1].ListeningMatrix.m[1].x = listeningMatrix.m[1].x;
    mListening[1].ListeningMatrix.m[1].y = listeningMatrix.m[1].y;
    mListening[1].ListeningMatrix.m[1].z = listeningMatrix.m[1].z;
    mListening[1].ListeningMatrix.m[1].w = listeningMatrix.m[1].w;
    mListening[1].ListeningMatrix.m[2].x = listeningMatrix.m[2].x;
    mListening[1].ListeningMatrix.m[2].y = listeningMatrix.m[2].y;
    mListening[1].ListeningMatrix.m[2].z = listeningMatrix.m[2].z;
    mListening[1].ListeningMatrix.m[2].w = listeningMatrix.m[2].w;
    mListening[1].ListeningMatrix.m[3].x = listeningMatrix.m[3].x;
    mListening[1].ListeningMatrix.m[3].y = listeningMatrix.m[3].y;
    mListening[1].ListeningMatrix.m[3].z = listeningMatrix.m[3].z;
    mListening[1].ListeningMatrix.m[3].w = listeningMatrix.m[3].w;
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[1].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[1].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[1].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[1].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[1].ListeningMatrixInverse.m[1].x = frame104.m[1].x;
    mListening[1].ListeningMatrixInverse.m[1].y = frame104.m[1].y;
    mListening[1].ListeningMatrixInverse.m[1].z = frame104.m[1].z;
    mListening[1].ListeningMatrixInverse.m[1].w = frame104.m[1].w;
    mListening[1].ListeningMatrixInverse.m[2].x = frame104.m[2].x;
    mListening[1].ListeningMatrixInverse.m[2].y = frame104.m[2].y;
    mListening[1].ListeningMatrixInverse.m[2].z = frame104.m[2].z;
    mListening[1].ListeningMatrixInverse.m[2].w = frame104.m[2].w;
    mListening[1].ListeningMatrixInverse.m[3].x = frame104.m[3].x;
    mListening[1].ListeningMatrixInverse.m[3].y = frame104.m[3].y;
    mListening[1].ListeningMatrixInverse.m[3].z = frame104.m[3].z;
    mListening[1].ListeningMatrixInverse.m[3].w = frame104.m[3].w;
    mPanner.updateListenerMatrix(1ul, listeningMatrix);
}

void sSound::setListeningMatrix2(const MtMatrix& listeningMatrix) {
    // Approximate from the ELF
    mListening[2].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[2].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[2].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[2].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[2].ListeningMatrix.m[1].x = listeningMatrix.m[1].x;
    mListening[2].ListeningMatrix.m[1].y = listeningMatrix.m[1].y;
    mListening[2].ListeningMatrix.m[1].z = listeningMatrix.m[1].z;
    mListening[2].ListeningMatrix.m[1].w = listeningMatrix.m[1].w;
    mListening[2].ListeningMatrix.m[2].x = listeningMatrix.m[2].x;
    mListening[2].ListeningMatrix.m[2].y = listeningMatrix.m[2].y;
    mListening[2].ListeningMatrix.m[2].z = listeningMatrix.m[2].z;
    mListening[2].ListeningMatrix.m[2].w = listeningMatrix.m[2].w;
    mListening[2].ListeningMatrix.m[3].x = listeningMatrix.m[3].x;
    mListening[2].ListeningMatrix.m[3].y = listeningMatrix.m[3].y;
    mListening[2].ListeningMatrix.m[3].z = listeningMatrix.m[3].z;
    mListening[2].ListeningMatrix.m[3].w = listeningMatrix.m[3].w;
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[2].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[2].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[2].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[2].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[2].ListeningMatrixInverse.m[1].x = frame104.m[1].x;
    mListening[2].ListeningMatrixInverse.m[1].y = frame104.m[1].y;
    mListening[2].ListeningMatrixInverse.m[1].z = frame104.m[1].z;
    mListening[2].ListeningMatrixInverse.m[1].w = frame104.m[1].w;
    mListening[2].ListeningMatrixInverse.m[2].x = frame104.m[2].x;
    mListening[2].ListeningMatrixInverse.m[2].y = frame104.m[2].y;
    mListening[2].ListeningMatrixInverse.m[2].z = frame104.m[2].z;
    mListening[2].ListeningMatrixInverse.m[2].w = frame104.m[2].w;
    mListening[2].ListeningMatrixInverse.m[3].x = frame104.m[3].x;
    mListening[2].ListeningMatrixInverse.m[3].y = frame104.m[3].y;
    mListening[2].ListeningMatrixInverse.m[3].z = frame104.m[3].z;
    mListening[2].ListeningMatrixInverse.m[3].w = frame104.m[3].w;
    mPanner.updateListenerMatrix(2ul, listeningMatrix);
}

void sSound::setListeningMatrix3(const MtMatrix& listeningMatrix) {
    // Approximate from the ELF
    mListening[3].ListeningMatrix.m[0].x = listeningMatrix.m[0].x;
    mListening[3].ListeningMatrix.m[0].y = listeningMatrix.m[0].y;
    mListening[3].ListeningMatrix.m[0].z = listeningMatrix.m[0].z;
    mListening[3].ListeningMatrix.m[0].w = listeningMatrix.m[0].w;
    mListening[3].ListeningMatrix.m[1].x = listeningMatrix.m[1].x;
    mListening[3].ListeningMatrix.m[1].y = listeningMatrix.m[1].y;
    mListening[3].ListeningMatrix.m[1].z = listeningMatrix.m[1].z;
    mListening[3].ListeningMatrix.m[1].w = listeningMatrix.m[1].w;
    mListening[3].ListeningMatrix.m[2].x = listeningMatrix.m[2].x;
    mListening[3].ListeningMatrix.m[2].y = listeningMatrix.m[2].y;
    mListening[3].ListeningMatrix.m[2].z = listeningMatrix.m[2].z;
    mListening[3].ListeningMatrix.m[2].w = listeningMatrix.m[2].w;
    mListening[3].ListeningMatrix.m[3].x = listeningMatrix.m[3].x;
    mListening[3].ListeningMatrix.m[3].y = listeningMatrix.m[3].y;
    mListening[3].ListeningMatrix.m[3].z = listeningMatrix.m[3].z;
    mListening[3].ListeningMatrix.m[3].w = listeningMatrix.m[3].w;
    MtMatrix frame104(listeningMatrix.inverse());
    mListening[3].ListeningMatrixInverse.m[0].x = frame104.m[0].x;
    mListening[3].ListeningMatrixInverse.m[0].y = frame104.m[0].y;
    mListening[3].ListeningMatrixInverse.m[0].z = frame104.m[0].z;
    mListening[3].ListeningMatrixInverse.m[0].w = frame104.m[0].w;
    mListening[3].ListeningMatrixInverse.m[1].x = frame104.m[1].x;
    mListening[3].ListeningMatrixInverse.m[1].y = frame104.m[1].y;
    mListening[3].ListeningMatrixInverse.m[1].z = frame104.m[1].z;
    mListening[3].ListeningMatrixInverse.m[1].w = frame104.m[1].w;
    mListening[3].ListeningMatrixInverse.m[2].x = frame104.m[2].x;
    mListening[3].ListeningMatrixInverse.m[2].y = frame104.m[2].y;
    mListening[3].ListeningMatrixInverse.m[2].z = frame104.m[2].z;
    mListening[3].ListeningMatrixInverse.m[2].w = frame104.m[2].w;
    mListening[3].ListeningMatrixInverse.m[3].x = frame104.m[3].x;
    mListening[3].ListeningMatrixInverse.m[3].y = frame104.m[3].y;
    mListening[3].ListeningMatrixInverse.m[3].z = frame104.m[3].z;
    mListening[3].ListeningMatrixInverse.m[3].w = frame104.m[3].w;
    mPanner.updateListenerMatrix(3ul, listeningMatrix);
}

__attribute__((weak)) MtMatrix sSound::getListeningMatrix0() {
    DDON_STUB("sSound::getListeningMatrix0")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix sSound::getListeningMatrix1() {
    DDON_STUB("sSound::getListeningMatrix1")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix sSound::getListeningMatrix2() {
    DDON_STUB("sSound::getListeningMatrix2")
    __builtin_unreachable();
}

__attribute__((weak)) MtMatrix sSound::getListeningMatrix3() {
    DDON_STUB("sSound::getListeningMatrix3")
    __builtin_unreachable();
}

void sSound::setTotalMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getTotalMasterVolumeDecibel() {
    if (mTotalMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mTotalMasterVolume, 1);
    }
}

void sSound::setSeMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getSeMasterVolumeDecibel() {
    if (mSeMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mSeMasterVolume, 1);
    }
}

void sSound::setBgmMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getBgmMasterVolumeDecibel() {
    if (mBgmMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mBgmMasterVolume, 1);
    }
}

void sSound::setEnvMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getEnvMasterVolumeDecibel() {
    if (mEnvMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mEnvMasterVolume, 1);
    }
}

void sSound::setVoiceMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getVoiceMasterVolumeDecibel() {
    if (mVoiceMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mVoiceMasterVolume, 1);
    }
}

void sSound::setSystemMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getSystemMasterVolumeDecibel() {
    if (mSystemMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mSystemMasterVolume, 1);
    }
}

void sSound::setEventMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getEventMasterVolumeDecibel() {
    if (mEventMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mEventMasterVolume, 1);
    }
}

void sSound::setLFEMasterVolumeDecibel(f32 vol_dB) {
    // Approximate from the ELF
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

f32 sSound::getLFEMasterVolumeDecibel() {
    if (mLFEMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(mLFEMasterVolume, 1);
    }
}

__attribute__((weak)) void sSound::setActiveListening0(bool b) {
    DDON_STUB("sSound::setActiveListening0")
    /* stub */
}

__attribute__((weak)) void sSound::setActiveListening1(bool b) {
    DDON_STUB("sSound::setActiveListening1")
    /* stub */
}

__attribute__((weak)) void sSound::setActiveListening2(bool b) {
    DDON_STUB("sSound::setActiveListening2")
    /* stub */
}

__attribute__((weak)) void sSound::setActiveListening3(bool b) {
    DDON_STUB("sSound::setActiveListening3")
    /* stub */
}

bool sSound::getActiveListening0() {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 291696)) & 1u);
}

bool sSound::getActiveListening1() {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 291696)) & 2) >> 1);
}

bool sSound::getActiveListening2() {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 291696)) & 4) >> 2);
}

bool sSound::getActiveListening3() {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 291696)) & 8) >> 3);
}

__attribute__((weak)) void sSound::setListeningMuteFlag0(bool b) {
}

__attribute__((weak)) void sSound::setListeningMuteFlag1(bool b) {
}

__attribute__((weak)) void sSound::setListeningMuteFlag2(bool b) {
}

__attribute__((weak)) void sSound::setListeningMuteFlag3(bool b) {
}

bool sSound::getListeningMuteFlag0() {
    return false;
}

bool sSound::getListeningMuteFlag1() {
    return false;
}

bool sSound::getListeningMuteFlag2() {
    return false;
}

bool sSound::getListeningMuteFlag3() {
    return false;
}

void sSound::stopAllSe() {
    stopSeCompel(static_cast<rSoundRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

void sSound::stopAllStream() {
    stopStreamCompel(static_cast<rSoundStreamRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

__attribute__((weak)) void sSound::pauseAll() {
    DDON_STUB("sSound::pauseAll")
    /* stub */
}

__attribute__((weak)) void sSound::resumeAll() {
    DDON_STUB("sSound::resumeAll")
    /* stub */
}

__attribute__((weak)) void sSound::resolveEntry() {
    DDON_STUB("sSound::resolveEntry")
    /* stub */
}

__attribute__((weak)) void sSound::updateStreamBuffer() {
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

void sSound::setExternalVoiceRestricted(uintptr thisId, bool restricted) {
    // Approximate from the ELF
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

__attribute__((weak)) MtObject* sSound::MyDTI::newInstance() const {
    DDON_STUB("sSound::MyDTI::newInstance")
    return nullptr;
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

__attribute__((weak)) void sSound::NativeVoice::freeBuffer() {
}

__attribute__((weak)) void sSound::NativeVoice::prepare() {
}

void sSound::NativeVoice::stopCompel() {
    stop();
}

__attribute__((weak)) void sSound::NativeVoice::playExternal() {
}

__attribute__((weak)) void sSound::NativeVoice::stopExternal() {
}

__attribute__((weak)) void sSound::NativeVoice::pauseExternal() {
}

__attribute__((weak)) void sSound::NativeVoice::resumeExternal() {
}

__attribute__((weak)) void sSound::NativeVoice::updateExternal() {
}

__attribute__((weak)) void sSound::NativeVoice::applyFilter() {
}

__attribute__((weak)) void sSound::NativeVoice::updateVolume(sSound::Voice* pVoice) {
}

__attribute__((weak)) void sSound::NativeVoice::updatePan(sSound::Voice* pVoice) {
}

bool sSound::NativeVoice::isPrepared() {
    return true;
}

__attribute__((weak)) void sSound::NativeVoice::shutdown() {
}

__attribute__((weak)) void sSound::NativeVoice::loadBuffer() {
}

__attribute__((weak)) void sSound::NativeVoice::updateBuffer() {
}

__attribute__((weak)) void sSound::NativeVoice::updateCurrentPlayPosition() {
}

__attribute__((weak)) void sSound::NativeVoice::setupForPresetOscillator() {
}

__attribute__((weak)) void sSound::NativeVoice::setupForWaveOscillator() {
}

bool sSound::NativeVoice::openSource() {
    return true;
}

bool sSound::NativeVoice::closeSource() {
    return true;
}

__attribute__((weak)) void sSound::NativeVoice::updatePCMStream() {
}

bool sSound::NativeVoice::isAvailableWrite(u32 threshold) const {
    return false;
}

__attribute__((weak)) void sSound::NativeVoice::write(void* pbuf, u32 size) {
}

__attribute__((weak)) void sSound::NativeVoice::fill() {
}

bool sSound::NativeVoice::isBufferFill() {
    return true;
}

__attribute__((weak)) void sSound::NativeVoice::setVoiceChannelNum(u32 channelNum) {
}

__attribute__((weak)) void sSound::NativeVoice::setWaveInputTypeExternal(s32 type) {
}

__attribute__((weak)) void sSound::NativeVoice::setRestrictedExternal(bool restricted) {
}

s32 sSound::NativeVoice::getPicolaPitchShiftNo() const {
    return -1;
}

__attribute__((weak)) void sSound::NativeVoice::setPicolaPitchShiftNo(s32 no) {
}

s32 sSound::NativeVoice::getSilentDetect(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId) {
    return -1;
}

sSound::Voice::~Voice() {
    if (mpSource == nullptr) {
        return;
    }
    mpSource->release();
    mpSource = nullptr;
}

__attribute__((weak)) void sSound::Voice::init() {
    DDON_STUB("sSound::Voice::init")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::play() {
    if (mStatus == sSound::VOICE_STATUS_STOP) {
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyVolume();
        }
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyPitch();
        }
        mStatus = sSound::VOICE_STATUS_PLAY;
        if (mPauseStatus != 0) {
            mStatus = sSound::VOICE_STATUS_PAUSE;
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->pause();
            }
            alignas(MtPerformanceTimer) char t1[sizeof(MtPerformanceTimer)];
            // workaround
            (new (t1) MtPerformanceTimer(*reinterpret_cast<const MtPerformanceTimer*>(t1)))->start();
            mPauseStartTime = *reinterpret_cast<u32*>(t1 + 0xc);
        }
        mStartTime = sSound::mpInstance->mUpdateTime;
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

__attribute__((weak)) void sSound::Voice::pause() {
    DDON_STUB("sSound::Voice::pause")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::resume() {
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

__attribute__((weak)) void sSound::Voice::update() {
    DDON_STUB("sSound::Voice::update")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::updatePosition() {
    DDON_STUB("sSound::Voice::updatePosition")
    /* stub */
}

void sSound::Voice::updateVolume() {
    // Approximate from the ELF
    bool t0 = mUpdateVolumeTrigger;
    if (!t0) {
        return;
    }
    sSound* t1 = sSound::mpInstance;
    NativeSystem* t2 = t1->mpNativeSystem;
    if (t2 != nullptr) {
        u32 t3 = mCategory;
        f32 t4 = t2->getCategoryMasterVolume(t3, this);
        sSound* t5 = sSound::mpInstance;
        f32 t7 = mVolume;
        f32 t8 = mReverbSendLevel;
        f32 t9 = mRatioVolume;
        f32 t10 = mRatioEffectVolume;
        f32 t11 = mLFEVolume;
        f32 t12 = mRatioLFEVolume;
        f32 t13 = mExtraVolume;
        f32 t14 = (sSound::mpInstance)->mLFEMasterVolume;
        mEffectSendLevel[6] = 0.0f;
        mEffectSendLevel[7] = 0.0f;
        mEffectSendLevel[4] = 0.0f;
        mEffectSendLevel[5] = 0.0f;
        mEffectSendLevel[2] = 0.0f;
        mEffectSendLevel[3] = 0.0f;
        mEffectSendLevel[0] = 0.0f;
        mEffectSendLevel[1] = 0.0f;
        memset(static_cast<void*>(&mSurroundVolume[0][0]), 0, 256ul);
        void* t15 = mpSpeakerSet;
        if (t15 != nullptr) {
            updateVolumeSpeakerSet((t7 * t9) * (t13 * t4), (t8 * t10) * (t13 * t4), t14 * ((t11 * t12) * (t13 * t4)));
            bool t25 = mIsUpdateVolume;
            if (!t25) {
                mUpdateVolumeTrigger = false;
            }
        } else {
            u32 t18 = mChannelNum;
            if (t18 != 6) {
                if (t18 == 2) {
                    updateVolume2ch((t7 * t9) * (t13 * t4), (t8 * t10) * (t13 * t4), t14 * ((t11 * t12) * (t13 * t4)));
                    bool t25 = mIsUpdateVolume;
                    if (!t25) {
                        mUpdateVolumeTrigger = false;
                    }
                } else {
                    if (t18 == 1) {
                        updateVolume1ch((t7 * t9) * (t13 * t4), (t8 * t10) * (t13 * t4), t14 * ((t11 * t12) * (t13 * t4)));
                        bool t25 = mIsUpdateVolume;
                        if (!t25) {
                            mUpdateVolumeTrigger = false;
                        }
                    } else {
                        bool t25 = mIsUpdateVolume;
                        if (!t25) {
                            mUpdateVolumeTrigger = false;
                        }
                    }
                }
            } else {
                updateVolume6ch((t7 * t9) * (t13 * t4), (t8 * t10) * (t13 * t4), t14 * ((t11 * t12) * (t13 * t4)));
                bool t25 = mIsUpdateVolume;
                if (!t25) {
                    mUpdateVolumeTrigger = false;
                }
            }
        }
    } else {
        float t6 = 1.0f;
        f32 t7 = mVolume;
        f32 t8 = mReverbSendLevel;
        f32 t9 = mRatioVolume;
        f32 t10 = mRatioEffectVolume;
        f32 t11 = mLFEVolume;
        f32 t12 = mRatioLFEVolume;
        f32 t13 = mExtraVolume;
        f32 t14 = (sSound::mpInstance)->mLFEMasterVolume;
        mEffectSendLevel[6] = 0.0f;
        mEffectSendLevel[7] = 0.0f;
        mEffectSendLevel[4] = 0.0f;
        mEffectSendLevel[5] = 0.0f;
        mEffectSendLevel[2] = 0.0f;
        mEffectSendLevel[3] = 0.0f;
        mEffectSendLevel[0] = 0.0f;
        mEffectSendLevel[1] = 0.0f;
        memset(static_cast<void*>(&mSurroundVolume[0][0]), 0, 256ul);
        void* t15 = mpSpeakerSet;
        if (t15 != nullptr) {
            updateVolumeSpeakerSet((t6 * t13) * (t7 * t9), (t6 * t13) * (t8 * t10), t14 * ((t6 * t13) * (t11 * t12)));
            bool t25 = mIsUpdateVolume;
            if (!t25) {
                mUpdateVolumeTrigger = false;
            }
        } else {
            u32 t18 = mChannelNum;
            if (t18 != 6) {
                if (t18 == 2) {
                    updateVolume2ch((t6 * t13) * (t7 * t9), (t6 * t13) * (t8 * t10), t14 * ((t6 * t13) * (t11 * t12)));
                    bool t25 = mIsUpdateVolume;
                    if (!t25) {
                        mUpdateVolumeTrigger = false;
                    }
                } else {
                    if (t18 == 1) {
                        updateVolume1ch((t6 * t13) * (t7 * t9), (t6 * t13) * (t8 * t10), t14 * ((t6 * t13) * (t11 * t12)));
                        bool t25 = mIsUpdateVolume;
                        if (!t25) {
                            mUpdateVolumeTrigger = false;
                        }
                    } else {
                        bool t25 = mIsUpdateVolume;
                        if (!t25) {
                            mUpdateVolumeTrigger = false;
                        }
                    }
                }
            } else {
                updateVolume6ch((t6 * t13) * (t7 * t9), (t6 * t13) * (t8 * t10), t14 * ((t6 * t13) * (t11 * t12)));
                bool t25 = mIsUpdateVolume;
                if (!t25) {
                    mUpdateVolumeTrigger = false;
                }
            }
        }
    }
}

bool sSound::Voice::isRequestIdMatching(uintptr requestID, u32 global, s32 ID_1, s32 ID_2, s32 ID_3, uintptr thisId) {
    // Approximate from the ELF
    if (mStatus != sSound::VOICE_STATUS_STOP) {
        if (mVoiceCommand == sSound::VOICE_COMMAND_STOP) {
            return false;
        } else {
            if (global != 0) {
                if (mGlobal != 0) {
                    if (global != 3) {
                        if (global == 2) {
                            return (((((thisId == 0xFFFFFFFFFFFFFFFFul) || (thisId == mThisId)) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 4;
                        } else {
                            if (global == 1) {
                                return ((((mID_1 == ID_1) || (ID_1 == -1)) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 3;
                            } else {
                                return false;
                            }
                        }
                    } else {
                        if (mGlobal == 3) {
                            return (((((requestID == 0) || (requestID == mRequestId)) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 4;
                        } else {
                            return false;
                        }
                    }
                } else {
                    return ((((((requestID == 0) || (requestID == mRequestId)) + ((thisId == 0xFFFFFFFFFFFFFFFFul) || (thisId == mThisId))) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 5;
                }
            } else {
                return ((((((requestID == 0) || (requestID == mRequestId)) + ((thisId == 0xFFFFFFFFFFFFFFFFul) || (thisId == mThisId))) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 5;
            }
        }
    } else {
        if ((static_cast<unsigned long>(mVoiceCommand) | 4) == 5) {
            if (global != 0) {
                if (mGlobal != 0) {
                    if (global != 3) {
                        if (global == 2) {
                            return (((((thisId == 0xFFFFFFFFFFFFFFFFul) || (thisId == mThisId)) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 4;
                        } else {
                            if (global == 1) {
                                return ((((mID_1 == ID_1) || (ID_1 == -1)) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 3;
                            } else {
                                return false;
                            }
                        }
                    } else {
                        if (mGlobal == 3) {
                            return (((((requestID == 0) || (requestID == mRequestId)) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 4;
                        } else {
                            return false;
                        }
                    }
                } else {
                    return ((((((requestID == 0) || (requestID == mRequestId)) + ((thisId == 0xFFFFFFFFFFFFFFFFul) || (thisId == mThisId))) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 5;
                }
            } else {
                return ((((((requestID == 0) || (requestID == mRequestId)) + ((thisId == 0xFFFFFFFFFFFFFFFFul) || (thisId == mThisId))) + ((mID_1 == ID_1) || (ID_1 == -1))) + ((mID_2 == ID_2) || (ID_2 == -1))) + ((mID_3 == ID_3) || (ID_3 == -1))) == 5;
            }
        } else {
            return false;
        }
    }
}

__attribute__((weak)) void sSound::Voice::freeVoice() {
    DDON_STUB("sSound::Voice::freeVoice")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::updateVolume1ch(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolume1ch")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::updateVolume2ch(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolume2ch")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::updateVolume6ch(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolume6ch")
    /* stub */
}

__attribute__((weak)) void sSound::Voice::updateVolumeSpeakerSet(f32 dry_vol, f32 efc_vol, f32 lfe_vol) {
    DDON_STUB("sSound::Voice::updateVolumeSpeakerSet")
    /* stub */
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

__attribute__((weak)) s32 sSound::VoiceAccessor::getFreeArea(u32 no) const {
    DDON_STUB("sSound::VoiceAccessor::getFreeArea")
    return {};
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

__attribute__((weak)) MtVector3 sSound::VoiceAccessor::getWorldSpeakerPosition(u32 spk_num, s32 listeningIndex) const {
    DDON_STUB("sSound::VoiceAccessor::getWorldSpeakerPosition")
    __builtin_unreachable();
}

__attribute__((weak)) void sSound::VoiceAccessor::setIntersectVolume(f32 intersectVolume, s32 listeningIndex, u32 volMode) {
    DDON_STUB("sSound::VoiceAccessor::setIntersectVolume")
    /* stub */
}

__attribute__((weak)) f32 sSound::VoiceAccessor::getSpeakerIntersectVolume(u32 speakerIndex, s32 listeningIndex, u32 volMode) {
    DDON_STUB("sSound::VoiceAccessor::getSpeakerIntersectVolume")
    return {};
}

__attribute__((weak)) void sSound::VoiceAccessor::setSpeakerIntersectVolume(f32 intersectVolume, u32 speakerIndex, s32 listeningIndex, u32 volMode) {
    DDON_STUB("sSound::VoiceAccessor::setSpeakerIntersectVolume")
    /* stub */
}

__attribute__((noinline)) sSound::NativeSystem::~NativeSystem() {
    DDON_STUB("sSound::NativeSystem::~NativeSystem")
    /* stub */
}

void sSound::NativeSystem::updateExecute() {
    sceKernelUsleep(20000u);
}

void sSound::NativeSystem::loadExecute() {
    sceKernelUsleep(50000u);
}

void sSound::NativeSystem::updateVoice() {
    // Approximate from the ELF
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

__attribute__((weak)) f32 sSound::NativeSystem::getCategoryMasterVolume(u32 category, const sSound::Voice* pVoice) {
    DDON_STUB("sSound::NativeSystem::getCategoryMasterVolume")
    return {};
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

__attribute__((weak)) void sSound::NativeSystem::setPICOLAPitchShiftEnable(bool b) {
    DDON_STUB("sSound::NativeSystem::setPICOLAPitchShiftEnable")
    /* stub */
}

void sSound::NativeSystem::initPICOLAPitchShift() {
    mPICOLAPitchShiftEnable = false;
    mPICOLAPitchShiftFreeAreaNo = -1;
    mpPICOLAPitchShift[3] = nullptr;
    mpPICOLAPitchShift[2] = nullptr;
    mpPICOLAPitchShift[1] = nullptr;
    mpPICOLAPitchShift[0] = nullptr;
}

__attribute__((weak)) void sSound::NativeSystem::releasePICOLAPitchShift() {
    DDON_STUB("sSound::NativeSystem::releasePICOLAPitchShift")
    /* stub */
}

bool sSound::NativeSystem::checkPICOLAPitchShift(s32 picolaPitchShiftNo, rSoundSource* pSource) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::NativeSystem::setupPICOLAPitchShift(sSound::StreamVoice* pStreamVoice) {
    DDON_STUB("sSound::NativeSystem::setupPICOLAPitchShift")
    /* stub */
}

bool sSound::NativeSystem::preparePICOLAPitchShift(s32 picolaPitchShiftNo, rSoundSource* pSource, u32 startPosition) {
    // Approximate from the ELF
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

void sSound::NativeSystem::picolaProcessLock(u32 index) {
    // Approximate from the ELF
    if (mpPICOLAPitchShift[index] == nullptr) {
        return;
    }
    if (scePthreadMutexLock(&mpPICOLAPitchShift[index]->mProcessSection.mCSection) != 0) {
        abort();
    }
}

void sSound::NativeSystem::picolaProcessUnLock(u32 index) {
    // Approximate from the ELF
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

sSound::StreamVoice::~StreamVoice() {
    DDON_STUB("sSound::StreamVoice::~StreamVoice")
    /* stub */
}

__attribute__((weak)) void sSound::StreamVoice::play() {
    DDON_STUB("sSound::StreamVoice::play")
    /* stub */
}

void sSound::StreamVoice::stop() {
    // Approximate from the ELF
    if (static_cast<unsigned int>(mStatus - 1) <= 2) {
        mEffectSendLevel[6] = 0.0f;
        mEffectSendLevel[7] = 0.0f;
        mEffectSendLevel[4] = 0.0f;
        mEffectSendLevel[5] = 0.0f;
        mEffectSendLevel[2] = 0.0f;
        mEffectSendLevel[3] = 0.0f;
        mEffectSendLevel[0] = 0.0f;
        mEffectSendLevel[1] = 0.0f;
        memset(static_cast<void*>(&mSurroundVolume[0][0]), 0, 256ul);
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->applyVolume();
        }
        mStatus = sSound::VOICE_STATUS_STOPPING;
    }
}

__attribute__((weak)) void sSound::StreamVoice::update() {
    DDON_STUB("sSound::StreamVoice::update")
    /* stub */
}

__attribute__((weak)) void sSound::StreamVoice::resume() {
    DDON_STUB("sSound::StreamVoice::resume")
    /* stub */
}

__attribute__((weak)) void sSound::StreamVoice::fadeControl() {
    DDON_STUB("sSound::StreamVoice::fadeControl")
    /* stub */
}

__attribute__((weak)) void sSound::StreamVoice::setFadeParam(u32 fadeType, u32 fadeTime, f32 volume, f32 effectSend, f32 lfeSend) {
    DDON_STUB("sSound::StreamVoice::setFadeParam")
    /* stub */
}

rSoundStreamRequest* sSound::StreamVoice::getRequest() const {
    return mpStreamRequest;
}

__attribute__((weak)) void sSound::StreamVoice::loadBuffer() {
    DDON_STUB("sSound::StreamVoice::loadBuffer")
    /* stub */
}

__attribute__((weak)) void sSound::StreamVoice::executeCommand() {
    DDON_STUB("sSound::StreamVoice::executeCommand")
    /* stub */
}

void sSound::StreamVoice::setup() {
    // Approximate from the ELF
    if (mMarkerValue != 0xFFFFFFFFu) {
        if (mMarkerType != 0) {
            if (mMarkerType == 1) {
                u16 t0 = mpSource->getMarkerIndexFromSamplePos(mMarkerValue);
                mMarkerIndex = t0;
                u32 t2 = mpSource->getSamplePosFromMarkerIndex(t0);
                mStartPosition = t2;
                mCurrentPlayPosition = mStartPosition;
                if (mpNativeVoice != nullptr) {
                    mpNativeVoice->setupVoice(static_cast<Voice*>(this));
                    mpNativeVoice->updateVoiceParams(static_cast<Voice*>(this));
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->applyVolume();
                        if (mpNativeVoice != nullptr) {
                            mpNativeVoice->applyPitch();
                            if (mpNativeVoice != nullptr) {
                                mpNativeVoice->applyFilter();
                            }
                        }
                    }
                }
                mIsStopped = false;
            } else {
                if (mMarkerType == 2) {
                    mMarkerIndex = static_cast<unsigned short>(mMarkerValue);
                    u32 t2 = mpSource->getSamplePosFromMarkerIndex(static_cast<unsigned short>(mMarkerValue));
                    mStartPosition = t2;
                    mCurrentPlayPosition = mStartPosition;
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->setupVoice(static_cast<Voice*>(this));
                        mpNativeVoice->updateVoiceParams(static_cast<Voice*>(this));
                        if (mpNativeVoice != nullptr) {
                            mpNativeVoice->applyVolume();
                            if (mpNativeVoice != nullptr) {
                                mpNativeVoice->applyPitch();
                                if (mpNativeVoice != nullptr) {
                                    mpNativeVoice->applyFilter();
                                }
                            }
                        }
                    }
                    mIsStopped = false;
                } else {
                    u32 t2 = mpSource->getSamplePosFromMarkerIndex(mMarkerIndex);
                    mStartPosition = t2;
                    mCurrentPlayPosition = mStartPosition;
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->setupVoice(static_cast<Voice*>(this));
                        mpNativeVoice->updateVoiceParams(static_cast<Voice*>(this));
                        if (mpNativeVoice != nullptr) {
                            mpNativeVoice->applyVolume();
                            if (mpNativeVoice != nullptr) {
                                mpNativeVoice->applyPitch();
                                if (mpNativeVoice != nullptr) {
                                    mpNativeVoice->applyFilter();
                                }
                            }
                        }
                    }
                    mIsStopped = false;
                }
            }
        } else {
            u16 t1 = mpSource->getMarkerIndexFromID(static_cast<unsigned short>(mMarkerValue));
            mMarkerIndex = t1;
            u32 t2 = mpSource->getSamplePosFromMarkerIndex(t1);
            mStartPosition = t2;
            mCurrentPlayPosition = mStartPosition;
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->setupVoice(static_cast<Voice*>(this));
                mpNativeVoice->updateVoiceParams(static_cast<Voice*>(this));
                if (mpNativeVoice != nullptr) {
                    mpNativeVoice->applyVolume();
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->applyPitch();
                        if (mpNativeVoice != nullptr) {
                            mpNativeVoice->applyFilter();
                        }
                    }
                }
            }
            mIsStopped = false;
        }
    } else {
        mCurrentPlayPosition = mStartPosition;
        if (mpNativeVoice != nullptr) {
            mpNativeVoice->setupVoice(static_cast<Voice*>(this));
            mpNativeVoice->updateVoiceParams(static_cast<Voice*>(this));
            if (mpNativeVoice != nullptr) {
                mpNativeVoice->applyVolume();
                if (mpNativeVoice != nullptr) {
                    mpNativeVoice->applyPitch();
                    if (mpNativeVoice != nullptr) {
                        mpNativeVoice->applyFilter();
                    }
                }
            }
        }
        mIsStopped = false;
    }
}

__attribute__((weak)) void sSound::StreamVoice::freeVoice() {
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

sSound::SeVoice::~SeVoice() {
    DDON_STUB("sSound::SeVoice::~SeVoice")
    /* stub */
}

__attribute__((weak)) void sSound::SeVoice::prepare(u32 prog_no, u32 elem_index, u32 vel, u32 key) {
    DDON_STUB("sSound::SeVoice::prepare")
    /* stub */
}

__attribute__((weak)) void sSound::SeVoice::play() {
    DDON_STUB("sSound::SeVoice::play")
    /* stub */
}

__attribute__((weak)) void sSound::SeVoice::stop() {
    DDON_STUB("sSound::SeVoice::stop")
    /* stub */
}

__attribute__((weak)) void sSound::SeVoice::update() {
    DDON_STUB("sSound::SeVoice::update")
    /* stub */
}

rSoundRequest* sSound::SeVoice::getRequest() const {
    return mpRequest;
}

__attribute__((weak)) void sSound::SeVoice::applyEnvelope() {
    DDON_STUB("sSound::SeVoice::applyEnvelope")
    /* stub */
}

__attribute__((weak)) void sSound::SeVoice::executeCommand() {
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

__attribute__((weak)) void sSound::SeVoice::freeVoice() {
    DDON_STUB("sSound::SeVoice::freeVoice")
    /* stub */
}

__attribute__((weak)) bool sSound::SeVoice::setup() {
    DDON_STUB("sSound::SeVoice::setup")
    return {};
}

__attribute__((weak)) void sSound::SeVoice::setupWithBank(u32 prog_no, u32 elem_index, u32 vel, u32 key) {
    DDON_STUB("sSound::SeVoice::setupWithBank")
    /* stub */
}

__attribute__((weak)) bool sSound::SeVoice::applyAmpEnvelope(const rSoundBank::Element* pe, u32 absolute_time, u32 time) {
    DDON_STUB("sSound::SeVoice::applyAmpEnvelope")
    return {};
}

sSound::ExternalVoice::~ExternalVoice() {
    DDON_STUB("sSound::ExternalVoice::~ExternalVoice")
    /* stub */
}

__attribute__((weak)) bool sSound::ExternalVoice::setup() {
    DDON_STUB("sSound::ExternalVoice::setup")
    return {};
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

void sSound::ExternalVoice::freeResource() {
    if (mpNativeVoice == nullptr) {
        return;
    }
    mpNativeVoice->freeVoice();
}

sSound::UpdateThread::~UpdateThread() {
}

void sSound::UpdateThread::execute(void*) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    DDON_STUB("sSound::ReverbResource::ReverbResource")
    /* stub */
}

sSound::EQResource::EQResource() {
    DDON_STUB("sSound::EQResource::EQResource")
    /* stub */
}

sSound::EQResource::~EQResource() {
    DDON_STUB("sSound::EQResource::~EQResource")
    /* stub */
}

sSound::NativeSystemPS4::~NativeSystemPS4() {
    DDON_STUB("sSound::NativeSystemPS4::~NativeSystemPS4")
    /* stub */
}

__attribute__((weak)) void sSound::NativeSystemPS4::initAudio() {
    DDON_STUB("sSound::NativeSystemPS4::initAudio")
    /* stub */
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::NativeSystemPS4::setRouting(const u32 routing) {
    DDON_STUB("sSound::NativeSystemPS4::setRouting")
    /* stub */
}

u32 sSound::NativeSystemPS4::getRouting() const {
    return static_cast<u32>(mNGS2System.mRoutingIndex);
}

sSound::EFFECT_TYPE sSound::NativeSystemPS4::getFxType(u32 index) const {
    return sSound::FX_REVERB;
}

u32 sSound::NativeSystemPS4::getSystemChannelNum() const {
    return mSystemChannelNum;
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

const MtDTI& sSound::NativeSystemPS4::PS4Property::getDTI() const {
    return sSound::NativeSystemPS4::PS4Property::DTI;
}

void sSound::NativeSystemPS4::PS4Property::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Routing", reinterpret_cast<MT_MFUNC>(&::sSound::NativeSystemPS4::PS4Property::getRouting), reinterpret_cast<MT_MFUNC>(&::sSound::NativeSystemPS4::PS4Property::setRouting), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* sSound::NativeSystemPS4::PS4Property::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

u32 sSound::NativeSystemPS4::PS4Property::getRouting() {
    return (sSound::mpInstance)->mpNativeSystem->getRouting();
}

void sSound::NativeSystemPS4::PS4Property::setRouting(const u32 routing) {
    (sSound::mpInstance)->mpNativeSystem->setRouting(routing);
}

inline sSound::NativeSystemPS4::PS4Property::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSound::NativeSystemPS4::PS4Property::MyDTI sSound::NativeSystemPS4::PS4Property::DTI("sSound::NativeSystemPS4::PS4Property", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* sSound::NativeSystemPS4::PS4Property::MyDTI::newInstance() const {
    return new (16u) sSound::NativeSystemPS4::PS4Property;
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

__attribute__((weak)) void sSound::NativeSystemPS4::ReverbResourceWorkPS4::move(rSoundReverb* pReverb) {
    DDON_STUB("sSound::NativeSystemPS4::ReverbResourceWorkPS4::move")
    /* stub */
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

__attribute__((weak)) void sSound::NativeSystemPS4::EQResourceWorkPS4::move(rSoundEQ* pEQ) {
    DDON_STUB("sSound::NativeSystemPS4::EQResourceWorkPS4::move")
    /* stub */
}

sSound::NGS2System::~NGS2System() {
    DDON_STUB("sSound::NGS2System::~NGS2System")
    /* stub */
}

__attribute__((weak)) bool sSound::NGS2System::init(const sSound::NGS2System::ROUTING routingIndex) {
    DDON_STUB("sSound::NGS2System::init")
    return {};
}

__attribute__((weak)) bool sSound::NGS2System::final() {
    DDON_STUB("sSound::NGS2System::final")
    return {};
}

__attribute__((weak)) void sSound::NGS2System::update() {
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::NGS2System::setRouting(const u32 routingIndex) {
    DDON_STUB("sSound::NGS2System::setRouting")
    /* stub */
}

__attribute__((weak)) s32 sSound::NGS2System::memAlloc(SceNgs2ContextBufferInfo* pInfo) {
    DDON_STUB("sSound::NGS2System::memAlloc")
    return {};
}

s32 sSound::NGS2System::memFree(SceNgs2ContextBufferInfo* pInfo) {
    if (pInfo != nullptr) {
        MtMemoryAllocator::getAllocator(sSound::DTI)->memFree(pInfo->hostBuffer);
    }
    return 0;
}

sSound::AudioOut::~AudioOut() {
    DDON_STUB("sSound::AudioOut::~AudioOut")
    /* stub */
}

__attribute__((weak)) bool sSound::AudioOut::init() {
    DDON_STUB("sSound::AudioOut::init")
    return {};
}

__attribute__((weak)) bool sSound::AudioOut::final() {
    DDON_STUB("sSound::AudioOut::final")
    return {};
}

__attribute__((weak)) void sSound::AudioOut::executeAudioOut() {
    DDON_STUB("sSound::AudioOut::executeAudioOut")
    /* stub */
}

__attribute__((weak)) void sSound::AudioOut::render() {
    DDON_STUB("sSound::AudioOut::render")
    /* stub */
}

__attribute__((weak)) void sSound::AudioOut::output() {
    DDON_STUB("sSound::AudioOut::output")
    /* stub */
}

__attribute__((weak)) void sSound::AudioOut::upDownMix() {
    DDON_STUB("sSound::AudioOut::upDownMix")
    /* stub */
}

u32 sSound::AudioOut::REQUEST_RESTRICTED = 16;

sSound::AudioOutThread::~AudioOutThread() {
}

__attribute__((weak)) void sSound::AudioOutThread::execute(void* pContext) {
    DDON_STUB("sSound::AudioOutThread::execute")
    /* stub */
}

sSound::AudioOutPort::~AudioOutPort() {
}

sSound::NGS2Routing::~NGS2Routing() {
    DDON_STUB("sSound::NGS2Routing::~NGS2Routing")
    /* stub */
}

__attribute__((weak)) bool sSound::NGS2Routing::init(const u32 outputPort) {
    DDON_STUB("sSound::NGS2Routing::init")
    return {};
}

bool sSound::NGS2Routing::final() {
    // Approximate from the ELF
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

sSound::NGS2VoiceMastering::~NGS2VoiceMastering() {
}

__attribute__((weak)) bool sSound::NGS2VoiceMastering::setupVoice(const SceNgs2Handle voiceHandle) {
    DDON_STUB("sSound::NGS2VoiceMastering::setupVoice")
    return {};
}

void sSound::NGS2Voice::init() {
    mVoiceHandle = 0;
}

__attribute__((weak)) bool sSound::NGS2Voice::play() {
    DDON_STUB("sSound::NGS2Voice::play")
    return {};
}

__attribute__((weak)) bool sSound::NGS2Voice::stop() {
    DDON_STUB("sSound::NGS2Voice::stop")
    return {};
}

__attribute__((weak)) bool sSound::NGS2Voice::pause() {
    DDON_STUB("sSound::NGS2Voice::pause")
    return {};
}

__attribute__((weak)) bool sSound::NGS2Voice::resume() {
    DDON_STUB("sSound::NGS2Voice::resume")
    return {};
}

__attribute__((weak)) bool sSound::NGS2Voice::patch(const SceNgs2Handle destHandle, const u32 port) {
    DDON_STUB("sSound::NGS2Voice::patch")
    return {};
}

__attribute__((weak)) bool sSound::NGS2Voice::setPitch(const f32 pitch) {
    DDON_STUB("sSound::NGS2Voice::setPitch")
    return {};
}

__attribute__((weak)) u32 sSound::NGS2Voice::getStateFlags() {
    DDON_STUB("sSound::NGS2Voice::getStateFlags")
    return {};
}

sSound::NGS2RackMastering::~NGS2RackMastering() {
}

__attribute__((weak)) bool sSound::NGS2Rack::create(const SceNgs2RackOption* pRackOption) {
    DDON_STUB("sSound::NGS2Rack::create")
    return {};
}

__attribute__((weak)) bool sSound::NGS2Rack::destroy() {
    DDON_STUB("sSound::NGS2Rack::destroy")
    return {};
}

sSound::NGS2RackSampler::~NGS2RackSampler() {
}

const rSoundRequest* sSound::SeVoiceAccessor::getRequest() const {
    return static_cast<sSound::SeVoice*>(mpVoice)->mpRequest;
}

sSound::NGS2VoiceSampler::~NGS2VoiceSampler() {
}

void sSound::NGS2VoiceSampler::init() {
    memset(static_cast<void*>(&mVoiceHandle), 0, 216ul);
}

s32 sSound::NGS2VoiceSampler::process(f32* * ppData, const u32 samples, const u32 channels, void* pArg) {
    return 0;
}

__attribute__((weak)) s32 sSound::NGS2VoiceSampler::userFxHandlerByUserFunc(SceNgs2UserFxProcessContext* pContext) {
    DDON_STUB("sSound::NGS2VoiceSampler::userFxHandlerByUserFunc")
    return {};
}

__attribute__((weak)) s32 sSound::NGS2VoiceSubmixer::userFxHandlerByProcessFunc(SceNgs2UserFxProcessContext* pContext) {
    DDON_STUB("sSound::NGS2VoiceSubmixer::userFxHandlerByProcessFunc")
    return {};
}

sSound::NGS2VoiceReverb::~NGS2VoiceReverb() {
}

sSound::NGS2RackSubmixer::~NGS2RackSubmixer() {
}

sSound::NGS2RackReverb::~NGS2RackReverb() {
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

__attribute__((weak)) s32 sSound::NGS2VoiceSubmixerSilentDetectFilter::process(f32* * ppData, const u32 samples, const u32 channels, void* pArg) {
    DDON_STUB("sSound::NGS2VoiceSubmixerSilentDetectFilter::process")
    return {};
}

sSound::NGS2RoutingNoEffect::~NGS2RoutingNoEffect() {
    // Approximate from the ELF
}

__attribute__((weak)) bool sSound::NGS2RoutingNoEffect::init(const u32 outputPort) {
    DDON_STUB("sSound::NGS2RoutingNoEffect::init")
    return {};
}

bool sSound::NGS2RoutingNoEffect::final() {
    // Approximate from the ELF
    (&mRackMastering)->destroy();
    return true;
}

sSound::NGS2RoutingReverbEQ::NGS2RoutingReverbEQ() {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::NGS2RoutingReverbEQ")
    /* stub */
}

__attribute__((noinline)) sSound::NGS2RoutingReverbEQ::~NGS2RoutingReverbEQ() {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::~NGS2RoutingReverbEQ")
    /* stub */
}

__attribute__((weak)) bool sSound::NGS2RoutingReverbEQ::init(const u32 outputPort) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::init")
    return {};
}

bool sSound::NGS2RoutingReverbEQ::final() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::getFX(void* pParam) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::getFX")
    /* stub */
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::setFX(const void* pParam) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::setFX")
    /* stub */
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::addRef(const void* pParam) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::addRef")
    /* stub */
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::releaseRef(const void* pParam) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::releaseRef")
    /* stub */
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::setReverbOutputChannel(const u32 reverbIndex, const u32 speakerIndex, const bool b) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::setReverbOutputChannel")
    /* stub */
}

__attribute__((weak)) bool sSound::NGS2RoutingReverbEQ::getReverbOutputChannel(const u32 reverbIndex, const u32 speakerIndex) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::getReverbOutputChannel")
    return {};
}

SceNgs2Handle sSound::NGS2RoutingReverbEQ::getDstVoiceHandleDry(void* pParam) {
    // Approximate from the ELF
    if (pParam != nullptr) {
        if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 0)) != -1) {
            return mVoiceEQ[static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 0))].mVoiceHandle;
        } else {
            return mVoiceMasterEQ.mVoiceHandle;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) SceNgs2Handle sSound::NGS2RoutingReverbEQ::getDstVoiceHandleWet(void* pParam) {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::getDstVoiceHandleWet")
    return {};
}

__attribute__((weak)) void sSound::NGS2RoutingReverbEQ::setRouting() {
    DDON_STUB("sSound::NGS2RoutingReverbEQ::setRouting")
    /* stub */
}

sSound::NativeVoicePS4::~NativeVoicePS4() {
}

void sSound::NativeVoicePS4::play() {
    // Approximate from the ELF
    (&mVoiceSampler)->play();
}

void sSound::NativeVoicePS4::stop() {
    // Approximate from the ELF
    (&mVoiceSampler)->stop();
}

void sSound::NativeVoicePS4::pause() {
    // Approximate from the ELF
    (&mVoiceSampler)->pause();
}

void sSound::NativeVoicePS4::resume() {
    // Approximate from the ELF
    (&mVoiceSampler)->resume();
}

__attribute__((weak)) void sSound::NativeVoicePS4::updateVoiceParams(sSound::Voice* pVoice) {
    DDON_STUB("sSound::NativeVoicePS4::updateVoiceParams")
    /* stub */
}

__attribute__((weak)) void sSound::NativeVoicePS4::applyVolume() {
    DDON_STUB("sSound::NativeVoicePS4::applyVolume")
    /* stub */
}

void sSound::NativeVoicePS4::applyPitch() {
    // Approximate from the ELF
    (&mVoiceSampler)->setPitch(mPitch);
}

bool sSound::NativeVoicePS4::isEnd() {
    // Approximate from the ELF
    return (&mVoiceSampler)->getStateFlags() == 0;
}

__attribute__((weak)) void sSound::NativeVoicePS4::freeVoice() {
    DDON_STUB("sSound::NativeVoicePS4::freeVoice")
    /* stub */
}

__attribute__((weak)) void sSound::NativeVoicePS4::connectRouting() {
    DDON_STUB("sSound::NativeVoicePS4::connectRouting")
    /* stub */
}

__attribute__((weak)) void sSound::NativeVoicePS4::updateMatrixLevels() {
    DDON_STUB("sSound::NativeVoicePS4::updateMatrixLevels")
    /* stub */
}

sSound::NativeVoiceSePS4::~NativeVoiceSePS4() {
}

__attribute__((weak)) void sSound::NativeVoiceSePS4::init() {
    memset(static_cast<void*>(mMatrixLevels), 0, sizeof(mMatrixLevels) + sizeof(mEffectSendLevel) + sizeof(mChannelNum));
    mPitch = 1.0f;
    memset(static_cast<void*>(&mVoiceSampler.mVoiceHandle), 0, 216ul);
    mpVoice = nullptr;
    mAudioOutPort = AudioOut::AUDIO_OUT_PORT_MAIN;
}

__attribute__((weak)) void sSound::NativeVoiceSePS4::setupVoice(sSound::Voice* pVoice) {
    DDON_STUB("sSound::NativeVoiceSePS4::setupVoice")
    /* stub */
}

sSound::NativeVoiceStreamPS4::~NativeVoiceStreamPS4() {
    DDON_STUB("sSound::NativeVoiceStreamPS4::~NativeVoiceStreamPS4")
    /* stub */
}

__attribute__((weak)) void sSound::NativeVoiceStreamPS4::init() {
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sSound::NativeVoiceStreamPS4::loadBuffer() {
    DDON_STUB("sSound::NativeVoiceStreamPS4::loadBuffer")
    /* stub */
}

__attribute__((weak)) void sSound::NativeVoiceStreamPS4::updateBuffer() {
    DDON_STUB("sSound::NativeVoiceStreamPS4::updateBuffer")
    /* stub */
}

__attribute__((weak)) s32 sSound::NativeVoiceStreamPS4::process(f32* * ppData, const u32 samples, const u32 channels, void* pArg) {
    DDON_STUB("sSound::NativeVoiceStreamPS4::process")
    return {};
}

s32 sSound::NativeVoiceStreamPS4::getPicolaPitchShiftNo() const {
    return mPicolaPitchShiftNo;
}

void sSound::NativeVoiceStreamPS4::setPicolaPitchShiftNo(s32 no) {
    mPicolaPitchShiftNo = no;
}

s32 sSound::NativeVoiceStreamPS4::getSilentDetect(rSoundStreamRequest* pRequest, u32 reqNo, uintptr thisId) {
    // Approximate from the ELF
    if (mpVoice != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpVoice) + 2728);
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
    DDON_STUB("sSound::NativeVoiceExternalPS4::~NativeVoiceExternalPS4")
    /* stub */
}

__attribute__((weak)) void sSound::NativeVoiceExternalPS4::init() {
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

__attribute__((weak)) void sSound::NativeVoiceExternalPS4::playExternal() {
    DDON_STUB("sSound::NativeVoiceExternalPS4::playExternal")
    /* stub */
}

void sSound::NativeVoiceExternalPS4::stopExternal() {
    // Approximate from the ELF
    if (mpVoice == nullptr) {
        return;
    }
    (&mVoiceSampler)->stop();
    mpVoice->mStatus = sSound::VOICE_STATUS_STOP;
    init();
}

void sSound::NativeVoiceExternalPS4::pauseExternal() {
    // Approximate from the ELF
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
    // Approximate from the ELF
    if (mpVoice == nullptr) {
        return;
    }
    if (mpVoice->mStatus != sSound::VOICE_STATUS_PAUSE) {
        return;
    }
    (&mVoiceSampler)->resume();
    mpVoice->mStatus = sSound::VOICE_STATUS_PLAY;
}

__attribute__((weak)) void sSound::NativeVoiceExternalPS4::updateExternal() {
    DDON_STUB("sSound::NativeVoiceExternalPS4::updateExternal")
    /* stub */
}

bool sSound::NativeVoiceExternalPS4::isAvailableWrite(u32 threshold) const {
    return mRemainSize < EXTERNAL_BUFFER_LOWER_SIZE;
}

void sSound::NativeVoiceExternalPS4::write(void* pbuf, u32 size) {
    // Approximate from the ELF
    if (mpBuffer == nullptr) {
        return;
    }
    u32 t0 = EXTERNAL_BUFFER_SIZE;
    u32 t1 = mWritePosition;
    if ((size + t1) < t0) {
        memcpy(static_cast<char*>(mpBuffer) + t1, pbuf, size);
        u32 t2 = mWritePosition;
        mWritePosition = size + t2;
        if (EXTERNAL_BUFFER_SIZE != mWritePosition) {
            mWritePosition = mWritePosition;
        } else {
            mWritePosition = 0;
        }
        if (scePthreadMutexLock(&mRemainSection.mCSection) != 0) {
            abort();
        }
        mRemainSize = size + mRemainSize;
        if (scePthreadMutexUnlock(&mRemainSection.mCSection) != 0) {
            abort();
        }
    } else {
        memcpy(static_cast<char*>(mpBuffer) + t1, pbuf, t0 - t1);
        memcpy(mpBuffer, static_cast<char*>(pbuf) + (t0 - t1), (size - t0) + (t1 * 1u));
        mWritePosition = (size - t0) + t1;
        if (scePthreadMutexLock(&mRemainSection.mCSection) != 0) {
            abort();
        }
        mRemainSize = size + mRemainSize;
        if (scePthreadMutexUnlock(&mRemainSection.mCSection) != 0) {
            abort();
        }
    }
}

void sSound::NativeVoiceExternalPS4::fill() {
    // Approximate from the ELF
    if (mpBuffer == nullptr) {
        return;
    }
    u32 t0 = mWritePosition;
    if (t0 < mReadPosition) {
        u32 t1 = EXTERNAL_BUFFER_SIZE;
        if ((mReadPosition - t0) >= (t1 >> 2)) {
            if ((t0 + 2880u) < t1) {
                memset(static_cast<char*>(mpBuffer) + t0, 0, 2880ul);
                if (EXTERNAL_BUFFER_SIZE != (mWritePosition + 2880u)) {
                    mWritePosition = mWritePosition + 2880u;
                } else {
                    mWritePosition = 0;
                }
            } else {
                memset(static_cast<char*>(mpBuffer) + t0, 0, t1 - t0);
                memset(mpBuffer, 0, ((t0 * 1u) - t1) + 2880u);
                mWritePosition = (t0 - t1) + 2880u;
            }
        }
    } else {
        u32 t2 = EXTERNAL_BUFFER_SIZE;
        if (((mReadPosition - t0) + t2) >= (t2 >> 2)) {
            if ((t0 + 2880u) < t2) {
                memset(static_cast<char*>(mpBuffer) + t0, 0, 2880ul);
                if (EXTERNAL_BUFFER_SIZE != (mWritePosition + 2880u)) {
                    mWritePosition = mWritePosition + 2880u;
                } else {
                    mWritePosition = 0;
                }
            } else {
                memset(static_cast<char*>(mpBuffer) + t0, 0, t2 - t0);
                memset(mpBuffer, 0, ((t0 * 1u) - t2) + 2880u);
                mWritePosition = (t0 - t2) + 2880u;
            }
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

__attribute__((noinline)) sSound::NativeVoicePoolPS4::~NativeVoicePoolPS4() {
    DDON_STUB("sSound::NativeVoicePoolPS4::~NativeVoicePoolPS4")
    /* stub */
}

