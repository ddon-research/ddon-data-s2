// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cGUIContentsExecutor.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuEntryBoard.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIContentsBoard.h"
#include "uGUIEntryBoard.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIMissionInfo.h"
#include "uGUIMissionResult.h"
#include "uGUINewspaper.h"
#include "uGUIPopEventTop.h"
#include "uGUIPopFilter.h"
#include "uGUIPopRmcQuestInfo.h"
#include "uGUIPopTopSel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGUIContentsExecutor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIContentsExecutor::MyDTI cGUIContentsExecutor::DTI("cGUIContentsExecutor", &::cUIObject::DTI, 352ul, 0u, 0u);

MtObject* cGUIContentsExecutor::MyDTI::newInstance() const {
    return new (16u) cGUIContentsExecutor;
}

void* cGUIContentsExecutor::operator new(size_t sz, u32 align) {
    return cGUIContentsExecutor::getAllocator()->memAlloc(sz, align, cGUIContentsExecutor::DTI.getID());
}

cGUIContentsExecutor::cGUIContentsExecutor(bool isLeader) {
    init(isLeader);
}

cGUIContentsExecutor::~cGUIContentsExecutor() {
    release();
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mIsEntryDepart = false;
    }
    if (sQuestManagerExt::getInstance() == nullptr) {
        return;
    }
    sQuestManagerExt::getInstance()->clearRequestEntryInfoSave();
    sQuestManagerExt::getInstance()->clearEntrySearchFilterSave();
}

void cGUIContentsExecutor::release() {
    if ((sUnit::mpInstance) != nullptr) {
        if (mpUnitTopSel != nullptr) {
            mpUnitTopSel->kill();
            mpUnitTopSel = nullptr;
        }
        if (mpUnitPopEventTop != nullptr) {
            mpUnitPopEventTop->kill();
            mpUnitPopEventTop = nullptr;
        }
        if (mpUnitMissionResult != nullptr) {
            mpUnitMissionResult->kill();
            mpUnitMissionResult = nullptr;
        }
        if (mpUnitContentsBoard != nullptr) {
            mpUnitContentsBoard->kill();
            mpUnitContentsBoard = nullptr;
        }
        if (mpUnitMissionInfo != nullptr) {
            mpUnitMissionInfo->kill();
            mpUnitMissionInfo = nullptr;
        }
        if (mpUnitNewspaper != nullptr) {
            mpUnitNewspaper->kill();
            mpUnitNewspaper = nullptr;
        }
        if (mpUnitPopFilter != nullptr) {
            mpUnitPopFilter->kill();
            mpUnitPopFilter = nullptr;
        }
    }
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    nNet::resetEntryBoardInfo(mBoardInfo);
    if (sArchiveManager::getInstance() != nullptr) {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArc != t0) {
            sArchiveManager::getInstance()->returnTicket(mArc);
            mArc = t0;
        }
    }
}

void cGUIContentsExecutor::createProperty(MtPropertyList& s) {
    this->cUIObject::createProperty(s);
}

void cGUIContentsExecutor::start(u32 openFlag) {
    mOldProc = mProc;
    mProc = PR_INIT;
    mIsInit = true;
    mOpenFlag = openFlag;
    release();
}

void cGUIContentsExecutor::updateUnitPtr() {
    if (mpUnitTopSel != nullptr) {
        if (!mpUnitTopSel->cUnit::isEnable()) {
            mpUnitTopSel = nullptr;
        }
    }
    if (mpUnitPopEventTop != nullptr) {
        if (!mpUnitPopEventTop->isEnable()) {
            mpUnitPopEventTop = nullptr;
        }
    }
    if (mpUnitEntryBoardInfo != nullptr) {
        if (!mpUnitEntryBoardInfo->isEnable()) {
            mpUnitEntryBoardInfo = nullptr;
        }
    }
    if (mpUnitMissionResult != nullptr) {
        if (!mpUnitMissionResult->isEnable()) {
            mpUnitMissionResult = nullptr;
        }
    }
    if (mpUnitContentsBoard != nullptr) {
        if (!mpUnitContentsBoard->isEnable()) {
            mpUnitContentsBoard = nullptr;
        }
    }
    if (mpUnitMissionInfo != nullptr) {
        if (!mpUnitMissionInfo->isEnable()) {
            mpUnitMissionInfo = nullptr;
        }
    }
    if (mpUnitNewspaper != nullptr) {
        if (!mpUnitNewspaper->isEnable()) {
            mpUnitNewspaper = nullptr;
        }
    }
    if (mpUnitPopFilter != nullptr) {
        if (!mpUnitPopFilter->isEnable()) {
            mpUnitPopFilter = nullptr;
        }
    }
}

__attribute__((weak)) void cGUIContentsExecutor::update() {
    DDON_STUB("cGUIContentsExecutor::update")
    /* stub */
}

void cGUIContentsExecutor::checkPreProc() {
    if (checkChangeLeader()) {
        if (mProc == PR_ENTRY_MEMBER || mProc == PR_DEPARTURE_MEMBER || mProc == PR_NEWSPAPER || mProc == PR_SELECT_MEMBER_LIST) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 275), 0, nullptr, nullptr, 0, 0, true);
            setProc(PR_EXIT_CANCEL);
            return;
        }
    }
    if (mProc >= PR_CREATE_SHOP_BOARD && !sQuestManagerExt::getInstance()->isEnableEntryBoard()) {
        setProc(PR_EXIT_CANCEL);
        return;
    }
    if (sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType() == nNetSv::CONTENT_TYPE_CYCLE) {
        if (mNpcId != 0) {
            if (!sQuestManagerExt::getInstance()->isDistEnableEntryBoard(mNpcId)) {
                setProc(PR_EXIT_CANCEL);
                return;
            }
        }
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true) && mProc >= PR_PARTY_INVITATION && mOldProc != PR_ARC) {
            u32 id = sQuestManagerExt::getInstance()->getNowCallEntryBoardScheduleID();
            if (!sQuestManagerExt::getInstance()->isDistributionSituation(nQuest::SCHEDULE_ID(id))) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 431), 0, nullptr, nullptr, 0, 0, true);
                setProc(PR_EXIT_CANCEL);
            }
        }
    }
}

void cGUIContentsExecutor::cycleContentsCallback(u32 ErrorCode) {
    mStatus = mStatus & 0xFFFFFFFEu;
}

const MtDTI& cGUIContentsExecutor::getDTI() const {
    return cGUIContentsExecutor::DTI;
}

