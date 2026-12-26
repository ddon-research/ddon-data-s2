// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sAIPawnTalkMgr.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "cArcLoader.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnAutoWordTbl.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMsgSet.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "res_ptr.h"
#include "sAIPawnSys.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorldOffset.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sAIPawnTalkMgr::getDTI() const {
    return sAIPawnTalkMgr::DTI;
}

void* sAIPawnTalkMgr::operator new(size_t sz, u32 align) {
    return sAIPawnTalkMgr::getAllocator()->memAlloc(sz, align, sAIPawnTalkMgr::DTI.getID());
}

sAIPawnTalkMgr::sAIPawnTalkMgr() {
    if (sAIPawnTalkMgr::mpInstance == nullptr) {
        sAIPawnTalkMgr::mpInstance = this;
    }
    mReqNum = 0;
    mReqCounter = 0;
    mAIPawnTalkWaitStakAdd = false;
    mPawnTalknTargetCoreTimer = 0.0f;
    mPawnTalkFieldInTimer = 0.0f;
    mPawnTalkFieldInOldLobby = false;
    mIsSituationInBase = false;
    mIsSituationInBaseArea = false;
    mIsSituationTargetCore = false;
    mPawnTalkQuestSuccsessTimer = 0.0f;
    mPawnTalkQuestFailedTimer = 0.0f;
    mActiveRno = ACTIVE_RNO_WAIT;
    mActiveSoundHandle = 0;
}

__attribute__((noinline)) sAIPawnTalkMgr::~sAIPawnTalkMgr() {
    DDON_STUB("sAIPawnTalkMgr::~sAIPawnTalkMgr")
    /* stub */
}

__attribute__((weak)) void sAIPawnTalkMgr::move() {
    DDON_STUB("sAIPawnTalkMgr::move")
    /* stub */
}

void sAIPawnTalkMgr::reset() {
    releasePawnTalkMsgActive();
    mpAIPawnTalkMotionTbl.releasePtr();
    mpAIPawnTalkWordTbl.releasePtr();
}

__attribute__((weak)) void sAIPawnTalkMgr::initGame() {
    DDON_STUB("sAIPawnTalkMgr::initGame")
    /* stub */
}

__attribute__((weak)) void sAIPawnTalkMgr::initStage() {
    DDON_STUB("sAIPawnTalkMgr::initStage")
    /* stub */
}

void sAIPawnTalkMgr::reqPawnTalk(s32 talkPawnMemberIndex, u32 msgNo) {
    if (msgNo == 0) {
        return;
    }
    int32_t t0 = sceAtomicAdd32Relaxed(&mReqCounter, 1);
    if (static_cast<unsigned int>(t0) <= 7) {
        mReqPartyIndexStack.elems[static_cast<unsigned int>(t0)] = talkPawnMemberIndex;
        mReqMsgNoStack.elems[static_cast<unsigned int>(t0)] = msgNo;
        mReqNum = static_cast<u32>(t0 + 1);
    }
}

void sAIPawnTalkMgr::updateSendPawnTalk() {
    u32 req_num = mReqNum;
    if (req_num == 0) {
        return;
    }
    req_num = (req_num < 8) ? req_num : 8;
    req_num = (req_num < 8) ? req_num : 8;
    for (u32 i = 0; i < req_num; i++) {
        u32 pt_idx = mReqPartyIndexStack[i];
        const cAIPawnTalkInfo* p_info = findPawnTalkInfo(pt_idx, false);
        if (p_info != nullptr) {
            if (p_info->mPawnMaster) {
                sChat::getInstance()->sendPawnMessage(pt_idx, mReqMsgNoStack[i]);
            }
        }
    }
    mReqCounter = 0;
    mReqNum = 0;
}

__attribute__((weak)) void sAIPawnTalkMgr::reqPawnTalkCore(sAIPawnTalkMgr::cAIPawnTalkInfo& info, u32 msgNo, bool usePos) {
    DDON_STUB("sAIPawnTalkMgr::reqPawnTalkCore")
    /* stub */
}

void sAIPawnTalkMgr::receivePawnTalk(u32 talkPawnMemberIndex, u32 msgNo) {
    cAIPawnTalkInfo* p_info = findPawnTalkInfo(static_cast<s32>(talkPawnMemberIndex), msgNo != 25);
    if (p_info == nullptr) {
        return;
    }
    reqPawnTalkCore(*p_info, msgNo, true);
}

__attribute__((weak)) void sAIPawnTalkMgr::updatePawnTalkMsgActive() {
    DDON_STUB("sAIPawnTalkMgr::updatePawnTalkMsgActive")
    /* stub */
}

__attribute__((weak)) void sAIPawnTalkMgr::updatePawnTalkMsgStack() {
    DDON_STUB("sAIPawnTalkMgr::updatePawnTalkMsgStack")
    /* stub */
}

__attribute__((weak)) sAIPawnTalkMgr::cAIPawnTalkWaitNode* sAIPawnTalkMgr::allocAIPawnTalkWaitNode() {
    DDON_STUB("sAIPawnTalkMgr::allocAIPawnTalkWaitNode")
    return nullptr;
}

__attribute__((weak)) bool sAIPawnTalkMgr::updatePawnTalkMessageNode(sAIPawnTalkMgr::cAIPawnTalkWaitNode& node) {
    DDON_STUB("sAIPawnTalkMgr::updatePawnTalkMessageNode")
    return {};
}

__attribute__((weak)) bool sAIPawnTalkMgr::sortFuncAIPawnTalkWaitNode(const sAIPawnTalkMgr::cAIPawnTalkWaitNode* pA, const sAIPawnTalkMgr::cAIPawnTalkWaitNode* pB, u32) {
    DDON_STUB("sAIPawnTalkMgr::sortFuncAIPawnTalkWaitNode")
    return {};
}

void sAIPawnTalkMgr::initPawnTalkInfo(s32 talkPawnMemberIndex) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    u32 i = 0;
    for (f32* v0_3 = &mTalkInfoStack.elems[0].mInfoLifeTime; i <= 15u; i = i + 1u, v0_3 += 60) {
        if ((*v0_3) > 0.0f) {
        } else {
            mTalkInfoStack.elems[i].mPawnRealPos.x = MtVector3::Zero.x;
            mTalkInfoStack.elems[i].mPawnRealPos.y = MtVector3::Zero.y;
            mTalkInfoStack.elems[i].mPawnRealPos.z = MtVector3::Zero.z;
            mTalkInfoStack.elems[i].mPawnRealPos.pad_ = 0.0f;
            mTalkInfoStack.elems[i].mRefCnt = 0;
            mTalkInfoStack.elems[i].mPawnMemberIndex = -1;
            mTalkInfoStack.elems[i].mPawnStageNo = -1;
            mTalkInfoStack.elems[i].mPawnMaster = false;
            mTalkInfoStack.elems[i].mPawnLeave = false;
            *v0_3 = 0.0f;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[12] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[8] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[9] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[10] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[11] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[0] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[1] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[2] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[3] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[4] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[5] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[6] = 0;
            mTalkInfoStack.elems[i].mPawnFirstName.elems[7] = 0;
            mTalkInfoStack.elems[i].mPawnPersonality = 0;
            mTalkInfoStack.elems[i].mPawnPitch = 0;
            mTalkInfoStack.elems[i].mPawnSex = 0;
            mTalkInfoStack.elems[i].mPawnVoiceType = 0;
            mTalkInfoStack.elems[i].mpVoiceRes.releasePtr();
            mTalkInfoStack.elems[i].mTalkMsgData.reset();
            mTalkInfoStack.elems[i].mPawnMemberIndex = talkPawnMemberIndex;
            if (mTalkInfoStack.elems[i].updatePawnTalkInfo(true)) {
                mTalkInfoStack.elems[i].mRefCnt = 1;
                *v0_3 = 150.0f;
            } else {
                mTalkInfoStack.elems[i].mPawnMemberIndex = -1;
            }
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

void sAIPawnTalkMgr::releasePawnTalkInfo(s32 talkPawnMemberIndex) {
    cAIPawnTalkInfo* p_info = nullptr;
    lock();
    for (u32 i = 0; i < 16; i++) {
        if (mTalkInfoStack[i].mPawnMemberIndex != talkPawnMemberIndex) {
            continue;
        }
        if (mTalkInfoStack[i].mInfoLifeTime <= 0.0f) {
            continue;
        }
        if (mTalkInfoStack[i].mPawnLeave) {
            continue;
        }
        p_info = &mTalkInfoStack[i];
        break;
    }
    unlock();
    if (p_info == nullptr) {
        return;
    }
    if (p_info->mPawnLeave) {
        return;
    }
    p_info->decRefCntPawnTalkInfo();
    p_info->mPawnLeave = true;
}

sAIPawnTalkMgr::cAIPawnTalkInfo* sAIPawnTalkMgr::findPawnTalkInfo(s32 talkPawnMemberIndex, bool disablenLeave) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    cAIPawnTalkInfo* v4_3;
    if (!disablenLeave) {
        for (unsigned int i2_1 = 0;;) {
            if (mTalkInfoStack.elems[i2_1].mPawnMemberIndex == talkPawnMemberIndex) {
                if (0.0f >= mTalkInfoStack.elems[i2_1].mInfoLifeTime) {
                } else {
                    v4_3 = &mTalkInfoStack.elems[i2_1];
                    break;
                }
            }
            if ((i2_1 + 1u) <= 15u) {
                i2_1 += 1u;
            } else {
                v4_3 = nullptr;
                break;
            }
        }
    } else {
        for (unsigned int i0_1 = 0;;) {
            if (mTalkInfoStack.elems[i0_1].mPawnMemberIndex == talkPawnMemberIndex) {
                if (0.0f >= mTalkInfoStack.elems[i0_1].mInfoLifeTime) {
                } else {
                    if (!mTalkInfoStack.elems[i0_1].mPawnLeave) {
                        v4_3 = &mTalkInfoStack.elems[i0_1];
                        break;
                    }
                }
            }
            if ((i0_1 + 1u) <= 15u) {
                i0_1 += 1u;
            } else {
                v4_3 = nullptr;
                break;
            }
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return v4_3;
}

__attribute__((weak)) u32 sAIPawnTalkMgr::getPawnTalkMotionGroup(cAIPawnTalkMotGroupArray& dst, u32 situation) {
    DDON_STUB("sAIPawnTalkMgr::getPawnTalkMotionGroup")
    return {};
}

void sAIPawnTalkMgr::setPawnTalkSituationQuest(bool success) {
    f32 t0 = sAIPawnSys::getInstance()->getPawnPrmF32("PAWN_TALK_QUEST_TIMER", 90.0f);
    if (success) {
        mPawnTalkQuestSuccsessTimer = t0;
    } else {
        mPawnTalkQuestFailedTimer = t0;
    }
}

bool sAIPawnTalkMgr::isPawnTalkSituationQuestSuccess() const {
    return mPawnTalkQuestSuccsessTimer > 0.0f;
}

bool sAIPawnTalkMgr::isPawnTalkSituationQuestFailed() const {
    return mPawnTalkQuestFailedTimer > 0.0f;
}

bool sAIPawnTalkMgr::isPawnTalkSituationFieldIn() const {
    return mPawnTalkFieldInTimer > 0.0f;
}

u32 sAIPawnTalkMgr::convTalkSituationToMot(u32 situation) const {
    static const u32 tbl[32] = {
        0,
        1,
        0,
        2,
        5,
        3,
        4,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        9,
        0,
        0,
        0,
        0,
        6,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        7,
        8,
    };
    if (situation <= 31u) {
        return tbl[situation];
    } else {
        return 0;
    }
}

u32 sAIPawnTalkMgr::convTalkSituationFromMot(u32 motSituation) const {
    static const u32 tbl[10] = {
        0,
        1,
        3,
        5,
        6,
        4,
        20,
        30,
        31,
        15,
    };
    if (motSituation <= 9u) {
        return tbl[motSituation];
    } else {
        return 0;
    }
}

u32 sAIPawnTalkMgr::lotAIPawnTalkMotioin(uDDOModel* pPawn, u32 motSituation, u32* pDstMoveType) {
    cAIPawnAutoMotionNode* p_node = lotPawnTalkMotNode(pPawn, motSituation);
    if (p_node != nullptr) {
        u32 mot_act_no = p_node->getEMotActionNo();
        if (pDstMoveType != nullptr) {
            *pDstMoveType = p_node->mWaitMoveType;
        }
        return mot_act_no;
    } else {
        return 0xFFFFFFFF;
    }
}

__attribute__((weak)) u32 sAIPawnTalkMgr::lotAIPawnTalkWord(uDDOModel* pPawn, u32 situation) {
    DDON_STUB("sAIPawnTalkMgr::lotAIPawnTalkWord")
    return {};
}

f32 sAIPawnTalkMgr::lotAIPawnTalkWaitFrame(uDDOModel* pPawn, u32 motSituation) {
    cAIPawnAutoMotionNode* p_node = lotPawnTalkMotNode(pPawn, motSituation);
    if (p_node != nullptr) {
        f32 t0 = p_node->mBeginMaxFrame;
        f32 t1 = p_node->mBeginMinFrame;
        u32 t2 = MtRandom::instance.nrand();
        return p_node->mBeginMinFrame + ((t0 - t1) * (2.3283064e-10f * static_cast<float>(t2)));
    } else {
        return 210.0f;
    }
}

u32 sAIPawnTalkMgr::getAIPawnTalkPartyInMsg(uDDOModel* pPawn) {
    nDDOUtility::cArray<u32, 6> msg;
    u32 msg_num = 0;
    cContextInterface& context = pPawn->getContextInterface();
    switch (context.getPawnPersonality()) {
    case 1:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    case 2:
        msg[msg_num++] = 1;
        msg[msg_num++] = 3;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    case 3:
        msg[msg_num++] = 1;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    case 4:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 3;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    case 5:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 3;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    case 8:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 3;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        break;
    case 6:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 3;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    case 7:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 3;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    default:
        msg[msg_num++] = 1;
        msg[msg_num++] = 2;
        msg[msg_num++] = 3;
        msg[msg_num++] = 4;
        msg[msg_num++] = 5;
        msg[msg_num++] = 6;
        break;
    }
    const u32 msg_idx = MtRandom::instance.randomU32() % msg_num;
    return msg[msg_idx];
}

__attribute__((weak)) void sAIPawnTalkMgr::searchAIPawnTalkMotion(MtTypedArray<cAIPawnAutoMotionNode>& dst, uDDOModel* pPawn, u32 motGroup) {
    DDON_STUB("sAIPawnTalkMgr::searchAIPawnTalkMotion")
    /* stub */
}

__attribute__((weak)) void sAIPawnTalkMgr::searchAIPawnTalkWordNode(MtTypedArray<cAIPawnAutoWordNode>& dst, uDDOModel* pPawn, u32 situation) {
    DDON_STUB("sAIPawnTalkMgr::searchAIPawnTalkWordNode")
    /* stub */
}

__attribute__((weak)) cAIPawnAutoMotionNode* sAIPawnTalkMgr::lotPawnTalkMotNode(uDDOModel* pPawn, u32 motSituation) {
    DDON_STUB("sAIPawnTalkMgr::lotPawnTalkMotNode")
    return nullptr;
}

sAIPawnTalkMgr* sAIPawnTalkMgr::mpInstance;

MtObject* sAIPawnTalkMgr::MyDTI::newInstance() const {
    return new (16u) sAIPawnTalkMgr;
}

const MtDTI& sAIPawnTalkMgr::cAIPawnTalkInfo::getDTI() const {
    return sAIPawnTalkMgr::cAIPawnTalkInfo::DTI;
}

sAIPawnTalkMgr::cAIPawnTalkInfo::~cAIPawnTalkInfo() {
    resetPawnTalkInfo();
}

__attribute__((weak)) bool sAIPawnTalkMgr::cAIPawnTalkInfo::updatePawnTalkInfo(bool full) {
    DDON_STUB("sAIPawnTalkMgr::cAIPawnTalkInfo::updatePawnTalkInfo")
    return {};
}

void sAIPawnTalkMgr::cAIPawnTalkInfo::loadPawnTalkMsgData() {
    switch (mPawnPersonality - 1u) {
        case 0:
        {
            ARC_SEARCHID t0 = rArchiveListArray::convSearchId("RES_ID_TALK01_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK01_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t0, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 1:
        {
            ARC_SEARCHID t1 = rArchiveListArray::convSearchId("RES_ID_TALK02_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK02_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t1, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 2:
        {
            ARC_SEARCHID t2 = rArchiveListArray::convSearchId("RES_ID_TALK03_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK03_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t2, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 3:
        {
            ARC_SEARCHID t3 = rArchiveListArray::convSearchId("RES_ID_TALK04_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK04_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t3, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 4:
        {
            ARC_SEARCHID t4 = rArchiveListArray::convSearchId("RES_ID_TALK05_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK05_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t4, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 5:
        {
            ARC_SEARCHID t5 = rArchiveListArray::convSearchId("RES_ID_TALK06_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK06_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t5, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 6:
        {
            ARC_SEARCHID t6 = rArchiveListArray::convSearchId("RES_ID_TALK07_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK07_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t6, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        case 7:
        {
            ARC_SEARCHID t7 = rArchiveListArray::convSearchId("RES_ID_TALK08_GMD");
            ARC_SEARCHID t8 = rArchiveListArray::convSearchId("RES_ID_TALK08_MSS");
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), t7, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), t8, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
        default:
        {
            sArchiveManager* t9 = sArchiveManager::getInstance();
            rGUIMessage* p_gmd = static_cast<rGUIMessage*>(t9->createRes(rArchiveListArray::convTagId("pawn_sys"), 0u, 1u, false));
            sArchiveManager* t10 = sArchiveManager::getInstance();
            rMsgSet* p_mss = static_cast<rMsgSet*>(t10->createRes(rArchiveListArray::convTagId("pawn_sys"), 0u, 1u, false));
            if (p_gmd != nullptr) {
                if (p_mss != nullptr) {
                    mTalkMsgData.reset();
                    mTalkMsgData.setMsgData(p_gmd);
                    mTalkMsgData.setMsgSetData(p_mss);
                    p_gmd->release();
                    p_mss->release();
                } else {
                    p_gmd->release();
                }
            } else {
                if (p_mss != nullptr) {
                    p_mss->release();
                }
            }
            break;
        }
    }
}

MtObject* sAIPawnTalkMgr::cAIPawnTalkInfo::MyDTI::newInstance() const {
    return new (16u) cAIPawnTalkInfo;
}

const MtDTI& sAIPawnTalkMgr::cAIPawnTalkWaitNode::getDTI() const {
    return sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI;
}

sAIPawnTalkMgr::cAIPawnTalkWaitNode::~cAIPawnTalkWaitNode() {
    releasePawnTalkWaitNode();
}

MtObject* sAIPawnTalkMgr::cAIPawnTalkWaitNode::MyDTI::newInstance() const {
    return new (16u) cAIPawnTalkWaitNode;
}

inline sAIPawnTalkMgr::cAIPawnTalkInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnTalkMgr::cAIPawnTalkInfo::MyDTI sAIPawnTalkMgr::cAIPawnTalkInfo::DTI("sAIPawnTalkMgr::cAIPawnTalkInfo", &::MtObject::DTI, 240ul, 0u, 0u);

inline sAIPawnTalkMgr::cAIPawnTalkWaitNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnTalkMgr::cAIPawnTalkWaitNode::MyDTI sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI("sAIPawnTalkMgr::cAIPawnTalkWaitNode", &::MtObject::DTI, 32ul, 0u, 0u);

inline sAIPawnTalkMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnTalkMgr::MyDTI sAIPawnTalkMgr::DTI("sAIPawnTalkMgr", &::cSystem::DTI, 5088ul, 0u, 0u);

template MtTypedArray<cAIPawnAutoWordNode>::~MtTypedArray();

template MtTypedArray<sAIPawnTalkMgr::cAIPawnTalkWaitNode>::~MtTypedArray();

