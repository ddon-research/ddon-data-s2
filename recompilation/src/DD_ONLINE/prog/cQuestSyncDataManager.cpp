// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cQuestSyncDataManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestSyncDataManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSyncDataManager::MyDTI cQuestSyncDataManager::DTI("cQuestSyncDataManager", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cQuestSyncDataManager::MyDTI::newInstance() const {
    return new (16u) cQuestSyncDataManager;
}

bool cQuestSyncDataManager::isSuccessSync() {
    if (mFlagNo == nNetSv::PARTY_SYNC_NUM) {
        return false;
    }
    
    u32 syncNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartySyncNum(mFlagNo);
    u32 pawnNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyOnPawnMemberNum()
        + static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyPreparePawnMemberNum();
    if (mOnMemberNum != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartySyncNum(mFlagNo)) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartySyncNum(mFlagNo) != 0) {
            u32 num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.size()
                - static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartySyncNum(mFlagNo);
            if (pawnNum == syncNum) {
                num = 0;
            }
            u32 gmdIdx = 0;
            if (mFlagNo == nNetSv::PARTY_SYNC_01) {
                if (mIsMyself) {
                    gmdIdx = 0xd6;
                } else {
                    gmdIdx = 0xd7;
                }
            } else {
                if (mIsMyself) {
                    gmdIdx = 0xd8;
                } else {
                    gmdIdx = 0xd9;
                }
            }
            if (num != 0 && !sQuestManagerExt::getInstance()->isAutoPartyProgress(mQuestScheduleId)) {
                mMemberState.format("%d", num);
                MT_CTSTR questName = sQuestManagerExt::getInstance()->getQuestName(sQuestManagerExt::getInstance()->getQuestId(mQuestScheduleId));
                sQuestManagerExt::getInstance()->addSystemLog(
                    static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), gmdIdx),
                    sQuestManagerExt::getInstance()->getQuestId(mQuestScheduleId),
                    "",
                    mMemberState.ptr(),
                    true,
                    20,
                    false);
            }
        }
        mIsMyself = false;
    }
    mOnMemberNum = syncNum;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySyncAll(mFlagNo);
}

bool cQuestSyncDataManager::checkFlagMyself() {
    if (mFlagNo == nNetSv::PARTY_SYNC_NUM) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(mFlagNo, -1);
}

void cQuestSyncDataManager::clear(bool IsLeaveParty) {
    bool isSend = true;
    if (IsLeaveParty || !static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isGameSessionOnline()) {
        isSend = false;
    }
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.length(); i++) {
        u32 characterId = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec[i]->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId() == characterId) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(nNetSv::PARTY_SYNC_01, sGame::getInstance()->getSelfMemberIndex())) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(nNetSv::PARTY_SYNC_01, characterId, false, isSend);
            }
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(nNetSv::PARTY_SYNC_02, sGame::getInstance()->getSelfMemberIndex())) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(nNetSv::PARTY_SYNC_02, characterId, false, isSend);
            }
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(nNetSv::PARTY_SYNC_01, characterId, false, false);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(nNetSv::PARTY_SYNC_02, characterId, false, false);
        }
    }
}

void cQuestSyncDataManager::reset() {
    mQuestScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
    mProcessNo = 0;
    mBlockNo = 0;
    mFlagNo = nNetSv::PARTY_SYNC_NUM;
}

void cQuestSyncDataManager::onFlagMySelf() {
    if (mFlagNo > 7) {
        return;
    }
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(mFlagNo, sGame::getInstance()->getSelfMemberIndex())) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(mFlagNo, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), true, true);
        mIsMyself = true;
    }
}

void cQuestSyncDataManager::offFlagMySelf() {
    if (mFlagNo > 7) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(mFlagNo, sGame::getInstance()->getSelfMemberIndex())) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(mFlagNo, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), false, true);
    }
}

void cQuestSyncDataManager::offFlagMySelfAll() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(nNetSv::PARTY_SYNC_01, sGame::getInstance()->getSelfMemberIndex())) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(nNetSv::PARTY_SYNC_01, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), false, true);
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(nNetSv::PARTY_SYNC_02, sGame::getInstance()->getSelfMemberIndex())) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsPartySync(nNetSv::PARTY_SYNC_02, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId(), false, true);
    }
}

cQuestSyncDataManager::cQuestSyncDataManager() {
    mQuestScheduleId = nQuest::INVALID_SCHEDULE_ID;
    mProcessNo = 0;
    mBlockNo = 0;
    mOnMemberNum = 0;
    mFlagNo = nNetSv::PARTY_SYNC_NUM;
    mIsMyself = false;
    clear(false);
}

cQuestSyncDataManager::~cQuestSyncDataManager() {
}

void cQuestSyncDataManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mOnMemberNum", &mOnMemberNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuestScheduleId", static_cast<MtObject*>(&mQuestScheduleId), 0u, 0u);
}

const MtDTI& cQuestSyncDataManager::getDTI() const {
    return cQuestSyncDataManager::DTI;
}

