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

const MtDTI& uGUIQuestDelivery::getDTI() const {
    return uGUIQuestDelivery::DTI;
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

__attribute__((weak)) void uGUIQuestDelivery::createList() {
    DDON_STUB("uGUIQuestDelivery::createList")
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

__attribute__((weak)) void uGUIQuestDelivery::decideDelivery() {
    DDON_STUB("uGUIQuestDelivery::decideDelivery")
    /* stub */
}

void uGUIQuestDelivery::updateDeliveryWait() {
    // Approximate from the ELF
    u32 v2_0;
    if (!sQuestManagerExt::getInstance()->isReqDeliverItem()) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            return;
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[158] != sNetworkExt::NET_STAT_SUCCESS) {
                v2_0 = mDeliveryList.mLength;
            } else {
                if (mDeliveryList.mLength != 0) {
                    u32 v0_0 = mDeliveryList.mLength;
                    unsigned int i0_3 = 0;
                    u32 v1_0;
                    for (;;) {
                        MtObject* t0 = mDeliveryList.getBuffer()[static_cast<int>(i0_3)];
                        if (t0 == nullptr) {
                            v1_0 = v0_0;
                        } else {
                            sGUI* t1 = sGUI::getInstance();
                            MT_CTSTR t2 = static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGMDDeliveryRes, 6u);
                            cDeliveryItem* pItem = static_cast<cDeliveryItem*>(t0);
                            u32 t3 = pItem->mItemNum;
                            static_cast<sGUIExt*>(t1)->requestAnnounce(t2, 0u, static_cast<cDeliveryItem*>(t0)->mItemName.ptr(), static_cast<MT_CTSTR>(nullptr), 0u, t3, true);
                            v1_0 = mDeliveryList.mLength;
                        }
                        if ((i0_3 + 1u) < v1_0) {
                            v0_0 = v1_0;
                            i0_3 += 1u;
                        } else {
                            v2_0 = v1_0;
                            break;
                        }
                    }
                } else {
                    if (mDeliveryList.mpArray != nullptr) {
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliveryList.mpArray));
                    }
                    mDeliveryList.mpArray = nullptr;
                    mDeliveryList.mBufsiz = 0;
                    mDeliveryList.mLength = 0;
                    if (mMode != 1) {
                        sGame* t4 = sGame::getInstance();
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(reinterpret_cast<char*>(t4) + t4->getSelfMemberIndex()) + 216)) != 0) {
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                                if (mpIndexData != nullptr) {
                                    if (mpIndexData->checkComplete()) {
                                        setFlowId(5u);
                                    } else {
                                        if (mMode == 1) {
                                            setFlowId(1u);
                                        } else {
                                            setFlowId(6u);
                                        }
                                    }
                                } else {
                                    if (mMode == 1) {
                                        setFlowId(1u);
                                    } else {
                                        setFlowId(6u);
                                    }
                                }
                            } else {
                                if (mMode == 1) {
                                    setFlowId(1u);
                                } else {
                                    setFlowId(6u);
                                }
                            }
                        } else {
                            if (mpIndexData != nullptr) {
                                if (mpIndexData->checkComplete()) {
                                    setFlowId(5u);
                                } else {
                                    if (mMode == 1) {
                                        setFlowId(1u);
                                    } else {
                                        setFlowId(6u);
                                    }
                                }
                            } else {
                                if (mMode == 1) {
                                    setFlowId(1u);
                                } else {
                                    setFlowId(6u);
                                }
                            }
                        }
                    } else {
                        if (mpIndexData != nullptr) {
                            if (mpIndexData->checkComplete()) {
                                setFlowId(5u);
                            } else {
                                if (mMode == 1) {
                                    setFlowId(1u);
                                } else {
                                    setFlowId(6u);
                                }
                            }
                        } else {
                            if (mMode == 1) {
                                setFlowId(1u);
                            } else {
                                setFlowId(6u);
                            }
                        }
                    }
                    return;
                }
            }
        }
    } else {
        return;
    }
    u32 v3_0;
    unsigned int i3_3;
    if (v2_0 != 0) {
        v3_0 = v2_0;
        i3_3 = 0;
    } else {
        if (mDeliveryList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliveryList.mpArray));
        }
        mDeliveryList.mpArray = nullptr;
        mDeliveryList.mBufsiz = 0;
        mDeliveryList.mLength = 0;
        if (mMode != 1) {
            sGame* t4 = sGame::getInstance();
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(reinterpret_cast<char*>(t4) + t4->getSelfMemberIndex()) + 216)) != 0) {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                    if (mpIndexData != nullptr) {
                        if (mpIndexData->checkComplete()) {
                            setFlowId(5u);
                        } else {
                            if (mMode == 1) {
                                setFlowId(1u);
                            } else {
                                setFlowId(6u);
                            }
                        }
                    } else {
                        if (mMode == 1) {
                            setFlowId(1u);
                        } else {
                            setFlowId(6u);
                        }
                    }
                } else {
                    if (mMode == 1) {
                        setFlowId(1u);
                    } else {
                        setFlowId(6u);
                    }
                }
            } else {
                if (mpIndexData != nullptr) {
                    if (mpIndexData->checkComplete()) {
                        setFlowId(5u);
                    } else {
                        if (mMode == 1) {
                            setFlowId(1u);
                        } else {
                            setFlowId(6u);
                        }
                    }
                } else {
                    if (mMode == 1) {
                        setFlowId(1u);
                    } else {
                        setFlowId(6u);
                    }
                }
            }
        } else {
            if (mpIndexData != nullptr) {
                if (mpIndexData->checkComplete()) {
                    setFlowId(5u);
                } else {
                    if (mMode == 1) {
                        setFlowId(1u);
                    } else {
                        setFlowId(6u);
                    }
                }
            } else {
                if (mMode == 1) {
                    setFlowId(1u);
                } else {
                    setFlowId(6u);
                }
            }
        }
        return;
    }
    u32 v4_0;
    for (;;) {
        if (mDeliveryList.mpArray[i3_3] == nullptr) {
            v4_0 = v3_0;
        } else {
            delete mDeliveryList.mpArray[i3_3];
            v4_0 = mDeliveryList.mLength;
        }
        if ((i3_3 + 1u) < v4_0) {
            v3_0 = v4_0;
            i3_3 += 1u;
        } else {
            break;
        }
    }
    if (mDeliveryList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliveryList.mpArray));
    }
    mDeliveryList.mpArray = nullptr;
    mDeliveryList.mBufsiz = 0;
    mDeliveryList.mLength = 0;
    if (mMode != 1) {
        sGame* t4 = sGame::getInstance();
        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(reinterpret_cast<char*>(t4) + t4->getSelfMemberIndex()) + 216)) != 0) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                if (mpIndexData != nullptr) {
                    if (mpIndexData->checkComplete()) {
                        setFlowId(5u);
                    } else {
                        if (mMode == 1) {
                            setFlowId(1u);
                        } else {
                            setFlowId(6u);
                        }
                    }
                } else {
                    if (mMode == 1) {
                        setFlowId(1u);
                    } else {
                        setFlowId(6u);
                    }
                }
            } else {
                if (mMode == 1) {
                    setFlowId(1u);
                } else {
                    setFlowId(6u);
                }
            }
        } else {
            if (mpIndexData != nullptr) {
                if (mpIndexData->checkComplete()) {
                    setFlowId(5u);
                } else {
                    if (mMode == 1) {
                        setFlowId(1u);
                    } else {
                        setFlowId(6u);
                    }
                }
            } else {
                if (mMode == 1) {
                    setFlowId(1u);
                } else {
                    setFlowId(6u);
                }
            }
        }
    } else {
        if (mpIndexData != nullptr) {
            if (mpIndexData->checkComplete()) {
                setFlowId(5u);
            } else {
                if (mMode == 1) {
                    setFlowId(1u);
                } else {
                    setFlowId(6u);
                }
            }
        } else {
            if (mMode == 1) {
                setFlowId(1u);
            } else {
                setFlowId(6u);
            }
        }
    }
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

__attribute__((weak)) u32 uGUIQuestDelivery::getDeliveryNum(u32 itemId) {
    DDON_STUB("uGUIQuestDelivery::getDeliveryNum")
    return {};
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

MtObject* uGUIQuestDelivery::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery;
}

const MtDTI& uGUIQuestDelivery::cListItem::getDTI() const {
    return uGUIQuestDelivery::cListItem::DTI;
}

MtObject* uGUIQuestDelivery::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cListItem;
}

const MtDTI& uGUIQuestDelivery::cDeliveryItem::getDTI() const {
    return uGUIQuestDelivery::cDeliveryItem::DTI;
}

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

MtObject* uGUIQuestDelivery::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestDelivery::cListInfo;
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

