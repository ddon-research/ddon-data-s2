// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestHistory.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rQuestHistoryData.h"
#include "sArchiveManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIQuestHistory::getDTI() const {
    return uGUIQuestHistory::DTI;
}

uGUIQuestHistory::~uGUIQuestHistory() {
    if (mpHistoryData != nullptr) {
        mpHistoryData->release();
        mpHistoryData = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestHistory::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIQuestHistory::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_HISTORY_GUI"), 129u, 1436280699l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIQuestHistory::setup() {
    DDON_STUB("uGUIQuestHistory::setup")
    /* stub */
}

void uGUIQuestHistory::kill() {
    this->uGUIBase::kill();
}

void uGUIQuestHistory::move() {
    this->uGUIBase::move();
}

void uGUIQuestHistory::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    if (pItemBase->mpInstBase != nullptr) {
        pItemBase->mpInstBase->setPositionY(mList.mItemBasePos + (mList.mItemOffset * static_cast<float>(index)));
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    setQuestName(pItem->mpObjMsgTitle, pInfo->mQuestId);
}

void uGUIQuestHistory::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTitle), "", 0u, false);
}

bool uGUIQuestHistory::questListSort(const uGUIQuestHistory::cListInfo* pA, const uGUIQuestHistory::cListInfo* pB, u32 param) {
    return pB->mSortId < pA->mSortId;
}

__attribute__((weak)) void uGUIQuestHistory::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIQuestHistory::setFlowId")
    /* stub */
}

void uGUIQuestHistory::moveInput() {
    cControl* v1_4;
    if (mFlowId != 4) {
        if (mFlowId == 3) {
            mList.mClose.execute();
            mList.mListCtrl.executeCtrl();
            v1_4 = mpDecideCtrl;
        } else {
            if (mFlowId == 1) {
                mList.mClose.execute();
                goto region_bf7e07;
            } else {
                goto region_bf7e07;
            }
        }
    } else {
        mList.mClose.execute();
        mList.mListCtrl.executeCtrl();
        v1_4 = mpDetailCtrl;
    }
    if (v1_4 != nullptr) {
        v1_4->execute();
    }
    region_bf7e07:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
        return;
    }
}

void uGUIQuestHistory::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        mList.mListCtrl.setListPos(false);
        setupDetail();
        if (mList.mListCtrl.getInputEvent() == 14) {
            if (mFlowId == 3) {
                setFlowId(4u);
            }
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                if (mFlowId == 3) {
                    setFlowId(4u);
                }
                break;
            }
            case 1:
            {
                if (mFlowId != 1) {
                    if (mFlowId == 4) {
                        setFlowId(3u);
                    } else {
                        if (mFlowId == 3) {
                            setFlowId(5u);
                        }
                    }
                } else {
                    setFlowId(5u);
                }
                break;
            }
            case 2:
            {
                if (mFlowId <= 4u) {
                    if (((26u >> (mFlowId & 31u)) & 1u) != 0) {
                        setFlowId(5u);
                    }
                }
                break;
            }
            case 3:
            {
                if (mFlowId == 4) {
                    MtVector2 frame48(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mDetail.mpInstNullPointer), MtVector3::Zero));
                    mPointerPos.x = frame48.x;
                    mPointerPos.y = frame48.y;
                } else {
                    if (mFlowId == 3) {
                        mList.mListCtrl.setListPos(false);
                        setupDetail();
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

void uGUIQuestHistory::updateLoadWait() {
    if (mpHistoryData == nullptr) {
        MtStringEx<64> search_id;
        search_id.format("RES_ID_QUEST_HISTORY_%03d_QHD", mHistoryNo);
        sArchiveManager* t0 = sArchiveManager::getInstance();
        u32 t1 = getArcTag(1u);
        mpHistoryData = static_cast<rQuestHistoryData*>(t0->createRes(t1, rArchiveListArray::convSearchId(&search_id.mStr[0]), 1u, false));
        setFlowId(2u);
    } else {
        setFlowId(2u);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestHistory::updateMove);
}

__attribute__((weak)) void uGUIQuestHistory::updateMove() {
    DDON_STUB("uGUIQuestHistory::updateMove")
    /* stub */
}

void uGUIQuestHistory::updateExit() {
    end();
}

__attribute__((weak)) void uGUIQuestHistory::createList() {
    DDON_STUB("uGUIQuestHistory::createList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestHistory::setupDetail() {
    DDON_STUB("uGUIQuestHistory::setupDetail")
    /* stub */
}

__attribute__((weak)) void uGUIQuestHistory::setQuestInfo(cGUIObjMessage* pObj, u32 quest_id) {
    DDON_STUB("uGUIQuestHistory::setQuestInfo")
    /* stub */
}

void uGUIQuestHistory::setQuestName(cGUIObjMessage* pObj, u32 quest_id) {
    MtStringEx<128> search_id;
    search_id.format("RES_ID_Q%08d_00_GMD", quest_id);
    sArchiveManager* t0 = sArchiveManager::getInstance();
    u32 t1 = getArcTag(1u);
    cResource* t2 = t0->createRes(t1, rArchiveListArray::convSearchId(&search_id.mStr[0]), 1u, false);
    if (t2 == nullptr) {
        return;
    }
    rGUIMessage* pMsgRes = static_cast<rGUIMessage*>(t2);
    if (pMsgRes->mMessageNum != 0) {
        MT_CTSTR t3 = pMsgRes->getMessage(0u);
        setObjectMessage(static_cast<cGUIObject*>(pObj), t3, 0u, false);
    }
    t2->release();
}

u32 uGUIQuestHistory::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId == 3) {
        if (msg != nullptr) {
            msg->changeSE = 4;
        }
        setInputEvent(66u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIQuestHistory::evCtrlCancel(cControl::Message* msg) {
    if (mFlowId <= 4u) {
        if (((26u >> (mFlowId & 31u)) & 1u) != 0) {
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            setInputEvent(67u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIQuestHistory::evCtrlClose(cControl::Message* msg) {
    if (mFlowId <= 4u) {
        if (((26u >> (mFlowId & 31u)) & 1u) != 0) {
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            setInputEvent(68u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIQuestHistory::evCtrlAdjustCursor(cControl::Message* msg) {
    if (mFlowId == 4) {
        if (msg != nullptr) {
            if (msg->reason == nGUIExt::TRG_DOWN) {
                if (mDetail.mScrollCtrl.mPosCtrl.getTargetPos() >= (mDetail.mScrollCtrl.mBar.mListRange - mDetail.mScrollCtrl.mBar.mDispRange)) {
                } else {
                    mDetail.mScrollCtrl.moveScroll(1);
                    msg->changeSE = 2;
                    setInputEvent(69u);
                }
            } else {
                if (msg->reason == nGUIExt::BTN_START) {
                    if (0.0f >= mDetail.mScrollCtrl.mPosCtrl.mTargetPos.x) {
                    } else {
                        mDetail.mScrollCtrl.moveScroll(-1);
                        msg->changeSE = 2;
                        setInputEvent(69u);
                    }
                }
            }
        }
    } else {
        if (mFlowId == 3) {
            if (msg != nullptr) {
                msg->changeSE = 1;
            }
            setInputEvent(69u);
        }
    }
    return 0;
}

bool uGUIQuestHistory::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            nGUIExt::MSG_REASON t0 = msg->reason;
            if (static_cast<unsigned int>(t0 - 37) <= 1) {
                if (mFlowId != 3) {
                    setFlowId(3u);
                    if (t0 == nGUIExt::MOUSE_LCLICK) {
                        if (msg->pSender != nullptr) {
                            if (msg->pSender->getCurrentPos() == msg->pSender->mOldPos) {
                                evCtrlAdjustCursor(msg);
                            } else {
                                mList.mListCtrl.setListPos(false);
                                setupDetail();
                                if (mFlowId == 3) {
                                    msg->changeSE = 4;
                                    setInputEvent(66u);
                                }
                            }
                        } else {
                            evCtrlAdjustCursor(msg);
                        }
                    } else {
                        evCtrlAdjustCursor(msg);
                    }
                    return false;
                }
            }
            return true;
        }
    }
    return true;
}

inline uGUIQuestHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestHistory::MyDTI uGUIQuestHistory::DTI("uGUIQuestHistory", &::uGUIBase::DTI, 5936ul, 0u, 0u);

MtObject* uGUIQuestHistory::MyDTI::newInstance() const {
    return new (16u) uGUIQuestHistory;
}

const MtDTI& uGUIQuestHistory::cListItem::getDTI() const {
    return uGUIQuestHistory::cListItem::DTI;
}

inline uGUIQuestHistory::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestHistory::cListItem::MyDTI uGUIQuestHistory::cListItem::DTI("uGUIQuestHistory::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

MtObject* uGUIQuestHistory::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestHistory::cListItem;
}

const MtDTI& uGUIQuestHistory::cListInfo::getDTI() const {
    return uGUIQuestHistory::cListInfo::DTI;
}

inline uGUIQuestHistory::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestHistory::cListInfo::MyDTI uGUIQuestHistory::cListInfo::DTI("uGUIQuestHistory::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIQuestHistory::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestHistory::cListInfo;
}

template MtTypedArray<uGUIQuestHistory::cListInfo>::~MtTypedArray();

