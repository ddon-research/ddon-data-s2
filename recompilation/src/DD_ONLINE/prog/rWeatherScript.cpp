// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rWeatherScript.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "cEfcHandle.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nWeather.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cWSCParam::MyDTI::newInstance() const {
    return new (16u) cWSCParam;
}

cWSCParam::~cWSCParam() {
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, mEfcEnd);
        mpEfcHandle = nullptr;
    }
}

MtObject* cWeatherScriptIO::MyDTI::newInstance() const {
    return new (16u) cWeatherScriptIO;
}

void cWeatherScriptIO::operator delete(void* p_addr) {
    cWeatherScriptIO::getAllocator()->memFree(p_addr);
}

void cWeatherScriptIO::updatePtr() {
    u32 num = mWSCParams.mLength;
    if (num != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mWSCParams.getBuffer()[static_cast<int>(i0_3)];
            if (t0 != nullptr) {
                cWSCParam* p_param = static_cast<cWSCParam*>(t0);
                if (p_param->mpEfcHandle != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(p_param->mpEfcHandle)) {
                        p_param->mpEfcHandle->mpOwner = nullptr;
                        p_param->mpEfcHandle = nullptr;
                    }
                }
            }
            if (num != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

cWSCParam* cWeatherScriptIO::getWSCParam(const void* pOwner) {
    u32 num = mWSCParams.length();
    for (u32 i = 0; i < num; i++) {
        cWSCParam* p_param = mWSCParams[i];
        if (p_param == nullptr) {
            continue;
        }
        if (p_param->mpOwner == pOwner) {
            return p_param;
        }
    }
    cWSCParam* p_ret = new (16) cWSCParam;
    mWSCParams.add(p_ret);
    p_ret->mpOwner = pOwner;
    return p_ret;
}

void cWeatherScriptIO::releaseWSCParamAll() {
    mMoveFrame = 0.0f;
    mReqSoundVolumeAdd = 0.0f;
    u32 num = mWSCParams.mLength;
    if (num != 0) {
        MtObject* * v0_1 = mWSCParams.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            cWSCParam* p_param = static_cast<cWSCParam*>(v0_1[static_cast<int>(i0_2)]);
            if (p_param != nullptr) {
                p_param->mEfcEnd = 2;
            }
            if (num != (i0_2 + 1u)) {
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    if (mWSCParams.mAutoDelete) {
        u32 v6_0;
        if (num != 0) {
            u32 v3_0 = num;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (mWSCParams.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete mWSCParams.mpArray[i3_3];
                    v4_0 = mWSCParams.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
            v6_0 = v4_0;
        } else {
            v6_0 = 0;
        }
        memset(static_cast<void*>(mWSCParams.mpArray), 0, static_cast<size_t>(v6_0) * 8);
    }
    mWSCParams.mLength = 0;
}

MtObject* cWeatherScriptCmd::MyDTI::newInstance() const {
    return new (16u) cWeatherScriptCmd;
}

void cWeatherScriptCmd::setupCmd(cWeatherScriptIO& io) const {
}

bool cWeatherScriptCmd::updateCmd(cWeatherScriptIO& io) const {
    return true;
}

void cWeatherScriptCmd::endCmd(cWeatherScriptIO& io) const {
    io.releaseWSCParam(this);
}

bool cWeatherScriptCmd::isUpdateForceEnd() const {
    if (!isEnableStage()) {
        return true;
    }
    const u32 t0 = sGame::getInstance()->getStageNo();
    for (u32 i = 0; i < 8; i++) {
        const u32 t1 = mDisableStageNo.elems[i];
        if (t1 != 0 && t1 == t0) {
            return true;
        }
    }
    return false;
}

void cWeatherScriptCmd::load(MtDataReader& r) {
    mBeginFrame = r.readF32();
    mEndFrame = r.readF32();
    mEnableStageNo.elems[0] = r.readU32();
    mEnableStageNo.elems[1] = r.readU32();
    mEnableStageNo.elems[2] = r.readU32();
    mEnableStageNo.elems[3] = r.readU32();
    mEnableStageNo.elems[4] = r.readU32();
    mEnableStageNo.elems[5] = r.readU32();
    mEnableStageNo.elems[6] = r.readU32();
    mEnableStageNo.elems[7] = r.readU32();
    mDisableStageNo.elems[0] = r.readU32();
    mDisableStageNo.elems[1] = r.readU32();
    mDisableStageNo.elems[2] = r.readU32();
    mDisableStageNo.elems[3] = r.readU32();
    mDisableStageNo.elems[4] = r.readU32();
    mDisableStageNo.elems[5] = r.readU32();
    mDisableStageNo.elems[6] = r.readU32();
    mDisableStageNo.elems[7] = r.readU32();
}

MtObject* cWeatherScriptCmds::MyDTI::newInstance() const {
    return new (16u) cWeatherScriptCmds;
}

cWeatherScriptCmds::cWeatherScriptCmds() {
    for (u32 i = 0; i < 4; i++) {
        mScripts.elems[i].setAutoDelete(true);
    }
}

cWeatherScriptCmds::~cWeatherScriptCmds() {
}

void cWeatherScriptCmds::load(MtDataReader& r) {
    nDDOIO::readMtArrayEx(r, mScripts.elems[1]);
    nDDOIO::readMtArrayEx(r, mScripts.elems[2]);
    nDDOIO::readMtArrayEx(r, mScripts.elems[3]);
}

MtObject* cWSCEpv::MyDTI::newInstance() const {
    return new (16u) cWSCEpv;
}

void cWSCEpv::setupCmd(cWeatherScriptIO& io) const {
    cWSCParam* p_param = io.getWSCParam(static_cast<const void*>(this));
    if (p_param == nullptr) {
        return;
    }
    cResource* p_res = sArchiveManager::getInstance()->createRes(mResource.getResId(), 1u, false);
    p_param->mpRes.setPtr(p_res);
    if (p_res == nullptr) {
        return;
    }
    p_res->release();
}

bool cWSCEpv::updateCmd(cWeatherScriptIO& io) const {
    cWSCParam* p_param = io.getWSCParam(static_cast<const void*>(this));
    if (p_param != nullptr) {
        if (p_param->mpEfcHandle == nullptr) {
            if (p_param->mpRes.mpPtr != nullptr) {
                if (p_param->mpRes.mpPtr->isUsage()) {
                    sEffectExt::EfcParam prm;
                    rEffectProvider* p_res = static_cast<rEffectProvider*>(p_param->mpRes.mpPtr);
                    cEfcHandle* t0 = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(p_res, mIndexNo, mElementNo, prm, static_cast<uDDOModel*>(nullptr));
                    p_param->mpEfcHandle = t0;
                    return 0.0f >= mEndFrame;
                }
            }
        }
    }
    return 0.0f >= mEndFrame;
}

void cWSCEpv::endCmd(cWeatherScriptIO& io) const {
    cWeatherScriptCmd::endCmd(io);
}

void cWSCEpv::load(MtDataReader& r) {
    this->cWeatherScriptCmd::load(r);
    nDDOIO::readData(r, mResource);
    nDDOIO::readData(r, mIndexNo);
    nDDOIO::readData(r, mElementNo);
}

MtObject* cWSCSound::MyDTI::newInstance() const {
    return new (16u) cWSCSound;
}

void cWSCSound::setupCmd(cWeatherScriptIO& io) const {
    cWSCParam* p_param = io.getWSCParam(static_cast<const void*>(this));
    if (p_param == nullptr) {
        return;
    }
    cResource* p_res = sArchiveManager::getInstance()->createRes(mResource.getResId(), 1u, false);
    p_param->mpRes.setPtr(p_res);
    if (p_res != nullptr) {
        p_res->release();
    }
    p_param->mFree.elems[0] = 0;
    p_param->mFreeF32 = 0.0f;
}

bool cWSCSound::updateCmd(cWeatherScriptIO& io) const {
    cWSCParam* p_param = io.getWSCParam(this);
    if (p_param == nullptr) {
        return false;
    }
    rSoundRequest* p_res = static_cast<rSoundRequest*>(p_param->mpRes.mpPtr);
    if (p_res == nullptr || !p_res->isUsage()) {
        return false;
    }
    u32 req_no = mReqNo;
    if (!sGame::getInstance()->isFadeOut() && p_param->mFree.elems[FREE_IDX_REQ_SE] == REQ_SE_NONE) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(p_res, req_no, reinterpret_cast<uintptr>(&io), 0u, nullptr, nullptr);
        if (mReqType == REQ_TYPE_DEF) {
            return true;
        }
        p_param->mFree.elems[FREE_IDX_REQ_SE] = REQ_SE_END;
    }
    if (sSound::getInstance()->getSeFreeArea(p_res, req_no, 9u) == 4) {
        f32 add_vol = io.mReqSoundVolumeAdd - p_param->mFreeF32;
        if (__builtin_fabsf(add_vol) > (static_cast<f32>(1) / (1u << (sizeof(f32) * 8u - 9u)))) {
            u32 id = static_cast<u32>(reinterpret_cast<uintptr>(&io));
            sSound::getInstance()->setSeVolumeRel(p_res, req_no, id, add_vol, true, sSound::VOLUME_MODE_DECIBEL);
            sSound::getInstance()->setSeEffectVolumeRel(p_res, req_no, id, add_vol, true, sSound::VOLUME_MODE_DECIBEL);
            sSound::getInstance()->setSeLFEVolumeRel(p_res, req_no, id, add_vol, true, sSound::VOLUME_MODE_DECIBEL);
            p_param->mFreeF32 = io.mReqSoundVolumeAdd;
        }
    }
    return false;
}

void cWSCSound::endCmd(cWeatherScriptIO& io) const {
    cWeatherScriptCmd::endCmd(io);
}

void cWSCSound::load(MtDataReader& r) {
    this->cWeatherScriptCmd::load(r);
    nDDOIO::readData(r, mResource);
    nDDOIO::readData(r, mReqNo);
    nDDOIO::readData(r, mReqType);
}

MtObject* cWSCSoundRnd::MyDTI::newInstance() const {
    return new (16u) cWSCSoundRnd;
}

void cWSCSoundRnd::setupCmd(cWeatherScriptIO& io) const {
    cWSCParam* p_param = io.getWSCParam(static_cast<const void*>(this));
    if (p_param == nullptr) {
        return;
    }
    cResource* p_res = sArchiveManager::getInstance()->createRes(mResource.getResId(), 1u, false);
    p_param->mpRes.setPtr(p_res);
    if (p_res == nullptr) {
        return;
    }
    p_res->release();
}

bool cWSCSoundRnd::updateCmd(cWeatherScriptIO& io) const {
    cWSCParam* p_param = io.getWSCParam(this);
    if (p_param != nullptr) {
        if (p_param->mFreeF32 < mReqFrame) {
            p_param->mFreeF32 += sMain::getInstance()->mDeltaTime;
        } else if (p_param->mpRes.isResUsage()) {
            nDDOUtility::cArray<u32, 4> reqs;
            u32 req_num = 0;
            for (u32 i = 0; i < 4; i++) {
                u32 tmp = mReqNos[i];
                if (tmp != 0) {
                    reqs[i] = tmp;
                    req_num++;
                    if (req_num > 3) {
                        break;
                    }
                }
            }
            if (req_num != 0) {
                u32 idx = MtRandom::getInstance().randomU32() % req_num;
                u32 req_no = reqs[idx];
                if (!sGame::getInstance()->isFadeOut()) {
                    rSoundRequest* p_res = static_cast<rSoundRequest*>(p_param->mpRes.getResPtr());
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(p_res, req_no, reinterpret_cast<uintptr>(&io), 0, nullptr, nullptr);
                }
                p_param->mFreeF32 = 0.0f;
            }
        }
    }
    return false;
}

void cWSCSoundRnd::endCmd(cWeatherScriptIO& io) const {
    cWeatherScriptCmd::endCmd(io);
}

void cWSCSoundRnd::load(MtDataReader& r) {
    this->cWeatherScriptCmd::load(r);
    mResource.mId = r.readU64();
    mReqFrame = r.readF32();
    mReqNos.elems[0] = r.readU32();
    mReqNos.elems[1] = r.readU32();
    mReqNos.elems[2] = r.readU32();
    mReqNos.elems[3] = r.readU32();
}

MtObject* cWSCSoundVolume::MyDTI::newInstance() const {
    return new (16u) cWSCSoundVolume;
}

void cWSCSoundVolume::setupCmd(cWeatherScriptIO& io) const {
}

bool cWSCSoundVolume::updateCmd(cWeatherScriptIO& io) const {
    io.mRetSoundVolumeSub = mSoundVolume;
    return false;
}

void cWSCSoundVolume::endCmd(cWeatherScriptIO& io) const {
    cWeatherScriptCmd::endCmd(io);
}

void cWSCSoundVolume::load(MtDataReader& r) {
    this->cWeatherScriptCmd::load(r);
    nDDOIO::readData(r, mSoundVolume);
}

MtObject* cWSCTimer::MyDTI::newInstance() const {
    return new (16u) cWSCTimer;
}

bool cWSCTimer::updateCmd(cWeatherScriptIO& io) const {
    return 0.0f >= mEndFrame;
}

const MtDTI& cWeatherScriptCmd::getDTI() const {
    return cWeatherScriptCmd::DTI;
}

const MtDTI& cWSCTimer::getDTI() const {
    return cWSCTimer::DTI;
}

const MtDTI& cWeatherScriptCmds::getDTI() const {
    return cWeatherScriptCmds::DTI;
}

const MtDTI& cWSCParam::getDTI() const {
    return cWSCParam::DTI;
}

const MtDTI& cWSCEpv::getDTI() const {
    return cWSCEpv::DTI;
}

const MtDTI& cWSCSound::getDTI() const {
    return cWSCSound::DTI;
}

const MtDTI& cWSCSoundRnd::getDTI() const {
    return cWSCSoundRnd::DTI;
}

const MtDTI& cWSCSoundVolume::getDTI() const {
    return cWSCSoundVolume::DTI;
}

const MtDTI& cWeatherScriptIO::getDTI() const {
    return cWeatherScriptIO::DTI;
}

inline cWSCParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWSCParam::MyDTI cWSCParam::DTI("cWSCParam", &::cWeatherObjectSys::DTI, 56ul, 0u, 0u);

inline cWeatherScriptIO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherScriptIO::MyDTI cWeatherScriptIO::DTI("cWeatherScriptIO", &::cWeatherObjectSys::DTI, 56ul, 0u, 0u);

inline cWeatherScriptCmd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherScriptCmd::MyDTI cWeatherScriptCmd::DTI("cWeatherScriptCmd", &::cWeatherObjectRes::DTI, 80ul, 0u, 0u);

inline cWeatherScriptCmds::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWeatherScriptCmds::MyDTI cWeatherScriptCmds::DTI("cWeatherScriptCmds", &::cWeatherObjectRes::DTI, 136ul, 0u, 0u);

inline cWSCEpv::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWSCEpv::MyDTI cWSCEpv::DTI("cWSCEpv", &::cWeatherScriptCmd::DTI, 96ul, 0u, 0u);

inline cWSCSound::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWSCSound::MyDTI cWSCSound::DTI("cWSCSound", &::cWeatherScriptCmd::DTI, 96ul, 0u, 0u);

inline cWSCSoundRnd::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWSCSoundRnd::MyDTI cWSCSoundRnd::DTI("cWSCSoundRnd", &::cWeatherScriptCmd::DTI, 112ul, 0u, 0u);

inline cWSCSoundVolume::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWSCSoundVolume::MyDTI cWSCSoundVolume::DTI("cWSCSoundVolume", &::cWeatherScriptCmd::DTI, 88ul, 0u, 0u);

inline cWSCTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWSCTimer::MyDTI cWSCTimer::DTI("cWSCTimer", &::cWeatherScriptCmd::DTI, 80ul, 0u, 0u);

template MtTypedArray<cWeatherScriptCmd>::~MtTypedArray();

template void nDDOIO::readMtArrayEx(MtDataReader&, MtTypedArray<cWeatherScriptCmd>&);

