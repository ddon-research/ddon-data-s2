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

const MtDTI& aGame::getDTI() const {
    return aGame::DTI;
}

aGame::~aGame() {
}

bool aGame::load() {
    // Approximate from the ELF
    sFlag::getInstance()->setFlag(6u, 0u, true, true, false);
    bool t0 = this->cArea::load();
    if (static_cast<unsigned char>(this->cArea::mRno) != 2) {
        if (static_cast<unsigned char>(this->cArea::mRno) == 1) {
            if (t0) {
                if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                    this->cArea::mRno0 = 2;
                }
            }
        } else {
            if (static_cast<unsigned char>(this->cArea::mRno) == 0) {
                TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
                mArcTicket = t1;
                sArchiveManager* t2 = sArchiveManager::getInstance();
                t2->addTagEx(t1, rArchiveListArray::convTagId("sound_game_common"));
                sArchiveManager* t3 = sArchiveManager::getInstance();
                TICKET t4 = mArcTicket;
                t3->addTagEx(t4, rArchiveListArray::convTagId("pawn"));
                sArchiveManager* t5 = sArchiveManager::getInstance();
                TICKET t6 = mArcTicket;
                t5->addTagEx(t6, rArchiveListArray::convTagId("camera"));
                sArchiveManager* t7 = sArchiveManager::getInstance();
                TICKET t8 = mArcTicket;
                t7->addTagEx(t8, rArchiveListArray::convTagId("game_common"));
                sArchiveManager* t9 = sArchiveManager::getInstance();
                TICKET t10 = mArcTicket;
                t9->addTagEx(t10, rArchiveListArray::convTagId("collision_common"));
                sArchiveManager* t11 = sArchiveManager::getInstance();
                TICKET t12 = mArcTicket;
                t11->addTagEx(t12, rArchiveListArray::convTagId("em_common"));
                sArchiveManager* t13 = sArchiveManager::getInstance();
                TICKET t14 = mArcTicket;
                t13->addTagEx(t14, rArchiveListArray::convTagId("GUIGame"));
                sArchiveManager* t15 = sArchiveManager::getInstance();
                TICKET t16 = mArcTicket;
                t15->addTagEx(t16, rArchiveListArray::convTagId("npc_common"));
                sArchiveManager* t17 = sArchiveManager::getInstance();
                TICKET t18 = mArcTicket;
                t17->addTagEx(t18, rArchiveListArray::convTagId("tutorial_guide"));
                sArchiveManager* t19 = sArchiveManager::getInstance();
                TICKET t20 = mArcTicket;
                t19->addTagEx(t20, rArchiveListArray::convTagId("om_game_common"));
                sArchiveManager::getInstance()->attestationTicket(mArcTicket);
                this->cArea::mRno0 = 1;
                return false;
            }
        }
        return false;
    } else {
        this->cArea::mRno = this->cArea::mRno & 0xFFFFFF00u;
        return true;
    }
}

__attribute__((weak)) void aGame::init() {
    DDON_STUB("aGame::init")
    /* stub */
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

const MtDTI& aGame::getParentType() {
    return aBase::DTI;
}

inline aGame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aGame::MyDTI aGame::DTI("aGame", &::cArea::DTI, 56ul, 0u, 0u);

MtObject* aGame::MyDTI::newInstance() const {
    return new (16u) aGame;
}

