// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include "uSoundSe.h"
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
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSoundSe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSoundSe::MyDTI uSoundSe::DTI("uSoundSe", &::cUnit::DTI, 176ul, 0u, 0u);

MtObject* uSoundSe::MyDTI::newInstance() const {
    return new (16u) uSoundSe;
}

uSoundSe::~uSoundSe() {
    if (mpEndRequest != nullptr) {
        mpEndRequest->release();
        mpEndRequest = nullptr;
    }
    if (mpSe == nullptr) {
        return;
    }
    mpSe->release();
    mpSe = nullptr;
}

void uSoundSe::move() {
    if (!checkConditional()) {
        return;
    }
    if (mSeCallFlag) {
        if (mSeCallFlag != mOldSeCallFlag) {
            mSeState = 1;
        }
    }
    if (!mIsUseThisID) {
        mOldSeCallFlag = mSeCallFlag;
        setSeVolume(mpSe, mSeId, 0xFFFFFFFFu, mSeVolume);
        setSePitch(mpSe, mSeId, 0xFFFFFFFFu, mSePitch);
        if (mSeState != 0) {
            if (mSeState == 1) {
                if ((mSeCallMode - 1u) <= 2u) {
                    callSeTgt();
                } else {
                    if (mSeCallMode == 0) {
                        if (mpSe != nullptr) {
                            if (!mIsUseThisID) {
                                requestSe(mpSe, mSeId, 0xFFFFFFFFu, mSePos);
                            } else {
                                requestSe(mpSe, mSeId, mThisID, mSePos);
                            }
                        }
                    } else {
                        if (mSeCallMode == 4) {
                            if (mpSe != nullptr) {
                                if (!mIsUseThisID) {
                                    requestSe(mpSe, mSeId, 0xFFFFFFFFu);
                                } else {
                                    requestSe(mpSe, mSeId, mThisID);
                                }
                            }
                        }
                    }
                }
                mSeState = 0;
                mSeCallFlag = false;
                stopSeModelTransOff();
            } else {
                if (mSeState != 2) {
                    stopSeModelTransOff();
                } else {
                    stopSe(mpSe, mSeId, 0xFFFFFFFFu);
                    mSeState = 0;
                }
            }
        }
    } else {
        u32 thisID = mThisID;
        mOldSeCallFlag = mSeCallFlag;
        setSeVolume(mpSe, mSeId, thisID, mSeVolume);
        setSePitch(mpSe, mSeId, thisID, mSePitch);
        if (mSeState != 0) {
            if (mSeState == 1) {
                if ((mSeCallMode - 1u) <= 2u) {
                    callSeTgt();
                } else {
                    if (mSeCallMode == 0) {
                        if (mpSe != nullptr) {
                            if (!mIsUseThisID) {
                                requestSe(mpSe, mSeId, 0xFFFFFFFFu, mSePos);
                            } else {
                                requestSe(mpSe, mSeId, mThisID, mSePos);
                            }
                        }
                    } else {
                        if (mSeCallMode == 4) {
                            if (mpSe != nullptr) {
                                if (!mIsUseThisID) {
                                    requestSe(mpSe, mSeId, 0xFFFFFFFFu);
                                } else {
                                    requestSe(mpSe, mSeId, mThisID);
                                }
                            }
                        }
                    }
                }
                mSeState = 0;
                mSeCallFlag = false;
                stopSeModelTransOff();
            } else {
                if (mSeState != 2) {
                    stopSeModelTransOff();
                } else {
                    stopSe(mpSe, mSeId, thisID);
                    mSeState = 0;
                }
            }
        }
    }
}

void uSoundSe::callSeTgt() {
    if (mpTgtModel) {
        if (mpSe) {
            switch (mSeCallMode) {
            case 1:
                requestSe(mpSe, mSeId, getThisID(), mpTgtModel, -1);
                break;
            case 2: {
                uModel::Joint* p_Joint;
                MtVector3 se_pos;
                p_Joint = mpTgtModel->getJointFromNo(static_cast<u8>(mJointId));
                if (p_Joint) {
                    se_pos = p_Joint->mWmat.m[3];
                    requestSe(mpSe, mSeId, getThisID(), se_pos);
                }
                break;
            }
            case 3:
                requestSe(mpSe, mSeId, getThisID(), mpTgtModel, mJointId);
                break;
            }
        }
    }
}

void uSoundSe::stopSeModelTransOff() {
}

void uSoundSe::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpSe", "resource", static_cast<void*>(&mpSe), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSeId", &mSeId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSeCallFlag", &mSeCallFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSeCallMode", &mSeCallMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTgtModel", reinterpret_cast<MtObject* *>(&mpTgtModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointId", &mJointId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSePos", &mSePos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSeVolume", &mSeVolume, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSePitch", &mSePitch, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUseThisID", &mIsUseThisID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionalFlag", &mConditionalFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mConditionalNo", &mConditionalNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndReqMode", &mEndReqMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEndRequest", "resource", static_cast<void*>(&mpEndRequest), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEndRequestId", &mEndRequestId, 0u, 0u);
}

MtUI* uSoundSe::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

u32 uSoundSe::getSeStatus(rSoundRequest* pRequest, const u32 reqNo, const u32 thisId) {
    if (sSound::getInstance() != nullptr) {
        return sSound::getInstance()->getSeStatus(pRequest, reqNo, thisId);
    } else {
        return 0;
    }
}

bool uSoundSe::isDemoFinished() {
    return false;
}

bool uSoundSe::checkConditional() {
    return true;
}

void uSoundSe::setSeVolume(rSoundRequest* pRequest, u32 reqNo, u32 thisId, f32 volume) {
    sSound* t0 = sSound::getInstance();
    if (t0 == nullptr) {
        return;
    }
    if (-96.0f >= volume) {
        static_cast<sSoundExt*>(t0)->setSeVolumeRatio(pRequest, reqNo, thisId, 0.0f, false);
        static_cast<sSoundExt*>(sSound::getInstance())->setSeEffectVolumeRatio(pRequest, reqNo, thisId, 0.0f, false);
        sSound::getInstance()->setSeLFEVolumeRatio(pRequest, reqNo, thisId, 0.0f, false);
    } else {
        f32 volumeSub = powf(10.0f, volume / 20.0f);
        static_cast<sSoundExt*>(t0)->setSeVolumeRatio(pRequest, reqNo, thisId, volumeSub, false);
        static_cast<sSoundExt*>(sSound::getInstance())->setSeEffectVolumeRatio(pRequest, reqNo, thisId, volumeSub, false);
        sSound::getInstance()->setSeLFEVolumeRatio(pRequest, reqNo, thisId, volumeSub, false);
    }
}

void uSoundSe::setSePitch(rSoundRequest* pRequest, u32 reqNo, u32 thisId, f32 pitch) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    sSound::getInstance()->setSePitchRel(pRequest, reqNo, thisId, static_cast<int>(pitch), false);
}

void uSoundSe::stopSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    sSound::getInstance()->stopSe(pRequest, reqNo, thisId, false);
}

void uSoundSe::requestSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pRequest, reqNo, thisId, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundSe::requestSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId, MtVector3& pos) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pRequest, reqNo, thisId, pos, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

void uSoundSe::requestSe(rSoundRequest* pRequest, u32 reqNo, u32 thisId, uCoord* pCoord, s32 jointId) {
    if (sSound::getInstance() == nullptr) {
        return;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pRequest, reqNo, thisId, pCoord, jointId, 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
}

const MtDTI& uSoundSe::getDTI() const {
    return uSoundSe::DTI;
}

