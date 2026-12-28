// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkFilter.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkFriendTagFree.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUICaplinkFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFilter::MyDTI uGUICaplinkFilter::DTI("uGUICaplinkFilter", &::uGUIBase::DTI, 7632ul, 0u, 0u);

inline uGUICaplinkFilter::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFilter::cListItem::MyDTI uGUICaplinkFilter::cListItem::DTI("uGUICaplinkFilter::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 176ul, 0u, 0u);

inline uGUICaplinkFilter::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFilter::cListInfo::MyDTI uGUICaplinkFilter::cListInfo::DTI("uGUICaplinkFilter::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUICaplinkFilter::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFilter;
}

void* uGUICaplinkFilter::operator new(size_t sz, u32 align) {
    return uGUICaplinkFilter::getAllocator()->memAlloc(sz, align, uGUICaplinkFilter::DTI.getID());
}

MtObject* uGUICaplinkFilter::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFilter::cListItem;
}

MtObject* uGUICaplinkFilter::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFilter::cListInfo;
}

void uGUICaplinkFilter::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (pCtrl == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(mpItem);
    if (pItem == nullptr) {
        return;
    }
    pCtrl->addMouseTouchListLight(pItem->mCheck.getInstance(), pItem->mCheck.getMouseOverObject(), pos, 0);
    pCtrl->addMouseTouchListLight(pItem->mpInstMouseCollision, pItem->mpObjMouseCollision, pos, 1);
}

uGUICaplinkFilter::uGUICaplinkFilter() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mMode(MODE_FILTER), mReqRet(REQ_RET_NONE), mFreeTag(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpListCtrl(nullptr), mpButtonCtrl(nullptr) {
    setEndType(ENDTYPE_EXIT);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkFilter"), 0, false);
}

uGUICaplinkFilter::~uGUICaplinkFilter() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkFilter::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkFilter::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_FILTER_GUI"), 129u, 1433827923l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkFilter::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkFilter::move() {
    this->uGUIBase::move();
}

void uGUICaplinkFilter::updatePtr() {
}

void uGUICaplinkFilter::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkFilter::setup() {
    DDON_STUB("uGUICaplinkFilter::setup")
    /* stub */
}

void uGUICaplinkFilter::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mBottomPos - mVar.mParam_list_y);
    switch (pInfo->mCate) {
    case CATE_ATTR: {
        const u32 msg_index = cGUIUtility::getCaplinkFriendAttrMsgIndex(pInfo->mIndex);
        setObjectMessage(pItem->mpObjMsg, getGMDMsg(msg_index, 0), 0, false);
        break;
    }
    case CATE_NONE_TAG:
        setObjectMessage(pItem->mpObjMsg, getGMDMsg(200, 0), 0, false);
        break;
    case CATE_TAG: {
        const sCaplinkManager::cTagData* pData = sCaplinkManager::getInstance()->getFreeTagData(pInfo->mIndex);
        if (pData != nullptr) {
            setObjectMessage(pItem->mpObjMsg, pData->mTagName, 0, false);
        }
        break;
    }
    case CATE_NONE_CONTENT:
        setObjectMessage(pItem->mpObjMsg, getGMDMsg(211, 0), 0, false);
        break;
    case CATE_CONTENT: {
        const sCaplinkManager::cContentData* pData = sCaplinkManager::getInstance()->getContentData(pInfo->mIndex);
        if (pData != nullptr) {
            setObjectMessage(pItem->mpObjMsg, pData->mTagName, 0, false);
        }
        break;
    }
    }
    pItem->mCheck.setCheck(pInfo->mIsCheck);
    pItem->mCheck.setVisible(true);
    forceUpdateMatrix();
}

void uGUICaplinkFilter::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
    if (!pItem->mCheck.mIsForbid) {
        pItem->mCheck.mCheck = false;
        pItem->mCheck._update();
    }
    if (pItem->mCheck.mpInstance == nullptr) {
        return;
    }
    pItem->mCheck.mpInstance->setVisible(false);
}

u32 uGUICaplinkFilter::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkFilter::evCtrlStart(cControl::Message* msg) {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(1, false);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setCurrentPos(0, false);
    }
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkFilter::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkFilter::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpListCtrl) {
                if (mpListCtrl->mCurrentPos != 0) {
                    if (mMain.mListCtrl.getCtrl() != nullptr) {
                        if (msg->reason == nGUIExt::TRG_DOWN) {
                            if (mMain.mListCtrl.getCtrl()->mCurrentPos != (mMain.mListCtrl.getCtrl()->mItemNum - 1)) {
                                mpListCtrl->setCurrentPos(0, false);
                                setInputEvent(0u);
                            } else {
                                setInputEvent(68u);
                            }
                        } else {
                            if (msg->reason == nGUIExt::BTN_START) {
                                if (mMain.mListCtrl.getCtrl()->isTopLimit()) {
                                    mpListCtrl->setCurrentPos(0, false);
                                    setInputEvent(0u);
                                } else {
                                    setInputEvent(68u);
                                }
                            } else {
                                setInputEvent(68u);
                            }
                        }
                    } else {
                        setInputEvent(68u);
                    }
                } else {
                    if (msg->reason != nGUIExt::BTN_START) {
                        mMain.mListCtrl.setListPos(0u, false);
                    } else {
                        mMain.mListCtrl.setListPos(mMain.mListCtrl.length() - 1u, false);
                    }
                    setInputEvent(68u);
                }
            } else {
                setInputEvent(68u);
            }
        } else {
            setInputEvent(68u);
        }
    } else {
        setInputEvent(68u);
    }
    return 0;
}

u32 uGUICaplinkFilter::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpButtonCtrl) {
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(1, false);
                }
                eventAdjustCursor();
                msg->changeSE = 4;
                setInputEvent(66u);
                return 1;
            }
        }
    }
    return 0;
}

void uGUICaplinkFilter::setFlowId(u32 flow_id, bool isInit) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
    }
    mMain.mListCtrl.setEnableKey(false);
    switch (mFlowId - 1u) {
        case 0:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_9b449b;
            } else {
                mpDecideCtrl->setFocus(true);
                goto region_9b449b;
            }
            break;
        }
        case 1:
        {
            setupReq();
            return;
        }
        case 2:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_9b449b;
            } else {
                mpDecideCtrl->setFocus(true);
                goto region_9b449b;
            }
            break;
        }
        case 3:
        {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            break;
        }
        default:
        {
            return;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkFilter::updateExit);
    return;
    region_9b449b:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setFocus(true);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->setFocus(true);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setFocus(true);
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mMain.mListCtrl.setEnableKey(true);
    if (isInit) {
        setupList();
    }
    eventAdjustCursor();
}

void uGUICaplinkFilter::updateMove() {
    if (mFlowId != 1) {
        if (mFlowId == 2) {
            updateReq();
        } else {
            if (mFlowId == 3) {
                mMain.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                (&mMain.mButton[0])->update();
                (&mMain.mButton[1])->update();
                mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
                mMain.mList[0].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[1].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[2].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[3].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[4].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[5].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[6].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[7].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[8].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[9].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[10].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[11].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[12].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[13].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[14].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[15].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[16].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[17].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[18].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[19].mCheck.uGUIBase::cReferenceUICheckbox::update();
            }
        }
    } else {
        mMain.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
        (&mMain.mButton[0])->update();
        (&mMain.mButton[1])->update();
        mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
        mMain.mList[0].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[1].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[2].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[3].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[4].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[5].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[6].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[7].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[8].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[9].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[10].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[11].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[12].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[13].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[14].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[15].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[16].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[17].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[18].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[19].mCheck.uGUIBase::cReferenceUICheckbox::update();
    }
}

void uGUICaplinkFilter::updateExit() {
    end();
}

void uGUICaplinkFilter::updateReq() {
    switch (sCaplinkManager::getInstance()->getFriendTagFreeAns().getStatus()) {
    case nCaplink::ContextListener::STATUS_FINISH: {
        const sCaplinkManager::cFriendData* pData = sCaplinkManager::getInstance()->getFriendData(mUniqueId.ptr());
        if (pData != nullptr) {
            sCaplinkManager::cFriendData data(*pData);
            data.mFreeTag = mFreeTag;
            sCaplinkManager::getInstance()->setFriendData(data);
            mReqRet = 1;
        }
        setFlowId(FLOW_END, false);
        break;
    }
    case nCaplink::ContextListener::STATUS_NONE:
    case nCaplink::ContextListener::STATUS_ERROR:
        setFlowId(FLOW_END, false);
        break;
    default:
        break;
    }
}

void uGUICaplinkFilter::setupList() {
    mMain.mListCtrl.clearInfo();
    s32 pos = 0;
    if (mMode == MODE_FILTER) {
        setupCategory(pos, CATE_ATTR);
        addList(pos, CATE_ATTR, 1, sCaplinkManager::getInstance()->isFriendAttrDisp(1), true);
        addList(pos, CATE_ATTR, 2, sCaplinkManager::getInstance()->isFriendAttrDisp(2), false);
        addList(pos, CATE_ATTR, 3, sCaplinkManager::getInstance()->isFriendAttrDisp(3), false);
        addList(pos, CATE_ATTR, 0, sCaplinkManager::getInstance()->isFriendAttrDisp(0), false);
        pos += mVar.mParam_list_y;
        setupCategory(pos, CATE_TAG);
        addList(pos, CATE_NONE_TAG, 0, sCaplinkManager::getInstance()->mIsDispNoneTag, true);
        for (u32 i = 0; i < sCaplinkManager::getInstance()->getFreeTagNum(); i++) {
            addList(pos, CATE_TAG, i, sCaplinkManager::getInstance()->isFreeTagDisp(i), false);
        }
        pos += mVar.mParam_list_y;
        setupCategory(pos, CATE_CONTENT);
        addList(pos, CATE_NONE_CONTENT, 0, sCaplinkManager::getInstance()->mIsDispNoneContent, true);
        for (u32 i = 0; i < sCaplinkManager::getInstance()->mContentData.length(); i++) {
            addList(pos, CATE_CONTENT, i, sCaplinkManager::getInstance()->isContentDisp(i), false);
        }
        setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(146, 0), 0, false);
    } else {
        const sCaplinkManager::cFriendData* pData = sCaplinkManager::getInstance()->getFriendData(mUniqueId.ptr());
        if (pData != nullptr) {
            mFreeTag = pData->mFreeTag;
        }
        for (u32 i = 0; i < sCaplinkManager::getInstance()->getFreeTagNum(); i++) {
            addList(pos, CATE_TAG, i, (mFreeTag & (1 << i)) != 0, false);
        }
        setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(87, 0), 0, false);
    }
    mMain.mButton[BUTTON_YES].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3));
    mMain.mButton[BUTTON_NO].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4));
    mMain.mListCtrl.setupList(mMain.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
    cControl* pCtrl = mMain.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setLoop(false);
        return pCtrl->setTrgLoop(false);
    }
}

void uGUICaplinkFilter::eventAdjustCursor() {
    const u32 select = (mMain.mListCtrl.getCtrl() != nullptr) ? mMain.mListCtrl.getCtrl()->getCurrentPos() : 0;
    mMain.mListCtrl.setListPos(select, false);
    mMain.mButton[BUTTON_YES].setFocus(false);
    mMain.mButton[BUTTON_NO].setFocus(false);
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpListCtrl == nullptr || mpListCtrl->getCurrentPos() == 0) {
        uGUIBase::cVerticalList* pCtrl = mMain.mListCtrl.getCtrl();
        if (pCtrl != nullptr && (pCtrl->getCurrentPos() == 0 || pCtrl->isBottomLimit())) {
            if (mpListCtrl != nullptr) {
                mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
        }
    } else {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpListCtrl != nullptr) { mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        const u32 button_pos = (mpButtonCtrl != nullptr) ? mpButtonCtrl->getCurrentPos() : 0;
        if (button_pos < BUTTON_NUM) {
            mMain.mButton[button_pos].setFocus(true);
        }
        for (u32 i = 0; i < stMain::list_num; i++) {
            mMain.mList[i].mCheck.setFocus(false);
        }
    }
}

void uGUICaplinkFilter::setupReq() {
    MtTypedArray<nCaplink::cFreeTagAliveInfo> list;
    const u16 tag_old = mFreeTag;
    mFreeTag = 0;
    const u32 list_num = mMain.mListCtrl.getCtrl() ? mMain.mListCtrl.getCtrl()->getItemNum() : 0;
    for (u32 i = 0; i < list_num; i++) {
        cListInfo* pInfo = getListInfo(i);
        if (pInfo) {
            const u16 bit = 1 << pInfo->mIndex;
            if (pInfo->mIsCheck) {
                mFreeTag |= bit;
            }
            if ((tag_old ^ mFreeTag) & bit) {
                const sCaplinkManager::cTagData* pTagData = sCaplinkManager::getInstance()->getFreeTagData(pInfo->mIndex);
                if (pTagData) {
                    list.add(new (16u) nCaplink::cFreeTagAliveInfo(pTagData->mTagId, pInfo->mIsCheck));
                }
            }
        }
    }
    sCaplinkManager::getInstance()->initFriendTagFree();
    if (list.length()) {
        sCaplinkManager::getInstance()->friendTagFree(mUniqueId.ptr(), &list);
    }
    list.deleteAll(true);
}

void uGUICaplinkFilter::moveInput() {
    if ((mFlowId | 2u) != 3) {
        return;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    mMain.mListCtrl.executeCtrl();
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->execute();
}

void uGUICaplinkFilter::moveEvent() {
    if (mMain.mListCtrl.moveEvent()) {
        eventAdjustCursor();
        if (mMain.mListCtrl.getInputEvent() == 14) {
            eventDecide();
        }
    } else {
        if (getInputEvent() != 68) {
            if (getInputEvent() == 67) {
                setFlowId(4u, false);
            } else {
                if (getInputEvent() == 66) {
                    eventDecide();
                }
            }
        } else {
            eventAdjustCursor();
        }
    }
}

void uGUICaplinkFilter::eventDecide() {
    if (mpListCtrl != nullptr) {
        if (mpListCtrl->mCurrentPos != 0) {
            if (mpButtonCtrl != nullptr) {
                if (mpButtonCtrl->mCurrentPos == 0) {
                    if (mMode != 0) {
                        setFlowId(2u, false);
                    } else {
                        applyFilter();
                        setFlowId(4u, false);
                    }
                } else {
                    setFlowId(4u, false);
                }
            } else {
                if (mMode != 0) {
                    setFlowId(2u, false);
                } else {
                    applyFilter();
                    setFlowId(4u, false);
                }
            }
        } else {
            if (mMain.mListCtrl.mListPos < mMain.mListCtrl.mInfoArray.mLength) {
                MtObject* t0 = mMain.mListCtrl.mInfoArray.mpArray[static_cast<int>(mMain.mListCtrl.mListPos)];
                if (t0 != nullptr) {
                    cListInfo* pInfo = static_cast<cListInfo*>(t0);
                    bool t1 = pInfo->mIsCheck;
                    pInfo->mIsCheck = !t1;
                    cListItem* pItem = reinterpret_cast<cListItem*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8));
                    if (pItem != nullptr) {
                        if (!pItem->mCheck.mIsForbid) {
                            pItem->mCheck.mCheck = !t1;
                            pItem->mCheck._update();
                        }
                    }
                }
            }
        }
    } else {
        if (mMain.mListCtrl.mListPos < mMain.mListCtrl.mInfoArray.mLength) {
            MtObject* t0 = mMain.mListCtrl.mInfoArray.mpArray[static_cast<int>(mMain.mListCtrl.mListPos)];
            if (t0 != nullptr) {
                cListInfo* pInfo = static_cast<cListInfo*>(t0);
                bool t1 = pInfo->mIsCheck;
                pInfo->mIsCheck = !t1;
                cListItem* pItem = reinterpret_cast<cListItem*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8));
                if (pItem != nullptr) {
                    if (!pItem->mCheck.mIsForbid) {
                        pItem->mCheck.mCheck = !t1;
                        pItem->mCheck._update();
                    }
                }
            }
        }
    }
}

void uGUICaplinkFilter::applyFilter() {
    const u32 list_num = mMain.mListCtrl.getCtrl() != nullptr ? mMain.mListCtrl.getCtrl()->getItemNum() : 0;
    for (u32 i = 0; i < list_num; ++i) {
        cListInfo* pInfo = getListInfo(i);
        if (pInfo != nullptr) {
            switch (pInfo->mCate) {
            case CATE_ATTR:
                sCaplinkManager::getInstance()->setFriendAttrDisp(pInfo->mIndex, pInfo->mIsCheck);
                break;
            case CATE_NONE_TAG:
                sCaplinkManager::getInstance()->setDispNoneTag(pInfo->mIsCheck);
                break;
            case CATE_TAG:
                sCaplinkManager::getInstance()->setFreeTagDisp(pInfo->mIndex, pInfo->mIsCheck);
                break;
            case CATE_NONE_CONTENT:
                sCaplinkManager::getInstance()->setDispNoneContent(pInfo->mIsCheck);
                break;
            case CATE_CONTENT:
                sCaplinkManager::getInstance()->setContentDisp(pInfo->mIndex, pInfo->mIsCheck);
                break;
            }
        }
    }
    mReqRet = 1;
}

void uGUICaplinkFilter::addList(s32& pos, u8 category, u32 index, bool isCheck, bool isTop) {
    cListInfo* pInfo = new (16) cListInfo();
    const s32 length = mVar.mParam_list_y + (isTop ? mVar.mParam_section_y : 0);
    pInfo->mTopPos = pos;
    pInfo->mBottomPos = pos + length;
    pInfo->mMouseTopPos = pInfo->mTopPos + mVar.mParam_section_y;
    pInfo->mMouseBottomPos = pInfo->mBottomPos;
    pos += length;
    pInfo->mCate = category;
    pInfo->mIndex = index;
    pInfo->mIsCheck = isCheck;
    mMain.mListCtrl.addInfo(pInfo);
}

const MtDTI& uGUICaplinkFilter::cListInfo::getDTI() const {
    return uGUICaplinkFilter::cListInfo::DTI;
}

const MtDTI& uGUICaplinkFilter::getDTI() const {
    return uGUICaplinkFilter::DTI;
}

const MtDTI& uGUICaplinkFilter::cListItem::getDTI() const {
    return uGUICaplinkFilter::cListItem::DTI;
}

template MtTypedArray<nCaplink::cFreeTagAliveInfo>::~MtTypedArray();

