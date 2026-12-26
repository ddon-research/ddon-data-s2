// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cMenuBase.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/PacketData/Enemy.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/JobMaster.h"
#include "Protocol/PacketData/Mail.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Party.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/PacketData/QuickParty.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Server.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "Protocol/PacketData/SupportPoint.h"
#include "aMenu.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cCraftRecipe.h"
#include "cCraftSkill.h"
#include "cCursor.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cKeyCustom.h"
#include "cMenuBaseClan.h"
#include "cMenuEntryBoard.h"
#include "cMenuSupport.h"
#include "cNetBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cQuestManagerBase.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpTalk.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nGUIKeyConfig.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nMenu.h"
#include "nMenuKeyConfig.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rAreaMasterSpotData.h"
#include "rCraftCapPass.h"
#include "rCraftRecipe.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rKeyConfigTextTable.h"
#include "../../XFramework/rSoundRequest.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBazaarManager.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sCraftManager.h"
#include "sDialogBase.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "sReward.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sSoundManager.h"
#include "sTalkManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#include "uGUIAreaMaster.h"
#include "uGUIArisenCard.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"
#include "uGUIBazaar.h"
#include "uGUIBoughtBox.h"
#include "uGUIBoxGachaInfo.h"
#include "uGUICharacter.h"
#include "uGUICharacterEditPopCard.h"
#include "uGUIClanSearch.h"
#include "uGUICommunityList.h"
#include "uGUICraft.h"
#include "uGUIDialogTextBox.h"
#include "uGUIEntryBoardSearch.h"
#include "uGUIFreeGroupChat.h"
#include "uGUIGPShop.h"
#include "uGUIGPShopDialog.h"
#include "uGUIGachaAnnounce.h"
#include "uGUIItemBaggageEx.h"
#include "uGUIKeyConfig.h"
#include "uGUIMail.h"
#include "uGUIMailCreate.h"
#include "uGUIMailDetail.h"
#include "uGUIMenuAreaInfo.h"
#include "uGUINewspaper.h"
#include "uGUIOption.h"
#include "uGUIPartyList.h"
#include "uGUIPawnReview.h"
#include "uGUIPawnReviewEdit.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopFilter.h"
#include "uGUIPopPartyList.h"
#include "uGUIPopPartyMember.h"
#include "uGUIPopPawnList.h"
#include "uGUIPopPawnPoint.h"
#include "uGUIPopPlayerSearch.h"
#include "uGUIPopProfile.h"
#include "uGUIPopRimStone.h"
#include "uGUIPopTopSel.h"
#include "uGUIRankUp.h"
#include "uGUIRetry.h"
#include "uGUIRimStone.h"
#include "uGUIServerSelect.h"
#include "uGUISystemMsg.h"
#include "uGUIWarehouseSelect.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nNet {
static const u32 RECOMMEND_ROLE_LIST_4[3] = {
    2,
    1,
    1,
};
}

static const u32 tblErrMsg[99] = {
    184,
    145,
    146,
    147,
    148,
    149,
    285,
    286,
    227,
    150,
    151,
    152,
    153,
    154,
    374,
    254,
    155,
    156,
    157,
    492,
    158,
    159,
    160,
    161,
    162,
    163,
    164,
    252,
    253,
    287,
    288,
    350,
    227,
    165,
    255,
    166,
    167,
    168,
    169,
    211,
    470,
    170,
    171,
    254,
    227,
    227,
    254,
    172,
    173,
    422,
    174,
    466,
    175,
    176,
    445,
    177,
    445,
    255,
    254,
    178,
    348,
    254,
    254,
    179,
    347,
    180,
    181,
    182,
    183,
    227,
    499,
    147,
    289,
    290,
    151,
    351,
    392,
    227,
    227,
    142,
    227,
    254,
    281,
    348,
    422,
    227,
    504,
    438,
    437,
    436,
    471,
    450,
    449,
    451,
    481,
    493,
    488,
    489,
    494,
};

const MtDTI& cMenuActiveList::getDTI() const {
    return cMenuActiveList::DTI;
}

__attribute__((weak)) void cMenuActiveList::initActiveList(uGUIBase* pRefGUI, s32 type, nCharacterData::stCharacterName* pDstName, u32* pCharacterId, CommunityCharacterBaseInfoVec* pExcludeList) {
    DDON_STUB("cMenuActiveList::initActiveList")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuActiveList::moveActiveList() {
    DDON_STUB("cMenuActiveList::moveActiveList")
    return {};
}

void cMenuActiveList::exitMenu() {
    cMenuActiveList::getAllocator()->memFree(static_cast<void*>(mpSortList));
    cMenuActiveList::getAllocator()->memFree(static_cast<void*>(mpSortCharId));
    cMenuActiveList::getAllocator()->memFree(static_cast<void*>(mpListType));
    cMenuActiveList::getAllocator()->memFree(static_cast<void*>(mpMenuList));
    cMenuActiveList::getAllocator()->memFree(static_cast<void*>(mpMenuParts));
    mpMenuParts = nullptr;
    mpMenuList = nullptr;
    mpListType = nullptr;
    mpSortCharId = nullptr;
    mpSortList = nullptr;
    this->cMenuBase::exitMenu();
}

__attribute__((weak)) void cMenuActiveList::createSortList(bool clearOnly) {
    DDON_STUB("cMenuActiveList::createSortList")
    /* stub */
}

__attribute__((weak)) void cMenuActiveList::updateSortList() {
    DDON_STUB("cMenuActiveList::updateSortList")
    /* stub */
}

MtObject* cMenuActiveList::MyDTI::newInstance() const {
    return new (16u) cMenuActiveList;
}

const MtDTI& cMenuApplyFriend::getDTI() const {
    return cMenuApplyFriend::DTI;
}

void cMenuApplyFriend::initApplyFriend(u32 charId, MtString& friendFirstName, MtString& friendLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mCharacterId = charId;
    mFriendFirstName = friendFirstName;
    mFriendLastName = friendLastName;
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuApplyFriend::moveApplyFriend() {
    DDON_STUB("cMenuApplyFriend::moveApplyFriend")
    return {};
}

void cMenuApplyFriend::exitMenu() {
    if (mFriendFirstName.value != nullptr) {
        if ("" != mFriendFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mFriendFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mFriendFirstName.value));
            }
            mFriendFirstName.value = nullptr;
        }
    }
    if (mFriendLastName.value != nullptr) {
        if ("" != mFriendLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mFriendLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mFriendLastName.value));
            }
            mFriendLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuApplyFriend::MyDTI::newInstance() const {
    return new (16u) cMenuApplyFriend;
}

const MtDTI& cMenuApproveFriend::getDTI() const {
    return cMenuApproveFriend::DTI;
}

void cMenuApproveFriend::initApproveFriend(u32 type, u32 reqId, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mType = type;
    mReqId = reqId;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuApproveFriend::moveApproveFriend() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case MOVE_APPROVE_FRIEND_RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            s32 msgNo;
            if (mType == APPROVE_FRIEND_TYPE_ALLOW) {
                msgNo = 42;
            } else {
                msgNo = 45;
            }
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), msgNo), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            if (mType == APPROVE_FRIEND_TYPE_ALLOW) {
                setDialogDecideSE(313, nullptr);
            } else {
                setDialogDecideSE(314, nullptr);
            }
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                if (mType == APPROVE_FRIEND_TYPE_ALLOW) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->approveFriend(mReqId, true);
                } else {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->approveFriend(mReqId, false);
                }
                getDialogFlow()->setComWait(cNetGameServer::COM_APPROVE_FRIEND);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            s32 msgNo;
            if (mType == APPROVE_FRIEND_TYPE_ALLOW) {
                msgNo = 43;
            } else {
                msgNo = 46;
            }
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), msgNo), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            if (mType == APPROVE_FRIEND_TYPE_ALLOW) {
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 12), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, charName.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            } else {
                sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 13), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, charName.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            }
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuApproveFriend::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuApproveFriend::MyDTI::newInstance() const {
    return new (16u) cMenuApproveFriend;
}

const MtDTI& cMenuAreaMaster::getDTI() const {
    return cMenuAreaMaster::DTI;
}

cMenuAreaMaster::cMenuAreaMaster() {
    mArcTicket = sArchiveManager::INVALID_TICKET;
    mSuppliesTalkMsgNo = -1;
}

cMenuAreaMaster::~cMenuAreaMaster() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArcTicket);
    mArcTicket = t0;
}

void cMenuAreaMaster::initAreaMaster() {
    initMenu();
    mMenuRno[0] = 0;
    mMenuCursor[0] = 0;
    mSuppliesTalkMsgNo = -1;
    TICKET t0 = mArcTicket;
    if (t0 != (sArchiveManager::INVALID_TICKET)) {
        return;
    }
    TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
    if (t0 == (mArcTicket = t1)) {
        return;
    }
    sArchiveManager* t2 = sArchiveManager::getInstance();
    t2->addTagEx(t1, rArchiveListArray::convTagId("uGUIAreaMaster"));
    sArchiveManager::getInstance()->attestationTicket(mArcTicket);
}

nMenu::MENU_RET cMenuAreaMaster::moveAreaMaster() {
    moveMenu();
    cCursor cursor;
    nMenu::MENU_PARTS areaMasterParts[4];
    for (u32 i = 0; i < 4; i++) {
        areaMasterParts[i].attr = 0;
        areaMasterParts[i].param = 0;
    }
    const s32 baseRno_old = mMenuRno[0];
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
        case 0:
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                    sMenu::getInstance()->getMenuAreaMasterRankUp()->initAreaMasterRankUp();
                    baseRno = 2;
                } else {
                    sGUIExt* gui = static_cast<sGUIExt*>(sGUI::getInstance());
                    gui->requestAnnounce(gui->getMsgFromIdxInfo(gui->getMsgCommonDialog(), 312), 1, nullptr, nullptr, 0, 0, true);
                    baseRno = 1;
                }
            }
            break;
        case 1:
            if (isUseGUI()) {
                if (mpGUIMenu != nullptr && mpGUIMenu->getResult() != uGUIBase::RESULT_EXIT) {
                    mSuppliesTalkMsgNo = static_cast<uGUIAreaMaster*>(mpGUIMenu)->getSuppliesTalkNo();
                    if (mSuppliesTalkMsgNo >= 0) {
                        static_cast<uGUIAreaMaster*>(mpGUIMenu)->resetSuppliesTalkNo();
                    }
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
                    return nMenu::MENU_RET_EXIT;
                }
            } else {
                cursor.setupY(0, 3, true, false, true, true);
                cursor.updateY(mMenuCursor[0]);
                if (isCancel(5)) {
                    return nMenu::MENU_RET_EXIT;
                }
                if (isDecide()) {
                    if (!sMenu::getInstance()->isMaskMenu(areaMasterParts, mMenuCursor[0])) {
                        switch (mMenuCursor[0]) {
                            case 0:
                                baseRno = 3;
                                sMenu::getInstance()->getMenuAreaMasterQuestInfo()->initAreaMasterQuestInfo();
                                break;
                            case 1:
                                baseRno = 4;
                                sMenu::getInstance()->getMenuAreaMasterSpotInfo()->initAreaMasterSpotInfo();
                                break;
                            case 2:
                                baseRno = 5;
                                sMenu::getInstance()->getMenuAreaMasterHistory()->initAreaMasterHistory();
                                break;
                            case 3:
                                baseRno = 6;
                                sMenu::getInstance()->getMenuAreaMasterSupplies()->initAreaMasterSupplies();
                                break;
                        }
                    }
                }
            }
            break;
        case 2:
            switch (sMenu::getInstance()->getMenuAreaMasterRankUp()->moveAreaMasterRankUp()) {
                case nMenu::MENU_RET_CANCEL:
                    baseRno = 1;
                    break;
                case nMenu::MENU_RET_EXIT:
                    baseRno = 1;
                    break;
            }
            break;
        case 3:
            switch (sMenu::getInstance()->getMenuAreaMasterQuestInfo()->moveAreaMasterQuestInfo()) {
                case nMenu::MENU_RET_CANCEL:
                    baseRno = 1;
                    break;
                case nMenu::MENU_RET_EXIT:
                    baseRno = 1;
                    break;
            }
            break;
        case 4:
            switch (sMenu::getInstance()->getMenuAreaMasterSpotInfo()->moveAreaMasterSpotInfo()) {
                case nMenu::MENU_RET_CANCEL:
                    baseRno = 1;
                    break;
                case nMenu::MENU_RET_EXIT:
                    baseRno = 1;
                    break;
            }
            break;
        case 5:
            switch (sMenu::getInstance()->getMenuAreaMasterHistory()->moveAreaMasterHistory()) {
                case nMenu::MENU_RET_CANCEL:
                    baseRno = 1;
                    break;
                case nMenu::MENU_RET_EXIT:
                    baseRno = 1;
                    break;
            }
            break;
        case 6:
            switch (sMenu::getInstance()->getMenuAreaMasterSupplies()->moveAreaMasterSupplies()) {
                case nMenu::MENU_RET_CANCEL:
                    baseRno = 1;
                    break;
                case nMenu::MENU_RET_EXIT:
                    baseRno = 1;
                    break;
            }
            break;
    }
    if (!isUseGUI()) {
        if (baseRno == 1 && baseRno_old != 1) {
            static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::AREA_MASTER, sGUIExt::SHOPTITLE_TYPE::GOLD);
            mpGUIMenu = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(&uGUIAreaMaster::DTI);
            if (mpGUIMenu != nullptr) {
                mUseGUIMenu = true;
            }
        }
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuAreaMaster::exitMenu() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = t0;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuAreaMaster::MyDTI::newInstance() const {
    return new (16u) cMenuAreaMaster;
}

const MtDTI& cMenuAreaMasterHistory::getDTI() const {
    return cMenuAreaMasterHistory::DTI;
}

nMenu::MENU_RET cMenuAreaMasterHistory::moveAreaMasterHistory() {
    moveMenu();
    cCursor cursor;
    nMenu::MENU_PARTS areaMasterHistoryParts[AREA_MASTER_HISTORY_MAX] = {};
    for (u32 i = 0; i < AREA_MASTER_HISTORY_MAX; ++i) {
        areaMasterHistoryParts[i].attr = 0;
    }
    s32& baseRno = mMenuRno[AREA_MASTER_HISTORY_RNO_BASE];
    switch (baseRno) {
    case MOVE_AREA_MASTER_HISTORY_RNO_INIT:
        baseRno = MOVE_AREA_MASTER_HISTORY_RNO_MENU;
    case MOVE_AREA_MASTER_HISTORY_RNO_MENU:
        cursor.setupY(0, AREA_MASTER_HISTORY_MAX - 1, true, false, true, true);
        cursor.updateY(mMenuCursor[AREA_MASTER_HISTORY_CURSOR_SELECT]);
        if (isCancel(5u)) {
            return nMenu::MENU_RET_EXIT;
        }
        if (isDecide() && !sMenu::getInstance()->isMaskMenu(
                areaMasterHistoryParts, mMenuCursor[AREA_MASTER_HISTORY_CURSOR_SELECT])) {
            if (mMenuCursor[AREA_MASTER_HISTORY_CURSOR_SELECT] == AREA_MASTER_HISTORY_RETURN) {
                return nMenu::MENU_RET_CANCEL;
            }
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuAreaMasterHistory::MyDTI::newInstance() const {
    return new (16u) cMenuAreaMasterHistory;
}

const MtDTI& cMenuAreaMasterQuestInfo::getDTI() const {
    return cMenuAreaMasterQuestInfo::DTI;
}

nMenu::MENU_RET cMenuAreaMasterQuestInfo::moveAreaMasterQuestInfo() {
    moveMenu();
    cCursor cursor;
    nMenu::MENU_PARTS areaMasterQuestInfoParts[1] = {};
    for (u32 i = 0; i < 1; i++) {
        areaMasterQuestInfoParts[i].attr = 0;
    }
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0:
        baseRno = 1;
    case 1:
        cursor.setupY(0, 0, true, false, true, true);
        cursor.updateY(mMenuCursor[0]);
        if (isCancel(5)) {
            return nMenu::MENU_RET_EXIT;
        }
        if (isDecide()) {
            if (!sMenu::getInstance()->isMaskMenu(areaMasterQuestInfoParts, mMenuCursor[0])) {
                if (mMenuCursor[0] == 0) {
                    return nMenu::MENU_RET_CANCEL;
                }
            }
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuAreaMasterQuestInfo::MyDTI::newInstance() const {
    return new (16u) cMenuAreaMasterQuestInfo;
}

const MtDTI& cMenuAreaMasterRankUp::getDTI() const {
    return cMenuAreaMasterRankUp::DTI;
}

cMenuAreaMasterRankUp::cMenuAreaMasterRankUp() {
    mRank = 0;
    mRequestMessage = -1;
    mpGUIRankUp = nullptr;
}

cMenuAreaMasterRankUp::~cMenuAreaMasterRankUp() {
    if (mpGUIRankUp == nullptr) {
        return;
    }
    mpGUIRankUp->kill();
    mpGUIRankUp = nullptr;
}

__attribute__((weak)) nMenu::MENU_RET cMenuAreaMasterRankUp::moveAreaMasterRankUp() {
    DDON_STUB("cMenuAreaMasterRankUp::moveAreaMasterRankUp")
    return {};
}

void cMenuAreaMasterRankUp::updatePtr() {
    cMenuBase::updatePtr();
    if (mpGUIRankUp != nullptr) {
        if (!mpGUIRankUp->isEnable()) {
            mpGUIRankUp = nullptr;
        }
    }
}

void cMenuAreaMasterRankUp::exitMenu() {
    if (mpGUIRankUp != nullptr) {
        mpGUIRankUp->kill();
        mpGUIRankUp = nullptr;
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuAreaMasterRankUp::MyDTI::newInstance() const {
    return new (16u) cMenuAreaMasterRankUp;
}

const MtDTI& cMenuAreaMasterSpotInfo::getDTI() const {
    return cMenuAreaMasterSpotInfo::DTI;
}

nMenu::MENU_RET cMenuAreaMasterSpotInfo::moveAreaMasterSpotInfo() {
    moveMenu();
    cCursor cursor;
    nMenu::MENU_PARTS areaMasterSpotInfoParts[1] = {};
    for (u32 i = 0; i < 1; i++) {
        areaMasterSpotInfoParts[i].attr = 0;
    }
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0:
        baseRno = 1;
    case 1:
        cursor.setupY(0, 0, true, false, true, true);
        cursor.updateY(mMenuCursor[0]);
        if (isCancel(5)) {
            return nMenu::MENU_RET_EXIT;
        }
        if (isDecide()) {
            if (!sMenu::getInstance()->isMaskMenu(areaMasterSpotInfoParts, mMenuCursor[0])) {
                if (mMenuCursor[0] == 0) {
                    return nMenu::MENU_RET_CANCEL;
                }
            }
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuAreaMasterSpotInfo::MyDTI::newInstance() const {
    return new (16u) cMenuAreaMasterSpotInfo;
}

const MtDTI& cMenuAreaMasterSupplies::getDTI() const {
    return cMenuAreaMasterSupplies::DTI;
}

nMenu::MENU_RET cMenuAreaMasterSupplies::moveAreaMasterSupplies() {
    moveMenu();
    cCursor cursor;
    nMenu::MENU_PARTS areaMasterSuppliesParts[AREA_MASTER_SUPPLIES_MAX] = {};
    for (u32 i = 0; i < AREA_MASTER_SUPPLIES_MAX; ++i) {
        areaMasterSuppliesParts[i].attr = 0;
    }
    s32& baseRno = mMenuRno[AREA_MASTER_SUPPLIES_RNO_BASE];
    switch (baseRno) {
    case MOVE_AREA_MASTER_SUPPLIES_RNO_INIT:
        baseRno = MOVE_AREA_MASTER_SUPPLIES_RNO_MENU;
    case MOVE_AREA_MASTER_SUPPLIES_RNO_MENU:
        cursor.setupY(0, AREA_MASTER_SUPPLIES_MAX - 1, true, false, true, true);
        cursor.updateY(mMenuCursor[AREA_MASTER_SUPPLIES_CURSOR_SELECT]);
        if (isCancel(5u)) {
            return nMenu::MENU_RET_EXIT;
        }
        if (isDecide() && !sMenu::getInstance()->isMaskMenu(
                areaMasterSuppliesParts, mMenuCursor[AREA_MASTER_SUPPLIES_CURSOR_SELECT])) {
            if (mMenuCursor[AREA_MASTER_SUPPLIES_CURSOR_SELECT] == AREA_MASTER_SUPPLIES_RETURN) {
                return nMenu::MENU_RET_CANCEL;
            }
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuAreaMasterSupplies::MyDTI::newInstance() const {
    return new (16u) cMenuAreaMasterSupplies;
}

const MtDTI& cMenuBaggageMenu::getDTI() const {
    return cMenuBaggageMenu::DTI;
}

void cMenuBaggageMenu::initBaggageMenu() {
    initMenu();
    mMenuRno[BAGGAGE_RNO_BASE] = RNO_INIT;
    mpGUIGPShop = nullptr;
    mpGUIItemBaggage = nullptr;
    mLeftStorage = nItem::STORAGE_TYPE_BAGGAGE_FREE;
    mRightStorage = nItem::STORAGE_TYPE_BAG_USE;
    setupSupportMenu(BAGGAGE_MAX, false, true);
    const u32 menu_1_tbl[2] = { 5, 6 };
    for (u32 i = 0; i < 2; ++i) {
        addMenuList(menu_1_tbl[i]);
    }
    uGUIPopTopSel* const pGUI = new (16u) uGUIPopTopSel(false, 0);
    if (pGUI != nullptr) {
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(pGUI) + 0xa94) = uGUIPopTopSel::MODE_BAGGAGE;
        static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(pGUI);
        mpGUIMenu = pGUI;
        mUseGUIMenu = true;
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::DEPOSITBOX, sGUIExt::SHOPTITLE_TYPE::GOLD);
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuBaggageMenu::moveBaggageMenu() {
    DDON_STUB("cMenuBaggageMenu::moveBaggageMenu")
    return {};
}

void cMenuBaggageMenu::exitMenu() {
    if (mUseGUIMenu) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuBaggageMenu::MyDTI::newInstance() const {
    return new (16u) cMenuBaggageMenu;
}

cMenuGetItemBaggageListToServer::~cMenuGetItemBaggageListToServer() {
    if (mStorageList.mLength != 0) {
        u32 v0_0 = mStorageList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mStorageList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mStorageList.mpArray[i0_3];
                v1_0 = mStorageList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStorageList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStorageList.mpArray));
    }
    mStorageList.mpArray = nullptr;
    mStorageList.mBufsiz = 0;
    mStorageList.mLength = 0;
}

cMenuGetItemListToServer::~cMenuGetItemListToServer() {
    if (mStorageList.mLength != 0) {
        u32 v0_0 = mStorageList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mStorageList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mStorageList.mpArray[i0_3];
                v1_0 = mStorageList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStorageList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStorageList.mpArray));
    }
    mStorageList.mpArray = nullptr;
    mStorageList.mBufsiz = 0;
    mStorageList.mLength = 0;
}

cMenuKeyConfig::~cMenuKeyConfig() {
}

cMenuKeyJobLink::~cMenuKeyJobLink() {
}

cMenuPawnPoint::~cMenuPawnPoint() {
    if (mUseSupportPointVec.mLength != 0) {
        u32 v0_0 = mUseSupportPointVec.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mUseSupportPointVec.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mUseSupportPointVec.mpArray[i0_3];
                v1_0 = mUseSupportPointVec.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mUseSupportPointVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUseSupportPointVec.mpArray));
    }
    mUseSupportPointVec.mpArray = nullptr;
    mUseSupportPointVec.mBufsiz = 0;
    mUseSupportPointVec.mLength = 0;
}

cMenuSubMenu::~cMenuSubMenu() {
    // Approximate from the ELF
}

const MtDTI& cMenuBase::getDTI() const {
    return cMenuBase::DTI;
}

cMenuBase::cMenuBase() {
    mNowMoveFlag = false;
    mIsUpdateButton = false;
    mIsUpdateCursor = false;
    mIsUpdateTab = false;
    mMenuCursor[6] = 0;
    mMenuCursor[4] = 0;
    mMenuCursor[5] = 0;
    mMenuCursor[2] = 0;
    mMenuCursor[3] = 0;
    mMenuCursor[0] = 0;
    mMenuCursor[1] = 0;
    mMenuRno[4] = 0;
    mMenuRno[5] = 0;
    mMenuRno[2] = 0;
    mMenuRno[3] = 0;
    mMenuRno[0] = 0;
    mMenuRno[1] = 0;
    mpMenuParts = nullptr;
    mpMenuList = nullptr;
    mUseGUIMenu = false;
    mpGUISystemMsg = nullptr;
    mpRefGUI = nullptr;
    mpGUIMenu = nullptr;
    mMenuSupportList.mAutoDelete = true;
}

cMenuBase::~cMenuBase() {
    if (mMenuSupportList.mLength != 0) {
        u32 v0_0 = mMenuSupportList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMenuSupportList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMenuSupportList.mpArray[i0_3];
                v1_0 = mMenuSupportList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMenuSupportList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMenuSupportList.mpArray));
    }
    mMenuSupportList.mpArray = nullptr;
    mMenuSupportList.mBufsiz = 0;
    mMenuSupportList.mLength = 0;
    if (mpGUIMenu != nullptr) {
        mpGUIMenu->kill();
        mpGUIMenu = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
}

MtUI* cMenuBase::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cMenuBase::createProperty(MtPropertyList& s) {
}

void cMenuBase::updatePtr() {
    if (mpGUIMenu != nullptr) {
        if (!mpGUIMenu->isEnable()) {
            mpGUIMenu = nullptr;
        }
    }
    if (mpRefGUI != nullptr) {
        if (!mpRefGUI->isEnable()) {
            mpRefGUI = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mMenuSupportList.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        static_cast<cMenuSupport*>(mMenuSupportList.getBuffer()[static_cast<int>(i)])->updatePtr();
        i += 1u;
    } while (i < mMenuSupportList.mLength);
}

bool cMenuBase::isMove() {
    return sMenu::getInstance()->checkMoveMenu(this, false);
}

bool cMenuBase::isUpdateCursor() {
    if (sMenu::getInstance()->checkMoveMenu(this, false) && !mBusyFlag) {
        return mIsUpdateCursor;
    }
    return false;
}

bool cMenuBase::isUpdateTab() {
    if (sMenu::getInstance()->checkMoveMenu(this, false) && !mBusyFlag) {
        return mIsUpdateTab;
    }
    return false;
}

bool cMenuBase::isUpdateButton() {
    if (sMenu::getInstance()->checkMoveMenu(this, false) && !mBusyFlag) {
        return mIsUpdateButton;
    }
    return false;
}

s32 cMenuBase::getConvertCursorIdx(s32 idx) {
    if (mpMenuList != nullptr) {
        for (u32 i = 0; i < getMenuNum(); i++) {
            if (getMenuId(i) == idx) {
                return i;
            }
        }
    }
    return 0;
}

const nMenu::MENU_PARTS& cMenuBase::getMenuParts(s32 index) {
    const nMenu::MENU_PARTS* v3_0;
    if (!sMenu::getInstance()->checkMoveMenu(this, false)) {
        v3_0 = &sMenu::mDefMenuParts;
    } else {
        cMenuSupportMenu* v0_0;
        unsigned int v1_8;
        if (index > -1) {
            v1_8 = index;
            goto region_f0272;
        } else {
            if (mpList != nullptr) {
                v0_0 = mpList;
            } else {
                if (mpMenu == nullptr) {
                    v1_8 = 0;
                    goto region_f0272;
                } else {
                    v0_0 = mpMenu;
                }
            }
        }
        v1_8 = v0_0->getCursor();
        region_f0272:;
        if (mpMenu != nullptr) {
            return mpMenu->getMenuParts(static_cast<s32>(v1_8));
        }
        if (mpMenuParts == nullptr) {
            v3_0 = &sMenu::mDefMenuParts;
        } else {
            v3_0 = &mpMenuParts[static_cast<int>(v1_8)];
        }
    }
    return *v3_0;
}

bool cMenuBase::isEnableMenu(s32 menuId) {
    if (mpMenu != nullptr) {
        menuId = getIndexFromMenuId(menuId);
    }
    const nMenu::MENU_PARTS& parts = getMenuParts(menuId);
    return !sMenu::getInstance()->isMaskMenu(parts);
}

u32 cMenuBase::getNextBasePointerPrio() {
    if (mCustomBasePrio != 0xFFFFFFFF) {
        return mCustomBasePrio;
    }
    uGUIBase* pGUI = mpGUIMenu;
    if (pGUI == nullptr) {
        pGUI = mpRefGUI;
        if (pGUI == nullptr) {
            return 9;
        }
    }
    return pGUI->mBasePointerPrio - pGUI->mPointerPrioRange;
}

bool cMenuBase::isCancel(u32 cancelSe) {
    bool ret;
    mIsUpdateButton = true;
    if (isUseGUI() && getGUI() != nullptr) {
        ret = getGUI()->isSMENUcancel();
    } else {
        ret = sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_UI_CANCEL, 0) != 0;
    }
    if (ret && cancelSe != 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(cancelSe);
    }
    return ret;
}

bool cMenuBase::isDecide() {
    mIsUpdateButton = true;
    uGUIBase* v0_0 = mpGUIMenu;
    if (v0_0 == nullptr) {
        if (mpRefGUI == nullptr) {
            return sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_DECIDE, nKeyCustom::GET_TRG, nKeyCustom::MODE_SYSTEM, 0u) != 0;
        }
    }
    if (!mUseGUIMenu) {
        return sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_DECIDE, nKeyCustom::GET_TRG, nKeyCustom::MODE_SYSTEM, 0u) != 0;
    }
    uGUIBase* v2_0;
    if (v0_0 == nullptr) {
        if (getGUI() == nullptr) {
            return sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_DECIDE, nKeyCustom::GET_TRG, nKeyCustom::MODE_SYSTEM, 0u) != 0;
        } else {
            v2_0 = getGUI();
        }
    } else {
        v2_0 = v0_0;
    }
    return v2_0->isSMENUdecide();
}

bool cMenuBase::isDecideIndex(s32 partsIndex, u32 decideSe, u32 notSelectSe) {
    if (isDecide()) {
        const nMenu::MENU_PARTS& parts = getMenuParts(partsIndex);
        if (!sMenu::getInstance()->isMaskMenu(parts)) {
            if (decideSe != 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(decideSe);
            }
            return true;
        } else if (notSelectSe != 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(notSelectSe);
        }
    }
    return false;
}

__attribute__((weak)) bool cMenuBase::isTrgCheck(sPadExt::PAD_BTN_TYPE button, u32 useSe, u32 pad_id) {
    DDON_STUB("cMenuBase::isTrgCheck")
    return {};
}

bool cMenuBase::isOnCheck(sPadExt::PAD_BTN_TYPE button, u32 pad_id) {
    if (mpGUIMenu == nullptr) {
        if (mpRefGUI != nullptr) {
            if (mUseGUIMenu) {
                return false;
            }
        }
    } else {
        if (mUseGUIMenu) {
            return false;
        }
    }
    return static_cast<sPadExt*>(sPad::getInstance())->isOnCheck(button, pad_id);
}

bool cMenuBase::reqDialog(nGUIExt::REQ_DIALOG_TYPE dialogType, MT_CTSTR mainMsg, s32 defPos, MT_CTSTR choice1, MT_CTSTR choice2, MT_CTSTR choice3, MT_CTSTR choice4) {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    mpGUISystemMsg = cGUIUtility::reqDialog(dialogType, mainMsg, defPos, choice1, choice2, choice3, choice4, static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPrio(), 0);
        return true;
    }
    return false;
}

s32 cMenuBase::updateCursorX(cCursor& cursorClass, s32& cursor, s32 orderId) {
    mIsUpdateCursor = true;
    uGUIBase* v0_0 = mpGUIMenu;
    if (v0_0 == nullptr) {
        if (mpRefGUI == nullptr) {
            return cursorClass.updateX(cursor);
        }
    }
    if (!mUseGUIMenu) {
        return cursorClass.updateX(cursor);
    } else {
        s32 old = cursor;
        uGUIBase* v1_1;
        s32 v3_0;
        if (v0_0 != nullptr) {
            v1_1 = v0_0;
        } else {
            if (getGUI() == nullptr) {
                v3_0 = old;
                return v3_0 - old;
            }
            v1_1 = getGUI();
        }
        s32 v2_0;
        if (orderId != -1) {
            v2_0 = v1_1->getSMenuCursorXOrder(orderId);
        } else {
            v2_0 = v1_1->getSMenuCursorX();
        }
        if ((uGUIBase::DISABLE_IDX) == v2_0) {
            v3_0 = cursor;
        } else {
            cursor = v2_0;
            v3_0 = v2_0;
        }
        return v3_0 - old;
    }
}

s32 cMenuBase::updateCursorY(cCursor& cursorClass, s32& cursor, s32 orderId) {
    mIsUpdateCursor = true;
    uGUIBase* v0_0 = mpGUIMenu;
    if (v0_0 == nullptr) {
        if (mpRefGUI == nullptr) {
            return cursorClass.updateY(cursor);
        }
    }
    if (!mUseGUIMenu) {
        return cursorClass.updateY(cursor);
    } else {
        s32 old = cursor;
        uGUIBase* v1_1;
        s32 v3_0;
        if (v0_0 != nullptr) {
            v1_1 = v0_0;
        } else {
            if (getGUI() == nullptr) {
                v3_0 = old;
                return v3_0 - old;
            }
            v1_1 = getGUI();
        }
        s32 v2_0;
        if (orderId != -1) {
            v2_0 = v1_1->getSMenuCursorYOrder(orderId);
        } else {
            v2_0 = v1_1->getSMenuCursorY();
        }
        if ((uGUIBase::DISABLE_IDX) == v2_0) {
            v3_0 = cursor;
        } else {
            cursor = v2_0;
            v3_0 = v2_0;
        }
        return v3_0 - old;
    }
}

void cMenuBase::updateCursorTab(s32& tab, s32 max) {
    mIsUpdateTab = true;
    if (isUseGUI()) {
        getCursorTabPosFromGUI(tab);
    } else if (isTrgCheck(sPadExt::UI_LB, 4u, 0u)) {
        tab--;
        if (tab < 0) {
            tab = max - 1;
        }
    } else if (isTrgCheck(sPadExt::UI_RB, 4u, 0u)) {
        tab++;
        if (tab >= max) {
            tab = 0;
        }
    }
}

uGUIBase* cMenuBase::registerGUI(const MtDTI& dti, u32 line, u64 group) {
    if (mpGUIMenu != nullptr) {
        mpGUIMenu->kill();
        mpGUIMenu = nullptr;
    }
    MtObject* object = dti.newInstance();
    uGUIBase* gui_base = nullptr;
    if (object != nullptr) {
        uGUIBase::kindCast(gui_base, object);
        if (gui_base != nullptr) {
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(line), gui_base, group);
        }
    }
    mUseGUIMenu = gui_base != nullptr;
    return gui_base;
}

uGUIBase* cMenuBase::registerGUI(uGUIBase* guiUnit, u32 line, u64 group) {
    if (mpGUIMenu != nullptr) {
        mpGUIMenu->kill();
        mpGUIMenu = nullptr;
    }
    // workaround
    auto RegisterGUI = [](MtObject* object, u32 line, u64 group, bool& isUseGUIMenu) -> uGUIBase* {
        uGUIBase* gui_base = nullptr;
        if (object != nullptr) {
            uGUIBase::kindCast(gui_base, object);
            if (gui_base != nullptr) {
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(line), gui_base, group);
            }
        }
        isUseGUIMenu = gui_base != nullptr;
        return gui_base;
    };
    return RegisterGUI(guiUnit, line, group, mUseGUIMenu);
}

bool cMenuBase::isCancelFromGUI() {
    if (mpGUIMenu == nullptr) {
        if (mpRefGUI != nullptr) {
            return mpRefGUI->isSMENUcancel();
        } else {
            return false;
        }
    } else {
        return mpGUIMenu->isSMENUcancel();
    }
}

bool cMenuBase::isUseGUI() {
    if ((mpGUIMenu == nullptr) && (mpRefGUI == nullptr)) {
        return false;
    }
    return mUseGUIMenu;
}

bool cMenuBase::isGUIWindowActive() const {
    if (mpGUIMenu == nullptr) {
        if (mpRefGUI != nullptr) {
            return mpRefGUI->isWindowActive();
        } else {
            return false;
        }
    } else {
        return mpGUIMenu->isWindowActive();
    }
}

void cMenuBase::setGUIWindowActive(bool isActive) {
    if (mpGUIMenu == nullptr) {
        if (mpRefGUI != nullptr) {
            mpRefGUI->setWindowActive(isActive);
        }
    } else {
        mpGUIMenu->setWindowActive(isActive);
    }
}

void cMenuBase::initMenu() {
    if (sMenu::getInstance()->checkMoveMenu(this, false)) {
        exitMenu();
    }
    mIsUpdateCursor = false;
    mIsUpdateTab = false;
    mIsUpdateButton = false;
    sMenu::getInstance()->entryMenu(this);
    mBusyFlag = false;
    mMenuCursor[6] = 0;
    mMenuCursor[4] = 0;
    mMenuCursor[5] = 0;
    mMenuCursor[2] = 0;
    mMenuCursor[3] = 0;
    mMenuCursor[0] = 0;
    mMenuCursor[1] = 0;
    mMenuRno[4] = 0;
    mMenuRno[5] = 0;
    mMenuRno[2] = 0;
    mMenuRno[3] = 0;
    mMenuRno[0] = 0;
    mMenuRno[1] = 0;
    mCustomBasePrio = 0xFFFFFFFF;
    if (mMenuSupportList.mLength != 0) {
        u32 v0_0 = mMenuSupportList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMenuSupportList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMenuSupportList.mpArray[i0_3];
                v1_0 = mMenuSupportList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMenuSupportList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMenuSupportList.mpArray));
    }
    mMenuSupportList.mpArray = nullptr;
    mMenuSupportList.mBufsiz = 0;
    mMenuSupportList.mLength = 0;
    mpList = nullptr;
    mpMenu = nullptr;
    mpDialogFlow = nullptr;
}

void cMenuBase::moveMenu() {
    sMenu::getInstance()->updateMenu(this);
    mBusyFlag = false;
    mIsUpdateCursor = false;
    mIsUpdateTab = false;
    mIsUpdateButton = false;
    if (mMenuSupportList.mLength != 0) {
        unsigned int i0_3 = 0;
        const MtDTI* v1_0;
        const MtDTI* v5_0;
        for (;;) {
            cMenuSupport* pSupport = static_cast<cMenuSupport*>(mMenuSupportList.getBuffer()[static_cast<int>(i0_3)]);
            const MtDTI& t0 = pSupport->getDTI();
            MT_CTSTR v1_1 = cMenuSupportMenu::DTI.mName;
            v1_0 = &t0;
            for (;;) {
                if (v1_1 == v1_0->mName) {
                    if (static_cast<cMenuSupportMenu*>(pSupport)->isAutoUpdate()) {
                        static_cast<cMenuSupportMenu*>(pSupport)->updateMenu();
                    }
                    const MtDTI& t2 = pSupport->getDTI();
                    MT_CTSTR v5_1 = cMenuSupportList::DTI.mName;
                    v5_0 = &t2;
                    for (;;) {
                        if (v5_1 == v5_0->mName) {
                            if (pSupport != nullptr) {
                                cMenuSupportList* pList = static_cast<cMenuSupportList*>(pSupport);
                                pList->mIsRemakeList = false;
                            }
                            break;
                            break;
                        } else {
                            if (v5_0->mpParent != nullptr) {
                                v5_0 = v5_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                    break;
                } else {
                    if (v1_0->mpParent != nullptr) {
                        v1_0 = v1_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
            if ((i0_3 + 1u) < mMenuSupportList.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void cMenuBase::exitMenu() {
    mNowMoveFlag = false;
    updatePtr();
    if (mMenuSupportList.mLength != 0) {
        u32 v0_0 = mMenuSupportList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMenuSupportList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMenuSupportList.mpArray[i0_3];
                v1_0 = mMenuSupportList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMenuSupportList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMenuSupportList.mpArray));
    }
    mMenuSupportList.mpArray = nullptr;
    mMenuSupportList.mBufsiz = 0;
    mMenuSupportList.mLength = 0;
    if (mpGUIMenu != nullptr) {
        mpGUIMenu->kill();
        mpGUIMenu = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    mpRefGUI = nullptr;
    sMenu::getInstance()->eraseMenu(this);
}

void cMenuBase::setRefGUI(uGUIBase* pRefGUI, bool useGUI) {
    mpRefGUI = pRefGUI;
    if (pRefGUI == nullptr) {
        mUseGUIMenu = false;
    } else {
        mUseGUIMenu = useGUI;
    }
}

void cMenuBase::setGUIBasePointerPriority(u32 prio) {
    if (mpGUIMenu == nullptr) {
        if (mpRefGUI != nullptr) {
            mpRefGUI->mBasePointerPrio = prio;
        }
    } else {
        mpGUIMenu->mBasePointerPrio = prio;
    }
}

s32 cMenuBase::getMenuId(s32 index) {
    if (sMenu::getInstance()->checkMoveMenu(this, false)) {
        if (mpList == nullptr) {
            if (mpMenu != nullptr) {
                return mpMenu->getMenuId(index);
            } else {
                if (static_cast<unsigned int>(index) < mMenuNum) {
                    if (mpMenuList != nullptr) {
                        return mpMenuList[(index <= -1) ? 0 : index];
                    }
                }
                return 0;
            }
        } else {
            return mpList->getMenuId(index);
        }
    } else {
        return 0;
    }
}

s32 cMenuBase::getIndexFromMenuId(s32 menuId) {
    if (mpMenu != nullptr) {
        return mpMenu->getIndexFromMenuId(menuId);
    } else {
        return getConvertCursorIdx(menuId);
    }
}

s32 cMenuBase::getListCursor() {
    if (mpList != nullptr) {
        return mpList->getCursor();
    } else {
        if (mpMenu != nullptr) {
            return mpMenu->getCursor();
        } else {
            return 0;
        }
    }
}

s32 cMenuBase::getBaseListIndexNow() {
    if (mpList != nullptr) {
        return mpList->getBaseListIndexNow();
    } else {
        return -1;
    }
}

bool cMenuBase::checkListFilter(u32 sortListIndex) {
    return true;
}

cMenuDialogFlow* cMenuBase::setupDialogFlow(u32 attr) {
    cMenuDialogFlow* t1 = new (16u) cMenuDialogFlow;
    if (t1 != nullptr) {
        constexpr u32 t2 = 0x8;
        // workaround
        *reinterpret_cast<cMenuBase**>(reinterpret_cast<u8*>(t1) + t2) = this;
        mMenuSupportList.add(t1);
        mpDialogFlow = t1;
        mpDialogFlow->initialize(attr);
        return mpDialogFlow;
    }
    mpDialogFlow = t1;
    return t1;
}

cMenuDialogFlow* cMenuBase::resetDialogFlow(u32 attr) {
    if (mpDialogFlow != nullptr) {
        mpDialogFlow->initialize(attr);
        return mpDialogFlow;
    } else {
        return nullptr;
    }
}

cMenuDialogFlow::RET cMenuBase::moveDialogFlow() {
    if (mpDialogFlow != nullptr) {
        return mpDialogFlow->moveFlow();
    } else {
        return cMenuDialogFlow::RET_DLG_NULL;
    }
}

cMenuSupportMenu* cMenuBase::setupSupportMenu(u32 menuMax, bool isSimple, bool isAutoUpdate) {
    cMenuSupportMenu* t1 = new (16u) cMenuSupportMenu;
    if (t1 != nullptr) {
        t1->mpParentMenu = this;
        mMenuSupportList.add(t1);
    }
    mpMenu = t1;
    if (mpMenu != nullptr) {
        mpMenu->initialize(menuMax);
        if (!isAutoUpdate) {
            mpMenu->setAutoUpdate();
        }
        if (isSimple) {
            mpMenu->createMenuListSimple();
        }
    }
    mpList = nullptr;
    return mpMenu;
}

void cMenuBase::moveSupportMenu(s32 cursorOrderId) {
    if (mpMenu == nullptr) {
        return;
    }
    mpMenu->moveMenu(cursorOrderId);
}

void cMenuBase::createMenuListTbl(const s32* pTbl, u32 menuNum) {
    if (mpMenu == nullptr) {
        return;
    }
    mpMenu->createMenuListTbl(pTbl, menuNum);
}

void cMenuBase::addMenuList(s32 menuId) {
    if (mpMenu == nullptr) {
        return;
    }
    mpMenu->addMenuList(menuId);
}

bool cMenuBase::isDecideMenu(u32 decideSe, u32 notSelectSe) {
    if (mpMenu != nullptr) {
        if ((mpMenu->mMenuNum != 0) && isDecideIndex(mpMenu->getCursor(), decideSe, notSelectSe)) {
            return true;
        }
    }
    return false;
}

cMenuSupportList* cMenuBase::setupSupportList(u32 listMax, u32 pageElemMax, u32 pageMenuMax) {
    cMenuSupportList* t1 = new (16u) cMenuSupportList;
    if (t1 != nullptr) {
        constexpr u32 t2 = 0x8;
        // workaround
        *reinterpret_cast<cMenuBase**>(reinterpret_cast<u8*>(t1) + t2) = this;
        mMenuSupportList.add(t1);
    }
    mpList = t1;
    if (t1 != nullptr) {
        t1->initialize(listMax, pageElemMax, pageMenuMax);
        mpList->createList(0u);
        t1 = mpList;
        mpMenu = t1;
    }
    return t1;
}

void cMenuBase::createList(u32 length) {
    if (mpList == nullptr) {
        return;
    }
    mpList->createList(length);
}

void cMenuBase::moveList(u32 length) {
    if (mpList == nullptr) {
        return;
    }
    mpList->moveList(length);
}

void cMenuBase::setListCursor(s32 cursorPos) {
    if (mpList == nullptr) {
        if (mpMenu != nullptr) {
            mpMenu->mListCursor = cursorPos;
        }
    } else {
        mpList->mListCursor = cursorPos;
    }
}

MtObject* cMenuBase::MyDTI::newInstance() const {
    return new (16u) cMenuBase;
}

const MtDTI& cMenuBazaarBuy::getDTI() const {
    return cMenuBazaarBuy::DTI;
}

MtObject* cMenuBazaarBuy::MyDTI::newInstance() const {
    return new (16u) cMenuBazaarBuy;
}

const MtDTI& cMenuBazaarMenu::getDTI() const {
    return cMenuBazaarMenu::DTI;
}

void cMenuBazaarMenu::initBazaarMenu() {
    initMenu();
    mMenuRno[0] = 0;
    mMenuCursor[0] = 0;
    mMenuCursor[1] = 0;
    mMenuCursor[2] = 0;
    if ((mpGUIMenu = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUIBazaar::DTI))) == nullptr) {
        return;
    }
    mUseGUIMenu = true;
}

__attribute__((weak)) nMenu::MENU_RET cMenuBazaarMenu::moveBazaarMenu() {
    DDON_STUB("cMenuBazaarMenu::moveBazaarMenu")
    return {};
}

MtObject* cMenuBazaarMenu::MyDTI::newInstance() const {
    return new (16u) cMenuBazaarMenu;
}

const MtDTI& cMenuBlackList::getDTI() const {
    return cMenuBlackList::DTI;
}

void cMenuBlackList::initBlackList(uGUIBase* pRefGUI) {
    initMenu();
    mMenuRno[0] = 0;
    setupSupportList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getBlackListMax(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getBlackListMax(), 0u);
    if (mpList != nullptr) {
        mpList->createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mBlackList.mLength);
    }
    setRefGUI(pRefGUI, true);
}

nMenu::MENU_RET cMenuBlackList::moveBlackList() {
    moveMenu();
    mBusyFlag = true;
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] != 1) {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    } else {
        if ((sMenu::getInstance()->mMenuSubMenu.moveSubMenu() & -2) == 2) {
            mMenuRno[0] = 1;
            if (mpList != nullptr) {
                mpList->createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mBlackList.mLength);
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
    if (mpList != nullptr) {
        mpList->moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mBlackList.mLength);
    }
    if (isCancel(5u)) {
        return nMenu::MENU_RET_EXIT;
    }
    if (mpMenu != nullptr) {
        if (mpMenu->mMenuNum != 0) {
            if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                if (mpList != nullptr) {
                    s32 index = mpList->getBaseListIndexNow();
                    if (index <= -1) {
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        mMenuRno[0] = 2;
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenuCore(26, static_cast<CDataCommunityCharacterBaseInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mBlackList.getBuffer()[index])->m_unCharacterID, 1, static_cast<cPawnListParam*>(nullptr), static_cast<CDataClientPartyListInfo*>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<CEntryMemberData*>(nullptr), static_cast<CClanScoutEntrySearchResult*>(nullptr), 0u, false);
                        sMenu* v5_0 = sMenu::getInstance();
                        uGUIBase* v5_2;
                        if (mpGUIMenu == nullptr) {
                            if (mpRefGUI == nullptr) {
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                v5_2 = mpRefGUI;
                            }
                        } else {
                            v5_2 = mpGUIMenu;
                        }
                        u32 t0 = v5_2->mBasePointerPrio;
                        u32 t1 = v5_2->mPointerPrioRange;
                        v5_0->mMenuSubMenu.mBasePointerPrio = t0 - t1;
                        u32 v6_1;
                        uGUIBase* v6_2;
                        if (v5_0->mMenuSubMenu.mpGUIMenu == nullptr) {
                            if (v5_0->mMenuSubMenu.mpRefGUI == nullptr) {
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                v6_1 = t0 - t1;
                                v6_2 = v5_0->mMenuSubMenu.mpRefGUI;
                            }
                        } else {
                            v6_1 = t0 - t1;
                            v6_2 = v5_0->mMenuSubMenu.mpGUIMenu;
                        }
                        v6_2->mBasePointerPrio = v6_1;
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        }
    }
    mBusyFlag = false;
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuBlackList::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuBlackList::MyDTI::newInstance() const {
    return new (16u) cMenuBlackList;
}

const MtDTI& cMenuBreakupParty::getDTI() const {
    return cMenuBreakupParty::DTI;
}

nMenu::MENU_RET cMenuBreakupParty::moveBreakupParty() {
    moveMenu();
    if (mMenuRno[0] == 0) {
        if (mpDialogFlow != nullptr) {
            cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 18u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    if (mpDialogFlow != nullptr) {
                        mpDialogFlow->setDialogSE(4u, 311u, static_cast<rSoundRequest*>(nullptr));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        if (mpGUISystemMsg != nullptr) {
                            mpGUISystemMsg->setSE(nGUIExt::TRG_DECIDE, 311u, static_cast<rSoundRequest*>(nullptr));
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->breakupParty();
                        getDialogFlow()->setComWait(42);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 19u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_ERROR:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    } else {
        return nMenu::MENU_RET_CONTINUE;
    }
}

void cMenuBreakupParty::exitMenu() {
    this->cMenuBase::exitMenu();
}

bool cMenuBreakupParty::callbackCheckCloseDialog() {
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true) == 1) && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return true;
    }
    return sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE;
}

MtObject* cMenuBreakupParty::MyDTI::newInstance() const {
    return new (16u) cMenuBreakupParty;
}

const MtDTI& cMenuCancelFriend::getDTI() const {
    return cMenuCancelFriend::DTI;
}

nMenu::MENU_RET cMenuCancelFriend::moveCancelFriend() {
    moveMenu();
    if (mMenuRno[0] == 0) {
        if (mpDialogFlow != nullptr) {
            cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 200u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mCharName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->cancelFriend(mCharacterId);
                        getDialogFlow()->setComWait(313);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 201u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mCharName.ptr());
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    } else {
        return nMenu::MENU_RET_CONTINUE;
    }
}

void cMenuCancelFriend::exitMenu() {
    if (mCharName.value != nullptr) {
        if ("" != mCharName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharName.value));
            }
            mCharName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuCancelFriend::MyDTI::newInstance() const {
    return new (16u) cMenuCancelFriend;
}

const MtDTI& cMenuChangeServer::getDTI() const {
    return cMenuChangeServer::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuChangeServer::moveChangeServer() {
    DDON_STUB("cMenuChangeServer::moveChangeServer")
    return {};
}

void cMenuChangeServer::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuChangeServer::MyDTI::newInstance() const {
    return new (16u) cMenuChangeServer;
}

const MtDTI& cMenuCharacterList::getDTI() const {
    return cMenuCharacterList::DTI;
}

void cMenuCharacterList::initCharacterList(uGUIBase* pGUIRefMenu) {
    initMenu();
    mMenuRno[0] = 0;
    mSearchSetting.setDefaultData();
    mSearchSetting.initSearchFilter(1);
    cMenuSupportList* pList = setupSupportList(256u, 14u, 15u);
    if (pList != nullptr) {
        pList->mMenuTopId = 0;
        pList->addBelowMenu(14);
        nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterSearchPacket();
        if (mpList != nullptr) {
            mpList->createList(t0->m_CharacterList.mLength);
        }
        mFirst = true;
        setRefGUI(pGUIRefMenu, true);
    } else {
        mFirst = true;
        setRefGUI(pGUIRefMenu, true);
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuCharacterList::moveCharacterList() {
    DDON_STUB("cMenuCharacterList::moveCharacterList")
    return {};
}

void cMenuCharacterList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCharacterSearchPacket();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuCharacterList::MyDTI::newInstance() const {
    return new (16u) cMenuCharacterList;
}

const MtDTI& cMenuCraftColorFrame::getDTI() const {
    return cMenuCraftColorFrame::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftColorFrame::moveCraftColorFrame(u32* slotNo) {
    DDON_STUB("cMenuCraftColorFrame::moveCraftColorFrame")
    return {};
}

MtObject* cMenuCraftColorFrame::MyDTI::newInstance() const {
    return new (16u) cMenuCraftColorFrame;
}

const MtDTI& cMenuCraftColorFrame::cMenuCtrl::getDTI() const {
    return cMenuCraftColorFrame::cMenuCtrl::DTI;
}

MtObject* cMenuCraftColorFrame::cMenuCtrl::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cMenuCtrl::DTI)->memAlloc(sizeof(cMenuCtrl), 16u, cMenuCtrl::DTI.getID())) cMenuCtrl;
}

const MtDTI& cMenuCraftColorItem::getDTI() const {
    return cMenuCraftColorItem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftColorItem::moveCraftColorItem() {
    DDON_STUB("cMenuCraftColorItem::moveCraftColorItem")
    return {};
}

MtObject* cMenuCraftColorItem::MyDTI::newInstance() const {
    return new (16u) cMenuCraftColorItem;
}

const MtDTI& cMenuCraftCreateItem::getDTI() const {
    return cMenuCraftCreateItem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftCreateItem::moveCraftCreateItem() {
    DDON_STUB("cMenuCraftCreateItem::moveCraftCreateItem")
    return {};
}

MtObject* cMenuCraftCreateItem::MyDTI::newInstance() const {
    return new (16u) cMenuCraftCreateItem;
}

const MtDTI& cMenuCraftElementFrame::getDTI() const {
    return cMenuCraftElementFrame::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftElementFrame::moveCraftElementFrame(u32* slotNo) {
    DDON_STUB("cMenuCraftElementFrame::moveCraftElementFrame")
    return {};
}

MtObject* cMenuCraftElementFrame::MyDTI::newInstance() const {
    return new (16u) cMenuCraftElementFrame;
}

const MtDTI& cMenuCraftElementFrame::cMenuCtrl::getDTI() const {
    return cMenuCraftElementFrame::cMenuCtrl::DTI;
}

MtObject* cMenuCraftElementFrame::cMenuCtrl::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cMenuCtrl::DTI)->memAlloc(sizeof(cMenuCtrl), 16u, cMenuCtrl::DTI.getID())) cMenuCtrl;
}

const MtDTI& cMenuCraftElementItem::getDTI() const {
    return cMenuCraftElementItem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftElementItem::moveCraftElementItem() {
    DDON_STUB("cMenuCraftElementItem::moveCraftElementItem")
    return {};
}

MtObject* cMenuCraftElementItem::MyDTI::newInstance() const {
    return new (16u) cMenuCraftElementItem;
}

const MtDTI& cMenuCraftGoldStoneDialog::getDTI() const {
    return cMenuCraftGoldStoneDialog::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftGoldStoneDialog::moveCraftGoldStoneDialog(s32* selectType) {
    DDON_STUB("cMenuCraftGoldStoneDialog::moveCraftGoldStoneDialog")
    return {};
}

MtObject* cMenuCraftGoldStoneDialog::MyDTI::newInstance() const {
    return new (16u) cMenuCraftGoldStoneDialog;
}

const MtDTI& cMenuCraftItemSelect::getDTI() const {
    return cMenuCraftItemSelect::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftItemSelect::moveCraftItemSelect() {
    DDON_STUB("cMenuCraftItemSelect::moveCraftItemSelect")
    return {};
}

MtObject* cMenuCraftItemSelect::MyDTI::newInstance() const {
    return new (16u) cMenuCraftItemSelect;
}

const MtDTI& cMenuCraftMenu::getDTI() const {
    return cMenuCraftMenu::DTI;
}

void cMenuCraftMenu::initCraftMenu() {
    initMenu();
    sCraftManager::getInstance()->mCraftCtrl.resetCraftPawn();
    sCraftManager::getInstance()->mCraftCtrl.mRecipeId = 0;
    sCraftManager::getInstance()->mCraftCtrl.resetSelectedCraftPawn();
    mMenuRno[0] = 0;
    mMenuCursor[0] = 0;
    if ((mpGUIMenu = static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUICraft::DTI))) != nullptr) {
        mUseGUIMenu = true;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::CRAFT, sGUIExt::SHOPTITLE_TYPE::GOLD);
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftMenu::moveCraftMenu() {
    DDON_STUB("cMenuCraftMenu::moveCraftMenu")
    return {};
}

void cMenuCraftMenu::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftProductInfoPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearCraftProductPacket();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuCraftMenu::MyDTI::newInstance() const {
    return new (16u) cMenuCraftMenu;
}

const MtDTI& cMenuCraftMyPawnList::getDTI() const {
    return cMenuCraftMyPawnList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftMyPawnList::moveCraftMyPawnList() {
    DDON_STUB("cMenuCraftMyPawnList::moveCraftMyPawnList")
    return {};
}

MtObject* cMenuCraftMyPawnList::MyDTI::newInstance() const {
    return new (16u) cMenuCraftMyPawnList;
}

const MtDTI& cMenuCraftPoint::getDTI() const {
    return cMenuCraftPoint::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftPoint::moveCraftPoint() {
    DDON_STUB("cMenuCraftPoint::moveCraftPoint")
    return {};
}

MtObject* cMenuCraftPoint::MyDTI::newInstance() const {
    return new (16u) cMenuCraftPoint;
}

const MtDTI& cMenuCraftProcessMenu::getDTI() const {
    return cMenuCraftProcessMenu::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftProcessMenu::moveCraftProcessMenu(u32* slotNo) {
    DDON_STUB("cMenuCraftProcessMenu::moveCraftProcessMenu")
    return {};
}

__attribute__((weak)) cMenuCraftMenu::CREATE_STATE cMenuCraftProcessMenu::isPrice(u32 itemId, u8 priceType) {
    DDON_STUB("cMenuCraftProcessMenu::isPrice")
    return {};
}

MtObject* cMenuCraftProcessMenu::MyDTI::newInstance() const {
    return new (16u) cMenuCraftProcessMenu;
}

const MtDTI& cMenuCraftRecipeList::getDTI() const {
    return cMenuCraftRecipeList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftRecipeList::moveCraftRecipeList() {
    DDON_STUB("cMenuCraftRecipeList::moveCraftRecipeList")
    return {};
}

cMenuCraftMenu::CREATE_STATE cMenuCraftRecipeList::isCreate(u32 recipeId, u32 type, bool isEffect) {
    rCraftRecipe::cCraftRecipe* pRecipe = sCraftManager::getInstance()->getCraftRecipe(type)->getRecipeList(recipeId);
    if (pRecipe == nullptr) {
        return cMenuCraftMenu::CREATE_STATE_RECIPE_ERROR;
    }
    if (!sCraftManager::getInstance()->getCraftRecipe(type)->isCreate(recipeId, isEffect)) {
        return cMenuCraftMenu::CREATE_STATE_MATERIAL_ERROR;
    }
    s32 max = static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyPawnMaxNum();
    if (max > 10) {
        max = 10;
    }
    cPawnListVec* pList = &static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnListRef();
    bool isCraftPawn = false;
    for (s32 select = 0; select < max; select++) {
        cPawnListParam* pParam = nullptr;
        for (u32 j = 0; j < pList->length(); j++) {
            if ((*pList)[j]->m_unSlotNo == select + 1) {
                pParam = (*pList)[j];
                break;
            }
        }
        if (pParam == nullptr) {
            continue;
        }
        u32 pawnState = sCraftManager::getInstance()->getMyPawnCraftState(pParam->m_nPawnId);
        if (pawnState == 1 || pawnState == 5) {
            isCraftPawn = true;
            if (sCraftManager::getInstance()->isCraftMoneyToMyPawnId(recipeId, pParam->m_nPawnId, type)) {
                return cMenuCraftMenu::CREATE_STATE_OK;
            }
        }
    }
    if (!isCraftPawn) {
        return cMenuCraftMenu::CREATE_STATE_PAWN_ERROR;
    }
    return cMenuCraftMenu::CREATE_STATE_MONEY_ERROR;
}

void cMenuCraftRecipeList::errorAnnounce(cMenuCraftMenu::CREATE_STATE state) {
    switch (static_cast<unsigned int>(state - 1)) {
        case 0:
        {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 327u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            break;
        }
        case 1:
        {
            sGUI* t1 = sGUI::getInstance();
            static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 328u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            break;
        }
        case 2:
        {
            sGUI* t2 = sGUI::getInstance();
            static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 329u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            break;
        }
        case 3:
        {
            sGUI* t3 = sGUI::getInstance();
            static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t3)->getMsgCommonDialog(), 330u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            break;
        }
        default:
        {
            break;
        }
    }
}

MtObject* cMenuCraftRecipeList::MyDTI::newInstance() const {
    return new (16u) cMenuCraftRecipeList;
}

const MtDTI& cMenuCraftSupportFrame::getDTI() const {
    return cMenuCraftSupportFrame::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftSupportFrame::moveCraftSupportFrame(u32* slotNo) {
    DDON_STUB("cMenuCraftSupportFrame::moveCraftSupportFrame")
    return {};
}

MtObject* cMenuCraftSupportFrame::MyDTI::newInstance() const {
    return new (16u) cMenuCraftSupportFrame;
}

const MtDTI& cMenuCraftSupportFrame::cMenuCtrl::getDTI() const {
    return cMenuCraftSupportFrame::cMenuCtrl::DTI;
}

MtObject* cMenuCraftSupportFrame::cMenuCtrl::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cMenuCtrl::DTI)->memAlloc(sizeof(cMenuCtrl), 16u, cMenuCtrl::DTI.getID())) cMenuCtrl;
}

const MtDTI& cMenuCraftSupportList::getDTI() const {
    return cMenuCraftSupportList::DTI;
}

MtObject* cMenuCraftSupportList::MyDTI::newInstance() const {
    return new (16u) cMenuCraftSupportList;
}

const MtDTI& cMenuCraftTask::getDTI() const {
    return cMenuCraftTask::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftTask::moveCraftTask() {
    DDON_STUB("cMenuCraftTask::moveCraftTask")
    return {};
}

MtObject* cMenuCraftTask::MyDTI::newInstance() const {
    return new (16u) cMenuCraftTask;
}

const MtDTI& cMenuCraftUpGradeItem::getDTI() const {
    return cMenuCraftUpGradeItem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftUpGradeItem::moveCraftUpGradeItem() {
    DDON_STUB("cMenuCraftUpGradeItem::moveCraftUpGradeItem")
    return {};
}

MtObject* cMenuCraftUpGradeItem::MyDTI::newInstance() const {
    return new (16u) cMenuCraftUpGradeItem;
}

const MtDTI& cMenuCraftUpGradeList::getDTI() const {
    return cMenuCraftUpGradeList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCraftUpGradeList::moveCraftUpGradeList() {
    DDON_STUB("cMenuCraftUpGradeList::moveCraftUpGradeList")
    return {};
}

MtObject* cMenuCraftUpGradeList::MyDTI::newInstance() const {
    return new (16u) cMenuCraftUpGradeList;
}

const MtDTI& cMenuCreateGameSession::getDTI() const {
    return cMenuCreateGameSession::DTI;
}

void cMenuCreateGameSession::initCreateGameSession(s32 type) {
    initMenu();
    mMenuRno[0] = 0;
    mCreateGameSessionDialogHandle = 0xFFFFFFFF;
    mCreateType = type;
}

__attribute__((weak)) nMenu::MENU_RET cMenuCreateGameSession::moveCreateGameSession() {
    DDON_STUB("cMenuCreateGameSession::moveCreateGameSession")
    return {};
}

MtObject* cMenuCreateGameSession::MyDTI::newInstance() const {
    return new (16u) cMenuCreateGameSession;
}

const MtDTI& cMenuCustomize::getDTI() const {
    return cMenuCustomize::DTI;
}

__attribute__((weak)) void cMenuCustomize::initCustomize(u32 pawnId, u32 prio) {
    DDON_STUB("cMenuCustomize::initCustomize")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuCustomize::moveCustomize() {
    DDON_STUB("cMenuCustomize::moveCustomize")
    return {};
}

alignas(4) unsigned char cMenuCustomize_edit_target_bytes[28] __asm__("_ZN14cMenuCustomize11edit_targetE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00};

MtObject* cMenuCustomize::MyDTI::newInstance() const {
    return new (16u) cMenuCustomize;
}

const MtDTI& cMenuDispStatus::getDTI() const {
    return cMenuDispStatus::DTI;
}

void cMenuDispStatus::initDispStatus(s32 dispType, const cContextInstHm& context, u32 prio, bool isChatSubMenu) {
    initMenu();
    mMasterId = 0;
    mPawnType = 0;
    mDispType = 0;
    mCharType = 0;
    mContext.cContextInstHm::reset();
    mpRefContext = &mContext;
    mMenuCursor[0] = 0;
    mMenuRno[0] = 0;
    mIsMyPawn = false;
    mIsPartyPawn = false;
    mIsChatSubMenu = false;
    mDispType = dispType;
    mBasePointerPrio = prio;
    if (cContextInterface::isPlayer(&context)) {
        mMasterId = cContextInterface::getPlCharacterId(&context);
    } else {
        mMasterId = cContextInterface::getPawnId(&context);
    }
    if (cContextInterface::getHumanType(&context) == 1) {
        mCharType = 1;
        mPawnOwnerCharacterId = static_cast<s32>(cContextInterface::getPawnOwnerCharacterId(&context));
        if (cContextInterface::getPawnType(&context) == 1) {
            mPawnType = 0;
            if (sGame::getInstance()->isMySelfCharacterId(static_cast<u32>(mPawnOwnerCharacterId))) {
                mIsMyPawn = true;
            }
        } else {
            mPawnType = 1;
        }
        mIsPartyPawn = true;
    } else {
        mCharType = 0;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId() == mMasterId) {
            mpRefContext = &context;
        }
    }
}

void cMenuDispStatus::initDispStatus(s32 dispType, s32 charType, s32 masterId, s32 pawnType, u32 prio, bool isChatSubMenu) {
    initMenu();
    mMasterId = 0;
    mPawnType = 0;
    mDispType = 0;
    mCharType = 0;
    mContext.cContextInstHm::reset();
    mpRefContext = &mContext;
    mMenuCursor[0] = 0;
    mMenuRno[0] = 0;
    mIsMyPawn = false;
    mIsPartyPawn = false;
    mIsChatSubMenu = false;
    mDispType = dispType;
    mCharType = charType;
    mMasterId = static_cast<u32>(masterId);
    mPawnType = pawnType;
    if (charType != 0) {
        if (pawnType == 0) {
            mIsMyPawn = true;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId == static_cast<unsigned int>(masterId)) {
            mpRefContext = sContextManager::getInstance()->getContextMyPlayer();
        }
    }
    mBasePointerPrio = prio;
    mIsChatSubMenu = isChatSubMenu;
}

__attribute__((weak)) nMenu::MENU_RET cMenuDispStatus::moveDispStatus() {
    DDON_STUB("cMenuDispStatus::moveDispStatus")
    return {};
}

MtObject* cMenuDispStatus::MyDTI::newInstance() const {
    return new (16u) cMenuDispStatus;
}

const MtDTI& cMenuEditBlackList::getDTI() const {
    return cMenuEditBlackList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEditBlackList::moveEditBlackList() {
    DDON_STUB("cMenuEditBlackList::moveEditBlackList")
    return {};
}

void cMenuEditBlackList::exitMenu() {
    nNet::clearBaseInfo(mBaseInfo);
    this->cMenuBase::exitMenu();
}

MtObject* cMenuEditBlackList::MyDTI::newInstance() const {
    return new (16u) cMenuEditBlackList;
}

const MtDTI& cMenuEditFavoritePawn::getDTI() const {
    return cMenuEditFavoritePawn::DTI;
}

nMenu::MENU_RET cMenuEditFavoritePawn::moveEditFavoritePawn() {
    moveMenu();
    if (mMenuRno[0] == 0) {
        if (mpDialogFlow != nullptr) {
            cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    if (mType != 0) {
                        cMenuDialogFlow* t1 = getDialogFlow();
                        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 197u);
                        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                        t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 0, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mPawnName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        cMenuDialogFlow* t1 = getDialogFlow();
                        MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 196u);
                        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                        t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 0, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mPawnName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        if (mType != 0) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteFavoritePawn(mPawnId);
                            getDialogFlow()->setComWait(84);
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setFavoritePawn(mPawnId);
                            getDialogFlow()->setComWait(83);
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    if (mType != 0) {
                        cMenuDialogFlow* t4 = getDialogFlow();
                        t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 199u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mPawnName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        cMenuDialogFlow* t4 = getDialogFlow();
                        t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 198u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                        getDialogFlow()->setMsgAnalyzerWork(0u, mPawnName.ptr());
                        return nMenu::MENU_RET_CONTINUE;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    } else {
        return nMenu::MENU_RET_CONTINUE;
    }
}

void cMenuEditFavoritePawn::exitMenu() {
    if (mPawnName.value != nullptr) {
        if ("" != mPawnName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mPawnName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPawnName.value));
            }
            mPawnName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuEditFavoritePawn::MyDTI::newInstance() const {
    return new (16u) cMenuEditFavoritePawn;
}

const MtDTI& cMenuEntryGameSession::getDTI() const {
    return cMenuEntryGameSession::DTI;
}

MtObject* cMenuEntryGameSession::MyDTI::newInstance() const {
    return new (16u) cMenuEntryGameSession;
}

const MtDTI& cMenuFavoriteFriend::getDTI() const {
    return cMenuFavoriteFriend::DTI;
}

void cMenuFavoriteFriend::initFavoriteFriend(u32 friendNo, MtString& charFirstName, MtString& charLastName, bool nowFavorite) {
    initMenu();
    mMenuRno[0] = 0;
    mFriendNo = friendNo;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    mType = nowFavorite;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuFavoriteFriend::moveFavoriteFriend() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case MOVE_FAVORITE_FRIEND_RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            s32 msgNo;
            u32 defPos = 0;
            if (mType == FAVORITE_FRIEND_TYPE_OFF) {
                msgNo = 54;
                defPos = 1;
            } else {
                msgNo = 51;
            }
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), msgNo), defPos,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                if (mType == FAVORITE_FRIEND_TYPE_ON) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setFavoriteFriend(mFriendNo, true);
                } else {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setFavoriteFriend(mFriendNo, false);
                }
                getDialogFlow()->setComWait(cNetGameServer::COM_SET_FAVORITE_FRIEND);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT: {
            CFriendInfo* pInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getFriendInfo(mFriendNo);
            s32 msgNo;
            if (mType == FAVORITE_FRIEND_TYPE_ON) {
                msgNo = 52;
                if (pInfo != nullptr) {
                    pInfo->m_bFavorite = true;
                }
            } else {
                msgNo = 55;
                if (pInfo != nullptr) {
                    pInfo->m_bFavorite = false;
                }
            }
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), msgNo), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            MtString charName;
            cGUIUtility::makeCharName(charName, nGUIExt::NAME_TYPE_FULL_FULL, mCharFirstName.ptr(), mCharLastName.ptr(), nullptr);
            getDialogFlow()->setMsgAnalyzerWork(0, charName.ptr());
            break;
        }
        case cMenuDialogFlow::RET_DLG_EXIT:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuFavoriteFriend::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuFavoriteFriend::MyDTI::newInstance() const {
    return new (16u) cMenuFavoriteFriend;
}

const MtDTI& cMenuFirstOption::getDTI() const {
    return cMenuFirstOption::DTI;
}

void cMenuFirstOption::initFirstOption() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(0u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuFirstOption::moveFirstOption() {
    DDON_STUB("cMenuFirstOption::moveFirstOption")
    return {};
}

void cMenuFirstOption::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuFirstOption::MyDTI::newInstance() const {
    return new (16u) cMenuFirstOption;
}

const MtDTI& cMenuFriendList::getDTI() const {
    return cMenuFriendList::DTI;
}

void cMenuFriendList::exitMenu() {
    cMenuFriendList::getAllocator()->memFree(static_cast<void*>(mpSortList));
    cMenuFriendList::getAllocator()->memFree(static_cast<void*>(mpMenuList));
    cMenuFriendList::getAllocator()->memFree(static_cast<void*>(mpMenuParts));
    mpSortList = nullptr;
    mpMenuParts = nullptr;
    mpMenuList = nullptr;
    this->cMenuBase::exitMenu();
}

void cMenuFriendList::initFriendList(uGUIBase* pRefGUI, u32 type, nCharacterData::stCharacterName* pDstName, u32* pCharacterId, CommunityCharacterBaseInfoVec* pExcludeList) {
    initMenu();
    mMenuCursor[0] = 0;
    mMenuCursor[1] = 0;
    mMenuRno[FRIEND_LIST_RNO_BASE] = 0;
    mType = type;
    mpDstName = pDstName;
    mpDstCharacterId = pCharacterId;
    mpExcludeList = pExcludeList;
    mpMenuList = static_cast<s32*>(getAllocator()->memAlloc(sizeof(s32) * static_cast<sNetworkExt*>(sNetwork::getInstance())->mFriendListMax, 16));
    mpSortList = static_cast<u32*>(getAllocator()->memAlloc(sizeof(u32) * static_cast<sNetworkExt*>(sNetwork::getInstance())->mFriendListMax, 16));
    mpMenuParts = static_cast<nMenu::MENU_PARTS*>(getAllocator()->memAlloc(sizeof(nMenu::MENU_PARTS) * static_cast<sNetworkExt*>(sNetwork::getInstance())->mFriendListMax, 16));
    if (mpMenuParts != nullptr) {
        for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->mFriendListMax; i++) {
            mpMenuParts[i] = sMenu::mDefMenuParts;
        }
    }
    createSortList();
    setRefGUI(pRefGUI, true);
}

__attribute__((weak)) nMenu::MENU_RET cMenuFriendList::moveFriendList() {
    DDON_STUB("cMenuFriendList::moveFriendList")
    return {};
}

cMenuFriendList::LIST_TYPE cMenuFriendList::getListType(u32 index) {
    if (mType != 1) {
        if (index >= static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mApplyingFriendList.mLength) {
            if ((index - static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mApplyingFriendList.mLength) >= static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mApprovingFriendList.mLength) {
                return LIST_TYPE_FRIEND;
            } else {
                return LIST_TYPE_APPROVING;
            }
        } else {
            return LIST_TYPE_APPLYING;
        }
    } else {
        return LIST_TYPE_FRIEND;
    }
}

void cMenuFriendList::createSortList() {
    mSortListCount = 0;
    u32* v0_1 = mpSortList;
    if (v0_1 != nullptr) {
        sNetwork* v0_4 = sNetwork::getInstance();
        u32 v2_3;
        if (static_cast<sNetworkExt*>(v0_4)->mFriendListMax != 0) {
            unsigned int i0_0 = 0;
            u32 v1_3;
            for (;;) {
                v0_1[i0_0] = 0;
                v1_3 = static_cast<sNetworkExt*>(v0_4)->getFriendListMax();
                if ((i0_0 + 1u) < v1_3) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            v2_3 = v1_3;
        } else {
            v2_3 = 0;
        }
        cNetGameServer* v3_4 = static_cast<sNetworkExt*>(v0_4)->getGameServer();
        if (mType != 1) {
            if (v3_4->mApplyingFriendList.mLength != 0) {
                u32 v3_0 = mSortListCount;
                unsigned int i3_2 = 0;
                for (u32 v3_3 = v2_3;;) {
                    if (v3_0 >= v3_3) {
                        break;
                    } else {
                        v0_1[v3_0] = i3_2;
                        u32 t0 = mSortListCount;
                        mSortListCount = t0 + 1u;
                        if ((i3_2 + 1u) >= v3_4->mApplyingFriendList.mLength) {
                            break;
                        } else {
                            v3_0 = t0 + 1u;
                            i3_2 += 1u;
                            v3_3 = static_cast<sNetworkExt*>(v0_4)->getFriendListMax();
                        }
                    }
                }
            }
            if (v3_4->mApprovingFriendList.mLength != 0) {
                unsigned int i5_0 = 0;
                for (u32 v5_2 = mSortListCount;;) {
                    u32 t1 = static_cast<sNetworkExt*>(v0_4)->mFriendListMax;
                    if (v5_2 >= t1) {
                        break;
                    } else {
                        v0_1[v5_2] = i5_0;
                        u32 t2 = mSortListCount;
                        mSortListCount = t2 + 1u;
                        if ((i5_0 + 1u) < v3_4->mApprovingFriendList.mLength) {
                            i5_0 += 1u;
                            v5_2 = t2 + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        if (v3_4->mFriendList.mLength != 0) {
            unsigned int i7_0 = 0;
            for (u32 v7_2 = mSortListCount;;) {
                u32 t3 = static_cast<sNetworkExt*>(v0_4)->mFriendListMax;
                if (v7_2 >= t3) {
                    break;
                } else {
                    v0_1[v7_2] = i7_0;
                    u32 t4 = mSortListCount;
                    mSortListCount = t4 + 1u;
                    if ((i7_0 + 1u) < v3_4->mFriendList.mLength) {
                        i7_0 += 1u;
                        v7_2 = t4 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        mMenuNum = 0;
        s32* v9_1 = mpMenuList;
        if (v9_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4) + 5788)) != 0) {
                unsigned int i9_0 = 0;
                for (unsigned int v9_2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4) + 5788);;) {
                    int t5 = mMenuCursor[1];
                    u32 t6 = mSortListCount;
                    if ((i9_0 + (v9_2 * t5)) >= t6) {
                        break;
                    } else {
                        u32 t7 = mMenuNum;
                        mMenuNum = t7 + 1u;
                        v9_1[t7] = static_cast<s32>(i9_0);
                        if ((i9_0 + 1u) < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4) + 5788))) {
                            i9_0 += 1u;
                            v9_2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4) + 5788);
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        mIsRemakeList = true;
    }
}

MtObject* cMenuFriendList::MyDTI::newInstance() const {
    return new (16u) cMenuFriendList;
}

const MtDTI& cMenuGetAreaMasterInfo::getDTI() const {
    return cMenuGetAreaMasterInfo::DTI;
}

MtObject* cMenuGetAreaMasterInfo::MyDTI::newInstance() const {
    return new (16u) cMenuGetAreaMasterInfo;
}

const MtDTI& cMenuGetBlackList::getDTI() const {
    return cMenuGetBlackList::DTI;
}

MtObject* cMenuGetBlackList::MyDTI::newInstance() const {
    return new (16u) cMenuGetBlackList;
}

const MtDTI& cMenuGetCharacterName::getDTI() const {
    return cMenuGetCharacterName::DTI;
}

nMenu::MENU_RET cMenuGetCharacterName::moveGetCharacterName() {
    // Approximate from the ELF
    moveMenu();
    sGUI* t1 = sGUI::getInstance();
    u32 t2 = mHidePointerPrio;
    static_cast<sGUIExt*>(t1)->hidePointer(t2);
    int t4 = mMenuRno[0];
    switch (t4) {
        case 0:
        {
            mMenuRno[0] = 1;
            u32 t5 = mType;
            if (t5 == 2) {
                mMenuRno[0] = 2;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (t5 == 3) {
                    mMenuRno[0] = 4;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    cMenuDialogFlow* t61 = mpDialogFlow;
                    if (t61 != nullptr) {
                        t61->initialize(0u);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            }
            break;
        }
        case 1:
        {
            cMenuDialogFlow* t6 = mpDialogFlow;
            if (t6 != nullptr) {
                cMenuDialogFlow::RET t7 = t6->moveFlow();
                switch (t7) {
                    case cMenuDialogFlow::RET_DLG_SET_DLG:
                    {
                        cMenuDialogFlow* t9 = getDialogFlow();
                        sGUI* t10 = sGUI::getInstance();
                        rGUIMessage* t11 = static_cast<sGUIExt*>(t10)->getMsgCommonDialog();
                        MT_CTSTR t12 = static_cast<sGUIExt*>(t10)->getMsgFromIdxInfo(t11, 256u);
                        int t14 = mMenuCursor[0];
                        sGUI* t15 = sGUI::getInstance();
                        rGUIMessage* t16 = static_cast<sGUIExt*>(t15)->getMsgCommonDialog();
                        MT_CTSTR t17 = static_cast<sGUIExt*>(t15)->getMsgFromIdxInfo(t16, 257u);
                        sGUI* t19 = sGUI::getInstance();
                        rGUIMessage* t20 = static_cast<sGUIExt*>(t19)->getMsgCommonDialog();
                        MT_CTSTR t21 = static_cast<sGUIExt*>(t19)->getMsgFromIdxInfo(t20, 258u);
                        sGUI* t23 = sGUI::getInstance();
                        rGUIMessage* t24 = static_cast<sGUIExt*>(t23)->getMsgCommonMessage();
                        MT_CTSTR t25 = static_cast<sGUIExt*>(t23)->getMsgFromIdxInfo(t24, 5u);
                        t9->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t12, t14, t17, t21, t25, static_cast<MT_CTSTR>(nullptr), false);
                        return nMenu::MENU_RET_CONTINUE;
                    }
                    case cMenuDialogFlow::RET_DLG_CHOICE:
                    {
                        cMenuDialogFlow* t65 = getDialogFlow();
                        u32 t66 = t65->getNextBasePointerPriority();
                        mNextPointerPriority = t66;
                        s32 t67 = t65->getChoicePos();
                        mMenuCursor[0] = t67;
                        s32 t68 = t65->getChoicePos();
                        if (t68 == 1) {
                            mMenuRno[0] = 4;
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            if (t68 == 0) {
                                mMenuRno[0] = 2;
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                return nMenu::MENU_RET_CANCEL;
                            }
                        }
                        break;
                    }
                    case cMenuDialogFlow::RET_DLG_EXIT:
                    {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    case cMenuDialogFlow::RET_DLG_NULL:
                    {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    default:
                    {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 2:
        {
            uGUICommunityList* t28 = new (16u) uGUICommunityList(0u, 1u, 4u, false);
            if ((mpGUIMenu = static_cast<uGUIBase*>(t28)) != nullptr) {
                mMenuRno[0] = 3;
                sUnit* t31 = sUnit::getInstance();
                const u64 t32 = sUnitExt::GPT_UI_SUB;
                t31->addBottom(LINE_20, static_cast<cUnit*>(t28), t32);
                uGUICommunityList* pGUICommList = static_cast<uGUICommunityList*>(mpGUIMenu);
                CommunityCharacterBaseInfoVec* t34 = mpExcludeList;
                pGUICommList->mpExcludeList = t34;
                u32 t35 = mNextPointerPriority;
                pGUICommList->mBasePointerPrio = t35;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 3:
        {
            uGUIBase* t36 = mpGUIMenu;
            if (t36 != nullptr) {
                uGUIBase::GUI_RESULT t37 = t36->mResult;
                if (t37 == uGUIBase::RESULT_EXIT) {
                    uGUICommunityList* pGUICommList = static_cast<uGUICommunityList*>(t36);
                    u32 t38 = pGUICommList->mExEndType;
                    if (t38 == 2) {
                        nCharacterData::stCharacterName* t39 = mpDstName;
                        t39->clearName();
                        snprintf(&t39->mFirstName[0], 13ul, "%s", &pGUICommList->mDstName.mFirstName[0]);
                        snprintf(&t39->mLastName[0], 9ul, "%s", &pGUICommList->mDstName.mLastName[0]);
                        u32* t43 = mpDstCharacterId;
                        if (t43 != nullptr) {
                            u32 t44 = pGUICommList->getDstCharacterId();
                            *t43 = t44;
                            return nMenu::MENU_RET_EXIT;
                        } else {
                            return nMenu::MENU_RET_EXIT;
                        }
                    } else {
                        t36->kill();
                        mpGUIMenu = nullptr;
                        u32 t64 = mType;
                        if (t64 != 2) {
                            mMenuRno[0] = 0;
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                u32 t64 = mType;
                if (t64 != 2) {
                    mMenuRno[0] = 0;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
            }
            break;
        }
        case 4:
        {
            mMenuRno[0] = 5;
            sMenu* t45 = sMenu::mpInstance;
            sNetwork* t46 = sNetwork::getInstance();
            u32 t47 = static_cast<sNetworkExt*>(t46)->getMyClanId();
            nCharacterData::stCharacterName* t49 = mpDstName;
            u32* t50 = mpDstCharacterId;
            CommunityCharacterBaseInfoVec* t51 = mpExcludeList;
            t45->mMenuClanMemberList.initClanMemberList(t47, 2u, t49, t50, t51);
            sMenu* t53 = sMenu::getInstance();
            u32 t54 = mNextPointerPriority;
            uGUIBase* t55 = t53->mMenuClanMemberList.mpGUIMenu;
            if (t55 == nullptr) {
                uGUIBase* t56 = t53->mMenuClanMemberList.mpRefGUI;
                if (t56 != nullptr) {
                    t56->mBasePointerPrio = t54;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                t55->mBasePointerPrio = t54;
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 5:
        {
            sMenu* t57 = sMenu::getInstance();
            nMenu::MENU_RET t58 = t57->mMenuClanMemberList.moveClanMemberList();
            if (t58 != nMenu::MENU_RET_SUCCESS) {
                if (static_cast<unsigned int>(t58 - 2) <= 1) {
                    u32 t60 = mType;
                    if (t60 != 3) {
                        mMenuRno[0] = 0;
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

MtObject* cMenuGetCharacterName::MyDTI::newInstance() const {
    return new (16u) cMenuGetCharacterName;
}

const MtDTI& cMenuGetCraftRecipeToServer::getDTI() const {
    return cMenuGetCraftRecipeToServer::DTI;
}

nMenu::MENU_RET cMenuGetCraftRecipeToServer::moveGetCraftRecipeToServer() {
    moveMenu();
    if (mMenuRno[0] == 1) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[528] != sNetworkExt::NET_STAT_ERROR) {
            sCraftManager::cCraftRecipeControl* t0 = sCraftManager::getInstance()->getCraftRecipeCtrl(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
            if (t0 != nullptr) {
                if (t0->getLoadStatus() != sCraftManager::cCraftRecipeControl::RECIPE_STATE_END) {
                    if (t0->getLoadStatus() == sCraftManager::cCraftRecipeControl::RECIPE_STATE_LOAD_END) {
                        mMenuRno[0] = 0;
                    }
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    sCraftManager::RECIPE_REQ_STATE t2 = sCraftManager::getInstance()->reqCraftRecipeDesignate(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
                    if (t2 != sCraftManager::RECIPE_REQ_STATE_END) {
                        if (t2 != sCraftManager::RECIPE_REQ_STATE_ERROR) {
                            if (t2 == sCraftManager::RECIPE_REQ_STATE_SUCCESS) {
                                sCraftManager::cCraftRecipeControl* t3 = sCraftManager::getInstance()->getCraftRecipeCtrl(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
                                if (t3 != nullptr) {
                                    t3->mState = sCraftManager::cCraftRecipeControl::RECIPE_STATE_LOADING;
                                    mMenuRno[0] = 1;
                                    return nMenu::MENU_RET_CONTINUE;
                                } else {
                                    return nMenu::MENU_RET_FAILED;
                                }
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_FAILED;
                        }
                    } else {
                        if (!mIsEnd) {
                            mIsEnd = true;
                            return nMenu::MENU_RET_SUCCESS;
                        } else {
                            return nMenu::MENU_RET_EXIT;
                        }
                    }
                }
            } else {
                return nMenu::MENU_RET_FAILED;
            }
        } else {
            return nMenu::MENU_RET_FAILED;
        }
    } else {
        if (mMenuRno[0] == 0) {
            sCraftManager::RECIPE_REQ_STATE t1 = sCraftManager::getInstance()->reqCraftRecipe(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
            if (t1 == sCraftManager::RECIPE_REQ_STATE_END) {
                sCraftManager::RECIPE_REQ_STATE t2 = sCraftManager::getInstance()->reqCraftRecipeDesignate(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
                if (t2 != sCraftManager::RECIPE_REQ_STATE_END) {
                    if (t2 != sCraftManager::RECIPE_REQ_STATE_ERROR) {
                        if (t2 == sCraftManager::RECIPE_REQ_STATE_SUCCESS) {
                            sCraftManager::cCraftRecipeControl* t3 = sCraftManager::getInstance()->getCraftRecipeCtrl(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
                            if (t3 != nullptr) {
                                t3->mState = sCraftManager::cCraftRecipeControl::RECIPE_STATE_LOADING;
                                mMenuRno[0] = 1;
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                return nMenu::MENU_RET_FAILED;
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_FAILED;
                    }
                } else {
                    if (!mIsEnd) {
                        mIsEnd = true;
                        return nMenu::MENU_RET_SUCCESS;
                    } else {
                        return nMenu::MENU_RET_EXIT;
                    }
                }
            } else {
                if (t1 != sCraftManager::RECIPE_REQ_STATE_ERROR) {
                    if (t1 == sCraftManager::RECIPE_REQ_STATE_SUCCESS) {
                        sCraftManager::cCraftRecipeControl* t3 = sCraftManager::getInstance()->getCraftRecipeCtrl(static_cast<sCraftManager::RECIPE_TYPE>(mType), static_cast<nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE>(mCategory));
                        if (t3 != nullptr) {
                            t3->mState = sCraftManager::cCraftRecipeControl::RECIPE_STATE_LOADING;
                            mMenuRno[0] = 1;
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_FAILED;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_FAILED;
                }
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuGetCraftRecipeToServer::setRecipeType(sCraftManager::RECIPE_TYPE type, nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category) {
    mMenuRno[0] = 0;
    mType = static_cast<u32>(type);
    mCategory = static_cast<u32>(category);
    mIsEnd = false;
}

MtObject* cMenuGetCraftRecipeToServer::MyDTI::newInstance() const {
    return new (16u) cMenuGetCraftRecipeToServer;
}

const MtDTI& cMenuGetFriendList::getDTI() const {
    return cMenuGetFriendList::DTI;
}

MtObject* cMenuGetFriendList::MyDTI::newInstance() const {
    return new (16u) cMenuGetFriendList;
}

const MtDTI& cMenuGetItemBaggageListToServer::getDTI() const {
    return cMenuGetItemBaggageListToServer::DTI;
}

__attribute__((weak)) void cMenuGetItemBaggageListToServer::initGetItemBaggageListToServer(sItemManager::STORAGE_FILLTER_TYPE type) {
    DDON_STUB("cMenuGetItemBaggageListToServer::initGetItemBaggageListToServer")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer() {
    DDON_STUB("cMenuGetItemBaggageListToServer::moveGetItemBaggageListToServer")
    return {};
}

void cMenuGetItemBaggageListToServer::itemListGetCallBack(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    if (pParam->mErrCode > -1) {
        mServerResult = 2;
        sItemManager::cItemBag* v0_10 = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(param) + 48)));
        if (v0_10 != nullptr) {
            if (v0_10->getItemBagNum() != 0) {
                for (unsigned int i0_3 = 0;;) {
                    v0_10->getItemParam(i0_3);
                    if ((i0_3 + 1u) < v0_10->getItemBagNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    } else {
        mServerResult = 3;
    }
}

MtObject* cMenuGetItemBaggageListToServer::MyDTI::newInstance() const {
    return new (16u) cMenuGetItemBaggageListToServer;
}

const MtDTI& cMenuGetItemListToServer::getDTI() const {
    return cMenuGetItemListToServer::DTI;
}

void cMenuGetItemListToServer::initGetItemListToServer() {
    cMenuBase::initMenu();
    
    mMenuRno[0] = 0;
    mStorageList.deleteAll(true);
    sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_LOGIN_LIST, mStorageList);
    mBagIdx = 0;
    mBagNum = nCharacterData::ITEM_BAG_TYPE_MAX;
    mServerResult = 0;
    
    for (u32 i = 0; i < mStorageList.size(); ++i) {
        nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(mStorageList.at(i)->m_unvalue);
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
        if (pBag != nullptr) {
            pBag->releaseBag();
            switch (storageType) {
            case nCharacterData::ITEM_BAG_TYPE_PL:
                pBag->setUseItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_BAG_USE - 1]);
                pBag->setJobItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_BAG_JOB - 1]);
                pBag->setMaterialItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_BAG_MATERIAL - 1]);
                pBag->setArmItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_BAG_EQUIP - 1]);
                pBag->setKeyItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_KEY - 1]);
                pBag->setAllItemSlotNum(0);
                break;
            case nCharacterData::ITEM_BAG_TYPE_STORAGE:
                pBag->setUseItemSlotNum(0);
                pBag->setJobItemSlotNum(0);
                pBag->setMaterialItemSlotNum(0);
                pBag->setArmItemSlotNum(0);
                pBag->setKeyItemSlotNum(0);
                pBag->setAllItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_STORAGE_ALL - 1]);
                break;
            case nCharacterData::ITEM_BAG_TYPE_EX_STORAGE:
                pBag->setUseItemSlotNum(0);
                pBag->setJobItemSlotNum(0);
                pBag->setMaterialItemSlotNum(0);
                pBag->setArmItemSlotNum(0);
                pBag->setKeyItemSlotNum(0);
                pBag->setAllItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_STORAGE_EX1_ALL - 1]);
                break;
            case nCharacterData::ITEM_BAG_TYPE_TEMPORARY:
                pBag->setUseItemSlotNum(sGame::getInstance()->mCharData.mCharData.mItemSlotData.mItemBagCategorySlot[nItem::STORAGE_TYPE_TEMPORARY_USE_BAG - 1]);
                pBag->setJobItemSlotNum(0);
                pBag->setMaterialItemSlotNum(0);
                pBag->setArmItemSlotNum(0);
                pBag->setKeyItemSlotNum(0);
                pBag->setAllItemSlotNum(0);
                break;
            }
        }
        sItemManager::getInstance()->createItemSlot(storageType);
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuGetItemListToServer::moveGetItemListToServer() {
    DDON_STUB("cMenuGetItemListToServer::moveGetItemListToServer")
    return {};
}

void cMenuGetItemListToServer::itemListGetCallBack(void* param) {
    sItemManager::stRequest* pParam = static_cast<sItemManager::stRequest*>(param);
    if (pParam->mErrCode > -1) {
        mServerResult = 2;
        sItemManager::cItemBag* v0_10 = sItemManager::getInstance()->setLinkItem(static_cast<nCharacterData::ITEM_BAG_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(param) + 48)));
        if (v0_10 != nullptr) {
            if (v0_10->getItemBagNum() != 0) {
                for (unsigned int i0_3 = 0;;) {
                    v0_10->getItemParam(i0_3);
                    if ((i0_3 + 1u) < v0_10->getItemBagNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    } else {
        mServerResult = 3;
    }
}

MtObject* cMenuGetItemListToServer::MyDTI::newInstance() const {
    return new (16u) cMenuGetItemListToServer;
}

const MtDTI& cMenuGetMailList::getDTI() const {
    return cMenuGetMailList::DTI;
}

void cMenuGetMailList::initGetMailList(bool newMailOnly) {
    initMenu();
    mMenuCursor[0] = 0;
    mMenuRno[0] = 0;
    mSystemMailFlag = false;
    mNewMailOnly = newMailOnly;
}

__attribute__((weak)) nMenu::MENU_RET cMenuGetMailList::moveGetMailList() {
    DDON_STUB("cMenuGetMailList::moveGetMailList")
    return {};
}

MtObject* cMenuGetMailList::MyDTI::newInstance() const {
    return new (16u) cMenuGetMailList;
}

const MtDTI& cMenuGetMatchingProfile::getDTI() const {
    return cMenuGetMatchingProfile::DTI;
}

void cMenuGetMatchingProfile::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearGetMatchingProfilePacket();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuGetMatchingProfile::MyDTI::newInstance() const {
    return new (16u) cMenuGetMatchingProfile;
}

const MtDTI& cMenuGetOrbGainExtendParam::getDTI() const {
    return cMenuGetOrbGainExtendParam::DTI;
}

void cMenuGetOrbGainExtendParam::initGetOrbGainExtendParam() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuGetOrbGainExtendParam::moveGetOrbGainExtendParam() {
    moveMenu();
    if (mMenuRno[0] != 3) {
        if (mMenuRno[0] != 2) {
            if (static_cast<unsigned int>(mMenuRno[0]) <= 1) {
                mMenuRno[0] = 2;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getOrbGainExtendParam();
                return nMenu::MENU_RET_CONTINUE;
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[384] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[384] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 3;
                }
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
    return nMenu::MENU_RET_EXIT;
}

MtObject* cMenuGetOrbGainExtendParam::MyDTI::newInstance() const {
    return new (16u) cMenuGetOrbGainExtendParam;
}

const MtDTI& cMenuGetPawnName::getDTI() const {
    return cMenuGetPawnName::DTI;
}

MtObject* cMenuGetPawnName::MyDTI::newInstance() const {
    return new (16u) cMenuGetPawnName;
}

const MtDTI& cMenuGetRecentList::getDTI() const {
    return cMenuGetRecentList::DTI;
}

MtObject* cMenuGetRecentList::MyDTI::newInstance() const {
    return new (16u) cMenuGetRecentList;
}

const MtDTI& cMenuGroupChatMemberList::getDTI() const {
    return cMenuGroupChatMemberList::DTI;
}

void cMenuGroupChatMemberList::initGroupChatMemberList() {
    initMenu();
    mMenuCursor[GROUP_CHAT_MEMBER_LIST_CURSOR_LIST] = 0;
    mMenuCursor[GROUP_CHAT_MEMBER_LIST_CURSOR_LIST_PAGE] = 0;
    mMenuRno[GROUP_CHAT_MEMBER_LIST_RNO_BASE] = RNO_INIT;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->updateCommunityMyInfo();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqUpdateCommunityCharacterStatus();
    mpSortList = static_cast<u32*>(getAllocator()->memAlloc(sizeof(u32) * static_cast<sNetworkExt*>(sNetwork::getInstance())->mGroupChatMemberMax, 16));
    mpMenuList = mMenuList;
    mpGUIActiveList = nullptr;
    mMemberList.setAutoDelete(true);
    mExcludeList.setAutoDelete(true);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyGroupChatMemberList(mMemberList,
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGroupChatMemberListRef());
    createSortList();
    for (u32 i = 0; i < GROUP_CHAT_MEMBER_LIST_MAX; i++) {
        mMenuParts[i] = sMenu::mDefMenuParts;
    }
    mpMenuParts = mMenuParts;
    // workaround
    const volatile u64& group = DEFAULT_GUI_GROUP;
    mpGUIMenu = registerGUI(uGUIFreeGroupChat::DTI, sUnitExt::ML_UI_AREA2, group);
}

__attribute__((weak)) nMenu::MENU_RET cMenuGroupChatMemberList::moveGroupChatMemberList() {
    DDON_STUB("cMenuGroupChatMemberList::moveGroupChatMemberList")
    return {};
}

void cMenuGroupChatMemberList::updatePtr() {
    cMenuBase::updatePtr();
    if (mpGUIActiveList != nullptr) {
        if (!mpGUIActiveList->isEnable()) {
            mpGUIActiveList = nullptr;
        }
    }
}

void cMenuGroupChatMemberList::exitMenu() {
    MtMemoryAllocator::getAllocator(cMenuGroupChatMemberList::DTI)->memFree(static_cast<void*>(mpSortList));
    mpSortList = nullptr;
    if (mpGUIActiveList != nullptr) {
        mpGUIActiveList->kill();
        mpGUIActiveList = nullptr;
    }
    if (mMemberList.mLength != 0) {
        u32 v0_0 = mMemberList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMemberList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMemberList.mpArray[i0_3];
                v1_0 = mMemberList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMemberList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMemberList.mpArray));
    }
    mMemberList.mpArray = nullptr;
    mMemberList.mBufsiz = 0;
    mMemberList.mLength = 0;
    if (mExcludeList.mLength != 0) {
        u32 v3_0 = mExcludeList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mExcludeList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mExcludeList.mpArray[i3_3];
                v4_0 = mExcludeList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mExcludeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mExcludeList.mpArray));
    }
    mExcludeList.mpArray = nullptr;
    mExcludeList.mBufsiz = 0;
    mExcludeList.mLength = 0;
    this->cMenuBase::exitMenu();
}

void cMenuGroupChatMemberList::setPage(s32 page) {
    // Approximate from the ELF
    if (static_cast<unsigned int>(page) < (((mSortListCount + 14u) <= 14u) ? 1u : ((mSortListCount + 14u) / 15u))) {
        mMenuCursor[1] = page;
        mMenuNum = 0;
        u32 v0_0 = mSortListCount;
        unsigned int i0_1 = 0;
        for (s32 v0_3 = page;;) {
            if ((i0_1 + (static_cast<unsigned int>(v0_3) * 15)) >= v0_0) {
                break;
            } else {
                u32 t0 = mMenuNum;
                mMenuNum = t0 + 1u;
                mMenuList[t0] = static_cast<int>(i0_1);
                if ((i0_1 + 1u) > 14u) {
                    break;
                } else {
                    v0_0 = mSortListCount;
                    i0_1 += 1u;
                    v0_3 = mMenuCursor[1];
                }
            }
        }
        u32 t1 = mMenuNum;
        mMenuNum = t1 + 1u;
        mMenuList[t1] = 15;
        u32 t2 = mMenuNum;
        mMenuNum = t2 + 1u;
        mMenuList[t2] = 16;
    }
}

u32 cMenuGroupChatMemberList::getPageNum() {
    return ((mSortListCount + 14u) <= 14u) ? 1u : ((mSortListCount + 14u) / 15u);
}

u32 cMenuGroupChatMemberList::getListIndex(u32 page, u32 cursor) {
    return (page * 15u) + cursor;
}

u32 cMenuGroupChatMemberList::getPageMemberNum() {
    u32 count = 0;
    for (u32 i = 0; i < mMenuNum; i++) {
        if (mMenuList[i] >= 0 && mMenuList[i] < 15) {
            count++;
        }
    }
    return count;
}

void cMenuGroupChatMemberList::createSortList() {
    mSortListCount = 0;
    u32* v0_3 = mpSortList;
    if (v0_3 != nullptr) {
        sNetwork* v0_1 = sNetwork::getInstance();
        u32 v2_0;
        if (static_cast<sNetworkExt*>(v0_1)->mGroupChatMemberMax != 0) {
            unsigned int i0_2 = 0;
            u32 v1_0;
            for (;;) {
                v0_3[i0_2] = 0;
                v1_0 = static_cast<sNetworkExt*>(v0_1)->getGroupChatMemberMax();
                if ((i0_2 + 1u) < v1_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
            v2_0 = v1_0;
        } else {
            v2_0 = 0;
        }
        if (mMemberList.mLength != 0) {
            u32 v3_0 = v2_0;
            unsigned int i3_2 = 0;
            for (u32 v3_3 = mSortListCount;;) {
                if (v3_3 >= v3_0) {
                    break;
                } else {
                    v0_3[v3_3] = i3_2;
                    u32 t0 = mSortListCount;
                    mSortListCount = t0 + 1u;
                    if ((i3_2 + 1u) >= mMemberList.mLength) {
                        break;
                    } else {
                        v3_0 = static_cast<sNetworkExt*>(v0_1)->getGroupChatMemberMax();
                        i3_2 += 1u;
                        v3_3 = t0 + 1u;
                    }
                }
            }
        }
        mMenuNum = 0;
        for (unsigned int i5_0 = 0; i5_0 <= 14u; i5_0 += 1u) {
            int t1 = mMenuCursor[1];
            u32 t2 = mSortListCount;
            if ((i5_0 + (static_cast<unsigned int>(t1) * 15)) >= t2) {
                break;
            } else {
                u32 t3 = mMenuNum;
                mMenuNum = t3 + 1u;
                mMenuList[t3] = static_cast<int>(i5_0);
            }
        }
        u32 t4 = mMenuNum;
        mMenuNum = t4 + 1u;
        mMenuList[t4] = 15;
        u32 t5 = mMenuNum;
        mMenuNum = t5 + 1u;
        mMenuList[t5] = 16;
        uGUIBase* t6 = mpGUIMenu;
        if (t6 != nullptr) {
            uGUIFreeGroupChat* pGUIGroupChat = static_cast<uGUIFreeGroupChat*>(t6);
            pGUIGroupChat->mIsListComplete = false;
        }
    }
}

MtObject* cMenuGroupChatMemberList::MyDTI::newInstance() const {
    return new (16u) cMenuGroupChatMemberList;
}

const MtDTI& cMenuInvite::getDTI() const {
    return cMenuInvite::DTI;
}

void cMenuInvite::initInviteCore(s32 inviteType, cPawnListParam* pPawnParam, CDataClientPartyListInfo* pPartyParam, u32 characterId, CHAR_NAME* pCharacterName) {
    initMenu();
    mMenuRno[0] = 0;
    mInviteType = inviteType;
    mpPawnParam = pPawnParam;
    mpPartyParam = pPartyParam;
    mCharacterId = characterId;
    mCharacterName.clearName();
    if (pCharacterName != nullptr) {
        mCharacterName.clearName();
        snprintf(&mCharacterName.mFirstName[0], 13ul, "%s", pCharacterName);
        snprintf(&mCharacterName.mLastName[0], 9ul, "%s", &pCharacterName->mLastName[0]);
    } else {
        if (mpPartyParam != nullptr) {
            snprintf(&mCharacterName.mFirstName[0], 13ul, "%s", mpPartyParam->m_LeaderBaseInfo.m_CharacterName.m_wstrFirstName.ptr());
            snprintf(&mCharacterName.mLastName[0], 9ul, "%s", mpPartyParam->m_LeaderBaseInfo.m_CharacterName.m_wstrLastName.ptr());
        }
    }
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuInvite::moveInvite() {
    DDON_STUB("cMenuInvite::moveInvite")
    return {};
}

MtObject* cMenuInvite::MyDTI::newInstance() const {
    return new (16u) cMenuInvite;
}

const MtDTI& cMenuInviteGroupChat::getDTI() const {
    return cMenuInviteGroupChat::DTI;
}

void cMenuInviteGroupChat::initInviteGroupChat(u32 charId, MtString& friendFirstName, MtString& friendLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mCharacterId = charId;
    mFirstName = friendFirstName;
    mLastName = friendLastName;
}

__attribute__((weak)) nMenu::MENU_RET cMenuInviteGroupChat::moveInviteGroupChat() {
    DDON_STUB("cMenuInviteGroupChat::moveInviteGroupChat")
    return {};
}

void cMenuInviteGroupChat::exitMenu() {
    if (mFirstName.value != nullptr) {
        if ("" != mFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mFirstName.value));
            }
            mFirstName.value = nullptr;
        }
    }
    if (mLastName.value != nullptr) {
        if ("" != mLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mLastName.value));
            }
            mLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuInviteGroupChat::MyDTI::newInstance() const {
    return new (16u) cMenuInviteGroupChat;
}

const MtDTI& cMenuJoinGameSession::getDTI() const {
    return cMenuJoinGameSession::DTI;
}

void cMenuJoinGameSession::initJoinGameSession(u32 joinType) {
    initMenu();
    mMenuRno[0] = 0;
    mJoinGameSessionDialogHandle = 0xFFFFFFFF;
    mJoinType = joinType;
}

__attribute__((weak)) nMenu::MENU_RET cMenuJoinGameSession::moveJoinGameSession() {
    DDON_STUB("cMenuJoinGameSession::moveJoinGameSession")
    return {};
}

MtObject* cMenuJoinGameSession::MyDTI::newInstance() const {
    return new (16u) cMenuJoinGameSession;
}

const MtDTI& cMenuJoinPartyFlow::getDTI() const {
    return cMenuJoinPartyFlow::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuJoinPartyFlow::moveJoinPartyFlow() {
    DDON_STUB("cMenuJoinPartyFlow::moveJoinPartyFlow")
    return {};
}

void cMenuJoinPartyFlow::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->endReadyAction();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuJoinPartyFlow::MyDTI::newInstance() const {
    return new (16u) cMenuJoinPartyFlow;
}

const MtDTI& cMenuKeyConfig::getDTI() const {
    return cMenuKeyConfig::DTI;
}

cMenuKeyConfig::cMenuKeyConfig() : mBaseKeyCustomManagers(nullptr) {
    mSrcCopyCategoryListIndex = 0;
    mDstCopyCategoryListIndex = 0;
}

__attribute__((weak)) void cMenuKeyConfig::init(nMenuKeyConfig::KeyCustomManagers* keyCustomManagers) {
    DDON_STUB("cMenuKeyConfig::init")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuKeyConfig::move() {
    DDON_STUB("cMenuKeyConfig::move")
    return {};
}

void cMenuKeyConfig::exitMenu() {
    sGame::getInstance()->offDisableActionPlayer();
    mKeyCustomManagers.release();
    this->cMenuBase::exitMenu();
}

bool cMenuKeyConfig::showGUI(uGUIKeyConfig& guiKeyConfig) {
    bool is_show = false;
    if (guiKeyConfig.isShowable()) {
        const void* t1[] = {nullptr, &mKeyCustomManagers, mBaseKeyCustomManagers};
        // workaround
        nMenuKeyConfig::CategoryListItems category_list_items(*reinterpret_cast<const nMenuKeyConfig::CategoryListItems*>(t1));
        guiKeyConfig.setCategoryListItems(category_list_items);
    
        const void* t2[] = {
            nullptr,
            &mKeyCustomManagers,
            guiKeyConfig.getResMsgGroup(),
            guiKeyConfig.getResMsgDetail(),
            guiKeyConfig.getResTextTable()
        };
        // workaround
        nMenuKeyConfig::KeyListItems key_list_items(*reinterpret_cast<const nMenuKeyConfig::KeyListItems*>(t2));
        guiKeyConfig.setKeyListItems(key_list_items);
        guiKeyConfig.setInputEventHandler(this);
        is_show = guiKeyConfig.show();
    }
    return is_show;
}

void cMenuKeyConfig::onClose(uGUIKeyConfig& guiKeyConfig) {
    if (mKeyCustomManagers.isExistOverlap()) {
        if (mpDialogFlow != nullptr) {
            mpDialogFlow->initialize(2u);
            cMenuDialogFlow* const dialog_flow = mpDialogFlow;
            if (dialog_flow != nullptr) {
                MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 482u);
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 483u);
                dialog_flow->setDialog(nGUIExt::DIALOG_TYPE_ROW_BUTTON, t0, 1, t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                mMenuRno[0] = 5;
                guiKeyConfig.pauseInput(true);
            } else {
                mMenuRno[0] = 5;
                guiKeyConfig.pauseInput(true);
            }
        } else {
            mMenuRno[0] = 5;
            guiKeyConfig.pauseInput(true);
        }
    } else {
        finalCheckBeforeExit();
        guiKeyConfig.pauseInput(true);
    }
}

void cMenuKeyConfig::onInitialize(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex) {
    if (mpDialogFlow != nullptr) {
        mpDialogFlow->initialize(2u);
        cMenuDialogFlow* const dialog_flow = mpDialogFlow;
        if (dialog_flow != nullptr) {
            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 490u);
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
            dialog_flow->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
            mMenuRno[0] = 4;
            guiKeyConfig.pauseInput(true);
        } else {
            mMenuRno[0] = 4;
            guiKeyConfig.pauseInput(true);
        }
    } else {
        mMenuRno[0] = 4;
        guiKeyConfig.pauseInput(true);
    }
}

void cMenuKeyConfig::onBlankAll(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex) {
    if (mpDialogFlow != nullptr) {
        mpDialogFlow->initialize(2u);
        cMenuDialogFlow* const dialog_flow = mpDialogFlow;
        if (dialog_flow != nullptr) {
            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 500u);
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
            dialog_flow->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
            mMenuRno[0] = 8;
            guiKeyConfig.pauseInput(true);
        } else {
            mMenuRno[0] = 8;
            guiKeyConfig.pauseInput(true);
        }
    } else {
        mMenuRno[0] = 8;
        guiKeyConfig.pauseInput(true);
    }
}

void cMenuKeyConfig::onUndo(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex, u32 keyListIndex, nGUIKeyConfig::Key key) {
    onChangeKey(guiKeyConfig, categoryListIndex, keyListIndex, key);
}

void cMenuKeyConfig::onChangeCategory(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex) {
    const void* t1[] = {
        nullptr,
        &mKeyCustomManagers,
        guiKeyConfig.getResMsgGroup(),
        guiKeyConfig.getResMsgDetail(),
        guiKeyConfig.getResTextTable()
        };
    // workaround
    nMenuKeyConfig::KeyListItems key_list_items(*reinterpret_cast<const nMenuKeyConfig::KeyListItems*>(t1));
    guiKeyConfig.setKeyListItems(key_list_items);
}

void cMenuKeyConfig::onChangeKey(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex, u32 keyListIndex, nGUIKeyConfig::Key key) {
    nMenuKeyConfig::KeyListItems key_list_items(mKeyCustomManagers, guiKeyConfig.getResMsgGroup(), guiKeyConfig.getResMsgDetail(), guiKeyConfig.getResTextTable());
    cKeyCustomManager* const key_custom_manager = mKeyCustomManagers.getManager(categoryListIndex);
    cKeyCustom* const key_custom_data = key_list_items.getKeyCustomData(keyListIndex, categoryListIndex);
    if (key_custom_manager != nullptr && key_custom_data != nullptr) {
        if (key.isMouse()) {
            key_custom_data->changeBtn(static_cast<sMouse::BUTTON>(key.mType));
        } else {
            key_custom_data->changeKey(static_cast<sKeyboard::KB_TYPE>(key.mType));
        }
        key_custom_data->setShift(key.isShift());
        key_custom_data->setCtrl(key.isCtrl());
        key_custom_data->setAlt(key.isAlt());
        key_custom_manager->checkOverlap();
    }
    guiKeyConfig.setKeyListStates(key_list_items);
    updateCategoryState(guiKeyConfig, categoryListIndex);
}

__attribute__((weak)) void cMenuKeyConfig::onChangeSortType(uGUIKeyConfig& guiKeyConfig, nGUIKeyConfig::SORT_TYPE sortType) {
    DDON_STUB("cMenuKeyConfig::onChangeSortType")
    /* stub */
}

__attribute__((weak)) void cMenuKeyConfig::onKeyListSubMenu(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex, u32 keyListIndex) {
    DDON_STUB("cMenuKeyConfig::onKeyListSubMenu")
    /* stub */
}

void cMenuKeyConfig::onCategoryListSubMenu(uGUIKeyConfig& guiKeyConfig, u32 categoryListIndex) {
    sMenu* t0 = sMenu::getInstance();
    t0->mMenuKeyConfigSubMenuCategoryList.initMenu();
    t0->mMenuKeyConfigSubMenuCategoryList.mMenuRno[0] = 0;
    uGUIPopCmd01* t1 = cGUIUtility::createPopCmd01(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(guiKeyConfig.mMoveLine)), guiKeyConfig.mBasePointerPrio - guiKeyConfig.mPointerPrioRange, guiKeyConfig.getUnitGroup(), false, false);
    if (t1 != nullptr) {
        t0->mMenuKeyConfigSubMenuCategoryList.mpGUIMenu = static_cast<uGUIBase*>(t1);
        t0->mMenuKeyConfigSubMenuCategoryList.mUseGUIMenu = true;
        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 16) = t2 & 0xFFFFF7FFu;
        if ((t2 & 18439u) == 18434) {
            t1->callbackChangeVisibleTrueToFalse();
        }
        t0->mMenuKeyConfigSubMenuCategoryList.mItemIndex = cMenuKeyConfigSubMenuCategoryList::ITEM_INVALID;
        mMenuRno[0] = 10;
        guiKeyConfig.pauseInput(true);
    } else {
        t0->mMenuKeyConfigSubMenuCategoryList.mItemIndex = cMenuKeyConfigSubMenuCategoryList::ITEM_INVALID;
        mMenuRno[0] = 10;
        guiKeyConfig.pauseInput(true);
    }
}

void cMenuKeyConfig::initializeSetting(uGUIKeyConfig& guiKeyConfig) {
    if (!guiKeyConfig.isShow()) {
        return;
    }
    
    const u32 category_list_index = guiKeyConfig.getCategoryListIndex();
    if (cKeyCustomManager* t1 = mKeyCustomManagers.getManager(category_list_index)) {
        sInputManager::getInstance()->editDefault(*t1);
    }
    
    alignas(nMenuKeyConfig::CategoryListItems) u8 t2[sizeof(nMenuKeyConfig::CategoryListItems)];
    
    const void* t3[] = {
        nullptr,
        &mKeyCustomManagers,
        guiKeyConfig.getResMsgGroup(),
        guiKeyConfig.getResMsgDetail(),
        guiKeyConfig.getResTextTable()
    };
    // workaround
    nMenuKeyConfig::KeyListItems key_list_items(*reinterpret_cast<const nMenuKeyConfig::KeyListItems*>(t3));
    guiKeyConfig.setKeyListKeysAndStates(key_list_items);
    
    const void* t4[] = {nullptr, &mKeyCustomManagers, mBaseKeyCustomManagers};
    // workaround
    nMenuKeyConfig::CategoryListItems* t5 = ::new (t2) nMenuKeyConfig::CategoryListItems(
        *reinterpret_cast<const nMenuKeyConfig::CategoryListItems*>(t4));
    guiKeyConfig.setCategoryState(category_list_index,
        t5->nMenuKeyConfig::CategoryListItems::getState(category_list_index));
    t5->nMenuKeyConfig::CategoryListItems::~CategoryListItems();
    guiKeyConfig.clearKeyHistory(category_list_index);
}

void cMenuKeyConfig::applySetting(uGUIKeyConfig& guiKeyConfig) {
    if (!guiKeyConfig.isShow()) {
        return;
    }
    
    for (u32 category_list_index = 0; category_list_index < 3; ++category_list_index) {
        if (!mKeyCustomManagers.isExistOverlap(category_list_index) &&
            mKeyCustomManagers.isExistChange(category_list_index, mBaseKeyCustomManagers, true)) {
            if (mBaseKeyCustomManagers) {
                mBaseKeyCustomManagers->apply(category_list_index, mKeyCustomManagers);
            } else {
                if (cKeyCustomManager* t1 = mKeyCustomManagers.getManager(category_list_index)) {
                    sInputManager::getInstance()->editApply(*t1, category_list_index);
                }
            }
        }
    }
}

void cMenuKeyConfig::copySetting(uGUIKeyConfig& guiKeyConfig) {
    if (guiKeyConfig.isShow()) {
        MtString name = mKeyCustomManagers.getName(mDstCopyCategoryListIndex);
        mKeyCustomManagers.apply(mDstCopyCategoryListIndex, mKeyCustomManagers, mSrcCopyCategoryListIndex);
        mKeyCustomManagers.setName(mDstCopyCategoryListIndex, name);
        updateCategoryState(guiKeyConfig, mDstCopyCategoryListIndex);
    }
}

void cMenuKeyConfig::setBlankAll(uGUIKeyConfig& guiKeyConfig) {
    if (guiKeyConfig.isShow()) {
        const u32 category_list_index = guiKeyConfig.getCategoryListIndex();
        nMenuKeyConfig::KeyListItems key_list_items(mKeyCustomManagers, guiKeyConfig.getResMsgGroup(), guiKeyConfig.getResMsgDetail(), guiKeyConfig.getResTextTable());
        const u32 item_num = key_list_items.getItemNum(category_list_index);
        for (u32 i = 0; i < item_num; i++) {
            cKeyCustom* const key_custom = key_list_items.getKeyCustomData(i, category_list_index);
            if (key_custom != nullptr && !key_custom->isKbmNoChange() && !key_custom->isKbmNoBlank()) {
                key_custom->setKbmBlank();
            }
        }
        guiKeyConfig.setKeyListKeysAndStates(key_list_items);
        updateCategoryState(guiKeyConfig, category_list_index);
        guiKeyConfig.clearKeyHistory(category_list_index);
    }
}

void cMenuKeyConfig::finalCheckBeforeExit() {
    for (unsigned int i0_3 = 0; i0_3 <= 2u; i0_3 += 1u) {
        if (!mKeyCustomManagers.isExistOverlap(i0_3)) {
            if (mKeyCustomManagers.isExistChange(i0_3, true)) {
                if (mpDialogFlow != nullptr) {
                    mpDialogFlow->initialize(0u);
                    cMenuDialogFlow* t0 = mpDialogFlow;
                    if (t0 != nullptr) {
                        t0->setDialogNoCancel(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 497u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                    }
                }
                mMenuRno[0] = 7;
                return;
            }
        }
    }
    mMenuRno[0] = 3;
}

MtObject* cMenuKeyConfig::MyDTI::newInstance() const {
    return new (16u) cMenuKeyConfig;
}

const MtDTI& cMenuKeyConfigCopyCategory::getDTI() const {
    return cMenuKeyConfigCopyCategory::DTI;
}

cMenuKeyConfigCopyCategory::cMenuKeyConfigCopyCategory() {
    mCategoryListIndex = 0;
    mSelectIndex = 0;
    mKeyCustomManagers = nullptr;
}

cMenuKeyConfigCopyCategory::~cMenuKeyConfigCopyCategory() {
}

__attribute__((weak)) void cMenuKeyConfigCopyCategory::initGUI(uGUIBase& parent) {
    DDON_STUB("cMenuKeyConfigCopyCategory::initGUI")
    /* stub */
}

MtObject* cMenuKeyConfigCopyCategory::MyDTI::newInstance() const {
    return new (16u) cMenuKeyConfigCopyCategory;
}

const MtDTI& cMenuKeyConfigRenameCategory::getDTI() const {
    return cMenuKeyConfigRenameCategory::DTI;
}

cMenuKeyConfigRenameCategory::cMenuKeyConfigRenameCategory() {
}

cMenuKeyConfigRenameCategory::~cMenuKeyConfigRenameCategory() {
}

__attribute__((weak)) nMenu::MENU_RET cMenuKeyConfigRenameCategory::move() {
    DDON_STUB("cMenuKeyConfigRenameCategory::move")
    return {};
}

__attribute__((weak)) void cMenuKeyConfigRenameCategory::initGUI(uGUIBase& parent) {
    DDON_STUB("cMenuKeyConfigRenameCategory::initGUI")
    /* stub */
}

MtObject* cMenuKeyConfigRenameCategory::MyDTI::newInstance() const {
    return new (16u) cMenuKeyConfigRenameCategory;
}

const MtDTI& cMenuKeyConfigSubMenu::getDTI() const {
    return cMenuKeyConfigSubMenu::DTI;
}

cMenuKeyConfigSubMenu::~cMenuKeyConfigSubMenu() {
}

MtObject* cMenuKeyConfigSubMenu::MyDTI::newInstance() const {
    return new (16u) cMenuKeyConfigSubMenu;
}

const MtDTI& cMenuKeyConfigSubMenuCategoryList::getDTI() const {
    return cMenuKeyConfigSubMenuCategoryList::DTI;
}

cMenuKeyConfigSubMenuCategoryList::cMenuKeyConfigSubMenuCategoryList() {
    mItemIndex = ITEM_INVALID;
}

cMenuKeyConfigSubMenuCategoryList::~cMenuKeyConfigSubMenuCategoryList() {
}

void cMenuKeyConfigSubMenuCategoryList::onShow(uGUIPopCmd01& subMenu) {
    subMenu.addItemSystemMenu(57u, uGUIPopBase::MODE_DEFAULT, -1);
    subMenu.addItemSystemMenu(58u, uGUIPopBase::MODE_DEFAULT, -1);
}

void cMenuKeyConfigSubMenuCategoryList::onDecide(uGUIPopCmd01& subMenu) {
    if (subMenu.mpCtrl != nullptr) {
        if (static_cast<unsigned int>(subMenu.mpCtrl->getCurrentPos()) <= 1) {
            mItemIndex = static_cast<ITEM_INDEX>(subMenu.mpCtrl->getCurrentPos());
        }
    } else {
        mItemIndex = ITEM_RENAME;
    }
}

MtObject* cMenuKeyConfigSubMenuCategoryList::MyDTI::newInstance() const {
    return new (16u) cMenuKeyConfigSubMenuCategoryList;
}

const MtDTI& cMenuKeyConfigSubMenuKeyList::getDTI() const {
    return cMenuKeyConfigSubMenuKeyList::DTI;
}

cMenuKeyConfigSubMenuKeyList::cMenuKeyConfigSubMenuKeyList() {
    mIsChangeAllowed = false;
    mIsBlankAllowed = false;
    mItemIndex = ITEM_INVALID;
}

cMenuKeyConfigSubMenuKeyList::~cMenuKeyConfigSubMenuKeyList() {
}

void cMenuKeyConfigSubMenuKeyList::onShow(uGUIPopCmd01& subMenu) {
    if (mIsChangeAllowed) {
        subMenu.addItemSystemMenu(59u, static_cast<uGUIPopBase::MODE>(!mIsBlankAllowed), 484);
        subMenu.addItemSystemMenu(60u, uGUIPopBase::MODE_DEFAULT, -1);
        subMenu.addItemSystemMenu(61u, uGUIPopBase::MODE_DEFAULT, -1);
    } else {
        subMenu.addItemSystemMenu(59u, uGUIPopBase::MODE_DISABLE, 501);
        subMenu.addItemSystemMenu(60u, uGUIPopBase::MODE_DISABLE, 501);
        subMenu.addItemSystemMenu(61u, uGUIPopBase::MODE_DISABLE, 501);
    }
}

void cMenuKeyConfigSubMenuKeyList::onDecide(uGUIPopCmd01& subMenu) {
    if (subMenu.mpCtrl != nullptr) {
        if (static_cast<unsigned int>(subMenu.mpCtrl->getCurrentPos()) <= 2) {
            mItemIndex = static_cast<ITEM_INDEX>(subMenu.mpCtrl->getCurrentPos());
        }
    } else {
        mItemIndex = ITEM_BLANK;
    }
}

MtObject* cMenuKeyConfigSubMenuKeyList::MyDTI::newInstance() const {
    return new (16u) cMenuKeyConfigSubMenuKeyList;
}

const MtDTI& cMenuKeyJobLink::getDTI() const {
    return cMenuKeyJobLink::DTI;
}

cMenuKeyJobLink::cMenuKeyJobLink() {
    mBaseKeyCustomManagers = nullptr;
    mKeyJobLinks = nullptr;
}

void cMenuKeyJobLink::init(MT_CTSTR windowTitle, MT_CTSTR decideButtonTitle, MT_CTSTR pulldownNameFormat, u8(*keyJobLinks)[10], const nMenuKeyConfig::KeyCustomManagers* keyCustomManagers) {
    initMenu();
    mMenuRno[RNO_BASE] = RNO_INIT;
    mWindowTitle = windowTitle;
    mDecideButtonTitle = decideButtonTitle;
    mPulldownNameFormat = pulldownNameFormat;
    mKeyJobLinks = keyJobLinks;
    mBaseKeyCustomManagers = keyCustomManagers;
    initGUI();
}

__attribute__((weak)) nMenu::MENU_RET cMenuKeyJobLink::move() {
    DDON_STUB("cMenuKeyJobLink::move")
    return {};
}

void cMenuKeyJobLink::exitMenu() {
    mWindowTitle = nullptr;
    mPulldownNameFormat = nullptr;
    for (u32 i = 0; i < 10; i++) {
        mPulldownNames[i] = nullptr;
    }
    mKeyJobLinks = nullptr;
    mDecideButtonTitle = nullptr;
    mBaseKeyCustomManagers = nullptr;
    cMenuBase::exitMenu();
}

__attribute__((weak)) void cMenuKeyJobLink::initGUI() {
    DDON_STUB("cMenuKeyJobLink::initGUI")
    /* stub */
}

bool cMenuKeyJobLink::waitGUI(uGUIPopFilter& guiPopFilter) {
    bool is_end = false;
    const u8 (&savedata_key_job_links)[10] = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mKeyJobLinks;
    if (guiPopFilter.isDecide()) {
        const u32 job_num = cGUIUtility::GetValidJobNum();
        for (u32 job_i = 0; job_i < job_num; job_i++) {
            const nHuman::JOB_ENUM job_id = cGUIUtility::GetValidJobId(job_i);
            const u32 key_job_link_index = job_id - 1;
            if (key_job_link_index < 10) {
                const u8 category_no = savedata_key_job_links[key_job_link_index];
                guiPopFilter.setParam(job_i, category_no);
            }
        }
        guiPopFilter.setWaitReq(false);
    } else {
        const uGUIBase::GUI_RESULT result = guiPopFilter.getResult();
        if (result == uGUIBase::RESULT_EXIT) {
            is_end = true;
            bool is_change = false;
            if (mKeyJobLinks != nullptr) {
                const u32 job_num = cGUIUtility::GetValidJobNum();
                for (u32 job_i = 0; job_i < job_num; job_i++) {
                    const nHuman::JOB_ENUM job_id = cGUIUtility::GetValidJobId(job_i);
                    const u32 key_job_link_index = job_id - 1;
                    if (key_job_link_index < 10) {
                        const u32 category_no = guiPopFilter.getParam(job_i);
                        (*mKeyJobLinks)[key_job_link_index] = category_no;
                        if (savedata_key_job_links[key_job_link_index] != category_no) {
                            is_change = true;
                        }
                    }
                }
            }
            if (is_change) {
                cMenuDialogFlow* const dialog_flow = setupDialogFlow(0);
                if (dialog_flow != nullptr) {
                    dialog_flow->setDialogNoCancel(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 498), 0, nullptr, nullptr, nullptr, nullptr);
                }
                mMenuRno[RNO_BASE] = RNO_WAIT_DIALOG;
                is_end = false;
            }
        }
    }
    return is_end;
}

MtObject* cMenuKeyJobLink::MyDTI::newInstance() const {
    return new (16u) cMenuKeyJobLink;
}

const MtDTI& cMenuKickGroupChat::getDTI() const {
    return cMenuKickGroupChat::DTI;
}

void cMenuKickGroupChat::initKickGroupChat(u32 charId, MtString& friendFirstName, MtString& friendLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mCharacterId = charId;
    mFirstName = friendFirstName;
    mLastName = friendLastName;
}

__attribute__((weak)) nMenu::MENU_RET cMenuKickGroupChat::moveKickGroupChat() {
    DDON_STUB("cMenuKickGroupChat::moveKickGroupChat")
    return {};
}

void cMenuKickGroupChat::exitMenu() {
    if (mFirstName.value != nullptr) {
        if ("" != mFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mFirstName.value));
            }
            mFirstName.value = nullptr;
        }
    }
    if (mLastName.value != nullptr) {
        if ("" != mLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mLastName.value));
            }
            mLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuKickGroupChat::MyDTI::newInstance() const {
    return new (16u) cMenuKickGroupChat;
}

const MtDTI& cMenuLeaveGroupChat::getDTI() const {
    return cMenuLeaveGroupChat::DTI;
}

nMenu::MENU_RET cMenuLeaveGroupChat::moveLeaveGroupChat() {
    moveMenu();
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 118u);
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
                uGUISystemMsg* t4 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, t2, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                if ((mpGUISystemMsg = t4) != nullptr) {
                    t4->mBasePointerPrio = getNextBasePointerPrio();
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                uGUISystemMsg* t4 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, t2, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                if ((mpGUISystemMsg = t4) != nullptr) {
                    t4->mBasePointerPrio = getNextBasePointerPrio();
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 1:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    s32 choice = mpGUISystemMsg->getChoicePos(-1);
                    if (mpGUISystemMsg != nullptr) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        if (choice == 0) {
                            mMenuRno[0] = 2;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->leaveGroupChat();
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    } else {
                        if (choice == 0) {
                            mMenuRno[0] = 2;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->leaveGroupChat();
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[444] == sNetworkExt::NET_STAT_ERROR) {
                mMenuRno[0] = 3;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[444] == sNetworkExt::NET_STAT_SUCCESS) {
                    mMenuRno[0] = 4;
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 119u);
                    if (mpGUISystemMsg != nullptr) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        uGUISystemMsg* t4 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t3, 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                        if ((mpGUISystemMsg = t4) != nullptr) {
                            t4->mBasePointerPrio = getNextBasePointerPrio();
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        uGUISystemMsg* t4 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t3, 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                        if ((mpGUISystemMsg = t4) != nullptr) {
                            t4->mBasePointerPrio = getNextBasePointerPrio();
                            return nMenu::MENU_RET_CONTINUE;
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 3:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_CANCEL;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 4:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                    return nMenu::MENU_RET_EXIT;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuLeaveGroupChat::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuLeaveGroupChat::MyDTI::newInstance() const {
    return new (16u) cMenuLeaveGroupChat;
}

const MtDTI& cMenuLeaveOnTheWay::getDTI() const {
    return cMenuLeaveOnTheWay::DTI;
}

void cMenuLeaveOnTheWay::initLeaveOnTheWay() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuLeaveOnTheWay::moveLeaveOnTheWay() {
    moveMenu();
    s32& baseRno = mMenuRno[LEAVE_ON_THE_WAY_RNO_BASE];
    switch (baseRno) {
    case MOVE_LEAVE_ON_THE_WAY_RNO_INIT:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isLeaveOnTheWayBusy()) {
            createSelectDialog(GUI_PROPOSAL);
            baseRno = MOVE_LEAVE_ON_THE_WAY_RNO_PROPOSAL;
        } else if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->mLeaveOnTheWayAnswer && !static_cast<sNetworkExt*>(sNetwork::getInstance())->mLeaveOnTheWayResult) {
            createSelectDialog(GUI_VOTE);
            baseRno = MOVE_LEAVE_ON_THE_WAY_RNO_VOTE;
        } else {
            return nMenu::MENU_RET_EXIT;
        }
        break;
    case MOVE_LEAVE_ON_THE_WAY_RNO_PROPOSAL:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isLeaveOnTheWayBusy()) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            return nMenu::MENU_RET_EXIT;
        }
        if (mpGUISystemMsg->getResult() == uGUIBase::RESULT_EXIT) {
            if (mpGUISystemMsg->getChoicePos(-1) == 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->contentsPlayInterrupt();
            }
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            return nMenu::MENU_RET_EXIT;
        }
        break;
    case MOVE_LEAVE_ON_THE_WAY_RNO_VOTE:
        if (mpGUISystemMsg->getResult() == uGUIBase::RESULT_EXIT) {
            switch (mpGUISystemMsg->getChoicePos(-1)) {
            case 0:
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->contentsPlayInterruptAnswer(true);
                break;
            case 1:
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->contentsPlayInterruptAnswer(false);
                break;
            default:
                break;
            }
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            return nMenu::MENU_RET_EXIT;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuLeaveOnTheWay::exitMenu() {
    this->cMenuBase::exitMenu();
}

__attribute__((weak)) void cMenuLeaveOnTheWay::createSelectDialog(u32 type) {
    DDON_STUB("cMenuLeaveOnTheWay::createSelectDialog")
    /* stub */
}

MtObject* cMenuLeaveOnTheWay::MyDTI::newInstance() const {
    return new (16u) cMenuLeaveOnTheWay;
}

const MtDTI& cMenuLostPawnList::getDTI() const {
    return cMenuLostPawnList::DTI;
}

nMenu::MENU_RET cMenuLostPawnList::moveLostPawnList() {
    moveMenu();
    mBusyFlag = true;
    cNetGameServer* v1_9;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            mMenuRno[0] = 2;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLostPawnList();
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[76] != sNetworkExt::NET_STAT_REQ) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[76] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 5;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    if (mpList == nullptr) {
                        goto region_101f9b;
                    } else {
                        mpList->createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLostPawnList.mLength);
                        goto region_101f9b;
                    }
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            v1_9 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            if (mpList == nullptr) {
                goto region_101de0;
            } else {
                mpList->moveList(v1_9->mLostPawnList.mLength);
                goto region_101de0;
            }
            break;
        }
        case 4:
        {
            nMenu::MENU_RET t4 = sMenu::getInstance()->mMenuSubMenu.moveSubMenu();
            if (t4 != nMenu::MENU_RET_SUCCESS) {
                if (t4 != nMenu::MENU_RET_EXIT) {
                    if (t4 == nMenu::MENU_RET_CANCEL) {
                        mMenuRno[0] = 3;
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            }
            break;
        }
        case 5:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_EXIT;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
    mMenuRno[0] = 1;
    return nMenu::MENU_RET_CONTINUE;
    region_101de0:;
    if (!isCancel(5u)) {
        if (mLostPawnListType == 1) {
            if (mpMenu != nullptr) {
                if (mpMenu->mMenuNum != 0) {
                    if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                        if (mpList != nullptr) {
                            s32 t0 = mpList->getBaseListIndexNow();
                            if (t0 > -1) {
                                MtObject* t1 = v1_9->mLostPawnList.getBuffer()[t0];
                                if (t1 != nullptr) {
                                    mMenuRno[0] = 4;
                                    (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenuCore(30, static_cast<u32>(static_cast<cPawnListParam*>(t1)->m_nPawnId), 2, static_cast<cPawnListParam*>(nullptr), static_cast<CDataClientPartyListInfo*>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<CEntryMemberData*>(nullptr), static_cast<CClanScoutEntrySearchResult*>(nullptr), 0u, false);
                                    sMenu* v2_0 = sMenu::getInstance();
                                    uGUIBase* v2_2;
                                    if (mpGUIMenu == nullptr) {
                                        if (mpRefGUI == nullptr) {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                        v2_2 = mpRefGUI;
                                    } else {
                                        v2_2 = mpGUIMenu;
                                    }
                                    u32 t2 = v2_2->mBasePointerPrio;
                                    u32 t3 = v2_2->mPointerPrioRange;
                                    v2_0->mMenuSubMenu.mBasePointerPrio = t2 - t3;
                                    u32 v3_1;
                                    uGUIBase* v3_2;
                                    if (v2_0->mMenuSubMenu.mpGUIMenu == nullptr) {
                                        if (v2_0->mMenuSubMenu.mpRefGUI == nullptr) {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                        v3_1 = t2 - t3;
                                        v3_2 = v2_0->mMenuSubMenu.mpRefGUI;
                                    } else {
                                        v3_1 = t2 - t3;
                                        v3_2 = v2_0->mMenuSubMenu.mpGUIMenu;
                                    }
                                    v3_2->mBasePointerPrio = v3_1;
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            }
                        }
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            }
        }
        mBusyFlag = false;
        return nMenu::MENU_RET_CONTINUE;
    } else {
        return nMenu::MENU_RET_CANCEL;
    }
    region_101f9b:;
    mMenuRno[0] = 3;
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuLostPawnList::MyDTI::newInstance() const {
    return new (16u) cMenuLostPawnList;
}

const MtDTI& cMenuLostPawnRevive::getDTI() const {
    return cMenuLostPawnRevive::DTI;
}

void cMenuLostPawnRevive::initLostPawnRevive(u32 pawnId, MT_CTSTR pPawnName, u32 useRim) {
    initMenu();
    mMenuRno[0] = 0;
    mPawnId = pawnId;
    if (pPawnName != mPawnName.ptr()) {
        if (mPawnName.value != nullptr) {
            if (sceAtomicAdd32Relaxed(&mPawnName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPawnName.value));
            }
            mPawnName.value = nullptr;
        }
        if (pPawnName != nullptr) {
            size_t t0 = strlen(pPawnName);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mPawnName.value = static_cast<MtString::STRING*>(t1);
                mPawnName.value->ref = 1;
                mPawnName.value->length = static_cast<unsigned int>(t0);
                strcpy(reinterpret_cast<char*>(mPawnName.value->str), pPawnName);
                mUseRim = useRim;
                setupDialogFlow(3u);
            } else {
                mPawnName.value = nullptr;
                mUseRim = useRim;
                setupDialogFlow(3u);
            }
        } else {
            mPawnName.value = nullptr;
            mUseRim = useRim;
            setupDialogFlow(3u);
        }
    } else {
        mUseRim = useRim;
        setupDialogFlow(3u);
    }
}

nMenu::MENU_RET cMenuLostPawnRevive::moveLostPawnRevive() {
    moveMenu();
    cCursor cursor;
    if (mMenuRno[0] == 0) {
        if (mpDialogFlow != nullptr) {
            cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 391u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, static_cast<s32>(mUseRim));
                    getDialogFlow()->setMsgAnalyzerWork(1u, mPawnName.ptr());
                    break;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice != 0) {
                        return nMenu::MENU_RET_CANCEL;
                    } else {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->lostPawnWalletRevive(mPawnId, nCharacter::WALLET_POINT_TYPE_RIM, mUseRim);
                        getDialogFlow()->setComWait(80);
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 393u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    getDialogFlow()->setMsgAnalyzerWork(0u, mPawnName.ptr());
                    u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
                    if (v0_0 != 0) {
                        MtObject* * v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
                        for (unsigned int i0_3 = 0;;) {
                            if (v0_1[static_cast<int>(i0_3)] != nullptr) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_3)]) + 8)) == mPawnId) {
                                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_3)]) + 25) = 0;
                                    break;
                                }
                            }
                            if ((i0_3 + 1u) < v0_0) {
                                i0_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                {
                    return nMenu::MENU_RET_EXIT;
                }
                case cMenuDialogFlow::RET_DLG_NULL:
                {
                    return nMenu::MENU_RET_CANCEL;
                }
                default:
                {
                    break;
                }
            }
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuLostPawnRevive::exitMenu() {
    if (mPawnName.value != nullptr) {
        if ("" != mPawnName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mPawnName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPawnName.value));
            }
            mPawnName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuLostPawnRevive::MyDTI::newInstance() const {
    return new (16u) cMenuLostPawnRevive;
}

const MtDTI& cMenuMail::getDTI() const {
    return cMenuMail::DTI;
}

__attribute__((weak)) void cMenuMail::initMail() {
    DDON_STUB("cMenuMail::initMail")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuMail::moveMail() {
    DDON_STUB("cMenuMail::moveMail")
    return {};
}

__attribute__((weak)) void cMenuMail::createSortList() {
    DDON_STUB("cMenuMail::createSortList")
    /* stub */
}

CMailInfo* cMenuMail::getMailInfo(s32 tab, s32 cursor) {
    if (tab == 2) {
        if (static_cast<unsigned int>(cursor + (mMenuCursor[5] * 200)) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mSysMailList.mLength) {
            return static_cast<CMailInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mSysMailList.mpArray[cursor + (mMenuCursor[5] * 200)]);
        }
    } else {
        if (tab == 0) {
            if (static_cast<unsigned int>(cursor + (mMenuCursor[1] * 200)) < mSortListCount) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMailInfo(mSortList[static_cast<unsigned int>(cursor + (mMenuCursor[1] * 200))], static_cast<s32*>(nullptr));
            }
        } else {
            if (static_cast<unsigned int>(cursor + (mMenuCursor[3] * 200)) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMailList.mLength) {
                return static_cast<CMailInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMailList.mpArray[cursor + (mMenuCursor[3] * 200)]);
            }
        }
    }
    return nullptr;
}

u32 cMenuMail::getListCount(s32 tabType) {
    if (tabType != 2) {
        if (tabType == 1) {
            return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMailList.mLength;
        } else {
            if (tabType == 0) {
                return getSortListCount();
            } else {
                return 0;
            }
        }
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mSysMailList.mLength;
    }
}

void cMenuMail::deleteCheck() {
    bool deleteFlag = false;
    for (u32 i = 0; i < mSortListCount; i++) {
        u64 mailId = mSortList[i];
        CMailInfo* pInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMailInfo(mailId, nullptr);
        if (pInfo == nullptr) {
            for (u32 j = i; j < mSortListCount - 1; j++) {
                mSortList[j] = mSortList[j + 1];
                mListType[j] = mListType[j + 1];
            }
            mSortListCount--;
            deleteFlag = true;
        }
    }
    if (deleteFlag) {
        clampCursor();
    }
}

MtObject* cMenuMail::MyDTI::newInstance() const {
    return new (16u) cMenuMail;
}

const MtDTI& cMenuMailCreate::getDTI() const {
    return cMenuMailCreate::DTI;
}

void cMenuMailCreate::exitMenu() {
    mList.deleteAll(true);
    mExcludeList.deleteAll(true);
    mMessage = "";
    cMenuBase::exitMenu();
}

__attribute__((weak)) void cMenuMailCreate::initMailCreate(CCommunityCharacterBaseInfo* pCharacterInfo, u32 prio) {
    DDON_STUB("cMenuMailCreate::initMailCreate")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuMailCreate::moveMailCreate() {
    DDON_STUB("cMenuMailCreate::moveMailCreate")
    return {};
}

__attribute__((weak)) void cMenuMailCreate::addList(u32 characterId, CHAR_NAME& charName) {
    DDON_STUB("cMenuMailCreate::addList")
    /* stub */
}

void cMenuMailCreate::eraseList(u32 index) {
    if (index < mList.length()) {
        mList.erase(index);
    }
}

MtObject* cMenuMailCreate::MyDTI::newInstance() const {
    return new (16u) cMenuMailCreate;
}

const MtDTI& cMenuMailDelete::getDTI() const {
    return cMenuMailDelete::DTI;
}

nMenu::MENU_RET cMenuMailDelete::moveMailDelete() {
    // Approximate from the ELF
    moveMenu();
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 74u);
            MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
            MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
                uGUISystemMsg* t3 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, t2, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                if ((mpGUISystemMsg = t3) != nullptr) {
                    t3->mBasePointerPrio = getNextBasePointerPrio();
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                uGUISystemMsg* t3 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, t2, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                if ((mpGUISystemMsg = t3) != nullptr) {
                    t3->mBasePointerPrio = getNextBasePointerPrio();
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 1:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                    s32 choice = mpGUISystemMsg->getChoicePos(-1);
                    s32 mailType;
                    if (mpGUISystemMsg != nullptr) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        if (choice == 0) {
                            mMenuRno[0] = 2;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMailInfo(mMailId, &mailType);
                            if (mailType == 2) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteSysMail(mMailId);
                                mComId = 425;
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteMail(mMailId);
                                mComId = 417;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    } else {
                        if (choice == 0) {
                            mMenuRno[0] = 2;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMailInfo(mMailId, &mailType);
                            if (mailType == 2) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteSysMail(mMailId);
                                mComId = 425;
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteMail(mMailId);
                                mComId = 417;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[static_cast<unsigned int>(mComId)] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[static_cast<unsigned int>(mComId)] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 3;
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_SUCCESS;
            }
            break;
        }
        case 3:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

MtObject* cMenuMailDelete::MyDTI::newInstance() const {
    return new (16u) cMenuMailDelete;
}

const MtDTI& cMenuMailDeleteMulti::getDTI() const {
    return cMenuMailDeleteMulti::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuMailDeleteMulti::moveMailDeleteMulti() {
    DDON_STUB("cMenuMailDeleteMulti::moveMailDeleteMulti")
    return {};
}

MtObject* cMenuMailDeleteMulti::MyDTI::newInstance() const {
    return new (16u) cMenuMailDeleteMulti;
}

const MtDTI& cMenuMailDetail::getDTI() const {
    return cMenuMailDetail::DTI;
}

__attribute__((weak)) void cMenuMailDetail::initMailDetail(CMailInfo& info, const MtVector4& setPos) {
    DDON_STUB("cMenuMailDetail::initMailDetail")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuMailDetail::moveMailDetail() {
    DDON_STUB("cMenuMailDetail::moveMailDetail")
    return {};
}

void cMenuMailDetail::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearMailDetail();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuMailDetail::MyDTI::newInstance() const {
    return new (16u) cMenuMailDetail;
}

const MtDTI& cMenuMailGetItem::getDTI() const {
    return cMenuMailGetItem::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuMailGetItem::moveMailGetItem() {
    DDON_STUB("cMenuMailGetItem::moveMailGetItem")
    return {};
}

void cMenuMailGetItem::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearGetAttachmentList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuMailGetItem::MyDTI::newInstance() const {
    return new (16u) cMenuMailGetItem;
}

const MtDTI& cMenuMailGetItemAll::getDTI() const {
    return cMenuMailGetItemAll::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuMailGetItemAll::moveMailGetItemAll() {
    DDON_STUB("cMenuMailGetItemAll::moveMailGetItemAll")
    return {};
}

void cMenuMailGetItemAll::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearGetAttachmentList();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuMailGetItemAll::MyDTI::newInstance() const {
    return new (16u) cMenuMailGetItemAll;
}

const MtDTI& cMenuMailToList::getDTI() const {
    return cMenuMailToList::DTI;
}

void cMenuMailToList::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuMailToList::MyDTI::newInstance() const {
    return new (16u) cMenuMailToList;
}

const MtDTI& cMenuMatchingProfile::getDTI() const {
    return cMenuMatchingProfile::DTI;
}

__attribute__((weak)) void cMenuMatchingProfile::initMatchingProfile(bool IsCardType, u32 PointerPrio) {
    DDON_STUB("cMenuMatchingProfile::initMatchingProfile")
    /* stub */
}

nMenu::MENU_RET cMenuMatchingProfile::moveMatchingProfile() {
    moveMenu();
    s32& baseRno = mMenuRno[MATCHING_PROFILE_RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_WAIT;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true);
        break;
    case RNO_WAIT:
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
            baseRno = RNO_MENU;
            setEntryJobList();
        }
        break;
    case RNO_MENU: {
        moveSupportMenu(-1);
        u32 decideSe = 4;
        if (getMenuId(-1) == MATCHING_PROFILE_CANCEL) {
            decideSe = 5;
        }
        if (isCancel(5)) {
            return nMenu::MENU_RET_CANCEL;
        }
        if (isDecideMenu(decideSe, 20)) {
            switch (getMenuId(-1)) {
            case MATCHING_PROFILE_CANCEL:
                return nMenu::MENU_RET_CANCEL;
            case MATCHING_PROFILE_PARTY_REQ_WAIT:
                if (mProfile.mInviteWait) {
                    mProfile.mInviteWait = false;
                } else {
                    mProfile.mInviteWait = true;
                }
                break;
            case MATCHING_PROFILE_OK:
                if (sGame::getInstance()->getCharData()->getInviteWait() && !mProfile.mInviteWait && static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyInvited()) {
                    baseRno = RNO_PARTY_REQ_WAIT;
                    reqDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                              static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 1),
                              1,
                              static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                              static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2),
                              nullptr, nullptr);
                } else {
                    baseRno = RNO_DECIDE;
                }
                break;
            }
        }
        break;
    }
    case RNO_PARTY_REQ_WAIT:
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->getResult() != uGUIBase::RESULT_EXIT) {
                break;
            }
            s32 choice = mpGUISystemMsg->getChoicePos(-1);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            if (choice == 0) {
                baseRno = RNO_DECIDE;
                nSessionManager::cNetSessionManager* pSessionManager = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager();
                if (pSessionManager->isPartyInvited()) {
                    pSessionManager->setIsPartyInvited(false);
                    pSessionManager->sendInviteDecline(pSessionManager->getInvitePartyLeaderId());
                }
                break;
            }
        }
        baseRno = RNO_MENU;
        break;
    case RNO_DECIDE: {
        cCharacterData* pChara = sGame::getInstance()->getCharData();
        pChara->getMatchProfile() = mProfile;
        pChara->setInviteWait(mProfile.mInviteWait, false);
        pChara->setServerMatchProfile();
        return nMenu::MENU_RET_EXIT;
    }
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuMatchingProfile::exitMenu() {
    if (mpGUIMenu != static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
        if (mpGUIMenu != nullptr) {
            mpGUIMenu->kill();
            mpGUIMenu = nullptr;
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        mpGUIMenu = nullptr;
    }
    this->cMenuBase::exitMenu();
}

s32 cMenuMatchingProfile::getEntryJobList(s32 cursor) {
    if (cursor <= 9) {
        return mEntryJobList[cursor];
    } else {
        return 1;
    }
}

u32 cMenuMatchingProfile::getSettingMenuNum(s32 listType) {
    if (listType == 7) {
        return this->mEntryJobCount;
    }
    return getSettingListNum(listType);
}

u32 cMenuMatchingProfile::getSettingListNum(s32 listType) {
    switch (static_cast<unsigned int>(listType)) {
        case 0:
        {
            return 6;
        }
        case 1:
        {
            return 12;
        }
        case 2:
        {
            return 28;
        }
        case 7:
        {
            return 0;
        }
        default:
        {
            return 0;
        }
    }
}

__attribute__((weak)) s32 cMenuMatchingProfile::getCursorPosFromParam(s32 listType, s32 param) {
    DDON_STUB("cMenuMatchingProfile::getCursorPosFromParam")
    return {};
}

__attribute__((weak)) s32 cMenuMatchingProfile::getCursorPosFromParam(s32 listType) {
    DDON_STUB("cMenuMatchingProfile::getCursorPosFromParam")
    return {};
}

alignas(4) unsigned char cMenuMatchingProfile_purposeMainSetting_bytes[24] __asm__("_ZN20cMenuMatchingProfile18purposeMainSettingE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00};

alignas(4) unsigned char cMenuMatchingProfile_purposeSubSetting_bytes[48] __asm__("_ZN20cMenuMatchingProfile17purposeSubSettingE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00};

alignas(4) unsigned char cMenuMatchingProfile_playStyleSetting_bytes[112] __asm__("_ZN20cMenuMatchingProfile16playStyleSettingE") = {0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x13, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00};

MtObject* cMenuMatchingProfile::MyDTI::newInstance() const {
    return new (16u) cMenuMatchingProfile;
}

const MtDTI& cMenuMyPawnList::getDTI() const {
    return cMenuMyPawnList::DTI;
}

void cMenuMyPawnList::initMyPawnList(u32 attr, s32 cursorPos, u32 listType) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mMenuRno[1] = 0;
    mAttr = attr;
    mListType = listType;
    mpRefGUI = nullptr;
    mUseGUIMenu = false;
    setupSupportList(10u, 10u, 0u);
    cMenuSupportList* t2 = mpList;
    if (t2 != nullptr) {
        t2->mListCursor = cursorPos;
        u32 t4 = mListType;
        if (t4 == 3) {
            sCraftManager* t5 = sCraftManager::getInstance();
            u32 t6 = t5->mCraftCtrl.getCraftTaskNum();
            cMenuSupportList* t8 = mpList;
            if (t8 != nullptr) {
                t8->createList(t6);
            }
        } else {
            sNetwork* t9 = sNetwork::mpInstance;
            cNetGameServer* t10 = static_cast<sNetworkExt*>(t9)->getGameServer();
            u32 t11 = t10->mMyPawnList.mLength;
            t2->createList(t11);
        }
    } else {
        cMenuSupportMenu* t3 = mpMenu;
        if (t3 != nullptr) {
            t3->mListCursor = cursorPos;
        }
        u32 t4 = mListType;
        if (t4 == 3) {
            sCraftManager* t5 = sCraftManager::getInstance();
            u32 t6 = t5->mCraftCtrl.getCraftTaskNum();
            cMenuSupportList* t8 = mpList;
            if (t8 != nullptr) {
                t8->createList(t6);
            }
        } else {
            sNetwork* t9 = sNetwork::mpInstance;
            cNetGameServer* t10 = static_cast<sNetworkExt*>(t9)->getGameServer();
            u32 t11 = t10->mMyPawnList.mLength;
        }
    }
    const unsigned long t13 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[0] = sMenu::mDefMenuParts;
    const unsigned long t14 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[1] = sMenu::mDefMenuParts;
    const unsigned long t15 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[2] = sMenu::mDefMenuParts;
    const unsigned long t16 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[3] = sMenu::mDefMenuParts;
    const unsigned long t17 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[4] = sMenu::mDefMenuParts;
    const unsigned long t18 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[5] = sMenu::mDefMenuParts;
    const unsigned long t19 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[6] = sMenu::mDefMenuParts;
    const unsigned long t20 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[7] = sMenu::mDefMenuParts;
    const unsigned long t21 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[8] = sMenu::mDefMenuParts;
    const unsigned long t22 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(&sMenu::mDefMenuParts) + 0);
    mMenuParts[9] = sMenu::mDefMenuParts;
    mpMenuParts = &mMenuParts[0];
    if (attr == 128) {
        sMenu* t23 = sMenu::getInstance();
        unsigned long t24 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
        unsigned long t25 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t24) + 128);
        uGUIBase* t26 = t23->mPawnManager.mpGUIMenu;
        if (t26 == nullptr) {
            uGUIBase* t27 = t23->mPawnManager.mpRefGUI;
            setRefGUI(t27, true);
        } else {
            setRefGUI(t26, true);
        }
        return;
    } else {
        if (listType == 0) {
            sMenu* t30 = sMenu::getInstance();
            unsigned long t31 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 0);
            unsigned long t32 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t31) + 128);
            uGUIBase* t33 = t30->mPartyManager.mpGUIMenu;
            if (t33 == nullptr) {
                uGUIBase* t34 = t30->mPartyManager.mpRefGUI;
                setRefGUI(t34, true);
            } else {
                setRefGUI(t33, true);
            }
            return;
        } else {
            sGUI* t28 = sGUI::getInstance();
            uGUIBase* pGUI = static_cast<sGUIExt*>(t28)->getSingletonMenu();
            if (pGUI != nullptr) {
                const MtDTI& t0_ = pGUI->getDTI();
                MT_CTSTR v0_1 = uGUICraft::DTI.mName;
                for (const MtDTI* v0_0 = &t0_;;) {
                    const MT_CTSTR t29 = v0_0->mName;
                    if (v0_1 == t29) {
                        unsigned int t35 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pGUI) + 2364);
                        if (t35 != 57) {
                            setRefGUI(pGUI, true);
                        }
                        return;
                    } else {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuMyPawnList::moveMyPawnList() {
    DDON_STUB("cMenuMyPawnList::moveMyPawnList")
    return {};
}

__attribute__((weak)) bool cMenuMyPawnList::moveMyPawnDetail() {
    DDON_STUB("cMenuMyPawnList::moveMyPawnDetail")
    return {};
}

void cMenuMyPawnList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (mListType != 3) {
        if (static_cast<unsigned int>(menuId) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength) {
            MtObject* v0_9 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.getBuffer()[menuId];
            if (v0_9 != nullptr) {
                if ((mAttr & 1u) == 0) {
                    return;
                } else {
                    if (static_cast<cPawnListParam*>(v0_9)->getState() != 1) {
                        if (static_cast<cPawnListParam*>(v0_9)->getState() != 3) {
                            if (static_cast<cPawnListParam*>(v0_9)->getState() != 4) {
                                if ((mAttr & 12u) == 4) {
                                    if (sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(1), static_cast<u32>(static_cast<cPawnListParam*>(v0_9)->m_nPawnId), false)) {
                                        goto region_100557;
                                    }
                                }
                                u32 v0_0 = mAttr;
                                u32 v1_0;
                                if ((v0_0 & 8u) == 0) {
                                    v1_0 = v0_0;
                                } else {
                                    if (static_cast<cPawnListParam*>(v0_9)->getState() == 2) {
                                        goto region_100557;
                                    } else {
                                        if ((sCraftManager::mpInstance)->mCraftCtrl.sCraftManager::cCraftPawnCtrl::isCraftPawn(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_9) + 8))) {
                                            goto region_100557;
                                        } else {
                                            if (((mAttr >> 8) & 1u) != 0) {
                                                if (!(sCraftManager::mpInstance)->mCraftCtrl.sCraftManager::cCraftPawnCtrl::isCreatePawn(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_9) + 8))) {
                                                    goto region_100557;
                                                }
                                            }
                                            v1_0 = mAttr;
                                        }
                                    }
                                }
                                if ((v1_0 & 16u) != 0) {
                                    if ((sCraftManager::mpInstance)->mCraftCtrl.sCraftManager::cCraftPawnCtrl::getProgressStatus(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_9) + 8)) != 0) {
                                        return;
                                    }
                                } else {
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        return;
    }
    region_100557:;
    pParts->attr = 1;
}

MtObject* cMenuMyPawnList::MyDTI::newInstance() const {
    return new (16u) cMenuMyPawnList;
}

const MtDTI& cMenuOnlineShop::getDTI() const {
    return cMenuOnlineShop::DTI;
}

void cMenuOnlineShop::initMenuOnlineShop(u32 moveline) {
    initMenu();
    mMenuRno[RNO_BASE] = RNO_ONLINESHOP;
    mUseGUIMenu = false;
    
    uGUIGPShop* const pGUI = new (16u) uGUIGPShop;
    if (pGUI != nullptr) {
        mUseGUIMenu = true;
        mpGUIMenu = pGUI;
        pGUI->setStartType(uGUIGPShop::SHOPMENU_CHARGE);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(moveline), mpGUIMenu, sUnitExt::GPT_UI_SUB);
    }
}

nMenu::MENU_RET cMenuOnlineShop::moveMenuOnlineShop() {
    moveMenu();
    cCursor cursor;
    s32& baseRno = mMenuRno[RNO_BASE];
    switch (baseRno) {
    case RNO_ONLINESHOP:
        if (mpGUIMenu != nullptr && mpGUIMenu->mResult == uGUIBase::RESULT_EXIT) {
            if (sItemManager::getInstance()->getGp() != 0) {
                return nMenu::MENU_RET_EXIT;
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
        }
        break;
    case RNO_ERROR:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_FAILED;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuOnlineShop::MyDTI::newInstance() const {
    return new (16u) cMenuOnlineShop;
}

const MtDTI& cMenuPartyList::getDTI() const {
    return cMenuPartyList::DTI;
}

void cMenuPartyList::initPartyList(uGUIBase* pGUIRefMenu) {
    initMenu();
    mMenuRno[0] = 0;
    mSearchSetting.setDefaultData();
    mSearchSetting.initSearchFilter(0);
    cNetGameServer* v0_10 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_10->mPartyListInfoVec.mLength != 0) {
        u32 v0_0 = v0_10->mPartyListInfoVec.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_10->mPartyListInfoVec.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_10->mPartyListInfoVec.mpArray[i0_3];
                v1_0 = v0_10->mPartyListInfoVec.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_10->mPartyListInfoVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_10->mPartyListInfoVec.mpArray));
    }
    v0_10->mPartyListInfoVec.mpArray = nullptr;
    v0_10->mPartyListInfoVec.mBufsiz = 0;
    v0_10->mPartyListInfoVec.mLength = 0;
    mFirst = true;
    cMenuSupportList* t0 = setupSupportList(256u, 14u, 16u);
    if (t0 != nullptr) {
        t0->addBelowMenu(14);
        t0->addBelowMenu(15);
    }
    setRefGUI(pGUIRefMenu, true);
}

__attribute__((weak)) nMenu::MENU_RET cMenuPartyList::movePartyList() {
    DDON_STUB("cMenuPartyList::movePartyList")
    return {};
}

void cMenuPartyList::exitMenu() {
    cNetGameServer* v0_8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_8->mPartyListInfoVec.mLength != 0) {
        u32 v0_0 = v0_8->mPartyListInfoVec.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mPartyListInfoVec.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_8->mPartyListInfoVec.mpArray[i0_3];
                v1_0 = v0_8->mPartyListInfoVec.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_8->mPartyListInfoVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mPartyListInfoVec.mpArray));
    }
    v0_8->mPartyListInfoVec.mpArray = nullptr;
    v0_8->mPartyListInfoVec.mBufsiz = 0;
    v0_8->mPartyListInfoVec.mLength = 0;
    this->cMenuBase::exitMenu();
}

void cMenuPartyList::updatePtr() {
    cMenuBase::updatePtr();
}

bool cMenuPartyList::isEnableSimplePartyReq() {
    unsigned long v0_0;
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 136)) != 0) {
        v0_0 = (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 136)) + 40ul;
    } else {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 128)) != 0) {
            v0_0 = (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 128)) + 40ul;
        } else {
            v0_0 = reinterpret_cast<unsigned long>(&mMenuNum);
        }
    }
    bool v1_0;
    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0) + 0)) != 0) {
        v1_0 = isEnableMenu(15);
    } else {
        v1_0 = false;
    }
    return v1_0;
}

void cMenuPartyList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 15) {
        return;
    }
    pParts->attr = 1;
    if (sQuestManagerExt::getInstance()->isEnableParty_Invite()) {
        if (sArea::getInstance()->mpArea[2] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sArea::getInstance()->mpArea[2]) + 350)) == 0) {
                if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
                            pParts->param = 4;
                        } else {
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getPartySpaceNum() > 0) {
                                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                                    pParts->param = 6;
                                } else {
                                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyInvited()) {
                                        pParts->param = 7;
                                    } else {
                                        pParts->attr = 0;
                                    }
                                }
                            } else {
                                pParts->param = 5;
                            }
                        }
                    } else {
                        pParts->param = 3;
                    }
                } else {
                    pParts->param = 2;
                }
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
                        pParts->param = 4;
                    } else {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getPartySpaceNum() > 0) {
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                                pParts->param = 6;
                            } else {
                                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyInvited()) {
                                    pParts->param = 7;
                                } else {
                                    pParts->attr = 0;
                                }
                            }
                        } else {
                            pParts->param = 5;
                        }
                    }
                } else {
                    pParts->param = 3;
                }
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
                    pParts->param = 4;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getPartySpaceNum() > 0) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                            pParts->param = 6;
                        } else {
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyInvited()) {
                                pParts->param = 7;
                            } else {
                                pParts->attr = 0;
                            }
                        }
                    } else {
                        pParts->param = 5;
                    }
                }
            } else {
                pParts->param = 3;
            }
        }
    } else {
        pParts->param = 1;
    }
}

bool cMenuPartyList::checkListFilter(u32 sortListIndex) {
    if ((sortListIndex < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyListInfoVec.mLength) && static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyReqOk(static_cast<s32>(sortListIndex), false, false)) {
        return true;
    }
    return false;
}

MtObject* cMenuPartyList::MyDTI::newInstance() const {
    return new (16u) cMenuPartyList;
}

const MtDTI& cMenuPartyListMemberInfo::getDTI() const {
    return cMenuPartyListMemberInfo::DTI;
}

__attribute__((weak)) void cMenuPartyListMemberInfo::initPartyListMemberInfo(MtTypedArray<CDataPartyMember>* pInfo, u32 prio) {
    DDON_STUB("cMenuPartyListMemberInfo::initPartyListMemberInfo")
    /* stub */
}

MtObject* cMenuPartyListMemberInfo::MyDTI::newInstance() const {
    return new (16u) cMenuPartyListMemberInfo;
}

const MtDTI& cMenuPartyManager::getDTI() const {
    return cMenuPartyManager::DTI;
}

void cMenuPartyManager::initPartyManager(cMenuPartyManager::PARTY_MANAGER_TAB tab, bool isShortCut) {
    initMenu();
    mMenuCursor[PARTY_MANAGER_CURSOR_TAB_SELECT] = tab;
    memset(mMenuRno, 0, sizeof(s32) * PARTY_MANAGER_TAB_MAX);
    mIsShortCut = isShortCut;
    // workaround
    const volatile u64& group = DEFAULT_GUI_GROUP;
    mpGUIMenu = registerGUI(uGUIPartyList::DTI, sUnitExt::ML_UI_AREA2, group);
}

__attribute__((weak)) nMenu::MENU_RET cMenuPartyManager::movePartyManager() {
    DDON_STUB("cMenuPartyManager::movePartyManager")
    return {};
}

void cMenuPartyManager::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuPartyManager::MyDTI::newInstance() const {
    return new (16u) cMenuPartyManager;
}

const MtDTI& cMenuPartyMemberList::getDTI() const {
    return cMenuPartyMemberList::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuPartyMemberList::movePartyMemberList() {
    DDON_STUB("cMenuPartyMemberList::movePartyMemberList")
    return {};
}

bool cMenuPartyMemberList::isPartyMember(s32 cursorIndex) {
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
        if (mpList == nullptr) {
            if (mpMenu != nullptr) {
                return static_cast<unsigned int>(mpMenu->getMenuId(cursorIndex)) <= 7;
            } else {
                if (static_cast<unsigned int>(cursorIndex) < mMenuNum) {
                    if (mpMenuList != nullptr) {
                        return static_cast<unsigned int>(mpMenuList[(cursorIndex <= -1) ? 0 : cursorIndex]) <= 7;
                    }
                }
                return true;
            }
        } else {
            return static_cast<unsigned int>(mpList->getMenuId(cursorIndex)) <= 7;
        }
    } else {
        return true;
    }
}

bool cMenuPartyMemberList::isReqMember(s32 cursorIndex) {
    s32 menuId = getMenuId(cursorIndex);
    if (menuId >= REQ_TOP && menuId <= REQ_END) {
        return true;
    }
    return false;
}

s32 cMenuPartyMemberList::getPartyMemberIndex(s32 cursorIndex) {
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
        if (mpList == nullptr) {
            if (mpMenu != nullptr) {
                return mpMenu->getMenuId(cursorIndex);
            } else {
                if (static_cast<unsigned int>(cursorIndex) < mMenuNum) {
                    if (mpMenuList != nullptr) {
                        return mpMenuList[(cursorIndex <= -1) ? 0 : cursorIndex];
                    }
                }
                return 0;
            }
        } else {
            return mpList->getMenuId(cursorIndex);
        }
    } else {
        return 0;
    }
}

s32 cMenuPartyMemberList::getReqMemberIndex(s32 cursorIndex) {
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
        if (mpList == nullptr) {
            if (mpMenu != nullptr) {
                return mpMenu->getMenuId(cursorIndex) - 8;
            } else {
                if (static_cast<unsigned int>(cursorIndex) < mMenuNum) {
                    if (mpMenuList != nullptr) {
                        return mpMenuList[(cursorIndex <= -1) ? 0 : cursorIndex] - 8;
                    }
                }
                return -8;
            }
        } else {
            return mpList->getMenuId(cursorIndex) - 8;
        }
    } else {
        return -8;
    }
}

void cMenuPartyMemberList::updatePtr() {
    cMenuBase::updatePtr();
}

bool cMenuPartyMemberList::isEnableLeaveParty() {
    const nMenu::MENU_PARTS& parts = getMenuParts(getIndexFromMenuId(LEAVE_PARTY));
    if (sMenu::getInstance()->isMaskMenu(parts)) {
        return false;
    }
    return true;
}

void cMenuPartyMemberList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if ((menuId & -8) == 8) {
        return;
    }
    if (static_cast<unsigned int>(menuId) > 7) {
        if (menuId == 17) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true) <= 1) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
                    if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
                        pParts->attr = 1;
                        pParts->param = 2;
                    } else {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                            pParts->attr = 1;
                            pParts->param = 3;
                        } else {
                            if (!static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
                                if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
                                    pParts->attr = 1;
                                    pParts->param = 4;
                                }
                            } else {
                                pParts->attr = 1;
                                pParts->param = 4;
                            }
                        }
                    }
                } else {
                    pParts->attr = 1;
                    pParts->param = 1;
                }
            } else {
                if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
                    pParts->attr = 1;
                    pParts->param = 2;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                        pParts->attr = 1;
                        pParts->param = 3;
                    } else {
                        if (!static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow()) {
                            if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
                                pParts->attr = 1;
                                pParts->param = 4;
                            }
                        } else {
                            pParts->attr = 1;
                            pParts->param = 4;
                        }
                    }
                }
            }
        }
    }
}

bool cMenuPartyMemberList::callbackCheckCloseDialog() {
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getGameSessionMemberNum(true) == 1) && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return true;
    }
    return sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE;
}

MtObject* cMenuPartyMemberList::MyDTI::newInstance() const {
    return new (16u) cMenuPartyMemberList;
}

const MtDTI& cMenuPartyReq::getDTI() const {
    return cMenuPartyReq::DTI;
}

void cMenuPartyReq::initPartyReq(CDataClientPartyListInfo* pInfo, u32 characterId, CHAR_NAME* pCharacterName) {
    initMenu();
    mMenuRno[0] = 0;
    mpPartyReqInfo = pInfo;
    mCharacterId = characterId;
    mCharacterName.clearName();
    if (pCharacterName != nullptr) {
        mCharacterName.clearName();
        snprintf(&mCharacterName.mFirstName[0], 13ul, "%s", pCharacterName);
        snprintf(&mCharacterName.mLastName[0], 9ul, "%s", &pCharacterName->mLastName[0]);
    } else {
        if (mpPartyReqInfo != nullptr) {
            snprintf(&mCharacterName.mFirstName[0], 13ul, "%s", mpPartyReqInfo->m_LeaderBaseInfo.m_CharacterName.m_wstrFirstName.ptr());
            snprintf(&mCharacterName.mLastName[0], 9ul, "%s", mpPartyReqInfo->m_LeaderBaseInfo.m_CharacterName.m_wstrLastName.ptr());
        }
    }
    setupDialogFlow(0u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuPartyReq::movePartyReq() {
    DDON_STUB("cMenuPartyReq::movePartyReq")
    return {};
}

MtObject* cMenuPartyReq::MyDTI::newInstance() const {
    return new (16u) cMenuPartyReq;
}

const MtDTI& cMenuPawnDelete::getDTI() const {
    return cMenuPawnDelete::DTI;
}

nMenu::MENU_RET cMenuPawnDelete::movePawnDelete() {
    moveMenu();
    u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
    if (v0_0 != 0) {
        u32 v0_1 = mPawnId;
        MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
        for (unsigned int i0_3 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_3)]) + 8)) == v0_1) {
                mpPawnParam = static_cast<cPawnListParam*>(v0_2[static_cast<int>(i0_3)]);
                if (mpPawnParam != nullptr) {
                    if (mMenuRno[0] == 0) {
                        if (mpDialogFlow != nullptr) {
                            cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
                            switch (t0) {
                                case cMenuDialogFlow::RET_DLG_SET_DLG:
                                {
                                    s32 t1 = sItemManager::getInstance()->getEquipItemToTotalBagEmptySlotNum(mPawnId, static_cast<u8>(2));
                                    cMenuDialogFlow* t2 = getDialogFlow();
                                    if (t1 > -1) {
                                        MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 70u);
                                        MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                                        t2->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t3, 1, t4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                        mIsKeepEquip = true;
                                        getDialogFlow()->setMsgAnalyzerWork(0u, mpPawnParam->m_wstrName.ptr());
                                        return nMenu::MENU_RET_CONTINUE;
                                    } else {
                                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 313u);
                                        MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                                        t2->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t6, 1, t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                        mIsKeepEquip = false;
                                        getDialogFlow()->setMsgAnalyzerWork(0u, mpPawnParam->m_wstrName.ptr());
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                    break;
                                }
                                case cMenuDialogFlow::RET_DLG_CHOICE:
                                {
                                    if (getDialogFlow()->mChoice == 0) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->deleteMyPawn(static_cast<s32>(mpPawnParam->m_unSlotNo), mIsKeepEquip);
                                        getDialogFlow()->setComWait(60);
                                        return nMenu::MENU_RET_CONTINUE;
                                    } else {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                    break;
                                }
                                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                                {
                                    cMenuDialogFlow* t5 = getDialogFlow();
                                    t5->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 71u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                    getDialogFlow()->setMsgAnalyzerWork(0u, mpPawnParam->m_wstrName.ptr());
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                                case cMenuDialogFlow::RET_DLG_EXIT:
                                {
                                    return nMenu::MENU_RET_EXIT;
                                }
                                case cMenuDialogFlow::RET_DLG_NULL:
                                {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                                default:
                                {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            }
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_FAILED;
                }
            } else {
                if ((i0_3 + 1u) < v0_0) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    mpPawnParam = nullptr;
    return nMenu::MENU_RET_FAILED;
}

MtObject* cMenuPawnDelete::MyDTI::newInstance() const {
    return new (16u) cMenuPawnDelete;
}

const MtDTI& cMenuPawnFeedback::getDTI() const {
    return cMenuPawnFeedback::DTI;
}

__attribute__((weak)) void cMenuPawnFeedback::initPawnFeedback(nNet::FEEDBACK_TYPE type, nNet::stFeedbackData& feedback) {
    DDON_STUB("cMenuPawnFeedback::initPawnFeedback")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuPawnFeedback::movePawnFeedback() {
    DDON_STUB("cMenuPawnFeedback::movePawnFeedback")
    return {};
}

void cMenuPawnFeedback::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuPawnFeedback::MyDTI::newInstance() const {
    return new (16u) cMenuPawnFeedback;
}

const MtDTI& cMenuPawnHistory::getDTI() const {
    return cMenuPawnHistory::DTI;
}

void cMenuPawnHistory::exitMenu() {
    cNetGameServer* v0_8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_8->mPawnHistoryList.mLength != 0) {
        u32 v0_0 = v0_8->mPawnHistoryList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mPawnHistoryList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_8->mPawnHistoryList.mpArray[i0_3];
                v1_0 = v0_8->mPawnHistoryList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_8->mPawnHistoryList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mPawnHistoryList.mpArray));
    }
    v0_8->mPawnHistoryList.mpArray = nullptr;
    v0_8->mPawnHistoryList.mBufsiz = 0;
    v0_8->mPawnHistoryList.mLength = 0;
    this->cMenuBase::exitMenu();
}

MtObject* cMenuPawnHistory::MyDTI::newInstance() const {
    return new (16u) cMenuPawnHistory;
}

const MtDTI& cMenuPawnManageMenu::getDTI() const {
    return cMenuPawnManageMenu::DTI;
}

void cMenuPawnManageMenu::initPawnManageMenu() {
    initMenu();
    mMenuRno[PAWN_MANAGE_MENU_RNO_BASE] = MOVE_PAWN_MANAGE_MENU_RNO_INIT;
    setupSupportMenu(PAWN_MANAGE_MENU_MAX, true, true);
    
    uGUIPopTopSel* const gui = new (16u) uGUIPopTopSel(false, 0u);
    if (gui != nullptr) {
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(gui) + 0xa94) = uGUIPopTopSel::MODE_RIM_STONE;
        static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(gui);
        mpGUIMenu = gui;
        mUseGUIMenu = true;
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::RIM_STONE, sGUIExt::SHOPTITLE_TYPE::RIM_SP);
    }
}

nMenu::MENU_RET cMenuPawnManageMenu::movePawnManageMenu() {
    moveMenu();
    if (mUseGUIMenu && static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu == nullptr) {
        return nMenu::MENU_RET_EXIT;
    }
    s32& baseRno = mMenuRno[PAWN_MANAGE_MENU_RNO_BASE];
    switch (baseRno) {
    case MOVE_PAWN_MANAGE_MENU_RNO_INIT:
        if (isUseGUI()) {
            uGUIPopTopSel* const gui = static_cast<uGUIPopTopSel*>(getGUI());
            if (gui != nullptr) {
                if (!gui->isEndLoadResource()) {
                    break;
                }
                if (!gui->mIsBegin) {
                    gui->begin();
                    break;
                }
            }
        }
        baseRno = MOVE_PAWN_MANAGE_MENU_RNO_MENU;
    case MOVE_PAWN_MANAGE_MENU_RNO_MENU:
        moveSupportMenu(-1);
        if (isCancel(0)) {
            return nMenu::MENU_RET_EXIT;
        }
        if (isDecideMenu(0, 0)) {
            switch (getMenuId(-1)) {
            case PAWN_MANAGE_MENU_RENTAL:
                baseRno = MOVE_PAWN_MANAGE_MENU_RNO_MANAGER;
                sMenu::getInstance()->getMenuPawnManager()->initPawnManager(cMenuPawnManager::PAWN_MANAGER_TAB_SEARCH);
                break;
            case PAWN_MANAGE_MENU_MAIN:
                baseRno = MOVE_PAWN_MANAGE_MENU_RNO_MANAGER;
                sMenu::getInstance()->getMenuPawnManager()->initPawnManager(cMenuPawnManager::PAWN_MANAGER_TAB_MAIN);
                break;
            case PAWN_MANAGE_MENU_SUPPORT:
                baseRno = MOVE_PAWN_MANAGE_MENU_RNO_MANAGER;
                sMenu::getInstance()->getMenuPawnManager()->initPawnManager(cMenuPawnManager::PAWN_MANAGER_TAB_SUPPORT);
                break;
            case PAWN_MANAGE_MENU_REVIVE:
                baseRno = MOVE_PAWN_MANAGE_MENU_RNO_MANAGER;
                sMenu::getInstance()->getMenuPawnManager()->initPawnManager(cMenuPawnManager::PAWN_MANAGER_TAB_LOST);
                break;
            }
            if (isUseGUI()) {
                uGUIPopTopSel* const gui = static_cast<uGUIPopTopSel*>(getGUI());
                if (gui != nullptr) {
                    gui->stay();
                }
            }
        }
        break;
    case MOVE_PAWN_MANAGE_MENU_RNO_MANAGER:
        switch (sMenu::getInstance()->getMenuPawnManager()->movePawnManager()) {
        case nMenu::MENU_RET_CANCEL:
        case nMenu::MENU_RET_EXIT:
            baseRno = MOVE_PAWN_MANAGE_MENU_RNO_MENU;
            if (isUseGUI()) {
                uGUIPopTopSel* const gui = static_cast<uGUIPopTopSel*>(getGUI());
                if (gui != nullptr) {
                    gui->restart();
                }
            }
            break;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuPawnManageMenu::exitMenu() {
    if (mUseGUIMenu) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuPawnManageMenu::MyDTI::newInstance() const {
    return new (16u) cMenuPawnManageMenu;
}

const MtDTI& cMenuPawnManager::getDTI() const {
    return cMenuPawnManager::DTI;
}

void cMenuPawnManager::initPawnManager(s32 initTab) {
    initMenu();
    mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] = initTab;
    memset(mMenuRno, 0, sizeof(s32) * PAWN_MANAGER_TAB_MAX);
    mTabNum = PAWN_MANAGER_TAB_MAX;
    if (!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_PAWN_REVIVE_BY_RIM)) {
        mTabNum--;
    }
    // workaround
    const volatile u64& group = DEFAULT_GUI_GROUP;
    mpGUIMenu = registerGUI(uGUIRimStone::DTI, sUnitExt::ML_UI_AREA2, group);
}

nMenu::MENU_RET cMenuPawnManager::movePawnManager() {
    cMenuBase::moveMenu();
    setBusy(true);
    
    s32& baseRno = mMenuRno[PAWN_MANAGER_RNO_BASE];
    switch (baseRno) {
        case RNO_INIT:
            baseRno = RNO_WAIT;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsOnceNgErrorDialog(69u, true);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentedPawnList();
        case RNO_WAIT:
            switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(69u)) {
                case sNetworkExt::NET_STAT_REQ:
                    break;
                case sNetworkExt::NET_STAT_ERROR:
                    baseRno = isUseGUI() ? RNO_WAIT_GUI : RNO_TAB_SELECT;
                    break;
                default:
                    baseRno = isUseGUI() ? RNO_WAIT_GUI : RNO_TAB_SELECT;
                    break;
            }
            break;
        case RNO_WAIT_GUI:
            if (uGUIRimStone::Show(getGUI())) {
                baseRno = RNO_TAB_SELECT;
            }
            break;
        case RNO_TAB_SELECT: {
            cMenuBase* pCurrentMenu = nullptr;
            switch (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT]) {
                case PAWN_MANAGER_TAB_SEARCH:
                    pCurrentMenu = sMenu::getInstance()->getMenuPawnSearch();
                    break;
                case PAWN_MANAGER_TAB_MAIN:
                    pCurrentMenu = sMenu::getInstance()->getMenuMyPawnList();
                    break;
                case PAWN_MANAGER_TAB_SUPPORT:
                    pCurrentMenu = sMenu::getInstance()->getMenuRentalPawnList();
                    break;
                case PAWN_MANAGER_TAB_LOST:
                    pCurrentMenu = sMenu::getInstance()->getMenuLostPawnList();
                    break;
            }
            if (pCurrentMenu == nullptr || !pCurrentMenu->isBusy()) {
                updateCursorTab(mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT], mTabNum);
            }
    
            s32& pawnSearchRno = mMenuRno[PAWN_MANAGER_RNO_SEARCH];
            s32& mainPawnRno = mMenuRno[PAWN_MANAGER_RNO_MAIN];
            s32& supportPawnRno = mMenuRno[PAWN_MANAGER_RNO_SUPPORT];
            s32& lostPawnRno = mMenuRno[PAWN_MANAGER_RNO_LOST];
    
            switch (pawnSearchRno) {
                case TAB_MENU_RNO_INIT:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_SEARCH) {
                        pawnSearchRno = TAB_MENU_RNO_MOVE;
                        sMenu::getInstance()->getMenuPawnSearch()->initPawnSearch();
                    }
                    break;
                case TAB_MENU_RNO_MOVE:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_SEARCH) {
                        supportPawnRno = TAB_MENU_RNO_INIT;
                        switch (sMenu::getInstance()->getMenuPawnSearch()->movePawnSearch()) {
                            case nMenu::MENU_RET_SUCCESS:
                            case nMenu::MENU_RET_CANCEL:
                            case nMenu::MENU_RET_EXIT:
                                return nMenu::MENU_RET_EXIT;
                            default:
                                break;
                        }
                    } else {
                        sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuPawnSearch());
                    }
                    break;
            }
    
            switch (mainPawnRno) {
                case TAB_MENU_RNO_INIT:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_MAIN) {
                        mainPawnRno = TAB_MENU_RNO_MOVE;
                        sMenu::getInstance()->getMenuMyPawnList()->initMyPawnList(0x80u, 0, 0u);
                    }
                    break;
                case TAB_MENU_RNO_MOVE:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_MAIN) {
                        switch (sMenu::getInstance()->getMenuMyPawnList()->moveMyPawnList()) {
                            case nMenu::MENU_RET_FAILED:
                            case nMenu::MENU_RET_CANCEL:
                                return nMenu::MENU_RET_EXIT;
                            default:
                                break;
                        }
                    } else {
                        sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuMyPawnList());
                    }
                    break;
            }
    
            switch (supportPawnRno) {
                case TAB_MENU_RNO_INIT:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_SUPPORT) {
                        supportPawnRno = TAB_MENU_RNO_MOVE;
                        sMenu::getInstance()->getMenuRentalPawnList()->initRentalPawnList(cMenuRentalPawnList::RENTAL_PAWN_LIST_IN_PAWN_MANAGER, 0, cMenuRentalPawnList::RENTAL_PAWN_LIST_ATTR_NONE);
                    }
                    break;
                case TAB_MENU_RNO_MOVE:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_SUPPORT) {
                        switch (sMenu::getInstance()->getMenuRentalPawnList()->moveRentalPawnList()) {
                            case nMenu::MENU_RET_FAILED:
                            case nMenu::MENU_RET_CANCEL:
                            case nMenu::MENU_RET_EXIT:
                                return nMenu::MENU_RET_EXIT;
                            default:
                                break;
                        }
                    } else {
                        sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuRentalPawnList());
                    }
                    break;
            }
    
            switch (lostPawnRno) {
                case TAB_MENU_RNO_INIT:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_LOST) {
                        lostPawnRno = TAB_MENU_RNO_MOVE;
                        cMenuLostPawnList* pLostPawnList = sMenu::getInstance()->getMenuLostPawnList();
                        pLostPawnList->initMenu();
                        pLostPawnList->mMenuRno[cMenuLostPawnList::LOST_PAWN_LIST_RNO_BASE] = cMenuLostPawnList::RNO_INIT;
                        pLostPawnList->mLostPawnListType = cMenuLostPawnList::LOST_PAWN_LIST_TYPE_REVIVE;
                        pLostPawnList->setupSupportList(256u, 10u, 0u);
                        pLostPawnList->setRefGUI(sMenu::getInstance()->getMenuPawnManager()->getGUI(), true);
                    }
                    break;
                case TAB_MENU_RNO_MOVE:
                    if (mMenuCursor[PAWN_MANAGER_CURSOR_TAB_SELECT] == PAWN_MANAGER_TAB_LOST) {
                        switch (sMenu::getInstance()->getMenuLostPawnList()->moveLostPawnList()) {
                            case nMenu::MENU_RET_FAILED:
                            case nMenu::MENU_RET_CANCEL:
                            case nMenu::MENU_RET_EXIT:
                                return nMenu::MENU_RET_EXIT;
                            default:
                                break;
                        }
                    } else {
                        sMenu::getInstance()->updateMenu(sMenu::getInstance()->getMenuLostPawnList());
                    }
                    break;
            }
    
            setBusy(pCurrentMenu != nullptr && pCurrentMenu->isBusy());
            break;
        }
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuPawnManager::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuPawnManager::MyDTI::newInstance() const {
    return new (16u) cMenuPawnManager;
}

const MtDTI& cMenuPawnPoint::getDTI() const {
    return cMenuPawnPoint::DTI;
}

__attribute__((weak)) void cMenuPawnPoint::initPawnPoint(u32 pawnId) {
    DDON_STUB("cMenuPawnPoint::initPawnPoint")
    /* stub */
}

nMenu::MENU_RET cMenuPawnPoint::movePawnPoint() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
        case 0:
            baseRno = 1;
            break;
        case 1:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSupportPointRateList();
            baseRno = 2;
            break;
        case 2:
            switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_SUPPORT_POINT_GET_RATE_LIST)) {
                case sNetworkExt::NET_STAT_ERROR:
                    baseRno = 9;
                    break;
                case sNetworkExt::NET_STAT_SUCCESS:
                    baseRno = 3;
                    break;
                default:
                    break;
            }
            break;
        case 3:
            if (mpGUIMenu != nullptr) {
                mpGUIMenu->setGUIMove(true);
                baseRno = 5;
            } else {
                baseRno = 8;
            }
            break;
        case 4:
            if (mpGUIMenu != nullptr) {
                mpGUIMenu->setGUIMove(true);
                uGUIPopPawnPoint* pGUIPPP = static_cast<uGUIPopPawnPoint*>(mpGUIMenu);
                if (pGUIPPP != nullptr) {
                    pGUIPPP->resetEdit();
                }
                baseRno = 5;
            } else {
                baseRno = 8;
            }
            break;
        case 5:
            if (isCancel(5)) {
                baseRno = 8;
            }
            if (isDecide()) {
                if (mpGUIMenu != nullptr) {
                    mpGUIMenu->setGUIMove(false);
                    baseRno = 6;
                } else {
                    baseRno = 8;
                }
            }
            if (mpGUIMenu != nullptr && mpGUIMenu->getResult() == uGUIBase::RESULT_EXIT) {
                baseRno = 8;
            }
            break;
        case 6:
            resetDialogFlow(7);
            baseRno = 7;
            break;
        case 7:
            switch (moveDialogFlow()) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                    if (mpGUIMenu != nullptr) {
                        uGUIPopPawnPoint* pGUIPPP = static_cast<uGUIPopPawnPoint*>(mpGUIMenu);
                        MT_CHAR str[512] = {};
                        u32 analyze[10] = {};
                        u32 analyzeNum = pGUIPPP->getConfirmationMessage(str, analyze);
                        getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, str, 0,
                                                   static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                                                   static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2),
                                                   nullptr, nullptr, false);
                        for (u32 i = 0; i < analyzeNum; i++) {
                            getDialogFlow()->setMsgAnalyzerWork(i, analyze[i]);
                        }
                    } else {
                        baseRno = 8;
                    }
                    break;
                case cMenuDialogFlow::RET_DLG_CHOICE:
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->useSupportPoint(mUseSupportPointVec);
                        getDialogFlow()->setComWait(cNetGameServer::COM_SUPPORT_POINT_USE);
                    } else {
                        baseRno = 3;
                    }
                    break;
                case cMenuDialogFlow::RET_DLG_SET_RESULT: {
                    MT_CHAR str[512] = {};
                    if (mpGUIMenu == nullptr) {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    uGUIPopPawnPoint* pGUIPPP = static_cast<uGUIPopPawnPoint*>(mpGUIMenu);
                    u32 analyze[10] = {};
                    u32 analyzeNum = pGUIPPP->getResultMessage(str, analyze);
                    getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, str, 0, nullptr, nullptr, nullptr, nullptr, false);
                    for (u32 i = 0; i < analyzeNum; i++) {
                        getDialogFlow()->setMsgAnalyzerWork(i, analyze[i]);
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_EXIT:
                    baseRno = 4;
                    break;
                case cMenuDialogFlow::RET_DLG_NULL:
                    baseRno = 3;
                    break;
                case cMenuDialogFlow::RET_DLG_ERROR:
                    return nMenu::MENU_RET_FAILED;
                case cMenuDialogFlow::RET_DLG_CONTINUE:
                    break;
            }
            break;
        case 8:
            return nMenu::MENU_RET_CANCEL;
        case 9:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                return nMenu::MENU_RET_FAILED;
            }
            break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuPawnPoint::MyDTI::newInstance() const {
    return new (16u) cMenuPawnPoint;
}

const MtDTI& cMenuPawnRental::getDTI() const {
    return cMenuPawnRental::DTI;
}

nMenu::MENU_RET cMenuPawnRental::movePawnRental() {
    moveMenu();
    cCursor cursor;
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG:
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 33), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2),
                nullptr, nullptr, false);
            getDialogFlow()->setMsgAnalyzerWork(0, mpPawnParam->m_wstrName.ptr());
            break;
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice != 0) {
                return nMenu::MENU_RET_CANCEL;
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->rentRegisterdPawn(mSlotNo, mpPawnParam->m_nPawnId, mpPawnParam->m_ullUpdated, mpPawnParam->m_unRentalCost);
            getDialogFlow()->setComWait(cNetGameServer::COM_RENT_REGISTERED_PAWN);
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT:
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 34), 0,
                nullptr, nullptr, nullptr, nullptr, false);
            getDialogFlow()->setMsgAnalyzerWork(0, mpPawnParam->m_wstrName.ptr());
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSECmn(306);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setIsOnceNgErrorDialog(69, true);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentedPawnList();
            break;
        case cMenuDialogFlow::RET_DLG_EXIT:
            baseRno = 1;
            break;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        }
        break;
    case 1:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(69) != sNetworkExt::NET_STAT_REQ) {
            return nMenu::MENU_RET_EXIT;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

MtObject* cMenuPawnRental::MyDTI::newInstance() const {
    return new (16u) cMenuPawnRental;
}

const MtDTI& cMenuPawnReqList::getDTI() const {
    return cMenuPawnReqList::DTI;
}

nMenu::MENU_RET cMenuPawnReqList::movePawnReqList() {
    // Approximate from the ELF
    moveMenu();
    MtObject* v17_3;
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            mSaveSlot = 1;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 1:
        {
            if (mPawnReqListType == 1) {
                mMenuRno[0] = 3;
                (sMenu::mpInstance)->mRentalPawnList.cMenuRentalPawnList::initRentalPawnList(1, static_cast<s32>(mSaveSlot - 1u), 2);
                return nMenu::MENU_RET_CONTINUE;
            } else {
                if (mPawnReqListType != 0) {
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    mMenuRno[0] = 2;
                    (sMenu::mpInstance)->mMyPawnList.cMenuMyPawnList::initMyPawnList(13u, static_cast<s32>(mSaveSlot - 1u), 1u);
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
            break;
        }
        case 2:
        {
            nMenu::MENU_RET v8_0 = sMenu::getInstance()->mMyPawnList.moveMyPawnList();
            if (static_cast<unsigned int>(v8_0 - 2) <= 1) {
                return nMenu::MENU_RET_EXIT;
            } else {
                if (v8_0 == nMenu::MENU_RET_FAILED) {
                    return nMenu::MENU_RET_EXIT;
                }
                if (v8_0 != nMenu::MENU_RET_SUCCESS) {
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    sMenu* t0 = sMenu::getInstance();
                    cNetGameServer* v11_9 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer();
                    cMenuSupportMenu* v11_4;
                    s32 v12_0;
                    if (!t0->checkMoveMenu(static_cast<cMenuBase*>(&t0->mMyPawnList), false)) {
                        v12_0 = 0;
                        goto region_ffcf4;
                    } else {
                        if (t0->mMyPawnList.mpList != nullptr) {
                            v11_4 = t0->mMyPawnList.mpList;
                        } else {
                            if (t0->mMyPawnList.mpMenu == nullptr) {
                                v12_0 = 0;
                                goto region_ffcf4;
                            } else {
                                v11_4 = t0->mMyPawnList.mpMenu;
                            }
                        }
                    }
                    v12_0 = v11_4->getMenuId(-1);
                    region_ffcf4:;
                    u32 v13_11;
                    if (static_cast<unsigned int>(v12_0) >= v11_9->mMyPawnList.mLength) {
                        v13_11 = 0;
                    } else {
                        if (v11_9->mMyPawnList.getBuffer()[v12_0] == nullptr) {
                            v13_11 = 0;
                        } else {
                            v13_11 = static_cast<cPawnListParam*>(v11_9->mMyPawnList.getBuffer()[v12_0])->m_unSlotNo;
                        }
                    }
                    mSaveSlot = v13_11;
                    cNetGameServer* v14_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
                    u32 v14_0 = v14_1->mMyPawnList.mLength;
                    if (v14_0 == 0) {
                        return nMenu::MENU_RET_SUCCESS;
                    }
                    MtObject* * v15_1 = v14_1->mMyPawnList.getBuffer();
                    for (unsigned int i15_2 = 0;;) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v15_1[static_cast<int>(i15_2)]) + 12)) == v13_11) {
                            v17_3 = v15_1[static_cast<int>(i15_2)];
                            MtTypedArray<cPawnListParam>& list = static_cast<MtTypedArray<cPawnListParam>&>(*v17_3);
                            (sCraftManager::mpInstance)->mCraftCtrl.sCraftManager::cCraftPawnCtrl::setCraftSupportPawnId(list.::MtArray::mLength);
                            return nMenu::MENU_RET_SUCCESS;
                        } else {
                            if ((i15_2 + 1u) < v14_0) {
                                i15_2 += 1u;
                            } else {
                                return nMenu::MENU_RET_SUCCESS;
                            }
                        }
                    }
                }
            }
            break;
        }
        case 3:
        {
            nMenu::MENU_RET v0_0 = sMenu::getInstance()->mRentalPawnList.moveRentalPawnList();
            if (static_cast<unsigned int>(v0_0 - 2) <= 1) {
                return nMenu::MENU_RET_EXIT;
            } else {
                if (v0_0 != nMenu::MENU_RET_SUCCESS) {
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    sMenu* t1 = sMenu::getInstance();
                    cNetGameServer* v2_9 = static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer();
                    cMenuSupportMenu* v2_4;
                    s32 v3_0;
                    if (!t1->checkMoveMenu(static_cast<cMenuBase*>(&t1->mRentalPawnList), false)) {
                        v3_0 = 0;
                        goto region_ffde8;
                    } else {
                        if (t1->mRentalPawnList.mpList != nullptr) {
                            v2_4 = t1->mRentalPawnList.mpList;
                        } else {
                            if (t1->mRentalPawnList.mpMenu == nullptr) {
                                v3_0 = 0;
                                goto region_ffde8;
                            } else {
                                v2_4 = t1->mRentalPawnList.mpMenu;
                            }
                        }
                    }
                    v3_0 = v2_4->getMenuId(-1);
                    region_ffde8:;
                    u32 v4_11;
                    if (static_cast<unsigned int>(v3_0) >= v2_9->mRentedPawnList.mLength) {
                        v4_11 = 0;
                    } else {
                        if (v2_9->mRentedPawnList.getBuffer()[v3_0] == nullptr) {
                            v4_11 = 0;
                        } else {
                            v4_11 = static_cast<cPawnListParam*>(v2_9->mRentedPawnList.getBuffer()[v3_0])->m_unSlotNo;
                        }
                    }
                    mSaveSlot = v4_11;
                    cNetGameServer* v5_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
                    u32 v5_0 = v5_1->mRentedPawnList.mLength;
                    if (v5_0 == 0) {
                        return nMenu::MENU_RET_SUCCESS;
                    }
                    MtObject* * v6_1 = v5_1->mRentedPawnList.getBuffer();
                    for (unsigned int i6_2 = 0;;) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_1[static_cast<int>(i6_2)]) + 12)) == v4_11) {
                            v17_3 = v6_1[static_cast<int>(i6_2)];
                            MtTypedArray<cPawnListParam>& list = static_cast<MtTypedArray<cPawnListParam>&>(*v17_3);
                            (sCraftManager::mpInstance)->mCraftCtrl.sCraftManager::cCraftPawnCtrl::setCraftSupportPawnId(list.::MtArray::mLength);
                            return nMenu::MENU_RET_SUCCESS;
                        } else {
                            if ((i6_2 + 1u) < v5_0) {
                                i6_2 += 1u;
                            } else {
                                return nMenu::MENU_RET_SUCCESS;
                            }
                        }
                    }
                }
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

MtObject* cMenuPawnReqList::MyDTI::newInstance() const {
    return new (16u) cMenuPawnReqList;
}

const MtDTI& cMenuPawnReqMenu::getDTI() const {
    return cMenuPawnReqMenu::DTI;
}

__attribute__((weak)) void cMenuPawnReqMenu::initPawnReqMenu() {
    DDON_STUB("cMenuPawnReqMenu::initPawnReqMenu")
    /* stub */
}

nMenu::MENU_RET cMenuPawnReqMenu::movePawnReqMenu() {
    // Approximate from the ELF
    moveMenu();
    if (static_cast<unsigned int>(mMenuRno[0] - 2) <= 1) {
        if (mpGUIMenu == nullptr) {
            if (mpRefGUI == nullptr) {
                nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                if (t4 == nMenu::MENU_RET_SUCCESS) {
                    return nMenu::MENU_RET_EXIT;
                } else {
                    if (t4 == nMenu::MENU_RET_EXIT) {
                        if (mpGUIMenu != nullptr) {
                            if (mUseGUIMenu) {
                                return nMenu::MENU_RET_CANCEL;
                            }
                        } else {
                            if (mpRefGUI != nullptr) {
                                if (mUseGUIMenu) {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                            }
                        }
                        mMenuRno[0] = 1;
                    }
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                if (!mUseGUIMenu) {
                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                        return nMenu::MENU_RET_EXIT;
                    } else {
                        if (t4 == nMenu::MENU_RET_EXIT) {
                            if (mpGUIMenu != nullptr) {
                                if (mUseGUIMenu) {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                            } else {
                                if (mpRefGUI != nullptr) {
                                    if (mUseGUIMenu) {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                }
                            }
                            mMenuRno[0] = 1;
                        }
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    uGUICraft* pGUICraft = static_cast<uGUICraft*>(mpRefGUI);
                    if (pGUICraft == nullptr) {
                        nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                        if (t4 == nMenu::MENU_RET_SUCCESS) {
                            return nMenu::MENU_RET_EXIT;
                        } else {
                            if (t4 == nMenu::MENU_RET_EXIT) {
                                if (mpGUIMenu != nullptr) {
                                    if (mUseGUIMenu) {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                } else {
                                    if (mpRefGUI != nullptr) {
                                        if (mUseGUIMenu) {
                                            return nMenu::MENU_RET_CANCEL;
                                        }
                                    }
                                }
                                mMenuRno[0] = 1;
                            }
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        switch (mMenuRno[0]) {
                            case 2:
                            {
                                if (pGUICraft->mpTabCtrl == nullptr) {
                                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t4 == nMenu::MENU_RET_EXIT) {
                                            if (mpGUIMenu != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                if (mpRefGUI != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    if (pGUICraft->mpTabCtrl->mCurrentPos != 1) {
                                        nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                        if (t4 == nMenu::MENU_RET_SUCCESS) {
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            if (t4 == nMenu::MENU_RET_EXIT) {
                                                if (mpGUIMenu != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    if (mpRefGUI != nullptr) {
                                                        if (mUseGUIMenu) {
                                                            return nMenu::MENU_RET_CANCEL;
                                                        } else {
                                                            mMenuRno[0] = 1;
                                                            return nMenu::MENU_RET_CONTINUE;
                                                        }
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        (&sMenu::getInstance()->mPawnReqList)->exitMenu();
                                        sMenu* t3 = sMenu::getInstance();
                                        t3->mPawnReqList.initMenu();
                                        t3->mPawnReqList.mMenuCursor[0] = 0;
                                        t3->mPawnReqList.mMenuRno[0] = 0;
                                        t3->mPawnReqList.mPawnReqListType = 1;
                                        mMenuRno[0] = 3;
                                        nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                        if (t4 == nMenu::MENU_RET_SUCCESS) {
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            if (t4 == nMenu::MENU_RET_EXIT) {
                                                if (mpGUIMenu != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    if (mpRefGUI != nullptr) {
                                                        if (mUseGUIMenu) {
                                                            return nMenu::MENU_RET_CANCEL;
                                                        } else {
                                                            mMenuRno[0] = 1;
                                                            return nMenu::MENU_RET_CONTINUE;
                                                        }
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    }
                                }
                                break;
                            }
                            case 3:
                            {
                                if (pGUICraft->mpTabCtrl != nullptr) {
                                    if (pGUICraft->mpTabCtrl->mCurrentPos != 0) {
                                        nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                        if (t4 == nMenu::MENU_RET_SUCCESS) {
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            if (t4 == nMenu::MENU_RET_EXIT) {
                                                if (mpGUIMenu != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    if (mpRefGUI != nullptr) {
                                                        if (mUseGUIMenu) {
                                                            return nMenu::MENU_RET_CANCEL;
                                                        } else {
                                                            mMenuRno[0] = 1;
                                                            return nMenu::MENU_RET_CONTINUE;
                                                        }
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        (&sMenu::getInstance()->mPawnReqList)->exitMenu();
                                        sMenu* t0 = sMenu::getInstance();
                                        t0->mPawnReqList.initMenu();
                                        t0->mPawnReqList.mMenuCursor[0] = 0;
                                        t0->mPawnReqList.mMenuRno[0] = 0;
                                        t0->mPawnReqList.mPawnReqListType = 0;
                                        mMenuRno[0] = 2;
                                        nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                        if (t4 == nMenu::MENU_RET_SUCCESS) {
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            if (t4 == nMenu::MENU_RET_EXIT) {
                                                if (mpGUIMenu != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    if (mpRefGUI != nullptr) {
                                                        if (mUseGUIMenu) {
                                                            return nMenu::MENU_RET_CANCEL;
                                                        } else {
                                                            mMenuRno[0] = 1;
                                                            return nMenu::MENU_RET_CONTINUE;
                                                        }
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    }
                                } else {
                                    (&sMenu::getInstance()->mPawnReqList)->exitMenu();
                                    sMenu* t0 = sMenu::getInstance();
                                    t0->mPawnReqList.initMenu();
                                    t0->mPawnReqList.mMenuCursor[0] = 0;
                                    t0->mPawnReqList.mMenuRno[0] = 0;
                                    t0->mPawnReqList.mPawnReqListType = 0;
                                    mMenuRno[0] = 2;
                                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t4 == nMenu::MENU_RET_EXIT) {
                                            if (mpGUIMenu != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                if (mpRefGUI != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                }
                                break;
                            }
                            default:
                            {
                                nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                if (t4 == nMenu::MENU_RET_SUCCESS) {
                                    return nMenu::MENU_RET_EXIT;
                                } else {
                                    if (t4 == nMenu::MENU_RET_EXIT) {
                                        if (mpGUIMenu != nullptr) {
                                            if (mUseGUIMenu) {
                                                return nMenu::MENU_RET_CANCEL;
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            if (mpRefGUI != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            if (!mUseGUIMenu) {
                nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                if (t4 == nMenu::MENU_RET_SUCCESS) {
                    return nMenu::MENU_RET_EXIT;
                } else {
                    if (t4 == nMenu::MENU_RET_EXIT) {
                        if (mpGUIMenu != nullptr) {
                            if (mUseGUIMenu) {
                                return nMenu::MENU_RET_CANCEL;
                            }
                        } else {
                            if (mpRefGUI != nullptr) {
                                if (mUseGUIMenu) {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                            }
                        }
                        mMenuRno[0] = 1;
                    }
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                uGUICraft* pGUICraft = static_cast<uGUICraft*>(mpRefGUI);
                if (pGUICraft == nullptr) {
                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                        return nMenu::MENU_RET_EXIT;
                    } else {
                        if (t4 == nMenu::MENU_RET_EXIT) {
                            if (mpGUIMenu != nullptr) {
                                if (mUseGUIMenu) {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                            } else {
                                if (mpRefGUI != nullptr) {
                                    if (mUseGUIMenu) {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                }
                            }
                            mMenuRno[0] = 1;
                        }
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    switch (mMenuRno[0]) {
                        case 2:
                        {
                            if (pGUICraft->mpTabCtrl == nullptr) {
                                nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                if (t4 == nMenu::MENU_RET_SUCCESS) {
                                    return nMenu::MENU_RET_EXIT;
                                } else {
                                    if (t4 == nMenu::MENU_RET_EXIT) {
                                        if (mpGUIMenu != nullptr) {
                                            if (mUseGUIMenu) {
                                                return nMenu::MENU_RET_CANCEL;
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            if (mpRefGUI != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                }
                            } else {
                                if (pGUICraft->mpTabCtrl->mCurrentPos != 1) {
                                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t4 == nMenu::MENU_RET_EXIT) {
                                            if (mpGUIMenu != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                if (mpRefGUI != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    (&sMenu::getInstance()->mPawnReqList)->exitMenu();
                                    sMenu* t3 = sMenu::getInstance();
                                    t3->mPawnReqList.initMenu();
                                    t3->mPawnReqList.mMenuCursor[0] = 0;
                                    t3->mPawnReqList.mMenuRno[0] = 0;
                                    t3->mPawnReqList.mPawnReqListType = 1;
                                    mMenuRno[0] = 3;
                                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t4 == nMenu::MENU_RET_EXIT) {
                                            if (mpGUIMenu != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                if (mpRefGUI != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        case 3:
                        {
                            if (pGUICraft->mpTabCtrl != nullptr) {
                                if (pGUICraft->mpTabCtrl->mCurrentPos != 0) {
                                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t4 == nMenu::MENU_RET_EXIT) {
                                            if (mpGUIMenu != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                if (mpRefGUI != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    (&sMenu::getInstance()->mPawnReqList)->exitMenu();
                                    sMenu* t0 = sMenu::getInstance();
                                    t0->mPawnReqList.initMenu();
                                    t0->mPawnReqList.mMenuCursor[0] = 0;
                                    t0->mPawnReqList.mMenuRno[0] = 0;
                                    t0->mPawnReqList.mPawnReqListType = 0;
                                    mMenuRno[0] = 2;
                                    nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                    if (t4 == nMenu::MENU_RET_SUCCESS) {
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t4 == nMenu::MENU_RET_EXIT) {
                                            if (mpGUIMenu != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                if (mpRefGUI != nullptr) {
                                                    if (mUseGUIMenu) {
                                                        return nMenu::MENU_RET_CANCEL;
                                                    } else {
                                                        mMenuRno[0] = 1;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                }
                            } else {
                                (&sMenu::getInstance()->mPawnReqList)->exitMenu();
                                sMenu* t0 = sMenu::getInstance();
                                t0->mPawnReqList.initMenu();
                                t0->mPawnReqList.mMenuCursor[0] = 0;
                                t0->mPawnReqList.mMenuRno[0] = 0;
                                t0->mPawnReqList.mPawnReqListType = 0;
                                mMenuRno[0] = 2;
                                nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                                if (t4 == nMenu::MENU_RET_SUCCESS) {
                                    return nMenu::MENU_RET_EXIT;
                                } else {
                                    if (t4 == nMenu::MENU_RET_EXIT) {
                                        if (mpGUIMenu != nullptr) {
                                            if (mUseGUIMenu) {
                                                return nMenu::MENU_RET_CANCEL;
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            if (mpRefGUI != nullptr) {
                                                if (mUseGUIMenu) {
                                                    return nMenu::MENU_RET_CANCEL;
                                                } else {
                                                    mMenuRno[0] = 1;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                }
                            }
                            break;
                        }
                        default:
                        {
                            nMenu::MENU_RET t4 = sMenu::getInstance()->mPawnReqList.movePawnReqList();
                            if (t4 == nMenu::MENU_RET_SUCCESS) {
                                return nMenu::MENU_RET_EXIT;
                            } else {
                                if (t4 == nMenu::MENU_RET_EXIT) {
                                    if (mpGUIMenu != nullptr) {
                                        if (mUseGUIMenu) {
                                            return nMenu::MENU_RET_CANCEL;
                                        } else {
                                            mMenuRno[0] = 1;
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    } else {
                                        if (mpRefGUI != nullptr) {
                                            if (mUseGUIMenu) {
                                                return nMenu::MENU_RET_CANCEL;
                                            } else {
                                                mMenuRno[0] = 1;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            mMenuRno[0] = 1;
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }
    } else {
        if (mMenuRno[0] == 1) {
            if (mpMenu != nullptr) {
                mpMenu->moveMenu(-1);
            }
            if (isCancel(5u)) {
                return nMenu::MENU_RET_CANCEL;
            } else {
                if (mpMenu != nullptr) {
                    if (mpMenu->mMenuNum != 0) {
                        if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                            if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
                                if (mpList != nullptr) {
                                    s32 t1 = mpList->getMenuId(-1);
                                    if (t1 == 2) {
                                        sCraftManager::getInstance()->mCraftCtrl.releaseCraftSupportPawnId();
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        if (t1 != 1) {
                                            if (t1 != 0) {
                                                return nMenu::MENU_RET_CONTINUE;
                                            } else {
                                                sMenu* t5 = sMenu::getInstance();
                                                t5->mPawnReqList.initMenu();
                                                t5->mPawnReqList.mMenuCursor[0] = 0;
                                                t5->mPawnReqList.mMenuRno[0] = 0;
                                                t5->mPawnReqList.mPawnReqListType = 0;
                                                mMenuRno[0] = 2;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            sMenu* t2 = sMenu::getInstance();
                                            t2->mPawnReqList.initMenu();
                                            t2->mPawnReqList.mMenuCursor[0] = 0;
                                            t2->mPawnReqList.mMenuRno[0] = 0;
                                            t2->mPawnReqList.mPawnReqListType = 1;
                                            mMenuRno[0] = 3;
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    if (mpMenu != nullptr) {
                                        s32 t1 = mpMenu->getMenuId(-1);
                                        if (t1 == 2) {
                                            sCraftManager::getInstance()->mCraftCtrl.releaseCraftSupportPawnId();
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            if (t1 != 1) {
                                                if (t1 != 0) {
                                                    return nMenu::MENU_RET_CONTINUE;
                                                } else {
                                                    sMenu* t5 = sMenu::getInstance();
                                                    t5->mPawnReqList.initMenu();
                                                    t5->mPawnReqList.mMenuCursor[0] = 0;
                                                    t5->mPawnReqList.mMenuRno[0] = 0;
                                                    t5->mPawnReqList.mPawnReqListType = 0;
                                                    mMenuRno[0] = 2;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                sMenu* t2 = sMenu::getInstance();
                                                t2->mPawnReqList.initMenu();
                                                t2->mPawnReqList.mMenuCursor[0] = 0;
                                                t2->mPawnReqList.mMenuRno[0] = 0;
                                                t2->mPawnReqList.mPawnReqListType = 1;
                                                mMenuRno[0] = 3;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        sMenu* t5 = sMenu::getInstance();
                                        t5->mPawnReqList.initMenu();
                                        t5->mPawnReqList.mMenuCursor[0] = 0;
                                        t5->mPawnReqList.mMenuRno[0] = 0;
                                        t5->mPawnReqList.mPawnReqListType = 0;
                                        mMenuRno[0] = 2;
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                }
                            } else {
                                sMenu* t5 = sMenu::getInstance();
                                t5->mPawnReqList.initMenu();
                                t5->mPawnReqList.mMenuCursor[0] = 0;
                                t5->mPawnReqList.mMenuRno[0] = 0;
                                t5->mPawnReqList.mPawnReqListType = 0;
                                mMenuRno[0] = 2;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            }
        } else {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                if (mpMenu != nullptr) {
                    mpMenu->moveMenu(-1);
                }
                if (isCancel(5u)) {
                    return nMenu::MENU_RET_CANCEL;
                } else {
                    if (mpMenu != nullptr) {
                        if (mpMenu->mMenuNum != 0) {
                            if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                                if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
                                    if (mpList != nullptr) {
                                        s32 t1 = mpList->getMenuId(-1);
                                        if (t1 == 2) {
                                            sCraftManager::getInstance()->mCraftCtrl.releaseCraftSupportPawnId();
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            if (t1 != 1) {
                                                if (t1 != 0) {
                                                    return nMenu::MENU_RET_CONTINUE;
                                                } else {
                                                    sMenu* t5 = sMenu::getInstance();
                                                    t5->mPawnReqList.initMenu();
                                                    t5->mPawnReqList.mMenuCursor[0] = 0;
                                                    t5->mPawnReqList.mMenuRno[0] = 0;
                                                    t5->mPawnReqList.mPawnReqListType = 0;
                                                    mMenuRno[0] = 2;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                sMenu* t2 = sMenu::getInstance();
                                                t2->mPawnReqList.initMenu();
                                                t2->mPawnReqList.mMenuCursor[0] = 0;
                                                t2->mPawnReqList.mMenuRno[0] = 0;
                                                t2->mPawnReqList.mPawnReqListType = 1;
                                                mMenuRno[0] = 3;
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        }
                                    } else {
                                        if (mpMenu != nullptr) {
                                            s32 t1 = mpMenu->getMenuId(-1);
                                            if (t1 == 2) {
                                                sCraftManager::getInstance()->mCraftCtrl.releaseCraftSupportPawnId();
                                                return nMenu::MENU_RET_EXIT;
                                            } else {
                                                if (t1 != 1) {
                                                    if (t1 != 0) {
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    } else {
                                                        sMenu* t5 = sMenu::getInstance();
                                                        t5->mPawnReqList.initMenu();
                                                        t5->mPawnReqList.mMenuCursor[0] = 0;
                                                        t5->mPawnReqList.mMenuRno[0] = 0;
                                                        t5->mPawnReqList.mPawnReqListType = 0;
                                                        mMenuRno[0] = 2;
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    sMenu* t2 = sMenu::getInstance();
                                                    t2->mPawnReqList.initMenu();
                                                    t2->mPawnReqList.mMenuCursor[0] = 0;
                                                    t2->mPawnReqList.mMenuRno[0] = 0;
                                                    t2->mPawnReqList.mPawnReqListType = 1;
                                                    mMenuRno[0] = 3;
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            }
                                        } else {
                                            sMenu* t5 = sMenu::getInstance();
                                            t5->mPawnReqList.initMenu();
                                            t5->mPawnReqList.mMenuCursor[0] = 0;
                                            t5->mPawnReqList.mMenuRno[0] = 0;
                                            t5->mPawnReqList.mPawnReqListType = 0;
                                            mMenuRno[0] = 2;
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    }
                                } else {
                                    sMenu* t5 = sMenu::getInstance();
                                    t5->mPawnReqList.initMenu();
                                    t5->mPawnReqList.mMenuCursor[0] = 0;
                                    t5->mPawnReqList.mMenuRno[0] = 0;
                                    t5->mPawnReqList.mPawnReqListType = 0;
                                    mMenuRno[0] = 2;
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
        }
    }
}

MtObject* cMenuPawnReqMenu::MyDTI::newInstance() const {
    return new (16u) cMenuPawnReqMenu;
}

const MtDTI& cMenuPawnReturn::getDTI() const {
    return cMenuPawnReturn::DTI;
}

__attribute__((weak)) void cMenuPawnReturn::initPawnReturn(u32 pawnId, u32 prio) {
    DDON_STUB("cMenuPawnReturn::initPawnReturn")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuPawnReturn::movePawnReturn() {
    DDON_STUB("cMenuPawnReturn::movePawnReturn")
    return {};
}

void cMenuPawnReturn::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    u8 MaxAdventureCount = 10;
    u8 MaxCraftCount = 10;
    if (mpPawnParam == nullptr) {
        return;
    }
    if (mpPawnParam->mpRentedCacheData != nullptr) {
        MaxCraftCount = mpPawnParam->mpRentedCacheData->m_PawnInfo.m_ucMaxCraftCount;
        MaxAdventureCount = mpPawnParam->mpRentedCacheData->m_PawnInfo.m_ucMaxAdventureCount;
    }
    switch (menuId) {
    case 1:
        if (mpPawnParam->m_ucAdventureCount < MaxAdventureCount) {
            return;
        }
        pParts->attr = 1;
        pParts->param = 1;
        break;
    case 2:
        if (mpPawnParam->m_ucCraftCount < MaxCraftCount) {
            return;
        }
        pParts->attr = 1;
        pParts->param = 2;
        break;
    case 3: {
        bool decideOk = true;
        if (mpPawnParam->m_ucAdventureCount < MaxAdventureCount) {
            decideOk = mPawnFeedback.mFeedbackData[1].mIsValid;
        }
        if (mpPawnParam->m_ucCraftCount < MaxCraftCount && !mPawnFeedback.mFeedbackData[2].mIsValid) {
            decideOk = false;
        }
        if (mPawnFeedback.mFeedbackData[0].mIsValid && decideOk) {
            return;
        }
        pParts->attr = 1;
        pParts->param = 3;
        break;
    }
    }
}

MtObject* cMenuPawnReturn::MyDTI::newInstance() const {
    return new (16u) cMenuPawnReturn;
}

const MtDTI& cMenuPawnRevive::getDTI() const {
    return cMenuPawnRevive::DTI;
}

void cMenuPawnRevive::initPawnRevive(s32 type) {
    initMenu();
    mMenuCursor[PAWN_REVIVE_CURSOR_SELECT] = 0;
    mMenuRno[PAWN_REVIVE_RNO_BASE] = MOVE_PAWN_REVIVE_RNO_INIT;
    mType = type;
    uGUIRetry* pGUIRetry = nullptr;
    if (type == PAWN_REVIVE_MENU_TYPE_PL_DEAD) {
        pGUIRetry = new (16u) uGUIRetry;
        if (pGUIRetry != nullptr) {
            sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), pGUIRetry, sUnitExt::GPT_UI_SUB);
        }
    } else {
        pGUIRetry = static_cast<uGUIRetry*>(static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(&uGUIRetry::DTI));
    }
    if (pGUIRetry != nullptr) {
        mpGUIMenu = pGUIRetry;
        mUseGUIMenu = true;
    }
    mpGUIShop = nullptr;
    mKodouIndex = 0;
    mUseRim = 0;
    mMenuNum = 0;
    if (mType == PAWN_REVIVE_MENU_TYPE_PL_DEAD) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getReturnLocation();
        sQuestManagerExt::getInstance()->notifyOpenRetrySelect();
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuPawnRevive::movePawnRevive(uHuman* pHm, s32& retReviveType) {
    DDON_STUB("cMenuPawnRevive::movePawnRevive")
    return {};
}

void cMenuPawnRevive::exitMenu() {
    if (mpGUIShop != nullptr) {
        mpGUIShop->kill();
        mpGUIShop = nullptr;
    }
    this->cMenuBase::exitMenu();
}

void cMenuPawnRevive::updatePtr() {
    cMenuBase::updatePtr();
    if (mpGUIShop != nullptr) {
        if (!mpGUIShop->isEnable()) {
            mpGUIShop = nullptr;
        }
    }
}

s32 cMenuPawnRevive::getMenuList(s32 cursor) {
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
        if (cursor > -1) {
            return mpMenuList[(static_cast<unsigned int>(cursor) < mMenuNum) ? cursor : 0];
        } else {
            return static_cast<s32>(mMenuNum);
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) bool cMenuPawnRevive::isCancel(u32 cancelSe) {
    DDON_STUB("cMenuPawnRevive::isCancel")
    return {};
}

__attribute__((weak)) bool cMenuPawnRevive::isDecide() {
    DDON_STUB("cMenuPawnRevive::isDecide")
    return {};
}

MtObject* cMenuPawnRevive::MyDTI::newInstance() const {
    return new (16u) cMenuPawnRevive;
}

const MtDTI& cMenuPawnSearch::getDTI() const {
    return cMenuPawnSearch::DTI;
}

void cMenuPawnSearch::initPawnSearch() {
    initMenu();
    mMenuRno[0] = 0;
    mSearchSetting.setDefaultData();
    mSearchSetting.initSearchFilter(3);
    mUserSearchSetting.setDefaultData();
    mUserSearchSetting.initSearchFilter(3);
    cNetGameServer* v0_10 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_10->mRegisterdPawnList.mLength != 0) {
        u32 v0_0 = v0_10->mRegisterdPawnList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_10->mRegisterdPawnList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_10->mRegisterdPawnList.mpArray[i0_3];
                v1_0 = v0_10->mRegisterdPawnList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_10->mRegisterdPawnList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_10->mRegisterdPawnList.mpArray));
    }
    v0_10->mRegisterdPawnList.mpArray = nullptr;
    v0_10->mRegisterdPawnList.mBufsiz = 0;
    v0_10->mRegisterdPawnList.mLength = 0;
    mpCategoryMenu = setupSupportMenu(8u, true, true);
    cMenuSupportList* t0 = setupSupportList(256u, 10u, 11u);
    if ((mpSearchList = t0) != nullptr) {
        t0->addBelowMenu(10);
        mpSearchList->createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRegisterdPawnList.mLength);
    }
    cMenuSupportMenu* v3_3 = mpCategoryMenu;
    mpMenu = v3_3;
    const MtDTI& t1 = v3_3->getDTI();
    MT_CTSTR v3_1 = cMenuSupportList::DTI.mName;
    for (const MtDTI* v3_0 = &t1;;) {
        if (v3_1 != v3_0->mName) {
            if (v3_0->mpParent != nullptr) {
                v3_0 = v3_0->mpParent;
            } else {
                mpList = nullptr;
                break;
            }
        } else {
            mpList = static_cast<cMenuSupportList*>(v3_3);
            break;
        }
    }
    mExcludeList.mAutoDelete = true;
    CDataCommunityCharacterBaseInfo* t2 = new (16u) CDataCommunityCharacterBaseInfo;
    if (t2 != nullptr) {
        t2->m_unCharacterID = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
        u32 t3 = mExcludeList.mLength;
        u32 t4 = mExcludeList.mBufsiz;
        if (t3 < t4) {
            mExcludeList.mLength = t3 + 1u;
            mExcludeList.mpArray[t3] = static_cast<MtObject*>(t2);
        } else {
            void* t5 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t4 + 32u) * 8, 16u);
            memset(t5, 0, static_cast<size_t>(t4 + 32u) * 8);
            memcpy(t5, static_cast<const void*>(mExcludeList.mpArray), static_cast<size_t>(mExcludeList.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mExcludeList.mpArray));
            mExcludeList.mpArray = static_cast<MtObject* *>(t5);
            mExcludeList.mBufsiz = t4 + 32u;
            u32 t6 = mExcludeList.mLength;
            mExcludeList.mLength = t6 + 1u;
            mExcludeList.mpArray[t6] = static_cast<MtObject*>(t2);
        }
    }
    mList.mAutoDelete = true;
    mpRefGUI = nullptr;
    mUseGUIMenu = false;
    if (sMenu::getInstance()->mPawnManager.mpGUIMenu == nullptr) {
        setRefGUI(sMenu::getInstance()->mPawnManager.mpRefGUI, true);
    } else {
        setRefGUI(sMenu::getInstance()->mPawnManager.mpGUIMenu, true);
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuPawnSearch::movePawnSearch() {
    DDON_STUB("cMenuPawnSearch::movePawnSearch")
    return {};
}

void cMenuPawnSearch::exitMenu() {
    cNetGameServer* v0_8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_8->mRegisterdPawnList.mLength != 0) {
        u32 v0_0 = v0_8->mRegisterdPawnList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mRegisterdPawnList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_8->mRegisterdPawnList.mpArray[i0_3];
                v1_0 = v0_8->mRegisterdPawnList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_8->mRegisterdPawnList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mRegisterdPawnList.mpArray));
    }
    v0_8->mRegisterdPawnList.mpArray = nullptr;
    v0_8->mRegisterdPawnList.mBufsiz = 0;
    v0_8->mRegisterdPawnList.mLength = 0;
    if (mExcludeList.mLength != 0) {
        u32 v3_0 = mExcludeList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mExcludeList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mExcludeList.mpArray[i3_3];
                v4_0 = mExcludeList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mExcludeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mExcludeList.mpArray));
    }
    mExcludeList.mpArray = nullptr;
    mExcludeList.mBufsiz = 0;
    mExcludeList.mLength = 0;
    if (mList.mLength != 0) {
        u32 v6_0 = mList.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mList.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mList.mpArray[i6_3];
                v7_0 = mList.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mpArray));
    }
    mList.mpArray = nullptr;
    mList.mBufsiz = 0;
    mList.mLength = 0;
    this->cMenuBase::exitMenu();
}

void cMenuPawnSearch::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (pMenu != mpCategoryMenu) {
        if (menuId == 10) {
            if (pMenu == mpSearchList) {
                if (mpCategoryMenu != nullptr) {
                    if (mpCategoryMenu->getMenuId(-1) != 0) {
                        pParts->attr = 1;
                    }
                }
            }
        }
    } else {
        if (static_cast<unsigned int>(menuId) <= 7) {
            if (((249u >> (static_cast<unsigned int>(menuId) & 31)) & 1u) == 0) {
                pParts->attr = 1;
            }
        } else {
            pParts->attr = 1;
        }
    }
}

__attribute__((weak)) void cMenuPawnSearch::selectCategory() {
    DDON_STUB("cMenuPawnSearch::selectCategory")
    /* stub */
}

MtObject* cMenuPawnSearch::MyDTI::newInstance() const {
    return new (16u) cMenuPawnSearch;
}

const MtDTI& cMenuPawnSetPartner::getDTI() const {
    return cMenuPawnSetPartner::DTI;
}

nMenu::MENU_RET cMenuPawnSetPartner::movePawnSetPartner() {
    moveMenu();
    u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
    if (v0_0 != 0) {
        u32 v0_1 = mPawnId;
        MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
        for (unsigned int i0_3 = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_3)]) + 8)) == v0_1) {
                mpPawnParam = static_cast<cPawnListParam*>(v0_2[static_cast<int>(i0_3)]);
                if (mpPawnParam != nullptr) {
                    if (mMenuRno[0] == 0) {
                        if (mpDialogFlow != nullptr) {
                            cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
                            switch (t0) {
                                case cMenuDialogFlow::RET_DLG_SET_DLG:
                                {
                                    cMenuDialogFlow* t1 = getDialogFlow();
                                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 453u);
                                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                    getDialogFlow()->setMsgAnalyzerWork(0u, mpPawnParam->m_wstrName.ptr());
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                                case cMenuDialogFlow::RET_DLG_CHOICE:
                                {
                                    if (getDialogFlow()->mChoice == 0) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPartnerPawn(mPawnId);
                                        getDialogFlow()->setComWait(518);
                                        return nMenu::MENU_RET_CONTINUE;
                                    } else {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                    break;
                                }
                                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                                {
                                    cMenuDialogFlow* t4 = getDialogFlow();
                                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 452u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                                    getDialogFlow()->setMsgAnalyzerWork(0u, mpPawnParam->m_wstrName.ptr());
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                                case cMenuDialogFlow::RET_DLG_EXIT:
                                {
                                    return nMenu::MENU_RET_EXIT;
                                }
                                case cMenuDialogFlow::RET_DLG_ERROR:
                                {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                                case cMenuDialogFlow::RET_DLG_NULL:
                                {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                                default:
                                {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            }
                        } else {
                            return nMenu::MENU_RET_CANCEL;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_FAILED;
                }
            } else {
                if ((i0_3 + 1u) < v0_0) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    mpPawnParam = nullptr;
    return nMenu::MENU_RET_FAILED;
}

MtObject* cMenuPawnSetPartner::MyDTI::newInstance() const {
    return new (16u) cMenuPawnSetPartner;
}

const MtDTI& cMenuPawnShareRange::getDTI() const {
    return cMenuPawnShareRange::DTI;
}

void cMenuPawnShareRange::initPawnShareRange(u32 pawnId, u32 prio) {
    // Approximate from the ELF
    initMenu();
    mMenuRno[0] = 0;
    mPawnId = pawnId;
    u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyPawnList.mpArray;
        unsigned int i0_2 = 0;
        MtObject* v1_3;
        for (;;) {
            v1_3 = v0_1[static_cast<int>(i0_2)];
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_3) + 8)) == pawnId) {
                break;
            } else {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    goto region_104a96;
                }
            }
        }
        if (v1_3 != nullptr) {
            cPawnListParam* pParam = static_cast<cPawnListParam*>(v1_3);
            mRange = static_cast<nNet::PAWN_SHARE_RANGE>(pParam->m_ucShareRange);
            goto region_104aa1;
        }
    }
    region_104a96:;
    mRange = nNet::PAWN_SHARE_RANGE_INVALID;
    region_104aa1:;
    setupSupportMenu(5u, true, true);
    uGUICharacterEditPopCard* const gui = new (16u) uGUICharacterEditPopCard;
    if (gui == nullptr) {
        return;
    } else {
        gui->mUnitType = uGUICharacterEditPopCard::TYPE_PAWN;
        u64 v4_10 = cMenuBase::DEFAULT_GUI_GROUP;
        if (mpGUIMenu != nullptr) {
            mpGUIMenu->kill();
            mpGUIMenu = nullptr;
        }
        const MtDTI& t0 = gui->getDTI();
        MT_CTSTR v5_1 = uGUIBase::DTI.mName;
        uGUICharacterEditPopCard* v7_2;
        if (v5_1 != t0.mName) {
            for (const MtDTI* v5_0 = &t0;;) {
                if (v5_0->mpParent == nullptr) {
                    v7_2 = nullptr;
                    goto region_104b5c;
                } else {
                    if (v5_1 != v5_0->mpParent->mName) {
                        v5_0 = v5_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
        sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(gui), v4_10);
        v7_2 = gui;
        region_104b5c:;
        mUseGUIMenu = v7_2 != nullptr;
        mpGUIMenu = static_cast<uGUIBase*>(v7_2);
        gui->mBasePointerPrio = prio;
        return;
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuPawnShareRange::movePawnShareRange() {
    DDON_STUB("cMenuPawnShareRange::movePawnShareRange")
    return {};
}

MtObject* cMenuPawnShareRange::MyDTI::newInstance() const {
    return new (16u) cMenuPawnShareRange;
}

const MtDTI& cMenuPlDeadMenu::getDTI() const {
    return cMenuPlDeadMenu::DTI;
}

void cMenuPlDeadMenu::initPlDeadMenu() {
    initMenu();
    mMenuCursor[PL_DEAD_MENU_CURSOR_SELECT] = 0;
    mMenuRno[PL_DEAD_MENU_RNO_BASE] = MOVE_PL_DEAD_MENU_RNO_INIT;
    uGUIRetry* pGUIRetry = new (16u) uGUIRetry;
    if (pGUIRetry != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), pGUIRetry, sUnitExt::GPT_UI_SUB);
        mpGUIMenu = pGUIRetry;
        mUseGUIMenu = true;
    }
}

nMenu::MENU_RET cMenuPlDeadMenu::movePlDeadMenu() {
    moveMenu();
    cCursor cursor;
    s32& baseRno = mMenuRno[0];
    const s32 baseRnoOld = baseRno;
    uGUIRetry* pGUIRetry = static_cast<uGUIRetry*>(mpGUIMenu);
    if (pGUIRetry == nullptr) {
        mUseGUIMenu = false;
    }
    switch (baseRno) {
    case 0:
        baseRno = 1;
        break;
    case 1:
        if (isUseGUI() && !pGUIRetry->isAttachedResource()) {
            break;
        }
        baseRno = 2;
    case 2:
        if (isUseGUI()) {
            mMenuCursor[0] = pGUIRetry->getListSelect();
        } else {
            cursor.setupY(0, 0, true, false, true, true);
            cursor.updateY(mMenuCursor[0]);
        }
        if (isDecide()) {
            if (isUseGUI()) {
                pGUIRetry->resetDecideFlag();
            }
        }
        break;
    case 3:
        if (isUseGUI()) {
            mMenuCursor[1] = pGUIRetry->getConfirmSelect();
        } else {
            cursor.setupY(0, 1, true, false, true, true);
            cursor.updateY(mMenuCursor[1]);
        }
        if (isDecide()) {
            switch (mMenuCursor[1]) {
            case 0:
                return nMenu::MENU_RET_EXIT;
            case 1:
                baseRno = 2;
                break;
            }
        } else if (isCancel(5)) {
            baseRno = 2;
        }
        break;
    }
    if (isUseGUI()) {
        switch (baseRno) {
        case 2: {
            if (baseRnoOld != 2) {
                if (baseRnoOld == 1) {
                    pGUIRetry->initDown();
                } else {
                    pGUIRetry->restartDown();
                }
            }
            const cContextInstHm* pInst = sContextManager::getInstance()->getContextMyPlayer();
            pGUIRetry->setTimer(cContextInterface::getLostTimer(pInst, nullptr) / 30.0f);
            pGUIRetry->setEnable(0, true);
            break;
        }
        case 3: {
            if (baseRnoOld != 3) {
                pGUIRetry->initDownDialog();
            }
            const cContextInstHm* pInst = sContextManager::getInstance()->getContextMyPlayer();
            pGUIRetry->setTimer(cContextInterface::getLostTimer(pInst, nullptr) / 30.0f);
            break;
        }
        }
    }
    return nMenu::MENU_RET_CONTINUE;
}

__attribute__((weak)) bool cMenuPlDeadMenu::isCancel(u32 cancelSe) {
    DDON_STUB("cMenuPlDeadMenu::isCancel")
    return {};
}

__attribute__((weak)) bool cMenuPlDeadMenu::isDecide() {
    DDON_STUB("cMenuPlDeadMenu::isDecide")
    return {};
}

MtObject* cMenuPlDeadMenu::MyDTI::newInstance() const {
    return new (16u) cMenuPlDeadMenu;
}

const MtDTI& cMenuQuickMatch::getDTI() const {
    return cMenuQuickMatch::DTI;
}

__attribute__((weak)) void cMenuQuickMatch::initQuickMatch(nNet::QUICK_MATCH_TYPE type, u32 id1, u32 id2, MT_CTSTR pName, uGUIBase* pParentGUI) {
    DDON_STUB("cMenuQuickMatch::initQuickMatch")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuQuickMatch::moveQuickMatch() {
    DDON_STUB("cMenuQuickMatch::moveQuickMatch")
    return {};
}

void cMenuQuickMatch::exitMenu() {
    if (mName.value != nullptr) {
        if ("" != mName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
            }
            mName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

void cMenuQuickMatch::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    switch (static_cast<unsigned int>(menuId)) {
        case 0:
        {
            if ((mType | 2) == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 1:
        {
            if (!checkJobBalance()) {
                pParts->attr = 1;
                mJob = false;
            }
            break;
        }
        case 2:
        {
            if (!checkLevelBalance()) {
                pParts->attr = 1;
                mLevel = false;
            }
            break;
        }
        case 4:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isEnableQuickParty()) {
                pParts->attr = 1;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

bool cMenuQuickMatch::checkLevelBalance() {
    const cContextInstHm* pInst = sContextManager::getInstance()->getContextMyPlayer();
    s32 lvMax = cContextInterface::getLv(pInst, nullptr);
    s32 lvMin = lvMax;
    for (u32 i = 0; i < 8; i++) {
        pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pInst != nullptr && pInst->isSync(true) && cContextInterface::getHumanType(pInst) == cContextInstHm::HM_TYPE_PLAYER) {
            s32 lv = cContextInterface::getLv(pInst, nullptr);
            if (lvMin > lv) {
                lvMin = lv;
            } else if (lvMax < lv) {
                lvMax = lv;
            }
        }
    }
    return lvMax - lvMin < 5;
}

bool cMenuQuickMatch::checkJobBalance() {
    u32 nowRoleList[nHuman::JOB_ROLE_NUM];
    for (u32 i = 0; i < 3; i++) {
        nowRoleList[i] = 0;
    }
    for (u32 i = 0; i < 8; i++) {
        const cContextInstHm* pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
        if (pInst != nullptr && pInst->isSync(true) && cContextInterface::getHumanType(pInst) == 0) {
            nowRoleList[nHuman::getRoleArrayIndex(static_cast<nHuman::ROLE_ENUM>(sGame::getInstance()->getFromJobToRole(static_cast<nHuman::JOB_ENUM>(cContextInterface::getJob(pInst)))))]++;
        }
    }
    for (u32 i = 0; i < 3; i++) {
        if (nNet::RECOMMEND_ROLE_LIST_4[i] < nowRoleList[i]) {
            return false;
        }
    }
    return true;
}

MtObject* cMenuQuickMatch::MyDTI::newInstance() const {
    return new (16u) cMenuQuickMatch;
}

const MtDTI& cMenuQuickMatchCancel::getDTI() const {
    return cMenuQuickMatchCancel::DTI;
}

void cMenuQuickMatchCancel::initQuickMatchCancel(uGUIBase* pParentGUI) {
    initMenu();
    mMenuRno[0] = 0;
    setupSupportMenu(7, true, true);
    MOVE_LINE lineId = static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA2);
    u64 group = DEFAULT_GUI_GROUP;
    if (pParentGUI != nullptr) {
        lineId = static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(pParentGUI->getMoveLine()));
        group = pParentGUI->getUnitGroup();
    }
    mpGUIMenu = registerGUI(uGUIQuickPartyCancel::DTI, lineId, group);
}

nMenu::MENU_RET cMenuQuickMatchCancel::moveQuickMatchCancel() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            if (mpMenu != nullptr) {
                mpMenu->moveMenu(-1);
            }
            if (!isCancel(5u)) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchReq()) {
                        if (mpMenu != nullptr) {
                            if (mpMenu->mMenuNum != 0) {
                                if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                                    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
                                        if (mpList == nullptr) {
                                            if (mpMenu != nullptr) {
                                                s32 t0 = mpMenu->getMenuId(-1);
                                                if (t0 != 5) {
                                                    if (t0 == 6) {
                                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->cancelQuickMatch(true);
                                                        return nMenu::MENU_RET_EXIT;
                                                    } else {
                                                        return nMenu::MENU_RET_CONTINUE;
                                                    }
                                                } else {
                                                    return nMenu::MENU_RET_CANCEL;
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            s32 t0 = mpList->getMenuId(-1);
                                            if (t0 != 5) {
                                                if (t0 == 6) {
                                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->cancelQuickMatch(true);
                                                    return nMenu::MENU_RET_EXIT;
                                                } else {
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CANCEL;
                                            }
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (mpMenu != nullptr) {
            mpMenu->moveMenu(-1);
        }
        if (!isCancel(5u)) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchReq()) {
                    if (mpMenu != nullptr) {
                        if (mpMenu->mMenuNum != 0) {
                            if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                                if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
                                    if (mpList == nullptr) {
                                        if (mpMenu != nullptr) {
                                            s32 t0 = mpMenu->getMenuId(-1);
                                            if (t0 != 5) {
                                                if (t0 == 6) {
                                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->cancelQuickMatch(true);
                                                    return nMenu::MENU_RET_EXIT;
                                                } else {
                                                    return nMenu::MENU_RET_CONTINUE;
                                                }
                                            } else {
                                                return nMenu::MENU_RET_CANCEL;
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    } else {
                                        s32 t0 = mpList->getMenuId(-1);
                                        if (t0 != 5) {
                                            if (t0 == 6) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->cancelQuickMatch(true);
                                                return nMenu::MENU_RET_EXIT;
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CANCEL;
                                        }
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

MtObject* cMenuQuickMatchCancel::MyDTI::newInstance() const {
    return new (16u) cMenuQuickMatchCancel;
}

const MtDTI& cMenuQuickMatchRetry::getDTI() const {
    return cMenuQuickMatchRetry::DTI;
}

nMenu::MENU_RET cMenuQuickMatchRetry::moveQuickMatchRetry() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            if (mpMenu != nullptr) {
                mpMenu->moveMenu(-1);
            }
            if (!isCancel(5u)) {
                if (mpMenu != nullptr) {
                    if (mpMenu->mMenuNum != 0) {
                        if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                            if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
                                if (mpList == nullptr) {
                                    if (mpMenu != nullptr) {
                                        s32 t0 = mpMenu->getMenuId(-1);
                                        if (t0 != 1) {
                                            if (t0 == 0) {
                                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                                return nMenu::MENU_RET_EXIT;
                                            } else {
                                                return nMenu::MENU_RET_CONTINUE;
                                            }
                                        } else {
                                            return nMenu::MENU_RET_CANCEL;
                                        }
                                    } else {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                        return nMenu::MENU_RET_EXIT;
                                    }
                                } else {
                                    s32 t0 = mpList->getMenuId(-1);
                                    if (t0 != 1) {
                                        if (t0 == 0) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                }
                            } else {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                return nMenu::MENU_RET_EXIT;
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_EXIT;
            }
        } else {
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (mpMenu != nullptr) {
            mpMenu->moveMenu(-1);
        }
        if (!isCancel(5u)) {
            if (mpMenu != nullptr) {
                if (mpMenu->mMenuNum != 0) {
                    if (isDecideIndex(mpMenu->getCursor(), 4u, 20u)) {
                        if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
                            if (mpList == nullptr) {
                                if (mpMenu != nullptr) {
                                    s32 t0 = mpMenu->getMenuId(-1);
                                    if (t0 != 1) {
                                        if (t0 == 0) {
                                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                            return nMenu::MENU_RET_EXIT;
                                        } else {
                                            return nMenu::MENU_RET_CONTINUE;
                                        }
                                    } else {
                                        return nMenu::MENU_RET_CANCEL;
                                    }
                                } else {
                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                    return nMenu::MENU_RET_EXIT;
                                }
                            } else {
                                s32 t0 = mpList->getMenuId(-1);
                                if (t0 != 1) {
                                    if (t0 == 0) {
                                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                                        return nMenu::MENU_RET_EXIT;
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                } else {
                                    return nMenu::MENU_RET_CANCEL;
                                }
                            }
                        } else {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->startQuickMatch(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType(), static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting);
                            return nMenu::MENU_RET_EXIT;
                        }
                    } else {
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
        } else {
            return nMenu::MENU_RET_EXIT;
        }
    }
}

MtObject* cMenuQuickMatchRetry::MyDTI::newInstance() const {
    return new (16u) cMenuQuickMatchRetry;
}

const MtDTI& cMenuQuickMatchSelect::getDTI() const {
    return cMenuQuickMatchSelect::DTI;
}

void cMenuQuickMatchSelect::exitMenu() {
    if (mpGUINews != nullptr) {
        mpGUINews->kill();
        mpGUINews = nullptr;
    }
    if (mpGUIAreaInfo != nullptr) {
        mpGUIAreaInfo->kill();
        mpGUIAreaInfo = nullptr;
    }
    this->cMenuBase::exitMenu();
}

void cMenuQuickMatchSelect::initQuickMatchSelect(s32 type) {
    initMenu();
    mMenuRno[0] = 0;
    setupSupportMenu(4, true, true);
    setupDialogFlow(0);
    mLastChoice = 0;
    mpGUINews = nullptr;
    mpGUIAreaInfo = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 36);
}

__attribute__((weak)) nMenu::MENU_RET cMenuQuickMatchSelect::moveQuickMatchSelect() {
    DDON_STUB("cMenuQuickMatchSelect::moveQuickMatchSelect")
    return {};
}

void cMenuQuickMatchSelect::updatePtr() {
    cMenuBase::updatePtr();
    if (mpGUINews != nullptr) {
        if (!mpGUINews->isEnable()) {
            mpGUINews = nullptr;
        }
    }
    if (mpGUIAreaInfo != nullptr) {
        if (!mpGUIAreaInfo->isEnable()) {
            mpGUIAreaInfo = nullptr;
        }
    }
}

void cMenuQuickMatchSelect::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId == 1) {
        if (!sQuestManagerExt::getInstance()->isEnableMenu_Newspaper()) {
            pParts->attr = 1;
            pParts->param = 3;
        }
    } else {
        if (menuId == 0) {
            if (sQuestManagerExt::getInstance()->isOrderMyMainQuest()) {
                if (sQuestManagerExt::getInstance()->isOrderedSoloMainQuest()) {
                    pParts->attr = 1;
                    pParts->param = 2;
                }
            } else {
                pParts->attr = 1;
                pParts->param = 1;
            }
        }
    }
}

void cMenuQuickMatchSelect::setDisableMenu() {
    if (getDialogFlow() != nullptr) {
        for (u32 i = 0; i < getMenuNum(); i++) {
            s32 menuId = getMenuId(i);
            bool enableMenu = isEnableMenu(menuId);
            getDialogFlow()->setChoiceEnable(i, enableMenu, -1);
            if (!enableMenu) {
                if (menuId == 0) {
                    if (getMenuParts(i).param == 2) {
                        getDialogFlow()->setChoiceErrorMsg(i, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 434), -1);
                    } else {
                        getDialogFlow()->setChoiceErrorMsg(i, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227), -1);
                    }
                } else {
                    getDialogFlow()->setChoiceErrorMsg(i, "", -1);
                }
            }
        }
    }
}

MtObject* cMenuQuickMatchSelect::MyDTI::newInstance() const {
    return new (16u) cMenuQuickMatchSelect;
}

const MtDTI& cMenuReadyCheck::getDTI() const {
    return cMenuReadyCheck::DTI;
}

void cMenuReadyCheck::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->endReadyAction();
    this->cMenuBase::exitMenu();
}

void cMenuReadyCheck::initReadyCheck(u32 type) {
    initMenu();
    mType = type;
    mMenuRno[0] = 0;
    mMenuCursor[0] = 0;
    s32 menuTbl3[3] = {0, 1, 2};
    s32 menuTbl2[2] = {0, 2};
    u32 num;
    s32* pTbl;
    switch (type) {
    case 0:
    case 2:
        num = 2;
        pTbl = menuTbl2;
        break;
    default:
        num = 3;
        pTbl = menuTbl3;
        break;
    }
    mMenuNum = 0;
    for (u32 i = 0; i < num; i++) {
        mMenuList[mMenuNum++] = pTbl[i];
    }
    mpMenuList = mMenuList;
    for (u32 i = 0; i < 3; i++) {
        mMenuParts[i] = sMenu::mDefMenuParts;
    }
    mpMenuParts = mMenuParts;
}

nMenu::MENU_RET cMenuReadyCheck::moveReadyCheck() {
    nMenu::MENU_RET ret = moveReadyCheckCore();
    if (ret == nMenu::MENU_RET_CANCEL) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->requestJumpLobbyNoParty();
    }
    return ret;
}

bool cMenuReadyCheck::isReadyWait() {
    return mMenuRno[0] == 6;
}

__attribute__((weak)) nMenu::MENU_RET cMenuReadyCheck::moveReadyCheckCore() {
    DDON_STUB("cMenuReadyCheck::moveReadyCheckCore")
    return {};
}

void cMenuReadyCheck::setDisableMenu() {
    if (mpGUISystemMsg != nullptr) {
        if (mMenuNum != 0) {
            unsigned int i0_3 = 0;
            const char* v1_2;
            for (;;) {
                bool t0 = sMenu::getInstance()->isMaskMenu(mpMenuParts, static_cast<u32>(mpMenuList[i0_3]));
                mpGUISystemMsg->setChoiceEnable(i0_3, !t0, -1);
                if (!t0) {
                    v1_2 = "";
                } else {
                    if (mpMenuParts[mpMenuList[i0_3]].param != 1) {
                        v1_2 = "";
                    } else {
                        v1_2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227u);
                    }
                }
                mpGUISystemMsg->setChoiceErrorMsg(i0_3, v1_2, -1);
                if ((i0_3 + 1u) < mMenuNum) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cMenuReadyCheck::initEntryFlow() {
    sAIPawnSys::getInstance()->resetPartyInDeploy();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->setReadyAction((mType - 1u) > 1u);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mIsInviteAcceptNotice = false;
    if (mType != 2) {
        if (mType == 1) {
            mMenuRno[0] = 6;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqQuickPartyEntry();
            MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 62u);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
                uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NO_BUTTON, t0, 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                if ((mpGUISystemMsg = t1) != nullptr) {
                    t1->mBasePointerPrio = getNextBasePointerPrio();
                }
                static_cast<sNetworkExt*>(sNetwork::getInstance())->mPartyMatchType = sNetworkExt::MATCH_TYPE_QUICK;
            } else {
                uGUISystemMsg* t1 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NO_BUTTON, t0, 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUISubMenu());
                if ((mpGUISystemMsg = t1) != nullptr) {
                    t1->mBasePointerPrio = getNextBasePointerPrio();
                }
                static_cast<sNetworkExt*>(sNetwork::getInstance())->mPartyMatchType = sNetworkExt::MATCH_TYPE_QUICK;
            }
        } else {
            if (mType == 0) {
                mMenuRno[0] = 4;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->entryInvite();
                static_cast<sNetworkExt*>(sNetwork::getInstance())->mPartyMatchType = sNetworkExt::MATCH_TYPE_INVITE;
            }
        }
    } else {
        mMenuRno[0] = 5;
        sMenu::getInstance()->mMenuReadyEntryBoardItem.initReadyEntryBoardItem();
        static_cast<sNetworkExt*>(sNetwork::getInstance())->mPartyMatchType = sNetworkExt::MATCH_TYPE_ENTRYBOARD;
    }
}

MtObject* cMenuReadyCheck::MyDTI::newInstance() const {
    return new (16u) cMenuReadyCheck;
}

const MtDTI& cMenuRecentList::getDTI() const {
    return cMenuRecentList::DTI;
}

void cMenuRecentList::initRecentList(uGUIBase* pRefGUI) {
    initMenu();
    mMenuCursor[0] = 0;
    mMenuCursor[1] = 0;
    mMenuRno[0] = 0;
    mpMenuList = static_cast<s32*>(cMenuRecentList::getAllocator()->memAlloc(static_cast<size_t>(static_cast<sNetworkExt*>(sNetwork::getInstance())->mRecentListMax) * 4, 16u));
    mpSortList = static_cast<u32*>(cMenuRecentList::getAllocator()->memAlloc(static_cast<size_t>(static_cast<sNetworkExt*>(sNetwork::getInstance())->mRecentListMax) * 4, 16u));
    createSortList();
    setRefGUI(pRefGUI, true);
}

__attribute__((weak)) nMenu::MENU_RET cMenuRecentList::moveRecentList() {
    DDON_STUB("cMenuRecentList::moveRecentList")
    return {};
}

void cMenuRecentList::exitMenu() {
    cMenuRecentList::getAllocator()->memFree(static_cast<void*>(mpSortList));
    cMenuRecentList::getAllocator()->memFree(static_cast<void*>(mpMenuList));
    mpSortList = nullptr;
    mpMenuList = nullptr;
    this->cMenuBase::exitMenu();
}

void cMenuRecentList::createSortList() {
    // Approximate from the ELF
    mSortListCount = 0;
    u32* v0_1 = mpSortList;
    if (v0_1 != nullptr) {
        sNetwork* v0_3 = sNetwork::getInstance();
        u32 v2_2;
        if (static_cast<sNetworkExt*>(v0_3)->mRecentListMax != 0) {
            unsigned int i0_0 = 0;
            u32 v1_2;
            for (;;) {
                v0_1[i0_0] = 0;
                v1_2 = static_cast<sNetworkExt*>(v0_3)->getRecentListMax();
                if ((i0_0 + 1u) < v1_2) {
                    i0_0 += 1u;
                } else {
                    break;
                }
            }
            v2_2 = v1_2;
        } else {
            v2_2 = 0;
        }
        cNetGameServer* v3_4 = static_cast<sNetworkExt*>(v0_3)->getGameServer();
        if (v3_4->mRecentList.mLength != 0) {
            u32 v3_0 = mSortListCount;
            u32 v3_2 = v2_2;
            for (unsigned int i3_3 = 0;;) {
                if (v3_0 >= v3_2) {
                    break;
                } else {
                    v0_1[v3_0] = i3_3;
                    u32 t0 = mSortListCount;
                    mSortListCount = t0 + 1u;
                    if ((i3_3 + 1u) >= v3_4->mRecentList.mLength) {
                        break;
                    } else {
                        v3_0 = t0 + 1u;
                        v3_2 = static_cast<sNetworkExt*>(v0_3)->getRecentListMax();
                        i3_3 += 1u;
                    }
                }
            }
        }
        mMenuCursor[1] = 0;
        mMenuNum = 0;
        s32* v5_1 = mpMenuList;
        if (v5_1 != nullptr) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3) + 5796)) != 0) {
                unsigned int v5_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3) + 5796);
                unsigned int i5_2 = 0;
                for (int v5_3 = 0;;) {
                    u32 t1 = mSortListCount;
                    if ((i5_2 + (v5_0 * v5_3)) >= t1) {
                        break;
                    } else {
                        u32 t2 = mMenuNum;
                        mMenuNum = t2 + 1u;
                        v5_1[t2] = static_cast<s32>(i5_2);
                        if ((i5_2 + 1u) >= (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3) + 5796))) {
                            break;
                        } else {
                            v5_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3) + 5796);
                            i5_2 += 1u;
                            v5_3 = mMenuCursor[1];
                        }
                    }
                }
            }
        }
        mIsRemakeList = true;
    }
}

MtObject* cMenuRecentList::MyDTI::newInstance() const {
    return new (16u) cMenuRecentList;
}

const MtDTI& cMenuRemoveFriend::getDTI() const {
    return cMenuRemoveFriend::DTI;
}

void cMenuRemoveFriend::initRemoveFriend(u32 friendNo, MtString& charFirstName, MtString& charLastName) {
    initMenu();
    mMenuRno[0] = 0;
    mFriendNo = friendNo;
    mCharFirstName = charFirstName;
    mCharLastName = charLastName;
    setupDialogFlow(3u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuRemoveFriend::moveRemoveFriend() {
    DDON_STUB("cMenuRemoveFriend::moveRemoveFriend")
    return {};
}

void cMenuRemoveFriend::exitMenu() {
    if (mCharFirstName.value != nullptr) {
        if ("" != mCharFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharFirstName.value));
            }
            mCharFirstName.value = nullptr;
        }
    }
    if (mCharLastName.value != nullptr) {
        if ("" != mCharLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mCharLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mCharLastName.value));
            }
            mCharLastName.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuRemoveFriend::MyDTI::newInstance() const {
    return new (16u) cMenuRemoveFriend;
}

const MtDTI& cMenuRentalPawnList::getDTI() const {
    return cMenuRentalPawnList::DTI;
}

void cMenuRentalPawnList::initRentalPawnList(s32 listType, s32 cursorPos, s32 listAttr) {
    initMenu();
    mMenuRno[0] = 0;
    mMenuRno[1] = 0;
    mListType = listType;
    mListAttr = listAttr;
    mpRefGUI = nullptr;
    mUseGUIMenu = false;
    setupSupportList(10u, 10u, 0u);
    if (mpList != nullptr) {
        mpList->mListCursor = cursorPos;
        mpList->createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.mLength);
    } else {
        if (mpMenu != nullptr) {
            mpMenu->mListCursor = cursorPos;
        }
    }
    mMenuParts[0] = sMenu::mDefMenuParts;
    mMenuParts[1] = sMenu::mDefMenuParts;
    mMenuParts[2] = sMenu::mDefMenuParts;
    mMenuParts[3] = sMenu::mDefMenuParts;
    mMenuParts[4] = sMenu::mDefMenuParts;
    mMenuParts[5] = sMenu::mDefMenuParts;
    mMenuParts[6] = sMenu::mDefMenuParts;
    mMenuParts[7] = sMenu::mDefMenuParts;
    mMenuParts[8] = sMenu::mDefMenuParts;
    mMenuParts[9] = sMenu::mDefMenuParts;
    mpMenuParts = &mMenuParts[0];
    if (listType == 3) {
        if (sMenu::getInstance()->mPawnManager.mpGUIMenu == nullptr) {
            setRefGUI(sMenu::getInstance()->mPawnManager.mpRefGUI, true);
        } else {
            setRefGUI(sMenu::getInstance()->mPawnManager.mpGUIMenu, true);
        }
        return;
    } else {
        if (listType == 2) {
            if (sMenu::getInstance()->mPartyManager.mpGUIMenu == nullptr) {
                setRefGUI(sMenu::getInstance()->mPartyManager.mpRefGUI, true);
            } else {
                setRefGUI(sMenu::getInstance()->mPartyManager.mpGUIMenu, true);
            }
            return;
        } else {
            uGUIBase* v0_9 = static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu();
            if (v0_9 != nullptr) {
                const MtDTI& t0 = v0_9->getDTI();
                MT_CTSTR v0_1 = uGUICraft::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 == v0_0->mName) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_9) + 2364)) != 57) {
                            setRefGUI(v0_9, true);
                        }
                        return;
                    } else {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

nMenu::MENU_RET cMenuRentalPawnList::moveRentalPawnList() {
    moveMenu();
    setBusy(true);
    s32& baseRno = mMenuRno[RENTAL_PAWN_LIST_RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_REQ;
        break;
    case RNO_REQ:
        baseRno = RNO_WAIT;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRentedPawnList();
        break;
    case RNO_WAIT:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_RENTED_PAWN_LIST)) {
        case sNetworkExt::NET_STAT_REQ:
            break;
        case sNetworkExt::NET_STAT_ERROR:
            baseRno = RNO_ERROR;
            break;
        default:
            createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.length());
            if (isUseGUI() && getGUI(uGUICraft::DTI) != nullptr) {
                static_cast<uGUICraft*>(getGUI(uGUICraft::DTI))->updateRequest();
            }
            baseRno = RNO_LIST;
            break;
        }
        break;
    case RNO_LIST:
        moveList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.length());
        moveRentalPawnDetail();
        if (isCancel(5)) {
            return nMenu::MENU_RET_CANCEL;
        }
        if (isDecideMenu(4, 20)) {
            cPawnListVec& list = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList;
            cPawnListParam* pPawnListParam = nullptr;
            s32 menuId = getMenuId(-1);
            if (static_cast<u32>(menuId) < list.length()) {
                pPawnListParam = list[menuId];
            }
            switch (mListType) {
            case RENTAL_PAWN_LIST_GET_DETAIL:
                baseRno = RNO_REQ_WAIT;
                break;
            case RENTAL_PAWN_LIST_IN_MANAGER:
                if (pPawnListParam != nullptr) {
                    baseRno = RNO_SUB_MENU;
                    sMenu::getInstance()->getMenuSubMenu()->initSubMenu(cMenuSubMenu::SUB_MENU_TYPE_PARTY_IN_PAWN, pPawnListParam->m_nPawnId, cMenuSubMenu::SUB_MENU_MASTER_TYPE_RENTAL_PAWN, pPawnListParam, false);
                    sMenu::getInstance()->getMenuSubMenu()->setBasePointerPrio(this);
                }
                break;
            case RENTAL_PAWN_LIST_IN_PAWN_MANAGER:
                if (pPawnListParam != nullptr) {
                    baseRno = RNO_SUB_MENU;
                    sMenu::getInstance()->getMenuSubMenu()->initSubMenu(cMenuSubMenu::SUB_MENU_TYPE_SUPPORT_PAWN, pPawnListParam->m_nPawnId, cMenuSubMenu::SUB_MENU_MASTER_TYPE_RENTAL_PAWN, pPawnListParam, false);
                    sMenu::getInstance()->getMenuSubMenu()->setBasePointerPrio(this);
                }
                break;
            }
        } else if (!isDecide()) {
            setBusy(false);
        }
        break;
    case RNO_REQ_WAIT:
        if (!moveRentalPawnDetail()) {
            baseRno = RNO_ERROR;
        } else if (mMenuRno[RENTAL_PAWN_LIST_RNO_DETAIL] == RNO_DETAIL_MOVE) {
            if (mDetailReqNo == getMenuId(-1)) {
                return nMenu::MENU_RET_SUCCESS;
            }
        }
        break;
    case RNO_SUB_MENU:
        switch (sMenu::getInstance()->getMenuSubMenu()->moveSubMenu()) {
        case nMenu::MENU_RET_CANCEL:
            baseRno = RNO_LIST;
            break;
        case nMenu::MENU_RET_EXIT:
            baseRno = RNO_REQ;
            break;
        }
        break;
    case RNO_ERROR:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_EXIT;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

__attribute__((weak)) bool cMenuRentalPawnList::moveRentalPawnDetail() {
    DDON_STUB("cMenuRentalPawnList::moveRentalPawnDetail")
    return {};
}

void cMenuRentalPawnList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (static_cast<unsigned int>(menuId) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.mLength) {
        MtObject* v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRentedPawnList.getBuffer()[menuId];
        if (v0_2 != nullptr) {
            if (mListType != 1) {
                return;
            } else {
                s32 v0_1 = mListAttr;
                if ((mListAttr & 1) != 0) {
                    cPawnListParam* pPawnListParam = static_cast<cPawnListParam*>(v0_2);
                    if (pPawnListParam->m_ucAdventureCount == 0) {
                        goto region_1009b2;
                    }
                }
                s32 v1_7;
                if ((v0_1 & 2) != 0) {
                    cPawnListParam* pPawnListParam = static_cast<cPawnListParam*>(v0_2);
                    if (pPawnListParam->m_ucCraftCount != 0) {
                        v1_7 = v0_1;
                    } else {
                        goto region_1009b2;
                    }
                } else {
                    if (sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(2), *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2) + 8), true)) {
                        goto region_1009b2;
                    } else {
                        v1_7 = mListAttr;
                    }
                }
                s32 v2_7;
                if ((v1_7 & 2) == 0) {
                    v2_7 = v1_7;
                } else {
                    if ((sCraftManager::mpInstance)->mCraftCtrl.sCraftManager::cCraftPawnCtrl::isCraftPawn(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2) + 8))) {
                        goto region_1009b2;
                    }
                    v2_7 = mListAttr;
                }
                u8 t0 = static_cast<cPawnListParam*>(v0_2)->getState();
                if ((v2_7 & 2) != 0) {
                    if (t0 != 0) {
                        if (static_cast<cPawnListParam*>(v0_2)->getState() == 5) {
                            return;
                        }
                    } else {
                        return;
                    }
                } else {
                    if (t0 == 0) {
                        return;
                    }
                }
            }
        }
    }
    region_1009b2:;
    pParts->attr = 1;
}

MtObject* cMenuRentalPawnList::MyDTI::newInstance() const {
    return new (16u) cMenuRentalPawnList;
}

const MtDTI& cMenuResetCraftPoint::getDTI() const {
    return cMenuResetCraftPoint::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuResetCraftPoint::moveResetCraftPoint() {
    DDON_STUB("cMenuResetCraftPoint::moveResetCraftPoint")
    return {};
}

MtObject* cMenuResetCraftPoint::MyDTI::newInstance() const {
    return new (16u) cMenuResetCraftPoint;
}

const MtDTI& cMenuSearchFilter::getDTI() const {
    return cMenuSearchFilter::DTI;
}

__attribute__((weak)) void cMenuSearchFilter::initSearchFilter(s32 type, cCharacterData::stSearchFilterSetting& setting, uGUIBase* pParentGUI, uGUIBase* pRefGUI) {
    DDON_STUB("cMenuSearchFilter::initSearchFilter")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuSearchFilter::moveSearchFilter() {
    DDON_STUB("cMenuSearchFilter::moveSearchFilter")
    return {};
}

void cMenuSearchFilter::exitMenu() {
    if (mExcludeList.mLength != 0) {
        u32 v0_0 = mExcludeList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mExcludeList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mExcludeList.mpArray[i0_3];
                v1_0 = mExcludeList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mExcludeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mExcludeList.mpArray));
    }
    mExcludeList.mpArray = nullptr;
    mExcludeList.mBufsiz = 0;
    mExcludeList.mLength = 0;
    this->cMenuBase::exitMenu();
}

void cMenuSearchFilter::initExcludeList() {
    mExcludeList.mAutoDelete = true;
    CDataCommunityCharacterBaseInfo* t0 = new (16u) CDataCommunityCharacterBaseInfo;
    if (t0 == nullptr) {
        return;
    }
    t0->m_unCharacterID = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
    u32 t1 = mExcludeList.mLength;
    u32 t2 = mExcludeList.mBufsiz;
    if (t1 < t2) {
        mExcludeList.mLength = t1 + 1u;
        mExcludeList.mpArray[t1] = static_cast<MtObject*>(t0);
    } else {
        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
        memcpy(t3, static_cast<const void*>(mExcludeList.mpArray), static_cast<size_t>(mExcludeList.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mExcludeList.mpArray));
        mExcludeList.mpArray = static_cast<MtObject* *>(t3);
        mExcludeList.mBufsiz = t2 + 32u;
        u32 t4 = mExcludeList.mLength;
        mExcludeList.mLength = t4 + 1u;
        mExcludeList.mpArray[t4] = static_cast<MtObject*>(t0);
    }
}

void cMenuSearchFilter::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 42) {
        return;
    }
    if (mType == 5) {
        if (mSearchTab == 1) {
            if (mpSetting->mCharacterName.mFirstName[0] != 0) {
                if (mpSetting->mCharacterName.mLastName[0] == 0) {
                    if ((mpSetting->mCommunity & 15) == 0) {
                        pParts->attr = 1;
                        pParts->param = 1;
                    }
                }
            } else {
                if ((mpSetting->mCommunity & 15) == 0) {
                    pParts->attr = 1;
                    pParts->param = 1;
                }
            }
        }
    } else {
        if (mType == 3) {
            if (mpSetting->mCharacterName.mFirstName[0] == 0) {
                if (mpSetting->mCharacterName.mLastName[0] == 0) {
                    pParts->attr = 1;
                    pParts->param = 1;
                }
            }
        }
    }
}

MtObject* cMenuSearchFilter::MyDTI::newInstance() const {
    return new (16u) cMenuSearchFilter;
}

const MtDTI& cMenuServerList::getDTI() const {
    return cMenuServerList::DTI;
}

void cMenuServerList::initServerList() {
    initMenu();
    mMenuCursor[SERVER_LIST_CURSOR_LIST] = 0;
    mMenuCursor[SERVER_LIST_CURSOR_LIST_PAGE] = 0;
    mMenuRno[SERVER_LIST_RNO_BASE] = RNO_INIT;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearServerListPacket();
    createSortList();
    mpMenuList = mMenuList;
    mIsListRefresh = false;
    if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        mIsGetCommunityList = true;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqUpdateCommunityCharacterStatus();
    } else {
        mIsGetCommunityList = false;
    }
    // workaround
    const volatile u64& group = DEFAULT_GUI_GROUP;
    mpGUIMenu = registerGUI(uGUIServerSelectSMENUserver::DTI, sUnitExt::ML_UI_AREA2, group);
}

__attribute__((weak)) nMenu::MENU_RET cMenuServerList::moveServerList() {
    DDON_STUB("cMenuServerList::moveServerList")
    return {};
}

void cMenuServerList::exitMenu() {
    this->cMenuBase::exitMenu();
}

s32 cMenuServerList::getServerIndex(u32 i) {
    if (mpMenuList != nullptr) {
        if (static_cast<unsigned int>((mMenuCursor[1] * 256) + mpMenuList[i]) < mSortListCount) {
            return static_cast<s32>(mSortList[static_cast<unsigned int>((mMenuCursor[1] * 256) + mpMenuList[i])]);
        } else {
            return -1;
        }
    } else {
        return 0;
    }
}

CGameServerListInfo* cMenuServerList::getSelectServerInfo() {
    int t0 = mMenuCursor[0];
    if (!mBusyFlag) {
        if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
            if (mpMenuList != nullptr) {
                if (static_cast<unsigned int>((mMenuCursor[1] * 256) + mpMenuList[static_cast<unsigned int>(t0)]) < mSortListCount) {
                    unsigned int t1 = mSortList[static_cast<unsigned int>((mMenuCursor[1] * 256) + mpMenuList[static_cast<unsigned int>(t0)])];
                    if (static_cast<int>(t1) > -1) {
                        return static_cast<CGameServerListInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetServerListPacket()->m_ServerList.getBuffer()[static_cast<int>(t1)]);
                    } else {
                        return nullptr;
                    }
                } else {
                    return nullptr;
                }
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

s32 cMenuServerList::getServerId(s32 cursorPos) {
    if (!mBusyFlag) {
        if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(this), false)) {
            if (mpMenuList != nullptr) {
                if (static_cast<unsigned int>((mMenuCursor[1] * 256) + mpMenuList[static_cast<unsigned int>(cursorPos)]) < mSortListCount) {
                    unsigned int t0 = mSortList[static_cast<unsigned int>((mMenuCursor[1] * 256) + mpMenuList[static_cast<unsigned int>(cursorPos)])];
                    if (static_cast<int>(t0) > -1) {
                        nUserSession::CPacket_S2C_GET_SERVER_LIST_RES* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetServerListPacket();
                        if (t1->m_ServerList.getBuffer()[static_cast<int>(t0)] != nullptr) {
                            return static_cast<CDataGameServerListInfo*>(t1->m_ServerList.getBuffer()[static_cast<int>(t0)])->m_usId;
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

bool cMenuServerList::isChangeServer() {
    return (mMenuRno[0] & -2) == 6;
}

void cMenuServerList::createSortList() {
    memset(static_cast<void*>(&mSortList[0]), 0, 1028ul);
    for (unsigned int i0_3 = 0; i0_3 <= 255u; i0_3 = i0_3 + 1u) {
        sNetwork* t0 = sNetwork::getInstance();
        cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
        nUserSession::CPacket_S2C_GET_SERVER_LIST_RES* t2 = t1->getGetServerListPacket();
        u32 t4 = t2->m_ServerList.mLength;
        if (i0_3 >= t4) {
            break;
        } else {
            sNetwork* t5 = sNetwork::getInstance();
            cNetGameServer* t6 = static_cast<sNetworkExt*>(t5)->getGameServer();
            nUserSession::CPacket_S2C_GET_SERVER_LIST_RES* t7 = t6->getGetServerListPacket();
            MtObject* * t8 = t7->m_ServerList.mpArray;
            MtObject* t9 = t8[i0_3];
            b8 t10 = static_cast<CDataGameServerListInfo*>(t9)->m_bIsHide;
            if (!t10) {
                u32 t11 = mSortListCount;
                mSortList[t11] = i0_3;
                u32 t12 = mSortListCount;
                mSortListCount = t12 + 1u;
            }
        }
    }
    mMenuCursor[1] = 0;
    mMenuNum = 0;
    sNetwork* t13 = sNetwork::getInstance();
    cNetGameServer* t14 = static_cast<sNetworkExt*>(t13)->getGameServer();
    nUserSession::CPacket_S2C_GET_SERVER_LIST_RES* v3_0 = t14->getGetServerListPacket();
    mMenuNum = 0;
    u32 v3_4 = mSortListCount;
    unsigned int v3_1 = mMenuCursor[1] * 256;
    unsigned int i3_5 = 0;
    unsigned int i3_6 = 0;
    unsigned int v4_2;
    unsigned int v5_6;
    for (;;) {
        if ((v3_1 + i3_5) >= v3_4) {
            v5_6 = i3_6;
            break;
        } else {
            unsigned int t15 = mSortList[v3_1 + i3_5];
            u32 t16 = v3_0->m_ServerList.mLength;
            if (t15 >= t16) {
                v4_2 = i3_6;
            } else {
                MtObject* * t17 = v3_0->m_ServerList.mpArray;
                MtObject* t18 = t17[t15];
                if (t18 == nullptr) {
                    v4_2 = i3_6;
                } else {
                    mMenuNum = i3_6 + 1u;
                    v4_2 = i3_6 + 1u;
                }
            }
        }
        if ((i3_5 + 1u) <= 255u) {
            i3_5 += 1u;
            i3_6 = v4_2;
        } else {
            v5_6 = v4_2;
            break;
        }
    }
    if (v5_6 != 0) {
        for (unsigned int i6_0 = 0;;) {
            mMenuList[i6_0] = static_cast<int>(i6_0);
            if ((i6_0 + 1u) < mMenuNum) {
                i6_0 += 1u;
            } else {
                break;
            }
        }
    }
    uGUIBase* t19 = mpGUIMenu;
    if (t19 != nullptr) {
        static_cast<uGUIServerSelectBase*>(t19)->setSleep(false);
    }
}

MtObject* cMenuServerList::MyDTI::newInstance() const {
    return new (16u) cMenuServerList;
}

const MtDTI& cMenuSetJob::getDTI() const {
    return cMenuSetJob::DTI;
}

__attribute__((weak)) void cMenuSetJob::initSetJob(u32 attr, u32& dstJob, bool* pSetting, u32 setNum, uGUIBase* pRefGUI) {
    DDON_STUB("cMenuSetJob::initSetJob")
    /* stub */
}

nMenu::MENU_RET cMenuSetJob::moveSetJob() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case 0:
        baseRno = 1;
    case 1: {
        moveSupportMenu(-1);
        s32 decideSe = 4;
        if (getMenuId(-1) == 13) {
            decideSe = 5;
        }
        if (isCancel(5)) {
            return nMenu::MENU_RET_CANCEL;
        }
        if (isDecideMenu(decideSe, 20)) {
            switch (getMenuId(-1)) {
            case 0:
                if (!mSetting) {
                    mSetting = true;
                } else {
                    mSetting = false;
                }
                break;
            case 1:
                if (mJobAll) {
                    mJobAll = false;
                    mJob = 0;
                } else {
                    mJobAll = true;
                    for (u32 i = 1; i < 11; i++) {
                        if (cGUIUtility::GetValidJobIndex(static_cast<nHuman::JOB_ENUM>(i)) != -1) {
                            setJobBit(mJob, i);
                        }
                    }
                }
                break;
            default: {
                if (mAttr & 1) {
                    flipJobBit(mJob, getJobId(getMenuId(-1)));
                } else {
                    mJob = getJobId(getMenuId(-1));
                }
                u32 jobAllId = 0;
                for (u32 i = 1; i < 11; i++) {
                    if (cGUIUtility::GetValidJobIndex(static_cast<nHuman::JOB_ENUM>(i)) != -1) {
                        setJobBit(jobAllId, i);
                    }
                }
                mJobAll = mJob == jobAllId;
                break;
            }
            case 12:
                if (mpDstSetting != nullptr) {
                    *mpDstSetting = mSetting;
                }
                *mpDstJob = mJob;
                return nMenu::MENU_RET_EXIT;
            case 13:
                return nMenu::MENU_RET_CANCEL;
            }
        }
        break;
    }
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuSetJob::exitMenu() {
    this->cMenuBase::exitMenu();
}

void cMenuSetJob::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (static_cast<unsigned int>(menuId) <= 13) {
        if (((12289u >> (static_cast<unsigned int>(menuId) & 31)) & 1u) == 0) {
            if (mSetting) {
                if ((mAttr & 4u) != 0) {
                    pParts->attr = 1;
                }
            } else {
                pParts->attr = 1;
            }
        }
    } else {
        if (mSetting) {
            if ((mAttr & 4u) != 0) {
                pParts->attr = 1;
            }
        } else {
            pParts->attr = 1;
        }
    }
}

MtObject* cMenuSetJob::MyDTI::newInstance() const {
    return new (16u) cMenuSetJob;
}

const MtDTI& cMenuSetLevel::getDTI() const {
    return cMenuSetLevel::DTI;
}

void cMenuSetLevel::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuSetLevel::MyDTI::newInstance() const {
    return new (16u) cMenuSetLevel;
}

const MtDTI& cMenuSetLimitPreset::getDTI() const {
    return cMenuSetLimitPreset::DTI;
}

__attribute__((weak)) void cMenuSetLimitPreset::initSetLimitPreset(u32 type, u32 attr, u32* dstLevelMin, u32* dstLevelMax, bool* pSetting) {
    DDON_STUB("cMenuSetLimitPreset::initSetLimitPreset")
    /* stub */
}

nMenu::MENU_RET cMenuSetLimitPreset::moveSetLimitPreset() {
    moveMenu();
    s32& baseRno = mMenuRno[SET_LIMIT_RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_MENU;
    case RNO_MENU:
        moveSupportMenu(-1);
        if (isCancel(5)) {
            return nMenu::MENU_RET_CANCEL;
        }
        if (isDecideMenu(4, 20)) {
            switch (getMenuId(-1)) {
            case SET_LIMIT_OFF:
                mSetting = false;
                mMin = 0;
                mMax = 0;
                break;
            case SET_LIMIT_DECIDE:
                if (mpDstSetting != nullptr) {
                    *mpDstSetting = mSetting;
                }
                if (mpDstLevelMin != nullptr) {
                    *mpDstLevelMin = mMin;
                }
                if (mpDstLevelMax != nullptr) {
                    *mpDstLevelMax = mMax;
                }
                return nMenu::MENU_RET_EXIT;
            case SET_LIMIT_CANCEL:
                return nMenu::MENU_RET_CANCEL;
            default: {
                mSetting = true;
                u32 index = getMenuId(-1) - SET_LIMIT_PRESET_TOP;
                if (index < mPresetNum) {
                    mMin = mpPresetTbl[index].min;
                    mMax = mpPresetTbl[index].max;
                }
                break;
            }
            }
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuSetLimitPreset::exitMenu() {
    this->cMenuBase::exitMenu();
}

alignas(4) unsigned char cMenuSetLimitPreset_clanLevelPresetTbl_bytes[24] __asm__("_ZN19cMenuSetLimitPreset18clanLevelPresetTblE") = {0x01, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00};

alignas(4) unsigned char cMenuSetLimitPreset_clanMemberPresetTbl_bytes[32] __asm__("_ZN19cMenuSetLimitPreset19clanMemberPresetTblE") = {0x01, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x15, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x33, 0x00, 0x00, 0x00, 0x63, 0x00, 0x00, 0x00};

MtObject* cMenuSetLimitPreset::MyDTI::newInstance() const {
    return new (16u) cMenuSetLimitPreset;
}

const MtDTI& cMenuSimplePartyReq::getDTI() const {
    return cMenuSimplePartyReq::DTI;
}

__attribute__((weak)) nMenu::MENU_RET cMenuSimplePartyReq::moveSimplePartyReq() {
    DDON_STUB("cMenuSimplePartyReq::moveSimplePartyReq")
    return {};
}

void cMenuSimplePartyReq::exitMenu() {
    cNetGameServer* v0_8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_8->mPartyListInfoVec.mLength != 0) {
        u32 v0_0 = v0_8->mPartyListInfoVec.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mPartyListInfoVec.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_8->mPartyListInfoVec.mpArray[i0_3];
                v1_0 = v0_8->mPartyListInfoVec.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_8->mPartyListInfoVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mPartyListInfoVec.mpArray));
    }
    v0_8->mPartyListInfoVec.mpArray = nullptr;
    v0_8->mPartyListInfoVec.mBufsiz = 0;
    v0_8->mPartyListInfoVec.mLength = 0;
    this->cMenuBase::exitMenu();
}

MtObject* cMenuSimplePartyReq::MyDTI::newInstance() const {
    return new (16u) cMenuSimplePartyReq;
}

const MtDTI& cMenuStartGameSession::getDTI() const {
    return cMenuStartGameSession::DTI;
}

MtObject* cMenuStartGameSession::MyDTI::newInstance() const {
    return new (16u) cMenuStartGameSession;
}

const MtDTI& cMenuSubMenu::getDTI() const {
    return cMenuSubMenu::DTI;
}

void cMenuSubMenu::initSubMenu(s32 menuType, u32 masterId, s32 masterType, MT_CTSTR pName, MT_CTSTR pLastName, MT_CTSTR pClanName) {
    initSubMenuCore(menuType, masterId, masterType, static_cast<cPawnListParam*>(nullptr), static_cast<CDataClientPartyListInfo*>(nullptr), pName, pLastName, pClanName, static_cast<CEntryMemberData*>(nullptr), static_cast<CClanScoutEntrySearchResult*>(nullptr), 0u, false);
}

void cMenuSubMenu::initSubMenu(s32 menuType, u32 masterId, s32 masterType, u32 mSubId) {
    initSubMenuCore(menuType, masterId, masterType, static_cast<cPawnListParam*>(nullptr), static_cast<CDataClientPartyListInfo*>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<CEntryMemberData*>(nullptr), static_cast<CClanScoutEntrySearchResult*>(nullptr), mSubId, false);
}

void cMenuSubMenu::initSubMenu(s32 menuType, u32 masterId, s32 masterType, cPawnListParam* pPawnParam, bool posFix) {
    initSubMenuCore(menuType, masterId, masterType, pPawnParam, static_cast<CDataClientPartyListInfo*>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<CEntryMemberData*>(nullptr), static_cast<CClanScoutEntrySearchResult*>(nullptr), 0u, posFix);
}

void cMenuSubMenu::initSubMenu(s32 menuType, u32 masterId, s32 masterType, CEntryMemberData* pEntryMember) {
    initSubMenuCore(menuType, masterId, masterType, static_cast<cPawnListParam*>(nullptr), static_cast<CDataClientPartyListInfo*>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), pEntryMember, static_cast<CClanScoutEntrySearchResult*>(nullptr), 0u, false);
}

void cMenuSubMenu::initSubMenu(s32 menuType, CClanScoutEntrySearchResult* pScoutEntryParam) {
    initSubMenuCore(menuType, pScoutEntryParam->m_CommunityCharacterBaseInfo.m_unCharacterID, 7, static_cast<cPawnListParam*>(nullptr), static_cast<CDataClientPartyListInfo*>(nullptr), pScoutEntryParam->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName.ptr(), pScoutEntryParam->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName.ptr(), pScoutEntryParam->m_CommunityCharacterBaseInfo.m_wstrClanName.ptr(), static_cast<CEntryMemberData*>(nullptr), pScoutEntryParam, 0u, false);
}

__attribute__((weak)) void cMenuSubMenu::initSubMenuCore(s32 menuType, u32 masterId, s32 masterType, cPawnListParam* pPawnParam, CDataClientPartyListInfo* pPartyParam, MT_CTSTR pName, MT_CTSTR pLastName, MT_CTSTR pClanName, CEntryMemberData* pEntryMember, CClanScoutEntrySearchResult* pScoutEntryParam, u32 subId, bool posFix) {
    DDON_STUB("cMenuSubMenu::initSubMenuCore")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuSubMenu::moveSubMenu() {
    DDON_STUB("cMenuSubMenu::moveSubMenu")
    return {};
}

void cMenuSubMenu::exitMenu() {
    if (mName.value != nullptr) {
        if ("" != mName.ptr()) {
            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
            }
            mName.value = nullptr;
        }
    }
    if (mClanNickname.value != nullptr) {
        if ("" != mClanNickname.ptr()) {
            if (sceAtomicAdd32Relaxed(&mClanNickname.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mClanNickname.value));
            }
            mClanNickname.value = nullptr;
        }
    }
    if (mIsSingletonMenu) {
        if (mpRefGUI == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    this->cMenuBase::exitMenu();
}

void cMenuSubMenu::setBasePointerPrio(cMenuBase* pMenuBase) {
    uGUIBase* pGUI = pMenuBase->getGUI();
    if (pGUI != nullptr) {
        setBasePointerPrio(pGUI->getNextBasePointerPriority());
    }
}

void cMenuSubMenu::setBasePointerPrio(uGUIBase* pParentGUI) {
    mBasePointerPrio = pParentGUI->mBasePointerPrio - pParentGUI->mPointerPrioRange;
    if (mpGUIMenu == nullptr) {
        if (mpRefGUI != nullptr) {
            mpRefGUI->mBasePointerPrio = mBasePointerPrio;
        }
    } else {
        mpGUIMenu->mBasePointerPrio = mBasePointerPrio;
    }
}

__attribute__((weak)) void cMenuSubMenu::setupGUIMenu() {
    DDON_STUB("cMenuSubMenu::setupGUIMenu")
    /* stub */
}

void cMenuSubMenu::createBaseInfo(CCommunityCharacterBaseInfo& baseInfo) {
    baseInfo.m_unCharacterID = mCharacterId;
    baseInfo.m_CharacterName.m_wstrFirstName = mCharacterName.getFirstName();
    baseInfo.m_CharacterName.m_wstrLastName = mCharacterName.getLastName();
    baseInfo.m_wstrClanName = mClanNickname;
}

__attribute__((weak)) void cMenuSubMenu::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    DDON_STUB("cMenuSubMenu::checkMenuPartsParam")
    /* stub */
}

void cMenuSubMenu::setBaseInfo(const CCommunityCharacterBaseInfo& info) {
    // Approximate from the ELF
    mCharacterId = info.m_unCharacterID;
    snprintf(&mCharacterName.mFirstName[0], 13ul, "%s", info.m_CharacterName.m_wstrFirstName.ptr());
    snprintf(&mCharacterName.mLastName[0], 9ul, "%s", info.m_CharacterName.m_wstrLastName.ptr());
    MtString::STRING* t1 = info.m_wstrClanName.value;
    if (info.m_wstrClanName.ptr() == mClanNickname.ptr()) {
        return;
    }
    if (mClanNickname.value != nullptr) {
        if (sceAtomicAdd32Relaxed(&mClanNickname.value->ref, -1) == 1) {
            (MtString::mpAllocator)->memFree(static_cast<void*>(mClanNickname.value));
            mClanNickname.value = nullptr;
            size_t t2 = strlen(info.m_wstrClanName.ptr());
            if (static_cast<unsigned int>(t2) != 0) {
                void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                mClanNickname.value = static_cast<MtString::STRING*>(t3);
                mClanNickname.value->ref = 1;
                mClanNickname.value->length = static_cast<unsigned int>(t2);
                strcpy(reinterpret_cast<char*>(mClanNickname.value->str), info.m_wstrClanName.ptr());
            } else {
                mClanNickname.value = nullptr;
            }
        } else {
            mClanNickname.value = nullptr;
            size_t t2 = strlen(info.m_wstrClanName.ptr());
            if (static_cast<unsigned int>(t2) != 0) {
                void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                mClanNickname.value = static_cast<MtString::STRING*>(t3);
                mClanNickname.value->ref = 1;
                mClanNickname.value->length = static_cast<unsigned int>(t2);
                strcpy(reinterpret_cast<char*>(mClanNickname.value->str), info.m_wstrClanName.ptr());
            } else {
                mClanNickname.value = nullptr;
            }
        }
    } else {
        size_t t2 = strlen(info.m_wstrClanName.ptr());
        if (static_cast<unsigned int>(t2) != 0) {
            void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
            mClanNickname.value = static_cast<MtString::STRING*>(t3);
            mClanNickname.value->ref = 1;
            mClanNickname.value->length = static_cast<unsigned int>(t2);
            strcpy(reinterpret_cast<char*>(mClanNickname.value->str), info.m_wstrClanName.ptr());
        } else {
            mClanNickname.value = nullptr;
        }
    }
}

__attribute__((weak)) void cMenuSubMenu::setContextInfo(const cContextInstHm& context) {
    DDON_STUB("cMenuSubMenu::setContextInfo")
    /* stub */
}

void cMenuSubMenu::createMenuList() {
    static const s32 partyMemberMyselfMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_STATUS,
        SUB_MENU_LEADER,
        SUB_MENU_PARTY_BREAKUP,
    };
    static const s32 partyMemberMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_LEADER,
        SUB_MENU_KICK,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_AUTORUN,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 partyMemberPrepareMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_KICK,
        SUB_MENU_GROUP_CHAT,
    };
    static const s32 partyInPlMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_PARTY_DETAIL,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 partyInPawnMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
    };
    static const s32 reqListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_CANCEL_INVITE,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_PARTY_DETAIL,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 inviteMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_PARTY_JOIN,
        SUB_MENU_PARTY_DECLINE,
        SUB_MENU_PARTY_DETAIL,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 clanMenuList[] = {
        SUB_MENU_CLAN_DETAIL,
        SUB_MENU_APPLY_CLAN,
    };
    static const s32 clanApplyListMenuList[] = {
        SUB_MENU_CLAN_DETAIL,
        SUB_MENU_CANCEL_APPLY_CLAN,
    };
    static const s32 clanJoinReqListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_ALLOW_APPLY_CLAN,
        SUB_MENU_DENY_APPLY_CLAN,
    };
    static const s32 clanMemberListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 clanScoutListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_CLAN_INVITE,
    };
    static const s32 clanInvitedListMenuList[] = {
        SUB_MENU_CLAN_DETAIL,
        SUB_MENU_ALLOW_INVITE_CLAN,
        SUB_MENU_DENY_INVITE_CLAN,
    };
    static const s32 clanInviteListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_CANCEL_CLAN_INVITE,
    };
    static const s32 clanDirectInvitedListMenuList[] = {
        SUB_MENU_CLAN_DETAIL,
        SUB_MENU_ALLOW_INVITE_CLAN_DIRECT,
        SUB_MENU_DENY_INVITE_CLAN_DIRECT,
    };
    static const s32 friendMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_TELL,
        SUB_MENU_FAVORITE_FRIEND,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_REMOVE_FRIEND,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 friendApplyingListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_CANCEL_FRIEND,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 friendAppliedListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_ALLOW_APPLY_FRIEND,
        SUB_MENU_DENY_APPLY_FRIEND,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 pawnSearchListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_RENTAL_PAWN,
    };
    static const s32 mainPawnListMenuList[] = {
        SUB_MENU_PAWN_POINT,
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_STATUS,
        SUB_MENU_PAWN_SET_PARTNER,
        SUB_MENU_CUSTOMIZE_PAWN,
        SUB_MENU_PAWN_HISTORY,
        SUB_MENU_PAWN_REG_SETTING,
        SUB_MENU_PAWN_CRAFT_RESET,
        SUB_MENU_PAWN_DELETE,
    };
    static const s32 supportPawnListMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_FAVORITE_PAWN,
        SUB_MENU_PAWN_RETURN,
    };
    static const s32 entryMemberMenuList[] = {
        SUB_MENU_CARD,
    };
    static const s32 groupChatMemberMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_GROUP_CHAT_KICK,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 touchPlMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_ADD_BLACKLIST,
        SUB_MENU_AUTORUN,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 touchPawnMenuList[] = {
        SUB_MENU_PAWN_TALK,
        SUB_MENU_CARD,
        SUB_MENU_KICK,
    };
    static const s32 blackMenuList[] = {
        SUB_MENU_REMOVE_BLACKLIST,
    };
    static const s32 recentMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_ADD_BLACKLIST,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 chatLogMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_TELL,
        SUB_MENU_INVITE,
        SUB_MENU_FRIEND,
        SUB_MENU_ADD_BLACKLIST,
        SUB_MENU_INVITE_ENTRY,
    };
    static const s32 mailMenuList[] = {
        SUB_MENU_DELETE_MAIL,
    };
    static const s32 lostPawnMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_STATUS,
        SUB_MENU_LOST_PAWN_REVIVE,
    };
    static const s32 characterMenuList[] = {
        SUB_MENU_CARD,
        SUB_MENU_INVITE,
        SUB_MENU_TELL,
        SUB_MENU_FRIEND,
        SUB_MENU_GROUP_CHAT,
        SUB_MENU_INVITE_ENTRY,
    };
    struct stMenuList {
        const s32* pTbl;
        u32 listNum;
    };
    static const stMenuList menuTblList[SUB_MENU_TYPE_MAX] = {
        {partyMemberMyselfMenuList, 4},
        {partyMemberMenuList, 8},
        {partyMemberPrepareMenuList, 5},
        {partyInPlMenuList, 7},
        {partyInPawnMenuList, 2},
        {reqListMenuList, 7},
        {inviteMenuList, 8},
        {clanMenuList, 2},
        {clanApplyListMenuList, 2},
        {clanJoinReqListMenuList, 3},
        {clanMemberListMenuList, 5},
        {clanMemberListMenuList, 5},
        {clanScoutListMenuList, 2},
        {clanInvitedListMenuList, 3},
        {clanInviteListMenuList, 2},
        {clanDirectInvitedListMenuList, 3},
        {friendMenuList, 7},
        {friendApplyingListMenuList, 5},
        {friendAppliedListMenuList, 6},
        {pawnSearchListMenuList, 2},
        {mainPawnListMenuList, 10},
        {supportPawnListMenuList, 4},
        {entryMemberMenuList, 1},
        {groupChatMemberMenuList, 6},
        {touchPlMenuList, 8},
        {touchPawnMenuList, 3},
        {blackMenuList, 1},
        {recentMenuList, 7},
        {chatLogMenuList, 6},
        {mailMenuList, 1},
        {lostPawnMenuList, 3},
        {characterMenuList, 6},
    };
    const s32* pTbl = menuTblList[mMenuType].pTbl;
    createMenuListTbl(pTbl, menuTblList[mMenuType].listNum);
    switch (mMenuType) {
    case SUB_MENU_TYPE_PARTY_MEMBER:
        if (mMasterType != SUB_MENU_MASTER_TYPE_PL) {
            break;
        }
    case SUB_MENU_TYPE_FRIEND:
    case SUB_MENU_TYPE_RECENT_LIST:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_INVITE, nullptr)) {
            addMenuList(SUB_MENU_CLAN_DIRECT_INVITE);
        }
        break;
    case SUB_MENU_TYPE_PARTY_IN_PAWN:
        switch (mMasterType) {
        case SUB_MENU_MASTER_TYPE_MY_PAWN:
            if (sContextManager::getInstance()->isExistPartyPawn(1, mPawnId, true)) {
                convertInviteToKick();
            }
            break;
        case SUB_MENU_MASTER_TYPE_RENTAL_PAWN:
            if (sContextManager::getInstance()->isExistPartyPawn(2, mPawnId, true)) {
                convertInviteToKick();
            }
            break;
        }
        switch (mMasterType) {
        case SUB_MENU_MASTER_TYPE_MY_PAWN:
            addMenuList(SUB_MENU_STATUS);
            break;
        case SUB_MENU_MASTER_TYPE_RENTAL_PAWN:
            addMenuList(SUB_MENU_FAVORITE_PAWN);
            break;
        }
        break;
    case SUB_MENU_TYPE_PAWN_SEARCH_LIST:
        switch (mMasterType) {
        case SUB_MENU_MASTER_TYPE_SEARCH_PAWN:
            addMenuList(SUB_MENU_FAVORITE_PAWN);
            break;
        case SUB_MENU_MASTER_TYPE_FAVORITE_PAWN:
            addMenuList(SUB_MENU_FAVORITE_OFF);
            break;
        }
        break;
    case SUB_MENU_TYPE_ENTRY_MEMBER:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isMySelfCharacterId(mCharacterId)) {
            addMenuList(SUB_MENU_STATUS);
        } else {
            addMenuList(SUB_MENU_TELL);
            addMenuList(SUB_MENU_FRIEND);
            addMenuList(SUB_MENU_GROUP_CHAT);
        }
        break;
    case SUB_MENU_TYPE_CLAN_MY_MEMBER_LIST:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_MASTER_NEGOTIATE, nullptr)) {
            addMenuList(SUB_MENU_CHANGE_CLAN_MASTER);
        }
    case SUB_MENU_TYPE_CLAN_MEMBER_LIST:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isMySelfCharacterId(mCharacterId)) {
            addMenuList(SUB_MENU_GROUP_CHAT);
        }
        if (mMenuType == SUB_MENU_TYPE_CLAN_MY_MEMBER_LIST) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_MEMBER_KICK, nullptr)) {
                addMenuList(SUB_MENU_EXPEL_CLAN_MEMBER);
            }
        }
        if (mMenuType == SUB_MENU_TYPE_CLAN_MY_MEMBER_LIST) {
            addMenuList(SUB_MENU_CLAN_AUTHORITY);
        }
        break;
    case SUB_MENU_TYPE_TOUCH_PL:
        if (sContextManager::getInstance()->isPartyMember(mCharacterId, 0)) {
            convertInviteToKick();
        }
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_INVITE, nullptr)) {
            addMenuList(SUB_MENU_CLAN_DIRECT_INVITE);
        }
        break;
    case SUB_MENU_TYPE_MAIN_PAWN:
        if (sContextManager::getInstance()->isExistPartyPawn(1, mPawnId, true)) {
            convertInviteToKick();
        }
        break;
    case SUB_MENU_TYPE_SUPPORT_PAWN:
        if (sContextManager::getInstance()->isExistPartyPawn(2, mPawnId, true)) {
            convertInviteToKick();
        }
        break;
    case SUB_MENU_TYPE_MAIL:
        if (mCharacterId != 0) {
            addMenuList(SUB_MENU_CARD);
        }
        break;
    }
}

uDDOModel* cMenuSubMenu::searchUnit(u32 charId, u32 pawnId) {
    // Approximate from the ELF
    cContextInstHm* v6_13;
    if (charId == 0) {
        if (pawnId == 0) {
            return nullptr;
        } else {
            for (unsigned int i5_3 = 0;;) {
                cContextInstHm* t2 = sContextManager::getInstance()->getContextPartyPlayerIndex(i5_3, true);
                if (t2 != nullptr) {
                    if (cContextInterface::getHumanType(t2) == 1) {
                        if (pawnId == cContextInterface::getPawnId(t2)) {
                            v6_13 = t2;
                            break;
                        }
                    }
                }
                if ((i5_3 + 1u) > 7u) {
                    return nullptr;
                } else {
                    i5_3 += 1u;
                }
            }
        }
    } else {
        unsigned int i3_11;
        if (!static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            i3_11 = 0;
        } else {
            for (unsigned int i0_3 = 0; i0_3 <= 99u; i0_3 += 1u) {
                cContextInstHm* t0 = sContextManager::getInstance()->getContextPlayerIndex(i0_3, true);
                if (t0 != nullptr) {
                    if (cContextInterface::getHumanType(t0) == 0) {
                        if (charId == cContextInterface::getPlCharacterId(t0)) {
                            v6_13 = t0;
                            return sPlayerManager::getInstance()->getPlayer(v6_13);
                        }
                    }
                }
            }
            i3_11 = 0;
        }
        for (;;) {
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerIndex(i3_11, true);
            if (t1 != nullptr) {
                if (cContextInterface::getHumanType(t1) == 0) {
                    if (charId == cContextInterface::getPlCharacterId(t1)) {
                        v6_13 = t1;
                        break;
                    }
                }
            }
            if ((i3_11 + 1u) > 7u) {
                return nullptr;
            } else {
                i3_11 += 1u;
            }
        }
    }
    return sPlayerManager::getInstance()->getPlayer(v6_13);
}

MtObject* cMenuSubMenu::MyDTI::newInstance() const {
    return new (16u) cMenuSubMenu;
}

const MtDTI& cMenuTraining::getDTI() const {
    return cMenuTraining::DTI;
}

__attribute__((weak)) void cMenuTraining::initMenuTraining(u32 moveline) {
    DDON_STUB("cMenuTraining::initMenuTraining")
    /* stub */
}

__attribute__((weak)) nMenu::MENU_RET cMenuTraining::moveMenuTraining() {
    DDON_STUB("cMenuTraining::moveMenuTraining")
    return {};
}

MtObject* cMenuTraining::MyDTI::newInstance() const {
    return new (16u) cMenuTraining;
}

const MtDTI& cMenuTreasuresLot::getDTI() const {
    return cMenuTreasuresLot::DTI;
}

void cMenuTreasuresLot::initTreasuresLotMenu(u32 type, u32 moveLine) {
    cMenuBase::initMenu();
    mUseGUIMenu = false;
    mCheckDraw = false;
    mpGUIGPShop = nullptr;
    mpGUITopSel = nullptr;
    mpGUIBoughtBox = nullptr;
    mpGUIGPShopDialog = nullptr;
    mType = type;
    mMoveLine = moveLine;
    mIsInit = true;
    mMenuRno[TREASURESLOT_RNO_BASE] = RNO_LOT_MENU_SETLECT;
    
    uGUIBoxGachaInfo* const pGUI = new (16u) uGUIBoxGachaInfo;
    if (pGUI != nullptr) {
        mpGUIMenu = pGUI;
        pGUI->setGUIMove(false);
        constexpr u32 t1 = 0xae15;
        *reinterpret_cast<bool*>(reinterpret_cast<char*>(pGUI) + t1) = false;
        pGUI->setWindowActive(false);
        mUseGUIMenu = true;
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mMoveLine), mpGUIMenu, sUnitExt::GPT_UI_SUB);
        static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::GACHA, sGUIExt::SHOPTITLE_TYPE::GP_CT);
        static_cast<sGUIExt*>(sGUI::getInstance())->setMoveQuestActive(false);
    }
    
    uGUIPopTopSel* const t2 = new (16u) uGUIPopTopSel(false, 0u);
    mpGUITopSel = t2;
    if (t2 != nullptr) {
        constexpr u32 t3 = 0xa94;
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(t2) + t3) = uGUIPopTopSel::MODE_GACHA;
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(mMoveLine), t2, sUnitExt::GPT_UI_SUB);
        mpGUITopSel->begin();
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuTreasuresLot::moveTreasuresLotMenu() {
    DDON_STUB("cMenuTreasuresLot::moveTreasuresLotMenu")
    return {};
}

void cMenuTreasuresLot::updatePtr() {
    cMenuBase::updatePtr();
    nDDOUtility::updateUnitPtr(&mpGUIGPShopDialog);
    nDDOUtility::updateUnitPtr(&mpGUIBoughtBox);
    nDDOUtility::updateUnitPtr(&mpGUITopSel);
    nDDOUtility::updateUnitPtr(&mpGUIGPShop);
}

void cMenuTreasuresLot::exitMenu() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setMoveQuestActive(true);
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    if (mpGUIGPShopDialog != nullptr) {
        mpGUIGPShopDialog->kill();
        mpGUIGPShopDialog = nullptr;
    }
    if (mpGUIBoughtBox != nullptr) {
        mpGUIBoughtBox->kill();
        mpGUIBoughtBox = nullptr;
    }
    if (mpGUITopSel != nullptr) {
        mpGUITopSel->kill();
        mpGUITopSel = nullptr;
    }
    if (mpGUIGPShop != nullptr) {
        mpGUIGPShop->kill();
        mpGUIGPShop = nullptr;
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuTreasuresLot::MyDTI::newInstance() const {
    return new (16u) cMenuTreasuresLot;
}

const MtDTI& cMenuTreasuresLotAnnounce::getDTI() const {
    return cMenuTreasuresLotAnnounce::DTI;
}

void cMenuTreasuresLotAnnounce::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuTreasuresLotAnnounce::MyDTI::newInstance() const {
    return new (16u) cMenuTreasuresLotAnnounce;
}

const MtDTI& cMenuUILargeSetting::getDTI() const {
    return cMenuUILargeSetting::DTI;
}

nMenu::MENU_RET cMenuUILargeSetting::move() {
    moveMenu();
    switch (static_cast<unsigned int>(mMenuRno[0] - 1)) {
        case 0:
        {
            if (mpDialogFlow != nullptr) {
                cMenuDialogFlow::RET t0 = mpDialogFlow->moveFlow();
                if (t0 != cMenuDialogFlow::RET_DLG_NULL) {
                    if (t0 == cMenuDialogFlow::RET_DLG_CHOICE) {
                        if (getDialogFlow()->getDialogId() == 1) {
                            if (getDialogFlow()->mChoice != 0) {
                                bool t1 = isLarge;
                                static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mUILarge = t1;
                                getDialogFlow()->retryFlow(0);
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                mMenuRno[0] = 2;
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        } else {
                            if (getDialogFlow()->getDialogId() == 0) {
                                s32 t8 = getDialogFlow()->mChoice;
                                static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mUILarge = t8 == 0;
                                getDialogFlow()->retryFlow(1);
                                return nMenu::MENU_RET_CONTINUE;
                            } else {
                                return nMenu::MENU_RET_CONTINUE;
                            }
                        }
                    } else {
                        if (t0 == cMenuDialogFlow::RET_DLG_SET_DLG) {
                            if (getDialogFlow()->getDialogId() == 1) {
                                sArchiveManager* t2 = sArchiveManager::getInstance();
                                ARC_TAGID t3 = rArchiveListArray::convTagId("systemFlow");
                                cResource* t4 = t2->createRes(t3, rArchiveListArray::convSearchId("RES_ID_SYSTEM_MESSASGE_GMD"), 1u, false);
                                cMenuDialogFlow* t5 = getDialogFlow();
                                MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<const rGUIMessage*>(t4), 23u);
                                MT_CTSTR t7 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                                t5->setDialogNoCancel(nGUIExt::DIALOG_TYPE_NORMAL, t6, 0, t7, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                if (t4 != nullptr) {
                                    t4->release();
                                    return nMenu::MENU_RET_CONTINUE;
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            } else {
                                if (getDialogFlow()->getDialogId() == 0) {
                                    sArchiveManager* t9 = sArchiveManager::getInstance();
                                    ARC_TAGID t10 = rArchiveListArray::convTagId("systemFlow");
                                    cResource* t11 = t9->createRes(t10, rArchiveListArray::convSearchId("RES_ID_SYSTEM_MESSASGE_GMD"), 1u, false);
                                    cMenuDialogFlow* t12 = getDialogFlow();
                                    MT_CTSTR t13 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<const rGUIMessage*>(t11), 20u);
                                    MT_CTSTR t14 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<const rGUIMessage*>(t11), 21u);
                                    t12->setDialogNoCancel(nGUIExt::DIALOG_TYPE_ROW_BUTTON, t13, 0, t14, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<const rGUIMessage*>(t11), 22u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                                    if (t11 != nullptr) {
                                        t11->release();
                                        return nMenu::MENU_RET_CONTINUE;
                                    } else {
                                        return nMenu::MENU_RET_CONTINUE;
                                    }
                                } else {
                                    return nMenu::MENU_RET_CONTINUE;
                                }
                            }
                        } else {
                            return nMenu::MENU_RET_CONTINUE;
                        }
                    }
                } else {
                    mMenuRno[0] = 2;
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                mMenuRno[0] = 2;
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 1:
        {
            static_cast<sSavedataExt*>(sSavedata::getInstance())->saveData(SAVEDATA_TYPE_MAIN);
            mMenuRno[0] = 3;
            return nMenu::MENU_RET_CONTINUE;
        }
        case 2:
        {
            if (!static_cast<sSavedataExt*>(sSavedata::getInstance())->isBusy()) {
                mMenuRno[0] = 4;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            return nMenu::MENU_RET_EXIT;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

MtObject* cMenuUILargeSetting::MyDTI::newInstance() const {
    return new (16u) cMenuUILargeSetting;
}

const MtDTI& cMenuUpdateCommunityList::getDTI() const {
    return cMenuUpdateCommunityList::DTI;
}

void cMenuUpdateCommunityList::initUpdateCommunityList(bool isGetRecentList) {
    initMenu();
    mMenuCursor[0] = 0;
    mMenuRno[0] = 0;
    mIsGetRecentList = isGetRecentList;
}

__attribute__((weak)) nMenu::MENU_RET cMenuUpdateCommunityList::moveUpdateCommunityList() {
    DDON_STUB("cMenuUpdateCommunityList::moveUpdateCommunityList")
    return {};
}

void cMenuUpdateCommunityList::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuUpdateCommunityList::MyDTI::newInstance() const {
    return new (16u) cMenuUpdateCommunityList;
}

inline cMenuBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuBase::MyDTI cMenuBase::DTI("cMenuBase", &::MtObject::DTI, 176ul, 0u, 0u);

inline cMenuMatchingProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMatchingProfile::MyDTI cMenuMatchingProfile::DTI("cMenuMatchingProfile", &::cMenuBase::DTI, 488ul, 0u, 0u);

inline cMenuGetMatchingProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetMatchingProfile::MyDTI cMenuGetMatchingProfile::DTI("cMenuGetMatchingProfile", &::cMenuBase::DTI, 208ul, 0u, 0u);

inline cMenuPartyManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPartyManager::MyDTI cMenuPartyManager::DTI("cMenuPartyManager", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuPartyMemberList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPartyMemberList::MyDTI cMenuPartyMemberList::DTI("cMenuPartyMemberList", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuSearchFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSearchFilter::MyDTI cMenuSearchFilter::DTI("cMenuSearchFilter", &::cMenuBase::DTI, 264ul, 0u, 0u);

inline cMenuSimplePartyReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSimplePartyReq::MyDTI cMenuSimplePartyReq::DTI("cMenuSimplePartyReq", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuPartyReq::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPartyReq::MyDTI cMenuPartyReq::DTI("cMenuPartyReq", &::cMenuBase::DTI, 216ul, 0u, 0u);

inline cMenuPartyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPartyList::MyDTI cMenuPartyList::DTI("cMenuPartyList", &::cMenuBase::DTI, 480ul, 0u, 0u);

inline cMenuPartyListMemberInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPartyListMemberInfo::MyDTI cMenuPartyListMemberInfo::DTI("cMenuPartyListMemberInfo", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCharacterList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCharacterList::MyDTI cMenuCharacterList::DTI("cMenuCharacterList", &::cMenuBase::DTI, 480ul, 0u, 0u);

inline cMenuQuickMatchSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuQuickMatchSelect::MyDTI cMenuQuickMatchSelect::DTI("cMenuQuickMatchSelect", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuQuickMatch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuQuickMatch::MyDTI cMenuQuickMatch::DTI("cMenuQuickMatch", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuQuickMatchRetry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuQuickMatchRetry::MyDTI cMenuQuickMatchRetry::DTI("cMenuQuickMatchRetry", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuQuickMatchCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuQuickMatchCancel::MyDTI cMenuQuickMatchCancel::DTI("cMenuQuickMatchCancel", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuPawnReqMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnReqMenu::MyDTI cMenuPawnReqMenu::DTI("cMenuPawnReqMenu", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuPawnReqList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnReqList::MyDTI cMenuPawnReqList::DTI("cMenuPawnReqList", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuMyPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMyPawnList::MyDTI cMenuMyPawnList::DTI("cMenuMyPawnList", &::cMenuBase::DTI, 272ul, 0u, 0u);

inline cMenuRentalPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuRentalPawnList::MyDTI cMenuRentalPawnList::DTI("cMenuRentalPawnList", &::cMenuBase::DTI, 272ul, 0u, 0u);

inline cMenuPawnSearch::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnSearch::MyDTI cMenuPawnSearch::DTI("cMenuPawnSearch", &::cMenuBase::DTI, 904ul, 0u, 0u);

inline cMenuLostPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuLostPawnList::MyDTI cMenuLostPawnList::DTI("cMenuLostPawnList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuLostPawnRevive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuLostPawnRevive::MyDTI cMenuLostPawnRevive::DTI("cMenuLostPawnRevive", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuPawnManageMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnManageMenu::MyDTI cMenuPawnManageMenu::DTI("cMenuPawnManageMenu", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuPawnManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnManager::MyDTI cMenuPawnManager::DTI("cMenuPawnManager", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuPawnReturn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnReturn::MyDTI cMenuPawnReturn::DTI("cMenuPawnReturn", &::cMenuBase::DTI, 208ul, 0u, 0u);

inline cMenuPawnFeedback::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnFeedback::MyDTI cMenuPawnFeedback::DTI("cMenuPawnFeedback", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuPawnDelete::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnDelete::MyDTI cMenuPawnDelete::DTI("cMenuPawnDelete", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuPawnHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnHistory::MyDTI cMenuPawnHistory::DTI("cMenuPawnHistory", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuPawnShareRange::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnShareRange::MyDTI cMenuPawnShareRange::DTI("cMenuPawnShareRange", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuEditFavoritePawn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditFavoritePawn::MyDTI cMenuEditFavoritePawn::DTI("cMenuEditFavoritePawn", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuPawnRental::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnRental::MyDTI cMenuPawnRental::DTI("cMenuPawnRental", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuCreateGameSession::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCreateGameSession::MyDTI cMenuCreateGameSession::DTI("cMenuCreateGameSession", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuJoinGameSession::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuJoinGameSession::MyDTI cMenuJoinGameSession::DTI("cMenuJoinGameSession", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuEntryGameSession::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryGameSession::MyDTI cMenuEntryGameSession::DTI("cMenuEntryGameSession", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuStartGameSession::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuStartGameSession::MyDTI cMenuStartGameSession::DTI("cMenuStartGameSession", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuJoinPartyFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuJoinPartyFlow::MyDTI cMenuJoinPartyFlow::DTI("cMenuJoinPartyFlow", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuBreakupParty::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuBreakupParty::MyDTI cMenuBreakupParty::DTI("cMenuBreakupParty", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuPlDeadMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPlDeadMenu::MyDTI cMenuPlDeadMenu::DTI("cMenuPlDeadMenu", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuPawnRevive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnRevive::MyDTI cMenuPawnRevive::DTI("cMenuPawnRevive", &::cMenuBase::DTI, 232ul, 0u, 0u);

inline cMenuCustomize::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCustomize::MyDTI cMenuCustomize::DTI("cMenuCustomize", &::cMenuBase::DTI, 6688ul, 0u, 0u);

inline cMenuPawnPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnPoint::MyDTI cMenuPawnPoint::DTI("cMenuPawnPoint", &::cMenuBase::DTI, 216ul, 0u, 0u);

inline cMenuUILargeSetting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuUILargeSetting::MyDTI cMenuUILargeSetting::DTI("cMenuUILargeSetting", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftMenu::MyDTI cMenuCraftMenu::DTI("cMenuCraftMenu", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuCraftProcessMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftProcessMenu::MyDTI cMenuCraftProcessMenu::DTI("cMenuCraftProcessMenu", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftMyPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftMyPawnList::MyDTI cMenuCraftMyPawnList::DTI("cMenuCraftMyPawnList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftRecipeList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftRecipeList::MyDTI cMenuCraftRecipeList::DTI("cMenuCraftRecipeList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftUpGradeList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftUpGradeList::MyDTI cMenuCraftUpGradeList::DTI("cMenuCraftUpGradeList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftSupportFrame::cMenuCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftSupportFrame::cMenuCtrl::MyDTI cMenuCraftSupportFrame::cMenuCtrl::DTI("cMenuCraftSupportFrame::cMenuCtrl", &::MtObject::DTI, 16ul, 0u, 0u);

inline cMenuCraftSupportFrame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftSupportFrame::MyDTI cMenuCraftSupportFrame::DTI("cMenuCraftSupportFrame", &::cMenuBase::DTI, 280ul, 0u, 0u);

inline cMenuCraftSupportList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftSupportList::MyDTI cMenuCraftSupportList::DTI("cMenuCraftSupportList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftCreateItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftCreateItem::MyDTI cMenuCraftCreateItem::DTI("cMenuCraftCreateItem", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuCraftUpGradeItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftUpGradeItem::MyDTI cMenuCraftUpGradeItem::DTI("cMenuCraftUpGradeItem", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftElementFrame::cMenuCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftElementFrame::cMenuCtrl::MyDTI cMenuCraftElementFrame::cMenuCtrl::DTI("cMenuCraftElementFrame::cMenuCtrl", &::MtObject::DTI, 16ul, 0u, 0u);

inline cMenuCraftElementFrame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftElementFrame::MyDTI cMenuCraftElementFrame::DTI("cMenuCraftElementFrame", &::cMenuBase::DTI, 272ul, 0u, 0u);

inline cMenuCraftElementItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftElementItem::MyDTI cMenuCraftElementItem::DTI("cMenuCraftElementItem", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuCraftColorFrame::cMenuCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftColorFrame::cMenuCtrl::MyDTI cMenuCraftColorFrame::cMenuCtrl::DTI("cMenuCraftColorFrame::cMenuCtrl", &::MtObject::DTI, 16ul, 0u, 0u);

inline cMenuCraftColorFrame::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftColorFrame::MyDTI cMenuCraftColorFrame::DTI("cMenuCraftColorFrame", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuCraftColorItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftColorItem::MyDTI cMenuCraftColorItem::DTI("cMenuCraftColorItem", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuCraftPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftPoint::MyDTI cMenuCraftPoint::DTI("cMenuCraftPoint", &::cMenuBase::DTI, 208ul, 0u, 0u);

inline cMenuCraftTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftTask::MyDTI cMenuCraftTask::DTI("cMenuCraftTask", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuCraftItemSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftItemSelect::MyDTI cMenuCraftItemSelect::DTI("cMenuCraftItemSelect", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuSubMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSubMenu::MyDTI cMenuSubMenu::DTI("cMenuSubMenu", &::cMenuBase::DTI, 568ul, 0u, 0u);

inline cMenuInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuInvite::MyDTI cMenuInvite::DTI("cMenuInvite", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuGetFriendList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetFriendList::MyDTI cMenuGetFriendList::DTI("cMenuGetFriendList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuFriendList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuFriendList::MyDTI cMenuFriendList::DTI("cMenuFriendList", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuApplyFriend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApplyFriend::MyDTI cMenuApplyFriend::DTI("cMenuApplyFriend", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuCancelFriend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCancelFriend::MyDTI cMenuCancelFriend::DTI("cMenuCancelFriend", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuApproveFriend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuApproveFriend::MyDTI cMenuApproveFriend::DTI("cMenuApproveFriend", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuRemoveFriend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuRemoveFriend::MyDTI cMenuRemoveFriend::DTI("cMenuRemoveFriend", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuFavoriteFriend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuFavoriteFriend::MyDTI cMenuFavoriteFriend::DTI("cMenuFavoriteFriend", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuSetLevel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetLevel::MyDTI cMenuSetLevel::DTI("cMenuSetLevel", &::cMenuBase::DTI, 248ul, 0u, 0u);

inline cMenuSetLimitPreset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetLimitPreset::MyDTI cMenuSetLimitPreset::DTI("cMenuSetLimitPreset", &::cMenuBase::DTI, 248ul, 0u, 0u);

inline cMenuSetJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuSetJob::MyDTI cMenuSetJob::DTI("cMenuSetJob", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuGetCharacterName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetCharacterName::MyDTI cMenuGetCharacterName::DTI("cMenuGetCharacterName", &::cMenuBase::DTI, 216ul, 0u, 0u);

inline cMenuGetPawnName::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetPawnName::MyDTI cMenuGetPawnName::DTI("cMenuGetPawnName", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuAreaMaster::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuAreaMaster::MyDTI cMenuAreaMaster::DTI("cMenuAreaMaster", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuAreaMasterRankUp::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuAreaMasterRankUp::MyDTI cMenuAreaMasterRankUp::DTI("cMenuAreaMasterRankUp", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuAreaMasterQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuAreaMasterQuestInfo::MyDTI cMenuAreaMasterQuestInfo::DTI("cMenuAreaMasterQuestInfo", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuAreaMasterSpotInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuAreaMasterSpotInfo::MyDTI cMenuAreaMasterSpotInfo::DTI("cMenuAreaMasterSpotInfo", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuAreaMasterHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuAreaMasterHistory::MyDTI cMenuAreaMasterHistory::DTI("cMenuAreaMasterHistory", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuAreaMasterSupplies::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuAreaMasterSupplies::MyDTI cMenuAreaMasterSupplies::DTI("cMenuAreaMasterSupplies", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuGetAreaMasterInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetAreaMasterInfo::MyDTI cMenuGetAreaMasterInfo::DTI("cMenuGetAreaMasterInfo", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuServerList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuServerList::MyDTI cMenuServerList::DTI("cMenuServerList", &::cMenuBase::DTI, 2240ul, 0u, 0u);

inline cMenuUpdateCommunityList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuUpdateCommunityList::MyDTI cMenuUpdateCommunityList::DTI("cMenuUpdateCommunityList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuChangeServer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuChangeServer::MyDTI cMenuChangeServer::DTI("cMenuChangeServer", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuReadyCheck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuReadyCheck::MyDTI cMenuReadyCheck::DTI("cMenuReadyCheck", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuMail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMail::MyDTI cMenuMail::DTI("cMenuMail", &::cMenuBase::DTI, 5016ul, 0u, 0u);

inline cMenuGetMailList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetMailList::MyDTI cMenuGetMailList::DTI("cMenuGetMailList", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuMailDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailDetail::MyDTI cMenuMailDetail::DTI("cMenuMailDetail", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuMailCreate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailCreate::MyDTI cMenuMailCreate::DTI("cMenuMailCreate", &::cMenuBase::DTI, 320ul, 0u, 0u);

inline cMenuMailToList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailToList::MyDTI cMenuMailToList::DTI("cMenuMailToList", &::cMenuBase::DTI, 256ul, 0u, 0u);

inline cMenuMailDelete::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailDelete::MyDTI cMenuMailDelete::DTI("cMenuMailDelete", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuMailDeleteMulti::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailDeleteMulti::MyDTI cMenuMailDeleteMulti::DTI("cMenuMailDeleteMulti", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuMailGetItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailGetItem::MyDTI cMenuMailGetItem::DTI("cMenuMailGetItem", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuMailGetItemAll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuMailGetItemAll::MyDTI cMenuMailGetItemAll::DTI("cMenuMailGetItemAll", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuDispStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuDispStatus::MyDTI cMenuDispStatus::DTI("cMenuDispStatus", &::cMenuBase::DTI, 30144ul, 0u, 0u);

inline cMenuGetItemListToServer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetItemListToServer::MyDTI cMenuGetItemListToServer::DTI("cMenuGetItemListToServer", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuGetOrbGainExtendParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetOrbGainExtendParam::MyDTI cMenuGetOrbGainExtendParam::DTI("cMenuGetOrbGainExtendParam", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuActiveList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuActiveList::MyDTI cMenuActiveList::DTI("cMenuActiveList", &::cMenuBase::DTI, 248ul, 0u, 0u);

inline cMenuGetRecentList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetRecentList::MyDTI cMenuGetRecentList::DTI("cMenuGetRecentList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuRecentList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuRecentList::MyDTI cMenuRecentList::DTI("cMenuRecentList", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuGetBlackList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetBlackList::MyDTI cMenuGetBlackList::DTI("cMenuGetBlackList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuBlackList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuBlackList::MyDTI cMenuBlackList::DTI("cMenuBlackList", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuEditBlackList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditBlackList::MyDTI cMenuEditBlackList::DTI("cMenuEditBlackList", &::cMenuBase::DTI, 232ul, 0u, 0u);

inline cMenuInviteGroupChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuInviteGroupChat::MyDTI cMenuInviteGroupChat::DTI("cMenuInviteGroupChat", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuLeaveGroupChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuLeaveGroupChat::MyDTI cMenuLeaveGroupChat::DTI("cMenuLeaveGroupChat", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuKickGroupChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKickGroupChat::MyDTI cMenuKickGroupChat::DTI("cMenuKickGroupChat", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuGroupChatMemberList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGroupChatMemberList::MyDTI cMenuGroupChatMemberList::DTI("cMenuGroupChatMemberList", &::cMenuBase::DTI, 472ul, 0u, 0u);

inline cMenuLeaveOnTheWay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuLeaveOnTheWay::MyDTI cMenuLeaveOnTheWay::DTI("cMenuLeaveOnTheWay", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuBazaarMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuBazaarMenu::MyDTI cMenuBazaarMenu::DTI("cMenuBazaarMenu", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuBazaarBuy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuBazaarBuy::MyDTI cMenuBazaarBuy::DTI("cMenuBazaarBuy", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuFirstOption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuFirstOption::MyDTI cMenuFirstOption::DTI("cMenuFirstOption", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuResetCraftPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuResetCraftPoint::MyDTI cMenuResetCraftPoint::DTI("cMenuResetCraftPoint", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuGetCraftRecipeToServer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetCraftRecipeToServer::MyDTI cMenuGetCraftRecipeToServer::DTI("cMenuGetCraftRecipeToServer", &::cMenuBase::DTI, 288ul, 0u, 0u);

inline cMenuPawnSetPartner::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuPawnSetPartner::MyDTI cMenuPawnSetPartner::DTI("cMenuPawnSetPartner", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuGetItemBaggageListToServer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetItemBaggageListToServer::MyDTI cMenuGetItemBaggageListToServer::DTI("cMenuGetItemBaggageListToServer", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuBaggageMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuBaggageMenu::MyDTI cMenuBaggageMenu::DTI("cMenuBaggageMenu", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuTreasuresLot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuTreasuresLot::MyDTI cMenuTreasuresLot::DTI("cMenuTreasuresLot", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuTreasuresLotAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuTreasuresLotAnnounce::MyDTI cMenuTreasuresLotAnnounce::DTI("cMenuTreasuresLotAnnounce", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuCraftGoldStoneDialog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCraftGoldStoneDialog::MyDTI cMenuCraftGoldStoneDialog::DTI("cMenuCraftGoldStoneDialog", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuOnlineShop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuOnlineShop::MyDTI cMenuOnlineShop::DTI("cMenuOnlineShop", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuTraining::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuTraining::MyDTI cMenuTraining::DTI("cMenuTraining", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuKeyConfig::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyConfig::MyDTI cMenuKeyConfig::DTI("cMenuKeyConfig", &::cMenuBase::DTI, 224ul, 0u, 0u);

inline cMenuKeyConfigSubMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyConfigSubMenu::MyDTI cMenuKeyConfigSubMenu::DTI("cMenuKeyConfigSubMenu", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuKeyConfigSubMenuKeyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyConfigSubMenuKeyList::MyDTI cMenuKeyConfigSubMenuKeyList::DTI("cMenuKeyConfigSubMenuKeyList", &::cMenuKeyConfigSubMenu::DTI, 184ul, 0u, 0u);

inline cMenuKeyConfigSubMenuCategoryList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyConfigSubMenuCategoryList::MyDTI cMenuKeyConfigSubMenuCategoryList::DTI("cMenuKeyConfigSubMenuCategoryList", &::cMenuKeyConfigSubMenu::DTI, 184ul, 0u, 0u);

inline cMenuKeyConfigRenameCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyConfigRenameCategory::MyDTI cMenuKeyConfigRenameCategory::DTI("cMenuKeyConfigRenameCategory", &::cMenuBase::DTI, 232ul, 0u, 0u);

inline cMenuKeyConfigCopyCategory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyConfigCopyCategory::MyDTI cMenuKeyConfigCopyCategory::DTI("cMenuKeyConfigCopyCategory", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuKeyJobLink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuKeyJobLink::MyDTI cMenuKeyJobLink::DTI("cMenuKeyJobLink", &::cMenuBase::DTI, 296ul, 0u, 0u);

template MtTypedArray<CDataCharacterListElement>::~MtTypedArray();

template MtTypedArray<CDataCommunityCharacterBaseInfo>::~MtTypedArray();

template MtTypedArray<CDataPawnReaction>::~MtTypedArray();

template MtTypedArray<CDataUseSupportPoint>::~MtTypedArray();

template MtTypedArray<cMenuSupport>::~MtTypedArray();

template MtTypedArray<sItemManager::cItemList>::~MtTypedArray();

template const char* MtStringEx<128>::format(const char*, ...);

