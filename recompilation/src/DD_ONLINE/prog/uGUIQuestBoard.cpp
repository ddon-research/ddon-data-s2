// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestBoard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIQuestBoardBase.h"
#include "uGUIQuestInfo.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIQuestBoard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoard::MyDTI uGUIQuestBoard::DTI("uGUIQuestBoard", &::uGUIQuestBoardBase::DTI, 8368ul, 0u, 0u);

inline uGUIQuestBoard::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoard::cListInfo::MyDTI uGUIQuestBoard::cListInfo::DTI("uGUIQuestBoard::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUIQuestBoard::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoard;
}

MtObject* uGUIQuestBoard::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoard::cListInfo;
}

uGUIQuestBoard::uGUIQuestBoard() : uGUIQuestBoardBase(0u), mFlowId(FLOW_NONE), mIsOrderQuest(false), mItemCursorOffset(0.0f), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpTabCtrl(nullptr), mpGpCompleteCtrl(nullptr), mpGUIQuestInfo(nullptr), mpConfirmDialog(nullptr), mpGpDialog(nullptr), mIsTutorialQuestClear(true), mIsGpComplete(false), mCompleteGp(0u), mIsFocusGpComplete(false), mIsListEmpty(false), mMode(0u) {
    mpGUIQuestInfo = new (16u) uGUIQuestInfo(4u);
    mpGUIQuestInfo->setOwner(this);
    mpGUIQuestInfo->setDraw(false);
    sUnit::getInstance()->addBottom(LINE_19, mpGUIQuestInfo, sUnitExt::GPT_UI_SUB);
    for (u32 i = 0; i < QB_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
}

uGUIQuestBoard::~uGUIQuestBoard() {
    if (mpGUIQuestInfo == nullptr) {
        return;
    }
    mpGUIQuestInfo->kill();
    mpGUIQuestInfo = nullptr;
}

void uGUIQuestBoard::createProperty(MtPropertyList& s) {
    this->uGUIQuestBoardBase::createProperty(s);
}

bool uGUIQuestBoard::loadResource() {
    return this->uGUIQuestBoardBase::loadResource();
}

void uGUIQuestBoard::kill() {
    this->uGUIQuestBoardBase::kill();
    if (mpGUIQuestInfo == nullptr) {
        return;
    }
    mpGUIQuestInfo->kill();
    mpGUIQuestInfo = nullptr;
}

void uGUIQuestBoard::updatePtr() {
    if (mpGUIQuestInfo != nullptr) {
        if (!mpGUIQuestInfo->isEnable()) {
            mpGUIQuestInfo = nullptr;
        }
    }
    if (mpConfirmDialog != nullptr) {
        if (!mpConfirmDialog->isEnable()) {
            mpConfirmDialog = nullptr;
        }
    }
    if (mpGpDialog == nullptr) {
        return;
    }
    if (mpGpDialog->isEnable()) {
        return;
    }
    mpGpDialog = nullptr;
}

__attribute__((weak)) void uGUIQuestBoard::setup() {
    DDON_STUB("uGUIQuestBoard::setup")
    /* stub */
}

void uGUIQuestBoard::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase != nullptr && pInfoBase != nullptr) {
        uGUIQuestBoardBase::cListItem* pItem = static_cast<uGUIQuestBoardBase::cListItem*>(pItemBase);
        cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    
        setInstanceVisible(pItem->mpInstNull, true);
        cGUIUtility::setPosY(pItem->mpInstNull, mList.mItemBasePos + pInfo->mTopPos);
    
        setListSequence(pItem, pInfo->mpData, index);
        setObjectMessage(pItem->mpObjMsgTitle, pInfo->mpData->getQuestName(), 0u, false);
    
        setObjectMessage(pItem->mpObjMsgLv, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21u), 0u, false);
        mTempStr.format("%d", pInfo->mpData->getBaseLevel());
        setObjectMessage(pItem->mpObjMsgLvVal, mTempStr, 0u, false);
    
        if (mMode == nGUIExt::MODE_CLAN_MISSION && pInfo->mpData->isClanClear()) {
            cGUIUtility::setVisible(pItem->mpInstAnimIconClear, true);
        } else {
            cGUIUtility::setVisible(pItem->mpInstAnimIconClear, false);
        }
    }
}

void uGUIQuestBoard::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    this->uGUIQuestBoardBase::hideListItem(pItemBase);
}

u32 uGUIQuestBoard::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId == 2) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                if (pInfo->mpData != nullptr) {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(66u);
                    return 1;
                }
            }
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            setInputEvent(2u);
            return 0;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 20;
    }
    setInputEvent(2u);
    return 0;
}

u32 uGUIQuestBoard::evCtrlShortCut(cControl::Message* msg) {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            if (pInfo->mpData != nullptr) {
                if (pInfo->mpData->isEnableOrder()) {
                    if (msg != nullptr) {
                        msg->changeSE = 4;
                    }
                    setInputEvent(68u);
                    return 1;
                }
            }
        }
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
        setInputEvent(2u);
        return 0;
    } else {
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
        setInputEvent(2u);
        return 0;
    }
}

u32 uGUIQuestBoard::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIQuestBoard::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mFlowId != 2) {
            if (mFlowId == 5) {
                if (mpGUIQuestInfo != nullptr) {
                    mpGUIQuestInfo->cancelInfo();
                }
                setFlowId(2u);
                msg->changeSE = 5;
                setInputEvent(70u);
                return 1;
            } else {
                return 0;
            }
        } else {
            setInputEvent(70u);
            return 1;
        }
    } else {
        return 0;
    }
}

u32 uGUIQuestBoard::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(70u);
    return 1;
}

u32 uGUIQuestBoard::evCtrlGpCompleteDecide(cControl::Message* msg) {
    if (mIsListEmpty) {
        setInputEvent(72u);
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
    } else {
        setInputEvent(71u);
    }
    return 0;
}

u32 uGUIQuestBoard::evCtrlGpCompleteUp(cControl::Message* msg) {
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        setInputEvent(73u);
    }
    return 0;
}

u32 uGUIQuestBoard::evCtrlGpCompleteDown(cControl::Message* msg) {
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        setInputEvent(74u);
    }
    return 0;
}

void uGUIQuestBoard::initGpComplete() {
    mIsFocusGpComplete = false;
    
    mMain.mButton.setVisible(false);
    
    f32 size = static_cast<f32>(mMain.mButton.getWidth());
    mMain.mButton.setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 112u));
    
    size = (static_cast<f32>(mMain.mButton.getWidth()) - size) * 0.5f;
    mMain.mButton.setPositionX(mMain.mButton.getPositionX() + size);
    
    mIsTutorialQuestClear = sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(60000012u));
}

void uGUIQuestBoard::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    
    mList.mListCtrl.setAutoDispPointer(false);
    
    mGuide.setVisible(false);
    
    switch (mFlowId) {
    case FLOW_LIST:
        if (mList.mListCtrl.mInfoArray.mLength == 0) {
            enableGpComplete();
        }
    
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mGuide.setVisible(true);
    
        if (!mIsFocusGpComplete) {
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mList.mListCtrl.setEnableKey(true);
            adjustListCursor();
            adjustTab();
            setupList();
        }
        break;
    case FLOW_INFO:
        setupInfo();
        break;
    case FLOW_END:
        setDraw(false);
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->kill();
            mpGUIQuestInfo = nullptr;
        }
        setNextFunc(&uGUIQuestBoard::updateExit);
        break;
    }
    
    setupWindowActive();
}

void uGUIQuestBoard::updateMove() {
    mMain.mClose.update();
    mGuide.update();
    switch (mFlowId) {
    case FLOW_LIST_INIT:
        updateInit();
        break;
    case FLOW_ORDER_WAIT:
        updateOrderWait();
        break;
    case FLOW_GP_COMPLETE_WAIT:
        updateGpCompleteWait();
        break;
    case FLOW_DIALOG:
        updateDialog();
        break;
    case FLOW_ONLINE_SHOP:
        updateOnlineShop();
        break;
    }
    mList.mCursor.update();
    mList.mListCtrl.update(getDeltaTime());
    if (mpGUIQuestInfo != nullptr) {
        MtVector3 pos = MtVector3(cGUIUtility::getPos(mMain.mpInstNullInfoPos)) + mPos;
        pos.x += 100.0f;
        pos.y += 114.0f;
        mpGUIQuestInfo->setDispPos(pos);
    }
    if (mIsFocusGpComplete) {
        setPointerPosReq(getObjectScreenPos(mMain.mButton.getObjPointer(), MtVector3::Zero), getNextBasePointerPriority());
    }
}

void uGUIQuestBoard::updateExit() {
    end();
}

void uGUIQuestBoard::updateInit() {
    if (mpGUIQuestInfo != nullptr && !mpGUIQuestInfo->isAttachedResource()) {
        return;
    }
    if (!isQuestListUpdate()) {
        return;
    }
    mIsListEmpty = true;
    if (sQuestManagerExt::getInstance()->getNotCompleteLightQuestNum() != 0) {
        mIsListEmpty = false;
    }
    if (mIsOrderQuest) {
        bool isAny = false;
        {
            nQuest::GUIBoardDataArray list;
            list.setAutoDelete(true);
            sQuestManagerExt::getInstance()->getBoardDataList(list);
            for (u32 i = 0; i < list.length(); i++) {
                nQuest::cGUIBoardData* pList = list[i];
                if (pList != nullptr && !pList->isOrder()) {
                    isAny = true;
                    break;
                }
            }
        }
        setupGpComplete();
        if (isAny) {
            createList();
            setFlowId(FLOW_LIST);
        } else {
            setFlowId(FLOW_END);
        }
        mIsOrderQuest = false;
    } else {
        createList();
        setupGpComplete();
        setFlowId(FLOW_LIST);
    }
}

void uGUIQuestBoard::updateDialog() {
    if (mpConfirmDialog != nullptr) {
        if (mpConfirmDialog->mResult == RESULT_EXIT) {
            if (mpConfirmDialog->getChoicePos(-1) != 0) {
                setFlowId(2u);
            } else {
                sQuestManagerExt::getInstance()->requestGpCompleteLightQuest();
                setFlowId(4u);
            }
            if (mpConfirmDialog != nullptr) {
                mpConfirmDialog->mEndType = 0;
                mpConfirmDialog->end();
            }
            mpConfirmDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        }
    }
    if (mpGpDialog == nullptr) {
        return;
    }
    if (mpGpDialog->mResult != RESULT_EXIT) {
        return;
    }
    if (mpGpDialog->getChoicePos(-1) != 0) {
        setFlowId(2u);
    } else {
        setFlowId(7u);
    }
    if (mpGpDialog != nullptr) {
        mpGpDialog->mEndType = 0;
        mpGpDialog->end();
    }
    mpGpDialog = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    if (mFlowId != 7) {
        return;
    }
    (sMenu::mpInstance)->mMenuOnlineShop.cMenuOnlineShop::initMenuOnlineShop(18u);
}

void uGUIQuestBoard::updateGpCompleteWait() {
    if (!sQuestManagerExt::getInstance()->isFinishedGpCompleteLightQuest()) {
        return;
    }
    if (sQuestManagerExt::getInstance()->getGpCompleteLightQuestErrorCode() != 0) {
        setFlowId(8u);
    } else {
        mIsOrderQuest = true;
        if (mIsGpComplete) {
            if (mList.mCursor.mpInstance != nullptr) {
                mList.mCursor.mpInstance->setVisible(true);
            }
            mIsFocusGpComplete = false;
            mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
            mList.mListCtrl.setEnableKey(true);
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            if (mpGpCompleteCtrl != nullptr) {
                mpGpCompleteCtrl->mCtrlF = mpGpCompleteCtrl->mCtrlF | 8u;
                setFlowId(1u);
                sChat* t0 = sChat::getInstance();
                t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 117u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            } else {
                setFlowId(1u);
                sChat* t0 = sChat::getInstance();
                t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 117u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
            }
        } else {
            setFlowId(1u);
            sChat* t0 = sChat::getInstance();
            t0->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 117u), 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
        }
    }
}

void uGUIQuestBoard::enableGpComplete() {
    if (mIsGpComplete) {
        if (mList.mCursor.mpInstance != nullptr) {
            mList.mCursor.mpInstance->setVisible(false);
        }
        if (mList.mListCtrl.length() != 0) {
            u32 v0_0 = mList.mListCtrl.length();
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(i0_3)] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    cListItem* pItem = reinterpret_cast<cListItem*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(i0_3)]) + 8));
                    if (pItem == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        setSequenceId(pItem->mpInstAnimLv, 1u, true);
                        setSequenceId(pItem->mpInstAnimTitle, 1u, true);
                        v1_0 = mList.mListCtrl.length();
                    }
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->cancelInfo();
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIQuestInfo) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIQuestInfo) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                mpGUIQuestInfo->callbackChangeVisibleTrueToFalse();
            }
        }
        mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(true);
        mIsFocusGpComplete = true;
        mList.mListCtrl.setEnableKey(false);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
        }
        if (mpGpCompleteCtrl != nullptr) {
            mpGpCompleteCtrl->mCtrlF = mpGpCompleteCtrl->mCtrlF & 0xFFFFFFF7u;
        }
    }
}

void uGUIQuestBoard::adjustListCursor() {
    mList.mCursor.setVisible(false);
    for (u32 i = 0; i < mList.mListCtrl.length(); i++) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(i));
        if (pInfo != nullptr) {
            uGUIQuestBoardBase::cListItem* pItem = static_cast<uGUIQuestBoardBase::cListItem*>(pInfo->mpItem);
            setListSequence(pItem, pInfo->mpData, i);
        }
    }
    const u32 select = (mList.mListCtrl.getCtrl() != nullptr) ? static_cast<u32>(mList.mListCtrl.getCtrl()->getCurrentPos()) : 0u;
    mList.mListCtrl.setListPos(select, false);
    cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(select));
    if (pInfo != nullptr) {
        mList.mCursor.setPosTargetY(pInfo->mTopPos + mItemCursorOffset, false);
        if (mpGUIQuestInfo != nullptr) {
            nQuest::cGUIBoardData* pIndexData = getIndexData();
            const u32 schedule_id = (pIndexData != nullptr) ? pIndexData->getScheduleId() : nQuest::INVALID_SCHEDULE_ID;
            if (mpGUIQuestInfo->getIndexData().getScheduleId() != nQuest::SCHEDULE_ID(schedule_id)) {
                mpGUIQuestInfo->clearDetail();
            }
            setupDetail();
        }
        mList.mCursor.setVisible(true);
    }
}

void uGUIQuestBoard::setupInfo() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            cListItem* pItem = reinterpret_cast<cListItem*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 8));
            if (pItem != nullptr) {
                setSequenceId(pItem->mpInstAnimLv, 5u, true);
                setSequenceId(pItem->mpInstAnimTitle, 5u, true);
            }
            setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), false);
        }
    }
    if (mpGUIQuestInfo == nullptr) {
        return;
    }
    if (mpGUIQuestInfo->isCleared()) {
        setupDetail();
    }
    mpGUIQuestInfo->setFocus(true);
}

void uGUIQuestBoard::moveInput() {
    if (mFlowId == 5) {
        mMain.mClose.execute();
        mList.mListCtrl.executeCtrl();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpGpCompleteCtrl != nullptr) {
            mpGpCompleteCtrl->execute();
        }
        if (mpGUIQuestInfo != nullptr) {
            if ((mpGUIQuestInfo->getQuestInfoResult() - 1u) <= 1u) {
                switch (mpGUIQuestInfo->getQuestInfoResult()) {
                    case 1:
                    {
                        setFlowId(3u);
                        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), true);
                        break;
                    }
                    case 2:
                    {
                        setFlowId(2u);
                        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), true);
                        break;
                    }
                    default:
                    {
                        setInstanceVisible(static_cast<cGUIInstance*>(mMain.mpInstAnimWindowFrame), true);
                        break;
                    }
                }
            }
        }
    } else {
        if (mFlowId == 2) {
            mMain.mClose.execute();
            mList.mListCtrl.executeCtrl();
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
            }
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpGpCompleteCtrl != nullptr) {
                mpGpCompleteCtrl->execute();
            }
        }
    }
}

void uGUIQuestBoard::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        u32 inputevent = mList.mListCtrl.getInputEvent();
        if (inputevent == INPUTEVENT_SCROLLLIST_UP || inputevent == INPUTEVENT_SCROLLLIST_DOWN) {
            checkEnableFocusGpComplate(inputevent);
        }
        if (!mIsFocusGpComplete) {
            adjustListCursor();
        }
    } else {
        u32 inputevent = getInputEvent();
        switch (inputevent) {
        case INPUTEVENT_DECIDE:
            eventDecide();
            break;
        case INPUTEVENT_SHORTCUT:
            eventShortCut();
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_CLOSE:
            eventClose();
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        case INPUTEVENT_ADJUST_TAB:
            eventAdjustTab();
            break;
        case INPUTEVENT_GP_DECIDE:
            eventGpCompleteDecide();
            break;
        case INPUTEVENT_GP_NOT_SELECT:
            eventGpCompleteNotSelect();
            break;
        case INPUTEVENT_GP_UP:
        case INPUTEVENT_GP_DOWN:
            checkDisableFocusGpComplate(inputevent);
            break;
        default:
            break;
        }
    }
}

void uGUIQuestBoard::eventAdjustTab() {
    if (mFlowId != 2) {
        return;
    }
    if (mIsGpComplete) {
        if (mList.mCursor.mpInstance != nullptr) {
            mList.mCursor.mpInstance->setVisible(true);
        }
        mIsFocusGpComplete = false;
        mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
        mList.mListCtrl.setEnableKey(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpGpCompleteCtrl != nullptr) {
            mpGpCompleteCtrl->mCtrlF = mpGpCompleteCtrl->mCtrlF | 8u;
        }
    }
    if (mpTabCtrl != nullptr) {
        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
    } else {
        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
    }
    mList.mListCtrl.setListPos(0u, true);
    setFlowId(1u);
}

void uGUIQuestBoard::eventGpCompleteDecide() {
    if (mFlowId != 2) {
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->cancelInfo();
        }
        setFlowId(2u);
    }
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        if (!mIsFocusGpComplete) {
            enableGpComplete();
            u64 t0 = sItemManager::getInstance()->getGp();
            u32 t1 = mCompleteGp;
            uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
            if (t0 < t1) {
                if ((mpGpDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t3 = mpGpDialog;
                    t3->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t4 = mpGpDialog;
                    t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 115u), -1);
                    mpGpDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpGpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t5 = mpGpDialog;
                    t5->mMode = 1;
                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 116u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t6 = mpGpDialog;
                    t6->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpGpDialog->setDefaultChoicePos(0, -1);
                    mpGpDialog->setCancelChoicePos(1, -1);
                    sUnit* t7 = sUnit::getInstance();
                    t7->addBottom(static_cast<MOVE_LINE>(t7->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGpDialog), getUnitGroup());
                    mpGpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            } else {
                if ((mpConfirmDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t8 = mpConfirmDialog;
                    t8->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t9 = mpConfirmDialog;
                    t9->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 114u), -1);
                    mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t10 = mpConfirmDialog;
                    t10->mMode = 2;
                    t10->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t11 = mpConfirmDialog;
                    t11->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpConfirmDialog->setDefaultChoicePos(1, -1);
                    mpConfirmDialog->setCancelChoicePos(1, -1);
                    sUnit* t12 = sUnit::getInstance();
                    t12->addBottom(static_cast<MOVE_LINE>(t12->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpConfirmDialog), getUnitGroup());
                    mpConfirmDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            }
        } else {
            u64 t0 = sItemManager::getInstance()->getGp();
            u32 t1 = mCompleteGp;
            uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
            if (t0 < t1) {
                if ((mpGpDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t3 = mpGpDialog;
                    t3->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t4 = mpGpDialog;
                    t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 115u), -1);
                    mpGpDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpGpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t5 = mpGpDialog;
                    t5->mMode = 1;
                    t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 116u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t6 = mpGpDialog;
                    t6->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpGpDialog->setDefaultChoicePos(0, -1);
                    mpGpDialog->setCancelChoicePos(1, -1);
                    sUnit* t7 = sUnit::getInstance();
                    t7->addBottom(static_cast<MOVE_LINE>(t7->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGpDialog), getUnitGroup());
                    mpGpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            } else {
                if ((mpConfirmDialog = t2) != nullptr) {
                    t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    t2->mPointerPrioRange = 1;
                    t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                    uGUISystemMsg* t8 = mpConfirmDialog;
                    t8->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                    uGUISystemMsg* t9 = mpConfirmDialog;
                    t9->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 114u), -1);
                    mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                    mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                    uGUISystemMsg* t10 = mpConfirmDialog;
                    t10->mMode = 2;
                    t10->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t11 = mpConfirmDialog;
                    t11->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpConfirmDialog->setDefaultChoicePos(1, -1);
                    mpConfirmDialog->setCancelChoicePos(1, -1);
                    sUnit* t12 = sUnit::getInstance();
                    t12->addBottom(static_cast<MOVE_LINE>(t12->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpConfirmDialog), getUnitGroup());
                    mpConfirmDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                    setFlowId(6u);
                }
            }
        }
    } else {
        u64 t0 = sItemManager::getInstance()->getGp();
        u32 t1 = mCompleteGp;
        uGUISystemMsg* t2 = new (16u) uGUISystemMsg(0u, 0u, false);
        if (t0 < t1) {
            if ((mpGpDialog = t2) != nullptr) {
                t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t2->mPointerPrioRange = 1;
                t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                uGUISystemMsg* t3 = mpGpDialog;
                t3->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                uGUISystemMsg* t4 = mpGpDialog;
                t4->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 115u), -1);
                mpGpDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                mpGpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t5 = mpGpDialog;
                t5->mMode = 1;
                t5->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 116u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t6 = mpGpDialog;
                t6->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGpDialog->setDefaultChoicePos(0, -1);
                mpGpDialog->setCancelChoicePos(1, -1);
                sUnit* t7 = sUnit::getInstance();
                t7->addBottom(static_cast<MOVE_LINE>(t7->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGpDialog), getUnitGroup());
                mpGpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                setFlowId(6u);
            }
        } else {
            if ((mpConfirmDialog = t2) != nullptr) {
                t2->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                t2->mPointerPrioRange = 1;
                t2->setMsgAnalyzeWorkText(0u, static_cast<s32>(mCompleteGp), -1);
                uGUISystemMsg* t8 = mpConfirmDialog;
                t8->setMsgAnalyzeWorkText(1u, static_cast<s32>(static_cast<unsigned int>(sItemManager::getInstance()->getGp())), -1);
                uGUISystemMsg* t9 = mpConfirmDialog;
                t9->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDQuest, 114u), -1);
                mpConfirmDialog->setSE(nGUIExt::TRG_DECIDE, 4u, static_cast<rSoundRequest*>(nullptr));
                mpConfirmDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
                uGUISystemMsg* t10 = mpConfirmDialog;
                t10->mMode = 2;
                t10->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t11 = mpConfirmDialog;
                t11->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpConfirmDialog->setDefaultChoicePos(1, -1);
                mpConfirmDialog->setCancelChoicePos(1, -1);
                sUnit* t12 = sUnit::getInstance();
                t12->addBottom(static_cast<MOVE_LINE>(t12->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpConfirmDialog), getUnitGroup());
                mpConfirmDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
                setFlowId(6u);
            }
        }
    }
}

void uGUIQuestBoard::eventGpCompleteNotSelect() {
    if (mFlowId != 2) {
        if (mpGUIQuestInfo != nullptr) {
            mpGUIQuestInfo->cancelInfo();
        }
        setFlowId(2u);
    }
    if (mIsListEmpty) {
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDQuest, 113u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    } else {
        if (mList.mListCtrl.mInfoArray.mLength != 0) {
            if (!mIsFocusGpComplete) {
                enableGpComplete();
            }
        }
    }
}

void uGUIQuestBoard::checkDisableFocusGpComplate(u32 inputevent) {
    if (!mIsGpComplete) {
        return;
    }
    if (!mIsFocusGpComplete) {
        return;
    }
    if (inputevent == INPUTEVENT_GP_DOWN) {
        if (mList.mListCtrl.getCtrl() != nullptr) {
            mList.mListCtrl.getCtrl()->setCurrentPos(0, false);
        }
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(0));
        if (pInfo != nullptr) {
            mList.mCursor.setPosTargetY(pInfo->mTopPos + mItemCursorOffset, true);
        }
    } else {
        if (mList.mListCtrl.getCtrl() != nullptr) {
            mList.mListCtrl.getCtrl()->setCurrentPos(static_cast<s32>(mList.mListCtrl.getInfoNum()) - 1, false);
        }
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(mList.mListCtrl.getInfoNum() - 1));
        if (pInfo != nullptr) {
            mList.mCursor.setPosTargetY(pInfo->mTopPos + mItemCursorOffset, true);
        }
    }
    disableGpComplete();
    adjustListCursor();
}

bool uGUIQuestBoard::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        cControl* t0 = msg->pSender;
        if (t0 != nullptr) {
            nGUIExt::MSG_REASON t1 = msg->reason;
            if (static_cast<unsigned int>(t1 - 37) <= 1) {
                bool t2 = mIsFocusGpComplete;
                if (t2) {
                    bool t3 = mIsGpComplete;
                    if (t3) {
                        cGUIInstAnimation* t4 = mList.mCursor.mpInstance;
                        if (t4 != nullptr) {
                            t4->setVisible(true);
                            mIsFocusGpComplete = false;
                            mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
                            mList.mListCtrl.setEnableKey(true);
                            cControl* t8 = mpDecideCtrl;
                            if (t8 != nullptr) {
                                unsigned char t9 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t8) + 3132);
                                t8->mCtrlF = t8->mCtrlF & 0xFFFFFFF7u;
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            } else {
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            }
                            msg->changeSE = 1;
                            setInputEvent(69u);
                            return false;
                        } else {
                            mIsFocusGpComplete = false;
                            mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(false);
                            mList.mListCtrl.setEnableKey(true);
                            cControl* t8 = mpDecideCtrl;
                            if (t8 != nullptr) {
                                unsigned char t9 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t8) + 3132);
                                t8->mCtrlF = t8->mCtrlF & 0xFFFFFFF7u;
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            } else {
                                cControl* t10 = mpGpCompleteCtrl;
                                if (t10 != nullptr) {
                                    unsigned char t11 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t10) + 3132);
                                    t10->mCtrlF = t10->mCtrlF | 8u;
                                }
                            }
                            msg->changeSE = 1;
                            setInputEvent(69u);
                            return false;
                        }
                    } else {
                        msg->changeSE = 1;
                        setInputEvent(69u);
                        return false;
                    }
                } else {
                    s32 t12 = t0->getCurrentPos();
                    s32 t13 = t0->getOldPos();
                    u32 t14 = mFlowId;
                    if (t14 == 2) {
                        if (t1 == nGUIExt::MOUSE_LCLICK) {
                            if (t12 == t13) {
                                u32 t15 = mList.mListCtrl.mListPos;
                                u32 t16 = mList.mListCtrl.mInfoArray.mLength;
                                if (t15 < t16) {
                                    MtObject* * t17 = mList.mListCtrl.mInfoArray.mpArray;
                                    MtObject* t18 = t17[static_cast<int>(t15)];
                                    if (t18 != nullptr) {
                                        unsigned long t19 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t18) + 40);
                                        if (t19 != 0) {
                                            msg->changeSE = 4;
                                            setInputEvent(66u);
                                        } else {
                                            msg->changeSE = 20;
                                            setInputEvent(2u);
                                        }
                                        return false;
                                    } else {
                                        msg->changeSE = 20;
                                        setInputEvent(2u);
                                        return false;
                                    }
                                } else {
                                    msg->changeSE = 20;
                                    setInputEvent(2u);
                                    return false;
                                }
                            } else {
                                msg->changeSE = 1;
                                setInputEvent(69u);
                                return false;
                            }
                        } else {
                            msg->changeSE = 1;
                            setInputEvent(69u);
                            return false;
                        }
                    } else {
                        uGUIQuestInfo* t20 = mpGUIQuestInfo;
                        if (t20 != nullptr) {
                            t20->cancelInfo();
                        }
                        mList.mListCtrl.setListPos(false);
                        if (t12 != t13) {
                            setFlowId(2u);
                        }
                        msg->changeSE = 1;
                        setInputEvent(69u);
                        return false;
                    }
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

void uGUIQuestBoard::setupGpComplete() {
    mIsGpComplete = sQuestManagerExt::getInstance()->isGpCompleteLightQuest();
    mCompleteGp = sQuestManagerExt::getInstance()->getGpCompleteLightQuestGp();
    
    if (!mIsTutorialQuestClear) {
        mIsGpComplete = false;
    }
    if (mMode != nGUIExt::MODE_BOARD_QUEST) {
        mIsGpComplete = false;
    }
    
    if (!mIsGpComplete) {
        mMain.mButton.setVisible(false);
        return;
    }
    
    mMain.mButton.setVisible(true);
    if (mIsListEmpty) {
        mMain.mButton.setEnable(false);
    } else {
        mMain.mButton.setEnable(true);
    }
}

void uGUIQuestBoard::createList() {
    cListInfo* pItemInfo;
    mList.mListCtrl.clearInfo();
    clearItem();
    nQuest::GUIBoardDataArray index_list;
    index_list.setAutoDelete(false);
    const u32 tab = mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0;
    {
        nQuest::cGUIBoardData* pData;
        nQuest::GUIBoardDataArray temp_list;
        temp_list.setAutoDelete(false);
        sQuestManagerExt::getInstance()->getBoardDataList(temp_list);
        for (u32 i = 0; i < temp_list.length(); i++) {
            pData = temp_list[i];
            if (pData != nullptr) {
                const bool isOrder = pData->isOrder();
                const bool isAll = tab == 0;
                const bool isEnableType = isAll || checkQuestType(pData->getScheduleId(), tab);
                if (isEnableType && !isOrder) {
                    index_list.add(pData);
                } else {
                    delete pData;
                }
            }
        }
    }
    struct stSort {
        static bool sort(const nQuest::cGUIBoardData* pA, const nQuest::cGUIBoardData* pB, u32 param) {
            if (pA->getBaseLevel() == pB->getBaseLevel()) {
                if (pA->isClanQuest() && pB->isClanQuest()) {
                    if (pA->getClanPoint() == pB->getClanPoint()) {
                        return pA->getScheduleId().toU32() > pB->getScheduleId().toU32();
                    } else {
                        return pA->getClanPointOrigin() > pB->getClanPointOrigin();
                    }
                } else {
                    return pA->getScheduleId().toU32() > pB->getScheduleId().toU32();
                }
            }
            return pA->getBaseLevel() > pB->getBaseLevel();
        }
    };
    index_list.sort(stSort::sort, 0);
    s32 top_pos = 0;
    for (u32 i = 0; i < index_list.length(); i++) {
        pItemInfo = new (16u) cListInfo;
        pItemInfo->mTopPos = static_cast<f32>(top_pos);
        top_pos += mVar.param_spacing;
        pItemInfo->mBottomPos = static_cast<f32>(top_pos);
        pItemInfo->mpData = index_list[i];
        pItemInfo->mItemType = 1;
        mList.mListCtrl.addInfo(pItemInfo);
    }
    const f32 disp_range = cGUIUtility::getSize(mList.mpObjPolyMaskCenter).y;
    const f32 visible_top = -cGUIUtility::getSize(mList.mpObjPolyMaskTop).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(mList.mpObjPolyMaskBottom).y;
    const s32 list_pos = mList.mListCtrl.getListPos();
    mList.mListCtrl.setupList(disp_range, disp_range, visible_top, visible_bottom, list_pos, 0.0f, true);
    mList.mListCtrl.setMsgEventFunc(&uGUIQuestBoard::evCtrlScrl);
    if (mList.mListCtrl.getInfoNum() != 0) {
        setObjectMessage(mMain.mpObjMsgNothing, "", 0, false);
    } else {
        setObjectMessage(mMain.mpObjMsgNothing, getQuestMsg(51), 0, false);
    }
    setObjectMessage(mMain.mpObjMsgOrder, getQuestMsg(14), 0, false);
    setupQuestOrderNum();
}

void uGUIQuestBoard::setupDetail() {
    nQuest::cGUIBoardData* pData = getIndexData();
    if (pData != nullptr) {
        mpGUIQuestInfo->setIndexData(pData->getScheduleId());
        mpGUIQuestInfo->setDraw(true);
    
        if (mMode == nGUIExt::MODE_CLAN_MISSION) {
            mpGUIQuestInfo->setMode(nGUIExt::MODE_CLAN_MISSION);
        } else {
            mpGUIQuestInfo->setMode(nGUIExt::MODE_BOARD_QUEST);
        }
    }
}

const MtDTI& uGUIQuestBoard::getDTI() const {
    return uGUIQuestBoard::DTI;
}

void uGUIQuestBoard::setInfoFlow() {
    setFlowId(5u);
}

uGUIQuestBoard::cListInfo::~cListInfo() {
    if (mpData == nullptr) {
        return;
    }
    delete mpData;
    mpData = nullptr;
}

const MtDTI& uGUIQuestBoard::cListInfo::getDTI() const {
    return uGUIQuestBoard::cListInfo::DTI;
}

template MtTypedArray<nQuest::cGUIBoardData>::~MtTypedArray();

