// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include "uSoundStream.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSoundStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundStream::MyDTI uSoundStream::DTI("uSoundStream", &::cUnit::DTI, 256ul, 0u, 0u);

MtObject* uSoundStream::MyDTI::newInstance() const {
    return new (16u) uSoundStream;
}

uSoundStream::~uSoundStream() {
    endRequest();
    if (mpEndStream != nullptr) {
        mpEndStream->release();
        mpEndStream = nullptr;
    }
    if (mpStream != nullptr) {
        mpStream->release();
        mpStream = nullptr;
    }
    mpScheduler = nullptr;
}

void uSoundStream::endRequest() {
    if (!mIsUseThisID) {
        if (mpEndStream == nullptr) {
            if (mpStream != nullptr) {
                if (isDemoFinished()) {
                    if (getStreamStatus(mpStream, mStreamId, 0xFFFFFFFFu) == 1) {
                        setStreamVolume(mpStream, mStreamId, 0xFFFFFFFFu, mEndStreamVolume);
                    }
                }
            }
        } else {
            if (mEndReqMode != 0) {
                if (mEndReqMode == 4) {
                    if (isDemoFinished()) {
                        requestStream(mpEndStream, mEndStreamId, 0xFFFFFFFFu);
                        sSoundManager::getInstance()->endEventReq(false);
                    }
                    if (mpStream != nullptr) {
                        if (isDemoFinished()) {
                            if (getStreamStatus(mpStream, mStreamId, 0xFFFFFFFFu) == 1) {
                                setStreamVolume(mpStream, mStreamId, 0xFFFFFFFFu, mEndStreamVolume);
                            }
                        }
                    }
                } else {
                    if (mEndReqMode != 2) {
                        bool t0 = isDemoFinished();
                        if ((sSound::mpInstance) != nullptr) {
                            if (!!t0) {
                                requestStream(mpEndStream, mEndStreamId, 0xFFFFFFFFu);
                                if (mEndReqMode == 3) {
                                    sSoundManager::getInstance()->endEventReq(true);
                                }
                            }
                        }
                        if (mpStream != nullptr) {
                            if (isDemoFinished()) {
                                if (getStreamStatus(mpStream, mStreamId, 0xFFFFFFFFu) == 1) {
                                    setStreamVolume(mpStream, mStreamId, 0xFFFFFFFFu, mEndStreamVolume);
                                }
                            }
                        }
                    } else {
                        if (isDemoFinished()) {
                            requestStream(mpEndStream, mEndStreamId, 0xFFFFFFFFu);
                            if (mEndReqMode == 2) {
                                sSoundManager::getInstance()->endEventReq(true);
                            }
                        }
                        if (mpStream != nullptr) {
                            if (isDemoFinished()) {
                                if (getStreamStatus(mpStream, mStreamId, 0xFFFFFFFFu) == 1) {
                                    setStreamVolume(mpStream, mStreamId, 0xFFFFFFFFu, mEndStreamVolume);
                                }
                            }
                        }
                    }
                }
            } else {
                if (isDemoFinished()) {
                    requestStream(mpEndStream, mEndStreamId, 0xFFFFFFFFu);
                    if (mEndReqMode == 2) {
                        sSoundManager::getInstance()->endEventReq(true);
                    }
                }
                if (mpStream != nullptr) {
                    if (isDemoFinished()) {
                        if (getStreamStatus(mpStream, mStreamId, 0xFFFFFFFFu) == 1) {
                            setStreamVolume(mpStream, mStreamId, 0xFFFFFFFFu, mEndStreamVolume);
                        }
                    }
                }
            }
        }
    } else {
        u32 thisID = mThisID;
        if (mpEndStream == nullptr) {
            if (mpStream != nullptr) {
                if (isDemoFinished()) {
                    if (getStreamStatus(mpStream, mStreamId, thisID) == 1) {
                        setStreamVolume(mpStream, mStreamId, thisID, mEndStreamVolume);
                    }
                }
            }
        } else {
            if (mEndReqMode != 0) {
                if (mEndReqMode == 4) {
                    if (isDemoFinished()) {
                        requestStream(mpEndStream, mEndStreamId, thisID);
                        sSoundManager::getInstance()->endEventReq(false);
                    }
                    if (mpStream != nullptr) {
                        if (isDemoFinished()) {
                            if (getStreamStatus(mpStream, mStreamId, thisID) == 1) {
                                setStreamVolume(mpStream, mStreamId, thisID, mEndStreamVolume);
                            }
                        }
                    }
                } else {
                    if (mEndReqMode != 2) {
                        bool t0 = isDemoFinished();
                        if ((sSound::mpInstance) != nullptr) {
                            if (!!t0) {
                                requestStream(mpEndStream, mEndStreamId, thisID);
                                if (mEndReqMode == 3) {
                                    sSoundManager::getInstance()->endEventReq(true);
                                }
                            }
                        }
                        if (mpStream != nullptr) {
                            if (isDemoFinished()) {
                                if (getStreamStatus(mpStream, mStreamId, thisID) == 1) {
                                    setStreamVolume(mpStream, mStreamId, thisID, mEndStreamVolume);
                                }
                            }
                        }
                    } else {
                        if (isDemoFinished()) {
                            requestStream(mpEndStream, mEndStreamId, thisID);
                            if (mEndReqMode == 2) {
                                sSoundManager::getInstance()->endEventReq(true);
                            }
                        }
                        if (mpStream != nullptr) {
                            if (isDemoFinished()) {
                                if (getStreamStatus(mpStream, mStreamId, thisID) == 1) {
                                    setStreamVolume(mpStream, mStreamId, thisID, mEndStreamVolume);
                                }
                            }
                        }
                    }
                }
            } else {
                if (isDemoFinished()) {
                    requestStream(mpEndStream, mEndStreamId, thisID);
                    if (mEndReqMode == 2) {
                        sSoundManager::getInstance()->endEventReq(true);
                    }
                }
                if (mpStream != nullptr) {
                    if (isDemoFinished()) {
                        if (getStreamStatus(mpStream, mStreamId, thisID) == 1) {
                            setStreamVolume(mpStream, mStreamId, thisID, mEndStreamVolume);
                        }
                    }
                }
            }
        }
    }
}

void uSoundStream::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpStream", "resource", static_cast<void*>(&mpStream), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPrepareId", &mPrepareId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamId", &mStreamId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamCallFlag", &mStreamCallFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamMode", &mStreamMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTgtModel", reinterpret_cast<MtObject* *>(&mpTgtModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointId", &mJointId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamJointAttach", &mStreamJointAttach, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamPos", &mStreamPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamVolume", &mStreamVolume, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndStreamVolume", &mEndStreamVolume, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStreamPitch", &mStreamPitch, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUseThisID", &mIsUseThisID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionalFlag", &mConditionalFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionalNo", &mConditionalNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndReqMode", &mEndReqMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbEndNotNormal", &mbEndNotNormal, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEndStream", "resource", static_cast<void*>(&mpEndStream), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndStreamId", &mEndStreamId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBGMControlFlag", &mBGMControlFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBGMSTQReqNo", &mBGMSTQReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDemoStartFlag", &mDemoStartFlag, 0u, 0u);
    this->cUnit::createProperty(s);
}

MtUI* uSoundStream::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSoundStream::setup() {
    cUnit::setup();
    if (!checkConditional()) {
        return;
    }
    setParentScheduler();
    u32 thisID = getThisID();
    if (mpStream != nullptr && mOldPrepareId != mPrepareId) {
        if (mStreamPos == MtVector3::Zero) {
            requestStream(mpStream, mPrepareId, thisID);
        } else {
            requestStream(mpStream, mPrepareId, thisID, mStreamPos);
        }
        mOldPrepareId = mPrepareId;
    }
}

void uSoundStream::setParentScheduler() {
    mpScheduler = nullptr;
    for (u32 i = 0; lineTbl[i] != 0xffff; i++) {
        cUnit* pUnit = sUnit::getInstance()->getTopUnit(static_cast<MOVE_LINE>(lineTbl[i]));
        while (pUnit != nullptr) {
            if (pUnit->isKindOf(uScheduler::DTI)) {
                uScheduler* pScheduler = static_cast<uScheduler*>(pUnit);
                for (u32 k = 0;; k++) {
                    cUnit* pUnitSub = pScheduler->getUnit(k);
                    if (pUnitSub == nullptr) {
                        break;
                    }
                    if (this == pUnitSub) {
                        mpScheduler = pScheduler;
                        break;
                    }
                }
                if (mpScheduler != nullptr) {
                    break;
                }
            }
            pUnit = pUnit->getNextUnit();
        }
        if (mpScheduler != nullptr) {
            break;
        }
    }
}

void uSoundStream::move() {
    if (!checkConditional()) {
        return;
    }
    if (mpScheduler == nullptr) {
        return;
    }
    if (!mbPrepareOK && mPrepareId != -1) {
        if (!static_cast<sSoundExt*>(sSound::getInstance())->isPrepareOK(mpStream, mPrepareId)) {
            return;
        }
        mbPrepareOK = true;
    }
    u32 nowFrame = mpScheduler->getFrame();
    if (mpScheduler->isPause() && nowFrame == 0) {
        return;
    }
    u32 thisID = getThisID();
    if (mStreamCallFlag && mOldStreamCallFlag != mStreamCallFlag) {
        mRno0 = 0;
    }
    mOldStreamCallFlag = mStreamCallFlag;
    if (mOldPrepareId != mPrepareId) {
        if (mStreamPos == MtVector3::Zero) {
            requestStream(mpStream, mPrepareId, thisID);
        } else {
            requestStream(mpStream, mPrepareId, thisID, mStreamPos);
        }
        mOldPrepareId = mPrepareId;
    }
    if (mRno0 == 0) {
        switch (mStreamMode) {
        case USE_MODE_NORMAL:
            callStreamNormal();
            break;
        case USE_MODE_GLOBAL:
            callStreamGlobal();
            break;
        case USE_MODE_TARGET:
            callStreamTar();
            break;
        }
        mIsFirstPlay = false;
        mStreamCallFlag = false;
        mRno0 = 1;
    }
    if (mpStream != nullptr) {
        setStreamVolume(mpStream, mStreamId, thisID, mStreamVolume);
        setStreamPitch(mpStream, mStreamId, thisID, mStreamPitch);
    }
    mStreamVolumeOld = mStreamVolume;
    mStreamPitchOld = mStreamPitch;
}

void uSoundStream::callStreamTar() {
    if (mpTgtModel != nullptr) {
        if (mpStream != nullptr) {
            MtVector3 sePos;
            uModel::Joint* pJoint = mpTgtModel->getJointFromNo(static_cast<u8>(mJointId));
            sePos = pJoint->mWmat.m[3];
            if (mStreamJointAttach) {
                requestStream(mpStream, mStreamId, getThisID(), mpTgtModel, mJointId);
            } else {
                requestStream(mpStream, mStreamId, getThisID(), sePos);
            }
            setRequestStartFrame();
        }
    }
}

void uSoundStream::sync() {
    if (mpScheduler == nullptr) {
        return;
    }
    if (mpScheduler->isEnable()) {
        return;
    }
    mpScheduler = nullptr;
}

u32 uSoundStream::getStreamStatus(rSoundStreamRequest* pRequest, const u32 reqNo, const u32 thisId) {
    if (sSound::getInstance() != nullptr) {
        return sSound::getInstance()->getStreamStatus(pRequest, reqNo, thisId);
    } else {
        return 0;
    }
}

bool uSoundStream::isDemoFinished() {
    return true;
}

void uSoundStream::setStreamVolume(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, f32 volume) {
    sSound* t0 = sSound::getInstance();
    if (t0 == nullptr) {
        return;
    }
    if (pRequest == nullptr) {
        return;
    }
    if (-96.0f >= volume) {
        t0->setStreamVolumeRatio(pRequest, reqNo, thisId, 0.0f, false);
        sSound::getInstance()->setStreamEffectVolumeRatio(pRequest, reqNo, thisId, 0.0f, false);
        sSound::getInstance()->setStreamLFEVolumeRatio(pRequest, reqNo, thisId, 0.0f, false);
    } else {
        f32 volumeSub = powf(10.0f, volume / 20.0f);
        t0->setStreamVolumeRatio(pRequest, reqNo, thisId, volumeSub, false);
        sSound::getInstance()->setStreamEffectVolumeRatio(pRequest, reqNo, thisId, volumeSub, false);
        sSound::getInstance()->setStreamLFEVolumeRatio(pRequest, reqNo, thisId, volumeSub, false);
    }
}

void uSoundStream::setStreamPitch(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, f32 pitch) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    if (pRequest == nullptr) {
        return;
    }
    sSound::getInstance()->setStreamPitchRel(pRequest, reqNo, thisId, static_cast<int>(pitch), false);
}

void uSoundStream::stopStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    if (pRequest == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->stopStream(pRequest, reqNo, thisId, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
}

void uSoundStream::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    if (pRequest == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    if (mEndReqMode != 0) {
        return;
    }
    mAlreadyCheckReqNo[0] = static_cast<short>(static_cast<unsigned short>(reqNo));
}

void uSoundStream::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, MtVector3& pos) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    if (pRequest == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, pos, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundStream::requestStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    if (pRequest == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestStream(pRequest, reqNo, thisId, pCoord, jointId, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundStream::pauseStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->pauseStream(pRequest, reqNo, thisId, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
}

void uSoundStream::resumeStream(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->resumeStream(pRequest, reqNo, thisId, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
}

bool uSoundStream::checkConditional() {
    return true;
}

const MtDTI& uSoundStream::getDTI() const {
    return uSoundStream::DTI;
}

void uSoundStream::setSchedulerLines() {
    lineTbl[0] = 0;
    lineTbl[1] = 1;
    lineTbl[2] = 2;
    lineTbl[3] = 3;
    lineTbl[4] = 0xFFFF;
}

