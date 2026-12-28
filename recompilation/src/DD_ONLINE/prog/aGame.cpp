// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "aGame.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "aBase.h"
#include "../../XFramework/cArea.h"
#include "cGUIExtNetMgr.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "sAIPawnNotice.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBazaarManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sCaplinkManager.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sCraftManager.h"
#include "sEnemyManager.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sGeneralPoint.h"
#include "sItemManager.h"
#include "sMarker.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sReward.h"
#include "sScreenShot.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "sTutorialGuide.h"
#include "sWeatherManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline aGame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aGame::MyDTI aGame::DTI("aGame", &::cArea::DTI, 56ul, 0u, 0u);

MtObject* aGame::MyDTI::newInstance() const {
    return new (16u) aGame;
}

aGame::~aGame() {
}

const MtDTI& aGame::getParentType() {
    return aBase::DTI;
}

bool aGame::load() {
    sFlag::getInstance()->setFlagOn_Status(0);
    bool super_load = cArea::load();
    switch (mRno0) {
    case LOAD_R0_INIT: {
        mArcTicket = sArchiveManager::getInstance()->IssueTicket();
        const MT_CHAR* tags[] = {"sound_game_common", "pawn", "camera", "game_common", "collision_common", "em_common", "GUIGame", "npc_common", "tutorial_guide", "om_game_common"};
        for (u32 i = 0; i < 10; ++i) {
            sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(tags[i]));
        }
        sArchiveManager::getInstance()->attestationTicket(mArcTicket);
        mRno0 = LOAD_R0_MOVE;
        break;
    }
    case LOAD_R0_MOVE:
        if (super_load) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                mRno0 = LOAD_R0_EXIT;
            }
        }
        break;
    case LOAD_R0_EXIT:
        mRno &= 0xffffff00;
        return true;
    }
    return false;
}

void aGame::init() {
    sSetManager::getInstance()->init();
    sPlayerManager::getInstance()->init();
    sPlayerManager::getInstance()->initGame();
    sAIPawnTalkMgr::getInstance()->initGame();
    sAIPawnNotice::getInstance()->initGame();
    sAIPawnSys::getInstance()->initGame();
    sEnemyManager::getInstance()->init();
    sControlManager::getInstance()->init();
    sNpcManager::getInstance()->init();
    sOmManager::getInstance()->loadCommonRes();
    sOmManager::getInstance()->init();
    sShlManager::getInstance()->init();
    sSoundManager::getInstance()->init();
    sQuestManagerExt::getInstance()->initGame();
    sTutorialGuide::getInstance()->createResouce();
    sTutorialGuide::getInstance()->registerGuideFromSavedata();
    static_cast<sSoundExt*>(sSound::getInstance())->loadGameCommon();
    sSetManager::getInstance()->loadCmnResource();
    sEventManager::getInstance()->loadCmnResource();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->clearPartyReqInfoAll();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteAllPartyInviteJoinMember();
    sObjCollision::getInstance()->createResource();
    sObjCondition::getInstance()->createResource();
    sEnemyManager::getInstance()->createResource();
    sNpcManager::getInstance()->createResource();
    sNpcManager::getInstance()->createNpcLedgerList();
    sTalkManager::getInstance()->loadCommonResource();
    static_cast<sCameraExt*>(sCamera::getInstance())->init();
    sGame::getInstance()->createAreaInfoResource();
    sQuestManagerExt::getInstance()->resetAreaRelease();
    sShlManager::getInstance()->createShlLimitResource();
    static_cast<sGUIExt*>(sGUI::getInstance())->clearMaintenanceReceivedFlag();
    sGame::getInstance()->loadCommonData();
    sPlayerManager::getInstance()->createPrologueHmStatus();
    sFlag::getInstance()->setFlagOn_SystemFix(0);
    sFlag::getInstance()->setFlagOn_SystemFix(20);
    sGame::getInstance()->LoadPlayerExpTable();
    sCraftManager::getInstance()->getCraftCtrl()->init();
    sCraftManager::getInstance()->loadCommonCraftResource();
    sCraftManager::getInstance()->initCraftRegulate();
    sCraftManager::getInstance()->initCraftIrReductionData();
    sWeatherManager::getInstance()->setSyncGame(true);
    sWeatherManager::getInstance()->clearEventParams();
    sWeatherManager::getInstance()->clearQuestWeatherParams();
    static_cast<sGUIExt*>(sGUI::getInstance())->setUseWindowActive(true);
    sScreenShot::getInstance()->init();
    static_cast<sGUIExt*>(sGUI::getInstance())->bootupChat();
    sChat::getInstance()->init();
    static_cast<sGUIExt*>(sGUI::getInstance())->setChatForbid(false);
    sEventManager::getInstance()->setContinuation(false);
    sMarker::getInstance()->initGame();
    static_cast<sAreaExt*>(sArea::getInstance())->setIsBaseOld(false);
    sFlag::getInstance()->setFlagOff_SystemFix(19);
    sQuestManagerExt::getInstance()->getPRTMgr()->setReturnSession(true, false);
}

void aGame::move() {
    sPlayerManager::getInstance()->move();
    sEnemyManager::getInstance()->move();
    sControlManager::getInstance()->move();
    sNpcManager::getInstance()->move();
    sOmManager::getInstance()->move();
    sShlManager::getInstance()->move();
    sBazaarManager::getInstance()->move();
    sSoundManager::getInstance()->move();
    sEventManager::getInstance()->move();
    sTutorialGuide::getInstance()->move();
    sScreenShot::getInstance()->move();
    sMarker::getInstance()->move();
}

void aGame::final() {
    cArea::final();
    sPlayerManager::getInstance()->reset();
    sAIPawnTalkMgr::getInstance()->reset();
    sAIPawnNotice::getInstance()->reset();
    sAIPawnSys::getInstance()->reset();
    sEnemyManager::getInstance()->reset();
    sControlManager::getInstance()->reset();
    sNpcManager::getInstance()->reset();
    sOmManager::getInstance()->reset();
    sOmManager::getInstance()->releasCommonRes();
    sShlManager::getInstance()->reset();
    sQuestManagerExt::getInstance()->finalGame();
    sGame::getInstance()->releaseAreaInfoResrouce();
    sContextManager::getInstance()->removeAllContext();
    sCaplinkManager::getInstance()->end(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->finishChat();
    static_cast<sGUIExt*>(sGUI::getInstance())->finishGameUI();
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.finalGame();
    static_cast<sGUIExt*>(sGUI::getInstance())->setUseWindowActive(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setNotifiedReward(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteCaplinkIcon();
    static_cast<sGUIExt*>(sGUI::getInstance())->clearJobOrbTreeInfo();
    sSoundManager::getInstance()->final();
    static_cast<sSoundExt*>(sSound::getInstance())->releaseGameCommon();
    sSetManager::getInstance()->clear();
    sSetManager::getInstance()->releaseCmnResource();
    sObjCollision::getInstance()->releaseResource();
    sObjCondition::getInstance()->releaseResource();
    sEnemyManager::getInstance()->releaseResource();
    sNpcManager::getInstance()->releaseResource();
    sNpcManager::getInstance()->releaseNpcLedgerList();
    sTalkManager::getInstance()->finalGame();
    sTalkManager::getInstance()->releaseCommonResource();
    sGeneralPoint::getInstance()->reset();
    sSoundManager::getInstance()->reset();
    sEventManager::getInstance()->reset();
    sEventManager::getInstance()->releaseCmnResource();
    sGame::getInstance()->reset();
    sShlManager::getInstance()->releaseResource();
    sTutorialGuide::getInstance()->finalGame();
    sGame::getInstance()->releaseCommonData();
    sPlayerManager::getInstance()->releasePrologueHmStatus();
    sCraftManager::getInstance()->releaseCommonCraftResource();
    if (mArcTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = sArchiveManager::INVALID_TICKET;
    }
    sFlag::getInstance()->setFlagOff_SystemFix(0);
    sGame::getInstance()->ReleasePlayerExpTable();
    sScreenShot::getInstance()->reset();
    sItemManager::getInstance()->releaseGame();
    sChat::getInstance()->final();
    sMarker::getInstance()->finalGame();
    sReward::getInstance()->reset();
    sContextManager::getInstance()->getContextMyPlayer()->reset();
    sFlag::getInstance()->setFlagOff_SystemFix(19);
    sPlayerManager::getInstance()->resetOnsenFlag();
}

const MtDTI& aGame::getDTI() const {
    return aGame::DTI;
}

