// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestDelivery.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIGiveAndTake.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIQuestDelivery::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery;
}

MtObject* uGUIQuestDelivery::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cListItem;
}

MtObject* uGUIQuestDelivery::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cListInfo;
}

MtObject* uGUIQuestDelivery::cDeliveryItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cDeliveryItem;
}

uGUIQuestDelivery::uGUIQuestDelivery() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDDeliveryRes(nullptr), mpGMDQuestRes(nullptr), mMode(MODE_NONE), mFlowId(FLOW_NONE), mpIndexData(nullptr), mpCtrlDecide(nullptr), mpCtrlCancel(nullptr), mpGUISystemMsg(nullptr), mpGUIGiveAndTake(nullptr), mIsInitTitle(false) {
    mTempGiveList.setAutoDelete(true);
    mDeliveryList.setAutoDelete(true);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestDelivery"), 0u, true);
}

uGUIQuestDelivery::~uGUIQuestDelivery() {
    if (mpGMDDeliveryRes != nullptr) {
        mpGMDDeliveryRes->release();
        mpGMDDeliveryRes = nullptr;
    }
    if (mpGMDQuestRes != nullptr) {
        mpGMDQuestRes->release();
        mpGMDQuestRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestDelivery::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mMode", &mMode, 0u, 0u);
}

bool uGUIQuestDelivery::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DELIVERY_GUI"), 129u, 1436273720l))) == nullptr)) {
        return false;
    }
    if ((mpGMDDeliveryRes == nullptr) && ((mpGMDDeliveryRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DELIVERY_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGMDQuestRes == nullptr) && ((mpGMDQuestRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQuestDelivery::kill() {
    if (mIsInitTitle) {
        static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
        mIsInitTitle = false;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIGiveAndTake != nullptr) {
        mpGUIGiveAndTake->kill();
        mpGUIGiveAndTake = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestDelivery::move() {
    this->uGUIBase::move();
}

void uGUIQuestDelivery::updatePtr() {
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIGiveAndTake == nullptr) {
        return;
    }
    if (mpGUIGiveAndTake->isEnable()) {
        return;
    }
    mpGUIGiveAndTake = nullptr;
}

__attribute__((weak)) void uGUIQuestDelivery::setup() {
    DDON_STUB("uGUIQuestDelivery::setup")
    /* stub */
}

void uGUIQuestDelivery::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    if (pInfo->mpData == nullptr) {
        return;
    }
    if (pInfo->mpData->isPreWaitDeliver()) {
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        setSequenceId(pItem->mpInstAnim, 7u, true);
        cGUIObjMessage* t0 = pItem->mpObjMsgTitle;
        setObjectMessage(static_cast<cGUIObject*>(t0), pInfo->mpData->getQuestName(), 0u, false);
    } else {
        if (mQuest.mListCtrl.mListPos != index) {
            cListItem* pItem = static_cast<cListItem*>(pItemBase);
            setSequenceId(pItem->mpInstAnim, 1u, true);
            cGUIObjMessage* t0 = pItem->mpObjMsgTitle;
            setObjectMessage(static_cast<cGUIObject*>(t0), pInfo->mpData->getQuestName(), 0u, false);
        } else {
            cListItem* pItem = static_cast<cListItem*>(pItemBase);
            setSequenceId(pItem->mpInstAnim, 4u, true);
            cGUIObjMessage* t0 = pItem->mpObjMsgTitle;
            setObjectMessage(static_cast<cGUIObject*>(t0), pInfo->mpData->getQuestName(), 0u, false);
        }
    }
}

void uGUIQuestDelivery::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTitle), "", 0u, false);
}

u32 uGUIQuestDelivery::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUIQuestDelivery::evCtrlDecide(cControl::Message* msg) {
    if ((mpIndexData != nullptr) && !mpIndexData->isPreWaitDeliver()) {
        if (msg != nullptr) {
            msg->changeSE = 34;
        }
        setInputEvent(66u);
        return 1;
    }
    if (msg != nullptr) {
        msg->changeSE = 20;
    }
    setInputEvent(2u);
    return 0;
}

void uGUIQuestDelivery::updateInit() {
    if (mpGUIGiveAndTake != nullptr) {
        if (mpGUIGiveAndTake->isAttachedResource()) {
            if (mMode == 2) {
                setFlowId(3u);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestDelivery::updateMove);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
            } else {
                if (mMode == 1) {
                    setFlowId(1u);
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestDelivery::updateMove);
                }
            }
        }
    } else {
        if (mMode == 2) {
            setFlowId(3u);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestDelivery::updateMove);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
        } else {
            if (mMode == 1) {
                setFlowId(1u);
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestDelivery::updateMove);
            }
        }
    }
}

void uGUIQuestDelivery::setFlowId(u32 flow_id) {
    const u32 flow_old = mFlowId;
    mFlowId = flow_id;
    if (mpCtrlDecide != nullptr) {
        mpCtrlDecide->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCtrlCancel != nullptr) {
        mpCtrlCancel->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mQuest.mListCtrl.setEnableKey(false);
    mQuest.mListCtrl.setAutoDispCursorPointer(false);
    switch (mFlowId) {
    case FLOW_LIST_INIT:
        if (mpCtrlCancel != nullptr) {
            mpCtrlCancel->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        initList();
        break;
    case FLOW_LIST:
        setDraw(true);
        if (mpCtrlDecide != nullptr) {
            mpCtrlDecide->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCtrlCancel != nullptr) {
            mpCtrlCancel->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (flow_old != FLOW_LIST_INIT) {
            initList();
        }
        adjustListCursor();
        break;
    case FLOW_DELIVERY:
        setDraw(true);
        initDelivery();
        setupDelivery();
        break;
    case FLOW_DELIVERY_COMPLETE:
        setupDeliveryComplete();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUIQuestDelivery::updateExit);
        break;
    }
    setupWindowActive();
}

void uGUIQuestDelivery::updateMove() {
    switch (mFlowId - 1u) {
        case 0:
        {
            updateListInit();
            mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
            break;
        }
        case 2:
        {
            updateDelivery();
            mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
            break;
        }
        case 3:
        {
            updateDeliveryWait();
            mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
            break;
        }
        case 4:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                    mpGUISystemMsg->mEndType = 0;
                    mpGUISystemMsg->end();
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    setFlowId(6u);
                    mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
                } else {
                    mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
                }
            } else {
                mpGUISystemMsg = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                setFlowId(6u);
                mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
            }
            break;
        }
        default:
        {
            mQuest.mClose.uGUIBase::cReferenceUICloseBtn::update();
            break;
        }
    }
    mQuest.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
    mItem.mList[0].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mItem.mList[1].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mItem.mList[2].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mItem.mList[3].mIcon.uGUIBase::cReferenceUIIconItem::update();
    mItem.mList[4].mIcon.uGUIBase::cReferenceUIIconItem::update();
}

void uGUIQuestDelivery::updateListInit() {
    if (!sQuestManagerExt::getInstance()->isUpdateIndexListForOrder()) {
        createList();
        if (sQuestManagerExt::getInstance()->isEnableDeliveryLightQuest()) {
            if (mQuest.mListCtrl.mInfoArray.mLength != 0) {
                if (!mIsInitTitle) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->createShopTitle(sGUIExt::SHOPTITLE_TYPE::DELIVERY, sGUIExt::SHOPTITLE_TYPE::NODISP);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 9u);
                    mIsInitTitle = true;
                }
                setFlowId(2u);
            } else {
                sGUI* t1 = sGUI::getInstance();
                static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGMDDeliveryRes, 4u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                setFlowId(6u);
            }
        } else {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 423u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            setFlowId(6u);
        }
    }
}

void uGUIQuestDelivery::updateDelivery() {
    if (mpGUIGiveAndTake == nullptr) {
        return;
    }
    bool isChange = false;
    const MtTypedArray<uGUIGiveAndTake::cItemGiveList>& give_list = mpGUIGiveAndTake->mItemGiveList;
    if (mTempGiveList.length() == give_list.length()) {
        for (u32 i = 0; i < mTempGiveList.length(); i++) {
            if (mTempGiveList[i]->mItemNum != give_list[i]->mItemNum || mTempGiveList[i]->mItemUID != give_list[i]->mItemUID) {
                isChange = true;
                break;
            }
        }
    } else {
        isChange = true;
    }
    if (isChange) {
        setupDelivery();
        uGUIGiveAndTake::cItemGiveList* pGive;
        mTempGiveList.deleteAll(true);
        for (u32 i = 0; i < give_list.length(); i++) {
            pGive = new (16u) uGUIGiveAndTake::cItemGiveList();
            pGive->mItemNum = give_list[i]->mItemNum;
            pGive->mItemUID = give_list[i]->mItemUID;
            mTempGiveList.add(pGive);
        }
    }
}

void uGUIQuestDelivery::updateDeliveryWait() {
    if (sQuestManagerExt::getInstance()->isReqDeliverItem()) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[cNetGameServer::COM_DELIVER_ITEM] == sNetworkExt::NET_STAT_SUCCESS) {
        for (u32 i = 0; i < mDeliveryList.length(); i++) {
            cDeliveryItem* pItem = mDeliveryList[i];
            if (pItem != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(6), 0, pItem->mItemName, nullptr, 0, pItem->mItemNum, true);
            }
        }
    }
    mDeliveryList.deleteAll(true);
    bool isComplete = false;
    const bool isCompCheck = (mMode == MODE_BOX) || !sGame::getInstance()->isParty() || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader();
    if (isCompCheck && mpIndexData != nullptr) {
        isComplete = mpIndexData->checkComplete();
    }
    if (isComplete) {
        setFlowId(FLOW_DELIVERY_COMPLETE);
    } else if (mMode == MODE_BOX) {
        setFlowId(FLOW_LIST_INIT);
    } else {
        setFlowId(FLOW_END);
    }
}

void uGUIQuestDelivery::updateExit() {
    end();
}

void uGUIQuestDelivery::moveInput() {
    if (mFlowId != 3) {
        if (mFlowId == 2) {
            mQuest.mClose.execute();
            mQuest.mListCtrl.executeCtrl();
            if (mpCtrlDecide != nullptr) {
                mpCtrlDecide->execute();
            }
            if (mpCtrlCancel != nullptr) {
                mpCtrlCancel->execute();
            }
        } else {
            if (mFlowId == 1) {
                if (mpCtrlCancel != nullptr) {
                    mpCtrlCancel->execute();
                }
            }
        }
    } else {
        if (mpGUIGiveAndTake != nullptr) {
            if (mpGUIGiveAndTake->mResult == RESULT_EXIT) {
                if (mpGUIGiveAndTake->mEndParam == 3) {
                    setInputEvent(66u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 151u);
                } else {
                    setInputEvent(67u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                }
            }
        } else {
            setInputEvent(67u);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
        }
    }
}

bool uGUIQuestDelivery::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            mQuest.mListCtrl.setListPos(false);
            adjustListCursor();
            if (mpIndexData != nullptr) {
                if (mpIndexData->isPreWaitDeliver()) {
                    msg->changeSE = 20;
                    setInputEvent(2u);
                } else {
                    msg->changeSE = 34;
                    setInputEvent(66u);
                }
            } else {
                msg->changeSE = 20;
                setInputEvent(2u);
            }
            return false;
        }
    }
    return true;
}

void uGUIQuestDelivery::adjustListCursor() {
    mQuest.mListCtrl.setEnableKey(true);
    mQuest.mListCtrl.setAutoDispCursorPointer(true, 10);
    
    mpIndexData = nullptr;
    
    const u32 select = mQuest.mListCtrl.getCtrl() ? mQuest.mListCtrl.getCtrl()->getCurrentPos() : 0;
    
    mQuest.mListCtrl.setListPos(select, false);
    
    for (u32 i = 0; i < mQuest.mListCtrl.length(); i++) {
        cListInfo* pInfo = getListInfo(i);
        if (pInfo != nullptr) {
            setupListSequence(pInfo->mpItem, pInfo->mpData, i);
            if (select == i) {
                mpIndexData = pInfo->mpData;
            }
        }
    }
    
    setupDelivery();
}

void uGUIQuestDelivery::moveEvent() {
    if (mQuest.mListCtrl.moveEvent()) {
        adjustListCursor();
        if (mQuest.mListCtrl.getInputEvent() == 14) {
            eventDecide();
        }
    } else {
        if (getInputEvent() == 67) {
            eventCancel();
        } else {
            if (getInputEvent() == 66) {
                eventDecide();
            }
        }
    }
}

void uGUIQuestDelivery::eventDecide() {
    switch (mFlowId) {
    case FLOW_LIST:
        decideList();
        break;
    case FLOW_DELIVERY:
        decideDelivery();
        if (mpGUIGiveAndTake != nullptr) {
            mpGUIGiveAndTake->resetItemInfo();
            mpGUIGiveAndTake->setSleep(true);
        }
        mTempGiveList.deleteAll(true);
        setFlowId(FLOW_DELIVERY_WAIT);
        break;
    }
}

void uGUIQuestDelivery::eventCancel() {
    switch (mFlowId) {
        case 1:
        case 2:
            setFlowId(6u);
            break;
        case 3:
        {
            if (mpGUIGiveAndTake != nullptr) {
                mpGUIGiveAndTake->resetItemInfo();
                mpGUIGiveAndTake->setSleep(true);
            }
            mTempGiveList.deleteAll(true);
            bool isComplete = false;
            const bool isCompCheck = (mMode == 1 || !sGame::getInstance()->isParty() || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader());
            if (isCompCheck && mpIndexData != nullptr) {
                isComplete = mpIndexData->checkComplete();
            }
            if (isComplete) {
                setFlowId(5u);
            } else {
                if (mMode == 1) {
                    setFlowId(2u);
                } else {
                    setFlowId(6u);
                }
            }
            break;
        }
        default:
            break;
    }
}

void uGUIQuestDelivery::decideDelivery() {
    if (mpGUIGiveAndTake == nullptr) {
        return;
    }
    const MtTypedArray<uGUIGiveAndTake::cItemGiveList>& give_list = mpGUIGiveAndTake->getItemGiveList();
    const u32 give_list_num = give_list.length();
    mDeliveryList.deleteAll(true);
    if (give_list_num == 0) {
        return;
    }
    if (mpIndexData == nullptr) {
        return;
    }
    const nQuest::cQuestDeliverRequestInfo* pReqInfo = sQuestManagerExt::getInstance()->getQuestDeliverRequestInfo(mpIndexData->getScheduleId());
    if (pReqInfo == nullptr) {
        return;
    }
    ItemUIDListVec uid_list;
    uid_list.setAutoDelete(true);
    mTempStr = "";
    for (u32 i = 0; i < give_list_num; i++) {
        const uGUIGiveAndTake::cItemGiveList* pGive = give_list[i];
        if (pGive != nullptr) {
            CDataItemUIDList* pNode = new (16u) CDataItemUIDList();
            pNode->m_wstrUID = pGive->mItemUID;
            pNode->m_unNum = pGive->mItemNum;
            uid_list.add(pNode);
            MtString name;
            bool isFind = false;
            cGUIUtility::makeItemName(name, cGUIUtility::getItemParamFromUID(pGive->mItemUID, sItemManager::STORAGE_FILLTER_TYPE_ALL));
            for (u32 i = 0; i < mDeliveryList.length(); i++) {
                cDeliveryItem* pItem = mDeliveryList[i];
                if (pItem != nullptr && pItem->mItemName.compare(name) == 0) {
                    pItem->mItemNum += pGive->mItemNum;
                    isFind = true;
                    break;
                }
            }
            if (!isFind) {
                mDeliveryList.add(new (16u) cDeliveryItem(name, pGive->mItemNum));
            }
        }
    }
    if (uid_list.length() != 0) {
        sQuestManagerExt::getInstance()->deliverItem(mpIndexData->getScheduleId(), uid_list);
    }
    uid_list.deleteAll(true);
}

void uGUIQuestDelivery::initList() {
    setPlayingFlow(getFlow(3u), true);
    play(0.0f);
    cGUIObjMessage* t0 = mQuest.mpObjMsgTitle;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDDeliveryRes, 0u), 0u, false);
    cGUIObjMessage* t1 = mQuest.mpObjMsgSubTitle;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDDeliveryRes, 1u), 0u, false);
    cGUIObjMessage* t2 = mItem.mpObjMsgListTitle;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDDeliveryRes, 2u), 0u, false);
    setInstanceVisible(static_cast<cGUIInstance*>(mItem.mpInstNull), false);
    mQuest.mGuide.setVisible(true);
}

void uGUIQuestDelivery::initDelivery() {
    bool isEnable = false;
    if (mpIndexData != nullptr) {
        setObjectMessage(mTitle.mpObjMsgName, mpIndexData->getQuestName(), 0, false);
        setObjectMessage(mItem.mpObjMsgQuestName, mpIndexData->getQuestName(), 0, false);
        if (mpGUIGiveAndTake != nullptr) {
            mpGUIGiveAndTake->resetItemInfo();
            const nQuest::cQuestDeliverRequestInfo* pReqInfo = sQuestManagerExt::getInstance()->getQuestDeliverRequestInfo(mpIndexData->getScheduleId());
            if (pReqInfo != nullptr) {
                const MtTypedArray<nQuest::cDeliverRequestItemInfo>& list = pReqInfo->mItemList;
                for (u32 i = 0; i < list.length(); i++) {
                    nQuest::cDeliverRequestItemInfo* pInfo = list[i];
                    if (pInfo == nullptr) {
                        continue;
                    }
                    const u32 delivery_num = getDeliveryNum(pInfo->mItemId);
                    const u32 need_num = pInfo->mNeedItemNum > delivery_num ? pInfo->mNeedItemNum - delivery_num : 0;
                    if (need_num == 0) {
                        continue;
                    }
                    mpGUIGiveAndTake->addItemInfo(list[i]->mItemId, need_num);
                }
            }
            mTempGiveList.deleteAll(-1);
            mpGUIGiveAndTake->setSleep(false);
            isEnable = true;
        }
    }
    if (isEnable) {
        setPlayingFlow(getFlow(9), true);
        play(0.0f);
    } else {
        setFlowId(FLOW_LIST);
    }
    mQuest.mGuide.setVisible(false);
}

__attribute__((weak)) void uGUIQuestDelivery::setupDelivery() {
    DDON_STUB("uGUIQuestDelivery::setupDelivery")
    /* stub */
}

void uGUIQuestDelivery::setupDeliveryComplete() {
    if (mpIndexData != nullptr) {
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->kill();
            mpGUISystemMsg = nullptr;
        }
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpGUISystemMsg = t0;
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(t0) + 0x1d64) = uGUISystemMsg::MODE_DEFAULT;
        t0->mMsgAnalyzeAutoClear = false;
        t0->setMsgAnalyzerWork(0u, mpIndexData->getQuestName());
        mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDDeliveryRes, 7u), -1);
        uGUISystemMsg* t2 = mpGUISystemMsg;
        *reinterpret_cast<u32*>(reinterpret_cast<char*>(t2) + 0x1da4) = mBasePointerPrio - mPointerPrioRange;
        sUnit* t1 = sUnit::getInstance();
        t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
        uGUISystemMsg* t3 = mpGUISystemMsg;
        t3->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
    }
}

void uGUIQuestDelivery::createList() {
    uGUIBase::cScrollList& list_ctrl = mQuest.mListCtrl;
    
    list_ctrl.clear();
    list_ctrl.clearInfo();
    
    mpIndexData = nullptr;
    
    nQuest::GUIDeliveryDataArraay list;
    list.setAutoDelete(false);
    
    sQuestManagerExt::getInstance()->getWaitDeliverQuestDeliveryDataList(nQuest::QUEST_TYPE_LIGHT, list);
    sQuestManagerExt::getInstance()->getWaitDeliverQuestDeliveryDataList(nQuest::QUEST_TYPE_TIME_LIMITED, list);
    
    for (u32 i = 0; i < list.length(); i++) {
        cListInfo* pInfo = new (16u) cListInfo();
        pInfo->mpData = list[i];
    
        pInfo->mTopPos = static_cast<f32>(mVar.param_list * list_ctrl.mInfoArray.length());
        pInfo->mBottomPos = pInfo->mTopPos + mVar.param_list;
    
        list_ctrl.addInfo(pInfo);
    }
    
    list_ctrl.setupList(mQuest.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
    list_ctrl.setMsgEventFunc(&uGUIQuestDelivery::evCtrlScrl);
}

u32 uGUIQuestDelivery::getDeliveryNum(u32 itemId) {
    u32 num = 0;
    const MtTypedArray<nQuest::cDeliveredItemInfo::cDeliverCharacterInfo>* pSetList = getSetData(itemId);
    const nQuest::cDeliveredItemInfo::cDeliverCharacterInfo* pInfo = nullptr;
    if (pSetList != nullptr) {
        for (u32 i = 0; i < pSetList->length(); i++) {
            pInfo = pSetList->at(i);
            if (pInfo != nullptr) {
                num += pInfo->mItemNum;
            }
        }
    }
    return num;
}

const MtDTI& uGUIQuestDelivery::getDTI() const {
    return uGUIQuestDelivery::DTI;
}

const MtDTI& uGUIQuestDelivery::cDeliveryItem::getDTI() const {
    return uGUIQuestDelivery::cDeliveryItem::DTI;
}

uGUIQuestDelivery::cListInfo::~cListInfo() {
    if (mpData == nullptr) {
        return;
    }
    delete mpData;
    mpData = nullptr;
}

const MtDTI& uGUIQuestDelivery::cListInfo::getDTI() const {
    return uGUIQuestDelivery::cListInfo::DTI;
}

const MtDTI& uGUIQuestDelivery::cListItem::getDTI() const {
    return uGUIQuestDelivery::cListItem::DTI;
}

inline uGUIQuestDelivery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::MyDTI uGUIQuestDelivery::DTI("uGUIQuestDelivery", &::uGUIBase::DTI, 7456ul, 0u, 0u);

inline uGUIQuestDelivery::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::cListItem::MyDTI uGUIQuestDelivery::cListItem::DTI("uGUIQuestDelivery::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUIQuestDelivery::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::cListInfo::MyDTI uGUIQuestDelivery::cListInfo::DTI("uGUIQuestDelivery::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUIQuestDelivery::cDeliveryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::cDeliveryItem::MyDTI uGUIQuestDelivery::cDeliveryItem::DTI("uGUIQuestDelivery::cDeliveryItem", &::cUIObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<uGUIQuestDelivery::cDeliveryItem>::~MtTypedArray();

