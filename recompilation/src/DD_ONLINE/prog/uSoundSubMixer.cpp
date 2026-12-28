// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "uSoundSubMixer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nSound.constants.h"
#include "rSoundSimpleCurve.h"
#include "rSoundSubMixer.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uSoundSubMixer::CurrentSubMixer::CurrentFader::MyDTI::newInstance() const {
    return new (16u) uSoundSubMixer::CurrentSubMixer::CurrentFader;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::createProperty(MtPropertyList& s) {
    this->rSoundSubMixer::Fader::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFaderID", &mFaderID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSendID", &mSendID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mVol", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getVol), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setVol), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mAbs", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getAbs), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setAbs), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S16, "mCurve", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getCurve), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setCurve), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U16, "mTransitionTime", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getTransitionTime), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setTransitionTime), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U16, "mSustainTime", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getSustainTime), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setSustainTime), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U16, "mReleaseTime", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getReleaseTime), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setReleaseTime), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S8, "mEqNo", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getEqNo), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setEqNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S8, "mEffectNo", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::getEffectNo), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::CurrentSubMixer::CurrentFader::setEffectNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

f32 uSoundSubMixer::CurrentSubMixer::CurrentFader::getVol() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaVol[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return rSoundSubMixer::Fader::DEFAULT_VOL;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setVol(f32 vol) {
    if (mpSoundSubMixer != nullptr) {
        mpSoundSubMixer->setCalcFaderVol(mSubMixerIndex, mFaderIndex, vol);
    }
}

bool uSoundSubMixer::CurrentSubMixer::CurrentFader::getAbs() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaAbs[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return false;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setAbs(bool abs) {
    if (mpSoundSubMixer != nullptr) {
        mpSoundSubMixer->setCalcFaderAbs(mSubMixerIndex, mFaderIndex, abs);
    }
}

s16 uSoundSubMixer::CurrentSubMixer::CurrentFader::getCurve() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaCurve[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return -1;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setCurve(s16 curve) {
}

u16 uSoundSubMixer::CurrentSubMixer::CurrentFader::getTransitionTime() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaTransitionTime[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return 0;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setTransitionTime(u16 transitionTime) {
}

u16 uSoundSubMixer::CurrentSubMixer::CurrentFader::getSustainTime() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaSustainTime[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return 0;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setSustainTime(u16 sustainTime) {
}

u16 uSoundSubMixer::CurrentSubMixer::CurrentFader::getReleaseTime() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaReleaseTime[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return 0;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setReleaseTime(u16 releaseTime) {
}

s8 uSoundSubMixer::CurrentSubMixer::CurrentFader::getEqNo() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaEqNo[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return -2;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setEqNo(s8 eqNo) {
    if (mpSoundSubMixer != nullptr) {
        mpSoundSubMixer->setCalcFaderEqNo(mSubMixerIndex, mFaderIndex, eqNo);
    }
}

s8 uSoundSubMixer::CurrentSubMixer::CurrentFader::getEffectNo() {
    if (mpSoundSubMixer != nullptr) {
        if (mSubMixerIndex < mpSoundSubMixer->mCurrentSubMixerNum) {
            if (static_cast<unsigned int>(mFaderIndex) < static_cast<unsigned int>(mpSoundSubMixer->mFaderNum)) {
                return *static_cast<rSoundSubMixer*>(mpSoundSubMixer->mCalcFaderSubMixers.getBuffer()[static_cast<unsigned long>(mFaderIndex) >> 5])->mpaEffectNo[static_cast<unsigned char>(mSubMixerIndex + (mFaderIndex * 8))];
            }
        }
    }
    return -2;
}

void uSoundSubMixer::CurrentSubMixer::CurrentFader::setEffectNo(s8 effectNo) {
    if (mpSoundSubMixer != nullptr) {
        mpSoundSubMixer->setCalcFaderEffectNo(mSubMixerIndex, mFaderIndex, effectNo);
    }
}

MtUI* uSoundSubMixer::CurrentSubMixer::CurrentFader::createUI(MtProperty& prop) {
    return this->rSoundSubMixer::Fader::createUI(prop);
}

MtObject* uSoundSubMixer::CurrentSubMixer::MyDTI::newInstance() const {
    return new (16u) uSoundSubMixer::CurrentSubMixer;
}

void uSoundSubMixer::CurrentSubMixer::add(rSoundSubMixer::Fader* pFader) {
    if (mFaders.size() >= 256) {
        return;
    }
    CurrentFader* t1 = new (16) CurrentFader();
    t1->copyFader(pFader);
    mFaders.add(t1);
}

MtObject* uSoundSubMixer::FaderParam::MyDTI::newInstance() const {
    return new (16u) uSoundSubMixer::FaderParam;
}

void uSoundSubMixer::FaderParam::createProperty(MtPropertyList& s) {
    this->rSoundSubMixer::Fader::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFaderID", &mFaderID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSendID", &mSendID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "OutputVol", &mVol, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEqNo", &mEqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectNo", &mEffectNo, 0u, 0u);
}

MtUI* uSoundSubMixer::FaderParam::createUI(MtProperty& prop) {
    return this->rSoundSubMixer::Fader::createUI(prop);
}

MtObject* uSoundSubMixer::MyDTI::newInstance() const {
    return new (16u) uSoundSubMixer;
}

void* uSoundSubMixer::operator new(size_t sz, u32 align) {
    return uSoundSubMixer::getAllocator()->memAlloc(sz, align, uSoundSubMixer::DTI.getID());
}

uSoundSubMixer::uSoundSubMixer() {
    mpInitSubMixerResource = nullptr;
    mCurveStyle = 1;
    mCalcFaderNum = 0;
    mCurrentSubMixerNum = 0;
    mCalcFaderSubMixerNum = 0;
    mFaderNum = 0;
    mUseFreeAreaNo = -1;
    mIsInitialize = false;
    viewptr_submixer7_faders = nullptr;
    viewptr_submixer6_faders = nullptr;
    viewptr_submixer5_faders = nullptr;
    viewptr_submixer4_faders = nullptr;
    viewptr_submixer3_faders = nullptr;
    viewptr_submixer2_faders = nullptr;
    viewptr_submixer1_faders = nullptr;
    viewptr_submixer0_faders = nullptr;
    mpSimpleCurveResource[3] = nullptr;
    mpSimpleCurveResource[2] = nullptr;
    mpSimpleCurveResource[1] = nullptr;
    mpSimpleCurveResource[0] = nullptr;
    mpSubMixerResource[7] = nullptr;
    mpSubMixerResource[6] = nullptr;
    mpSubMixerResource[5] = nullptr;
    mpSubMixerResource[4] = nullptr;
    mpSubMixerResource[3] = nullptr;
    mpSubMixerResource[2] = nullptr;
    mpSubMixerResource[1] = nullptr;
    mpSubMixerResource[0] = nullptr;
    mReverbPreset[3] = -1;
    mReverbPreset[1] = -1;
    mReverbPreset[2] = -1;
    mEQPreset[8] = -1;
    mReverbPreset[0] = -1;
    mEQPreset[6] = -1;
    mEQPreset[7] = -1;
    mEQPreset[4] = -1;
    mEQPreset[5] = -1;
    mEQPreset[2] = -1;
    mEQPreset[3] = -1;
    mEQPreset[0] = -1;
    mEQPreset[1] = -1;
    mCurrentSubMixers.mAutoDelete = true;
    mCalcFaderSubMixers.mAutoDelete = true;
    mFaderParam.mAutoDelete = true;
    sSound::getInstance()->registerExtractPlayCallback(&::uSoundSubMixer::applyExtractCallback, static_cast<void*>(this), reinterpret_cast<uintptr>(this));
}

void uSoundSubMixer::applyExtractCallback(sSound::VoiceAccessor& va, void* p) {
    uSoundSubMixer* puSoundSubMixer = static_cast<uSoundSubMixer*>(p);
    if (puSoundSubMixer) {
        s8 faderID = puSoundSubMixer->getFaderID(va);
        FaderParam* pFaderParam = puSoundSubMixer->getFaderParamByID(faderID);
        if (pFaderParam) {
            puSoundSubMixer->applyAllParameter(va, pFaderParam);
        }
    }
}

uSoundSubMixer::~uSoundSubMixer() {
    sSound::getInstance()->unregisterExtractPlayCallback(reinterpret_cast<uintptr>(this));
    clear();
}

void uSoundSubMixer::clear() {
    if (mFaderParam.mLength != 0) {
        u32 v0_0 = mFaderParam.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mFaderParam.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mFaderParam.mpArray[i0_3];
                v1_0 = mFaderParam.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFaderParam.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFaderParam.mpArray));
    }
    mFaderParam.mpArray = nullptr;
    mFaderParam.mBufsiz = 0;
    mFaderParam.mLength = 0;
    if (mCalcFaderSubMixers.mLength != 0) {
        u32 v4_0 = mCalcFaderSubMixers.mLength;
        unsigned int i4_3 = 0;
        u32 v5_0;
        for (;;) {
            if (mCalcFaderSubMixers.mpArray[i4_3] == nullptr) {
                v5_0 = v4_0;
            } else {
                delete mCalcFaderSubMixers.mpArray[i4_3];
                v5_0 = mCalcFaderSubMixers.mLength;
            }
            if ((i4_3 + 1u) < v5_0) {
                v4_0 = v5_0;
                i4_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCalcFaderSubMixers.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCalcFaderSubMixers.mpArray));
    }
    mCalcFaderSubMixers.mpArray = nullptr;
    mCalcFaderSubMixers.mBufsiz = 0;
    mCalcFaderSubMixers.mLength = 0;
    if (mCurrentSubMixers.mLength != 0) {
        u32 v8_0 = mCurrentSubMixers.mLength;
        unsigned int i8_3 = 0;
        u32 v9_0;
        for (;;) {
            if (mCurrentSubMixers.mpArray[i8_3] == nullptr) {
                v9_0 = v8_0;
            } else {
                delete mCurrentSubMixers.mpArray[i8_3];
                v9_0 = mCurrentSubMixers.mLength;
            }
            if ((i8_3 + 1u) < v9_0) {
                v8_0 = v9_0;
                i8_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCurrentSubMixers.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCurrentSubMixers.mpArray));
    }
    mCurrentSubMixers.mpArray = nullptr;
    mCurrentSubMixers.mBufsiz = 0;
    mCurrentSubMixers.mLength = 0;
    mCalcSendSubMixer.rSoundSubMixer::clear();
    if (mpSimpleCurveResource[0] != nullptr) {
        mpSimpleCurveResource[0]->cResource::release();
        mpSimpleCurveResource[0] = nullptr;
    }
    if (mpSimpleCurveResource[1] != nullptr) {
        mpSimpleCurveResource[1]->cResource::release();
        mpSimpleCurveResource[1] = nullptr;
    }
    if (mpSimpleCurveResource[2] != nullptr) {
        mpSimpleCurveResource[2]->cResource::release();
        mpSimpleCurveResource[2] = nullptr;
    }
    if (mpSimpleCurveResource[3] != nullptr) {
        mpSimpleCurveResource[3]->cResource::release();
        mpSimpleCurveResource[3] = nullptr;
    }
    if (mpSubMixerResource[0] != nullptr) {
        mpSubMixerResource[0]->cResource::release();
        mpSubMixerResource[0] = nullptr;
    }
    if (mpSubMixerResource[1] != nullptr) {
        mpSubMixerResource[1]->cResource::release();
        mpSubMixerResource[1] = nullptr;
    }
    if (mpSubMixerResource[2] != nullptr) {
        mpSubMixerResource[2]->cResource::release();
        mpSubMixerResource[2] = nullptr;
    }
    if (mpSubMixerResource[3] != nullptr) {
        mpSubMixerResource[3]->cResource::release();
        mpSubMixerResource[3] = nullptr;
    }
    if (mpSubMixerResource[4] != nullptr) {
        mpSubMixerResource[4]->cResource::release();
        mpSubMixerResource[4] = nullptr;
    }
    if (mpSubMixerResource[5] != nullptr) {
        mpSubMixerResource[5]->cResource::release();
        mpSubMixerResource[5] = nullptr;
    }
    if (mpSubMixerResource[6] != nullptr) {
        mpSubMixerResource[6]->cResource::release();
        mpSubMixerResource[6] = nullptr;
    }
    if (mpSubMixerResource[7] != nullptr) {
        mpSubMixerResource[7]->cResource::release();
        mpSubMixerResource[7] = nullptr;
    }
    if (mpInitSubMixerResource != nullptr) {
        mpInitSubMixerResource->release();
        mpInitSubMixerResource = nullptr;
    }
    mCalcFaderNum = 0;
    mCurrentSubMixerNum = 0;
    mCalcFaderSubMixerNum = 0;
    mFaderNum = 0;
}

MtUI* uSoundSubMixer::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSoundSubMixer::createProperty(MtPropertyList& s) {
    cUnit::createProperty(s);
    createPropertyGroupSystemMasterVolume(s);
    createPropertyGroupSubMixerEQ(s);
    createPropertyGroupSubMixerEffect(s);
    createPropertyGroupSubMixerCurveResource(s);
    createPropertyGroupSubMixer(s);
}

void uSoundSubMixer::createPropertyGroupSystemMasterVolume(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Se:", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getSeMasterVolume), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "BGM:", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getBgmMasterVolume), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Vo:", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getVoiceMasterVolume), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Env:", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getEnvMasterVolume), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Sys:", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getSystemMasterVolume), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Event:", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getEventMasterVolume), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void uSoundSubMixer::createPropertyGroupSubMixerCurveResource(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Curve0", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getResourceSimpleCurve0), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::setResourceSimpleCurve0), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Set Resource", static_cast<MT_MFUNC>(&::uSoundSubMixer::mergeSimpleCurve0), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Curve1", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getResourceSimpleCurve1), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::setResourceSimpleCurve1), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Set Resource", static_cast<MT_MFUNC>(&::uSoundSubMixer::mergeSimpleCurve1), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Curve2", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getResourceSimpleCurve2), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::setResourceSimpleCurve2), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Set Resource", static_cast<MT_MFUNC>(&::uSoundSubMixer::mergeSimpleCurve2), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Curve3", "resource", reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::getResourceSimpleCurve3), reinterpret_cast<MT_MFUNC>(&::uSoundSubMixer::setResourceSimpleCurve3), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Set Resource", static_cast<MT_MFUNC>(&::uSoundSubMixer::mergeSimpleCurve3), 0u);
}

void uSoundSubMixer::createPropertyGroupSubMixer(MtPropertyList& s) {
    s << MtProperty(this, "Set Resource All", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixerAll), 0);
    
    if (mCurrentSubMixerNum < 1) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer0), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer0), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer0), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer0), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer0), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer0_faders = &mCurrentSubMixers[0]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer0_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 2) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer1), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer1), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer1), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer1), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer1), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer1_faders = &mCurrentSubMixers[1]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer1_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 3) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer2), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer2), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer2), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer2), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer2), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer2_faders = &mCurrentSubMixers[2]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer2_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 4) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer3), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer3), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer3), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer3), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer3), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer3_faders = &mCurrentSubMixers[3]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer3_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 5) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer4), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer4), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer4), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer4), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer4), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer4_faders = &mCurrentSubMixers[4]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer4_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 6) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer5), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer5), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer5), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer5), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer5), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer5_faders = &mCurrentSubMixers[5]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer5_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 7) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer6), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer6), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer6), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer6), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer6), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer6_faders = &mCurrentSubMixers[6]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer6_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
    
    if (mCurrentSubMixerNum < 8) {
        return;
    }
    s << MtProperty(this, "Resource", "resource", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getResourceSubMixer7), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setResourceSubMixer7), 0, nullptr, nullptr);
    s << MtProperty(this, "Set Resource", static_cast<MT_MFUNC>(&uSoundSubMixer::mergeSubMixer7), 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Active", reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::getIsActiveSubMixer7), reinterpret_cast<MT_MFUNC>(&uSoundSubMixer::setIsActiveSubMixer7), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    viewptr_submixer7_faders = &mCurrentSubMixers[7]->mFaders;
    s << MtProperty(this, "viewptr_submixer_faders", reinterpret_cast<MtObject**>(&viewptr_submixer7_faders), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE, 0);
}

f32 uSoundSubMixer::getSeMasterVolume() {
    if (sSound::getInstance()->mSeMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(sSound::getInstance()->mSeMasterVolume, 1);
    }
}

f32 uSoundSubMixer::getBgmMasterVolume() {
    if (sSound::getInstance()->mBgmMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(sSound::getInstance()->mBgmMasterVolume, 1);
    }
}

f32 uSoundSubMixer::getVoiceMasterVolume() {
    if (sSound::getInstance()->mVoiceMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(sSound::getInstance()->mVoiceMasterVolume, 1);
    }
}

f32 uSoundSubMixer::getEnvMasterVolume() {
    if (sSound::getInstance()->mEnvMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(sSound::getInstance()->mEnvMasterVolume, 1);
    }
}

f32 uSoundSubMixer::getSystemMasterVolume() {
    if (sSound::getInstance()->mSystemMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(sSound::getInstance()->mSystemMasterVolume, 1);
    }
}

f32 uSoundSubMixer::getEventMasterVolume() {
    if (sSound::getInstance()->mEventMasterVolume == 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * _FLog(sSound::getInstance()->mEventMasterVolume, 1);
    }
}

rSoundSimpleCurve* uSoundSubMixer::getResourceSimpleCurve0() {
    return mpSimpleCurveResource[0];
}

void uSoundSubMixer::setResourceSimpleCurve0(rSoundSimpleCurve* res) {
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
    if (mpSimpleCurveResource[0] != nullptr) {
        mpSimpleCurveResource[0]->cResource::release();
        mpSimpleCurveResource[0] = nullptr;
    }
    if (res != nullptr) {
        mpSimpleCurveResource[0] = res;
        res->addRef();
    }
    if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
}

void uSoundSubMixer::mergeSimpleCurve0() {
    rSoundSimpleCurve* v0_10 = mpSimpleCurveResource[0];
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) == 0) {
        if (mCalcFaderSubMixerNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<rSoundSubMixer*>(mCalcFaderSubMixers.getBuffer()[static_cast<int>(i0_3)])->setResourceSimpleCurve(static_cast<u8>(0), v0_10);
                if ((i0_3 + 1u) < mCalcFaderSubMixerNum) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) == 0) {
            return;
        }
    }
    abort();
}

rSoundSimpleCurve* uSoundSubMixer::getResourceSimpleCurve1() {
    return mpSimpleCurveResource[1];
}

void uSoundSubMixer::setResourceSimpleCurve1(rSoundSimpleCurve* res) {
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
    if (mpSimpleCurveResource[1] != nullptr) {
        mpSimpleCurveResource[1]->cResource::release();
        mpSimpleCurveResource[1] = nullptr;
    }
    if (res != nullptr) {
        mpSimpleCurveResource[1] = res;
        res->addRef();
    }
    if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
}

void uSoundSubMixer::mergeSimpleCurve1() {
    rSoundSimpleCurve* v0_10 = mpSimpleCurveResource[1];
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) == 0) {
        if (mCalcFaderSubMixerNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<rSoundSubMixer*>(mCalcFaderSubMixers.getBuffer()[static_cast<int>(i0_3)])->setResourceSimpleCurve(static_cast<u8>(1), v0_10);
                if ((i0_3 + 1u) < mCalcFaderSubMixerNum) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) == 0) {
            return;
        }
    }
    abort();
}

rSoundSimpleCurve* uSoundSubMixer::getResourceSimpleCurve2() {
    return mpSimpleCurveResource[2];
}

void uSoundSubMixer::setResourceSimpleCurve2(rSoundSimpleCurve* res) {
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
    if (mpSimpleCurveResource[2] != nullptr) {
        mpSimpleCurveResource[2]->cResource::release();
        mpSimpleCurveResource[2] = nullptr;
    }
    if (res != nullptr) {
        mpSimpleCurveResource[2] = res;
        res->addRef();
    }
    if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
}

void uSoundSubMixer::mergeSimpleCurve2() {
    rSoundSimpleCurve* v0_10 = mpSimpleCurveResource[2];
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) == 0) {
        if (mCalcFaderSubMixerNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<rSoundSubMixer*>(mCalcFaderSubMixers.getBuffer()[static_cast<int>(i0_3)])->setResourceSimpleCurve(static_cast<u8>(2), v0_10);
                if ((i0_3 + 1u) < mCalcFaderSubMixerNum) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) == 0) {
            return;
        }
    }
    abort();
}

rSoundSimpleCurve* uSoundSubMixer::getResourceSimpleCurve3() {
    return mpSimpleCurveResource[3];
}

void uSoundSubMixer::setResourceSimpleCurve3(rSoundSimpleCurve* res) {
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
    if (mpSimpleCurveResource[3] != nullptr) {
        mpSimpleCurveResource[3]->cResource::release();
        mpSimpleCurveResource[3] = nullptr;
    }
    if (res != nullptr) {
        mpSimpleCurveResource[3] = res;
        res->addRef();
    }
    if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) != 0) {
        abort();
    }
}

void uSoundSubMixer::mergeSimpleCurve3() {
    rSoundSimpleCurve* v0_10 = mpSimpleCurveResource[3];
    if (scePthreadMutexLock(&mSoundSimpleCurveSection.mCSection) == 0) {
        if (mCalcFaderSubMixerNum != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<rSoundSubMixer*>(mCalcFaderSubMixers.getBuffer()[static_cast<int>(i0_3)])->setResourceSimpleCurve(static_cast<u8>(3), v0_10);
                if ((i0_3 + 1u) < mCalcFaderSubMixerNum) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (scePthreadMutexUnlock(&mSoundSimpleCurveSection.mCSection) == 0) {
            return;
        }
    }
    abort();
}

void uSoundSubMixer::mergeSubMixerAll() {
    u32 i = 0;
    if (mCurrentSubMixerNum != 0) {
        do {
            executeMergeSubMixer(static_cast<unsigned char>(i), mpSubMixerResource[i]);
            i += 1u;
        } while (i < mCurrentSubMixerNum);
    }
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer0() {
    if (mCurrentSubMixerNum != 0) {
        return mpSubMixerResource[0];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer0(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(0), res);
}

void uSoundSubMixer::mergeSubMixer0() {
    executeMergeSubMixer(static_cast<u8>(0), mpSubMixerResource[0]);
}

b8 uSoundSubMixer::getIsActiveSubMixer0() {
    if (mCurrentSubMixerNum != 0) {
        return static_cast<rSoundSubMixer*>(*mCurrentSubMixers.getBuffer())->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer0(b8 isActiveSubMixer) {
    this->setSubMixerActivate(0, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer1() {
    if (mCurrentSubMixerNum > 1) {
        return mpSubMixerResource[1];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer1(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(1), res);
}

void uSoundSubMixer::mergeSubMixer1() {
    executeMergeSubMixer(static_cast<u8>(1), mpSubMixerResource[1]);
}

b8 uSoundSubMixer::getIsActiveSubMixer1() {
    if (mCurrentSubMixerNum > 1) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[1])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer1(b8 isActiveSubMixer) {
    this->setSubMixerActivate(1, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer2() {
    if (mCurrentSubMixerNum > 2) {
        return mpSubMixerResource[2];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer2(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(2), res);
}

void uSoundSubMixer::mergeSubMixer2() {
    executeMergeSubMixer(static_cast<u8>(2), mpSubMixerResource[2]);
}

b8 uSoundSubMixer::getIsActiveSubMixer2() {
    if (mCurrentSubMixerNum > 2) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[2])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer2(b8 isActiveSubMixer) {
    this->setSubMixerActivate(2, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer3() {
    if (mCurrentSubMixerNum > 3) {
        return mpSubMixerResource[3];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer3(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(3), res);
}

void uSoundSubMixer::mergeSubMixer3() {
    executeMergeSubMixer(static_cast<u8>(3), mpSubMixerResource[3]);
}

b8 uSoundSubMixer::getIsActiveSubMixer3() {
    if (mCurrentSubMixerNum > 3) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[3])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer3(b8 isActiveSubMixer) {
    this->setSubMixerActivate(3, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer4() {
    if (mCurrentSubMixerNum > 4) {
        return mpSubMixerResource[4];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer4(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(4), res);
}

void uSoundSubMixer::mergeSubMixer4() {
    executeMergeSubMixer(static_cast<u8>(4), mpSubMixerResource[4]);
}

b8 uSoundSubMixer::getIsActiveSubMixer4() {
    if (mCurrentSubMixerNum > 4) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[4])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer4(b8 isActiveSubMixer) {
    this->setSubMixerActivate(4, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer5() {
    if (mCurrentSubMixerNum > 5) {
        return mpSubMixerResource[5];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer5(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(5), res);
}

void uSoundSubMixer::mergeSubMixer5() {
    executeMergeSubMixer(static_cast<u8>(5), mpSubMixerResource[5]);
}

b8 uSoundSubMixer::getIsActiveSubMixer5() {
    if (mCurrentSubMixerNum > 5) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[5])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer5(b8 isActiveSubMixer) {
    this->setSubMixerActivate(5, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer6() {
    if (mCurrentSubMixerNum > 6) {
        return mpSubMixerResource[6];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer6(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(6), res);
}

void uSoundSubMixer::mergeSubMixer6() {
    executeMergeSubMixer(static_cast<u8>(6), mpSubMixerResource[6]);
}

b8 uSoundSubMixer::getIsActiveSubMixer6() {
    if (mCurrentSubMixerNum > 6) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[6])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer6(b8 isActiveSubMixer) {
    this->setSubMixerActivate(6, isActiveSubMixer);
}

rSoundSubMixer* uSoundSubMixer::getResourceSubMixer7() {
    if (mCurrentSubMixerNum > 7) {
        return mpSubMixerResource[7];
    } else {
        return nullptr;
    }
}

void uSoundSubMixer::setResourceSubMixer7(rSoundSubMixer* res) {
    setResourceSubMixer(static_cast<u8>(7), res);
}

void uSoundSubMixer::mergeSubMixer7() {
    executeMergeSubMixer(static_cast<u8>(7), mpSubMixerResource[7]);
}

b8 uSoundSubMixer::getIsActiveSubMixer7() {
    if (mCurrentSubMixerNum > 7) {
        return static_cast<rSoundSubMixer*>(mCurrentSubMixers.getBuffer()[7])->getActive();
    } else {
        return false;
    }
}

void uSoundSubMixer::setIsActiveSubMixer7(b8 isActiveSubMixer) {
    this->setSubMixerActivate(7, isActiveSubMixer);
}

void uSoundSubMixer::move() {
    rSoundSubMixer* pSubMixer;
    rSoundSubMixer::Fader* pFader;
    rSoundSubMixer::Fader* pOutFader;
    uSoundSubMixer::FaderParam* pFaderParam;
    f32 deltaTime;
    u32 faderIndex = 0;
    
    for (u32 i = 0; i < mCalcFaderSubMixerNum; i++) {
        pSubMixer = mCalcFaderSubMixers[i];
        if (pSubMixer->getActive()) {
            pSubMixer->checkCalculationFader();
            pSubMixer->setActive(false);
        }
        deltaTime = (1000.0f / sMain::getInstance()->getFps()) * sMain::getInstance()->getDeltaTime();
        pSubMixer->calcTransition(deltaTime);
        pSubMixer->calcOutput();
        for (u32 j = 0; j < pSubMixer->getFaderSize(); j += MAX_SUBMIXER) {
            pOutFader = pSubMixer->getOutputFader(j);
            pFader = mCalcSendSubMixer.getFader(faderIndex);
            if (pOutFader->getSetFlag()) {
                pFader->copyFaderWoIdStr(pOutFader);
                pOutFader->setSetFlag(false);
                mCalcSendSubMixer.setActive(true);
            }
            faderIndex++;
        }
    }
    
    if (mCalcSendSubMixer.getActive()) {
        mCalcSendSubMixer.checkCalculationFader();
        mCalcSendSubMixer.calcOutput();
        for (u32 i = 0; i < mCalcSendSubMixer.getFaderSize(); i++) {
            pOutFader = mCalcSendSubMixer.getOutputFader(i);
            if (pOutFader->getSetFlag()) {
                pFaderParam = mFaderParam[i];
                pFaderParam->copyFaderWoIdStr(pOutFader);
                pOutFader->setSetFlag(false);
            }
        }
        mCalcSendSubMixer.setActive(false);
    }
    
    applyFaderParameter();
}

void uSoundSubMixer::setUseFreeAreaNo(s8 freeAreaNo) {
    if (freeAreaNo <= 15) {
        mUseFreeAreaNo = freeAreaNo;
    }
}

__attribute__((weak)) bool uSoundSubMixer::initSubMixer(u8 subMixerNum, rSoundSubMixer* pPostSubMixer) {
    DDON_STUB("uSoundSubMixer::initSubMixer")
    return {};
}

void uSoundSubMixer::setPreset() {
    if (mEQPreset[0] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[0]), 0u);
    }
    if (mEQPreset[1] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[1]), 0u);
    }
    if (mEQPreset[2] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[2]), 0u);
    }
    if (mEQPreset[3] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[3]), 0u);
    }
    if (mEQPreset[4] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[4]), 0u);
    }
    if (mEQPreset[5] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[5]), 0u);
    }
    if (mEQPreset[6] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[6]), 0u);
    }
    if (mEQPreset[7] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[7]), 0u);
    }
    if (mEQPreset[8] > -1) {
        sSound::getInstance()->setEQId(static_cast<u32>(mEQPreset[8]), 0u);
    }
    if (mReverbPreset[0] > -1) {
        sSound::getInstance()->setReverbId(static_cast<u32>(mReverbPreset[0]), 0u, 0u);
    }
    if (mReverbPreset[1] > -1) {
        sSound::getInstance()->setReverbId(static_cast<u32>(mReverbPreset[1]), 1u, 0u);
    }
    if (mReverbPreset[2] > -1) {
        sSound::getInstance()->setReverbId(static_cast<u32>(mReverbPreset[2]), 2u, 0u);
    }
    if (mReverbPreset[3] > -1) {
        sSound::getInstance()->setReverbId(static_cast<u32>(mReverbPreset[3]), 3u, 0u);
        return;
    }
}

void uSoundSubMixer::mergeSubMixer(u8 subMixerIndex, rSoundSubMixer* pSubMixer) {
    setResourceSubMixer(subMixerIndex, pSubMixer);
    executeMergeSubMixer(subMixerIndex, pSubMixer);
}

void uSoundSubMixer::setResourceSubMixer(u8 index, rSoundSubMixer* res) {
    if (scePthreadMutexLock(&mSoundSubMixerSection.mCSection) != 0) {
        abort();
    }
    if (index < mCurrentSubMixerNum) {
        if (mpSubMixerResource[index] != nullptr) {
            mpSubMixerResource[index]->cResource::release();
            mpSubMixerResource[index] = nullptr;
        }
        if (res != nullptr) {
            mpSubMixerResource[index] = res;
            res->addRef();
            if (scePthreadMutexUnlock(&mSoundSubMixerSection.mCSection) != 0) {
                abort();
            }
        } else {
            rSoundSubMixer* t0 = mpInitSubMixerResource;
            mpSubMixerResource[index] = t0;
            if (mpSubMixerResource[index] != nullptr) {
                t0->addRef();
            }
            if (scePthreadMutexUnlock(&mSoundSubMixerSection.mCSection) != 0) {
                abort();
            }
        }
    } else {
        if (scePthreadMutexUnlock(&mSoundSubMixerSection.mCSection) != 0) {
            abort();
        }
    }
}

void uSoundSubMixer::executeMergeSubMixer(u8 subMixerIndex, rSoundSubMixer* pSubMixer) {
    if (subMixerIndex < mCurrentSubMixerNum) {
        mSoundSubMixerSection.lock();
        if (pSubMixer != nullptr) {
            CurrentSubMixer* pCurrentSubMixer = mCurrentSubMixers[subMixerIndex];
            if (pCurrentSubMixer->determineCanBeSetSubMixer(pSubMixer)) {
                u32 i;
                if (pSubMixer->getFaderSize() == 0) {
                    setSubMixerActivate(subMixerIndex, false);
                } else {
                    setSubMixerActivate(subMixerIndex, true);
                    for (i = 0; i < pSubMixer->getFaderSize(); i++) {
                        rSoundSubMixer::Fader* pPostFader = pSubMixer->getFader(i);
                        s16 faderIndex = pCurrentSubMixer->getIndexByID(pPostFader->getFaderID());
                        if (faderIndex != -1) {
                            rSoundSubMixer* pCalcSubMixer = mCalcFaderSubMixers[(faderIndex / MAX_CALC_FADER) % MAX_SUBMIXER];
                            rSoundSubMixer::Fader* pFader = pCalcSubMixer->getFader((static_cast<u16>(faderIndex) % MAX_CALC_FADER) * MAX_SUBMIXER + subMixerIndex);
                            pFader->copyFaderWoIdStr(pPostFader);
                            pCalcSubMixer->setActive(true);
                        }
                    }
                    if (pSubMixer->getPriority() != -2) {
                        pCurrentSubMixer->setPriority(pSubMixer->getPriority());
                    }
                }
                for (i = 0; i < 9; i++) {
                    mEQPreset[i] = pSubMixer->getEQPreset(i);
                }
                for (i = 0; i < 4; i++) {
                    mReverbPreset[i] = pSubMixer->getReverbPreset(i);
                }
                setPreset();
            }
        }
        mSoundSubMixerSection.unlock();
    }
}

void uSoundSubMixer::applyVoiceCallback(sSound::VoiceAccessor& va, void* p) {
    uSoundSubMixer* puSoundSubMixer = static_cast<uSoundSubMixer*>(p);
    s8 faderID = puSoundSubMixer->getFaderID(va);
    uSoundSubMixer::FaderParam* pFaderParam = puSoundSubMixer->getFaderParamByID(faderID);
    if (pFaderParam) {
        f32 vol = pFaderParam->getVol();
        f32 efcSend = vol;
        puSoundSubMixer->applyVol(va, vol);
        puSoundSubMixer->applyEfcSend(va, efcSend);
    }
}

s32 uSoundSubMixer::getFaderID(sSound::VoiceAccessor& va) {
    if (mUseFreeAreaNo > -1) {
        u32 val = va.getWorkArea(1u);
        s32 faderId = va.getFreeArea(mUseFreeAreaNo);
        if (val != 0) {
            f32 t0 = static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(static_cast<s32>(val), 14u);
            if ((faderId + static_cast<int>(t0)) > -1) {
                return static_cast<s32>(((faderId + static_cast<int>(t0)) <= 255) ? static_cast<unsigned int>(faderId + static_cast<int>(t0)) : 255u);
            } else {
                return 0;
            }
        } else {
            return faderId;
        }
    } else {
        return -1;
    }
}

void uSoundSubMixer::applyVol(sSound::VoiceAccessor& va, f32 volume) {
    va.setExternalVolume(volume, 1u);
}

void uSoundSubMixer::applyEfcSend(sSound::VoiceAccessor& va, f32 efcSend) {
    va.setExternalEffectVolume(efcSend, 1u);
}

const MtDTI& uSoundSubMixer::CurrentSubMixer::CurrentFader::getDTI() const {
    return uSoundSubMixer::CurrentSubMixer::CurrentFader::DTI;
}

const MtDTI& uSoundSubMixer::FaderParam::getDTI() const {
    return uSoundSubMixer::FaderParam::DTI;
}

const MtDTI& uSoundSubMixer::getDTI() const {
    return uSoundSubMixer::DTI;
}

const MtDTI& uSoundSubMixer::CurrentSubMixer::getDTI() const {
    return uSoundSubMixer::CurrentSubMixer::DTI;
}

inline uSoundSubMixer::CurrentSubMixer::CurrentFader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundSubMixer::CurrentSubMixer::CurrentFader::MyDTI uSoundSubMixer::CurrentSubMixer::CurrentFader::DTI("uSoundSubMixer::CurrentSubMixer::CurrentFader", &::rSoundSubMixer::Fader::DTI, 48ul, 0u, 0u);

inline uSoundSubMixer::CurrentSubMixer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundSubMixer::CurrentSubMixer::MyDTI uSoundSubMixer::CurrentSubMixer::DTI("uSoundSubMixer::CurrentSubMixer", &::rSoundSubMixer::DTI, 488ul, 0u, 0u);

inline uSoundSubMixer::FaderParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundSubMixer::FaderParam::MyDTI uSoundSubMixer::FaderParam::DTI("uSoundSubMixer::FaderParam", &::rSoundSubMixer::Fader::DTI, 40ul, 0u, 0u);

inline uSoundSubMixer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundSubMixer::MyDTI uSoundSubMixer::DTI("uSoundSubMixer", &::cUnit::DTI, 904ul, 0u, 0u);

template MtTypedArray<uSoundSubMixer::FaderParam>::~MtTypedArray();

template MtTypedArray<rSoundSubMixer>::~MtTypedArray();

template MtTypedArray<uSoundSubMixer::CurrentSubMixer>::~MtTypedArray();

