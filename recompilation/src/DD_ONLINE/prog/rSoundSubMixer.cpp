// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rSoundSubMixer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nSound.constants.h"
#include "rSoundSimpleCurve.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rSoundSubMixer::Fader::MyDTI::newInstance() const {
    return new (16u) rSoundSubMixer::Fader;
}

rSoundSubMixer::Fader::Fader() {
    mVol = 0.0f;
    mSendID = -1;
    mTransitionTime = 0;
    mCurve = -1;
    mSustainTime = 0;
    mReleaseTime = 0;
    mFaderID = 0;
    mEqNo = -2;
    mEffectNo = -2;
    mAbs = false;
    mSetFlag = true;
}

rSoundSubMixer::Fader::~Fader() {
}

void rSoundSubMixer::Fader::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mFaderID", &mFaderID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSendID", &mSendID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVol", &mVol, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAbs", &mAbs, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurve", &mCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTransitionTime", &mTransitionTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSustainTime", &mSustainTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReleaseTime", &mReleaseTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEqNo", &mEqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectNo", &mEffectNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSetFlag", &mSetFlag, 8192u, 0u);
}

MtUI* rSoundSubMixer::Fader::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rSoundSubMixer::Fader::copyFaderWoIdStr(rSoundSubMixer::Fader* pPostFader) {
    if (pPostFader == nullptr) {
        return;
    }
    mVol = pPostFader->getVol();
    mEqNo = pPostFader->getEqNo();
    mEffectNo = pPostFader->getEffectNo();
    mAbs = pPostFader->getAbs();
    mTransitionTime = pPostFader->getTransitionTime();
    mCurve = pPostFader->getCurve();
    mSustainTime = pPostFader->getSustainTime();
    mReleaseTime = pPostFader->getReleaseTime();
    mSetFlag = pPostFader->getSetFlag();
}

void rSoundSubMixer::Fader::copyFader(rSoundSubMixer::Fader* pPostFader) {
    if (pPostFader == nullptr) {
        return;
    }
    mVol = pPostFader->getVol();
    mEqNo = pPostFader->getEqNo();
    mEffectNo = pPostFader->getEffectNo();
    mAbs = pPostFader->getAbs();
    mTransitionTime = pPostFader->getTransitionTime();
    mCurve = pPostFader->getCurve();
    mSustainTime = pPostFader->getSustainTime();
    mReleaseTime = pPostFader->getReleaseTime();
    mSetFlag = pPostFader->getSetFlag();
    mFaderID = pPostFader->getFaderID();
    mSendID = pPostFader->getSendID();
}

MtObject* rSoundSubMixer::MyDTI::newInstance() const {
    // workaround
    void* memory = MtMemoryAllocator::getAllocator(rSoundSubMixer::DTI)->memAlloc(sizeof(rSoundSubMixer), 16u, rSoundSubMixer::DTI.getID());
    return new (memory) rSoundSubMixer;
}

void* rSoundSubMixer::operator new(size_t sz, u32 align) {
    return rSoundSubMixer::getAllocator()->memAlloc(sz, align, rSoundSubMixer::DTI.getID());
}

rSoundSubMixer::rSoundSubMixer() {
    mActive = true;
    mPriority = DEFAULT_PRIORITY;
    mIDToIndexTblNum = 0;
    mpIDToIndexTbl = nullptr;
    mCurveStyle = rSoundSimpleCurve::CURVE_STYLE_LINEAR;
    mSendNumAll = 0;
    mpSendBuff = nullptr;
    mpCalcBuff = nullptr;
    mpCalc = nullptr;
    mpSendNum = nullptr;
    mpaSendIndex = nullptr;
    mpaBypass = nullptr;
    mpaVol = nullptr;
    mpaEqNo = nullptr;
    mpaEffectNo = nullptr;
    mpaAbs = nullptr;
    mpaTransitionFlag = nullptr;
    mpaTransitionMode = nullptr;
    mpaTransitionStatus = nullptr;
    mpaCurve = nullptr;
    mpaTransitionTime = nullptr;
    mpaSustainTime = nullptr;
    mpaReleaseTime = nullptr;
    mpaStartVol = nullptr;
    mpaTargetVol = nullptr;
    mpaEndVol = nullptr;
    mpaOrgEqNo = nullptr;
    mpaOrgEffectNo = nullptr;
    mpaOrgAbs = nullptr;
    mpaOrgCurve = nullptr;
    mpaElapsedTime = nullptr;
    setAttribute(ATTR_NATIVE | ATTR_SAVEABLE);
    mFaders.setAutoDelete(true);
    mOutputFaders.setAutoDelete(true);
    for (u32 i = 0; i < MAX_EQ_PRESET; i++) {
        mEQPreset[i] = DEFAULT_EQ_PRESET;
    }
    for (u32 i = 0; i < MAX_REVERB_PRESET; i++) {
        mReverbPreset[i] = DEFAULT_REVERB_PRESET;
    }
    for (u32 i = 0; i < MAX_CURVE_NUM; i++) {
        mpSimpleCurve[i] = nullptr;
    }
}

rSoundSubMixer::~rSoundSubMixer() {
    if (mpSimpleCurve[0] != nullptr) {
        mpSimpleCurve[0]->cResource::release();
        mpSimpleCurve[0] = nullptr;
    }
    if (mpSimpleCurve[1] != nullptr) {
        mpSimpleCurve[1]->cResource::release();
        mpSimpleCurve[1] = nullptr;
    }
    if (mpSimpleCurve[2] != nullptr) {
        mpSimpleCurve[2]->cResource::release();
        mpSimpleCurve[2] = nullptr;
    }
    if (mpSimpleCurve[3] != nullptr) {
        mpSimpleCurve[3]->cResource::release();
        mpSimpleCurve[3] = nullptr;
    }
    MtMemoryAllocator::getAllocator(rSoundSubMixer::DTI)->memFree(static_cast<void*>(mpCalcBuff));
    MtMemoryAllocator::getAllocator(rSoundSubMixer::DTI)->memFree(static_cast<void*>(mpSendBuff));
    MtMemoryAllocator::getAllocator(rSoundSubMixer::DTI)->memFree(static_cast<void*>(mpIDToIndexTbl));
    if (mOutputFaders.mLength != 0) {
        u32 v0_0 = mOutputFaders.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mOutputFaders.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mOutputFaders.mpArray[i0_3];
                v1_0 = mOutputFaders.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mOutputFaders.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mOutputFaders.mpArray));
    }
    mOutputFaders.mpArray = nullptr;
    mOutputFaders.mBufsiz = 0;
    mOutputFaders.mLength = 0;
    if (mFaders.mLength != 0) {
        u32 v3_0 = mFaders.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mFaders.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mFaders.mpArray[i3_3];
                v4_0 = mFaders.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFaders.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFaders.mpArray));
    }
    mFaders.mpArray = nullptr;
    mFaders.mBufsiz = 0;
    mFaders.mLength = 0;
}

void rSoundSubMixer::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEQPreset", &mEQPreset[0], 32u, 9u);
    s << MtProperty(static_cast<MtObject*>(this), "mReverbPreset", &mReverbPreset[0], 32u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mCurveStyle", &mCurveStyle, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFaders", static_cast<MtObject*>(&mFaders), 0u, 0u);
}

MtUI* rSoundSubMixer::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rSoundSubMixer::createFaderIDToIndexTbl() {
    MtMemoryAllocator::getAllocator(rSoundSubMixer::DTI)->memFree(mpIDToIndexTbl);
    mIDToIndexTblNum = getMaxFaderID() + 1;
    mpIDToIndexTbl = static_cast<s16*>(MtMemoryAllocator::getAllocator(rSoundSubMixer::DTI)->memAlloc(sizeof(s16) * mIDToIndexTblNum, 16u));
    if (mpIDToIndexTbl == nullptr) {
        return false;
    }
    memset(mpIDToIndexTbl, DEFAULT_FADER_INDEX, sizeof(s16) * mIDToIndexTblNum);
    for (u16 i = 0; i < mFaders.length(); i++) {
        Fader* pFader = static_cast<Fader*>(mFaders.mpArray[i]);
        if (pFader != nullptr) {
            mpIDToIndexTbl[pFader->getFaderID()] = static_cast<s16>(i);
        }
    }
    return true;
}

bool rSoundSubMixer::load(MtStream& in) {
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    NATIVE_FILE_HEADER header;
    r.read(&header, sizeof(header));
    if (header.Magic != NativeFileMagic) {
        return false;
    }
    if (header.Version != NativeFileVersion) {
        return false;
    }
    mFaders.deleteAll(true);
    r.read(&mActive, sizeof(mActive));
    mPriority = r.readS8();
    r.align(4);
    r.read(mEQPreset, sizeof(mEQPreset));
    r.read(mReverbPreset, sizeof(mReverbPreset));
    u32 faderNum = r.readU32();
    for (u32 i = 0; i < faderNum; i++) {
        Fader* pFader = new (16u) Fader;
        pFader->setFaderID(r.readU8());
        pFader->setSendID(r.readS16());
        pFader->setVol(r.readF32());
        pFader->setEqNo(r.readS8());
        pFader->setEffectNo(r.readS8());
        // workaround
        u8 absByte = 0;
        r.read(&absByte, sizeof(absByte));
        __builtin_memcpy(&pFader->mAbs, &absByte, sizeof(absByte));
        r.align(4);
        pFader->setTransitionTime(r.readU16());
        pFader->setCurve(r.readS16());
        pFader->setSustainTime(r.readU16());
        pFader->setReleaseTime(static_cast<u16>(r.readS16()));
        mFaders.add(pFader);
        r.align(4);
    }
    if (!createFaderIDToIndexTbl()) {
        mFaders.deleteAll(true);
        return false;
    }
    return true;
}

bool rSoundSubMixer::save(MtStream& out) {
    MtDataWriter w(out, MtDataWriter::DEFAULT_BUFFERSIZE, MtDataWriter::DEFAULT_LABELSIZE);
    NATIVE_FILE_HEADER header;
    header.Magic = NativeFileMagic;
    header.Version = NativeFileVersion;
    w.write(&header, sizeof(header));
    w.write(&mActive, sizeof(mActive));
    w.writeS8(mPriority);
    w.align(4);
    w.write(mEQPreset, sizeof(mEQPreset));
    w.write(mReverbPreset, sizeof(mReverbPreset));
    w.writeU32(mFaders.length());
    for (u32 i = 0; i < mFaders.length(); i++) {
        Fader* pFader = static_cast<Fader*>(mFaders.mpArray[static_cast<s32>(i)]);
        w.writeU8(pFader->getFaderID());
        w.writeS16(pFader->getSendID());
        w.writeF32(pFader->getVol());
        w.writeS8(pFader->getEqNo());
        w.writeS8(pFader->getEffectNo());
        // workaround
        u8 abs;
        __builtin_memcpy(&abs, &pFader->mAbs, sizeof(abs));
        w.write(&abs, sizeof(abs));
        w.align(4);
        w.writeU16(pFader->getTransitionTime());
        w.writeS16(pFader->getCurve());
        w.writeU16(pFader->getSustainTime());
        w.writeS16(static_cast<s16>(pFader->getReleaseTime()));
        w.align(4);
    }
    return true;
}

__attribute__((weak)) bool rSoundSubMixer::initCalc(u32 step) {
    DDON_STUB("rSoundSubMixer::initCalc")
    return {};
}

bool rSoundSubMixer::checkSendLoop(u32 step) {
    if (mFaders.size() > 256) {
        return false;
    }
    getAllocator()->memFree(mpSendBuff);
    mpSendNum = nullptr;
    mpaSendIndex = nullptr;
    mSendNumAll = 0;
    u16 sendNumArray[256];
    s16 sendIndexArray[256];
    memset(sendNumArray, 0, sizeof(sendNumArray));
    memset(sendIndexArray, 0xff, sizeof(sendIndexArray));
    Fader* pFader;
    u32 sendNum;
    s16 sendID;
    for (u32 i = 0; i < mFaders.size(); ++i) {
        sendNum = 1;
        pFader = getFader(i);
        sendIndexArray[0] = i;
        if (i % step == 0) {
            for (u32 j = 1; j < 256; ++j) {
                if (pFader == nullptr) {
                    return false;
                }
                sendID = pFader->getSendID();
                if (sendID == -1) {
                    break;
                }
                sendIndexArray[j] = mpIDToIndexTbl[sendID];
                ++sendNum;
                for (u32 k = 0; k < j; ++k) {
                    if (sendIndexArray[k] == sendIndexArray[j]) {
                        return false;
                    }
                }
                pFader = getFader(sendIndexArray[j]);
            }
        }
        sendNumArray[i] = sendNum;
        mSendNumAll += sendNum;
    }
    const u32 sendNumSize = sizeof(u16) * mFaders.size();
    const u32 sendIndexPtrSize = sizeof(s16*) * mFaders.size();
    const u32 sendIndexSize = sizeof(s16) * mSendNumAll;
    mpSendBuff = static_cast<u8*>(getAllocator()->memAlloc(sendNumSize + sendIndexPtrSize + sendIndexSize, 16));
    if (mpSendBuff == nullptr) {
        return false;
    }
    mpSendNum = reinterpret_cast<u16*>(mpSendBuff);
    memcpy(mpSendNum, sendNumArray, sendNumSize);
    mpaSendIndex = reinterpret_cast<s16**>(mpSendBuff + sendNumSize);
    s16* pSendIndex = reinterpret_cast<s16*>(mpSendBuff + sendNumSize + sendIndexPtrSize);
    for (u32 i = 0; i < mFaders.size(); ++i) {
        mpaSendIndex[i] = pSendIndex;
        *pSendIndex = i;
        ++pSendIndex;
        pFader = getFader(i);
        for (u32 j = 1; j < mpSendNum[i]; ++j) {
            *pSendIndex = mpIDToIndexTbl[pFader->getSendID()];
            pFader = getFader(*pSendIndex);
            ++pSendIndex;
        }
    }
    return true;
}

bool rSoundSubMixer::checkCalculationFader() {
    rSoundSubMixer::Fader* pFader;
    for (u32 i = 0; i < mFaders.size(); i++) {
        pFader = mFaders[i];
        if (pFader == nullptr) {
            continue;
        }
        if (pFader->getSetFlag() == Fader::SET_UNNECESSARY) {
            continue;
        }
        if (!checkCalculationFaderParam(i, 0, pFader)) {
            return false;
        }
        mpCalc[i] = Fader::CALC_NECESSARY;
    }
    for (u32 i = 0; i < mFaders.size(); i++) {
        for (s32 j = 1; j < mpSendNum[i]; j++) {
            pFader = mFaders[mpaSendIndex[i][j]];
            if (pFader == nullptr) {
                continue;
            }
            if (pFader->getSetFlag() == Fader::SET_UNNECESSARY) {
                continue;
            }
            if (pFader->mTransitionTime != 0 || pFader->mSustainTime != 0) {
                continue;
            }
            if (!checkCalculationFaderParam(i, j, pFader)) {
                return false;
            }
            mpCalc[i] = Fader::CALC_NECESSARY;
        }
    }
    for (u32 i = 0; i < mFaders.size(); i++) {
        pFader = mFaders[i];
        if (pFader != nullptr) {
            pFader->setSetFlag(Fader::SET_UNNECESSARY);
        }
    }
    return true;
}

bool rSoundSubMixer::checkCalculationFaderParam(u8 index, u8 sendIndex, rSoundSubMixer::Fader* pFader) {
    if (pFader == nullptr) {
        return false;
    }
    const u16 transitionTime = pFader->getTransitionTime();
    const u16 sustainTime = pFader->getSustainTime();
    const u16 releaseTime = pFader->getReleaseTime();
    u8 mode = 0;
    if (transitionTime != 0) {
        mode |= 1;
    }
    if (sustainTime != 0) {
        mode |= 2;
    }
    if (releaseTime != 0) {
        mode |= 4;
    }
    mpaTransitionMode[index][sendIndex] = mode;
    if (mode == 0) {
        mpaTransitionFlag[index][sendIndex] = false;
    } else {
        mpaStartVol[index][sendIndex] = mpaVol[index][sendIndex];
        if (mode & 2) {
            mpaTargetVol[index][sendIndex] = pFader->getVol();
            if (!mpaTransitionFlag[index][sendIndex]) {
                mpaEndVol[index][sendIndex] = mpaVol[index][sendIndex];
            }
        } else if (mode == 4) {
            mpaTargetVol[index][sendIndex] = mpaVol[index][sendIndex];
            mpaEndVol[index][sendIndex] = mpaVol[index][sendIndex];
        } else {
            mpaTargetVol[index][sendIndex] = pFader->getVol();
            mpaEndVol[index][sendIndex] = pFader->getVol();
        }
        if (!mpaTransitionFlag[index][sendIndex]) {
            mpaOrgEqNo[index][sendIndex] = mpaEqNo[index][sendIndex];
            mpaOrgEffectNo[index][sendIndex] = mpaEffectNo[index][sendIndex];
            mpaOrgAbs[index][sendIndex] = mpaAbs[index][sendIndex];
            mpaOrgCurve[index][sendIndex] = mpaCurve[index][sendIndex];
        }
        mpaTransitionFlag[index][sendIndex] = true;
    }
    if (!(mode & 1)) {
        mpaVol[index][sendIndex] = pFader->getVol();
    }
    mpaEqNo[index][sendIndex] = pFader->getEqNo();
    mpaEffectNo[index][sendIndex] = pFader->getEffectNo();
    mpaAbs[index][sendIndex] = pFader->getAbs();
    mpaCurve[index][sendIndex] = pFader->getCurve();
    mpaTransitionStatus[index][sendIndex] = 0;
    mpaElapsedTime[index][sendIndex] = 0;
    mpaTransitionTime[index][sendIndex] = transitionTime;
    mpaSustainTime[index][sendIndex] = sustainTime;
    mpaReleaseTime[index][sendIndex] = releaseTime;
    return true;
}

bool rSoundSubMixer::calcTransition(f32 frameMsec) {
    f32 ratio;
    for (u32 i = 0; i < mFaders.size(); i++) {
        if (mpaTransitionFlag[i][0]) {
            switch (mpaTransitionStatus[i][0]) {
            case Fader::FADER_STATUS_NONE:
                if (mpaTransitionMode[i][0] & Fader::FADER_MODE_TRANSITION) {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_TRANSITION;
                } else if (mpaTransitionMode[i][0] & Fader::FADER_MODE_SUSTAIN) {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_SUSTAIN;
                    mpaVol[i][0] = mpaTargetVol[i][0];
                } else {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_DESTROY;
                    mpaVol[i][0] = mpaEndVol[i][0];
                }
                break;
            case Fader::FADER_STATUS_TRANSITION:
                mpaElapsedTime[i][0] += static_cast<u16>(frameMsec);
                if (mpaTransitionTime[i][0] > mpaElapsedTime[i][0]) {
                    ratio = 0.0f;
                    if (mpaElapsedTime[i][0] != 0) {
                        if (mpaCurve[i][0] != -1 && mpSimpleCurve[mpaCurve[i][0]] != nullptr) {
                            ratio = mpSimpleCurve[mpaCurve[i][0]]->getValue(static_cast<f32>(mpaElapsedTime[i][0]) / static_cast<f32>(static_cast<u16>(mpaTransitionTime[i][0])), false, mCurveStyle);
                        } else {
                            ratio = static_cast<f32>(mpaElapsedTime[i][0]) / static_cast<f32>(static_cast<u16>(mpaTransitionTime[i][0]));
                        }
                    }
                    mpaVol[i][0] = mpaStartVol[i][0] + (mpaTargetVol[i][0] - mpaStartVol[i][0]) * ratio;
                } else if (mpaTransitionMode[i][0] & Fader::FADER_MODE_SUSTAIN) {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_SUSTAIN;
                    mpaVol[i][0] = mpaTargetVol[i][0];
                    mpaElapsedTime[i][0] = 0;
                } else if (mpaTransitionMode[i][0] & Fader::FADER_MODE_RELEASE) {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_RELEASE;
                    mpaVol[i][0] = mpaTargetVol[i][0];
                    mpaElapsedTime[i][0] = 0;
                } else {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_DESTROY;
                    mpaVol[i][0] = mpaEndVol[i][0];
                }
                break;
            case Fader::FADER_STATUS_SUSTAIN:
                mpaElapsedTime[i][0] += static_cast<u16>(frameMsec);
                if (mpaSustainTime[i][0] > mpaElapsedTime[i][0]) {
                    mpaVol[i][0] = mpaTargetVol[i][0];
                } else if (!(mpaTransitionMode[i][0] & Fader::FADER_MODE_RELEASE)) {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_DESTROY;
                    mpaVol[i][0] = mpaEndVol[i][0];
                } else {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_RELEASE;
                    mpaVol[i][0] = mpaTargetVol[i][0];
                    mpaElapsedTime[i][0] = 0;
                }
                break;
            case Fader::FADER_STATUS_RELEASE:
                mpaElapsedTime[i][0] += static_cast<u16>(frameMsec);
                if (mpaReleaseTime[i][0] > mpaElapsedTime[i][0]) {
                    ratio = 0.0f;
                    if (mpaElapsedTime[i][0] != 0) {
                        if (mpaCurve[i][0] != -1 && mpSimpleCurve[mpaCurve[i][0]] != nullptr) {
                            ratio = mpSimpleCurve[mpaCurve[i][0]]->getValue(static_cast<f32>(mpaElapsedTime[i][0]) / static_cast<f32>(static_cast<u16>(mpaReleaseTime[i][0])), false, mCurveStyle);
                        } else {
                            ratio = static_cast<f32>(mpaElapsedTime[i][0]) / static_cast<f32>(static_cast<u16>(mpaReleaseTime[i][0]));
                        }
                    }
                    mpaVol[i][0] = mpaTargetVol[i][0] + (mpaEndVol[i][0] - mpaTargetVol[i][0]) * ratio;
                } else {
                    mpaTransitionStatus[i][0] = Fader::FADER_STATUS_DESTROY;
                    mpaVol[i][0] = mpaEndVol[i][0];
                }
                break;
            case Fader::FADER_STATUS_DESTROY:
                mpaVol[i][0] = mpaEndVol[i][0];
                if (mpaTransitionMode[i][0] & Fader::FADER_MODE_SUSTAIN) {
                    mpaEqNo[i][0] = mpaOrgEqNo[i][0];
                    mpaEffectNo[i][0] = mpaOrgEffectNo[i][0];
                    mpaAbs[i][0] = mpaOrgAbs[i][0];
                    mpaCurve[i][0] = mpaOrgCurve[i][0];
                }
                mpaTransitionStatus[i][0] = Fader::FADER_STATUS_NONE;
                mpaTransitionMode[i][0] = Fader::FADER_MODE_NONE;
                mpaCurve[i][0] = -1;
                mpaTransitionTime[i][0] = 0;
                mpaSustainTime[i][0] = 0;
                mpaReleaseTime[i][0] = 0;
                mpaStartVol[i][0] = 0.0f;
                mpaTargetVol[i][0] = 0.0f;
                mpaEndVol[i][0] = 0.0f;
                mpaOrgEqNo[i][0] = -2;
                mpaOrgEffectNo[i][0] = -2;
                mpaOrgAbs[i][0] = false;
                mpaOrgCurve[i][0] = -1;
                mpaElapsedTime[i][0] = 0;
                break;
            }
            mpCalc[i] = true;
        }
    }
    u32 sendIndex;
    for (u32 i = 0; i < mFaders.size(); i++) {
        for (s32 j = 1; j < mpSendNum[i]; j++) {
            sendIndex = mpaSendIndex[i][j];
            if (mpaTransitionFlag[sendIndex][0]) {
                mpaVol[i][j] = mpaVol[sendIndex][0];
                mpaEqNo[i][j] = mpaEqNo[sendIndex][0];
                mpaEffectNo[i][j] = mpaEffectNo[sendIndex][0];
                mpaAbs[i][j] = mpaAbs[sendIndex][0];
                mpaCurve[i][j] = mpaCurve[sendIndex][0];
                mpaTransitionFlag[i][j] = mpaTransitionFlag[sendIndex][0];
                mpaTransitionStatus[i][j] = mpaTransitionStatus[sendIndex][0];
                mpaTransitionMode[i][j] = mpaTransitionMode[sendIndex][0];
                mpaCurve[i][j] = mpaCurve[sendIndex][0];
                mpaTransitionTime[i][j] = mpaTransitionTime[sendIndex][0];
                mpaSustainTime[i][j] = mpaSustainTime[sendIndex][0];
                mpaReleaseTime[i][j] = mpaReleaseTime[sendIndex][0];
                mpaStartVol[i][j] = mpaStartVol[sendIndex][0];
                mpaTargetVol[i][j] = mpaTargetVol[sendIndex][0];
                mpaEndVol[i][j] = mpaEndVol[sendIndex][0];
                mpaOrgEqNo[i][j] = mpaOrgEqNo[sendIndex][0];
                mpaOrgEffectNo[i][j] = mpaOrgEffectNo[sendIndex][0];
                mpaOrgAbs[i][j] = mpaOrgAbs[sendIndex][0];
                mpaOrgCurve[i][j] = mpaOrgCurve[sendIndex][0];
                mpaElapsedTime[i][j] = mpaElapsedTime[sendIndex][0];
                mpCalc[i] = true;
            }
        }
    }
    for (u32 i = 0; i < mFaders.size(); i++) {
        if (mpaTransitionFlag[i][0] && mpaTransitionStatus[i][0] == Fader::FADER_STATUS_NONE) {
            mpaTransitionFlag[i][0] = false;
        }
    }
    return true;
}

bool rSoundSubMixer::calcOutput() {
    f32 vol;
    s8 eqNo;
    s8 effectNo;
    Fader* pFader;
    for (u32 i = 0; i < mFaders.size(); ++i) {
        if (mpCalc[i]) {
            if (mpSendNum[i] == 1) {
                pFader = mOutputFaders[i];
                if (pFader != nullptr) {
                    if (mpaBypass[i][0] != true) {
                        pFader->setVol(mpaVol[i][0]);
                        pFader->setEqNo(mpaEqNo[i][0]);
                        pFader->setEffectNo(mpaEffectNo[i][0]);
                    } else {
                        pFader->setVol(0.0f);
                        pFader->setEqNo(-2);
                        pFader->setEffectNo(-2);
                    }
                    pFader->setSetFlag(true);
                }
            } else {
                vol = 0.0f;
                eqNo = -2;
                effectNo = -2;
                for (s32 j = 0; j < mpSendNum[i]; ++j) {
                    if (!mpaBypass[i][j]) {
                        if (mpaAbs[i][j]) {
                            vol = mpaVol[i][j];
                        } else {
                            vol += mpaVol[i][j];
                        }
                        if (mpaEqNo[i][j] != -2) {
                            eqNo = mpaEqNo[i][j];
                        }
                        if (mpaEffectNo[i][j] != -2) {
                            effectNo = mpaEffectNo[i][j];
                        }
                    }
                }
                pFader = mOutputFaders[i];
                if (pFader != nullptr) {
                    pFader->setVol(vol);
                    pFader->setEqNo(eqNo);
                    pFader->setEffectNo(effectNo);
                    pFader->setSetFlag(true);
                }
            }
            mpCalc[i] = false;
        }
    }
    return true;
}

void rSoundSubMixer::setResourceSimpleCurve(u8 index, rSoundSimpleCurve* res) {
    if (index <= 3) {
        if (res != mpSimpleCurve[index]) {
            if (mpSimpleCurve[index] != nullptr) {
                mpSimpleCurve[index]->cResource::release();
                mpSimpleCurve[index] = nullptr;
            }
            mpSimpleCurve[index] = res;
            res->addRef();
        }
    }
}

void rSoundSubMixer::add() {
    if (mFaders.size() >= 256) {
        return;
    }
    Fader* pAdd = new (16u) Fader();
    if (mFaders.size() != 0) {
        pAdd->setFaderID(getMaxFaderID() + 1);
    }
    mFaders.add(pAdd);
}

void rSoundSubMixer::add(rSoundSubMixer::Fader* pFader) {
    if (mFaders.size() >= 256) {
        return;
    }
    Fader* pAdd = new (16u) Fader();
    pAdd->copyFader(pFader);
    mFaders.add(pAdd);
}

void rSoundSubMixer::clear() {
    if (mFaders.mLength != 0) {
        u32 v0_0 = mFaders.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mFaders.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mFaders.mpArray[i0_3];
                v1_0 = mFaders.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFaders.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFaders.mpArray));
    }
    mFaders.mpArray = nullptr;
    mFaders.mBufsiz = 0;
    mFaders.mLength = 0;
}

bool rSoundSubMixer::determineCanBeSetSubMixer(rSoundSubMixer* pPostSubMixer) {
    if (static_cast<unsigned char>(pPostSubMixer->mPriority) <= 253) {
        return pPostSubMixer->mPriority >= mPriority;
    } else {
        return true;
    }
}

const MtDTI& rSoundSubMixer::getDTI() const {
    return rSoundSubMixer::DTI;
}

MT_CTSTR rSoundSubMixer::getExt() const {
    return "smxr";
}

bool rSoundSubMixer::convert(MtStream& out) {
    this->rSoundSubMixer::save(out);
    return true;
}

const MtDTI& rSoundSubMixer::Fader::getDTI() const {
    return rSoundSubMixer::Fader::DTI;
}

inline rSoundSubMixer::Fader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSubMixer::Fader::MyDTI rSoundSubMixer::Fader::DTI("rSoundSubMixer::Fader", &::MtObject::DTI, 32ul, 0u, 0u);

inline rSoundSubMixer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundSubMixer::MyDTI rSoundSubMixer::DTI("rSoundSubMixer", &::cResource::DTI, 488ul, 0u, 0u);

template MtTypedArray<rSoundSubMixer::Fader>::~MtTypedArray();

