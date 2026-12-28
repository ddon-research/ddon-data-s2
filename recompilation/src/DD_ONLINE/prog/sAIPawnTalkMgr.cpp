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

sAIPawnTalkMgr* sAIPawnTalkMgr::mpInstance;

MtObject* sAIPawnTalkMgr::cAIPawnTalkInfo::MyDTI::newInstance() const {
    return new (16u) cAIPawnTalkInfo;
}

sAIPawnTalkMgr::cAIPawnTalkInfo::~cAIPawnTalkInfo() {
    resetPawnTalkInfo();
}

bool sAIPawnTalkMgr::cAIPawnTalkInfo::updatePawnTalkInfo(bool full) {
    const cContextInstHm* p_inst_hm = sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(mPawnMemberIndex);
    if (!p_inst_hm) {
        return false;
    }
    mPawnRealPos = sWorldOffset::getInstance()->getRealPos(cContextInterface::getNetPos(p_inst_hm, nullptr));
    mPawnStageNo = cContextInterface::getStageNo(p_inst_hm, nullptr);
    if (mpVoiceRes.isNull()) {
        if (mVoiceArc.isLoadFinish()) {
            loadPawnVoiceRes();
        }
    }
    s32 pw_pitch = cContextInterface::getVoicePitch(p_inst_hm);
    u32 pw_sex = cContextInterface::getSex(p_inst_hm);
    u32 pw_voice = cContextInterface::getVoice(p_inst_hm);
    u32 pw_personality = cContextInterface::getPawnPersonality(p_inst_hm);
    if (!full && mPawnSex == pw_sex && mPawnVoiceType == pw_voice && mPawnPitch == pw_pitch && mPawnPersonality == pw_personality) {
        return true;
    }
    mPawnMaster = cContextInterface::isPawnOwner(p_inst_hm);
    mPawnSex = pw_sex;
    mPawnVoiceType = pw_voice;
    mPawnPersonality = pw_personality;
    mPawnPitch = pw_pitch;
    snprintf(mPawnFirstName.data(), 13, cContextInterface::getFirstName(p_inst_hm));
    loadPawnVoiceArc();
    loadPawnTalkMsgData();
    return true;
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

MtObject* sAIPawnTalkMgr::cAIPawnTalkWaitNode::MyDTI::newInstance() const {
    return new (16u) cAIPawnTalkWaitNode;
}

sAIPawnTalkMgr::cAIPawnTalkWaitNode::~cAIPawnTalkWaitNode() {
    releasePawnTalkWaitNode();
}

MtObject* sAIPawnTalkMgr::MyDTI::newInstance() const {
    return new (16u) sAIPawnTalkMgr;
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

void sAIPawnTalkMgr::move() {
    updatePawnTalkInfoStack();
    updateSendPawnTalk();
    updatePawnTalkMsgActive();
    updatePawnTalkMsgStack();
    updatePawnTalkSituation();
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

void sAIPawnTalkMgr::updatePawnTalkMsgActive() {
    if (!isPauseStatus() && !sFlag::getInstance()->chkFlag_Status(0) && mActiveRno == 0) {
        u32 stack_num = mAIPawnTalkWaitStack.length();
        if (stack_num != 0) {
            cAIPawnTalkWaitNode* p_node = mAIPawnTalkWaitStack[0];
            if (p_node != nullptr) {
                mActiveNode.copyWaitNode(*p_node);
                mActiveRno = 1;
                p_node->releasePawnTalkWaitNode();
            }
            mAIPawnTalkWaitStack.erase(0);
        }
    }
    if (mActiveRno != 0) {
        bool ret = updatePawnTalkMessageNode(mActiveNode);
        if (!ret) {
            releasePawnTalkMsgActive();
        }
    }
}

void sAIPawnTalkMgr::updatePawnTalkMsgStack() {
    if (isPauseStatus() || sFlag::getInstance()->chkFlag_Status(0)) {
        return;
    }
    s32 stack_num = mAIPawnTalkWaitStack.length();
    if (stack_num <= 0) {
        return;
    }
    if (mAIPawnTalkWaitStakAdd) {
        mAIPawnTalkWaitStack.sort(sortFuncAIPawnTalkWaitNode, 0);
        mAIPawnTalkWaitStakAdd = false;
    }
    for (s32 i = stack_num - 1; i >= 0; i--) {
        cAIPawnTalkWaitNode* p_node = mAIPawnTalkWaitStack[i];
        if (p_node != nullptr) {
            cAIPawnTalkInfo* p_info = p_node->getTalkInfo();
            if (p_info != nullptr && p_info->mPawnLeave && isLowLvMessage(p_node->mReqMsgNo)) {
                p_node->releasePawnTalkWaitNode();
                mAIPawnTalkWaitStack.erase(i);
            }
        }
    }
    stack_num = mAIPawnTalkWaitStack.length();
    for (s32 i = stack_num - 1; i >= 0; i--) {
        cAIPawnTalkWaitNode* p_node = mAIPawnTalkWaitStack[i];
        if (p_node != nullptr) {
            p_node->mLifeTime -= sMain::getInstance()->getDeltaTime();
            if (!(p_node->mLifeTime > 0.0f)) {
                updatePawnTalkMessageChat(*p_node);
                p_node->releasePawnTalkWaitNode();
                mAIPawnTalkWaitStack.erase(i);
            }
        }
    }
}

void sAIPawnTalkMgr::reset() {
    releasePawnTalkMsgActive();
    mpAIPawnTalkMotionTbl.releasePtr();
    mpAIPawnTalkWordTbl.releasePtr();
}

void sAIPawnTalkMgr::initGame() {
    rAIPawnAutoMotionTbl* p_pam_res = static_cast<rAIPawnAutoMotionTbl*>(sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_TALK_M", 1, false));
    mpAIPawnTalkMotionTbl = p_pam_res;
    if (p_pam_res != nullptr) {
        p_pam_res->release();
    }
    rAIPawnAutoWordTbl* p_paw_res = static_cast<rAIPawnAutoWordTbl*>(sArchiveManager::getInstance()->createRes("pawn_sys", "RES_ID_TALK_W", 1, false));
    mpAIPawnTalkWordTbl = p_paw_res;
    if (p_paw_res != nullptr) {
        p_paw_res->release();
    }
    releasePawnTalkMsgActive();
    initStage();
    for (u32 i = 0; i < 16; i++) {
        cAIPawnTalkInfo& stack = mTalkInfoStack[i];
        stack.resetPawnTalkInfo();
    }
}

void sAIPawnTalkMgr::initStage() {
    eraseLowLvMessage();
    resetPawnTalkSituation();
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

void sAIPawnTalkMgr::reqPawnTalkCore(sAIPawnTalkMgr::cAIPawnTalkInfo& info, u32 msgNo, bool usePos) {
    if (msgNo == 0) {
        return;
    }
    cAIPawnTalkWaitNode* p_node = allocAIPawnTalkWaitNode();
    if (p_node == nullptr) {
        return;
    }
    s32 req_msg_no = convTalkSituationWordToMsgNo(msgNo, info.mPawnPersonality);
    if (req_msg_no <= 0) {
        return;
    }
    s32 req_snd_no = convTalkSituationWordToSndNo(msgNo, info.mPawnPersonality);
    if (req_snd_no <= 0) {
        return;
    }
    info.incRefCntPawnTalkInfo();
    p_node->mpTalkInfo = &info;
    p_node->mReqMsgNo = req_msg_no;
    p_node->mReqSndNo = req_snd_no;
    p_node->mCtrlFlag.onoff(cAIPawnTalkWaitNode::CTR_FLAG_USE_POS, usePos);
    lock();
    mAIPawnTalkWaitStack.add(p_node);
    unlock();
}

sAIPawnTalkMgr::cAIPawnTalkWaitNode* sAIPawnTalkMgr::allocAIPawnTalkWaitNode() {
    cAIPawnTalkWaitNode* p_ret = nullptr;
    lock();
    for (u32 i = 0; i < 32; i++) {
        cAIPawnTalkWaitNode& node = mAIPawnTalkWaitPool[i];
        if (!node.mCtrlFlag.check(cAIPawnTalkWaitNode::CTR_FLAG_BE)) {
            node.releasePawnTalkWaitNode();
            node.mCtrlFlag.set(cAIPawnTalkWaitNode::CTR_FLAG_BE);
            p_ret = &node;
            break;
        }
    }
    unlock();
    return p_ret;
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

void sAIPawnTalkMgr::receivePawnTalk(u32 talkPawnMemberIndex, u32 msgNo) {
    cAIPawnTalkInfo* p_info = findPawnTalkInfo(static_cast<s32>(talkPawnMemberIndex), msgNo != 25);
    if (p_info == nullptr) {
        return;
    }
    reqPawnTalkCore(*p_info, msgNo, true);
}

bool sAIPawnTalkMgr::updatePawnTalkMessageNode(sAIPawnTalkMgr::cAIPawnTalkWaitNode& node) {
    if (node.mLifeTime <= 0.0f) {
        updatePawnTalkMessageChat(node);
        return false;
    }
    if (!isPauseStatus() && !sFlag::getInstance()->chkFlag_Status(0)) {
        node.mLifeTime -= sMain::getInstance()->getDeltaTime();
    }
    if (sSound::getInstance() == nullptr) {
        return false;
    }
    cAIPawnTalkInfo* p_info = node.getTalkInfo();
    if (p_info == nullptr) {
        return false;
    }
    if (!p_info->mPawnMaster) {
        u32 req_stage_no = p_info->mPawnStageNo;
        u32 now_stage_no = sGame::getInstance()->getStageNo();
        if (req_stage_no != now_stage_no) {
            return false;
        }
    }
    if (mActiveSoundHandle == 0) {
        if (!isPauseStatus() && !sFlag::getInstance()->chkFlag_Status(0)) {
            rSoundStreamRequest* p_ssr = p_info->mpVoiceRes.getResPtr();
            if (p_ssr != nullptr) {
                s32 pitch = p_info->mPawnPitch / 2;
                if (node.mCtrlFlag.check(cAIPawnTalkWaitNode::CTR_FLAG_USE_POS)) {
                    MtVector3 ofs_pos = sWorldOffset::getInstance()->getOffsetPos(p_info->mPawnRealPos);
                    mActiveSoundHandle = static_cast<sSoundExt*>(sSound::getInstance())->requestVoice(2, p_ssr, node.mReqSndNo, reinterpret_cast<uintptr>(this), ofs_pos, pitch);
                } else {
                    mActiveSoundHandle = static_cast<sSoundExt*>(sSound::getInstance())->requestVoice(2, p_ssr, node.mReqSndNo, reinterpret_cast<uintptr>(this), pitch);
                }
            }
        }
        return true;
    }
    u32 snd_status = static_cast<sSoundExt*>(sSound::getInstance())->getVoiceStatus(mActiveSoundHandle);
    if (snd_status == 0) {
        return true;
    }
    if (snd_status == 2) {
        static_cast<sSoundExt*>(sSound::getInstance())->resumeVoice(mActiveSoundHandle);
        return true;
    }
    if (snd_status == 1) {
        updatePawnTalkMessageChat(node);
        return true;
    }
    return false;
}

bool sAIPawnTalkMgr::sortFuncAIPawnTalkWaitNode(const sAIPawnTalkMgr::cAIPawnTalkWaitNode* pA, const sAIPawnTalkMgr::cAIPawnTalkWaitNode* pB, u32) {
    const cAIPawnTalkInfo* p_info_a = pA->getTalkInfo();
    if (!p_info_a) {
        return false;
    }
    const cAIPawnTalkInfo* p_info_b = pB->getTalkInfo();
    if (!p_info_b) {
        return false;
    }
    cPartyMemberInfo* pInfoA = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyMemberInfo(p_info_a->mPawnMemberIndex);
    cPartyMemberInfo* pInfoB = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyMemberInfo(p_info_a->mPawnMemberIndex);
    u32 a_owner_charId = 0;
    if (pInfoA) {
        a_owner_charId = pInfoA->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
    }
    u32 b_owner_charId = 0;
    if (pInfoB) {
        b_owner_charId = pInfoB->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
    }
    bool a_is_owner = sGame::getInstance()->isMySelfCharacterId(a_owner_charId);
    bool b_is_owner = sGame::getInstance()->isMySelfCharacterId(b_owner_charId);
    if (a_is_owner != b_is_owner) {
        return b_is_owner;
    }
    return pA->mLifeTime > pB->mLifeTime;
}

void sAIPawnTalkMgr::initPawnTalkInfo(s32 talkPawnMemberIndex) {
    lock();
    for (u32 i = 0; i < 16; i++) {
        cAIPawnTalkInfo& stack = mTalkInfoStack[i];
        if (stack.mInfoLifeTime > 0.0f) {
            continue;
        }
        stack.initPawnTalkInfo(talkPawnMemberIndex);
        break;
    }
    unlock();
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

u32 sAIPawnTalkMgr::getPawnTalkMotionGroup(cAIPawnTalkMotGroupArray& dst, u32 situation) {
    u32 num = 0;
    u32 idx = 0;
    for (u32 i = 0; i < 44; i++) {
        cAIPawnAutoMotionNode* p_node = getPawnTalkMotionNode(situation, idx);
        if (p_node == nullptr) {
            break;
        }
        u16 group = p_node->mGroupNo;
        u32 j;
        for (j = 0; j < num; j++) {
            if (dst[j] == group) {
                break;
            }
        }
        if (j >= num) {
            dst[num] = group;
            num++;
        }
    }
    return num;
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

cAIPawnAutoMotionNode* sAIPawnTalkMgr::lotPawnTalkMotNode(uDDOModel* pPawn, u32 motSituation) {
    if (pPawn == nullptr) {
        return nullptr;
    }
    cContextInterface& context = pPawn->getContextInterface();
    u16 mot_group = context.getPawnAutoMotion(motSituation);
    MtTypedArray<cAIPawnAutoMotionNode> mot_list;
    searchAIPawnTalkMotion(mot_list, pPawn, mot_group);
    u32 list_num = mot_list.length();
    if (list_num == 0) {
        return nullptr;
    }
    u32 mot_idx = MtRandom::instance.randomU32() % list_num;
    cAIPawnAutoMotionNode* p_node = mot_list[mot_idx];
    return p_node;
}

u32 sAIPawnTalkMgr::lotAIPawnTalkWord(uDDOModel* pPawn, u32 situation) {
    if (pPawn == nullptr) {
        return 0;
    }
    MtTypedArray<cAIPawnAutoWordNode> tmp;
    searchAIPawnTalkWordNode(tmp, pPawn, situation);
    u32 tmp_num = tmp.length();
    if (tmp_num == 0) {
        return 0;
    }
    u32 idx = MtRandom::instance.randomU32() % tmp_num;
    cAIPawnAutoWordNode* p_word_node = tmp[idx];
    return p_word_node->mAutoWordSituationID;
}

void sAIPawnTalkMgr::searchAIPawnTalkWordNode(MtTypedArray<cAIPawnAutoWordNode>& dst, uDDOModel* pPawn, u32 situation) {
    if (pPawn == nullptr) {
        return;
    }
    rAIPawnAutoMotionTbl* p_pam_res = mpAIPawnTalkMotionTbl.getResPtr();
    if (p_pam_res == nullptr) {
        return;
    }
    rAIPawnAutoWordTbl* p_paw_res = mpAIPawnTalkWordTbl.getResPtr();
    if (p_paw_res == nullptr) {
        return;
    }
    cContextInterface& context = pPawn->getContextInterface();
    u32 mot_situation = convTalkSituationToMot(situation);
    u16 mot_group = context.getPawnAutoMotion(mot_situation);
    u32 num = p_paw_res->getDataNum();
    for (u32 i = 0; i < num; i++) {
        cAIPawnAutoWordNode* p_node = p_paw_res->getData(i);
        if (p_node == nullptr) {
            continue;
        }
        if (p_node->mAutoCommonSituationID != situation) {
            continue;
        }
        u32 link_mot_type = p_node->mLinkAutoMotionType;
        if (link_mot_type != 0) {
            if (!p_pam_res->isMatchMotType(mot_group, link_mot_type)) {
                continue;
            }
        }
        dst.add(p_node);
    }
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

void sAIPawnTalkMgr::searchAIPawnTalkMotion(MtTypedArray<cAIPawnAutoMotionNode>& dst, uDDOModel* pPawn, u32 motGroup) {
    if (pPawn == nullptr) {
        return;
    }
    cContextInterface& context = pPawn->getContextInterface();
    rAIPawnAutoMotionTbl* p_pam_res = mpAIPawnTalkMotionTbl.getResPtr();
    if (p_pam_res == nullptr) {
        return;
    }
    u32 num = p_pam_res->getDataNum();
    for (u32 i = 0; i < num; i++) {
        cAIPawnAutoMotionNode* p_node = p_pam_res->getData(i);
        if (p_node == nullptr) {
            continue;
        }
        if (p_node->mGroupNo != motGroup) {
            continue;
        }
        bool enable = true;
        if (p_node->mGroupSelectType == 2) {
            enable = context.getSex() == 0;
        } else if (p_node->mGroupSelectType == 3) {
            enable = context.getSex() == 1;
        }
        if (enable) {
            dst.add(p_node);
        }
    }
}

const MtDTI& sAIPawnTalkMgr::cAIPawnTalkInfo::getDTI() const {
    return sAIPawnTalkMgr::cAIPawnTalkInfo::DTI;
}

const MtDTI& sAIPawnTalkMgr::cAIPawnTalkWaitNode::getDTI() const {
    return sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI;
}

const MtDTI& sAIPawnTalkMgr::getDTI() const {
    return sAIPawnTalkMgr::DTI;
}

inline sAIPawnTalkMgr::cAIPawnTalkInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnTalkMgr::cAIPawnTalkInfo::MyDTI sAIPawnTalkMgr::cAIPawnTalkInfo::DTI("sAIPawnTalkMgr::cAIPawnTalkInfo", &::MtObject::DTI, 240ul, 0u, 0u);

inline sAIPawnTalkMgr::cAIPawnTalkWaitNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnTalkMgr::cAIPawnTalkWaitNode::MyDTI sAIPawnTalkMgr::cAIPawnTalkWaitNode::DTI("sAIPawnTalkMgr::cAIPawnTalkWaitNode", &::MtObject::DTI, 32ul, 0u, 0u);

inline sAIPawnTalkMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAIPawnTalkMgr::MyDTI sAIPawnTalkMgr::DTI("sAIPawnTalkMgr", &::cSystem::DTI, 5088ul, 0u, 0u);

template MtTypedArray<sAIPawnTalkMgr::cAIPawnTalkWaitNode>::~MtTypedArray();

template MtTypedArray<cAIPawnAutoWordNode>::~MtTypedArray();

