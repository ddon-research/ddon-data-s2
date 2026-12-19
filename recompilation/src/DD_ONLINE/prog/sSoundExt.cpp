// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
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
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cPlayerLoadManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpCharacterEdit.h"
#include "cpComponent.h"
#include "cpMotionSe.h"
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
#include "uSoundSubMixer.h"
#include "uStageJoint.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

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

const MtDTI& cSplitBgm::getDTI() const {
    return cSplitBgm::DTI;
}

inline cSplitBgm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSplitBgm::MyDTI cSplitBgm::DTI("cSplitBgm", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cSplitBgm::MyDTI::newInstance() const {
    return new (16u) cSplitBgm;
}

const MtDTI& sSoundExt::getDTI() const {
    return sSoundExt::DTI;
}

void* sSoundExt::operator new(size_t sz, u32 align) {
    return sSoundExt::getAllocator()->memAlloc(sz, align, sSoundExt::DTI.getID());
}

__attribute__((noinline)) sSoundExt::~sSoundExt() {
    // Approximate from the ELF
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

__attribute__((weak)) void sSoundExt::move() {
    DDON_STUB("sSoundExt::move")
    /* stub */
}

void sSoundExt::setup() {
    this->sSound::setup();
}

void sSoundExt::reset() {
    // Approximate from the ELF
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

__attribute__((weak)) void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId) {
    DDON_STUB("sSoundExt::requestSeEx")
    /* stub */
}

__attribute__((weak)) void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, const MtVector3& position) {
    DDON_STUB("sSoundExt::requestSeEx")
    /* stub */
}

__attribute__((weak)) void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, const MtVector3& position, const MtQuaternion& quaternion) {
    DDON_STUB("sSoundExt::requestSeEx")
    /* stub */
}

__attribute__((weak)) void sSoundExt::requestSeEx(rSoundRequest* pRequest, u32 reqNo, MtObject* thisId, const uCoord* pCoord, s32 jointNo) {
    DDON_STUB("sSoundExt::requestSeEx")
    /* stub */
}

__attribute__((weak)) uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestSe")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestSe")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestSe")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestSe(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const uCoord* pCoord, s32 jointNo, u32 paramIndex, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestSe")
    return {};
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

__attribute__((weak)) void sSoundExt::checkRandomRequest(rSoundRequest* pRequest, u32 reqNo, uintptr thisId) {
    DDON_STUB("sSoundExt::checkRandomRequest")
    /* stub */
}

__attribute__((weak)) bool sSoundExt::checkVolumeZero(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position) {
    DDON_STUB("sSoundExt::checkVolumeZero")
    return {};
}

__attribute__((weak)) bool sSoundExt::checkVolumeZero(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion) {
    DDON_STUB("sSoundExt::checkVolumeZero")
    return {};
}

__attribute__((weak)) bool sSoundExt::checkVolumeZero(rSoundRequest* pRequest, u32 reqNo, uintptr thisId, const MtVector3& position, const uCoord* pCoord, s32 jointNo) {
    DDON_STUB("sSoundExt::checkVolumeZero")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestStream")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestStreamEx(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestStreamEx")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestStream")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, const MtQuaternion& quaternion, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestStream")
    return {};
}

__attribute__((weak)) uintptr sSoundExt::requestStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const uCoord* pCoord, s32 jointNo, sSound::CALLBACK_FUNC cb, void* arg) {
    DDON_STUB("sSoundExt::requestStream")
    return {};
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

void sSoundExt::stopAllStream() {
    this->sSound::stopStream(static_cast<rSoundStreamRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, false);
}

__attribute__((weak)) void sSoundExt::fadeInStream(rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, u32 fadeSpd) {
    DDON_STUB("sSoundExt::fadeInStream")
    /* stub */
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

void sSoundExt::stopAllStreamToFade() {
    this->sSound::fadeOutStream(static_cast<rSoundStreamRequest*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFFFFFFFFFul, 300u, false);
}

__attribute__((weak)) u32 sSoundExt::getPlayPos(rSoundStreamRequest* pr, const u32 reqNo, const uintptr thisId) {
    DDON_STUB("sSoundExt::getPlayPos")
    return {};
}

void sSoundExt::setPlayPos(rSoundStreamRequest* pr, const u32 reqNo, const uintptr thisId, u32 playPos) {
    if (pr == nullptr) {
        return;
    }
    sSound::getInstance()->setStreamPlayPosition(pr, reqNo, 0xFFFFFFFFFFFFFFFFul, playPos, false);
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

__attribute__((weak)) bool sSoundExt::checkStreamVoice(rSoundStreamRequest* pr, const u32 reqNo) {
    DDON_STUB("sSoundExt::checkStreamVoice")
    return {};
}

bool sSoundExt::isEventStreamReady() {
    // Approximate from the ELF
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

__attribute__((weak)) bool sSoundExt::isPrepareOK(rSoundStreamRequest* pr, u32 reqNo) {
    DDON_STUB("sSoundExt::isPrepareOK")
    return {};
}

rSoundAttributeSe* sSoundExt::loadAttributeSeResource() {
    sArchiveManager* t0 = sArchiveManager::getInstance();
    ARC_TAGID t1 = rArchiveListArray::convTagId("sound_game_common");
    return static_cast<rSoundAttributeSe*>(t0->createRes(t1, rArchiveListArray::convSearchId("RES_ID_MT_ATR_ASER"), 1u, false));
}

__attribute__((weak)) u32 sSoundExt::getScrAttributeSeIdfromBase(u32 attr) {
    DDON_STUB("sSoundExt::getScrAttributeSeIdfromBase")
    return {};
}

__attribute__((weak)) u32 sSoundExt::getSoundAttSeIndex(sCollision::TriangleInfo* pTriangle) {
    DDON_STUB("sSoundExt::getSoundAttSeIndex")
    return {};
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

rSoundRequest* sSoundExt::getHitSeSrqResource(u32 Surface) {
    if (Surface <= 11u) {
        return mprHitSeRequest[Surface];
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sSoundExt::loadHitSeSrqResource() {
    DDON_STUB("sSoundExt::loadHitSeSrqResource")
    /* stub */
}

__attribute__((weak)) void sSoundExt::loadHitSeTableResource() {
    DDON_STUB("sSoundExt::loadHitSeTableResource")
    /* stub */
}

__attribute__((weak)) void sSoundExt::releaseHitSeSrqResource() {
    // Approximate from the ELF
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

rSoundRequest* sSoundExt::getArmorSeSrqResource(u32 SeType) {
    if (SeType <= 7u) {
        return mprArmorSeRequest[SeType];
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void sSoundExt::releaseArmorSeSrqResource() {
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

__attribute__((weak)) void sSoundExt::requestEnchantSe(u32 enchantType, nWeapon::WEAPON_CATEGORY wepCategory, uDDOModel* pOwner, bool isStop, u32 lrType) {
    DDON_STUB("sSoundExt::requestEnchantSe")
    /* stub */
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

__attribute__((weak)) void sSoundExt::loadBgmResource(bool isLobby, bool isSplit, rSoundAreaInfo* pInfo) {
    DDON_STUB("sSoundExt::loadBgmResource")
    /* stub */
}

void sSoundExt::loadBattleCommon() {
    // Approximate from the ELF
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

void sSoundExt::releaseBattleCommon() {
    // Approximate from the ELF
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

__attribute__((weak)) rSoundStreamRequest* sSoundExt::getEventBgmResource() {
    DDON_STUB("sSoundExt::getEventBgmResource")
    return nullptr;
}

rSoundStreamRequest* sSoundExt::getFsmEvBgmResource() {
    return mprFsmEvBgmRequest;
}

__attribute__((weak)) rSoundAreaInfo* sSoundExt::getSoundAreaInfo(const MtVector3& targetPos) {
    DDON_STUB("sSoundExt::getSoundAreaInfo")
    return nullptr;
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

__attribute__((weak)) rSoundAreaInfo* sSoundExt::getSAR(const MtVector3& targetPos) {
    DDON_STUB("sSoundExt::getSAR")
    return nullptr;
}

rSoundAreaInfo* sSoundExt::getSoundAreaInfoToInn() {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sArea::getInstance()) + 28728)) + 184)) != 0) {
        return reinterpret_cast<rSoundAreaInfo*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(sArea::getInstance()) + 28728)) + 184)) + 328));
    } else {
        return nullptr;
    }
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

cSndPitchLimitData* sSoundExt::getSndPitchLimit(rSndPitchLimit* pRes, u32 voiceType, u32 sex) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSoundExt::loadCommonData() {
    DDON_STUB("sSoundExt::loadCommonData")
    /* stub */
}

void sSoundExt::releaseCommonData() {
    // Approximate from the ELF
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

__attribute__((weak)) u32 sSoundExt::getKindParamOfs(uModel* pModel) {
    DDON_STUB("sSoundExt::getKindParamOfs")
    return {};
}

__attribute__((weak)) void sSoundExt::setExtractParamOfs(rSoundRequest* pRequest, u32 reqNo, uintptr conThisId, u32 paramIndex) {
    DDON_STUB("sSoundExt::setExtractParamOfs")
    /* stub */
}

__attribute__((weak)) void sSoundExt::setExVolumeParamOfs(rSoundRequest* pRequest, u32 reqNo, uintptr conThisId, u32 paramIndex) {
    DDON_STUB("sSoundExt::setExVolumeParamOfs")
    /* stub */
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

__attribute__((weak)) void sSoundExt::moveVoice() {
    DDON_STUB("sSoundExt::moveVoice")
    /* stub */
}

__attribute__((weak)) sSoundExt::cVoiceRequest* sSoundExt::requestVoiceCore(u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const u32 handle) {
    DDON_STUB("sSoundExt::requestVoiceCore")
    return nullptr;
}

__attribute__((weak)) u32 sSoundExt::requestVoice(const u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, s32 pitch) {
    DDON_STUB("sSoundExt::requestVoice")
    return {};
}

__attribute__((weak)) u32 sSoundExt::requestVoice(const u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const MtVector3& position, s32 pitch) {
    DDON_STUB("sSoundExt::requestVoice")
    return {};
}

__attribute__((weak)) u32 sSoundExt::requestVoice(const u32 voiceType, rSoundStreamRequest* pRequest, const u32 reqNo, const uintptr thisId, const uCoord* pCoord, s32 jointNo, s32 pitch) {
    DDON_STUB("sSoundExt::requestVoice")
    return {};
}

__attribute__((weak)) void sSoundExt::requestPresetChatVoice(u32 voiceId, s32 memberIdx) {
    DDON_STUB("sSoundExt::requestPresetChatVoice")
    /* stub */
}

void sSoundExt::resumeVoice(const u32 handleId) {
    // Approximate from the ELF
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
        if (v0_1[i] != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i]) + 36)) == handleId) {
                if (static_cast<sSoundExt::cVoiceRequest*>(v0_1[i])->getResource() != nullptr) {
                    this->sSound::resumeStream(static_cast<sSoundExt::cVoiceRequest*>(v0_1[i])->getResource(), static_cast<sSoundExt::cVoiceRequest*>(v0_1[i])->getReqNo(), 0xFFFFFFFFFFFFFFFFul, false);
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
    // Approximate from the ELF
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
        MtObject* t0 = v0_1[i];
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 36)) == handleId) {
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return static_cast<sSoundExt::cVoiceRequest*>(t0)->getStatus();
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

__attribute__((weak)) void sSoundExt::releaseRequestVoice() {
    DDON_STUB("sSoundExt::releaseRequestVoice")
    /* stub */
}

__attribute__((weak)) void sSoundExt::releaseRequestVoice(const u32 handleId) {
    DDON_STUB("sSoundExt::releaseRequestVoice")
    /* stub */
}

__attribute__((weak)) rSoundRequest* sSoundExt::loadPlVoiceSRQResource(u32 type, u32 no) {
    DDON_STUB("sSoundExt::loadPlVoiceSRQResource")
    return nullptr;
}

__attribute__((weak)) rSoundRequest* sSoundExt::loadPawnVoiceSRQResource(u32 type, u32 no, u32 personality) {
    DDON_STUB("sSoundExt::loadPawnVoiceSRQResource")
    return nullptr;
}

__attribute__((weak)) rSoundStreamRequest* sSoundExt::loadChatVoiceStreamResource(u32 type, u32 no) {
    DDON_STUB("sSoundExt::loadChatVoiceStreamResource")
    return nullptr;
}

__attribute__((weak)) rSoundStreamRequest* sSoundExt::loadPawnVoiceStreamResource(u32 type, u32 no, u32 personality) {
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

ARC_TAGID sSoundExt::createPlVoiceArcTag(u32 type, u32 no) {
    MtString tag_name;
    if (type != 0) {
        tag_name.format("snd_common_pl_voice_f%02d", (no == 0) ? 1u : no);
    } else {
        tag_name.format("snd_common_pl_voice_m%02d", (no == 0) ? 1u : no);
    }
    return rArchiveListArray::convTagId(tag_name.ptr());
}

__attribute__((weak)) ARC_TAGID sSoundExt::createPawnTalkVoiceArcTag(u32 type, u32 no) {
    MtString tag_name;
    if (type != 0) {
        tag_name.format("pw_f%02d", no);
    } else {
        tag_name.format("pw_m%02d", no);
    }
    return rArchiveListArray::convTagId(tag_name.ptr());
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

__attribute__((weak)) void sSoundExt::loadBgmSplitAreaResource(rSoundAreaInfo* pRes, s8 AreaNo, uintptr thisId) {
    DDON_STUB("sSoundExt::loadBgmSplitAreaResource")
    /* stub */
}

__attribute__((weak)) void sSoundExt::releaseBgmSplitAreaResource(uintptr thisId) {
    DDON_STUB("sSoundExt::releaseBgmSplitAreaResource")
    /* stub */
}

cSplitBgm* sSoundExt::getSplitAreaBgmInfo(s8 areaNo) {
    // Approximate from the ELF
    if (mStageSplitAreaResource.mLength != 0) {
        u32 i = 0;
        do {
            if (mStageSplitAreaResource.mpArray[i] != nullptr) {
                if (static_cast<unsigned int>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mStageSplitAreaResource.mpArray[i]) + 24)) == static_cast<unsigned int>(areaNo)) {
                    return static_cast<cSplitBgm*>(mStageSplitAreaResource.mpArray[i]);
                }
            }
            i += 1u;
        } while (i < mStageSplitAreaResource.mLength);
    }
    return nullptr;
}

__attribute__((weak)) void sSoundExt::setSePause(bool bpause) {
    DDON_STUB("sSoundExt::setSePause")
    /* stub */
}

__attribute__((weak)) void sSoundExt::moveShareNG() {
    DDON_STUB("sSoundExt::moveShareNG")
    /* stub */
}

void sSoundExt::setEQDistToArea(u32 i, f32 dist) {
    if (i <= 3u) {
        mEqLength[i] = dist * dist;
    }
}

__attribute__((weak)) void sSoundExt::moveAmbientVolumeChange(u32 hour, f32 changeDb, u32 changeType, sSound::VoiceAccessor& va) {
    DDON_STUB("sSoundExt::moveAmbientVolumeChange")
    /* stub */
}

__attribute__((weak)) void sSoundExt::moveWeatherVolumeChange(sSound::VoiceAccessor& va) {
    DDON_STUB("sSoundExt::moveWeatherVolumeChange")
    /* stub */
}

void sSoundExt::changeSubMixer(u32 no) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSoundExt::moveListeningPosition() {
    DDON_STUB("sSoundExt::moveListeningPosition")
    /* stub */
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

rSoundStreamRequest* sSoundExt::getNoStopStream(const MtDTI* pdti) {
    // Approximate from the ELF
    for (unsigned int i0_1 = 0; i0_1 <= 7u; i0_1 = i0_1 + 1u) {
        if (pdti == mNoStopStream[i0_1].mpNoStopStreamDTI) {
            return mNoStopStream[i0_1].getStreamRequest();
        }
    }
    return nullptr;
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

void sSoundExt::returnTicketNoStopAtream() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mBgmSystemTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mBgmSystemTicket);
    mBgmSystemTicket = t0;
}

bool sSoundExt::setNoStopStream(rSoundStreamRequest* pRequest, const MtDTI* pdti) {
    // Approximate from the ELF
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

bool sSoundExt::releaseNoStopStream(rSoundStreamRequest* pRequest) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSoundExt::releaseNoStopStreamAll() {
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

sSoundExt::cNonStopStream* sSoundExt::checkNoStopStream(rSoundStreamRequest* pRequest) {
    // Approximate from the ELF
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

__attribute__((weak)) void sSoundExt::moveVolumeCtrl() {
    DDON_STUB("sSoundExt::moveVolumeCtrl")
    /* stub */
}

__attribute__((weak)) bool sSoundExt::calcOptionVolumeRate(sSound::VoiceAccessor& va, f32* pRate) {
    DDON_STUB("sSoundExt::calcOptionVolumeRate")
    return {};
}

__attribute__((weak)) bool sSoundExt::calcOptionVolumeRate(rSoundRequest* pRequest, u32 reqNo, f32* pRate) {
    DDON_STUB("sSoundExt::calcOptionVolumeRate")
    return {};
}

__attribute__((weak)) void sSoundExt::setOptVolumeFromSaveData() {
    DDON_STUB("sSoundExt::setOptVolumeFromSaveData")
    /* stub */
}

void sSoundExt::initMasterVolumeParam() {
    mGameVolCtrlFadeStatus = 0;
    mGameVolCtrlFadeTime = 0.0f;
    mGameVolCtrlFadeTargetVolume = 0.0f;
    mGameVolCtrlFadeVolume = 0.0f;
    mGameVolCtrlVolume = 1.0f;
    mGameVolCtrlFadeVolumeRatio = 1.0f;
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

__attribute__((weak)) void sSoundExt::setOptVolume(u32 category, u32 item, f32 vol) {
    DDON_STUB("sSoundExt::setOptVolume")
    /* stub */
}

inline sSoundExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundExt::MyDTI sSoundExt::DTI("sSoundExt", &::sSound::DTI, 0x483E0ul, 0u, 0u);

MtObject* sSoundExt::MyDTI::newInstance() const {
    return new (16u) sSoundExt(0u, 0u, static_cast<sSound::SOUNDDRIVER_INIT_PARAM*>(nullptr));
}

const MtDTI& sSoundExt::cVoiceRequest::getDTI() const {
    return sSoundExt::cVoiceRequest::DTI;
}

sSoundExt::cVoiceRequest::~cVoiceRequest() {
    if (mpResource == nullptr) {
        return;
    }
    mpResource->release();
    mpResource = nullptr;
}

__attribute__((weak)) bool sSoundExt::cVoiceRequest::sortByPrio(const sSoundExt::cVoiceRequest* src, const sSoundExt::cVoiceRequest* dst, u32 param) {
    DDON_STUB("sSoundExt::cVoiceRequest::sortByPrio")
    return {};
}

inline sSoundExt::cVoiceRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundExt::cVoiceRequest::MyDTI sSoundExt::cVoiceRequest::DTI("sSoundExt::cVoiceRequest", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* sSoundExt::cVoiceRequest::MyDTI::newInstance() const {
    return new (16u) sSoundExt::cVoiceRequest;
}

const MtDTI& sSoundExt::cNonStopStream::getDTI() const {
    return sSoundExt::cNonStopStream::DTI;
}

inline sSoundExt::cNonStopStream::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundExt::cNonStopStream::MyDTI sSoundExt::cNonStopStream::DTI("sSoundExt::cNonStopStream", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sSoundExt::cNonStopStream::MyDTI::newInstance() const {
    return new (16u) sSoundExt::cNonStopStream;
}

template MtTypedArray<cSplitBgm>::~MtTypedArray();

template MtTypedArray<sSoundExt::cVoiceRequest>::~MtTypedArray();

