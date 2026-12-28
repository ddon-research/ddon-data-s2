// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cNetMsgGame.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cGameDataCache.h"
#include "cNetGameServer.h"
#include "cNetMsgBase.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cState.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nNetMsgData.h"
#include "../../XFramework/nNetworkCoder.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sContextManager.h"
#include "sEventManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNetMsgData { namespace GameNormal { nNetMsgData::GameNormal::stMsgGameNormalData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameNormal { void freeData(nNetMsgData::GameNormal::stMsgGameNormalData* pData); } }
namespace nNetMsgData { namespace GameBase { nNetMsgData::GameBase::stMsgGameBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace GameBase { void freeData(nNetMsgData::GameBase::stMsgGameBaseData* pData); } }

MtObject* nNetMsg::cNetMsgGameBase::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* nNetMsg::cNetMsgGameNormal::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgGameNormal;
}

bool nNetMsg::cNetMsgGameNormal::sendMessage(sGame& rfGame) {
    if (!cNetMsgGameBase::sendMessage(rfGame)) {
        return false;
    }
    switch (getMsgId()) {
    case nNetMsgData::nGame::NET_MSG_ID_GAME_STAGE:
        sendMsgGameStage(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_REVIVE_STOCK:
        sendMsgGameReviveStock(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_FLAG:
        sendMsgGameFlag(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_ENTRY_PARTY:
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_MSG:
        sendMsgGamePawnMessage(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_SET_EM_DIE:
        sendMsgGameSetEmDie(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_OPEN_DOOR:
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_FREEMARKER:
        sendMsgGameFreeMarker(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_LOST_RETURN_REQ:
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_ORDER:
        sendMsgGamePawnOrder(rfGame);
        break;
    default:
        return false;
    }
    return true;
}

bool nNetMsg::cNetMsgGameNormal::sendMsgGameSetEmDie(sGame& rfGame) {
    sSetManager* v0_3 = ::sSetManager::getInstance();
    bool b6_0;
    if (v0_3->getEnemyDieNum() != 0) {
        mCod.mpCod->writeU32(v0_3->getEnemyDieNum());
        if (v0_3->mEnemyDie.mLength != 0) {
            u32 v0_0 = v0_3->mEnemyDie.mLength;
            unsigned int i0_10 = 0;
            u32 v1_0;
            for (;;) {
                if (v0_3->mEnemyDie.mpArray[i0_10] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    u32 t0 = static_cast<sSetManager::cEnemyDie*>(v0_3->mEnemyDie.mpArray[i0_10])->mLayoutId.mLayoutID;
                    unsigned short t1 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_3->mEnemyDie.mpArray[i0_10]) + 12);
                    unsigned short t2 = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(v0_3->mEnemyDie.mpArray[i0_10]) + 16);
                    mCod.mpCod->writeU16(static_cast<u16>(t0 & 1023u));
                    mCod.mpCod->writeU16(static_cast<u16>((t0 >> 10) & 0xFFFFu));
                    mCod.mpCod->writeU16(t1);
                    mCod.mpCod->writeU16(static_cast<u16>(0));
                    mCod.mpCod->writeU16(t2);
                    v1_0 = v0_3->mEnemyDie.mLength;
                }
                if ((i0_10 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_10 += 1u;
                } else {
                    break;
                }
            }
        }
        sSetManager* v3_12 = ::sSetManager::getInstance();
        u32 v5_0;
        if (v3_12->mEnemyDie.mLength == 0) {
            v5_0 = v3_12->mEnemyDie.mLength;
        } else {
            u32 v3_0 = v3_12->mEnemyDie.mLength;
            unsigned int i3_3 = 0;
            u32 v4_0;
            for (;;) {
                if (v3_12->mEnemyDie.mpArray[i3_3] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    delete v3_12->mEnemyDie.mpArray[i3_3];
                    v4_0 = v3_12->mEnemyDie.mLength;
                }
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    v5_0 = v4_0;
                    break;
                }
            }
        }
        if (v3_12->mEnemyDie.mpArray != nullptr) {
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v3_12->mEnemyDie.mpArray));
        }
        v3_12->mEnemyDie.mpArray = nullptr;
        v3_12->mEnemyDie.mBufsiz = 0;
        v3_12->mEnemyDie.mLength = 0;
        b6_0 = true;
    } else {
        b6_0 = false;
    }
    return b6_0;
}

bool nNetMsg::cNetMsgGameNormal::sendMsgGameFreeMarker(sGame& rfGame) {
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    u32 num = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getSendReservFreeMarkerNum();
    push(num);
    for (u8 i = 0; i < 3; i++) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->mMap.isReqSendReservFreeMarkerIdx(i)) {
            MtVector3 vPos = cContextInterface::getPosFreeMarker(pContext, i);
            s32 sStageNo = cContextInterface::getStageNoFreeMarker(pContext, i);
            s32 sGroupNo = cContextInterface::getGroupNoFreeMarker(pContext, i);
            push(vPos.x);
            push(vPos.y);
            push(vPos.z);
            push(sStageNo);
            push(sGroupNo);
            push(i);
        }
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.clearSendReservFreeMarkerIdx();
    return true;
}

bool nNetMsg::cNetMsgGameNormal::receiveMessage(sGame& rfGame) {
    if (!receiveMessageCore()) {
        return false;
    }
    mpMsgGameBaseData = ::nNetMsgData::GameBase::deserialize(*mpMsgHead, getDecoder());
    if (!mpMsgGameBaseData) {
        return false;
    }
    ::nNetMsgData::GameBase::freeData(mpMsgGameBaseData);
    mpMsgGameNormalData = ::nNetMsgData::GameNormal::deserialize(*mpMsgHead, getDecoder());
    if (!mpMsgGameNormalData) {
        return false;
    }
    switch (getMsgId()) {
    case nNetMsgData::nGame::NET_MSG_ID_GAME_STAGE:
        receiveMsgGameStage(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_REVIVE_STOCK:
        {
            cContextInstHm* pContext = sContextManager::getInstance()->getContextPartyPlayer(getCharacterId(), 0);
            cContextInterface::setReviveStock(pContext, mpMsgGameNormalData->mReviveStock);
        }
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_FLAG:
        receiveMsgGameFlag(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_MSG:
        receiveMsgGamePawnMessage(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_SET_EM_DIE:
        receiveMsgGameSetEmDie(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_FREEMARKER:
        receiveMsgGameFreeMarker(rfGame);
        break;
    case nNetMsgData::nGame::NET_MSG_ID_GAME_PAWN_ORDER:
        receiveMsgGamePawnOrder(rfGame);
        break;
    }
    ::nNetMsgData::GameNormal::freeData(mpMsgGameNormalData);
    return true;
}

bool nNetMsg::cNetMsgGameNormal::receiveMsgGameStage(sGame& rfGame) {
    s32 stageNo = mpMsgGameNormalData->mStageNo;
    s32 startPosNo = mpMsgGameNormalData->mStartPosNo;
    u32 characterId = getCharacterId();
    cContextInstHm* pContext = sContextManager::getInstance()->getContextPlayer(characterId, 0);
    if (pContext != nullptr) {
        cContextInterface::setStageNo(pContext, nullptr, stageNo);
        cContextInterface::setStartPosNo(pContext, startPosNo);
        if (pContext != sContextManager::getInstance()->getContextMyPlayer() || !static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isReturnPrepare()) {
            nNetMsgData::stNetPos pos;
            pos.x = 0.0;
            pos.y = 0.0f;
            pos.z = 0.0;
            cContextInterface::setNetRealPos(pContext, pos);
            cContextInterface::setLastSafeRealPos(pContext, pos);
        }
        cContextInterface::setActNo(pContext, nullptr, 0, 0xffffffff);
        cContextInterface::setActReqPrio(pContext, nullptr, 1);
        cContextInterface::setSetWaitFlag(pContext, true);
        cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pContext);
        if (pPlInfo != nullptr) {
            pPlInfo->calcStatus(nHuman::JOB_ID_NONE);
        }
        cContextInterface::setStateLive(pContext, nullptr, cState::STATE_ALIVE);
    }
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* p_context = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (!cContextInterface::isPawn(p_context)) {
            continue;
        }
        if (cContextInterface::getPawnOwnerCharacterId(p_context) != characterId) {
            continue;
        }
        if (cContextInterface::getStageNo(p_context, nullptr) == stageNo) {
            continue;
        }
        cContextInstHm* p_pw_ct = const_cast<cContextInstHm*>(p_context);
        cContextInterface::setStageNo(p_pw_ct, nullptr, stageNo);
        cContextInterface::setStartPosNo(p_pw_ct, startPosNo);
        cContextInterface::setActNo(p_pw_ct, nullptr, 0, 0xffffffff);
        cContextInterface::setActReqPrio(p_pw_ct, nullptr, 1);
        cContextInterface::setSetWaitFlag(p_pw_ct, true);
        cContextInterface::setStateLive(p_pw_ct, nullptr, cState::STATE_ALIVE);
    }
    return true;
}

bool nNetMsg::cNetMsgGameNormal::receiveMsgGameFreeMarker(sGame& rfGame) {
    u8 count = mpMsgGameNormalData->mFreeMarkerNum;
    for (u8 i = 0; i < count; i++) {
        u8 uIdx = mpMsgGameNormalData->mpFreeMarker[i].mUpdateIndex;
        cContextInstHm* pContext = sContextManager::getInstance()->getContextPartyPlayer(getCharacterId(), 0);
        MtVector3 vPos(mpMsgGameNormalData->mpFreeMarker[i].mPosXFreeMarker, mpMsgGameNormalData->mpFreeMarker[i].mPosYFreeMarker, mpMsgGameNormalData->mpFreeMarker[i].mPosZFreeMarker);
        cContextInterface::setPosFreeMarker(pContext, vPos, uIdx);
        cContextInterface::setStageNoFreeMarker(pContext, mpMsgGameNormalData->mpFreeMarker[i].mStageNoFreeMarker, uIdx);
        cContextInterface::setGroupNoFreeMarker(pContext, mpMsgGameNormalData->mpFreeMarker[i].mGroupNoFreeMarker, uIdx);
    }
    return true;
}

MtObject* nNetMsg::cNetMsgGameEasy::MyDTI::newInstance() const {
    return new (16u) ::nNetMsg::cNetMsgGameEasy;
}

bool nNetMsg::cNetMsgGameEasy::sendMessage(sGame& rfGame) {
    if (!nNetMsg::cNetMsgGameBase::sendMessage(rfGame)) {
        return false;
    }
    u8 kind = getMsgId();
    push(kind);
    switch (kind) {
    case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_PRT_SET: {
        u32 PRTNum = sQuestManagerExt::getInstance()->getPRTMgr()->getSendPRTNum();
        push(PRTNum);
        for (u32 i = 0; i < PRTNum; i++) {
            nNetMsgData::GameEasy::stPRTData data;
            const cPRTManager::PRTData* pData = sQuestManagerExt::getInstance()->getPRTMgr()->getPRTData(sQuestManagerExt::getInstance()->getPRTMgr()->getSendPRT(i));
            if (pData) {
                data.mStageNo = pData->stageNo;
                data.mQuestNo = pData->questNo;
                data.mBlockNo = pData->blockNo;
                data.mProcessNo = pData->processNo;
                data.mPos.x = pData->pos.x;
                data.mPos.y = pData->pos.y;
                data.mPos.z = pData->pos.z;
                data.mScale = pData->scale;
            } else {
                data.mStageNo = 0xffff;
                data.mQuestNo = 0xffff;
                data.mBlockNo = 0xff;
                data.mProcessNo = 0xff;
                data.mPos.x = 0.0f;
                data.mPos.y = 0.0f;
                data.mPos.z = 0.0f;
                data.mScale = 1.0f;
            }
            data.mSetMember = 0;
            push(data.mSetMember);
            push(data.mStageNo);
            push(data.mQuestNo);
            push(data.mBlockNo);
            push(data.mProcessNo);
            push(data.mPos.x);
            push(data.mPos.y);
            push(data.mPos.z);
            push(data.mScale);
        }
        break;
    }
    case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_PRT_INFO: {
        u32 uniqueId = sQuestManagerExt::getInstance()->getPRTMgr()->getBootPRTUniqueId();
        push(uniqueId);
        bool finalAnswer = sQuestManagerExt::getInstance()->getPRTMgr()->getFinalAnswer();
        push(finalAnswer);
        bool cancel = sQuestManagerExt::getInstance()->getPRTMgr()->getCancel();
        push(cancel);
        bool advance = sQuestManagerExt::getInstance()->getPRTMgr()->getAdvanceFlag();
        push(advance);
        bool ready = sQuestManagerExt::getInstance()->getPRTMgr()->getReady();
        push(ready);
        bool readyOK = sQuestManagerExt::getInstance()->getPRTMgr()->getReadyOK();
        push(readyOK);
        break;
    }
    case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_AREA_RELEASE: {
        u32 idNum = sQuestManagerExt::getInstance()->getAreaReleaseNumByRankUp();
        push(idNum);
        for (u32 i = 0; i < idNum; i++) {
            u32 data = sQuestManagerExt::getInstance()->getAreaReleaseByRankUp(i);
            push(data);
        }
        break;
    }
    case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_EVENT: {
        u32 ready = sEventManager::getInstance()->isReadyBit(sGame::getInstance()->getSelfMemberIndex());
        push(ready);
        u32 cancel = sEventManager::getInstance()->isCancelBit(sGame::getInstance()->getSelfMemberIndex());
        push(cancel);
        u32 finish = sEventManager::getInstance()->isFinishBit(sGame::getInstance()->getSelfMemberIndex());
        push(finish);
        break;
    }
    case nNetMsgData::nGame::NET_MSG_ID_GAME_EASY_NPC_MESSAGE: {
        u32 eventMsgType = sTalkManager::getInstance()->getEventMsgType();
        push(eventMsgType);
        u32 eventQuestNo = sTalkManager::getInstance()->getEventQstNo();
        push(eventQuestNo);
        u32 eventMsgGrpNo = sTalkManager::getInstance()->getEventMsgGrpNo();
        push(eventMsgGrpNo);
        break;
    }
    }
    return true;
}

__attribute__((weak)) bool nNetMsg::cNetMsgGameEasy::receiveMessage(sGame& rfGame) {
    DDON_STUB("nNetMsg::cNetMsgGameEasy::receiveMessage")
    return {};
}

const MtDTI& nNetMsg::cNetMsgGameNormal::getDTI() const {
    return nNetMsg::cNetMsgGameNormal::DTI;
}

const MtDTI& nNetMsg::cNetMsgGameEasy::getDTI() const {
    return nNetMsg::cNetMsgGameEasy::DTI;
}

inline nNetMsg::cNetMsgGameBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgGameBase::MyDTI nNetMsg::cNetMsgGameBase::DTI("cNetMsgGameBase", &::nNetMsg::cNetMsgBase::DTI, 112ul, 0u, 1u);

inline nNetMsg::cNetMsgGameNormal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgGameNormal::MyDTI nNetMsg::cNetMsgGameNormal::DTI("cNetMsgGameNormal", &::nNetMsg::cNetMsgGameBase::DTI, 120ul, 0x41000000u, 0u);

inline nNetMsg::cNetMsgGameEasy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetMsg::cNetMsgGameEasy::MyDTI nNetMsg::cNetMsgGameEasy::DTI("cNetMsgGameEasy", &::nNetMsg::cNetMsgGameBase::DTI, 120ul, 0x41010000u, 0u);

