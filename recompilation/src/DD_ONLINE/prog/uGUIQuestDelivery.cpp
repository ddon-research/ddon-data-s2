// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nQuest.h"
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

const MtDTI& uGUIQuestDelivery::getDTI() const {
    return uGUIQuestDelivery::DTI;
}

__attribute__((noinline)) uGUIQuestDelivery::~uGUIQuestDelivery() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIQuestDelivery::setup() {
    DDON_STUB("uGUIQuestDelivery::setup")
    /* stub */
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

void uGUIQuestDelivery::updateExit() {
    end();
}

__attribute__((weak)) void uGUIQuestDelivery::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIQuestDelivery::setFlowId")
    /* stub */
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

__attribute__((weak)) void uGUIQuestDelivery::updateListInit() {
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

__attribute__((weak)) void uGUIQuestDelivery::createList() {
    DDON_STUB("uGUIQuestDelivery::createList")
    /* stub */
}

void uGUIQuestDelivery::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIQuestDelivery::adjustListCursor() {
    DDON_STUB("uGUIQuestDelivery::adjustListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::initDelivery() {
    DDON_STUB("uGUIQuestDelivery::initDelivery")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::setupDelivery() {
    DDON_STUB("uGUIQuestDelivery::setupDelivery")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::updateDelivery() {
    DDON_STUB("uGUIQuestDelivery::updateDelivery")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::decideDelivery() {
    DDON_STUB("uGUIQuestDelivery::decideDelivery")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::updateDeliveryWait() {
    DDON_STUB("uGUIQuestDelivery::updateDeliveryWait")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::setupDeliveryComplete() {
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

__attribute__((weak)) u32 uGUIQuestDelivery::getDeliveryNum(u32 itemId) {
    DDON_STUB("uGUIQuestDelivery::getDeliveryNum")
    return {};
}

__attribute__((weak)) void uGUIQuestDelivery::eventDecide() {
    DDON_STUB("uGUIQuestDelivery::eventDecide")
    /* stub */
}

__attribute__((weak)) void uGUIQuestDelivery::eventCancel() {
    DDON_STUB("uGUIQuestDelivery::eventCancel")
    /* stub */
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

u32 uGUIQuestDelivery::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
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

inline uGUIQuestDelivery::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::MyDTI uGUIQuestDelivery::DTI("uGUIQuestDelivery", &::uGUIBase::DTI, 7456ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIQuestDelivery::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery;
}

const MtDTI& uGUIQuestDelivery::cListItem::getDTI() const {
    return uGUIQuestDelivery::cListItem::DTI;
}

inline uGUIQuestDelivery::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::cListItem::MyDTI uGUIQuestDelivery::cListItem::DTI("uGUIQuestDelivery::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUIQuestDelivery::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cListItem;
}

const MtDTI& uGUIQuestDelivery::cDeliveryItem::getDTI() const {
    return uGUIQuestDelivery::cDeliveryItem::DTI;
}

uGUIQuestDelivery::cDeliveryItem::~cDeliveryItem() {
    // Approximate from the ELF
}

inline uGUIQuestDelivery::cDeliveryItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::cDeliveryItem::MyDTI uGUIQuestDelivery::cDeliveryItem::DTI("uGUIQuestDelivery::cDeliveryItem", &::cUIObject::DTI, 24ul, 0u, 0u);

MtObject* uGUIQuestDelivery::cDeliveryItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cDeliveryItem;
}

const MtDTI& uGUIQuestDelivery::cListInfo::getDTI() const {
    return uGUIQuestDelivery::cListInfo::DTI;
}

uGUIQuestDelivery::cListInfo::~cListInfo() {
    if (mpData == nullptr) {
        return;
    }
    delete mpData;
    mpData = nullptr;
}

inline uGUIQuestDelivery::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestDelivery::cListInfo::MyDTI uGUIQuestDelivery::cListInfo::DTI("uGUIQuestDelivery::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIQuestDelivery::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIQuestDelivery::cListInfo::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<uGUIQuestDelivery::cDeliveryItem>::~MtTypedArray();

