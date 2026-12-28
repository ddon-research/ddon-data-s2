// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIPopTopSel.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIPopBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 flow_id_table[20] = {
    3,
    19,
    5,
    6,
    12,
    12,
    7,
    13,
    13,
    10,
    16,
    17,
    5,
    11,
    11,
    25,
    15,
    18,
    23,
    21,
};

static const u32 clan_button_msg_id_table[12] = {
    60,
    53,
    59,
    58,
    64,
    65,
    57,
    56,
    82,
    29,
    28,
    52,
};

inline uGUIPopTopSel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopTopSel::MyDTI uGUIPopTopSel::DTI("uGUIPopTopSel", &::uGUIPopBase::DTI, 5056ul, 0u, 0u);

bool uGUIPopTopSel::isExitEntryBoard() {
    return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isExecuteMenuJump();
}

u32 uGUIPopTopSel::GetClanMode() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isBelongClan()) {
        return static_cast<u32>(static_cast<unsigned long>(static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanLeader()) | 4);
    } else {
        return 3;
    }
}

void uGUIPopTopSel::stNumberIcon::update() {
    if (mIsVisible) {
        MtStringEx<16> temp_text;
        temp_text.format("%d", mValue);
        cGUIObjMessage* t0 = mpObjMsg;
        if (t0 != nullptr) {
            t0->setMessage(&temp_text.mStr[0], static_cast<unsigned int>(strlen(&temp_text.mStr[0])));
        }
    }
    if (mpInstAnim == nullptr) {
        return;
    }
    mpInstAnim->setVisible(mIsVisible);
    if (mpInstAnim == nullptr) {
        return;
    }
    mpInstAnim->setExecute(mIsVisible);
}

MtObject* uGUIPopTopSel::MyDTI::newInstance() const {
    return new (16u) uGUIPopTopSel(false, 0u);
}

void* uGUIPopTopSel::operator new(size_t sz, u32 align) {
    return uGUIPopTopSel::getAllocator()->memAlloc(sz, align, uGUIPopTopSel::DTI.getID());
}

uGUIPopTopSel::uGUIPopTopSel(bool exitFuncOn, u32 initFlags) : uGUIPopBase(initFlags, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr), mPawnId(0), mMode(MODE_SKILL_1), mSelectResult(SELECT_NONE), mDefaultPos(0u), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mpOBJ_msg_txt00_m_txt(nullptr), mpOBJ_msg_txt00_m_num(nullptr), mpInstAnimNumberIcon(nullptr), mpInstAnimExamIcon(nullptr), mpObjTexBazaarIcon00(nullptr), mpObjTexBazaarIcon01(nullptr), mpInstAnimBtn02_flash(nullptr), mpListCtrl(nullptr), mpSelectorCtrl(nullptr), mpSelectorLRCtrl(nullptr), mIsVisibleExamIcon(false), mIsBegin(false), mIsInitialized(false), mIsInitOnce(false), mIsInitFirst(false), mIsCallOpenSe(true), mIsExecuteCtrl(true), mIsOpenMenuEntry(false), mIsFromNewsPaper(false), mIsFromGameMenu(false), mCmnDenominatorNum(0u), mCmnNumeratorNum(0u), mBazaarIcon00(0u), mBazaarIcon01(0u), mStayCursorPos(0), mButtonH(BUTTON_00) {
    for (u32 i = 0; i < PTS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_EXIT);
    if (exitFuncOn) {
        setCheckExitGUIFunc(&uGUIPopTopSel::isExitEntryBoard);
    }
    setArcTag(rArchiveListArray::convTagId("uGUIPopTopSel"), 0u, false);
}

uGUIPopTopSel::~uGUIPopTopSel() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUIPopTopSel::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIPopTopSel::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_TOPSEL_GUI"), 129u, 1476264485l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPopTopSel::setup() {
    DDON_STUB("uGUIPopTopSel::setup")
    /* stub */
}

u32 uGUIPopTopSel::evCtrlCancel(cControl::Message* msg) {
    if (mMode != 9) {
        if (mMode == 18) {
            setInputEvent(5u);
        } else {
            setInputEvent(67u);
        }
    } else {
        setInputEvent(5u);
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIPopTopSel::evCtrlDecide(cControl::Message* msg) {
    const u32 select = getSelectPos();
    if ((mMode == MODE_SKILL_1 || mMode == MODE_SKILL_2) && select == 0) {
        return 1;
    }
    if (isEnable(select)) {
        if (mMode == MODE_RIM_STONE || mMode == MODE_BAGGAGE) {
            setInputEvent(INPUTEVENT_SMENU_DECIDE);
        } else {
            setInputEvent(INPUTEVENT_START);
        }
    } else {
        setInputEvent(INPUTEVENT_NOT_SELECT);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlChkout(cControl::Message* msg) {
    if ((mMode - 12u) <= 5u) {
        if (sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
            setInputEvent(68u);
        }
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlTopbtn(cControl::Message* msg) {
    if ((mMode - 12u) <= 5u) {
        setInputEvent(69u);
    }
    return 1;
}

u32 uGUIPopTopSel::evCtrlClick(cControl::Message* msg) {
    if (mMode >= MODE_ENTRY_BOARD_START && mMode <= MODE_ENTRY_BOARD_END) {
        uGUIEntryBoardInfo* pUnitEntryBoardInfo = static_cast<uGUIEntryBoardInfo*>(sMenu::getInstance()->getMenuEntryBoardItem()->getGUI());
        if (pUnitEntryBoardInfo != nullptr) {
            switch (pUnitEntryBoardInfo->getProc()) {
            case uGUIEntryBoardInfo::PR_SELECT:
                setInputEvent(INPUTEVENT_CHANGE_WINDOW);
                return cControl::RET_CONTINUE;
            case uGUIEntryBoardInfo::PR_POPUP:
                return cControl::RET_CONTINUE;
            default:
                break;
            }
        }
    }
    if (msg->click_vol != 1) {
        evCtrlDecide(msg);
        if (mInputEventId == 0) {
            if (mpListCtrl != nullptr && mpListCtrl->getCurrentPos() != mpListCtrl->getOldPos()) {
                setInputEvent(INPUTEVENT_ADJUST_CURSOR);
                if (msg != nullptr) {
                    msg->changeSE = 1;
                }
            }
        }
    }
    return cControl::RET_CONTINUE;
}

u32 uGUIPopTopSel::evCtrlAdjustSelector(cControl::Message* msg) {
    if (msg != nullptr) {
        switch (msg->reason) {
            case nGUIExt::MOUSE_DECIDE: {
                const s32 item_num = mpSelectorCtrl != nullptr ? mpSelectorCtrl->getItemNum() : 0;
                const s32 pos = mpSelectorCtrl != nullptr ? mpSelectorCtrl->getOldPos() : 0;
                const bool isCenter = msg->click_vol == 0;
                if (mpSelectorCtrl != nullptr) {
                    mpSelectorCtrl->setCurrentPos(pos, false);
                }
                if ((mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0) == msg->mouse_hit_id && (isCenter || item_num < 2)) {
                    msg->changeSE = 0;
                    return 0;
                }
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(msg->mouse_hit_id, false);
                }
                adjustCursor();
                switch (msg->click_vol) {
                    case 1:
                        if (mpSelectorCtrl != nullptr) {
                            mpSelectorCtrl->setCurrentPos((pos + item_num - 1) % item_num, false);
                        }
                        break;
                    case 2:
                        if (mpSelectorCtrl != nullptr) {
                            mpSelectorCtrl->setCurrentPos((pos + 1) % item_num, false);
                        }
                        break;
                }
                break;
            }
            case nGUIExt::TRG_LB:
            case nGUIExt::TRG_RB:
                if (mpSelectorCtrl != nullptr) {
                    mpSelectorCtrl->setCurrentPos(mpSelectorLRCtrl != nullptr ? mpSelectorLRCtrl->getCurrentPos() : 0, false);
                }
                break;
        }
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setCurrentPos(mpSelectorCtrl != nullptr ? mpSelectorCtrl->getCurrentPos() : 0, false);
    }
    setInputEvent(71);
    return 1;
}

__attribute__((weak)) void uGUIPopTopSel::btnValidCheck() {
    DDON_STUB("uGUIPopTopSel::btnValidCheck")
    /* stub */
}

void uGUIPopTopSel::begin() {
    mSelectResult = 0;
    mIsBegin = true;
    mIsInitOnce = false;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateInit);
}

void uGUIPopTopSel::hide() {
    setDraw(false);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->setFocus(false);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setFocus(false);
    }
    mIsBegin = false;
    mIsInitialized = false;
    setWindowActive(false);
    setNextFunc(&uGUIPopTopSel::updateWait);
}

void uGUIPopTopSel::updateWait() {
    if (mMode == 11) {
        MtString rStr;
        rStr.format("%2d/%2d", mCmnNumeratorNum, mCmnDenominatorNum);
        setObjectMessage(mpOBJ_msg_txt00_m_num, rStr.ptr(), 0, false);
    }
}

void uGUIPopTopSel::stay() {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(false);
    }
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->setFocus(false);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->setFocus(false);
    }
    mIsBegin = false;
    mIsInitialized = false;
    mStayCursorPos = mpListCtrl->getCurrentPos();
    setWindowActive(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopTopSel::updateWait);
}

void uGUIPopTopSel::moveInput() {
    if (!mIsInitialized) {
        return;
    }
    if (!mIsExecuteCtrl) {
        return;
    }
    mClose.execute();
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->execute();
    }
    if (mMode <= 1u) {
        if (mpSelectorCtrl != nullptr) {
            mpSelectorCtrl->execute();
        }
    }
}

void uGUIPopTopSel::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() != 2) {
            if (getInputEvent() != 4) {
                if (getInputEvent() == 5) {
                    mSelectResult = 2;
                    if ((mMode & 0xFFFFFFFEu) != 10) {
                        end();
                    }
                }
            } else {
                adjustCursor();
                eventDecide();
            }
        } else {
            adjustCursor();
            eventNotSelect();
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                adjustCursor();
                eventDecide();
                break;
            }
            case 1:
            {
                mSelectResult = 2;
                if ((mMode & 0xFFFFFFFEu) != 10) {
                    end();
                }
                break;
            }
            case 2:
            {
                mSelectResult = 3;
                break;
            }
            case 3:
            {
                mSelectResult = 4;
                break;
            }
            case 4:
            {
                adjustCursor();
                break;
            }
            case 5:
            {
                if (mpSelectorCtrl != nullptr) {
                    s32 t0 = mpSelectorCtrl->getCurrentPos();
                    setupStatus(static_cast<u32>(t0));
                    mSelector.setIndex(static_cast<u32>(t0));
                }
                break;
            }
            case 6:
            {
                if ((mMode - 12u) <= 5u) {
                    if (sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu == nullptr) {
                        if (sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI != nullptr) {
                            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpRefGUI) + 2786) = 1;
                        }
                    } else {
                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(sMenu::getInstance()->mMenuEntryBoardItem.mpGUIMenu) + 2786) = 1;
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void uGUIPopTopSel::eventNotSelect() {
    switch (mMode) {
    case MODE_CLAN_NOT_JOIN:
        switch (getSelectClanMenuId()) {
        case CLAN_MENU_ID_CREATE:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->reqCreateClanDisableAnnounce();
            break;
        case CLAN_MENU_ID_SCOUT_ENTRY:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->reqClanScoutEntryDisableAnnounce();
            break;
        default:
            break;
        }
        break;
    case MODE_PARTY:
        if (getSelectPos() != 3) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 227), 1, nullptr, nullptr, 0, 0, true);
        } else {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->reqQuickPartyDisableAnnounce();
        }
        break;
    case MODE_AREA_MASTER:
        requestAnnounce(getSelectPos());
        break;
    case MODE_RIM_STONE:
        requestAnnounce(getSelectPos());
        break;
    case MODE_BAZAAR_2:
        requestAnnounce(getSelectPos());
        break;
    case MODE_DEPARTURE_LEADER:
        requestAnnounce(getSelectPos());
        break;
    case MODE_DEPARTURE_MEMBER:
        requestAnnounce(getSelectPos());
        break;
    }
}

void uGUIPopTopSel::eventDecide() {
    const u32 select = getSelectPos();
    if (isEnable(select)) {
        bool isHide = true;
        isHide &= mMode != MODE_BAZAAR_2;
        isHide &= !(((mMode == MODE_DEPARTURE_LEADER) | (mMode == MODE_DEPARTURE_MEMBER)) & (select == 0));
        mSelectResult = SELECT_DECIDE;
        if (isHide) {
            hide();
        }
    }
}

uGUIPopTopSel::CLAN_MENU_ID uGUIPopTopSel::getSelectClanMenuId() const {
    CLAN_MENU_ID clan_menu_id = CLAN_MENU_ID_INVALID;
    const u32 select_pos = getSelectPos();
    if (select_pos < CLAN_MENU_ID_NUM) {
        clan_menu_id = mClanMenuIds[select_pos];
    }
    return clan_menu_id;
}

void uGUIPopTopSel::adjustCursor() {
    const u32 select = getSelectPos();
    if (mpSelectorCtrl != nullptr) {
        mpSelectorCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpSelectorLRCtrl != nullptr) {
        mpSelectorLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    for (u32 i = 0; i < 6; ++i) {
        setFocus(i, false);
    }
    mSelector.setFocus(false);
    switch (mMode) {
    case MODE_SKILL_1:
        if (mpSelectorLRCtrl != nullptr) {
            mpSelectorLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (select == 0) {
            if (mpSelectorCtrl != nullptr) {
                mpSelectorCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mSelector.setFocus(true);
        } else if (select <= 3) {
            setFocus(select - 1, true);
        }
        break;
    case MODE_SKILL_2:
        if (mpSelectorLRCtrl != nullptr) {
            mpSelectorLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (select == 0) {
            if (mpSelectorCtrl != nullptr) {
                mpSelectorCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mSelector.setFocus(true);
        } else if (select <= 2) {
            setFocus(select - 1, true);
        }
        break;
    default:
        if (select < 6) {
            setFocus(select, true);
        }
        break;
    }
}

void uGUIPopTopSel::setupStatus(u32 index) {
    mPawnId = 0;
    if (index != 0) {
        u32 index_count = 1;
        u32 count = 0;
        const cContextInstHm* pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1);
        while (pContext != nullptr) {
            if (index_count == index) {
                mPawnId = cContextInterface::getPawnId(pContext);
                initStatus(pContext);
                break;
            }
            index_count++;
            pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1);
        }
    }
    if (mPawnId == 0) {
        initStatus(sContextManager::getInstance()->getContextMyPlayer());
    }
}

void uGUIPopTopSel::updateInit() {
    if (mIsBegin && static_cast<u64>(mMode) <= 19) {
        setFlowAndInit(flow_id_table[mMode], false);
        initialize();
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIPopTopSel::updateMove);
    }
}

__attribute__((weak)) void uGUIPopTopSel::initialize() {
    DDON_STUB("uGUIPopTopSel::initialize")
    /* stub */
}

void uGUIPopTopSel::updateMove() {
    mClose.update();
    btnValidCheck();
    setPointerPos();
    switch (mMode) {
        case MODE_SKILL_1:
        case MODE_SKILL_2: {
            u32 count = 0;
            if (mSelector.mMsgList.mNum >= 2 && sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1) == nullptr) {
                kill();
            }
            break;
        }
        case MODE_CLAN_NOT_JOIN:
        case MODE_CLAN_JOIN:
        case MODE_CLAN_LEADER: {
            bool is_visible_clan_interval_time = false;
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanInterval()) {
                const u64 interval_remain_time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanIntervalRemainTime();
                if (interval_remain_time != 0) {
                    MtStringEx<32> interval_remain_time_str;
                    cGUIUtility::makeTimeUnitString(interval_remain_time_str, interval_remain_time, true);
                    MtString interval_remain_time_msg(getMsg(77));
                    interval_remain_time_msg += " ";
                    interval_remain_time_msg += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 34);
                    interval_remain_time_msg += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 74);
                    interval_remain_time_msg += interval_remain_time_str.ptr();
                    interval_remain_time_msg += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 35);
                    cGUIUtility::setMessage(mStatus.mpOBJ_msg_status_m_clantxt05, interval_remain_time_msg);
                    is_visible_clan_interval_time = true;
                }
            }
            cGUIUtility::setVisible(mStatus.mpOBJ_msg_status_base02, is_visible_clan_interval_time);
            nDDOUtility::cArray<u32, 2> number_icon_values;
            number_icon_values[0] = 0;
            number_icon_values[1] = 0;
            if (mMode == MODE_CLAN_NOT_JOIN) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanInvited()) {
                    number_icon_values[NUMBER_ICON_INDEX_DEFAULT] = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanInvitedNum();
                }
                number_icon_values[NUMBER_ICON_INDEX_DIRECT_INVITED] = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanDirectInvitedNum();
            } else {
                if (mClanMenuIds.getIndex(CLAN_MENU_ID_DEMAND_LIST) != ClanMenuIds::INVALID_INDEX) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanApproved()) {
                        number_icon_values[NUMBER_ICON_INDEX_DEFAULT] = static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanApprovedNum();
                    }
                }
            }
            for (u32 i = 0; i < NUMBER_ICON_NUM_MAX; ++i) {
                const u32 number_icon_value = number_icon_values[i];
                const bool is_visible_number_icon = number_icon_value != 0;
                setNumberIcon(i, is_visible_number_icon, number_icon_value);
            }
            if (mMode != MODE_CLAN_NOT_JOIN) {
                applyClanParam();
            }
            mClanEmblem.updateArcLoader(getDeltaTime());
            ClanMenuIds clan_menu_ids;
            getClanMenuIds(clan_menu_ids, nullptr);
            if (clan_menu_ids != mClanMenuIds) {
                setNextFunc(&uGUIPopTopSel::updateInit);
            }
            break;
        }
        case MODE_CLAN_BASE: {
            applyClanParam();
            mClanEmblem.updateArcLoader(getDeltaTime());
            break;
        }
        case MODE_ENTRY_LEADER:
        case MODE_ENTRY_MEMBER:
        case MODE_ENTRY_LEADER_CLAN:
        case MODE_ENTRY_SOLO:
        case MODE_DEPARTURE_LEADER:
        case MODE_DEPARTURE_MEMBER: {
            setGuidebtn();
            break;
        }
        default:
            break;
    }
    updateNumberIcon();
}

void uGUIPopTopSel::setPointerPos() {
    const u32 select = getSelectPos();
    
    switch (mMode) {
    case MODE_SKILL_1:
    case MODE_SKILL_2:
        if (select == 0) {
            setPointerPosReq(mSelector.getPointerPos());
        } else {
            const u32 index = select - 1;
            if (index < BUTTON_NUM) {
                const MtVector2 pointer_pos = getObjectScreenPos(mButton[index].mpObjNullPointer, MtVector3::Zero);
                setPointerPosReq(pointer_pos);
            }
        }
        break;
    case MODE_ENTRY_LEADER:
    case MODE_ENTRY_MEMBER:
    case MODE_ENTRY_LEADER_CLAN:
    case MODE_ENTRY_SOLO:
    case MODE_DEPARTURE_LEADER:
    case MODE_DEPARTURE_MEMBER:
        if (isWindowActive()) {
            if (select < BUTTON_NUM) {
                const MtVector2 pointer_pos = getObjectScreenPos(mButton[select].mpObjNullPointer, MtVector3::Zero);
                setPointerPosReq(pointer_pos);
            }
        }
        break;
    default:
        if (select < BUTTON_NUM) {
            const MtVector2 pointer_pos = getObjectScreenPos(mButton[select].mpObjNullPointer, MtVector3::Zero);
            setPointerPosReq(pointer_pos);
        }
        break;
    }
}

void uGUIPopTopSel::applyClanParam() {
    const CClanParam& clanParam = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClanParamRef();
    const CClanUserParam& clan_user_param = clanParam.m_ClanUserParam;
    const CClanServerParam& clan_server_param = clanParam.m_ClanServerParam;
    setMsgAnalyzerWork(0, clan_user_param.m_wstrName);
    setMsgAnalyzerWork(1, clan_user_param.m_wstrShortName);
    setObjectMessage(mStatus.mpObjMsgClan00, getMsg(16), 0, false);
    setMsgAnalyzerWork(0, clan_server_param.m_usMemberNum);
    setObjectMessage(mStatus.mpObjMsgPcNum, getMsg(70), 0, false);
    const u32 clan_public_msg_id = clan_user_param.m_bIsPublish ? 95 : 96;
    setObjectMessageFromId(7, 45, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), clan_public_msg_id), 0, false);
    MtStringEx<16> str_num;
    str_num.format("%u", clan_server_param.m_usLv);
    setObjectMessage(mStatus.mpOBJ_msg_status_m_clanlvvalue, str_num, 0, false);
    MtStringEx<32> total_clan_point;
    cGUIUtility::makeTotalClanPoint(total_clan_point, clan_server_param.m_unTotalClanPoint, clan_server_param.m_unNextClanPoint);
    setObjectMessage(mStatus.mpOBJ_msg_status_m_clanpoint, total_clan_point, 0, false);
    mClanEmblem.applyParam(clanParam);
}

s32 uGUIPopTopSel::getClanMenuIds(uGUIPopTopSel::ClanMenuIds& clanMenuIds, uGUIPopTopSel::NumberIconIndexs* numberIconIndexs) {
    clanMenuIds.clear();
    if (numberIconIndexs != nullptr) {
        numberIconIndexs->fill(-1);
    }
    if (mMode == MODE_CLAN_NOT_JOIN) {
        if (!mIsFromGameMenu) {
            clanMenuIds.add(CLAN_MENU_ID_CREATE);
        }
        clanMenuIds.add(CLAN_MENU_ID_FIND);
        clanMenuIds.add(CLAN_MENU_ID_DEMAND);
        const s32 index_invited = clanMenuIds.add(CLAN_MENU_ID_INVITE);
        if (numberIconIndexs != nullptr) {
            (*numberIconIndexs)[0] = index_invited;
        }
        const s32 index_direct_invited = clanMenuIds.add(CLAN_MENU_ID_DIRECT_INVITE);
        if (numberIconIndexs != nullptr) {
            (*numberIconIndexs)[1] = index_direct_invited;
        }
        const CLAN_MENU_ID clan_menu_id_scout_entry = static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanScoutEntry() ? CLAN_MENU_ID_SCOUT_ENTRY_CANCEL : CLAN_MENU_ID_SCOUT_ENTRY;
        clanMenuIds.add(clan_menu_id_scout_entry);
    } else {
        clanMenuIds.add(CLAN_MENU_ID_MANAGE);
        clanMenuIds.add(CLAN_MENU_ID_FIND);
        clanMenuIds.add(CLAN_MENU_ID_SCOUT_ENTRY_LIST);
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_JOIN_REQUEST_OK, nullptr) ||
            static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_JOIN_REQUEST_NG, nullptr)) {
            const s32 index_join_request = clanMenuIds.add(CLAN_MENU_ID_DEMAND_LIST);
            if (numberIconIndexs != nullptr) {
                (*numberIconIndexs)[0] = index_join_request;
            }
        }
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isClanPermission(nClan::CLAN_PERMISSION_INVITE, nullptr)) {
            clanMenuIds.add(CLAN_MENU_ID_INVITE_LIST);
        }
        clanMenuIds.add(CLAN_MENU_ID_LEAVE);
    }
    return clanMenuIds.getIdNum();
}

void uGUIPopTopSel::initStatus(const cContextInstHm* pContext) {
    if (pContext != nullptr) {
        const cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(const_cast<cContextInstHm*>(pContext));
        const u8 job_id_temp = cContextInterface::getJob(pContext);
        const u8 job_id_min = job_id_temp < 10 ? job_id_temp : 10;
    u8 job_id = 1;
    if (job_id_min > 1) {
        job_id = job_id_min;
    }
    const nJobParam::cJobInfo& job_info = pInfo->getJobInfo(job_id);
        MT_CHAR temp_text[64];
        const u32 buf_size = sizeof(temp_text);
        mStatus.mJobIcon.set(job_id);
        setObjectMessage(mStatus.mpObjMsgJobName, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), 0, false);
        setObjectMessage(mStatus.mpObjMsgLv, getCmnMsg(21), 0, false);
        setObjectMessage(mStatus.mpObjMsgJp, getCmnMsg(15), 0, false);
        snprintf(temp_text, buf_size, "%d", job_info.getLv());
        setObjectMessage(mStatus.mpObjMsgLvValue, temp_text, 0, false);
        snprintf(temp_text, buf_size, "%d", job_info.getJobPoint());
        setObjectMessage(mStatus.mpObjMsgJpValue, temp_text, 0, false);
    }
}

void uGUIPopTopSel::setupSelector() {
    const cContextInstHm* pContext;
    
    clearSelector();
    
    u32 index = 0;
    
    pContext = sContextManager::getInstance()->getContextMyPlayer();
    setSelectorMessage(index++, cContextInterface::getFirstName(pContext));
    
    u32 count = 0;
    pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1u);
    while (pContext != nullptr) {
        setSelectorMessage(index++, cContextInterface::getFirstName(pContext));
    
        pContext = sContextManager::getInstance()->getMyPawnPartyContextSequential(count, 1u);
    }
}

void uGUIPopTopSel::setEnableMsg(u32 index, MT_CTSTR pMsg, u32 color_type, MT_CTSTR pAnalyzerMsg0, MT_CTSTR pAnalyzerMsg1) {
    if (index <= 5u) {
        mEnable[index].mpMsg = pMsg;
        if (pAnalyzerMsg0 == mEnable[index].mAnalize0.ptr()) {
            if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                if (mEnable[index].mAnalize1.value != nullptr) {
                    if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                        (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                    }
                    mEnable[index].mAnalize1.value = nullptr;
                }
                if (pAnalyzerMsg1 != nullptr) {
                    size_t t2 = strlen(pAnalyzerMsg1);
                    if (static_cast<unsigned int>(t2) != 0) {
                        void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                        mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                        mEnable[index].mAnalize1.value->ref = 1;
                        mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                        strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                    } else {
                        mEnable[index].mAnalize1.value = nullptr;
                    }
                } else {
                    mEnable[index].mAnalize1.value = nullptr;
                }
            }
        } else {
            if (mEnable[index].mAnalize0.value == nullptr) {
                if (pAnalyzerMsg0 == nullptr) {
                    mEnable[index].mAnalize0.value = nullptr;
                    if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                        if (mEnable[index].mAnalize1.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                            }
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                        if (pAnalyzerMsg1 != nullptr) {
                            size_t t2 = strlen(pAnalyzerMsg1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                mEnable[index].mAnalize1.value->ref = 1;
                                mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        } else {
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                    }
                } else {
                    size_t t0 = strlen(pAnalyzerMsg0);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mEnable[index].mAnalize0.value = static_cast<MtString::STRING*>(t1);
                        mEnable[index].mAnalize0.value->ref = 1;
                        mEnable[index].mAnalize0.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize0.value->str), pAnalyzerMsg0);
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    } else {
                        mEnable[index].mAnalize0.value = nullptr;
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    }
                }
            } else {
                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize0.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize0.value));
                }
                mEnable[index].mAnalize0.value = nullptr;
                if (pAnalyzerMsg0 != nullptr) {
                    size_t t0 = strlen(pAnalyzerMsg0);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mEnable[index].mAnalize0.value = static_cast<MtString::STRING*>(t1);
                        mEnable[index].mAnalize0.value->ref = 1;
                        mEnable[index].mAnalize0.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize0.value->str), pAnalyzerMsg0);
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    } else {
                        mEnable[index].mAnalize0.value = nullptr;
                        if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                            if (mEnable[index].mAnalize1.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                                }
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                            if (pAnalyzerMsg1 != nullptr) {
                                size_t t2 = strlen(pAnalyzerMsg1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                    mEnable[index].mAnalize1.value->ref = 1;
                                    mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                                } else {
                                    mEnable[index].mAnalize1.value = nullptr;
                                }
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        }
                    }
                } else {
                    mEnable[index].mAnalize0.value = nullptr;
                    if (pAnalyzerMsg1 != mEnable[index].mAnalize1.ptr()) {
                        if (mEnable[index].mAnalize1.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mEnable[index].mAnalize1.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mEnable[index].mAnalize1.value));
                            }
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                        if (pAnalyzerMsg1 != nullptr) {
                            size_t t2 = strlen(pAnalyzerMsg1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mEnable[index].mAnalize1.value = static_cast<MtString::STRING*>(t3);
                                mEnable[index].mAnalize1.value->ref = 1;
                                mEnable[index].mAnalize1.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mEnable[index].mAnalize1.value->str), pAnalyzerMsg1);
                            } else {
                                mEnable[index].mAnalize1.value = nullptr;
                            }
                        } else {
                            mEnable[index].mAnalize1.value = nullptr;
                        }
                    }
                }
            }
        }
    }
}

void uGUIPopTopSel::setBazaarIcon(u32 index, u8 type) {
    static const u8 iconType[3] = {
        0,
        1,
        2,
    };
    if (index == 1) {
        mBazaarIcon01 = type;
        if (mpObjTexBazaarIcon01 != nullptr) {
            mpObjTexBazaarIcon01->setCurrentFrame(static_cast<float>(iconType[type]), true);
        }
    } else {
        if (index == 0) {
            mBazaarIcon00 = type;
            if (mpObjTexBazaarIcon00 != nullptr) {
                mpObjTexBazaarIcon00->setCurrentFrame(static_cast<float>(iconType[type]), true);
            }
        }
    }
}

void uGUIPopTopSel::setExamIcon(bool isVisible) {
    mIsVisibleExamIcon = isVisible;
    if (!mIsAttachedResource) {
        return;
    }
    setInstanceVisible(static_cast<cGUIInstance*>(mpInstAnimExamIcon), isVisible);
}

void uGUIPopTopSel::setEnable(u32 index, bool isEnable) {
    if (index <= 5u) {
        mEnable[index].mIsEnable = isEnable;
    }
}

void uGUIPopTopSel::setCompleteIcon(bool isVisible, u32 value) {
    mNumberIcons.elems[0].mIsVisible = isVisible;
    mNumberIcons.elems[0].mValue = value;
}

void uGUIPopTopSel::playEntryFlashAnm() {
    if (mpInstAnimBtn02_flash == nullptr) {
        return;
    }
    if ((mMode & 0xFFFFFFFEu) != 16) {
        return;
    }
    setSequenceId(mpInstAnimBtn02_flash, 1u, true);
    if (mpInstAnimBtn02_flash == nullptr) {
        return;
    }
    mpInstAnimBtn02_flash->setVisible(true);
}

s32 uGUIPopTopSel::getSMenuCursorY() {
    if (mpListCtrl != nullptr) {
        return mpListCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

const MtDTI& uGUIPopTopSel::getDTI() const {
    return uGUIPopTopSel::DTI;
}

