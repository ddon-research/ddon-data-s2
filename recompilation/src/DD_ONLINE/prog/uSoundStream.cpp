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

const MtDTI& uSoundStream::getDTI() const {
    return uSoundStream::DTI;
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

void uSoundStream::setup() {
    // Approximate from the ELF
    this->cUnit::setup();
    bool t1 = checkConditional();
    if (!t1) {
        return;
    }
    setParentScheduler();
    bool t5 = mIsUseThisID;
    if (t5) {
        u32 thisID = mThisID;
        rSoundStreamRequest* t6 = mpStream;
        if (t6 != nullptr) {
            s32 t7 = mPrepareId;
            s32 t8 = mOldPrepareId;
            if (t7 != t8) {
                f32 t9 = mStreamPos.x;
                const f32 t10 = MtVector3::Zero.x;
                if (t9 == t10) {
                    f32 t11 = mStreamPos.y;
                    const f32 t12 = MtVector3::Zero.y;
                    if (t11 == t12) {
                        f32 t13 = mStreamPos.z;
                        const f32 t14 = MtVector3::Zero.z;
                        if (t13 == t14) {
                            requestStream(t6, static_cast<u32>(t7), thisID);
                        } else {
                            requestStream(t6, static_cast<u32>(t7), thisID, mStreamPos);
                        }
                    } else {
                        requestStream(t6, static_cast<u32>(t7), thisID, mStreamPos);
                    }
                } else {
                    requestStream(t6, static_cast<u32>(t7), thisID, mStreamPos);
                }
                s32 t17 = mPrepareId;
                mOldPrepareId = t17;
            }
        }
    } else {
        rSoundStreamRequest* t6 = mpStream;
        if (t6 != nullptr) {
            s32 t7 = mPrepareId;
            s32 t8 = mOldPrepareId;
            if (t7 != t8) {
                f32 t9 = mStreamPos.x;
                const f32 t10 = MtVector3::Zero.x;
                if (t9 == t10) {
                    f32 t11 = mStreamPos.y;
                    const f32 t12 = MtVector3::Zero.y;
                    if (t11 == t12) {
                        f32 t13 = mStreamPos.z;
                        const f32 t14 = MtVector3::Zero.z;
                        if (t13 == t14) {
                            requestStream(t6, static_cast<u32>(t7), 0xFFFFFFFFu);
                        } else {
                            requestStream(t6, static_cast<u32>(t7), 0xFFFFFFFFu, mStreamPos);
                        }
                    } else {
                        requestStream(t6, static_cast<u32>(t7), 0xFFFFFFFFu, mStreamPos);
                    }
                } else {
                    requestStream(t6, static_cast<u32>(t7), 0xFFFFFFFFu, mStreamPos);
                }
                s32 t17 = mPrepareId;
                mOldPrepareId = t17;
            }
        }
    }
}

__attribute__((weak)) void uSoundStream::move() {
    DDON_STUB("uSoundStream::move")
    /* stub */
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

bool uSoundStream::checkConditional() {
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

void uSoundStream::setSchedulerLines() {
    lineTbl[0] = 0;
    lineTbl[1] = 1;
    lineTbl[2] = 2;
    lineTbl[3] = 3;
    lineTbl[4] = 0xFFFF;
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

__attribute__((weak)) void uSoundStream::setParentScheduler() {
    DDON_STUB("uSoundStream::setParentScheduler")
    /* stub */
}

__attribute__((weak)) void uSoundStream::callStreamTar() {
    DDON_STUB("uSoundStream::callStreamTar")
    /* stub */
}

inline uSoundStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundStream::MyDTI uSoundStream::DTI("uSoundStream", &::cUnit::DTI, 256ul, 0u, 0u);

__attribute__((weak)) MtObject* uSoundStream::MyDTI::newInstance() const {
    DDON_STUB("uSoundStream::MyDTI::newInstance")
    return nullptr;
}

