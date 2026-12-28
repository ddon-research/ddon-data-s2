// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "cMenuEntryBoard.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cCharacterData.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cEndContentsManager.h"
#include "cGUIContentsExecutor.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIDialogTextBox.h"
#include "uGUIEntryBoard.h"
#include "uGUIEntryBoardInfo.h"
#include "uGUIEntryBoardPopRecruit.h"
#include "uGUIEntryBoardRecruit.h"
#include "uGUIMissionInfo.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cMenuEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardItem;
}

void cMenuEntryBoardItem::initEntryBoardItem(u64 boardId, s32 type, nNet::stEntryBoardItemInfo& info, bool solo) {
    static const s32 createMenuList[16] = {11, 1, 0, 6, 3, 4, 5, 7, 8, 9, 12, 13, 14, 15, 16, 17};
    static const s32 infoMenuList[5] = {0, 2, 3, 7, 10};
    static const s32 joinMenuList[6] = {0, 3, 7, 10, 18, 19};
    initMenu();
    mMenuRno[0] = 0;
    mRecruitNo = -1;
    mPopRecruitPos = MtVector3::Zero;
    mBoardId = boardId;
    mType = type;
    mpBoardInfo = &info;
    mJobLvMin = 1;
    mJobLvMax = sGame::getInstance()->mLimitJobLevel;
    mIsSolo = solo;
    if (mType != 1 && mType != 2) {
        nNet::resetEntryBoardInfo(info);
        nNetSv::E_CONTENT_TYPE contentType = sQuestManagerExt::getInstance()->mNowCallEntryBoardContentsType;
        u32 num = 4;
        if (contentType == nNetSv::CONTENT_TYPE_CYCLE) {
            num = 8;
        }
        nNet::setEntryBoardMemberNum(*mpBoardInfo, num, num);
        if (sQuestManagerExt::getInstance()->isSaveRequestEntryInfoSave()) {
            sQuestManagerExt::getInstance()->loadRequestEntryInfo(*mpBoardInfo);
        } else {
            nNet::setBoardItemInfoRecommend(*mpBoardInfo);
            sQuestManagerExt::getInstance()->saveRequestEntryInfo(*mpBoardInfo);
        }
    }
    const s32* pTbl;
    u32 num;
    if (mType == 0) {
        pTbl = createMenuList;
        num = 16;
        if (mIsSolo != true && !sQuestManagerExt::getInstance()->mEntryClan) {
            mpGUIMenu = registerGUI(uGUIEntryBoardRecruit::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
            sMenu::getInstance()->getMenuEntryBoardRecruit()->initEntryBoardRecruit(mpBoardInfo->RecruitList, mpBoardInfo->memberNum, mRecruitNo);
        }
    } else if (mType == 1) {
        mpGUIMenu = registerGUI(uGUIEntryBoardInfo::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        pTbl = infoMenuList;
        num = 5;
    } else if (mType == 2) {
        mpGUIMenu = registerGUI(uGUIEntryBoardInfo::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        pTbl = joinMenuList;
        num = 6;
    } else {
        pTbl = infoMenuList;
        num = 5;
    }
    setupSupportMenu(20, false, true);
    createMenuListTbl(pTbl, num);
    setupDialogFlow(0);
    setBusy(true);
}

void cMenuEntryBoardRecruit::initEntryBoardRecruit(MtTypedArray<CDataEntryRecruitData>& RecruitList, u32 num, s32 start) {
    initMenu();
    mMenuRno[0] = 0;
    mNum = (num <= 10u) ? num : 10u;
    mpDstRecruitData = &RecruitList;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(mRecruitData, RecruitList);
    setupSupportMenu(13u, false, true);
    if (mNum != 0) {
        for (unsigned int i0_3 = 0;;) {
            addMenuList(static_cast<s32>(i0_3));
            if ((i0_3 + 1u) < mNum) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    addMenuList(11);
    addMenuList(12);
    uGUIBase* t0 = registerGUI(uGUIEntryBoardPopRecruit::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    if ((mpGUIMenu = t0) != nullptr) {
        uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(t0);
        pGUI->mbCtrlValid = false;
        pGUI->clearCtrl();
        if (mpGUIMenu == nullptr) {
            mpRefGUI->setGUIMove(false);
        } else {
            mpGUIMenu->setGUIMove(false);
        }
    } else {
        mpRefGUI->setGUIMove(false);
    }
    mStartIndex = start;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardItem::moveEntryBoardItem() {
    DDON_STUB("cMenuEntryBoardItem::moveEntryBoardItem")
    return {};
}

void cMenuEntryBoardRecruit::refreshEntryBoardRecruit(MtTypedArray<CDataEntryRecruitData>& RecruitList, s32 start) {
    moveMenu();
    mpDstRecruitData = &RecruitList;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(mRecruitData, RecruitList);
    mStartIndex = start;
    activeCheck();
    setGUIWindowActive(false);
    if (isUseGUI() && mStartIndex != -1) {
        mJob = nNet::getRecruitJobBit(mRecruitData, mStartIndex + 1);
        sMenu::getInstance()->getMenuSetJob()->exitMenu();
        sMenu::getInstance()->getMenuSetJob()->initSetJob(1, mJob, nullptr, 0, getGUI());
        mMenuRno[ENTRY_BOARD_RECRUIT_RNO_BASE] = MOVE_ENTRY_BOARD_RECRUIT_RNO_INIT;
        setListCursor(0);
    }
}

nMenu::MENU_RET cMenuEntryBoardRecruit::moveEntryBoardRecruit() {
    moveMenu();
    activeCheck();
    s32& baseRno = mMenuRno[ENTRY_BOARD_RECRUIT_RNO_BASE];
    switch (baseRno) {
    case MOVE_ENTRY_BOARD_RECRUIT_RNO_INIT: {
        uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(mpGUIMenu);
        if (pGUI != nullptr) {
            pGUI->setCtrlValid(true);
            setGUIWindowActive(true);
        }
        baseRno = MOVE_ENTRY_BOARD_RECRUIT_RNO_SELECT;
        break;
    }
    case MOVE_ENTRY_BOARD_RECRUIT_RNO_SELECT: {
        if (isUseGUI() && mStartIndex != -1) {
            baseRno = MOVE_ENTRY_BOARD_RECRUIT_RNO_DETAIL;
            mJob = nNet::getRecruitJobBit(mRecruitData, mStartIndex + 1);
            sMenu::getInstance()->getMenuSetJob()->exitMenu();
            sMenu::getInstance()->getMenuSetJob()->initSetJob(cMenuSetJob::SET_ATTR_MULTI_SELECT, mJob, nullptr, 0, getGUI());
        } else {
            moveSupportMenu(-1);
            if (isCancel(5)) {
                uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(mpGUIMenu);
                if (pGUI != nullptr) {
                    pGUI->setCtrlValid(false);
                    setGUIWindowActive(false);
                }
                return nMenu::MENU_RET_CANCEL;
            }
            if (isDecideMenu(4, 20)) {
                switch (getMenuId(-1)) {
                case ENTRY_BOARD_RECRUIT_DECIDE: {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(*mpDstRecruitData, mRecruitData);
                    uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(mpGUIMenu);
                    if (pGUI != nullptr) {
                        pGUI->setCtrlValid(false);
                        setGUIWindowActive(false);
                    }
                    return nMenu::MENU_RET_EXIT;
                }
                case ENTRY_BOARD_RECRUIT_CANCEL: {
                    uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(mpGUIMenu);
                    if (pGUI != nullptr) {
                        pGUI->setCtrlValid(false);
                        setGUIWindowActive(false);
                    }
                    return nMenu::MENU_RET_CANCEL;
                }
                default: {
                    baseRno = MOVE_ENTRY_BOARD_RECRUIT_RNO_DETAIL;
                    mJob = nNet::getRecruitJobBit(mRecruitData, getMenuId(-1) + 1);
                    sMenu::getInstance()->getMenuSetJob()->initSetJob(cMenuSetJob::SET_ATTR_MULTI_SELECT, mJob, nullptr, 0, nullptr);
                    break;
                }
                }
            }
        }
        break;
    }
    case MOVE_ENTRY_BOARD_RECRUIT_RNO_DETAIL: {
        switch (sMenu::getInstance()->getMenuSetJob()->moveSetJob()) {
        case nMenu::MENU_RET_CANCEL: {
            if (isUseGUI()) {
                uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(mpGUIMenu);
                if (pGUI != nullptr) {
                    pGUI->setCtrlValid(false);
                    setGUIWindowActive(false);
                }
                return nMenu::MENU_RET_CANCEL;
            }
            baseRno = MOVE_ENTRY_BOARD_RECRUIT_RNO_SELECT;
            break;
        }
        case nMenu::MENU_RET_EXIT: {
            if (isUseGUI()) {
                setJobBit(mStartIndex + 1, mJob);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(*mpDstRecruitData, mRecruitData);
                uGUIEntryBoardPopRecruit* pGUI = static_cast<uGUIEntryBoardPopRecruit*>(mpGUIMenu);
                if (pGUI != nullptr) {
                    pGUI->setCtrlValid(false);
                    setGUIWindowActive(false);
                }
                return nMenu::MENU_RET_EXIT;
            }
            setJobBit(getMenuId(-1) + 1, mJob);
            baseRno = MOVE_ENTRY_BOARD_RECRUIT_RNO_SELECT;
            break;
        }
        default: {
            break;
        }
        }
        break;
    }
    default: {
        break;
    }
    }
    return nMenu::MENU_RET_CONTINUE;
}

nMenu::MENU_RET cMenuEntryBoardMember::moveEntryBoardMember() {
    moveMenu();
    switch (mMenuRno[0]) {
        case 0:
        {
            mMenuRno[0] = 1;
            moveSupportMenu(-1);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    MtTypedArray<CDataEntryMemberData>* t0 = mpMemberData;
                    s32 t1 = getMenuId(-1);
                    CDataEntryMemberData* pMember = static_cast<CDataEntryMemberData*>(t0->getBuffer()[t1]);
                    if (pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID != 0) {
                        mMenuRno[0] = 2;
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(22, pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, pMember);
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        mMenuRno[0] = 3;
                        MtTypedArray<CDataEntryRecruitData>* t2 = mpRecruitData;
                        mJob = nNet::getRecruitJobBit(*t2, static_cast<u32>(getMenuId(-1) + 1));
                        sMenu::getInstance()->mMenuSetJob.initSetJob(5u, mJob, static_cast<bool*>(nullptr), 0u, static_cast<uGUIBase*>(nullptr));
                        return nMenu::MENU_RET_CONTINUE;
                    }
                } else {
                    return nMenu::MENU_RET_CONTINUE;
                }
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        }
        case 1:
        {
            moveSupportMenu(-1);
            if (!isCancel(5u)) {
                if (isDecideMenu(4u, 20u)) {
                    MtTypedArray<CDataEntryMemberData>* t0 = mpMemberData;
                    s32 t1 = getMenuId(-1);
                    CDataEntryMemberData* pMember = static_cast<CDataEntryMemberData*>(t0->getBuffer()[t1]);
                    if (pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID != 0) {
                        mMenuRno[0] = 2;
                        (sMenu::mpInstance)->mMenuSubMenu.cMenuSubMenu::initSubMenu(22, pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID, 1, pMember);
                        sMenu::getInstance()->mMenuSubMenu.setBasePointerPrio(static_cast<cMenuBase*>(this));
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        mMenuRno[0] = 3;
                        MtTypedArray<CDataEntryRecruitData>* t2 = mpRecruitData;
                        mJob = nNet::getRecruitJobBit(*t2, static_cast<u32>(getMenuId(-1) + 1));
                        sMenu::getInstance()->mMenuSetJob.initSetJob(5u, mJob, static_cast<bool*>(nullptr), 0u, static_cast<uGUIBase*>(nullptr));
                        return nMenu::MENU_RET_CONTINUE;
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
            if ((sMenu::getInstance()->mMenuSubMenu.moveSubMenu() & -2) == 2) {
                mMenuRno[0] = 1;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        case 3:
        {
            if ((sMenu::getInstance()->mMenuSetJob.moveSetJob() & -2) == 2) {
                mMenuRno[0] = 1;
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_CONTINUE;
            }
            break;
        }
        default:
        {
            return nMenu::MENU_RET_CONTINUE;
        }
    }
}

void cMenuEntryBoardItem::exitMenu() {
    mpBoardInfo = nullptr;
    if (mPassword.value != nullptr) {
        if ("" != mPassword.ptr()) {
            if (sceAtomicAdd32Relaxed(&mPassword.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPassword.value));
            }
            mPassword.value = nullptr;
        }
    }
    if (mComment.value != nullptr) {
        if ("" != mComment.ptr()) {
            if (sceAtomicAdd32Relaxed(&mComment.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mComment.value));
            }
            mComment.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardItem::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    s32 t0 = mType;
    pParts->attr = static_cast<u32>(t0 == 1);
    switch (static_cast<unsigned int>(menuId)) {
        case 0:
        {
            if (t0 == 2) {
                if (!mpBoardInfo->isPassword) {
                    pParts->attr = 1;
                }
            }
            break;
        }
        case 3:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 4:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 5:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 7:
        {
            if (t0 == 2) {
                pParts->attr = 1;
            }
            break;
        }
        case 10:
        {
            if (t0 == 1) {
                pParts->attr = 0;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

MtObject* cMenuCreateEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuCreateEntryBoardItem;
}

void cMenuCreateEntryBoardItem::exitMenu() {
    nNet::resetEntryBoardInfo(mBoardInfo);
    this->cMenuBase::exitMenu();
}

MtObject* cMenuGetEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuGetEntryBoardItem;
}

void cMenuGetEntryBoardItem::initGetEntryBoardItem(u64 boardId, u32 entryId, nNet::stEntryBoardItemInfo* pDstInfo, bool serverIn) {
    initMenu();
    mMenuRno[0] = 0;
    mBoardId = boardId;
    mServerIn = serverIn;
    if (boardId != 0) {
        mpBoardInfo = pDstInfo;
        mEntryId = entryId;
    } else {
        mpBoardInfo = nullptr;
        mEntryId = 0;
    }
}

__attribute__((weak)) nMenu::MENU_RET cMenuGetEntryBoardItem::moveGetEntryBoardItem() {
    DDON_STUB("cMenuGetEntryBoardItem::moveGetEntryBoardItem")
    return {};
}

void cMenuGetEntryBoardItem::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemInfoPacket();
    this->cMenuBase::exitMenu();
}

MtObject* cMenuJoinEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuJoinEntryBoardItem;
}

void cMenuJoinEntryBoardItem::updatePtr() {
    this->cMenuBase::updatePtr();
    if (mpDlTextBox == nullptr) {
        return;
    }
    if (mpDlTextBox->isEnable()) {
        return;
    }
    mpDlTextBox = nullptr;
}

nMenu::MENU_RET cMenuJoinEntryBoardItem::moveJoinEntryBoardItem() {
    moveMenu();
    s32& baseRno = mMenuRno[JOIN_ENTRY_BOARD_ITEM_RNO_BASE];
    switch (baseRno) {
    case RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG:
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 115), 0,
                                       static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            break;
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice != 0) {
                return nMenu::MENU_RET_CANCEL;
            }
            if (mIsPassword) {
                baseRno = RNO_PASSWORD;
                if (mpDlTextBox != nullptr) {
                    mpDlTextBox->kill();
                    mpDlTextBox = nullptr;
                }
                mpDlTextBox = new (16u) uGUIDialogTextBox();
                if (mpDlTextBox == nullptr) {
                    return nMenu::MENU_RET_CANCEL;
                }
                mpDlTextBox->setTitle(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 335));
                mpDlTextBox->setMsgMax(4);
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpDlTextBox, sUnitExt::GPT_UI_SUB);
            } else {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->joinEntryBoardItem(mBoardId, mBoardItemId, "");
                getDialogFlow()->setComWait(397);
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT:
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 59), 0, nullptr, nullptr, nullptr, nullptr, false);
            break;
        case cMenuDialogFlow::RET_DLG_EXIT:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isEntryBoardItem()) {
                return nMenu::MENU_RET_SUCCESS;
            }
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_ERROR:
            return nMenu::MENU_RET_EXIT;
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_CANCEL;
        default:
            break;
        }
        break;
    case RNO_PASSWORD:
        if (mpDlTextBox == nullptr) {
            return nMenu::MENU_RET_CANCEL;
        }
        if (mpDlTextBox->getResult() == uGUIBase::RESULT_EXIT) {
            if (mpDlTextBox->isCancel()) {
                mpDlTextBox->kill();
                mpDlTextBox = nullptr;
                return nMenu::MENU_RET_CANCEL;
            }
            mPassword.format("%s", mpDlTextBox->getMsg());
            if (mpDlTextBox != nullptr) {
                mpDlTextBox->kill();
                mpDlTextBox = nullptr;
            }
            if (getDialogFlow() == nullptr) {
                return nMenu::MENU_RET_CANCEL;
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->joinEntryBoardItem(mBoardId, mBoardItemId, mPassword);
            getDialogFlow()->setComWait(397);
            baseRno = RNO_DLG_FLOW;
        }
        break;
    default:
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuJoinEntryBoardItem::exitMenu() {
    if (mPassword.value != nullptr) {
        if ("" != mPassword.ptr()) {
            if (sceAtomicAdd32Relaxed(&mPassword.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mPassword.value));
            }
            mPassword.value = nullptr;
        }
    }
    if (mpDlTextBox != nullptr) {
        mpDlTextBox->kill();
        mpDlTextBox = nullptr;
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuLeaveEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuLeaveEntryBoardItem;
}

void cMenuLeaveEntryBoardItem::initLeaveEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuLeaveEntryBoardItem::moveLeaveEntryBoardItem() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_DLG_FLOW;
    case RNO_DLG_FLOW:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG: {
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 61), 1,
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1),
                static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2), nullptr, nullptr, false);
            nNetSv::E_CONTENT_TYPE contentType = static_cast<nNetSv::E_CONTENT_TYPE>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyEntryBoardId() >> 32);
            u32 contentId = static_cast<u32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyEntryBoardId());
            MT_CTSTR pTitle = "";
            if (contentType == nNetSv::CONTENT_TYPE_CYCLE) {
                const nQuest::cCycleContentsSituationInfo* pQuestInfo = sQuestManagerExt::getInstance()->getCycleContentsSituationData(nQuest::SCHEDULE_ID(contentId));
                if (pQuestInfo != nullptr) {
                    pTitle = pQuestInfo->getContentsName();
                }
            } else if (contentType == nNetSv::CONTENT_TYPE_END) {
                pTitle = sQuestManagerExt::getInstance()->getEndContentsName(nQuest::SCHEDULE_ID(contentId));
            }
            mBoardTitle = pTitle;
            break;
        }
        case cMenuDialogFlow::RET_DLG_CHOICE:
            if (getDialogFlow()->mChoice == 0) {
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->leaveEntryBoardItem();
                getDialogFlow()->setComWait(398);
            } else {
                return nMenu::MENU_RET_CANCEL;
            }
            break;
        case cMenuDialogFlow::RET_DLG_SET_RESULT:
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 71), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, mBoardTitle.ptr(), nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
            return nMenu::MENU_RET_SUCCESS;
        case cMenuDialogFlow::RET_DLG_EXIT:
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

void cMenuLeaveEntryBoardItem::exitMenu() {
    if (mBoardTitle.value != nullptr) {
        if ("" != mBoardTitle.ptr()) {
            if (sceAtomicAdd32Relaxed(&mBoardTitle.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mBoardTitle.value));
            }
            mBoardTitle.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuReadyEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuReadyEntryBoardItem;
}

void cMenuReadyEntryBoardItem::initReadyEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuReadyEntryBoardItem::moveReadyEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] != 1) {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->readyEntryBoardItem();
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                } else {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_SUCCESS) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReady = true;
                        return nMenu::MENU_RET_SUCCESS;
                    }
                }
            }
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_ERROR) {
                mMenuRno[0] = 2;
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[400] == sNetworkExt::NET_STAT_SUCCESS) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardReady = true;
                    return nMenu::MENU_RET_SUCCESS;
                }
            }
        }
        return nMenu::MENU_RET_CONTINUE;
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

MtObject* cMenuStartEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuStartEntryBoardItem;
}

void cMenuStartEntryBoardItem::initStartEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(3u);
}

nMenu::MENU_RET cMenuStartEntryBoardItem::moveStartEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 63u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startEntryBoardItem();
                        getDialogFlow()->setComWait(401);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    return nMenu::MENU_RET_SUCCESS;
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
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 63u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->startEntryBoardItem();
                    getDialogFlow()->setComWait(401);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                return nMenu::MENU_RET_SUCCESS;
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
    }
}

MtObject* cMenuExtendEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuExtendEntryBoardItem;
}

void cMenuExtendEntryBoardItem::initExtendEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuExtendEntryBoardItem::moveExtendEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 2) {
        if (mMenuRno[0] == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[402] != sNetworkExt::NET_STAT_SUCCESS) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[402] == sNetworkExt::NET_STAT_ERROR) {
                    mMenuRno[0] = 2;
                }
                return nMenu::MENU_RET_CONTINUE;
            } else {
                return nMenu::MENU_RET_SUCCESS;
            }
        } else {
            if (mMenuRno[0] == 0) {
                mMenuRno[0] = 1;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->extendEntryBoardItem();
            }
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CONTINUE;
        } else {
            return nMenu::MENU_RET_CANCEL;
        }
    }
}

MtObject* cMenuRecreateEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuRecreateEntryBoardItem;
}

void cMenuRecreateEntryBoardItem::initRecreateEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuRecreateEntryBoardItem::moveRecreateEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 194u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->recreateEntryBoardItem();
                        getDialogFlow()->setComWait(395);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 57u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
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
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 194u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->recreateEntryBoardItem();
                    getDialogFlow()->setComWait(395);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 57u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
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
    }
}

MtObject* cMenuReleasePassEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuReleasePassEntryBoardItem;
}

void cMenuReleasePassEntryBoardItem::initReleasePassEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

nMenu::MENU_RET cMenuReleasePassEntryBoardItem::moveReleasePassEntryBoardItem() {
    moveMenu();
    if (mMenuRno[0] != 1) {
        if (mMenuRno[0] == 0) {
            mMenuRno[0] = 1;
            cMenuDialogFlow::RET t0 = moveDialogFlow();
            switch (t0) {
                case cMenuDialogFlow::RET_DLG_SET_DLG:
                {
                    cMenuDialogFlow* t1 = getDialogFlow();
                    MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 402u);
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                    t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    return nMenu::MENU_RET_CONTINUE;
                }
                case cMenuDialogFlow::RET_DLG_CHOICE:
                {
                    if (getDialogFlow()->mChoice == 0) {
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseEntryBoardItemPassword();
                        getDialogFlow()->setComWait(404);
                        return nMenu::MENU_RET_CONTINUE;
                    } else {
                        return nMenu::MENU_RET_CANCEL;
                    }
                    break;
                }
                case cMenuDialogFlow::RET_DLG_SET_RESULT:
                {
                    cMenuDialogFlow* t4 = getDialogFlow();
                    t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 403u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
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
            return nMenu::MENU_RET_CONTINUE;
        }
    } else {
        cMenuDialogFlow::RET t0 = moveDialogFlow();
        switch (t0) {
            case cMenuDialogFlow::RET_DLG_SET_DLG:
            {
                cMenuDialogFlow* t1 = getDialogFlow();
                MT_CTSTR t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 402u);
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                t1->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, t2, 1, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                return nMenu::MENU_RET_CONTINUE;
            }
            case cMenuDialogFlow::RET_DLG_CHOICE:
            {
                if (getDialogFlow()->mChoice == 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseEntryBoardItemPassword();
                    getDialogFlow()->setComWait(404);
                    return nMenu::MENU_RET_CONTINUE;
                } else {
                    return nMenu::MENU_RET_CANCEL;
                }
                break;
            }
            case cMenuDialogFlow::RET_DLG_SET_RESULT:
            {
                cMenuDialogFlow* t4 = getDialogFlow();
                t4->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 403u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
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
    }
}

void cMenuReleasePassEntryBoardItem::exitMenu() {
    this->cMenuBase::exitMenu();
}

MtObject* cMenuEditCommentEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuEditCommentEntryBoardItem;
}

void cMenuEditCommentEntryBoardItem::initEditCommentEntryBoardItem() {
    initMenu();
    mMenuRno[0] = 0;
    mpDlTextBox = nullptr;
    setupDialogFlow(0u);
}

void cMenuEditCommentEntryBoardItem::updatePtr() {
    this->cMenuBase::updatePtr();
    if (mpDlTextBox == nullptr) {
        return;
    }
    if (mpDlTextBox->isEnable()) {
        return;
    }
    mpDlTextBox = nullptr;
}

nMenu::MENU_RET cMenuEditCommentEntryBoardItem::moveEditCommentEntryBoardItem() {
    moveMenu();
    s32& baseRno = mMenuRno[0];
    switch (baseRno) {
    case RNO_INIT:
        baseRno = RNO_SELECT;
        if (mpDlTextBox != nullptr) {
            mpDlTextBox->kill();
            mpDlTextBox = nullptr;
        }
        mpDlTextBox = new (16u) uGUIDialogTextBox;
        if (mpDlTextBox == nullptr) {
            return nMenu::MENU_RET_CANCEL;
        }
        mpDlTextBox->setTitle(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 404u));
        mpDlTextBox->setMsgMax(36u);
        mpDlTextBox->setKIType(2);
        mpDlTextBox->setCheckNGWord();
        mpDlTextBox->setMsg(static_cast<sNetworkExt*>(sNetwork::getInstance())->mMyBoardInfo.comment);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_UI_AREA1), mpDlTextBox, sUnitExt::GPT_UI_SUB);
        break;
    case RNO_SELECT:
        if (mpDlTextBox == nullptr) {
            return nMenu::MENU_RET_CANCEL;
        }
        if (mpDlTextBox->getResult() == uGUIBase::RESULT_EXIT) {
            if (mpDlTextBox->isCancel()) {
                mpDlTextBox->kill();
                mpDlTextBox = nullptr;
                return nMenu::MENU_RET_CANCEL;
            }
            mComment.format("%s", mpDlTextBox->getMsg());
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeEntryBoardItemComment(mComment);
            baseRno = RNO_WAIT;
            if (mpDlTextBox != nullptr) {
                mpDlTextBox->kill();
                mpDlTextBox = nullptr;
            }
        }
        break;
    case RNO_WAIT: {
        u32 statusId = 404;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(statusId) == sNetworkExt::NET_STAT_SUCCESS) {
            baseRno = RNO_RESULT;
            resetDialogFlow(0);
        } else if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(statusId) == sNetworkExt::NET_STAT_ERROR) {
            baseRno = RNO_ERROR;
        }
        break;
    }
    case RNO_RESULT:
        switch (moveDialogFlow()) {
        case cMenuDialogFlow::RET_DLG_SET_DLG:
            getDialogFlow()->setDialog(nGUIExt::DIALOG_TYPE_NORMAL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 405u), 0, nullptr, nullptr, nullptr, nullptr, false);
            break;
        case cMenuDialogFlow::RET_DLG_CHOICE:
        case cMenuDialogFlow::RET_DLG_EXIT:
        case cMenuDialogFlow::RET_DLG_NULL:
            return nMenu::MENU_RET_SUCCESS;
        default:
            break;
        }
        break;
    case RNO_ERROR:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return nMenu::MENU_RET_CANCEL;
        }
        break;
    }
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuEditCommentEntryBoardItem::exitMenu() {
    if (mpDlTextBox != nullptr) {
        mpDlTextBox->kill();
        mpDlTextBox = nullptr;
    }
    if (mComment.value != nullptr) {
        if ("" != mComment.ptr()) {
            if (sceAtomicAdd32Relaxed(&mComment.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mComment.value));
            }
            mComment.value = nullptr;
        }
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuEntryBoardItemList::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardItemList;
}

void cMenuEntryBoardItemList::initEntryBoardItemList(u64 boardId, bool solo) {
    initMenu();
    mMenuRno[0] = 0;
    mBoardId = boardId;
    mIsSolo = solo;
    if (sQuestManagerExt::getInstance()->isSaveEntrySearchFilterSave()) {
        sQuestManagerExt::getInstance()->loadEntrySearchFilter(mSearchSetting);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
        nNet::resetEntryBoardInfo(mBoardInfo);
        mpGUIMenu = registerGUI(uGUIEntryBoard::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        cMenuSupportList* pList = setupSupportList(100u, 7u, 9u);
        if (pList != nullptr) {
            pList->addBelowMenu(7);
            pList->addBelowMenu(8);
            createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEntryBoardItemListPacket()->m_EntryItemList.mLength);
        }
        setListCursor(getIndexFromMenuId(7));
        mRecruitPos.x = MtVector3::Zero.x;
        mRecruitPos.y = MtVector3::Zero.y;
        mRecruitPos.z = MtVector3::Zero.z;
        mRecruitPos.pad_ = 0.0f;
        mSearchPos.x = MtVector3::Zero.x;
        mSearchPos.y = MtVector3::Zero.y;
    } else {
        mSearchSetting.setDefaultData();
        mSearchSetting.initSearchFilter(5);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
        nNet::resetEntryBoardInfo(mBoardInfo);
        mpGUIMenu = registerGUI(uGUIEntryBoard::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
        cMenuSupportList* pList = setupSupportList(100u, 7u, 9u);
        if (pList != nullptr) {
            pList->addBelowMenu(7);
            pList->addBelowMenu(8);
            createList(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEntryBoardItemListPacket()->m_EntryItemList.mLength);
        }
        setListCursor(getIndexFromMenuId(7));
        mRecruitPos.x = MtVector3::Zero.x;
        mRecruitPos.y = MtVector3::Zero.y;
        mRecruitPos.z = MtVector3::Zero.z;
        mRecruitPos.pad_ = 0.0f;
        mSearchPos.x = MtVector3::Zero.x;
        mSearchPos.y = MtVector3::Zero.y;
    }
    mSearchPos.z = MtVector3::Zero.z;
    mSearchPos.pad_ = 0.0f;
    mbJumpMemberList = false;
    mbReturnList = false;
    mBeforeSearch = true;
    mbEnableCtrl = true;
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardItemList::moveEntryBoardItemList() {
    DDON_STUB("cMenuEntryBoardItemList::moveEntryBoardItemList")
    return {};
}

void cMenuEntryBoardItemList::exitMenu() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
    nNet::resetEntryBoardInfo(mBoardInfo);
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardItemList::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId == 8) {
        return;
    }
    if (menuId == 7) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
            pParts->attr = 1;
            pParts->param = 1;
        }
    } else {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isNowQuickMatchFlow()) {
            pParts->attr = 1;
            pParts->param = 2;
        } else {
            uGUIBase* t0 = mpGUIMenu;
            if (t0 != nullptr) {
                if (!static_cast<uGUIEntryBoard*>(t0)->isItemEnable(static_cast<u32>(getIndexFromMenuId(menuId)))) {
                    pParts->attr = 1;
                    pParts->param = 3;
                }
            }
        }
    }
}

MtObject* cMenuEntryBoardRecruit::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardRecruit;
}

void cMenuEntryBoardRecruit::exitMenu() {
    if (mRecruitData.mLength != 0) {
        u32 v0_0 = mRecruitData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mRecruitData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mRecruitData.mpArray[i0_3];
                v1_0 = mRecruitData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRecruitData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecruitData.mpArray));
    }
    mRecruitData.mpArray = nullptr;
    mRecruitData.mBufsiz = 0;
    mRecruitData.mLength = 0;
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardRecruit::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 0) {
        return;
    }
    pParts->attr = 1;
}

MtObject* cMenuEntryBoardMember::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardMember;
}

void cMenuEntryBoardMember::exitMenu() {
    this->cMenuBase::exitMenu();
}

void cMenuEntryBoardMember::checkMenuPartsParam(cMenuSupportMenu* pMenu, nMenu::MENU_PARTS* pParts, s32 menuId) {
    if (menuId != 0) {
        return;
    }
    pParts->attr = 1;
}

MtObject* cMenuEntryBoardInvite::MyDTI::newInstance() const {
    return new (16u) cMenuEntryBoardInvite;
}

void cMenuEntryBoardInvite::initEntryBoardInvite(s32 type, u32 characterId, MtString& firstName, MtString& lastName) {
    initMenu();
    mType = type;
    mCharacterId = characterId;
    mFirstName = firstName;
    mLastName = lastName;
    mInviteIndex = 0;
    mMenuRno[0] = 0;
    setupDialogFlow(7u);
}

__attribute__((weak)) nMenu::MENU_RET cMenuEntryBoardInvite::moveEntryBoardInvite() {
    DDON_STUB("cMenuEntryBoardInvite::moveEntryBoardInvite")
    return {};
}

void cMenuEntryBoardInvite::exitMenu() {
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

MtObject* cMenuContentsExecutor::MyDTI::newInstance() const {
    return new (16u) cMenuContentsExecutor;
}

void cMenuContentsExecutor::initContentsExecutor(cMenuContentsExecutor::CONTENTS_TYPE contentsType, cMenuContentsExecutor::CONTENTS_OPEN_TYPE openType, u32 contentsScheduleId) {
    initMenu();
    mpGUIContentsExecutor = nullptr;
    mContentsType = nNetSv::CONTENT_TYPE_NORMAL;
    mOpenType = openType;
    mContentsScheduleId = contentsScheduleId;
    mNpcId = 0;
    mMenuRno[0] = RNO_INIT;
    if (openType == INVITATION_OPEN) {
        u64 boardId = static_cast<sNetworkExt*>(sNetwork::getInstance())->mSaveEntryInvitedInfo.mEntryBoardId;
        nNetSv::E_CONTENT_TYPE contentType = static_cast<nNetSv::E_CONTENT_TYPE>(boardId >> 32);
        u32 scheduleId = static_cast<u32>(boardId);
        if (contentType == nNetSv::CONTENT_TYPE_CYCLE) {
            mContentsType = nNetSv::CONTENT_TYPE_CYCLE;
            mContentsScheduleId = sQuestManagerExt::getInstance()->getCycleContentsScheduleIdFromSituation(nQuest::SCHEDULE_ID(scheduleId));
            sQuestManagerExt::getInstance()->setCycleContentEntryNpcId(nQuest::SCHEDULE_ID(mContentsScheduleId));
            mNpcId = sQuestManagerExt::getInstance()->getContentEntryNpcId();
            mMenuRno[0] = RNO_INIT;
        } else if (contentType == nNetSv::CONTENT_TYPE_END) {
            mContentsType = nNetSv::CONTENT_TYPE_END;
            mContentsScheduleId = scheduleId;
            mMenuRno[0] = RNO_INIT;
        } else {
            mMenuRno[0] = RNO_ERROR;
        }
    } else if (openType == MENU_OPEN) {
        mContentsType = sQuestManagerExt::getInstance()->getNowCallEntryBoardContentsType();
        mMenuRno[0] = RNO_CREATE;
    } else if (contentsType == CYCLE_CONTENTS_TYPE) {
        mContentsType = nNetSv::CONTENT_TYPE_CYCLE;
        sQuestManagerExt::getInstance()->setCycleContentEntryNpcId(nQuest::SCHEDULE_ID(contentsScheduleId));
        mNpcId = sQuestManagerExt::getInstance()->getContentEntryNpcId();
    } else {
        mMenuRno[0] = RNO_ERROR;
    }
}

nMenu::MENU_RET cMenuContentsExecutor::moveContentsExecutor() {
    moveMenu();
    s32& baseRno = mMenuRno[CONTENTS_EXECUTOR_RNO_BASE];
    if (mpGUIContentsExecutor != nullptr) {
        mpGUIContentsExecutor->update();
    } else if (baseRno > RNO_CREATE) {
        return nMenu::MENU_RET_EXIT;
    }
    switch (baseRno) {
    case RNO_INIT:
        if (mContentsType == nNetSv::CONTENT_TYPE_CYCLE) {
            baseRno = RNO_CYCLE_LIST_REQ;
        } else {
            baseRno = RNO_END_LIST_REQ;
        }
        break;
    case RNO_CYCLE_LIST_REQ:
        if (mContentsScheduleId != 0) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsSituationInfoList(mContentsScheduleId);
            baseRno = RNO_CYCLE_LIST_WAIT;
        } else {
            if (mNpcId == 0) {
                return nMenu::MENU_RET_EXIT;
            }
            cCycleQuestSubCategoryManager* pMgr = sQuestManagerExt::getInstance()->getCycleContentsSubCategoryMgr(mNpcId);
            if (pMgr == nullptr) {
                return nMenu::MENU_RET_EXIT;
            }
            mContentsScheduleId = pMgr->getCycleContentsScheduleId();
            if (mContentsScheduleId == 0) {
                return nMenu::MENU_RET_EXIT;
            }
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsSituationInfoList(mContentsScheduleId);
            baseRno = RNO_CYCLE_LIST_WAIT;
        }
        break;
    case RNO_CYCLE_LIST_WAIT:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST)) {
        case sNetworkExt::NET_STAT_SUCCESS: {
            QuestContentsSituationInfoVec& contents = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestCOntentsSituationInfoRef();
            for (u32 i = 0; i < contents.length(); i++) {
                sQuestManagerExt::getInstance()->loadQuestResource(nQuest::QUEST_ID(contents[i]->m_unQuestId));
            }
            baseRno = RNO_CYCLE_COPY;
            break;
        }
        case sNetworkExt::NET_STAT_ERROR:
            return nMenu::MENU_RET_EXIT;
        }
        break;
    case RNO_CYCLE_COPY:
        if (sQuestManagerExt::getInstance()->isGetCycleContentsInfoList()) {
            baseRno = RNO_CREATE;
        }
        break;
    case RNO_END_LIST_REQ:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestIdFromscheduleId(mContentsScheduleId)) {
            return nMenu::MENU_RET_EXIT;
        }
        baseRno = RNO_END_LIST_WAIT2;
    case RNO_END_LIST_WAIT2:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_QUEST_SCHEDULE)) {
        case sNetworkExt::NET_STAT_SUCCESS: {
            nQuest::QUEST_ID questid(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestScheduleInfoPacket()->QuestId());
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroup(sQuestManagerExt::getInstance()->getEndContentsGroupNo(questid))) {
                return nMenu::MENU_RET_EXIT;
            }
            baseRno = RNO_END_LIST_WAIT;
            break;
        }
        case sNetworkExt::NET_STAT_ERROR:
            return nMenu::MENU_RET_EXIT;
        }
        break;
    case RNO_END_LIST_WAIT:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_GET_END_CONTENTS_GROUP)) {
        case sNetworkExt::NET_STAT_SUCCESS:
            sQuestManagerExt::getInstance()->registEndContents(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->EndContentsGroup());
            mNpcId = sQuestManagerExt::getInstance()->getEndContentsEntryNpcId(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->GroupID());
            sQuestManagerExt::getInstance()->setEndContentsEntryClan(sQuestManagerExt::getInstance()->getEndContentsGroupNo(mNpcId) == 4);
            baseRno = RNO_END_LOAD;
            break;
        case sNetworkExt::NET_STAT_ERROR:
            return nMenu::MENU_RET_EXIT;
        }
        break;
    case RNO_END_LOAD: {
        const CEndContentsGroup& group = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->EndContentsGroup();
        for (u32 i = 0; i < group.m_TimeGainQuestList.length(); i++) {
            if (!sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(nQuest::QUEST_ID(group.m_TimeGainQuestList.at(i)->m_Param.m_unQuestId))) {
                break;
            }
        }
        baseRno = RNO_CREATE;
        break;
    }
    case RNO_CREATE:
        baseRno = RNO_WAIT;
        if (mpGUIContentsExecutor == nullptr) {
            mpGUIContentsExecutor = new (16u) cGUIContentsExecutor(static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader());
        }
        if (mpGUIContentsExecutor != nullptr) {
            switch (mOpenType) {
            case NPC_OPEN:
                mpGUIContentsExecutor->start(0);
                break;
            case MENU_OPEN:
                mpGUIContentsExecutor->start(1);
                break;
            case NEWS_PAPER_OPEN:
                mpGUIContentsExecutor->start(2);
                break;
            case INVITATION_OPEN:
                mpGUIContentsExecutor->start(5);
                settingScheduleQuestID();
                break;
            }
            mpGUIContentsExecutor->setNpcId(mNpcId);
        }
        if (mContentsType != nNetSv::CONTENT_TYPE_NORMAL) {
            sQuestManagerExt::getInstance()->setNowCallEntryBoardContentsType(mContentsType);
        }
        sQuestManagerExt::getInstance()->notifyOpenEntryBoard();
        break;
    case RNO_WAIT:
        if (mpGUIContentsExecutor->getProc() == cGUIContentsExecutor::PR_EXIT_CANCEL) {
            return nMenu::MENU_RET_EXIT;
        }
        break;
    default:
        return nMenu::MENU_RET_EXIT;
    }
    return nMenu::MENU_RET_CONTINUE;
}

bool cMenuContentsExecutor::settingScheduleQuestID() {
    u64 boardId = static_cast<sNetworkExt*>(sNetwork::getInstance())->mSaveEntryInvitedInfo.mEntryBoardId;
    switch (static_cast<nNetSv::E_CONTENT_TYPE>(boardId >> 32)) {
    case nNetSv::CONTENT_TYPE_CYCLE: {
        u32 scheduleId = static_cast<u32>(boardId);
        QuestContentsSituationInfoVec& contents = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestCOntentsSituationInfoRef();
        for (u32 i = 0; i < contents.length(); i++) {
            if (contents[i]->m_unQuestScheduleId == scheduleId) {
                u32 questId = contents[i]->m_unQuestId;
                sQuestManagerExt::getInstance()->setNowCallEntryBoardScheduleID(scheduleId);
                sQuestManagerExt::getInstance()->setNowCallEntryBoardQuestID(questId);
                return true;
            }
        }
        break;
    }
    case nNetSv::CONTENT_TYPE_END: {
        u32 scheduleId = static_cast<u32>(boardId);
        const CEndContentsGroup& group = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEndContentsGroupPacket()->EndContentsGroup();
        for (u32 i = 0; i < group.m_TimeGainQuestList.size(); i++) {
            if (group.m_TimeGainQuestList[i]->m_Param.m_unQuestScheduleId == scheduleId) {
                u32 questId = group.m_TimeGainQuestList[i]->m_Param.m_unQuestId;
                sQuestManagerExt::getInstance()->setNowCallEntryBoardScheduleID(scheduleId);
                sQuestManagerExt::getInstance()->setNowCallEntryBoardQuestID(questId);
                static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setEndContentsListIndex(i);
                static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setQuestId(questId);
                static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->setScheduleId(scheduleId);
                return true;
            }
        }
        break;
    }
    }
    return false;
}

void cMenuContentsExecutor::exitMenu() {
    if (mpGUIContentsExecutor != nullptr) {
        delete mpGUIContentsExecutor;
        mpGUIContentsExecutor = nullptr;
    }
    this->cMenuBase::exitMenu();
}

MtObject* cMenuInviteEntryBoardItem::MyDTI::newInstance() const {
    return new (16u) cMenuInviteEntryBoardItem;
}

void cMenuInviteEntryBoardItem::initInviteEntryBoardItem(nNet::stEntryBoardItemInfo* pDstInfo) {
    initMenu();
    mpBoardInfo = pDstInfo;
    mIsJumpMemberList = false;
    mIsActiveOld = false;
    mBoardId = static_cast<sNetworkExt*>(sNetwork::getInstance())->mSaveEntryInvitedInfo.mEntryBoardId;
    mEntryId = static_cast<sNetworkExt*>(sNetwork::getInstance())->mSaveEntryInvitedInfo.mEntryId;
    uGUIBase* t0 = registerGUI(uGUIMissionInfo::DTI, cMenuBase::DEFAULT_GUI_LINE, cMenuBase::DEFAULT_GUI_GROUP);
    if ((mpGUIMenu = t0) != nullptr) {
        uGUIMissionInfo* pGUI = static_cast<uGUIMissionInfo*>(t0);
        pGUI->mIsStandAlone = true;
        pGUI->mInvitation = true;
    }
    setGUIWindowActive(false);
    mMenuRno[0] = 0;
}

nMenu::MENU_RET cMenuInviteEntryBoardItem::moveInviteEntryBoardItem() {
    moveMenu();
    s32& baseRno = mMenuRno[INVITE_ENTRY_BOARD_ITEM_RNO_BASE];
    switch (baseRno) {
    case RNO_INIT:
        sMenu::getInstance()->getMenuGetEntryBoardItem()->initGetEntryBoardItem(mBoardId, mEntryId, mpBoardInfo, false);
        baseRno = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (sMenu::getInstance()->getMenuGetEntryBoardItem()->moveGetEntryBoardItem()) {
        case nMenu::MENU_RET_SUCCESS:
            setGUIWindowActive(true);
            baseRno = RNO_WAIT;
            break;
        case nMenu::MENU_RET_CANCEL:
        case nMenu::MENU_RET_EXIT:
            return nMenu::MENU_RET_EXIT;
        default:
            break;
        }
        break;
    case RNO_WAIT: {
        uGUIMissionInfo* pGUI = static_cast<uGUIMissionInfo*>(mpGUIMenu);
        if (pGUI != nullptr) {
            if (!mIsActiveOld && isGUIWindowActive()) {
                pGUI->reStartSystem(false);
                uGUIEntryBoardInfo* pEBI = static_cast<uGUIEntryBoardInfo*>(sMenu::getInstance()->getMenuEntryBoardItem()->getGUI());
                if (pEBI != nullptr) {
                    pEBI->setProc(uGUIEntryBoardInfo::PR_VIEW, false);
                }
            }
            bool isCancel = false;
            if (pGUI->isDecide()) {
                if (pGUI->isSelectDecideButton()) {
                    setGUIWindowActive(false);
                    pGUI->setExecuteCtrl(false);
                    sMenu::getInstance()->getMenuJoinEntryBoardItem()->initJoinEntryBoardItem(mBoardId, mpBoardInfo->entryId, mpBoardInfo->isPassword);
                    baseRno = RNO_JOIN_WAIT;
                } else {
                    isCancel = true;
                }
            } else if (pGUI->mIsCancel) {
                isCancel = true;
            } else if (pGUI->isMemberInfo()) {
                mIsJumpMemberList = true;
            }
            if (isCancel) {
                return nMenu::MENU_RET_EXIT;
            }
        }
        break;
    }
    case RNO_JOIN_WAIT:
        switch (sMenu::getInstance()->getMenuJoinEntryBoardItem()->moveJoinEntryBoardItem()) {
        case nMenu::MENU_RET_SUCCESS:
            return nMenu::MENU_RET_SUCCESS;
        case nMenu::MENU_RET_EXIT:
            return nMenu::MENU_RET_EXIT;
        case nMenu::MENU_RET_CANCEL: {
            setGUIWindowActive(true);
            uGUIMissionInfo* pGUI = static_cast<uGUIMissionInfo*>(mpGUIMenu);
            if (pGUI != nullptr) {
                pGUI->setExecuteCtrl(true);
            }
            baseRno = RNO_WAIT;
            break;
        }
        default:
            break;
        }
        break;
    default:
        break;
    }
    mIsActiveOld = isGUIWindowActive();
    return nMenu::MENU_RET_CONTINUE;
}

void cMenuInviteEntryBoardItem::exitMenu() {
    this->cMenuBase::exitMenu();
}

const MtDTI& cMenuEntryBoardItem::getDTI() const {
    return cMenuEntryBoardItem::DTI;
}

const MtDTI& cMenuCreateEntryBoardItem::getDTI() const {
    return cMenuCreateEntryBoardItem::DTI;
}

const MtDTI& cMenuGetEntryBoardItem::getDTI() const {
    return cMenuGetEntryBoardItem::DTI;
}

const MtDTI& cMenuJoinEntryBoardItem::getDTI() const {
    return cMenuJoinEntryBoardItem::DTI;
}

const MtDTI& cMenuLeaveEntryBoardItem::getDTI() const {
    return cMenuLeaveEntryBoardItem::DTI;
}

const MtDTI& cMenuReleasePassEntryBoardItem::getDTI() const {
    return cMenuReleasePassEntryBoardItem::DTI;
}

const MtDTI& cMenuEditCommentEntryBoardItem::getDTI() const {
    return cMenuEditCommentEntryBoardItem::DTI;
}

const MtDTI& cMenuEntryBoardItemList::getDTI() const {
    return cMenuEntryBoardItemList::DTI;
}

const MtDTI& cMenuEntryBoardRecruit::getDTI() const {
    return cMenuEntryBoardRecruit::DTI;
}

const MtDTI& cMenuEntryBoardMember::getDTI() const {
    return cMenuEntryBoardMember::DTI;
}

const MtDTI& cMenuEntryBoardInvite::getDTI() const {
    return cMenuEntryBoardInvite::DTI;
}

const MtDTI& cMenuContentsExecutor::getDTI() const {
    return cMenuContentsExecutor::DTI;
}

const MtDTI& cMenuInviteEntryBoardItem::getDTI() const {
    return cMenuInviteEntryBoardItem::DTI;
}

const MtDTI& cMenuRecreateEntryBoardItem::getDTI() const {
    return cMenuRecreateEntryBoardItem::DTI;
}

const MtDTI& cMenuExtendEntryBoardItem::getDTI() const {
    return cMenuExtendEntryBoardItem::DTI;
}

const MtDTI& cMenuStartEntryBoardItem::getDTI() const {
    return cMenuStartEntryBoardItem::DTI;
}

const MtDTI& cMenuReadyEntryBoardItem::getDTI() const {
    return cMenuReadyEntryBoardItem::DTI;
}

inline cMenuEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardItem::MyDTI cMenuEntryBoardItem::DTI("cMenuEntryBoardItem", &::cMenuBase::DTI, 272ul, 0u, 0u);

inline cMenuCreateEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuCreateEntryBoardItem::MyDTI cMenuCreateEntryBoardItem::DTI("cMenuCreateEntryBoardItem", &::cMenuBase::DTI, 416ul, 0u, 0u);

inline cMenuGetEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuGetEntryBoardItem::MyDTI cMenuGetEntryBoardItem::DTI("cMenuGetEntryBoardItem", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuJoinEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuJoinEntryBoardItem::MyDTI cMenuJoinEntryBoardItem::DTI("cMenuJoinEntryBoardItem", &::cMenuBase::DTI, 208ul, 0u, 0u);

inline cMenuLeaveEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuLeaveEntryBoardItem::MyDTI cMenuLeaveEntryBoardItem::DTI("cMenuLeaveEntryBoardItem", &::cMenuBase::DTI, 184ul, 0u, 0u);

inline cMenuReadyEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuReadyEntryBoardItem::MyDTI cMenuReadyEntryBoardItem::DTI("cMenuReadyEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuStartEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuStartEntryBoardItem::MyDTI cMenuStartEntryBoardItem::DTI("cMenuStartEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuExtendEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuExtendEntryBoardItem::MyDTI cMenuExtendEntryBoardItem::DTI("cMenuExtendEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuRecreateEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuRecreateEntryBoardItem::MyDTI cMenuRecreateEntryBoardItem::DTI("cMenuRecreateEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuReleasePassEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuReleasePassEntryBoardItem::MyDTI cMenuReleasePassEntryBoardItem::DTI("cMenuReleasePassEntryBoardItem", &::cMenuBase::DTI, 176ul, 0u, 0u);

inline cMenuEditCommentEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEditCommentEntryBoardItem::MyDTI cMenuEditCommentEntryBoardItem::DTI("cMenuEditCommentEntryBoardItem", &::cMenuBase::DTI, 192ul, 0u, 0u);

inline cMenuEntryBoardItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardItemList::MyDTI cMenuEntryBoardItemList::DTI("cMenuEntryBoardItemList", &::cMenuBase::DTI, 768ul, 0u, 0u);

inline cMenuEntryBoardRecruit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardRecruit::MyDTI cMenuEntryBoardRecruit::DTI("cMenuEntryBoardRecruit", &::cMenuBase::DTI, 232ul, 0u, 0u);

inline cMenuEntryBoardMember::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardMember::MyDTI cMenuEntryBoardMember::DTI("cMenuEntryBoardMember", &::cMenuBase::DTI, 248ul, 0u, 0u);

inline cMenuEntryBoardInvite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuEntryBoardInvite::MyDTI cMenuEntryBoardInvite::DTI("cMenuEntryBoardInvite", &::cMenuBase::DTI, 208ul, 0u, 0u);

inline cMenuContentsExecutor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuContentsExecutor::MyDTI cMenuContentsExecutor::DTI("cMenuContentsExecutor", &::cMenuBase::DTI, 200ul, 0u, 0u);

inline cMenuInviteEntryBoardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMenuInviteEntryBoardItem::MyDTI cMenuInviteEntryBoardItem::DTI("cMenuInviteEntryBoardItem", &::cMenuBase::DTI, 200ul, 0u, 0u);

template MtTypedArray<CDataEntryRecruitData>::~MtTypedArray();

template MtTypedArray<CDataEntryRecruitJob>::~MtTypedArray();

