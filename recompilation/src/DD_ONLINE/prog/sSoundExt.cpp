// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sSoundExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../generated/shared/MtMathUtil.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtType.h"
#include "aLobby.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cEditParam.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpMotionSe.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nWeapon.h"
#include "rArchiveListArray.h"
#include "rCharacterEdit.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "rSndPitchLimit.h"
#include "rSoundAreaInfo.h"
#include "rSoundAttributeSe.h"
#include "../../XFramework/rSoundCurveSet.h"
#include "../../XFramework/rSoundDirectionalSet.h"
#include "../../XFramework/rSoundEQ.h"
#include "rSoundHitInfo.h"
#include "rSoundOptData.h"
#include "rSoundParamOfs.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundReverb.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rSoundSubMixer.h"
#include "rSoundSubMixerSet.h"
#include "rStageInfo.h"
#include "rWeaponResTable.h"
#include "rWepCateResTbl.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCamera.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sWeatherManager.h"
#include "../../XFramework/uCamera.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uPlayer.h"
#include "uShlBase.h"
#include "uSoundOcclusion.h"
#include "uSoundSubMixer.h"
#include "uStageJoint.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void intersectVolume(sSound::VoiceAccessor& va, void* arg);

static const RandomPitchData sSoundExt__mRandomPitchTbl[15] = {
    {0, 0},
    {-25, 25},
    {-50, 50},
    {-75, 75},
    {-100, 100},
    {-150, 150},
    {-200, 200},
    {-250, 250},
    {-100, 100},
    {-100, 100},
    {-100, 100},
    {-100, 100},
    {-100, 100},
    {-100, 100},
    {-100, 100},
};

static const MT_ENUM SoundArmroSrqrTable[8] = {
    {"", 0},
    {"RES_ID_ARMOR_CLO_SRQR", 1},
    {"RES_ID_ARMOR_CLO_S_SRQR", 2},
    {"RES_ID_ARMOR_IRO_SRQR", 3},
    {"RES_ID_ARMOR_IRO_S_SRQR", 4},
    {"RES_ID_ARMOR_LEA_SRQR", 5},
    {"RES_ID_ARMOR_LEA_S_SRQR", 6},
    {"", 7},
};

static const MT_ENUM SoundHitInfoTable[15] = {
    {"", 0},
    {"RES_ID_WEP300_SHI", 1},
    {"RES_ID_WEP301_SHI", 2},
    {"RES_ID_WEP302_SHI", 3},
    {"RES_ID_WEP303_SHI", 4},
    {"RES_ID_WEP304_SHI", 5},
    {"RES_ID_WEP305_SHI", 6},
    {"RES_ID_WEP306_SHI", 7},
    {"RES_ID_WEP307_SHI", 8},
    {"RES_ID_WEP308_SHI", 9},
    {"RES_ID_WEP309_SHI", 10},
    {"RES_ID_WEP310_SHI", 11},
    {"RES_ID_WEP311_SHI", 12},
    {"RES_ID_WEP312_SHI", 13},
    {"RES_ID_WEP313_SHI", 14},
};

static const MT_ENUM SoundHitSrqrTable[14] = {
    {"RES_ID_HIT_WATER_SRQR", 0},
    {"RES_ID_HIT_BODY_SRQR", 1},
    {"RES_ID_HIT_BONE_SRQR", 2},
    {"RES_ID_HIT_WOOD_SRQR", 3},
    {"RES_ID_HIT_STONE_SRQR", 4},
    {"RES_ID_HIT_IRON_SRQR", 5},
    {"RES_ID_HIT_SMOKE_SRQR", 6},
    {"RES_ID_HIT_ALCHE_SRQR", 7},
    {"RES_ID_HIT_WEEK_SRQR", 8},
    {"RES_ID_HIT_WEEK2_SRQR", 9},
    {"RES_ID_HIT_ETC00_SRQR", 12},
    {"RES_ID_HIT_ETC01_SRQR", 12},
    {"RES_ID_HIT_ICE_SRQR", 10},
    {"RES_ID_HIT_EROSION_SRQR", 11},
};

u32 mViewPortBit = 1;

u32 CALLBACK_SE_NP = 1;

u32 CALLBACK_SE = 3;

u32 CALLBACK_STREAM = 4;

MtObject* sSoundExt::cVoiceRequest::MyDTI::newInstance() const {
    return new (16u) sSoundExt::cVoiceRequest;
}

MtObject* sSoundExt::cNonStopStream::MyDTI::newInstance() const {
    return new (16u) sSoundExt::cNonStopStream;
}

sSoundExt::cVoiceRequest::~cVoiceRequest() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

MtObject* sSoundExt::MyDTI::newInstance() const {
    return new (16u) sSoundExt(0u, 0u, static_cast<sSound::SOUNDDRIVER_INIT_PARAM*>(nullptr));
}

void* sSoundExt::operator new(size_t sz, u32 align) {
    return sSoundExt::getAllocator()->memAlloc(sz, align, sSoundExt::DTI.getID());
}

MtObject* cSplitBgm::MyDTI::newInstance() const {
    return new (16u) cSplitBgm;
}

__attribute__((weak)) void intersectVolume(sSound::VoiceAccessor& va, void* arg) {
    DDON_STUB("intersectVolume")
    /* stub */
}

void sSoundExt::moveAmbientVolumeChange(u32 hour, f32 changeDb, u32 changeType, sSound::VoiceAccessor& va) {
    bool isSpkSet = false;
    s32 nCalcLoop = 1;
    f32 MaxVol = 0.0f;
    u32 nowTime = 0;
    u32 startTime = 0;
    f32 percent = 0.0f;
    f32 db = 0.0f;
    
    if (va.doesHaveSpeakerSet()) {
        nCalcLoop = va.getChannelNum();
        isSpkSet = true;
    }
    
    startTime = hour * 60 * 60 * 1000;
    
    for (s32 j = 0; j < nCalcLoop; j++) {
        for (u32 i = 0; i < 4; i++) {
            if (mViewPortBit & (1 << i)) {
                nowTime = sGame::getInstance()->getGameTime();
                nowTime -= startTime;
    
                if (changeType == 0) {
                    percent = static_cast<f32>(nowTime) / (60.0f * 60.0f * 1000.0f);
                } else if (changeType == 1) {
                    percent = static_cast<f32>((60 * 60 * 1000) - nowTime) / (60.0f * 60.0f * 1000.0f);
                } else if (changeType == 2) {
                    percent = static_cast<f32>(nowTime) / (60.0f * 60.0f * 1000.0f);
                }
    
                MaxVol = percent * changeDb;
                db = va.getSpeakerIntersectVolume(j, i, 1);
                db -= MaxVol;
    
                if (isSpkSet) {
                    va.setSpeakerIntersectVolume(db, j, i, 1);
                } else {
                    va.setIntersectVolume(db, i, 1);
                }
            }
        }
    }
}

void sSoundExt::moveWeatherVolumeChange(sSound::VoiceAccessor& va) {
    bool isSpkSet = false;
    s32 nCalcLoop = 1;
    f32 MaxVol = 0.0f;
    
    f32 weather_vol = sWeatherManager::getInstance()->getWeatherSoundVolume();
    if (weather_vol < 1.1920929e-07f) {
        return;
    }
    
    if (va.doesHaveSpeakerSet()) {
        isSpkSet = true;
        nCalcLoop = static_cast<s32>(va.getChannelNum());
    } else {
        isSpkSet = false;
        nCalcLoop = 1;
    }
    
    for (s32 j = 0; j < nCalcLoop; j++) {
        for (u32 i = 0; i < 4; i++) {
            if ((mViewPortBit & (1 << i)) != 0) {
                MaxVol = va.getSpeakerIntersectVolume(j, i, 1);
                MaxVol -= weather_vol;
                if (MaxVol < -96.0f) {
                    MaxVol = -96.0f;
                }
    
                if (isSpkSet) {
                    va.setSpeakerIntersectVolume(MaxVol, j, i, 1);
                } else {
                    va.setIntersectVolume(MaxVol, i, 1);
                }
            }
        }
    }
}

sSoundExt::sSoundExt(u32 efx0, u32 efx1, sSound::SOUNDDRIVER_INIT_PARAM* pParams) : sSound(efx0, efx1, pParams) {
    setEncPath("tool\\Sound\\PS4ENV\\at9_enc", sSound::ENC_SOUND_KIND_SE);
    setEncPath("tool\\Sound\\PS4ENV\\at9_enc", sSound::ENC_SOUND_KIND_STREAM);
    init();
    mpuOCC = nullptr;
    initMasterVolumeParam();
    mVoiceRequest.setAutoDelete(true);
    mVoiceRequest.reserve(7u);
    mVoiceRequestHandleCtr = 0u;
    mIsOtherTriggerZoneIn = false;
    mIsGlobalGeneratorZoneOut = false;
    mIsGlobalTriggerZoneOut = false;
    mIsGlobalOcclusionZoneOut = false;
    mIsOtherGeneratorZoneIn = false;
    mprSoundSubMixer = nullptr;
    mprSoundSubMixerSet = nullptr;
    mpSoundSubMixer = nullptr;
    setThreadSafe(true);
    mbPLPos = false;
    mPLPos = MtVector3::Zero;
    mbShareNG = false;
}

void sSoundExt::initMasterVolumeParam() {
    mGameVolCtrlFadeStatus = 0;
    mGameVolCtrlFadeTime = 0.0f;
    mGameVolCtrlFadeTargetVolume = 0.0f;
    mGameVolCtrlFadeVolume = 0.0f;
    mGameVolCtrlVolume = 1.0f;
    mGameVolCtrlFadeVolumeRatio = 1.0f;
}

sSoundExt::~sSoundExt() {
    if (mVoiceRequest.mLength != 0) {
        u32 v0_0 = mVoiceRequest.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mVoiceRequest.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mVoiceRequest.mpArray[i0_3];
                v1_0 = mVoiceRequest.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mVoiceRequest.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mVoiceRequest.mpArray));
    }
    mVoiceRequest.mpArray = nullptr;
    mVoiceRequest.mBufsiz = 0;
    mVoiceRequest.mLength = 0;
    if (mStageSplitAreaResource.mLength != 0) {
        u32 v3_0 = mStageSplitAreaResource.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mStageSplitAreaResource.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mStageSplitAreaResource.mpArray[i3_3];
                v4_0 = mStageSplitAreaResource.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStageSplitAreaResource.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageSplitAreaResource.mpArray));
    }
    mStageSplitAreaResource.mpArray = nullptr;
    mStageSplitAreaResource.mBufsiz = 0;
    mStageSplitAreaResource.mLength = 0;
}

void sSoundExt::setup() {
    this->sSound::setup();
}

void sSoundExt::move() {
    setup();
    mbPLPos = false;
    uHuman* pM = sPlayerManager::getInstance()->getMyPlayer();
    if (pM != nullptr && pM->isBaked()) {
        uModel::Joint* pJoint = pM->getJointFromNo(4);
        if (pJoint != nullptr) {
            mPLPos = MtVector3(pJoint->mWmat.m[3]);
            mbPLPos = true;
        }
    }
    moveArea();
    moveSoundZoneCtrl();
    moveSubMixer();
    moveListeningPosition();
    moveVolume();
    moveVoice();
    sSound::move();
    moveShareNG();
}

__attribute__((weak)) void sSoundExt::moveListeningPosition() {
    DDON_STUB("sSoundExt::moveListeningPosition")
    /* stub */
}

void sSoundExt::moveVoice() {
    if (mVoiceRequest.length() != 0) {
        lock();
        s32 vnum = mVoiceRequest.length();
        for (s32 vcnt = vnum - 1; vcnt >= 0; vcnt--) {
            cVoiceRequest* pvreq = mVoiceRequest[vcnt];
            rSoundStreamRequest* pr = pvreq->mpResource;
            u32 reqNo = pvreq->mReqNo;
            if (pvreq->mStatus == cVoiceRequest::VOICE_STATUS_CANSEL) {
                mVoiceRequest.erase(vcnt);
            } else if (pr != nullptr && reqNo != 0xFFFFFFFF) {
                u32 vnum2 = getStreamVoiceNum();
                for (u32 vcnt2 = 0; vcnt2 < vnum2; vcnt2++) {
                    StreamVoice* pv = const_cast<StreamVoice*>(getStreamVoice(vcnt2));
                    if (pv != nullptr && pv->isRequestKeyMatching(reinterpret_cast<uintptr>(pr), reqNo, reinterpret_cast<uintptr>(pvreq))) {
                        bool isErase = false;
                        switch (pv->mStatus) {
                        case VOICE_STATUS_PLAY:
                            pvreq->setStatus(cVoiceRequest::VOICE_STATUS_PLAY);
                            break;
                        case VOICE_STATUS_PAUSE:
                            pvreq->setStatus(cVoiceRequest::VOICE_STATUS_PAUSE);
                            break;
                        case VOICE_STATUS_PREPARE:
                            break;
                        case VOICE_STATUS_STOP:
                        case VOICE_STATUS_STOPPING:
                            isErase = true;
                            break;
                        }
                        if (isErase) {
                            mVoiceRequest.erase(vcnt);
                            break;
                        }
                    }
                }
            }
        }
        unlock();
    }
}

void sSoundExt::moveShareNG() {
    bool bShareNG = false;
    lock();
    u32 snum = sSound::getInstance()->getStreamVoiceNum();
    for (u32 scnt = 0; scnt < snum; scnt++) {
        const sSound::StreamVoice* pv = sSound::getInstance()->getStreamVoice(scnt);
        if (pv && pv->mStatus != sSound::VOICE_STATUS_STOP) {
            const sSound::StreamVoice* pStream = pv;
            rSoundStreamRequest* prsr = pStream->getRequest();
            u32 reqNo = pStream->mReqNo;
            if (prsr) {
                s32 fano = 15;
                s32 faval = getStreamFreeArea(prsr, reqNo, fano);
                if (faval == 1) {
                    bShareNG = true;
                }
            }
        }
    }
    unlock();
    if (sGUI::getInstance()) {
        if (bShareNG != mbShareNG) {
            if (bShareNG) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setPS4ShareNG(true);
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->setPS4ShareNG(false);
            }
            mbShareNG = bShareNG;
        }
    }
}

void sSoundExt::setOptVolume(u32 category, u32 item, f32 vol) {
    if (mLocalVolume[category][item] != vol) {
        mLocalVolume[category][item] = vol;
    }
}

void sSoundExt::reset() {
    if (mVoiceRequest.mLength != 0) {
        u32 v0_0 = mVoiceRequest.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mVoiceRequest.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mVoiceRequest.mpArray[i0_3];
                v1_0 = mVoiceRequest.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mVoiceRequest.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mVoiceRequest.mpArray));
    }
    mVoiceRequest.mpArray = nullptr;
    mVoiceRequest.mBufsiz = 0;
    mVoiceRequest.mLength = 0;
    if (mStageSplitAreaResource.mLength != 0) {
        u32 v3_0 = mStageSplitAreaResource.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mStageSplitAreaResource.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mStageSplitAreaResource.mpArray[i3_3];
                v4_0 = mStageSplitAreaResource.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStageSplitAreaResource.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageSplitAreaResource.mpArray));
    }
    mStageSplitAreaResource.mpArray = nullptr;
    mStageSplitAreaResource.mBufsiz = 0;
    mStageSplitAreaResource.mLength = 0;
    this->sSound::reset();
}

void sSoundExt::loadCommonData() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_common");
    rSoundCurveSet* pSoundCurve = static_cast<rSoundCurveSet*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_SND_INT_CV_SET_SCSR"), 1u, false));
    if (pSoundCurve == nullptr) {
        sArchiveManager* t2 = sArchiveManager::getInstance();
        ARC_TAGID t3 = rArchiveListArray::convTagId("sound_common");
        rSoundDirectionalSet* pSoundDirSet = static_cast<rSoundDirectionalSet*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_SND_INT_DI_SET_SDSR"), 1u, false));
        if (pSoundDirSet == nullptr) {
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("sound_common");
            cResource* t6 = t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_SND_REVERB_LIST_REVR"), 1u, false);
            if (t6 == nullptr) {
                sArchiveManager* t7 = sArchiveManager::getInstance();
                ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                if (pSoundEQ == nullptr) {
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setEQ(pSoundEQ);
                    pSoundEQ->release();
                    sSound::getInstance()->setEQId(0u, 0u);
                    sSound::getInstance()->setEQId(1u, 0u);
                    sSound::getInstance()->setEQId(2u, 0u);
                    sSound::getInstance()->setEQId(3u, 0u);
                    sSound::getInstance()->setEQId(4u, 0u);
                    sSound::getInstance()->setEQId(5u, 0u);
                    sSound::getInstance()->setEQId(6u, 0u);
                    sSound::getInstance()->setEQId(7u, 0u);
                    sSound::getInstance()->setEQId(8u, 0u);
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                }
            } else {
                rSoundReverb::cSoundReverbData* pReverbData = static_cast<rSoundReverb*>(t6)->getReverbData(0);
                if (pReverbData == nullptr) {
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setReverb(static_cast<rSoundReverb*>(t6));
                    sSound::getInstance()->setReverbId(0u, pReverbData->getReverbId(), 0u);
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                }
            }
        } else {
            sSound::getInstance()->setSoundDirectionalSet(pSoundDirSet);
            pSoundDirSet->release();
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("sound_common");
            cResource* t6 = t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_SND_REVERB_LIST_REVR"), 1u, false);
            if (t6 == nullptr) {
                sArchiveManager* t7 = sArchiveManager::getInstance();
                ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                if (pSoundEQ == nullptr) {
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setEQ(pSoundEQ);
                    pSoundEQ->release();
                    sSound::getInstance()->setEQId(0u, 0u);
                    sSound::getInstance()->setEQId(1u, 0u);
                    sSound::getInstance()->setEQId(2u, 0u);
                    sSound::getInstance()->setEQId(3u, 0u);
                    sSound::getInstance()->setEQId(4u, 0u);
                    sSound::getInstance()->setEQId(5u, 0u);
                    sSound::getInstance()->setEQId(6u, 0u);
                    sSound::getInstance()->setEQId(7u, 0u);
                    sSound::getInstance()->setEQId(8u, 0u);
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                }
            } else {
                rSoundReverb::cSoundReverbData* pReverbData = static_cast<rSoundReverb*>(t6)->getReverbData(0);
                if (pReverbData == nullptr) {
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setReverb(static_cast<rSoundReverb*>(t6));
                    sSound::getInstance()->setReverbId(0u, pReverbData->getReverbId(), 0u);
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        sSound::getInstance()->setSoundCurveSet(pSoundCurve);
        pSoundCurve->release();
        sArchiveManager* t2 = sArchiveManager::getInstance();
        ARC_TAGID t3 = rArchiveListArray::convTagId("sound_common");
        rSoundDirectionalSet* pSoundDirSet = static_cast<rSoundDirectionalSet*>(t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_SND_INT_DI_SET_SDSR"), 1u, false));
        if (pSoundDirSet == nullptr) {
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("sound_common");
            cResource* t6 = t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_SND_REVERB_LIST_REVR"), 1u, false);
            if (t6 == nullptr) {
                sArchiveManager* t7 = sArchiveManager::getInstance();
                ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                if (pSoundEQ == nullptr) {
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setEQ(pSoundEQ);
                    pSoundEQ->release();
                    sSound::getInstance()->setEQId(0u, 0u);
                    sSound::getInstance()->setEQId(1u, 0u);
                    sSound::getInstance()->setEQId(2u, 0u);
                    sSound::getInstance()->setEQId(3u, 0u);
                    sSound::getInstance()->setEQId(4u, 0u);
                    sSound::getInstance()->setEQId(5u, 0u);
                    sSound::getInstance()->setEQId(6u, 0u);
                    sSound::getInstance()->setEQId(7u, 0u);
                    sSound::getInstance()->setEQId(8u, 0u);
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                }
            } else {
                rSoundReverb::cSoundReverbData* pReverbData = static_cast<rSoundReverb*>(t6)->getReverbData(0);
                if (pReverbData == nullptr) {
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setReverb(static_cast<rSoundReverb*>(t6));
                    sSound::getInstance()->setReverbId(0u, pReverbData->getReverbId(), 0u);
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet == nullptr) {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                }
            }
        } else {
            sSound::getInstance()->setSoundDirectionalSet(pSoundDirSet);
            pSoundDirSet->release();
            sArchiveManager* t4 = sArchiveManager::getInstance();
            ARC_TAGID t5 = rArchiveListArray::convTagId("sound_common");
            cResource* t6 = t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_SND_REVERB_LIST_REVR"), 1u, false);
            if (t6 == nullptr) {
                sArchiveManager* t7 = sArchiveManager::getInstance();
                ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                if (pSoundEQ == nullptr) {
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setEQ(pSoundEQ);
                    pSoundEQ->release();
                    sSound::getInstance()->setEQId(0u, 0u);
                    sSound::getInstance()->setEQId(1u, 0u);
                    sSound::getInstance()->setEQId(2u, 0u);
                    sSound::getInstance()->setEQId(3u, 0u);
                    sSound::getInstance()->setEQId(4u, 0u);
                    sSound::getInstance()->setEQId(5u, 0u);
                    sSound::getInstance()->setEQId(6u, 0u);
                    sSound::getInstance()->setEQId(7u, 0u);
                    sSound::getInstance()->setEQId(8u, 0u);
                    setSubMixerResource();
                    sArchiveManager* t9 = sArchiveManager::getInstance();
                    ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                    rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                    if (pSubMixerSet == nullptr) {
                        sArchiveManager* t11 = sArchiveManager::getInstance();
                        ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                        cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                        if (t13 != nullptr) {
                            mprOptionData = static_cast<rSoundOptData*>(t13);
                            t13->addRef();
                            t13->release();
                        }
                    } else {
                        if (mprSoundSubMixerSet == nullptr) {
                            mprSoundSubMixerSet = pSubMixerSet;
                            pSubMixerSet->addRef();
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            pSubMixerSet->release();
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        }
                    }
                }
            } else {
                rSoundReverb::cSoundReverbData* pReverbData = static_cast<rSoundReverb*>(t6)->getReverbData(0);
                if (pReverbData == nullptr) {
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet != nullptr) {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet != nullptr) {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                } else {
                    sSound::getInstance()->setReverb(static_cast<rSoundReverb*>(t6));
                    sSound::getInstance()->setReverbId(0u, pReverbData->getReverbId(), 0u);
                    t6->release();
                    sArchiveManager* t7 = sArchiveManager::getInstance();
                    ARC_TAGID t8 = rArchiveListArray::convTagId("sound_common");
                    rSoundEQ* pSoundEQ = static_cast<rSoundEQ*>(t7->createRes(t8, rArchiveListArray::convSearchId("RES_ID_SND_INT_EQ_LIST_EQUR"), 1u, false));
                    if (pSoundEQ == nullptr) {
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet != nullptr) {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    } else {
                        sSound::getInstance()->setEQ(pSoundEQ);
                        pSoundEQ->release();
                        sSound::getInstance()->setEQId(0u, 0u);
                        sSound::getInstance()->setEQId(1u, 0u);
                        sSound::getInstance()->setEQId(2u, 0u);
                        sSound::getInstance()->setEQId(3u, 0u);
                        sSound::getInstance()->setEQId(4u, 0u);
                        sSound::getInstance()->setEQId(5u, 0u);
                        sSound::getInstance()->setEQId(6u, 0u);
                        sSound::getInstance()->setEQId(7u, 0u);
                        sSound::getInstance()->setEQId(8u, 0u);
                        setSubMixerResource();
                        sArchiveManager* t9 = sArchiveManager::getInstance();
                        ARC_TAGID t10 = rArchiveListArray::convTagId("sound_common");
                        rSoundSubMixerSet* pSubMixerSet = static_cast<rSoundSubMixerSet*>(t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SND_SUBMIXER_SET_SMS"), 1u, false));
                        if (pSubMixerSet == nullptr) {
                            sArchiveManager* t11 = sArchiveManager::getInstance();
                            ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                            cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                            if (t13 != nullptr) {
                                mprOptionData = static_cast<rSoundOptData*>(t13);
                                t13->addRef();
                                t13->release();
                            }
                        } else {
                            if (mprSoundSubMixerSet != nullptr) {
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            } else {
                                mprSoundSubMixerSet = pSubMixerSet;
                                pSubMixerSet->addRef();
                                pSubMixerSet->release();
                                sArchiveManager* t11 = sArchiveManager::getInstance();
                                ARC_TAGID t12 = rArchiveListArray::convTagId("sound_common");
                                cResource* t13 = t11->createRes(t12, rArchiveListArray::convSearchId("RES_ID_OPTION_SOT"), 1u, false);
                                if (t13 != nullptr) {
                                    mprOptionData = static_cast<rSoundOptData*>(t13);
                                    t13->addRef();
                                    t13->release();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void sSoundExt::setSubMixerResource() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_common");
    rSoundSubMixer* pResource = static_cast<rSoundSubMixer*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_MIX000_INI_SMXR"), 1u, false));
    if (pResource == nullptr) {
        return;
    }
    pResource->addRef();
    mprSoundSubMixer = pResource;
    uSoundSubMixer* t2 = new (16u) uSoundSubMixer;
    if ((mpSoundSubMixer = t2) == nullptr) {
        return;
    }
    if (t2->initSubMixer(static_cast<u8>(8), mprSoundSubMixer)) {
        mpSoundSubMixer->setUseFreeAreaNo(static_cast<s8>(10));
    } else {
        if (mpSoundSubMixer != nullptr) {
            delete mpSoundSubMixer;
            mpSoundSubMixer = nullptr;
        }
    }
    pResource->release();
}

void sSoundExt::releaseCommonData() {
    setSoundCurveSet(static_cast<rSoundCurveSet*>(nullptr));
    setSoundDirectionalSet(static_cast<rSoundDirectionalSet*>(nullptr));
    setReverb(static_cast<rSoundReverb*>(nullptr));
    setEQ(static_cast<rSoundEQ*>(nullptr));
    if (mpSoundSubMixer != nullptr) {
        delete mpSoundSubMixer;
        mpSoundSubMixer = nullptr;
    }
    if (mprSoundSubMixer != nullptr) {
        mprSoundSubMixer->release();
        mprSoundSubMixer = nullptr;
    }
    if (mprSoundSubMixerSet != nullptr) {
        mprSoundSubMixerSet->release();
        mprSoundSubMixerSet = nullptr;
        releaseNoStopStreamAll();
        cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
        if (mBgmSystemTicket != t1) {
            sArchiveManager::getInstance()->returnTicket(mBgmSystemTicket);
            mBgmSystemTicket = t1;
        }
        if (mprOptionData != nullptr) {
            mprOptionData->release();
            mprOptionData = nullptr;
        }
    } else {
        releaseNoStopStreamAll();
        cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
        if (mBgmSystemTicket != t1) {
            sArchiveManager::getInstance()->returnTicket(mBgmSystemTicket);
            mBgmSystemTicket = t1;
        }
        if (mprOptionData != nullptr) {
            mprOptionData->release();
            mprOptionData = nullptr;
        }
    }
}

void sSoundExt::releaseNoStopStreamAll() {
    if (mNoStopStream[0].getStreamRequest() != nullptr) {
        mNoStopStream[0].getStreamRequest()->release();
        mNoStopStream[0].mpNoStopStreamDTI = nullptr;
        mNoStopStream[0].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[1].getStreamRequest() != nullptr) {
        mNoStopStream[1].getStreamRequest()->release();
        mNoStopStream[1].mpNoStopStreamDTI = nullptr;
        mNoStopStream[1].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[2].getStreamRequest() != nullptr) {
        mNoStopStream[2].getStreamRequest()->release();
        mNoStopStream[2].mpNoStopStreamDTI = nullptr;
        mNoStopStream[2].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[3].getStreamRequest() != nullptr) {
        mNoStopStream[3].getStreamRequest()->release();
        mNoStopStream[3].mpNoStopStreamDTI = nullptr;
        mNoStopStream[3].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[4].getStreamRequest() != nullptr) {
        mNoStopStream[4].getStreamRequest()->release();
        mNoStopStream[4].mpNoStopStreamDTI = nullptr;
        mNoStopStream[4].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[5].getStreamRequest() != nullptr) {
        mNoStopStream[5].getStreamRequest()->release();
        mNoStopStream[5].mpNoStopStreamDTI = nullptr;
        mNoStopStream[5].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[6].getStreamRequest() != nullptr) {
        mNoStopStream[6].getStreamRequest()->release();
        mNoStopStream[6].mpNoStopStreamDTI = nullptr;
        mNoStopStream[6].mpNoStopStream = nullptr;
    }
    if (mNoStopStream[7].getStreamRequest() != nullptr) {
        mNoStopStream[7].getStreamRequest()->release();
        mNoStopStream[7].mpNoStopStreamDTI = nullptr;
        mNoStopStream[7].mpNoStopStream = nullptr;
    }
}

void sSoundExt::returnTicketNoStopAtream() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mBgmSystemTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mBgmSystemTicket);
    mBgmSystemTicket = t0;
}

void sSoundExt::loadGameCommon() {
    // Approximate from the ELF
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_game_common");
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_HM_OFFSET"), 1u, false);
    if (t2 != nullptr) {
        mprHmParamOfs = static_cast<rSoundParamOfs*>(t2);
        t2->addRef();
        t2->release();
    }
    sArchiveManager* t3 = sArchiveManager::getInstance();
    ARC_TAGID t4 = rArchiveListArray::convTagId("sound_game_common");
    cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_GAME_BUFF_SRQR"), 1u, false);
    if (t5 != nullptr) {
        mprGameBuffRequest = static_cast<rSoundRequest*>(t5);
    }
    rSoundRequest* * p0_12 = &mprArmorSeRequest[0];
    for (unsigned int i0_13 = 0; i0_13 != 128; p0_12 += 1, i0_13 = i0_13 + 16u) {
        const unsigned long t6 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(reinterpret_cast<const char*>(SoundArmroSrqrTable) + i0_13) + 0);
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t6) + 0)) != 0) {
            sArchiveManager* t7 = sArchiveManager::getInstance();
            ARC_TAGID t8 = rArchiveListArray::convTagId("sound_game_common");
            cResource* t9 = t7->createRes(t8, rArchiveListArray::convSearchId(reinterpret_cast<MT_CTSTR>(t6)), 1u, false);
            if (t9 != nullptr) {
                *p0_12 = static_cast<rSoundRequest*>(t9);
            }
        }
    }
    sArchiveManager* t10 = sArchiveManager::getInstance();
    ARC_TAGID t11 = rArchiveListArray::convTagId("sound_game_common");
    cResource* t12 = t10->createRes(t11, rArchiveListArray::convSearchId("RES_ID_INGAME_DEMO_STQR"), 1u, false);
    if (t12 != nullptr) {
        mprFsmEvBgmRequest = static_cast<rSoundStreamRequest*>(t12);
    }
    sArchiveManager* t13 = sArchiveManager::getInstance();
    ARC_TAGID t14 = rArchiveListArray::convTagId("sound_game_common");
    cResource* t15 = t13->createRes(t14, rArchiveListArray::convSearchId("RES_ID_SHL_JOB_SHARE_SRQR"), 1u, false);
    if (t15 != nullptr) {
        mprShlJobShareRequest = static_cast<rSoundRequest*>(t15);
    }
    sArchiveManager* t16 = sArchiveManager::getInstance();
    ARC_TAGID t17 = rArchiveListArray::convTagId("sound_game_common");
    cResource* t18 = t16->createRes(t17, rArchiveListArray::convSearchId("RES_ID_EM_SHARE_SRQR"), 1u, false);
    if (t18 != nullptr) {
        mprEnemyShareRequest = static_cast<rSoundRequest*>(t18);
    }
}

void sSoundExt::releaseGameCommon() {
    if (mprHmParamOfs != nullptr) {
        mprHmParamOfs->release();
        mprHmParamOfs = nullptr;
    }
    if (mprGameBuffRequest != nullptr) {
        mprGameBuffRequest->release();
        mprGameBuffRequest = nullptr;
    }
    releaseArmorSeSrqResource();
    if (mprFsmEvBgmRequest != nullptr) {
        mprFsmEvBgmRequest->release();
        mprFsmEvBgmRequest = nullptr;
    }
    if (mprShlJobShareRequest != nullptr) {
        mprShlJobShareRequest->release();
        mprShlJobShareRequest = nullptr;
    }
    if (mprEnemyShareRequest == nullptr) {
        return;
    }
    mprEnemyShareRequest->release();
    mprEnemyShareRequest = nullptr;
}

void sSoundExt::releaseArmorSeSrqResource() {
    if (mprArmorSeRequest[0] != nullptr) {
        mprArmorSeRequest[0]->cResource::release();
        mprArmorSeRequest[0] = nullptr;
    }
    if (mprArmorSeRequest[1] != nullptr) {
        mprArmorSeRequest[1]->cResource::release();
        mprArmorSeRequest[1] = nullptr;
    }
    if (mprArmorSeRequest[2] != nullptr) {
        mprArmorSeRequest[2]->cResource::release();
        mprArmorSeRequest[2] = nullptr;
    }
    if (mprArmorSeRequest[3] != nullptr) {
        mprArmorSeRequest[3]->cResource::release();
        mprArmorSeRequest[3] = nullptr;
    }
    if (mprArmorSeRequest[4] != nullptr) {
        mprArmorSeRequest[4]->cResource::release();
        mprArmorSeRequest[4] = nullptr;
    }
    if (mprArmorSeRequest[5] != nullptr) {
        mprArmorSeRequest[5]->cResource::release();
        mprArmorSeRequest[5] = nullptr;
    }
    if (mprArmorSeRequest[6] != nullptr) {
        mprArmorSeRequest[6]->cResource::release();
        mprArmorSeRequest[6] = nullptr;
    }
    if (mprArmorSeRequest[7] != nullptr) {
        mprArmorSeRequest[7]->cResource::release();
        mprArmorSeRequest[7] = nullptr;
    }
}

void sSoundExt::loadBattleCommon() {
    loadHitSeSrqResource();
    loadHitSeTableResource();
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_battle_common");
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_MAGIC_CAST_SRQR"), 1u, false);
    if (t2 != nullptr) {
        mprMagicRequest = static_cast<rSoundRequest*>(t2);
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("sound_battle_common");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_ENCHANT_SRQR"), 1u, false);
        if (t5 != nullptr) {
            mprEnchantRequest = static_cast<rSoundRequest*>(t5);
            sArchiveManager* t6 = sArchiveManager::getInstance();
            ARC_TAGID t7 = rArchiveListArray::convTagId("sound_battle_common");
            cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_HIT_ENCHANT_SRQR"), 1u, false);
            if (t8 != nullptr) {
                mprHitEnchantRequest = static_cast<rSoundRequest*>(t8);
            }
        } else {
            sArchiveManager* t6 = sArchiveManager::getInstance();
            ARC_TAGID t7 = rArchiveListArray::convTagId("sound_battle_common");
            cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_HIT_ENCHANT_SRQR"), 1u, false);
            if (t8 != nullptr) {
                mprHitEnchantRequest = static_cast<rSoundRequest*>(t8);
            }
        }
    } else {
        sArchiveManager* t3 = sArchiveManager::getInstance();
        ARC_TAGID t4 = rArchiveListArray::convTagId("sound_battle_common");
        cResource* t5 = t3->createRes(t4, rArchiveListArray::convSearchId("RES_ID_ENCHANT_SRQR"), 1u, false);
        if (t5 != nullptr) {
            mprEnchantRequest = static_cast<rSoundRequest*>(t5);
            sArchiveManager* t6 = sArchiveManager::getInstance();
            ARC_TAGID t7 = rArchiveListArray::convTagId("sound_battle_common");
            cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_HIT_ENCHANT_SRQR"), 1u, false);
            if (t8 != nullptr) {
                mprHitEnchantRequest = static_cast<rSoundRequest*>(t8);
            }
        } else {
            sArchiveManager* t6 = sArchiveManager::getInstance();
            ARC_TAGID t7 = rArchiveListArray::convTagId("sound_battle_common");
            cResource* t8 = t6->createRes(t7, rArchiveListArray::convSearchId("RES_ID_HIT_ENCHANT_SRQR"), 1u, false);
            if (t8 != nullptr) {
                mprHitEnchantRequest = static_cast<rSoundRequest*>(t8);
            }
        }
    }
}

void sSoundExt::loadHitSeSrqResource() {
    for (u32 i = 0; i < 12; i++) {
        for (u32 j = 0; j < 14; j++) {
            if (SoundHitSrqrTable[j].value == i) {
                rSoundRequest* pSrq = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("sound_battle_common"), rArchiveListArray::convSearchId(SoundHitSrqrTable[j].name), 1, false));
                if (pSrq != nullptr) {
                    mprHitSeRequest[i] = pSrq;
                    break;
                }
            }
        }
    }
    rSoundRequest* pSrq = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("sound_battle_common"), rArchiveListArray::convSearchId("RES_ID_HIT_ETC01_SRQR"), 1, false));
    if (pSrq != nullptr) {
        mprHitSePlAddRequest = pSrq;
    }
}

void sSoundExt::loadHitSeTableResource() {
    // workaround
    static const MT_ENUM SoundEmHitInfoTable[3] = {
        {"RES_ID_EM_HIT_SMALL_SHI", 0},
        {"RES_ID_EM_HIT_MID_SHI", 1},
        {"RES_ID_EM_HIT_LARGE_SHI", 2},
    };
    for (u32 i = 0; i < 15; i++) {
        for (u32 j = 0; j < 15; j++) {
            if (i == SoundHitInfoTable[j].value) {
                if (SoundHitInfoTable[j].name[0] != '\0') {
                    rSoundHitInfo* pData = static_cast<rSoundHitInfo*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("sound_battle_common"), rArchiveListArray::convSearchId(SoundHitInfoTable[j].name), 1, false));
                    if (pData != nullptr) {
                        mprHitInfoResource[i] = pData;
                        break;
                    }
                }
            }
        }
    }
    for (u32 i = 0; i < 3; i++) {
        for (u32 j = 0; j < 3; j++) {
            if (i == SoundEmHitInfoTable[j].value) {
                rSoundHitInfo* pData = static_cast<rSoundHitInfo*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("sound_battle_common"), rArchiveListArray::convSearchId(SoundEmHitInfoTable[j].name), 1, false));
                if (pData != nullptr) {
                    mprHitInfoEmResource[i] = pData;
                }
            }
        }
    }
}

void sSoundExt::releaseBattleCommon() {
    releaseHitSeSrqResource();
    for (unsigned int i0_3 = 0; i0_3 != 15; i0_3 = i0_3 + 1u) {
        if (mprHitInfoResource[i0_3] != nullptr) {
            mprHitInfoResource[i0_3]->cResource::release();
            mprHitInfoResource[i0_3] = nullptr;
        }
    }
    if (mprHitInfoEmResource[0] != nullptr) {
        mprHitInfoEmResource[0]->cResource::release();
        mprHitInfoEmResource[0] = nullptr;
    }
    if (mprHitInfoEmResource[1] != nullptr) {
        mprHitInfoEmResource[1]->cResource::release();
        mprHitInfoEmResource[1] = nullptr;
    }
    if (mprHitInfoEmResource[2] != nullptr) {
        mprHitInfoEmResource[2]->cResource::release();
        mprHitInfoEmResource[2] = nullptr;
    }
    if (mprMagicRequest != nullptr) {
        mprMagicRequest->release();
        mprMagicRequest = nullptr;
    }
    if (mprEnchantRequest != nullptr) {
        mprEnchantRequest->release();
        mprEnchantRequest = nullptr;
    }
    if (mprHitEnchantRequest != nullptr) {
        mprHitEnchantRequest->release();
        mprHitEnchantRequest = nullptr;
    }
}

void sSoundExt::releaseHitSeSrqResource() {
    if (mprHitSeRequest[0] != nullptr) {
        mprHitSeRequest[0]->cResource::release();
        mprHitSeRequest[0] = nullptr;
    }
    if (mprHitSeRequest[1] != nullptr) {
        mprHitSeRequest[1]->cResource::release();
        mprHitSeRequest[1] = nullptr;
    }
    if (mprHitSeRequest[2] != nullptr) {
        mprHitSeRequest[2]->cResource::release();
        mprHitSeRequest[2] = nullptr;
    }
    if (mprHitSeRequest[3] != nullptr) {
        mprHitSeRequest[3]->cResource::release();
        mprHitSeRequest[3] = nullptr;
    }
    if (mprHitSeRequest[4] != nullptr) {
        mprHitSeRequest[4]->cResource::release();
        mprHitSeRequest[4] = nullptr;
    }
    if (mprHitSeRequest[5] != nullptr) {
        mprHitSeRequest[5]->cResource::release();
        mprHitSeRequest[5] = nullptr;
    }
    if (mprHitSeRequest[6] != nullptr) {
        mprHitSeRequest[6]->cResource::release();
        mprHitSeRequest[6] = nullptr;
    }
    if (mprHitSeRequest[7] != nullptr) {
        mprHitSeRequest[7]->cResource::release();
        mprHitSeRequest[7] = nullptr;
    }
    if (mprHitSeRequest[8] != nullptr) {
        mprHitSeRequest[8]->cResource::release();
        mprHitSeRequest[8] = nullptr;
    }
    if (mprHitSeRequest[9] != nullptr) {
        mprHitSeRequest[9]->cResource::release();
        mprHitSeRequest[9] = nullptr;
    }
    if (mprHitSeRequest[10] != nullptr) {
        mprHitSeRequest[10]->cResource::release();
        mprHitSeRequest[10] = nullptr;
    }
    if (mprHitSeRequest[11] != nullptr) {
        mprHitSeRequest[11]->cResource::release();
        mprHitSeRequest[11] = nullptr;
    }
    if (mprHitSePlAddRequest != nullptr) {
        mprHitSePlAddRequest->release();
        mprHitSePlAddRequest = nullptr;
    }
}

rSoundAttributeSe* sSoundExt::loadAttributeSeResource() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_game_common");
    return static_cast<rSoundAttributeSe*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_MT_ATR_ASER"), 1u, false));
}

rSoundRequest* sSoundExt::loadPlVoiceSRQResource(u32 type, u32 no) {
    if (type > 1 || no > 12) {
        return nullptr;
    }
    ARC_TAGID tag_id = createPlVoiceArcTag(type, no);
    rSoundRequest* pSrq = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(tag_id, rArchiveListArray::convSearchId("RES_ID_PL_VOICE_SE"), 1u, false));
    return pSrq;
}

ARC_TAGID sSoundExt::createPlVoiceArcTag(u32 type, u32 no) {
    MtString tag_name;
    if (type != 0) {
        tag_name.format("snd_common_pl_voice_f%02d", (no == 0) ? 1u : no);
    } else {
        tag_name.format("snd_common_pl_voice_m%02d", (no == 0) ? 1u : no);
    }
    return rArchiveListArray::convTagId(tag_name.ptr());
}

rSoundRequest* sSoundExt::loadPawnVoiceSRQResource(u32 type, u32 no, u32 personality) {
    if (type > 1 || no > 12) {
        return nullptr;
    }
    ARC_TAGID tag_id = createPawnVoiceArcTag(type, no, personality);
    rSoundRequest* pSrq = static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(tag_id, rArchiveListArray::convSearchId("RES_ID_PL_VOICE_SE"), 1u, false));
    return pSrq;
}

ARC_TAGID sSoundExt::createPawnVoiceArcTag(u32 type, u32 no, u32 personality) {
    MtString tag_name;
    u32 t1 = no != 0 ? no : 1u;
    if (type != 0) {
        tag_name.format("pw_f%02d_%02d", t1, personality);
    } else {
        tag_name.format("pw_m%02d_%02d", t1, personality);
    }
    return rArchiveListArray::convTagId(tag_name.ptr());
}

rSoundStreamRequest* sSoundExt::loadPawnVoiceStreamResource(u32 type, u32 no, u32 personality) {
    ARC_TAGID tag_id;
    {
        MtString tag_name;
        u32 t1 = no != 0 ? no : 1u;
        if (type != 0) {
            tag_name.format("pw_f%02d_%02d", t1, personality);
        } else {
            tag_name.format("pw_m%02d_%02d", t1, personality);
        }
        tag_id = rArchiveListArray::convTagId(tag_name.ptr());
    }
    rSoundStreamRequest* pSrq = static_cast<rSoundStreamRequest*>(sArchiveManager::getInstance()->createRes(tag_id, rArchiveListArray::convSearchId("RES_ID_PWVO"), 1u, false));
    return pSrq;
}

rSoundStreamRequest* sSoundExt::loadChatVoiceStreamResource(u32 type, u32 no) {
    if (type > 1 || no > 12) {
        return nullptr;
    }
    ARC_TAGID tag_id = createPlVoiceArcTag(type, no);
    rSoundStreamRequest* pSrq = static_cast<rSoundStreamRequest*>(sArchiveManager::getInstance()->createRes(tag_id, rArchiveListArray::convSearchId("RES_ID_CHAT_VOICE"), 1u, false));
    return pSrq;
}

void sSoundExt::createPlVoiceArcStr(MtString& rStr, u32 type, u32 no) {
    if (type != 0) {
        rStr.format("snd_common_pl_voice_f%02d", (no == 0) ? 1u : no);
    } else {
        rStr.format("snd_common_pl_voice_m%02d", (no == 0) ? 1u : no);
    }
}

void sSoundExt::createPawnVoiceArcStr(MtString& rStr, u32 type, u32 no, u32 personality) {
    if (type != 0) {
        rStr.format("pw_f%02d_%02d", (no == 0) ? 1u : no, personality);
    } else {
        rStr.format("pw_m%02d_%02d", (no == 0) ? 1u : no, personality);
    }
}

ARC_TAGID sSoundExt::createPawnTalkVoiceArcTag(u32 type, u32 no) {
    MtString tag_name;
    if (type != 0) {
        tag_name.format("pw_f%02d", no);
    } else {
        tag_name.format("pw_m%02d", no);
    }
    return rArchiveListArray::convTagId(tag_name.ptr());
}

void sSoundExt::loadBgmResource(bool isLobby, bool isSplit, rSoundAreaInfo* pInfo) {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    if (isLobby) {
        ARC_TAGID t1 = rArchiveListArray::convTagId("bgm_lobby");
        mprStageBgmRequest = static_cast<rSoundStreamRequest*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_BGM_LOBBY_STQR"), 1u, false));
        mprBattleBgmRequest = nullptr;
    } else {
        ARC_TAGID t2 = rArchiveListArray::convTagId("bgm_battle");
        mprBattleBgmRequest = static_cast<rSoundStreamRequest*>(t0->createRes(t2, rArchiveListArray::convSearchId("RES_ID_BGM_BATTLE_STQR"), 1u, false));
        if (pInfo != nullptr) {
            if (!isSplit) {
                rSoundStreamRequest* t3 = pInfo->mpBgmSTQRes.mpPtr;
                if (t3 != nullptr) {
                    mprStageBgmRequest = t3;
                    t3->addRef();
                } else {
                    sArchiveManager* t4 = sArchiveManager::getInstance();
                    ARC_TAGID t5 = rArchiveListArray::convTagId("bgm_field01");
                    mprStageBgmRequest = static_cast<rSoundStreamRequest*>(t4->createRes(t5, rArchiveListArray::convSearchId("RES_ID_BGM_FIELD01_STQR"), 1u, false));
                }
            }
        }
    }
}

void sSoundExt::setSePause(bool bpause) {
    u32 snum = sSound::getInstance()->getSeVoiceNum();
    for (u32 scnt = 0; scnt < snum; scnt++) {
        SeVoice* pv = &sSound::getInstance()->mSeVoice[scnt];
        if (pv->mStatus == VOICE_STATUS_STOP) {
            continue;
        }
        rSoundRequest* prsrq = pv->getRequest();
        if (prsrq == nullptr) {
            continue;
        }
        if (pv->mReqNo == 0xFFFFFFFF) {
            continue;
        }
        s32 fno = getSeFreeArea(prsrq, pv->mReqNo, 10);
        switch (fno) {
        case 50:
        case 60:
        case 70:
            if (bpause) {
                pv->pause();
            } else {
                pv->resume();
            }
            break;
        default:
            break;
        }
    }
}

void sSoundExt::loadBgmSplitAreaResource(rSoundAreaInfo* pRes, s8 AreaNo, uintptr thisId) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        cSplitBgm* t0 = new (16u) cSplitBgm;
        if (t0 != nullptr) {
            if (pRes != nullptr) {
                pRes->addRef();
                t0->mpAreaInfo = pRes;
                t0->mThisId = thisId;
                t0->mAreaNo = AreaNo;
                u32 t1 = mStageSplitAreaResource.mLength;
                u32 t2 = mStageSplitAreaResource.mBufsiz;
                if (t1 < t2) {
                    mStageSplitAreaResource.mLength = t1 + 1u;
                    mStageSplitAreaResource.mpArray[t1] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                } else {
                    void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                    memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                    memcpy(t3, static_cast<const void*>(mStageSplitAreaResource.mpArray), static_cast<size_t>(mStageSplitAreaResource.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageSplitAreaResource.mpArray));
                    mStageSplitAreaResource.mpArray = static_cast<MtObject* *>(t3);
                    mStageSplitAreaResource.mBufsiz = t2 + 32u;
                    u32 t4 = mStageSplitAreaResource.mLength;
                    mStageSplitAreaResource.mLength = t4 + 1u;
                    mStageSplitAreaResource.mpArray[t4] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            } else {
                t0->mThisId = thisId;
                t0->mAreaNo = AreaNo;
                u32 t1 = mStageSplitAreaResource.mLength;
                u32 t2 = mStageSplitAreaResource.mBufsiz;
                if (t1 < t2) {
                    mStageSplitAreaResource.mLength = t1 + 1u;
                    mStageSplitAreaResource.mpArray[t1] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                } else {
                    void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                    memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                    memcpy(t3, static_cast<const void*>(mStageSplitAreaResource.mpArray), static_cast<size_t>(mStageSplitAreaResource.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageSplitAreaResource.mpArray));
                    mStageSplitAreaResource.mpArray = static_cast<MtObject* *>(t3);
                    mStageSplitAreaResource.mBufsiz = t2 + 32u;
                    u32 t4 = mStageSplitAreaResource.mLength;
                    mStageSplitAreaResource.mLength = t4 + 1u;
                    mStageSplitAreaResource.mpArray[t4] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        cSplitBgm* t0 = new (16u) cSplitBgm;
        if (t0 != nullptr) {
            if (pRes != nullptr) {
                pRes->addRef();
                t0->mpAreaInfo = pRes;
                t0->mThisId = thisId;
                t0->mAreaNo = AreaNo;
                u32 t1 = mStageSplitAreaResource.mLength;
                u32 t2 = mStageSplitAreaResource.mBufsiz;
                if (t1 < t2) {
                    mStageSplitAreaResource.mLength = t1 + 1u;
                    mStageSplitAreaResource.mpArray[t1] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                } else {
                    void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                    memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                    memcpy(t3, static_cast<const void*>(mStageSplitAreaResource.mpArray), static_cast<size_t>(mStageSplitAreaResource.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageSplitAreaResource.mpArray));
                    mStageSplitAreaResource.mpArray = static_cast<MtObject* *>(t3);
                    mStageSplitAreaResource.mBufsiz = t2 + 32u;
                    u32 t4 = mStageSplitAreaResource.mLength;
                    mStageSplitAreaResource.mLength = t4 + 1u;
                    mStageSplitAreaResource.mpArray[t4] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            } else {
                t0->mThisId = thisId;
                t0->mAreaNo = AreaNo;
                u32 t1 = mStageSplitAreaResource.mLength;
                u32 t2 = mStageSplitAreaResource.mBufsiz;
                if (t1 < t2) {
                    mStageSplitAreaResource.mLength = t1 + 1u;
                    mStageSplitAreaResource.mpArray[t1] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                } else {
                    void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                    memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                    memcpy(t3, static_cast<const void*>(mStageSplitAreaResource.mpArray), static_cast<size_t>(mStageSplitAreaResource.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageSplitAreaResource.mpArray));
                    mStageSplitAreaResource.mpArray = static_cast<MtObject* *>(t3);
                    mStageSplitAreaResource.mBufsiz = t2 + 32u;
                    u32 t4 = mStageSplitAreaResource.mLength;
                    mStageSplitAreaResource.mLength = t4 + 1u;
                    mStageSplitAreaResource.mpArray[t4] = static_cast<MtObject*>(t0);
                    if (mThreadSafe || (cSystem::mJobSafe)) {
                        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                            abort();
                        }
                    }
                }
            }
        } else {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    }
}

void sSoundExt::releaseBgmSplitAreaResource(uintptr thisId) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            goto region_84dc98;
        }
    }
    u32 length;
    length = mStageSplitAreaResource.mLength;
    if (length != 0) {
        MtObject* * v1_1 = mStageSplitAreaResource.mpArray;
        u32 i = 0;
        for (;;) {
            cSplitBgm* pSplit = static_cast<cSplitBgm*>(v1_1[i]);
            if (pSplit != nullptr) {
                if (thisId == pSplit->mThisId) {
                    if (pSplit->getAreaResource() != nullptr) {
                        pSplit->getAreaResource()->release();
                    }
                    break;
                }
            }
            if ((i + 1u) < length) {
                i = i + 1u;
            } else {
                goto region_84dc76;
            }
        }
        if (mStageSplitAreaResource.mAutoDelete) {
            if (mStageSplitAreaResource.mpArray[static_cast<int>(i)] != nullptr) {
                delete mStageSplitAreaResource.mpArray[static_cast<int>(i)];
            }
        }
        u32 v4_0 = mStageSplitAreaResource.mLength;
        if (static_cast<int>(i + 1u) < static_cast<int>(v4_0)) {
            int v4_1 = static_cast<int>(i + 1u);
            for (u32 v4_3 = i;;) {
                mStageSplitAreaResource.mpArray[static_cast<int>(v4_3)] = mStageSplitAreaResource.mpArray[v4_1];
                if (v4_0 != static_cast<unsigned int>(v4_1 + 1)) {
                    v4_3 = v4_1;
                    v4_1 = v4_1 + 1;
                } else {
                    break;
                }
            }
        }
        mStageSplitAreaResource.mLength = v4_0 - 1u;
    }
    region_84dc76:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    } else {
        return;
    }
    region_84dc98:;
    abort();
}

cSplitBgm* sSoundExt::getSplitAreaBgmInfo(s8 areaNo) {
    u32 length = mStageSplitAreaResource.length();
    for (u32 i = 0; i < length; i++) {
        cSplitBgm* pSplit = mStageSplitAreaResource.at(i);
        if (pSplit != nullptr && pSplit->getAreaNo() == areaNo) {
            return pSplit;
        }
    }
    return nullptr;
}

void sSoundExt::releaseBgmResource() {
    if (mprStageBgmRequest != nullptr) {
        mprStageBgmRequest->release();
        mprStageBgmRequest = nullptr;
    }
    if (mprBattleBgmRequest == nullptr) {
        return;
    }
    mprBattleBgmRequest->release();
    mprBattleBgmRequest = nullptr;
}

__attribute__((weak)) rSoundStreamRequest* sSoundExt::getEventBgmResource() {
    DDON_STUB("sSoundExt::getEventBgmResource")
    return nullptr;
}

rSoundStreamRequest* sSoundExt::getFsmEvBgmResource() {
    return mprFsmEvBgmRequest;
}

rSoundRequest* sSoundExt::getHitSeSrqResource(u32 Surface) {
    if (Surface <= 11u) {
        return mprHitSeRequest[Surface];
    } else {
        return nullptr;
    }
}

rSoundHitInfo::cSoundHitInfo* sSoundExt::getHitSeTableResource(u32 wepCategory, u32 attackType, u32 attackLevel, u32 attackReaction, u32 emCategory, bool isThrust) {
    if (emCategory != 0xFFFFFFFFu) {
        if (emCategory <= 2u) {
            if (mprHitInfoEmResource[emCategory] != nullptr) {
                return mprHitInfoEmResource[emCategory]->rSoundHitInfo::getHitInfo(attackType, attackLevel, attackReaction, isThrust);
            }
        }
    } else {
        if (wepCategory <= 14u) {
            if (mprHitInfoResource[wepCategory] != nullptr) {
                return mprHitInfoResource[wepCategory]->rSoundHitInfo::getHitInfo(attackType, attackLevel, attackReaction, isThrust);
            }
        }
    }
    return nullptr;
}

void sSoundExt::setExtractParamOfs(rSoundRequest* pRequest, u32 reqNo, uintptr conThisId, u32 paramIndex) {
    if (paramIndex == 0 || pRequest == nullptr) {
        return;
    }
    rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
    if (pElement == nullptr) {
        return;
    }
    sSound::SOUND_EXTRACT_PARAM ExtParam;
    ExtParam.BookingTimer = static_cast<u16>(pElement->mBookingTimer);
    ExtParam.PriorityMode = pElement->mPrioMode;
    ExtParam.ID_1 = static_cast<s16>(pElement->mID_1 + static_cast<s16>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(paramIndex, PARAM_OFS_ID1)));
    if (ExtParam.ID_1 < 0) {
        ExtParam.ID_1 = 0;
    } else if (ExtParam.ID_1 > 255) {
        ExtParam.ID_1 = 255;
    }
    ExtParam.ID_2 = static_cast<s16>(pElement->mID_2 + static_cast<s16>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(paramIndex, PARAM_OFS_ID2)));
    if (ExtParam.ID_2 < 0) {
        ExtParam.ID_2 = 0;
    } else if (ExtParam.ID_2 > 255) {
        ExtParam.ID_2 = 255;
    }
    ExtParam.ID_3 = static_cast<s16>(pElement->mID_3 + static_cast<s16>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(paramIndex, PARAM_OFS_ID3)));
    if (ExtParam.ID_3 < -1) {
        ExtParam.ID_3 = -1;
    } else if (ExtParam.ID_3 > 255) {
        ExtParam.ID_3 = 0;
    }
    s32 GlobalId = pElement->mGlobal + static_cast<s32>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(paramIndex, PARAM_OFS_GLOBAL));
    if (GlobalId < 0) {
        GlobalId = 0;
    } else if (GlobalId > 3) {
        GlobalId = 3;
    }
    ExtParam.GlobalID = static_cast<u8>(GlobalId);
    s16 paramLimit = static_cast<s16>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(paramIndex, PARAM_OFS_LIMIT));
    s32 Limit = 0;
    if (pElement->mLimit != 0) {
        Limit = pElement->mLimit + paramLimit;
        if (Limit <= 0) {
            Limit = 1;
        } else if (Limit > 255) {
            Limit = 255;
        }
    }
    ExtParam.Limit = static_cast<u8>(Limit);
    s32 Priority = pElement->mPriority + static_cast<s16>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(paramIndex, PARAM_OFS_PRIORITY));
    if (Priority < 0) {
        Priority = 0;
    } else if (Priority > 127) {
        Priority = 127;
    }
    ExtParam.Priority = static_cast<u8>(Priority);
    setSeExtractParam(pRequest, reqNo, conThisId, ExtParam, false);
}

f32 sSoundExt::getParamOfsData(s32 index, u32 param) {
    if (mprHmParamOfs != nullptr) {
        if (static_cast<unsigned int>(index) < mprHmParamOfs->getDataNum()) {
            cSoundParamOfs* pParam = mprHmParamOfs->getData(static_cast<u32>(index));
            if (pParam != nullptr) {
                switch (param) {
                    case 0:
                    {
                        return pParam->getVolume();
                    }
                    case 1:
                    {
                        return static_cast<float>(pParam->mPitchShift);
                    }
                    case 2:
                    {
                        return static_cast<float>(pParam->mProgramNo);
                    }
                    case 3:
                    {
                        return static_cast<float>(pParam->mPriority);
                    }
                    case 4:
                    {
                        return static_cast<float>(pParam->mGlobal);
                    }
                    case 5:
                    {
                        return static_cast<float>(pParam->mID1);
                    }
                    case 6:
                    {
                        return static_cast<float>(pParam->mID2);
                    }
                    case 7:
                    {
                        return static_cast<float>(pParam->mID3);
                    }
                    case 8:
                    {
                        return static_cast<float>(pParam->mLimit);
                    }
                    case 9:
                    {
                        return static_cast<float>(pParam->mCenterVol);
                    }
                    case 10:
                    {
                        return static_cast<float>(pParam->mVolCurveId);
                    }
                    case 11:
                    {
                        return static_cast<float>(pParam->mEffectCurveId);
                    }
                    case 12:
                    {
                        return static_cast<float>(pParam->mLfeCurveId);
                    }
                    case 13:
                    {
                        return static_cast<float>(pParam->mDirectionalCurveId);
                    }
                    case 14:
                    {
                        return static_cast<float>(pParam->mSubmixer);
                    }
                    default:
                    {
                        return 0.0f;
                    }
                }
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

void sSoundExt::setExVolumeParamOfs(rSoundRequest* pRequest, u32 reqNo, uintptr conThisId, u32 paramIndex) {
    if (paramIndex == 0 || pRequest == nullptr) {
        return;
    }
    rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
    if (pElement == nullptr) {
        return;
    }
    s32 volCurveId = pElement->mVolumeCurveID + static_cast<s16>(static_cast<sSoundExt*>(getInstance())->getParamOfsData(paramIndex, PARAM_OFS_VOLUME_CURVE_ID));
    if (volCurveId < -1) {
        volCurveId = -1;
    } else if (volCurveId > 0x7fff) {
        volCurveId = 0x7fff;
    }
    getInstance()->setSeVolumeCurveID(pRequest, reqNo, conThisId, volCurveId, false);
    s32 effCurveId = pElement->mEffectCurveID + static_cast<s16>(static_cast<sSoundExt*>(getInstance())->getParamOfsData(paramIndex, PARAM_OFS_EFFECT_CURVE_ID));
    if (effCurveId < -1) {
        effCurveId = -1;
    } else if (effCurveId > 0x7fff) {
        effCurveId = 0x7fff;
    }
    getInstance()->setSeEffectCurveID(pRequest, reqNo, conThisId, effCurveId, false);
    s32 LFECurveId = pElement->mLFECurveID + static_cast<s16>(static_cast<sSoundExt*>(getInstance())->getParamOfsData(paramIndex, PARAM_OFS_LFE_CURVE_ID));
    if (LFECurveId < -1) {
        LFECurveId = -1;
    } else if (LFECurveId > 0x7fff) {
        LFECurveId = 0x7fff;
    }
    getInstance()->setSeLFECurveID(pRequest, reqNo, conThisId, LFECurveId, false);
    s32 DirectionalCurveId = pElement->mDirectionalCurveID + static_cast<s16>(static_cast<sSoundExt*>(getInstance())->getParamOfsData(paramIndex, PARAM_OFS_DIRECTIONAL_CURVE_ID));
    if (DirectionalCurveId < -1) {
        DirectionalCurveId = -1;
    } else if (DirectionalCurveId > 0x7fff) {
        DirectionalCurveId = 0x7fff;
    }
    getInstance()->setSeDirectionalCurveID(pRequest, reqNo, conThisId, DirectionalCurveId, false);
    u32 CenVol = pElement->mCenterVolume + static_cast<s8>(static_cast<sSoundExt*>(getInstance())->getParamOfsData(paramIndex, PARAM_OFS_CENTER_VOL));
    if (CenVol > 100) {
        CenVol = 100;
    }
    getInstance()->setSeCenterVolume(pRequest, reqNo, conThisId, CenVol, false);
    s32 Pitch = pElement->mPitchShift + static_cast<s16>(static_cast<sSoundExt*>(getInstance())->getParamOfsData(paramIndex, PARAM_OFS_PITCH_SHIFT));
    if (Pitch < -2400) {
        Pitch = -2400;
    } else if (Pitch > 2400) {
        Pitch = 2400;
    }
    getInstance()->setSePitchAbs(pRequest, reqNo, conThisId, Pitch, false);
}

rSoundRequest* sSoundExt::getArmorSeSrqResource(u32 SeType) {
    if (SeType <= 7u) {
        return mprArmorSeRequest[SeType];
    } else {
        return nullptr;
    }
}

uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    uintptr conThisId = checkFreeAreaSetting(pRequest, reqNo, thisId);
    sSound::requestSe(pRequest, reqNo, conThisId, &::intersectVolume, &CALLBACK_SE_NP);
    checkRandomRequest(pRequest, reqNo, thisId);
    if (paramIndex != 0) {
        setSeWorkArea(pRequest, reqNo, conThisId, 1, paramIndex, true);
        s32 tmpReqNo = reqNo;
        do {
            setExtractParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
            setExVolumeParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
            rSoundRequest::Element* pElement = pRequest->getElement(tmpReqNo);
            if (pElement == nullptr) {
                break;
            }
            tmpReqNo = pElement->mLink;
        } while (tmpReqNo != -1);
    }
    return conThisId;
}

__attribute__((weak)) void sSoundExt::checkRandomRequest(rSoundRequest* pRequest, u32 reqNo, uintptr thisId) {
    DDON_STUB("sSoundExt::checkRandomRequest")
    /* stub */
}

void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId) {
    u32 paramIndex = 0;
    s32 pitch = 0;
    if (thisId->isKindOf(uModel::DTI)) {
        uModel* pModel = static_cast<uModel*>(thisId);
        paramIndex = getKindParamOfs(pModel);
        pitch = getEditPitch(pRequest, reqNo, pModel);
    }
    uintptr conThisId = requestSe(pRequest, reqNo, reinterpret_cast<uintptr>(thisId), paramIndex, nullptr, nullptr);
    setSePitchRel(pRequest, reqNo, conThisId, pitch, true);
}

u32 sSoundExt::getKindParamOfs(uModel* pModel) {
    bool isParamOfsOn = false;
    uModel* pTargetModel = nullptr;
    if (pModel->isKindOf(uHuman::DTI)) {
        isParamOfsOn = true;
        pTargetModel = pModel;
    } else if (pModel->isKindOf(uShlBase::DTI)) {
        uModel* pOwner = static_cast<uShlBase*>(pModel)->getOwner();
        if (pOwner != nullptr && pOwner->isKindOf(uHuman::DTI)) {
            isParamOfsOn = true;
            pTargetModel = pOwner;
        }
    }
    if (!isParamOfsOn) {
        return 0;
    }
    u32 index;
    if (static_cast<uDDOModel*>(pTargetModel)->isMyPlayer()) {
        index = 0;
    } else if (static_cast<uDDOModel*>(pTargetModel)->mIsPawn) {
        index = 2;
    } else if (static_cast<uDDOModel*>(pTargetModel)->mIsHumanEnemy) {
        index = 4;
    } else if (static_cast<uDDOModel*>(pTargetModel)->isNpc()) {
        index = 3;
    } else {
        index = 1;
    }
    return index;
}

uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    s32 eq = checkDistance(pRequest, reqNo, position);
    if (eq == -3) {
        return thisId;
    }
    uintptr conThisId = checkFreeAreaSetting(pRequest, reqNo, thisId);
    if (checkVolumeZero(pRequest, reqNo, conThisId, position)) {
        setSeEqIndex(pRequest, reqNo, conThisId, eq, true);
        setSeMultiListeningIndex(pRequest, reqNo, conThisId, mViewPortBit, false);
        sSound::requestSe(pRequest, reqNo, conThisId, position, &::intersectVolume, &CALLBACK_SE);
        checkRandomRequest(pRequest, reqNo, thisId);
        if (paramIndex != 0) {
            setSeWorkArea(pRequest, reqNo, conThisId, 1, paramIndex, true);
            s32 tmpReqNo = reqNo;
            do {
                setExtractParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
                setExVolumeParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
                rSoundRequest::Element* pElement = pRequest->getElement(tmpReqNo);
                if (pElement == nullptr) {
                    break;
                }
                tmpReqNo = pElement->mLink;
            } while (tmpReqNo != -1);
        }
    }
    return conThisId;
}

bool sSoundExt::checkVolumeZero(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position) {
    if (pRequest == nullptr) {
        return false;
    }
    if (getSeIsLoop(pRequest, reqNo)) {
        return true;
    }
    bool ret = false;
    switch (getSeFreeArea(pRequest, reqNo, 3)) {
    case 0: {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement == nullptr) {
            break;
        }
        MtVector3 posSub;
        f32 curveVolume;
        posSub = position;
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        u32 linkCtr = 0;
        while (pElement->mLink != -1) {
            pElement = pRequest->getElement(pElement->mLink);
            if (pElement == nullptr) {
                break;
            }
            curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
            if (curveVolume > 0.0f) {
                sSound::requestSe(pRequest, pElement->mReqNo, thisId, position, &::intersectVolume, &CALLBACK_SE);
                break;
            }
            curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
            if (curveVolume > 0.0f) {
                sSound::requestSe(pRequest, pElement->mReqNo, thisId, position, &::intersectVolume, &CALLBACK_SE);
                break;
            }
            linkCtr++;
            if (linkCtr > 10) {
                break;
            }
        }
        break;
    }
    case 1:
        ret = true;
        break;
    case 2: {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement == nullptr) {
            break;
        }
        MtVector3 posSub;
        f32 curveVolume;
        posSub = position;
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
        ret = curveVolume > 0.0f;
        break;
    }
    default:
        break;
    }
    return ret;
}

void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, const MtVector3& position) {
    u32 paramIndex = 0;
    s32 pitch = 0;
    if (thisId->isKindOf(uModel::DTI)) {
        uModel* pModel = static_cast<uModel*>(thisId);
        paramIndex = getKindParamOfs(pModel);
        pitch = getEditPitch(pRequest, reqNo, pModel);
    }
    uintptr conThisId = requestSe(pRequest, reqNo, reinterpret_cast<uintptr>(thisId), position, paramIndex, nullptr, nullptr);
    setSePitchRel(pRequest, reqNo, conThisId, pitch, true);
}

uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    s32 eq = checkDistance(pRequest, reqNo, position);
    if (eq == -3) {
        return thisId;
    }
    uintptr conThisId = checkFreeAreaSetting(pRequest, reqNo, thisId);
    if (checkVolumeZero(pRequest, reqNo, conThisId, position, quaternion)) {
        setSeEqIndex(pRequest, reqNo, conThisId, eq, true);
        setSeMultiListeningIndex(pRequest, reqNo, conThisId, mViewPortBit, false);
        sSound::requestSe(pRequest, reqNo, conThisId, position, quaternion, &::intersectVolume, &CALLBACK_SE);
        checkRandomRequest(pRequest, reqNo, thisId);
        if (paramIndex != 0) {
            setSeWorkArea(pRequest, reqNo, conThisId, 1, paramIndex, true);
            s32 tmpReqNo = reqNo;
            do {
                setExtractParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
                setExVolumeParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
                rSoundRequest::Element* pElement = pRequest->getElement(tmpReqNo);
                if (pElement == nullptr) {
                    break;
                }
                tmpReqNo = pElement->mLink;
            } while (tmpReqNo != -1);
        }
    }
    return conThisId;
}

bool sSoundExt::checkVolumeZero(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion) {
    if (pRequest == nullptr) {
        return false;
    }
    if (getSeIsLoop(pRequest, reqNo)) {
        return true;
    }
    bool ret = false;
    switch (getSeFreeArea(pRequest, reqNo, 3)) {
    case 0: {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement == nullptr) {
            break;
        }
        MtVector3 posSub;
        f32 curveVolume;
        posSub = position;
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        u32 linkCtr = 0;
        while (pElement->mLink != -1) {
            pElement = pRequest->getElement(pElement->mLink);
            if (pElement == nullptr) {
                break;
            }
            curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
            if (curveVolume > 0.0f) {
                sSound::requestSe(pRequest, pElement->mReqNo, thisId, position, quaternion, &::intersectVolume, &CALLBACK_SE);
                break;
            }
            curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
            if (curveVolume > 0.0f) {
                sSound::requestSe(pRequest, pElement->mReqNo, thisId, position, quaternion, &::intersectVolume, &CALLBACK_SE);
                break;
            }
            linkCtr++;
            if (linkCtr > 10) {
                break;
            }
        }
        break;
    }
    case 1:
        ret = true;
        break;
    case 2: {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement == nullptr) {
            break;
        }
        MtVector3 posSub;
        f32 curveVolume;
        posSub = position;
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
        ret = curveVolume > 0.0f;
        break;
    }
    default:
        break;
    }
    return ret;
}

void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, const MtVector3& position, const MtQuaternion& quaternion) {
    u32 paramIndex = 0;
    s32 pitch = 0;
    if (thisId->isKindOf(uModel::DTI)) {
        uModel* pModel = static_cast<uModel*>(thisId);
        paramIndex = getKindParamOfs(pModel);
        pitch = getEditPitch(pRequest, reqNo, pModel);
    }
    uintptr conThisId = requestSe(pRequest, reqNo, reinterpret_cast<uintptr>(thisId), position, quaternion, paramIndex, nullptr, nullptr);
    setSePitchRel(pRequest, reqNo, conThisId, pitch, true);
}

uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const uCoord* pCoord, s32 jointNo, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    MtVector3 position = MtVector3::Zero;
    if (pCoord == nullptr) {
        return thisId;
    }
    if (jointNo < 0) {
        position = pCoord->getWorldPos();
    } else {
        position = pCoord->getWorldMatrix(jointNo).pos();
    }
    s32 eq = checkDistance(pRequest, reqNo, position);
    if (eq == -3) {
        return thisId;
    }
    uintptr conThisId = checkFreeAreaSetting(pRequest, reqNo, thisId);
    if (checkVolumeZero(pRequest, reqNo, conThisId, position, pCoord, jointNo)) {
        setSeEqIndex(pRequest, reqNo, conThisId, eq, true);
        setSeMultiListeningIndex(pRequest, reqNo, conThisId, mViewPortBit, false);
        sSound::requestSe(pRequest, reqNo, conThisId, pCoord, jointNo, &::intersectVolume, &CALLBACK_SE);
        checkRandomRequest(pRequest, reqNo, thisId);
        if (paramIndex != 0) {
            setSeWorkArea(pRequest, reqNo, conThisId, 1, paramIndex, true);
            s32 tmpReqNo = reqNo;
            do {
                setExtractParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
                setExVolumeParamOfs(pRequest, tmpReqNo, conThisId, paramIndex);
                rSoundRequest::Element* pElement = pRequest->getElement(tmpReqNo);
                if (pElement == nullptr) {
                    break;
                }
                tmpReqNo = pElement->mLink;
            } while (tmpReqNo != -1);
        }
    }
    return conThisId;
}

bool sSoundExt::checkVolumeZero(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const uCoord* pCoord, s32 jointNo) {
    if (pRequest == nullptr) {
        return false;
    }
    if (getSeIsLoop(pRequest, reqNo)) {
        return true;
    }
    bool ret = false;
    switch (getSeFreeArea(pRequest, reqNo, 3)) {
    case 0: {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement == nullptr) {
            break;
        }
        MtVector3 posSub;
        f32 curveVolume;
        posSub = position;
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        u32 linkCtr = 0;
        while (pElement->mLink != -1) {
            pElement = pRequest->getElement(pElement->mLink);
            if (pElement == nullptr) {
                break;
            }
            curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
            if (curveVolume > 0.0f) {
                sSound::requestSe(pRequest, pElement->mReqNo, thisId, pCoord, jointNo, &::intersectVolume, &CALLBACK_SE);
                break;
            }
            curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
            if (curveVolume > 0.0f) {
                sSound::requestSe(pRequest, pElement->mReqNo, thisId, pCoord, jointNo, &::intersectVolume, &CALLBACK_SE);
                break;
            }
            linkCtr++;
            if (linkCtr > 10) {
                break;
            }
        }
        break;
    }
    case 1:
        ret = true;
        break;
    case 2: {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement == nullptr) {
            break;
        }
        MtVector3 posSub;
        f32 curveVolume;
        posSub = position;
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_VOLUME, pElement->mVolumeCurveID, posSub, 0, 0);
        if (curveVolume > 0.0f) {
            ret = true;
            break;
        }
        curveVolume = getDistanceCurveVolume(DISTANCE_CURVE_TYPE_REVERB, pElement->mVolumeCurveID, posSub, 0, 0);
        ret = curveVolume > 0.0f;
        break;
    }
    default:
        break;
    }
    return ret;
}

void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, const uCoord* pCoord, s32 jointNo) {
    u32 paramIndex = 0;
    s32 pitch = 0;
    if (thisId->isKindOf(uModel::DTI)) {
        uModel* pModel = static_cast<uModel*>(thisId);
        paramIndex = getKindParamOfs(pModel);
        pitch = getEditPitch(pRequest, reqNo, pModel);
    }
    uintptr conThisId = requestSe(pRequest, reqNo, reinterpret_cast<uintptr>(thisId), pCoord, jointNo, paramIndex, nullptr, nullptr);
    setSePitchRel(pRequest, reqNo, conThisId, pitch, true);
}

void sSoundExt::keyOffSe(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, sSoundExt::SE_SEARCH_KEY searchKey) {
    if (searchKey != SE_SEARCH_KEY_RESOURCE) {
        if (searchKey == SE_SEARCH_KEY_THISID) {
            this->sSound::keyOffSe(static_cast<rSoundRequest*>(nullptr), 0xFFFFFFFFu, thisId, false);
        } else {
            if (searchKey != SE_SEARCH_KEY_RESOURCE_REQNO) {
                this->sSound::keyOffSe(pRequest, reqNo, thisId, false);
            } else {
                this->sSound::keyOffSe(pRequest, reqNo, 0xFFFFFFFFFFFFFFFFul, false);
            }
        }
    } else {
        this->sSound::keyOffSe(pRequest, 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
    }
}

void sSoundExt::stopAllSe() {
    this->sSound::keyOffSe(static_cast<rSoundRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    if (checkStreamVoice(pRequest, reqNo)) {
        return thisId;
    }
    uintptr conThisId = convertThisID(pRequest, reqNo, thisId);
    checkSubMixerSet(pRequest, reqNo);
    sSound::getInstance()->requestStream(pRequest, reqNo, conThisId, &::intersectVolume, &CALLBACK_STREAM);
    return conThisId;
}

bool sSoundExt::checkStreamVoice(rSoundStreamRequest* pr, const u32 reqNo) {
    if (pr == nullptr || reqNo == 0xFFFFFFFF) {
        return false;
    }
    u32 snum = getStreamVoiceNum();
    for (u32 scnt = 0; scnt < snum; scnt++) {
        StreamVoice* pv = const_cast<StreamVoice*>(getStreamVoice(scnt));
        if (pv != nullptr && pv->isRequestKeyMatching(reinterpret_cast<uintptr>(pr), reqNo, 0xFFFFFFFFFFFFFFFF)) {
            if (pv->mStatus == VOICE_STATUS_STOP || pv->mStatus == VOICE_STATUS_STOPPING) {
                return false;
            }
            return pv->mFadeStatus != StreamVoice::FADE_STATUS_FADEOUT;
        }
    }
    return false;
}

uintptr sSoundExt::requestStreamEx(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    uintptr conThisId = convertThisID(pRequest, reqNo, thisId);
    checkSubMixerSet(pRequest, reqNo);
    sSound::getInstance()->requestStream(pRequest, reqNo, conThisId, &::intersectVolume, &CALLBACK_STREAM);
    return conThisId;
}

uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    if (checkStreamVoice(pRequest, reqNo)) {
        return thisId;
    }
    uintptr conThisId = convertThisID(pRequest, reqNo, thisId);
    checkSubMixerSet(pRequest, reqNo);
    sSound::requestStream(pRequest, reqNo, conThisId, position, &::intersectVolume, &CALLBACK_STREAM);
    return conThisId;
}

uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    if (checkStreamVoice(pRequest, reqNo)) {
        return thisId;
    }
    uintptr conThisId = convertThisID(pRequest, reqNo, thisId);
    checkSubMixerSet(pRequest, reqNo);
    sSound::requestStream(pRequest, reqNo, conThisId, position, quaternion, &::intersectVolume, &CALLBACK_STREAM);
    return conThisId;
}

uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const uCoord* pCoord, s32 jointNo, sSound::CALLBACK_FUNC cb, void* arg) {
    if (pRequest == nullptr) {
        return thisId;
    }
    if (checkStreamVoice(pRequest, reqNo)) {
        return thisId;
    }
    uintptr conThisId = convertThisID(pRequest, reqNo, thisId);
    checkSubMixerSet(pRequest, reqNo);
    sSound::getInstance()->requestStream(pRequest, reqNo, conThisId, pCoord, jointNo, &::intersectVolume, &CALLBACK_STREAM);
    return conThisId;
}

void sSoundExt::fadeInStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeSpd) {
    if (pRequest != nullptr) {
        uintptr conThisId = convertThisID(pRequest, reqNo, thisId);
        requestStream(pRequest, reqNo, conThisId, nullptr, nullptr);
        rSoundStreamRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement != nullptr) {
            setStreamFadeIn(pRequest, reqNo, conThisId, fadeSpd, pElement->mVol, pElement->mEffectSend, pElement->mLFESend, false, 1);
        }
    }
}

void sSoundExt::fadeOutStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeSpd, sSoundExt::STREAM_SEARCH_KEY searchKey) {
    if (pRequest == nullptr) {
        return;
    }
    if (searchKey != STREAM_SEARCH_KEY_RESOURCE) {
        if (searchKey == STREAM_SEARCH_KEY_THISID) {
            this->sSound::fadeOutStream(pRequest, 0xFFFFFFFFu, thisId, fadeSpd, false);
        } else {
            if (searchKey != STREAM_SEARCH_KEY_RESOURCE_REQNO) {
                this->sSound::fadeOutStream(pRequest, reqNo, thisId, fadeSpd, false);
            } else {
                this->sSound::fadeOutStream(pRequest, reqNo, 0xFFFFFFFFFFFFFFFFul, fadeSpd, false);
            }
        }
    } else {
        this->sSound::fadeOutStream(pRequest, 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, fadeSpd, false);
    }
}

void sSoundExt::stopStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSoundExt::STREAM_SEARCH_KEY searchKey) {
    if (pRequest == nullptr) {
        return;
    }
    if (searchKey != STREAM_SEARCH_KEY_RESOURCE) {
        if (searchKey == STREAM_SEARCH_KEY_THISID) {
            this->sSound::fadeOutStream(pRequest, 0xFFFFFFFFu, thisId, 300u, false);
        } else {
            if (searchKey != STREAM_SEARCH_KEY_RESOURCE_REQNO) {
                this->sSound::fadeOutStream(pRequest, reqNo, thisId, 300u, false);
            } else {
                this->sSound::fadeOutStream(pRequest, reqNo, 0xFFFFFFFFFFFFFFFFul, 300u, false);
            }
        }
    } else {
        this->sSound::fadeOutStream(pRequest, 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, 300u, false);
    }
}

void sSoundExt::stopAllStreamToFade() {
    this->sSound::fadeOutStream(static_cast<rSoundStreamRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, 300u, false);
}

void sSoundExt::stopAllStream() {
    this->sSound::stopStream(static_cast<rSoundStreamRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

void sSoundExt::addNoStopStreamArcTicket(ARC_TAGID tagId) {
    TICKET t0 = sArchiveManager::getInstance()->IssueTicket();
    mBgmSystemTicket = t0;
    sArchiveManager::getInstance()->addTagEx(t0, tagId);
    sArchiveManager::getInstance()->attestationTicket(mBgmSystemTicket);
}

bool sSoundExt::isNoStopStreamArcLoadFinish() {
    return sArchiveManager::getInstance()->isTicketLoadFinish(mBgmSystemTicket);
}

bool sSoundExt::setNoStopStream(rSoundStreamRequest* pRequest, const MtDTI* pdti) {
    unsigned int v2_0;
    if (pRequest != nullptr) {
        for (unsigned int i0_1 = 0; i0_1 <= 7u; i0_1 = i0_1 + 1u) {
            if (mNoStopStream[i0_1].mpNoStopStream == nullptr) {
                mNoStopStream[i0_1].mpNoStopStream = pRequest;
                pRequest->addRef();
                mNoStopStream[i0_1].mpNoStopStreamDTI = pdti;
                v2_0 = ((i0_1 * 3u) & 0xFFFFFF00u) | 1u;
                return static_cast<bool>(static_cast<unsigned char>(v2_0));
            }
        }
        v2_0 = 0;
    } else {
        v2_0 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v2_0));
}

rSoundStreamRequest* sSoundExt::getNoStopStream(const MtDTI* pdti) {
    for (unsigned int i0_1 = 0; i0_1 <= 7u; i0_1 = i0_1 + 1u) {
        if (pdti == mNoStopStream[i0_1].mpNoStopStreamDTI) {
            return mNoStopStream[i0_1].getStreamRequest();
        }
    }
    return nullptr;
}

bool sSoundExt::releaseNoStopStream(rSoundStreamRequest* pRequest) {
    bool b2_0;
    if (pRequest == nullptr) {
        b2_0 = false;
    } else {
        for (unsigned int i0_0 = 0; i0_0 <= 7u; i0_0 += 1u) {
            if (pRequest == mNoStopStream[i0_0].mpNoStopStream) {
                pRequest->release();
                mNoStopStream[i0_0].mpNoStopStreamDTI = nullptr;
                mNoStopStream[i0_0].mpNoStopStream = nullptr;
                b2_0 = true;
                return b2_0;
            }
        }
        b2_0 = false;
    }
    return b2_0;
}

sSoundExt::cNonStopStream* sSoundExt::checkNoStopStream(rSoundStreamRequest* pRequest) {
    u32 i = 0;
    cNonStopStream* p2 = &mNoStopStream[0];
    if (pRequest != nullptr) {
        do {
            if (p2->getStreamRequest() != nullptr) {
                if (p2->getStreamRequest()->getID() == pRequest->mID) {
                    return p2;
                }
            }
            i += 1u;
            p2 += static_cast<int>(1);
        } while (i <= 7u);
    }
    return nullptr;
}

__attribute__((weak)) void sSoundExt::stopAllStreamEx() {
    DDON_STUB("sSoundExt::stopAllStreamEx")
    /* stub */
}

void sSoundExt::pauseStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSoundExt::STREAM_SEARCH_KEY searchKey) {
    if (pRequest == nullptr) {
        return;
    }
    if (searchKey != STREAM_SEARCH_KEY_RESOURCE) {
        if (searchKey == STREAM_SEARCH_KEY_THISID) {
            this->sSound::pauseStream(pRequest, 0xFFFFFFFFu, thisId, false);
        } else {
            if (searchKey != STREAM_SEARCH_KEY_RESOURCE_REQNO) {
                this->sSound::pauseStream(pRequest, reqNo, thisId, false);
            } else {
                this->sSound::pauseStream(pRequest, reqNo, 0xFFFFFFFFFFFFFFFFul, false);
            }
        }
    } else {
        this->sSound::pauseStream(pRequest, 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
    }
}

void sSoundExt::resumeStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSoundExt::STREAM_SEARCH_KEY searchKey) {
    if (pRequest == nullptr) {
        return;
    }
    if (searchKey != STREAM_SEARCH_KEY_RESOURCE) {
        if (searchKey == STREAM_SEARCH_KEY_THISID) {
            this->sSound::resumeStream(pRequest, 0xFFFFFFFFu, thisId, false);
        } else {
            if (searchKey != STREAM_SEARCH_KEY_RESOURCE_REQNO) {
                this->sSound::resumeStream(pRequest, reqNo, thisId, false);
            } else {
                this->sSound::resumeStream(pRequest, reqNo, 0xFFFFFFFFFFFFFFFFul, false);
            }
        }
    } else {
        this->sSound::resumeStream(pRequest, 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
    }
}

bool sSoundExt::isEventStreamReady() {
    u32 snum = mStreamVoiceNum;
    bool b2_0;
    if (snum == 0) {
        b2_0 = false;
    } else {
        u32 scnt = 0;
        for (VOICE_STATUS* v0_3 = &mStreamVoice[0].mStatus;;) {
            if (scnt <= 7u) {
                if (static_cast<unsigned int>(*v0_3) > 2) {
                    return false;
                }
            }
            if ((scnt + 1u) < snum) {
                scnt += 1u;
                v0_3 += 692;
            } else {
                b2_0 = true;
                break;
            }
        }
    }
    return b2_0;
}

bool sSoundExt::isPrepareOK(rSoundStreamRequest* pr, u32 reqNo) {
    if (pr == nullptr || reqNo == 0xffffffffu) {
        return false;
    }
    u32 snum = getStreamVoiceNum();
    for (u32 scnt = 0; scnt < snum; scnt++) {
        sSound::StreamVoice* pv = const_cast<sSound::StreamVoice*>(getStreamVoice(scnt));
        if (pv != nullptr && pv->isRequestKeyMatching(reinterpret_cast<uintptr>(pr), reqNo, 0xfffffffffffffffful)) {
            if (pv->mStatus == VOICE_STATUS_PLAY || pv->mStatus == VOICE_STATUS_PAUSE) {
                return true;
            }
        }
    }
    return false;
}

u32 sSoundExt::getPlayPos(rSoundStreamRequest* pr, const u32 reqNo, const uintptr thisId) {
    if (pr == nullptr) {
        return 0;
    }
    
    uintptr conThisId = convertThisID(pr, reqNo, thisId);
    u32 currentPos = sSound::getInstance()->getStreamCurrentPlayPosition(pr, reqNo, conThisId);
    u32 num = currentPos / 96000u;
    currentPos = num * 96000u + 288000u;
    
    rSoundStreamRequest::Element* pElement;
    pElement = pr->getElement(reqNo);
    if (pElement != nullptr) {
        const rSoundStreamRequest::SoundSource* pSource = pElement->mpSource;
        if (pSource != nullptr) {
            u32 loopStart = pSource->getLoopStart();
            u32 loopEnd = pSource->getLoopEnd();
    
            if (currentPos > loopEnd) {
                currentPos = currentPos + loopStart - loopEnd;
            }
    
            if (currentPos > loopEnd - 48000u) {
                currentPos = loopStart;
            }
        }
    }
    
    return currentPos;
}

void sSoundExt::setPlayPos(rSoundStreamRequest* pr, const u32 reqNo, const uintptr thisId, u32 playPos) {
    if (pr == nullptr) {
        return;
    }
    sSound::getInstance()->setStreamPlayPosition(pr, reqNo, 0xFFFFFFFFFFFFFFFFul, playPos, false);
}

void sSoundExt::changeSubMixer(u32 no) {
    if (mpSoundSubMixer != nullptr) {
        rSoundSubMixerSet::BasicSubMixers* pBasicSubMixer = getSoundSubMixerSetResource()->getBasicSubMixers(no);
        if (pBasicSubMixer != nullptr) {
            if (pBasicSubMixer->getResource0() != nullptr) {
                uSoundSubMixer* t0 = mpSoundSubMixer;
                t0->mergeSubMixer(static_cast<u8>(0), pBasicSubMixer->getResource0());
            }
            if (pBasicSubMixer->getResource1() != nullptr) {
                uSoundSubMixer* t1 = mpSoundSubMixer;
                t1->mergeSubMixer(static_cast<u8>(1), pBasicSubMixer->getResource1());
            }
            if (pBasicSubMixer->getResource2() != nullptr) {
                uSoundSubMixer* t2 = mpSoundSubMixer;
                t2->mergeSubMixer(static_cast<u8>(2), pBasicSubMixer->getResource2());
            }
            if (pBasicSubMixer->getResource3() != nullptr) {
                uSoundSubMixer* t3 = mpSoundSubMixer;
                t3->mergeSubMixer(static_cast<u8>(3), pBasicSubMixer->getResource3());
            }
            if (pBasicSubMixer->getResource4() != nullptr) {
                uSoundSubMixer* t4 = mpSoundSubMixer;
                t4->mergeSubMixer(static_cast<u8>(4), pBasicSubMixer->getResource4());
            }
            if (pBasicSubMixer->getResource5() != nullptr) {
                uSoundSubMixer* t5 = mpSoundSubMixer;
                t5->mergeSubMixer(static_cast<u8>(5), pBasicSubMixer->getResource5());
            }
            if (pBasicSubMixer->getResource6() != nullptr) {
                uSoundSubMixer* t6 = mpSoundSubMixer;
                t6->mergeSubMixer(static_cast<u8>(6), pBasicSubMixer->getResource6());
            }
            if (pBasicSubMixer->getResource7() != nullptr) {
                uSoundSubMixer* t7 = mpSoundSubMixer;
                t7->mergeSubMixer(static_cast<u8>(7), pBasicSubMixer->getResource7());
                return;
            }
        }
    }
}

void sSoundExt::setEQDistToArea(u32 i, f32 dist) {
    if (i <= 3u) {
        mEqLength[i] = dist * dist;
    }
}

void sSoundExt::requestEnchantSe(u32 enchantType, nWeapon::WEAPON_CATEGORY wepCategory, uDDOModel* pOwner, bool isStop, u32 lrType) {
    rSoundRequest* pRequest = getEnchantResource();
    u32 reqNo = 0xffffffff;
    if (!isStop) {
        reqNo = getEnchantSeReqNo(enchantType, wepCategory, lrType);
    } else if (enchantType != 1) {
        if (lrType == 0) {
            reqNo = 10;
        } else {
            reqNo = 0;
        }
    }
    if (reqNo != 0xffffffff) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pRequest, reqNo, reinterpret_cast<uintptr>(pOwner), pOwner, -1, 0, nullptr, nullptr);
    }
}

void sSoundExt::moveVolumeCtrl() {
    if (mGameVolCtrlFadeStatus != 2) {
        if (mGameVolCtrlFadeStatus != 1) {
            return;
        } else {
            f32 v4_2 = mGameVolCtrlFadeVolumeRatio;
            f32 t4 = sMain::getInstance()->mDeltaTime;
            f32 t5 = mGameVolCtrlFadeVolume;
            mGameVolCtrlFadeVolume = t5 + (v4_2 * t4);
            f32 v4_1;
            f32 v5_1;
            if (v4_2 > 0.0f) {
                f32 t6 = mGameVolCtrlFadeTargetVolume;
                if (mGameVolCtrlFadeVolume >= t6) {
                    mGameVolCtrlFadeVolume = t6;
                    mGameVolCtrlFadeStatus = 0;
                    v5_1 = t6;
                    goto region_8513cb;
                } else {
                    v4_1 = t5 + (v4_2 * t4);
                }
            } else {
                v4_1 = t5 + (v4_2 * t4);
            }
            if (0.0f > v4_2) {
                f32 t7 = mGameVolCtrlFadeTargetVolume;
                if (t7 >= v4_1) {
                    mGameVolCtrlFadeVolume = t7;
                    mGameVolCtrlFadeStatus = 0;
                    v5_1 = t7;
                } else {
                    v5_1 = v4_1;
                }
            } else {
                v5_1 = v4_1;
            }
            region_8513cb:;
            if (v5_1 > 1.0f) {
                mGameVolCtrlFadeVolume = 1.0f;
                mGameVolCtrlVolume = 1.0f;
                return;
            }
            if (0.0f > v5_1) {
            } else {
                mGameVolCtrlVolume = v5_1;
                return;
            }
        }
    } else {
        f32 v0_2 = mGameVolCtrlFadeVolumeRatio;
        f32 t0 = sMain::getInstance()->mDeltaTime;
        f32 t1 = mGameVolCtrlFadeVolume;
        mGameVolCtrlFadeVolume = t1 + (v0_2 * t0);
        f32 v0_1;
        f32 v1_1;
        if (0.0f > v0_2) {
            f32 t2 = mGameVolCtrlFadeTargetVolume;
            if (t2 >= mGameVolCtrlFadeVolume) {
                mGameVolCtrlFadeVolume = t2;
                mGameVolCtrlFadeStatus = 0;
                v1_1 = t2;
                goto region_85139f;
            } else {
                v0_1 = t1 + (v0_2 * t0);
            }
        } else {
            v0_1 = t1 + (v0_2 * t0);
        }
        if (v0_2 > 0.0f) {
            f32 t3 = mGameVolCtrlFadeTargetVolume;
            if (v0_1 >= t3) {
                mGameVolCtrlFadeVolume = t3;
                mGameVolCtrlFadeStatus = 0;
                v1_1 = t3;
            } else {
                v1_1 = v0_1;
            }
        } else {
            v1_1 = v0_1;
        }
        region_85139f:;
        if (0.0f > v1_1) {
        } else {
            if (v1_1 > 1.0f) {
            } else {
                mGameVolCtrlVolume = v1_1;
                return;
            }
        }
    }
    mGameVolCtrlFadeVolume = 0.0f;
    mGameVolCtrlVolume = 0.0f;
}

void sSoundExt::setMasterVolumeParam(u32 fadeType, f32 fadeTime, f32 volume) {
    if (fadeType == 2) {
        if (0.0f > volume) {
            mGameVolCtrlFadeStatus = 0;
        } else {
            if (volume > 1.0f) {
                mGameVolCtrlFadeStatus = 0;
            } else {
                mGameVolCtrlFadeStatus = 2;
                mGameVolCtrlFadeTime = fadeTime;
                mGameVolCtrlFadeVolume = mGameVolCtrlVolume;
                mGameVolCtrlFadeTargetVolume = volume;
                if (fadeTime != 0.0f) {
                    mGameVolCtrlFadeVolumeRatio = -(mGameVolCtrlVolume / fadeTime);
                    if ((mGameVolCtrlVolume / fadeTime) == -0.0f) {
                        mGameVolCtrlFadeVolumeRatio = -1.0f;
                    }
                } else {
                    mGameVolCtrlFadeVolumeRatio = -1.0f;
                }
            }
        }
    } else {
        if (fadeType == 1) {
            if (0.0f > volume) {
                mGameVolCtrlFadeStatus = 0;
            } else {
                if (volume > 1.0f) {
                    mGameVolCtrlFadeStatus = 0;
                } else {
                    mGameVolCtrlFadeStatus = 1;
                    mGameVolCtrlFadeTime = fadeTime;
                    if (fadeTime == 0.0f) {
                        mGameVolCtrlFadeVolumeRatio = 1.0f;
                    } else {
                        mGameVolCtrlFadeVolumeRatio = volume / fadeTime;
                    }
                    mGameVolCtrlFadeTargetVolume = volume;
                    mGameVolCtrlFadeVolume = 0.0f;
                }
            }
        }
    }
}

void sSoundExt::setOptVolumeFromSaveData() {
    cStorageData::stOptionDataSystem* pOptionDataSystem = &static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys;
    setOptVolume(OPT_CATEGORY_SYSTEM, OPT_VOL_SYSTEM_00, static_cast<f32>(pOptionDataSystem->mVolChatRcv) / 100.0f);
    setOptVolume(OPT_CATEGORY_SYSTEM, OPT_VOL_SYSTEM_02, static_cast<f32>(pOptionDataSystem->mVolSysSE) / 100.0f);
    setOptVolume(OPT_CATEGORY_VOICE, OPT_VOL_VOICE_00, static_cast<f32>(pOptionDataSystem->mVolVoiceNpc) / 100.0f);
    setOptVolume(OPT_CATEGORY_VOICE, OPT_VOL_VOICE_01, static_cast<f32>(pOptionDataSystem->mVolVoicePawn) / 100.0f);
    setOptVolume(OPT_CATEGORY_VOICE, OPT_VOL_VOICE_02, static_cast<f32>(pOptionDataSystem->mVolVoicePl) / 100.0f);
    setOptVolume(OPT_CATEGORY_VOICE, OPT_VOL_VOICE_03, static_cast<f32>(pOptionDataSystem->mVolVoicePt) / 100.0f);
    setOptVolume(OPT_CATEGORY_VOICE, OPT_VOL_VOICE_04, static_cast<f32>(pOptionDataSystem->mVolVoiceEm) / 100.0f);
    setOptVolume(OPT_CATEGORY_VOICE, OPT_VOL_VOICE_05, static_cast<f32>(pOptionDataSystem->mVolVoiceSCC) / 100.0f);
    setOptVolume(OPT_CATEGORY_BGM, OPT_VOL_BGM_00, static_cast<f32>(pOptionDataSystem->mVolBGMBattle) / 100.0f);
    setOptVolume(OPT_CATEGORY_BGM, OPT_VOL_BGM_01, static_cast<f32>(pOptionDataSystem->mVolBGMOther) / 100.0f);
    setOptVolume(OPT_CATEGORY_SE, OPT_VOL_SE_00, static_cast<f32>(pOptionDataSystem->mVolSEEnv) / 100.0f);
    setOptVolume(OPT_CATEGORY_SE, OPT_VOL_SE_01, static_cast<f32>(pOptionDataSystem->mVolSEEm) / 100.0f);
    setOptVolume(OPT_CATEGORY_SE, OPT_VOL_SE_02, static_cast<f32>(pOptionDataSystem->mVolSEPl) / 100.0f);
    setOptVolume(OPT_CATEGORY_SE, OPT_VOL_SE_03, static_cast<f32>(pOptionDataSystem->mVolSEPt) / 100.0f);
    setOptVolume(OPT_CATEGORY_SE, OPT_VOL_SE_04, static_cast<f32>(pOptionDataSystem->mVolSEOther) / 100.0f);
}

u32 sSoundExt::getSoundAttSeIndex(sCollision::TriangleInfo* pTriangle) {
    u32 attr = pTriangle->getUserAttribute(0);
    u32 attributeIndex = getScrAttributeSeIdfromBase(attr);
    return attributeIndex;
}

u32 sSoundExt::getScrAttributeSeIdfromBase(u32 attr) {
    u32 resIndx = 0;
    switch (attr) {
    case 1 << 1:
        resIndx = 1;
        break;
    case 1 << 18:
        resIndx = 2;
        break;
    case 1 << 2:
        resIndx = 3;
        break;
    case 1 << 3:
        resIndx = 4;
        break;
    case 1 << 4:
        resIndx = 5;
        break;
    case 1 << 5:
        resIndx = 6;
        break;
    case 1 << 9:
        resIndx = 7;
        break;
    case 1 << 10:
        resIndx = 8;
        break;
    case 1 << 6:
        resIndx = 9;
        break;
    case 1 << 7:
        resIndx = 10;
        break;
    case 1 << 11:
        resIndx = 11;
        break;
    case 1 << 12:
        resIndx = 12;
        break;
    case 1 << 8:
        resIndx = 13;
        break;
    case 1 << 13:
        resIndx = 14;
        break;
    case 1 << 16:
        resIndx = 15;
        break;
    case 1 << 14:
        resIndx = 16;
        break;
    case 1 << 15:
        resIndx = 17;
        break;
    case 1 << 17:
        resIndx = 18;
        break;
    case 1 << 19:
        resIndx = 19;
        break;
    case 1 << 20:
        resIndx = 20;
        break;
    default:
        break;
    }
    return resIndx;
}

rSoundRequest* sSoundExt::getSndWepCategoryResource(u32 wepCategory) {
    cWepCateResTbl* pRes = sGame::getInstance()->getWepCateResData(wepCategory);
    if (pRes != nullptr) {
        u64 resId = pRes->getSndResId();
        if (resId != 0) {
            return static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(resId, 1u, false));
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

rSoundRequest* sSoundExt::getSndWepResource(u32 itemId, u32 sex) {
    cWeaponResTable* pWepRes = cPlayerLoadManager::getWeaponArcTagEx(static_cast<unsigned short>(itemId), sex);
    if (pWepRes != nullptr) {
        u64 resId = pWepRes->getSndResId();
        if (resId != 0) {
            return static_cast<rSoundRequest*>(sArchiveManager::getInstance()->createRes(resId, 1u, false));
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

bool sSoundExt::cVoiceRequest::sortByPrio(const sSoundExt::cVoiceRequest* src, const sSoundExt::cVoiceRequest* dst, u32 param) {
    u32 priSrc = const_cast<sSoundExt::cVoiceRequest*>(src)->getPrio();
    u32 priDst = const_cast<sSoundExt::cVoiceRequest*>(dst)->getPrio();
    if (param != 0) {
        if (priSrc < priDst) {
            return true;
        }
    } else {
        if (priSrc > priDst) {
            return true;
        }
    }
    return false;
}

void sSoundExt::releaseRequestVoice() {
    if (mVoiceRequest.length() == 0) {
        return;
    }
    lock();
    s32 vnum = mVoiceRequest.length();
    for (s32 vcnt = vnum - 1; vcnt >= 0; vcnt--) {
        cVoiceRequest* pvreq = mVoiceRequest[vcnt];
        if (pvreq != nullptr) {
            mVoiceRequest.erase(vcnt);
        }
    }
    unlock();
}

void sSoundExt::releaseRequestVoice(const u32 handleId) {
    if (mVoiceRequest.length() == 0) {
        return;
    }
    lock();
    s32 vnum = mVoiceRequest.length();
    for (s32 vcnt = vnum - 1; vcnt >= 0; --vcnt) {
        cVoiceRequest* pvreq = mVoiceRequest[vcnt];
        if (pvreq == nullptr) {
            continue;
        }
        if (pvreq->mHandleId == handleId) {
            mVoiceRequest.erase(vcnt);
            unlock();
            return;
        }
    }
    unlock();
}

sSoundExt::cVoiceRequest* sSoundExt::requestVoiceCore(u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const u32 handle) {
    static const u32 limitTbl[4] = {0, 1, 1, 2};
    if (mVoiceRequest.length() != 0) {
        MtTypedArray<cVoiceRequest> list;
        list.setAutoDelete(false);
        for (u32 i = 0; i < mVoiceRequest.length(); i++) {
            cVoiceRequest* pReq = mVoiceRequest.at(i);
            if (pReq->mVoiceType == voiceType) {
                list.add(pReq);
            }
        }
        if (list.length() != 0) {
            if (list.length() >= limitTbl[voiceType]) {
                list.sort(this, static_cast<bool (MtObject::*)(const cVoiceRequest*, const cVoiceRequest*, u32)>(&cVoiceRequest::sortByPrio), 0);
                cVoiceRequest* pEraseReq = list.at(0);
                if (pEraseReq != nullptr) {
                    stopStream(pEraseReq->getResource(), pEraseReq->getReqNo(), 0xFFFFFFFFFFFFFFFF, STREAM_SEARCH_KEY_RESOURCE_REQNO);
                }
                for (u32 i = 0; i < mVoiceRequest.length(); i++) {
                    cVoiceRequest* pReq = mVoiceRequest.at(i);
                    if (pReq == pEraseReq) {
                        mVoiceRequest.erase(i);
                        break;
                    }
                }
            } else {
                for (u32 i = 0; i < list.length(); i++) {
                    cVoiceRequest* pReq = list.at(i);
                    pReq->setPrio(pReq->mPrio + 1);
                }
            }
        }
    }
    cVoiceRequest* pReq = new (16) cVoiceRequest();
    if (pReq != nullptr) {
        pReq->setResource(pRequest);
        pReq->setReqNo(reqNo);
        pReq->setVoiceType(voiceType);
        pReq->setThisId(reinterpret_cast<uintptr>(pReq));
        pReq->setHandle(handle);
        pReq->setStatus(0);
        pReq->setPrio(0);
        mVoiceRequest.add(pReq);
    }
    return pReq;
}

u32 sSoundExt::requestVoice(const u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch) {
    lock();
    mVoiceRequestHandleCtr++;
    unlock();
    if (mVoiceRequest.length() >= 7 || pRequest == nullptr) {
        return mVoiceRequestHandleCtr;
    }
    lock();
    cVoiceRequest* pReq = requestVoiceCore(voiceType, pRequest, reqNo, thisId, mVoiceRequestHandleCtr);
    unlock();
    uintptr conThisId = requestStream(pRequest, reqNo, reinterpret_cast<uintptr>(pReq), nullptr, nullptr);
    setStreamPitchRel(pRequest, reqNo, conThisId, pitch, true);
    return mVoiceRequestHandleCtr;
}

u32 sSoundExt::requestVoice(const u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, s32 pitch) {
    lock();
    mVoiceRequestHandleCtr++;
    unlock();
    if (mVoiceRequest.length() >= 7 || pRequest == nullptr) {
        return mVoiceRequestHandleCtr;
    }
    lock();
    cVoiceRequest* pReq = requestVoiceCore(voiceType, pRequest, reqNo, thisId, mVoiceRequestHandleCtr);
    unlock();
    uintptr conThisId = requestStream(pRequest, reqNo, reinterpret_cast<uintptr>(pReq), position, nullptr, nullptr);
    setStreamPitchRel(pRequest, reqNo, conThisId, pitch, true);
    return mVoiceRequestHandleCtr;
}

u32 sSoundExt::requestVoice(const u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const uCoord* pCoord, s32 jointNo, s32 pitch) {
    lock();
    mVoiceRequestHandleCtr++;
    unlock();
    if (mVoiceRequest.length() >= 7 || pRequest == nullptr) {
        return mVoiceRequestHandleCtr;
    }
    lock();
    cVoiceRequest* pReq = requestVoiceCore(voiceType, pRequest, reqNo, thisId, mVoiceRequestHandleCtr);
    unlock();
    uintptr conThisId = requestStream(pRequest, reqNo, reinterpret_cast<uintptr>(pReq), pCoord, jointNo, nullptr, nullptr);
    setStreamPitchRel(pRequest, reqNo, conThisId, pitch, true);
    return mVoiceRequestHandleCtr;
}

void sSoundExt::resumeVoice(const u32 handleId) {
    u32 v0_0;
    MtObject* * v0_1;
    u32 i;
    if (mVoiceRequest.mLength != 0) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
            if (mVoiceRequest.mLength != 0) {
                v0_1 = mVoiceRequest.mpArray;
                v0_0 = mVoiceRequest.mLength;
                i = 0;
            } else {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
                return;
            }
        } else {
            v0_1 = mVoiceRequest.mpArray;
            v0_0 = mVoiceRequest.mLength;
            i = 0;
        }
    } else {
        return;
    }
    for (;;) {
        cVoiceRequest* pReq = static_cast<cVoiceRequest*>(v0_1[i]);
        if (pReq != nullptr) {
            if (pReq->mHandleId == handleId) {
                if (pReq->getResource() != nullptr) {
                    this->sSound::resumeStream(pReq->getResource(), pReq->getReqNo(), 0xFFFFFFFFFFFFFFFFul, false);
                }
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                        return;
                    }
                }
                return;
            }
        }
        if ((i + 1u) < v0_0) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

u32 sSoundExt::getVoiceStatus(const u32 handleId) {
    u32 v0_0;
    MtObject* * v0_1;
    u32 i;
    if (mVoiceRequest.mLength != 0) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            if (mVoiceRequest.mLength != 0) {
                v0_1 = mVoiceRequest.mpArray;
                v0_0 = mVoiceRequest.mLength;
                i = 0;
            } else {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return 3;
            }
        } else {
            v0_1 = mVoiceRequest.mpArray;
            v0_0 = mVoiceRequest.mLength;
            i = 0;
        }
    } else {
        return 3;
    }
    for (;;) {
        cVoiceRequest* pReq = static_cast<cVoiceRequest*>(v0_1[i]);
        if (pReq != nullptr) {
            if (pReq->mHandleId == handleId) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return pReq->getStatus();
            }
        }
        if ((i + 1u) < v0_0) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return 3;
}

void sSoundExt::requestPresetChatVoice(u32 voiceId, s32 memberIdx) {
    if (voiceId == 0xFFFFFFFF) {
        return;
    }
    uHuman* puh = sPlayerManager::getInstance()->getPlayerParty(memberIdx);
    if (puh == nullptr) {
        return;
    }
    cpMotionSe* pCpMotSe = puh->mpMotionSe;
    if (pCpMotSe == nullptr) {
        return;
    }
    rSoundStreamRequest* pResource = pCpMotSe->getChatStreamRequest();
    if (pResource == nullptr) {
        return;
    }
    cpCharacterEdit* pCpEdit = static_cast<cpCharacterEdit*>(puh->getRootComponent()->find(cpCharacterEdit::DTI, true, true));
    s32 pitch = 0;
    if (pCpEdit != nullptr) {
        rCharacterEdit* prEdit = pCpEdit->getResource();
        if (prEdit != nullptr) {
            pitch = prEdit->mpEditParam->mVoicePitch / 2;
        }
    }
    requestVoice(3, pResource, voiceId, 0, puh, -1, pitch);
}

cSndPitchLimitData* sSoundExt::getSndPitchLimit(rSndPitchLimit* pRes, u32 voiceType, u32 sex) {
    cSndPitchLimitData* v2_0;
    if (pRes == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 v0_9 = pRes->getDataNum();
        if (v0_9 == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                cSndPitchLimitData* t0 = pRes->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mVoiceType == voiceType) {
                        if (t0->mSex == sex) {
                            v2_0 = t0;
                            break;
                        }
                    }
                }
                if ((i0_2 + 1u) < v0_9) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

rSoundAreaInfo* sSoundExt::getSoundAreaInfo(const MtVector3& targetPos) {
    if (!static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isLestaniaStage()) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isCustomStage()) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isLestaniaStage()) {
                uStageJointCtrl* pStageJointCtrl = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl();
                if (pStageJointCtrl != nullptr) {
                    cSplitBgm* t0 = pStageJointCtrl->getSplitBgmInfo(targetPos);
                    if (t0 != nullptr) {
                        return t0->getAreaResource();
                    } else {
                        return nullptr;
                    }
                } else {
                    return nullptr;
                }
            } else {
                if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isCustomStage()) {
                    uStagePartsCtrl* pStageCustomCtrl = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStagePartsCtrl();
                    if (pStageCustomCtrl != nullptr) {
                        cSplitBgm* t1 = pStageCustomCtrl->getSplitBgmInfo(targetPos);
                        if (t1 != nullptr) {
                            return t1->getAreaResource();
                        } else {
                            return nullptr;
                        }
                    } else {
                        return nullptr;
                    }
                } else {
                    return nullptr;
                }
            }
        } else {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo() != nullptr) {
                return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo()->mprSoundInfo.mpPtr;
            } else {
                return nullptr;
            }
        }
    } else {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isLestaniaStage()) {
            uStageJointCtrl* pStageJointCtrl = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl();
            if (pStageJointCtrl != nullptr) {
                cSplitBgm* t0 = pStageJointCtrl->getSplitBgmInfo(targetPos);
                if (t0 != nullptr) {
                    return t0->getAreaResource();
                } else {
                    return nullptr;
                }
            } else {
                return nullptr;
            }
        } else {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isCustomStage()) {
                uStagePartsCtrl* pStageCustomCtrl = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStagePartsCtrl();
                if (pStageCustomCtrl != nullptr) {
                    cSplitBgm* t1 = pStageCustomCtrl->getSplitBgmInfo(targetPos);
                    if (t1 != nullptr) {
                        return t1->getAreaResource();
                    } else {
                        return nullptr;
                    }
                } else {
                    return nullptr;
                }
            } else {
                return nullptr;
            }
        }
    }
}

rSoundAreaInfo* sSoundExt::getSoundAreaInfo(s8 areaNo) {
    // Approximate from the ELF
    unsigned int v0_4 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sSound::getInstance()) + 295384);
    unsigned long v3_0;
    if (v0_4 == 0) {
        v3_0 = 0;
    } else {
        unsigned long v0_1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sSound::getInstance()) + 295400);
        for (unsigned int i0_3 = 0;;) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + static_cast<unsigned long>(i0_3 * 8u)) + 0)) != 0) {
                if (static_cast<unsigned int>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + static_cast<unsigned long>(i0_3 * 8u)) + 0)) + 24)) == static_cast<unsigned int>(areaNo)) {
                    v3_0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_1 + static_cast<unsigned long>(i0_3 * 8u)) + 0)) + 8);
                    return reinterpret_cast<rSoundAreaInfo*>(v3_0);
                }
            }
            if ((i0_3 + 1u) < v0_4) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
        v3_0 = 0;
    }
    return reinterpret_cast<rSoundAreaInfo*>(v3_0);
}

rSoundAreaInfo* sSoundExt::getSAR(const MtVector3& targetPos) {
    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isLestaniaStage()) {
        uStageJointCtrl* pStageJointCtrl = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl();
        if (pStageJointCtrl != nullptr) {
            cSplitBgm* pSplitBgm = pStageJointCtrl->getSplitBgmInfo(targetPos);
            if (pSplitBgm != nullptr) {
                rSoundAreaInfo* pAreaInfo = pSplitBgm->getAreaResource();
                return pAreaInfo;
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo() != nullptr) {
            return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo()->mprSoundInfo.mpPtr;
        } else {
            return nullptr;
        }
    }
}

rSoundAreaInfo* sSoundExt::getSoundAreaInfoToInn() {
    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo() != nullptr) {
        return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageInfo()->mprSoundInfo.mpPtr;
    } else {
        return nullptr;
    }
}

bool sSoundExt::calcOptionVolumeRate(sSound::VoiceAccessor& va, f32* pRate) {
    u32 category = 5;
    u32 item = OPT_VOL_SE_NUM;
    f32 rate = 1.0f;
    bool isResult = false;
    if (va.isSeVoice()) {
        s32 optVal = va.getFreeArea(10);
        s32 val = va.getWorkArea(1);
        if (optVal > 0) {
            if (val > 0) {
                optVal += static_cast<s32>(static_cast<sSoundExt*>(sSound::getInstance())->getParamOfsData(val, PARAM_OFS_SUBMIXSER));
                if (optVal < 0) {
                    optVal = 0;
                } else if (optVal > 255) {
                    optVal = 255;
                }
            }
            if (searchOptionChannel(category, item, optVal)) {
                rate = getOptVolume(category, item);
                if (category == OPT_CATEGORY_VOICE || category == OPT_CATEGORY_SE || (category == OPT_CATEGORY_SYSTEM && item != OPT_VOL_SYSTEM_00 && item != OPT_VOL_SYSTEM_02)) {
                    rate *= mGameVolCtrlVolume;
                }
                rate = (1.0f < rate) ? 1.0f : rate;
                isResult = true;
            }
        }
        if (!isResult) {
            rate = (1.0f < mLocalVolume[3][4]) ? 1.0f : mLocalVolume[3][4];
            isResult = true;
        }
    } else if (va.isStreamVoice()) {
        s32 optVal = va.getFreeArea(10);
        if (optVal > 0) {
            if (searchOptionChannel(category, item, optVal)) {
                rate = getOptVolume(category, item);
                if (category == OPT_CATEGORY_BGM && item >= OPT_VOL_BGM_02) {
                    rate *= mGameVolCtrlVolume;
                }
                rate = (1.0f < rate) ? 1.0f : rate;
                isResult = true;
            }
        }
        if (!isResult) {
            rate = (1.0f < mLocalVolume[1][3]) ? 1.0f : mLocalVolume[1][3];
            isResult = true;
        }
    }
    *pRate = rate;
    return isResult;
}

bool sSoundExt::calcOptionVolumeRate(rSoundRequest* pRequest, u32 reqNo, f32* pRate) {
    u32 category = OPT_CATEGORY_NUM;
    u32 item = OPT_VOL_SE_NUM;
    f32 rate = 1.0f;
    bool isResult = false;
    if (pRequest) {
        rSoundRequest::Element* pElement = pRequest->getElement(reqNo);
        if (pElement) {
            u8 optVal = pElement->mFreeArea10;
            if (searchOptionChannel(category, item, optVal)) {
                rate = getOptVolume(category, item);
                if (category == OPT_CATEGORY_VOICE || category == OPT_CATEGORY_SE ||
                    (category == OPT_CATEGORY_SYSTEM && item != OPT_VOL_SE_00 && item != OPT_VOL_SE_02)) {
                    rate *= mGameVolCtrlVolume;
                }
                rate = 1.0f < rate ? 1.0f : rate;
                isResult = true;
            }
        }
    }
    *pRate = rate;
    return isResult;
}

void sSoundExt::setSeVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    this->sSound::setSeVolumeRatio(pRequest, reqNo, thisId, volume, isLink);
}

void sSoundExt::setSeEffectVolumeRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    this->sSound::setSeEffectVolumeRatio(pRequest, reqNo, thisId, volume, isLink);
}

void sSoundExt::setSeVolumeOfAllRatio(rSoundRequest* pRequest, const u32 reqNo, const uintptr thisId, f32 volume, bool isLink) {
    this->sSound::setSeVolumeOfAllRatio(pRequest, reqNo, thisId, volume, isLink);
}

const MtDTI& sSoundExt::cVoiceRequest::getDTI() const {
    return sSoundExt::cVoiceRequest::DTI;
}

const MtDTI& sSoundExt::getDTI() const {
    return sSoundExt::DTI;
}

const MtDTI& sSoundExt::cNonStopStream::getDTI() const {
    return sSoundExt::cNonStopStream::DTI;
}

const MtDTI& cSplitBgm::getDTI() const {
    return cSplitBgm::DTI;
}

inline sSoundExt::cVoiceRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundExt::cVoiceRequest::MyDTI sSoundExt::cVoiceRequest::DTI("sSoundExt::cVoiceRequest", &::MtObject::DTI, 48ul, 0u, 0u);

inline sSoundExt::cNonStopStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundExt::cNonStopStream::MyDTI sSoundExt::cNonStopStream::DTI("sSoundExt::cNonStopStream", &::MtObject::DTI, 24ul, 0u, 0u);

inline sSoundExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundExt::MyDTI sSoundExt::DTI("sSoundExt", &::sSound::DTI, 0x483E0ul, 0u, 0u);

inline cSplitBgm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSplitBgm::MyDTI cSplitBgm::DTI("cSplitBgm", &::MtObject::DTI, 32ul, 0u, 0u);

template MtTypedArray<cSplitBgm>::~MtTypedArray();

template MtTypedArray<sSoundExt::cVoiceRequest>::~MtTypedArray();

