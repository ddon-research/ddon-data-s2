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

inline uGUIQuestHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestHistory::MyDTI uGUIQuestHistory::DTI("uGUIQuestHistory", &::uGUIBase::DTI, 5936ul, 0u, 0u);

inline uGUIQuestHistory::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestHistory::cListItem::MyDTI uGUIQuestHistory::cListItem::DTI("uGUIQuestHistory::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

inline uGUIQuestHistory::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestHistory::cListInfo::MyDTI uGUIQuestHistory::cListInfo::DTI("uGUIQuestHistory::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIQuestHistory::MyDTI::newInstance() const {
    return new (16u) uGUIQuestHistory;
}

MtObject* uGUIQuestHistory::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestHistory::cListItem;
}

MtObject* uGUIQuestHistory::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestHistory::cListInfo;
}

uGUIQuestHistory::uGUIQuestHistory() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mHistoryNo(0u), mpHistoryData(nullptr), mpInstNull(nullptr), mFlowId(FLOW_NONE), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpDetailCtrl(nullptr) {
    for (u32 i = 0; i < QH_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestHistory"), 0u, false);
    MtString arc_tag;
    mHistoryNo = 1u;
    arc_tag.format("history_data_%03d", mHistoryNo);
    setArcTag(rArchiveListArray::convTagId(arc_tag.ptr()), 1u, true);
    setOpenSE(34u);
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

void uGUIQuestHistory::kill() {
    this->uGUIBase::kill();
}

void uGUIQuestHistory::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIQuestHistory::setup() {
    DDON_STUB("uGUIQuestHistory::setup")
    /* stub */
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

void uGUIQuestHistory::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpDetailCtrl != nullptr) {
        mpDetailCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    mList.mListCtrl.setDecide(false);
    
    switch (mFlowId) {
        case FLOW_LOAD_WAIT:
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            break;
        case FLOW_INIT:
            setDraw(true);
            createList();
            mFlowId = FLOW_LIST;
        case FLOW_LIST:
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mList.mListCtrl.setEnableKey(true);
            mGuide.setDispBit(QH_DECIDE);
            adjustListCursor();
            break;
        case FLOW_DETAIL:
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            setupDetailCtrl();
            mGuide.setDispBit(0u);
            mList.mListCtrl.setDecide(true);
            adjustDetailScroll();
            break;
        case FLOW_END:
            setDraw(false);
            setNextFunc(&uGUIQuestHistory::updateExit);
            break;
        default:
            break;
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

void uGUIQuestHistory::updateMove() {
    mList.mClose.update();
    const f32 delta_time = getDeltaTime();
    mList.mListCtrl.update(delta_time);
    mDetail.mScrollCtrl.update(delta_time);
    if (mFlowId == FLOW_DETAIL) {
        callPointer(getBasePointerPriority());
    }
    mTexLoader.update(delta_time);
}

void uGUIQuestHistory::updateExit() {
    end();
}

void uGUIQuestHistory::createList() {
    setObjectMessage(mList.mpObjMsgTitle, getMsg(0u), 0u, false);
    setObjectMessage(mList.mpObjMsgTitleSub, getMsg(1u), 0u, false);
    setMessageHorizontalInterval(mList.mpObjMsgTitle, mList.mpObjMsgTitleSub, 8.0f, true);
    
    const nQuest::QuestIdArray& list = sQuestManagerExt::getInstance()->getClearedMainQuesetList();
    const nQuest::QUEST_ID* pQuest = nullptr;
    const cQuestHistoryData* pHistoryData = nullptr;
    cListInfo* pInfo = nullptr;
    
    MtTypedArray<cListInfo> sort_list;
    sort_list.setAutoDelete(false);
    
    for (u32 i = 0; i < list.length(); i++) {
        pQuest = list[i];
        if (pQuest == nullptr) {
            continue;
        }
        pInfo = new (16u) cListInfo;
        if (pInfo == nullptr) {
            continue;
        }
        pInfo->mQuestId = pQuest->toU32();
        pHistoryData = getHistoryData(pInfo->mQuestId);
        if (pHistoryData != nullptr) {
            pInfo->mSortId = pHistoryData->mSortId;
            pInfo->mImageId = pHistoryData->mImageId;
        }
        sort_list.add(pInfo);
    }
    
    sort_list.sort(this, static_cast<bool(MtObject::*)(const cListInfo*, const cListInfo*, const u32)>(&uGUIQuestHistory::questListSort), 0u);
    
    mList.mListCtrl.clearInfo();
    for (u32 i = 0; i < sort_list.length(); i++) {
        pInfo = sort_list[i];
        if (pInfo == nullptr) {
            continue;
        }
        pInfo->mTopPos = mList.mItemOffset * static_cast<f32>(mList.mListCtrl.getInfoNum());
        pInfo->mBottomPos = pInfo->mTopPos + mList.mItemOffset;
        mList.mListCtrl.addInfo(pInfo);
    }
    
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 4u, 2u, 3u, 0, 0.0f, true);
    mList.mListCtrl.setMsgEventFunc(&uGUIQuestHistory::evCtrlScrl);
    forceUpdateMatrix();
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

bool uGUIQuestHistory::questListSort(const uGUIQuestHistory::cListInfo* pA, const uGUIQuestHistory::cListInfo* pB, u32 param) {
    return pB->mSortId < pA->mSortId;
}

void uGUIQuestHistory::setupDetail() {
    mDetail.mScrollCtrl.resetPos();
    mDetail.mScrollCtrl.getBar().setVisible(false);
    mDetail.mScrollNum = 0;
    
    const u32 select = mList.mListCtrl.getListPos();
    cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.getInfo(select));
    if (pInfo != nullptr) {
        setQuestName(mDetail.mpObjMsgTitle, pInfo->mQuestId);
        mTexLoader.request(pInfo->mQuestId, false);
        if (mDetail.mpObjMsgText != nullptr) {
            setQuestInfo(mDetail.mpObjMsgText, pInfo->mQuestId);
            const u32 line_num = mDetail.mpObjMsgText->getLineNum(0);
            const f32 line_height = line_num != 0 ? (mDetail.mpObjMsgText->getMessageHeight() / static_cast<f32>(line_num)) : 0.0f;
            const f32 window_height = cGUIUtility::getSize(mDetail.mpObjPolyMask).y;
            const u32 disp_num = line_height != 0.0f ? static_cast<u32>(window_height / line_height) : 0;
            mDetail.mScrollNum = line_num > disp_num ? (line_num - disp_num + 1) : 0;
            const f32 list_range = static_cast<f32>(line_num) * line_height;
            mDetail.mScrollCtrl.setBarSize(window_height, list_range, window_height);
            mDetail.mScrollCtrl.setScrollDist(static_cast<s32>(line_height));
        }
    }
    
    if (mpDetailCtrl != nullptr && mDetail.mScrollNum != 0) {
        mpDetailCtrl->resetItemNum(mDetail.mScrollNum, nullptr, 0);
    }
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

void uGUIQuestHistory::setQuestInfo(cGUIObjMessage* pObj, u32 quest_id) {
    MtStringEx<128> search_id;
    search_id.format("RES_ID_Q%08d_GMD", quest_id);
    rGUIMessage* pMsgRes = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(getArcTag(1u), rArchiveListArray::convSearchId(&search_id.mStr[0]), 1u, false));
    MtString str;
    if (pMsgRes != nullptr) {
        for (u32 i = 0; i < pMsgRes->mMessageNum; i++) {
            str += pMsgRes->getMessage(i);
        }
    }
    setObjectMessage(pObj, str.ptr(), 0u, false);
    if (pObj != nullptr) {
        MtFloat2 size = pObj->getSize();
        if (size.y < pObj->getMessageHeight()) {
            size.y = pObj->getMessageHeight();
            pObj->setSize(size);
            setObjectMessage(pObj, str.ptr(), 0u, false);
        }
    }
    if (pMsgRes != nullptr) {
        pMsgRes->release();
    }
}

const MtDTI& uGUIQuestHistory::getDTI() const {
    return uGUIQuestHistory::DTI;
}

const MtDTI& uGUIQuestHistory::cListInfo::getDTI() const {
    return uGUIQuestHistory::cListInfo::DTI;
}

const MtDTI& uGUIQuestHistory::cListItem::getDTI() const {
    return uGUIQuestHistory::cListItem::DTI;
}

template MtTypedArray<uGUIQuestHistory::cListInfo>::~MtTypedArray();

