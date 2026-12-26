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

const MtDTI& cQuestSyncDataManager::getDTI() const {
    return cQuestSyncDataManager::DTI;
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

__attribute__((weak)) void cQuestSyncDataManager::offFlagMySelfAll() {
    DDON_STUB("cQuestSyncDataManager::offFlagMySelfAll")
    /* stub */
}

__attribute__((weak)) bool cQuestSyncDataManager::isSuccessSync() {
    DDON_STUB("cQuestSyncDataManager::isSuccessSync")
    return {};
}

bool cQuestSyncDataManager::checkFlagMyself() {
    if (mFlagNo == nNetSv::PARTY_SYNC_NUM) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPartySync(mFlagNo, -1);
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

inline cQuestSyncDataManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSyncDataManager::MyDTI cQuestSyncDataManager::DTI("cQuestSyncDataManager", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cQuestSyncDataManager::MyDTI::newInstance() const {
    return new (16u) cQuestSyncDataManager;
}

