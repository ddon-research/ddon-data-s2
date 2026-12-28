// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sClanKyoten.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMsgSet.h"
#include "sArchiveManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void sClanKyoten::initPawn() {
}

void sClanKyoten::finalPawn() {
}

void sClanKyoten::movePawn() {
}

void sClanKyoten::initPawnExpeditionTalkMsgDataCore(cTalkMsgData* pTalkData, u32 Personality) {
    if (pTalkData == nullptr) {
        return;
    }
    pTalkData->reset();
    MtString strGmd, strMss;
    strGmd.format("RES_ID_PAWN_EXPEDITION_TALK_GMD_%02d", Personality);
    strMss.format("RES_ID_PAWN_EXPEDITION_TALK_MSS_%02d", Personality);
    rGUIMessage* pMsgData = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("clankyoten", strGmd.ptr(), 1, false));
    rMsgSet* pMsgSetData = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes("clankyoten", strMss.ptr(), 1, false));
    pTalkData->initData(pMsgData, pMsgSetData);
    if (pMsgData != nullptr) {
        pMsgData->release();
    }
    if (pMsgSetData != nullptr) {
        pMsgSetData->release();
    }
}

cTalkMsgData* sClanKyoten::getPawnExpeditionTalkMsgData(u32 Personality) {
    return &mPawnExpeditionTalkData[Personality];
}

void sClanKyoten::initPawnClanBaseTalkMsgDataCore(cTalkMsgData* pTalkData, u32 Personality) {
    if (pTalkData == nullptr) {
        return;
    }
    pTalkData->reset();
    MtString strGmd, strMss;
    strGmd.format("RES_ID_PAWN_CLAN_BASE_TALK_GMD_%02d", Personality);
    strMss.format("RES_ID_PAWN_CLAN_BASE_TALK_MSS_%02d", Personality);
    rGUIMessage* pMsgData = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("clankyoten", strGmd.ptr(), 1, false));
    rMsgSet* pMsgSetData = static_cast<rMsgSet*>(sArchiveManager::getInstance()->createRes("clankyoten", strMss.ptr(), 1, false));
    pTalkData->initData(pMsgData, pMsgSetData);
    if (pMsgData != nullptr) {
        pMsgData->release();
    }
    if (pMsgSetData != nullptr) {
        pMsgSetData->release();
    }
}

cTalkMsgData* sClanKyoten::getPawnClanBaseTalkMsgData(u32 Personality) {
    return &mPawnClanBaseTalkData[Personality];
}

bool sClanKyoten::isReleasePawnExpedition() const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanBaseInfoValid()) {
        const CClanFunctionInfo& clanFunction = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanFunctionInfo();
        const u32 functionId = 5;
        for (u32 idx = 0; idx < clanFunction.m_ReleaseIdList.length(); idx++) {
            if (clanFunction.m_ReleaseIdList[idx]->m_unvalue == functionId) {
                return true;
            }
        }
    }
    return false;
}

void sClanKyoten::initPawnKyoten() {
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[0], 0u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[1], 1u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[2], 2u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[3], 3u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[4], 4u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[5], 5u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[6], 6u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[7], 7u);
    initPawnExpeditionTalkMsgDataCore(&mPawnExpeditionTalkData[8], 8u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[0], 0u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[1], 1u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[2], 2u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[3], 3u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[4], 4u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[5], 5u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[6], 6u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[7], 7u);
    initPawnClanBaseTalkMsgDataCore(&mPawnClanBaseTalkData[8], 8u);
}

void sClanKyoten::finalPawnKyoten() {
    mPawnExpeditionTalkData[0].reset();
    mPawnClanBaseTalkData[0].reset();
    mPawnExpeditionTalkData[1].reset();
    mPawnClanBaseTalkData[1].reset();
    mPawnExpeditionTalkData[2].reset();
    mPawnClanBaseTalkData[2].reset();
    mPawnExpeditionTalkData[3].reset();
    mPawnClanBaseTalkData[3].reset();
    mPawnExpeditionTalkData[4].reset();
    mPawnClanBaseTalkData[4].reset();
    mPawnExpeditionTalkData[5].reset();
    mPawnClanBaseTalkData[5].reset();
    mPawnExpeditionTalkData[6].reset();
    mPawnClanBaseTalkData[6].reset();
    mPawnExpeditionTalkData[7].reset();
    mPawnClanBaseTalkData[7].reset();
    mPawnExpeditionTalkData[8].reset();
    mPawnClanBaseTalkData[8].reset();
}

void sClanKyoten::createPawnProperty(MtPropertyList& s) {
}

