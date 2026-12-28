// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBazaarDealSheet.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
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
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBazaarDealSheet::cDealData::cDealData() : mpInstDealNull(static_cast<cGUIInstance*>(nullptr)) {
    memset(static_cast<void*>(&mpInstAnimDealList), 0, 156ul);
}

MtObject* uGUIBazaarDealSheet::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarDealSheet;
}

void* uGUIBazaarDealSheet::operator new(size_t sz, u32 align) {
    return uGUIBazaarDealSheet::getAllocator()->memAlloc(sz, align, uGUIBazaarDealSheet::DTI.getID());
}

MtObject* uGUIBazaarDealSheet::cListData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarDealSheet::cListData;
}

MtObject* uGUIBazaarDealSheet::cDealData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarDealSheet::cDealData;
}

uGUIBazaarDealSheet::uGUIBazaarDealSheet() : uGUIBase(5u, false) {
    orBaseF(BASEF_WINDOW);
    mpSNDRes = nullptr;
    mpGMDRes = nullptr;
    mpGUIRes = nullptr;
    mpObjMsgStatusDealNum = nullptr;
    mpObjMsgStatusDealTxt = nullptr;
    mpObjMsgStatusTotalSaleG = nullptr;
    mpObjMsgStatusTotalSaleNum = nullptr;
    mpObjMsgStatusTotalSaleTxt = nullptr;
    mpObjMsgTop01 = nullptr;
    mpObjMsgTop00 = nullptr;
    mpPageCtrl = nullptr;
    mpMenuCtrl = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
    mCurrentOld = 0u;
    mSelCursorH = 0.0f;
    mPageOld = 0u;
    mIsShortCut = false;
    mFlag.onoff(FLAG_TYPE_UPDATE_LIST, false);
    mBaseTimeColor = MtColor::White;
    mListDataMax = 0u;
    mIsCancel = false;
    mIsDecide = false;
}

uGUIBazaarDealSheet::~uGUIBazaarDealSheet() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpSNDRes == nullptr) {
        return;
    }
    mpSNDRes->release();
    mpSNDRes = nullptr;
}

void uGUIBazaarDealSheet::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIBazaarDealSheet::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZZAR_DEALSHEET_GUI"), 129u, 1419397593l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSNDRes == nullptr) && ((mpSNDRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_BAZAAR_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarDealSheet::move() {
    mIsCancel = false;
    mIsDecide = false;
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIBazaarDealSheet::setup() {
    DDON_STUB("uGUIBazaarDealSheet::setup")
    /* stub */
}

void uGUIBazaarDealSheet::createMenuTag() {
    mTagList[0] = MENU_TAG_SALE;
    u32 listTop = mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() * 5 : 0;
    sBazaarManager::cBazaarCharListCtrl* pListCtrl = sBazaarManager::getInstance()->getBazaarCharListCtrl();
    MtTypedArray<cListData> list;
    list.setAutoDelete(true);
    for (u32 i = 0; i < pListCtrl->mData.length(); i++) {
        sBazaarManager::cBazaarCharListData* pData = pListCtrl->getBazaarCharListData(i);
        if (pData != nullptr) {
            cListData* pList = new (16u) cListData;
            pList->mId = i;
            pList->mState = pData->getState();
            switch (pData->getState()) {
            case sBazaarManager::cBazaarCharListData::STATE_EXHIBIT:
                pList->mSortState = cListData::STATE_EXHIBIT;
                break;
            case sBazaarManager::cBazaarCharListData::STATE_TIMEOVER:
                pList->mSortState = cListData::STATE_TIMEOVER;
                break;
            case sBazaarManager::cBazaarCharListData::STATE_PROCEEDS:
                pList->mSortState = cListData::STATE_PROCEEDS;
                break;
            case sBazaarManager::cBazaarCharListData::STATE_LOCK:
                pList->mSortState = cListData::STATE_LOCK;
                break;
            default:
                pList->mSortState = cListData::STATE_NONE;
                break;
            }
            list.add(pList);
        }
    }
    list.sort(this, static_cast<bool (MtObject::*)(const cListData*, const cListData*, const u32)>(&uGUIBazaarDealSheet::sortByCustomSort), 0);
    mListDataMax = 0;
    for (u32 i = 0; i < list.length(); i++) {
        cListData* pData = list.at(i);
        if (pData != nullptr) {
            if (pData->mSortState >= cListData::STATE_LOCK) {
                mListDataMax = i;
                break;
            }
            mListDataMax++;
        }
    }
    if (mListDataMax <= sBazaarManager::getInstance()->getBazaarCharListCtrl()->getPossibleNum()) {
        mListDataMax = sBazaarManager::getInstance()->getBazaarCharListCtrl()->getPossibleNum();
    }
    u32 pageNum = mListDataMax / 5;
    if (mListDataMax % 5 != 0) {
        pageNum++;
    }
    if (listTop >= pageNum * 5) {
        listTop = 0;
    }
    for (u32 i = listTop, count = 0; count < 5; i++, count++) {
        if (list.length() > i) {
            cListData* pData = list.at(i);
            if (pData != nullptr) {
                mTagList[count + 1] = pData->mId;
            }
        }
    }
}

u32 uGUIBazaarDealSheet::evCtrlCancelMenu(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarDealSheet::evCtrlSelectMenu(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIBazaarDealSheet::evCtrlDecideMenu(cControl::Message* msg) {
    if (msg->reason == nGUIExt::MOUSE_LCLICK) {
        if (msg->mouse_hit_id == 10) {
            mpMenuCtrl->setCurrentPos(0, false);
            setInputEvent(72u);
        } else {
            setInputEvent(66u);
        }
    } else {
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUIBazaarDealSheet::evCtrlShortCut(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

u32 uGUIBazaarDealSheet::evCtrlSelectPage(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

void uGUIBazaarDealSheet::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(8), true);
        play(0.0f);
        initialize();
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIBazaarDealSheet::updateMove);
    }
}

void uGUIBazaarDealSheet::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIBazaarDealSheet::moveInput() {
    if (mpMenuCtrl != nullptr) {
        if (mpMenuCtrl->getFocus()) {
            mpMenuCtrl->execute();
        }
    }
    if (mpPageCtrl != nullptr) {
        if (mpPageCtrl->getFocus()) {
            mNumPageBtn.execute();
            mpPageCtrl->execute();
        }
    }
    if (isBegin()) {
        mCloseButton.execute();
    }
    setPointerPos();
}

void uGUIBazaarDealSheet::setPointerPos() {
    if (mpMenuCtrl != nullptr) {
        if (mpMenuCtrl->getFocus()) {
            u32 tag = mpMenuCtrl->getCurrentTag();
            switch (tag) {
            case MENU_TAG_DEAL_00:
            case MENU_TAG_DEAL_01:
            case MENU_TAG_DEAL_02:
            case MENU_TAG_DEAL_03:
            case MENU_TAG_DEAL_04:
            case MENU_TAG_DEAL_05:
            case MENU_TAG_DEAL_06:
            case MENU_TAG_DEAL_07:
            case MENU_TAG_DEAL_08:
            case MENU_TAG_DEAL_09:
                for (u32 i = 0; i < 5; i++) {
                    if (mDealData[i].mTag == tag) {
                        setPointerPosReq(cGUIUtility::getScreenPos(mDealData[i].mpObjNullPointer));
                        break;
                    }
                }
                break;
            default:
                break;
            }
        }
    }
}

void uGUIBazaarDealSheet::moveEvent() {
    switch (getInputEvent()) {
    case INPUT_EVENT_DECIDE:
    case INPUT_EVENT_SALE_TOUCH_DECIDE:
        eventListCursor();
        eventDecide();
        break;
    case INPUT_EVENT_CANCEL: {
        mpMenuCtrl->setFocus(false);
        mIsCancel = true;
        u32 reqSe = 5;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        break;
    }
    case INPUT_EVENT_LIST_CURSOR:
        eventListCursor();
        break;
    case INPUTEVENT_NUMPAGER_CLICK_L:
    case INPUTEVENT_NUMPAGER_CLICK_R:
    case INPUT_EVENT_PAGE:
        mPageOld = mpPageCtrl->getCurrentPos();
        resetMenuCtrl();
        mFlag.onoff(FLAG_TYPE_UPDATE_LIST, true);
        break;
    case INPUT_EVENT_SHORTCUT: {
        mpMenuCtrl->setFocus(false);
        mIsCancel = true;
        mIsShortCut = true;
        u32 reqSe = 5;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        break;
    }
    default:
        break;
    }
    if (isBegin()) {
        mCloseButton.update();
        (&mSaleBtn)->update();
    }
}

void uGUIBazaarDealSheet::eventDecide() {
    bool isDecide = false;
    u32 tag = mpMenuCtrl->getCurrentTag();
    if (tag == MENU_TAG_SALE) {
        if (mSaleBtn.isEnable()) {
            isDecide = true;
        } else {
            sGUIExt* pGUI = static_cast<sGUIExt*>(sGUI::getInstance());
            pGUI->requestAnnounce(pGUI->getMsgFromIdxInfo(pGUI->getMsgCommonDialog(), 303), 1, nullptr, nullptr, 0, 0, true);
        }
    } else {
        sBazaarManager::cBazaarCharListData* pData = sBazaarManager::getInstance()->getBazaarCharListCtrl()->getBazaarCharListData(tag);
        if (pData != nullptr) {
            switch (pData->getState()) {
            case sBazaarManager::cBazaarCharListData::STATE_EXHIBIT:
            case sBazaarManager::cBazaarCharListData::STATE_TIMEOVER:
                isDecide = true;
                break;
            default:
                break;
            }
        }
    }
    if (isDecide) {
        mpMenuCtrl->setFocus(false);
        mIsDecide = true;
        if (tag == MENU_TAG_SALE) {
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSNDRes, 1, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
        } else {
            u32 reqSe = 4;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        }
    } else {
        mpMenuCtrl->setFocus(true);
        u32 reqSe = 20;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
    }
}

void uGUIBazaarDealSheet::resetMenuCtrl() {
    createMenuTag();
    for (u32 count = 0, i = 1; count < 5; count++, i++) {
        mDealData[count].mTag = mTagList[i];
    }
    u32 pageNum = mListDataMax / 5;
    if (mListDataMax % 5 != 0) {
        pageNum++;
    }
    mpPageCtrl->resetItemNum(pageNum, nullptr, mPageOld);
    if (sBazaarManager::getInstance()->mCharInfoCtrl.mData.mLength > 4u) {
        s32 listTop = 0;
        if (mpPageCtrl != nullptr) {
            listTop = mpPageCtrl->getCurrentPos();
        }
        u32 listNum = 5;
        if (listTop > 0) {
            listNum = mListDataMax - listTop * 5;
        }
        s32 pos = mpMenuCtrl->getCurrentPos();
        if (listNum < static_cast<u32>(pos)) {
            pos = listNum;
        }
        mpMenuCtrl->resetItemNum(listNum + 1, mTagList, pos);
    }
    sBazaarManager::cBazaarCharListCtrl* pListCtrl = &sBazaarManager::getInstance()->mCharInfoCtrl;
    pListCtrl->setSelectNo(mpMenuCtrl->getCurrentTag());
}

void uGUIBazaarDealSheet::updatePtr() {
}

void uGUIBazaarDealSheet::initialize() {
    setObjectMessage(mpObjMsgTop00, getMsg(61), 0u, false);
    setObjectMessage(mpObjMsgTop01, getMsg(62), 0u, false);
        u32 totalSale = 0;
    u32 listNum = 0;
    u32 viewCount = 0;
    sBazaarManager::cBazaarCharListCtrl* pCtrl = sBazaarManager::getInstance()->getBazaarCharListCtrl();
    for (u32 i = 0; i < pCtrl->mData.length(); i++) {
        sBazaarManager::cBazaarCharListData* pData = pCtrl->mData.at(i);
                if (pData != nullptr) {
            if (pData->getState() == sBazaarManager::cBazaarCharListData::STATE_PROCEEDS) {
                totalSale += pData->getProceeds();
                listNum++;
            }
            if (pData->getState() == sBazaarManager::cBazaarCharListData::STATE_EXHIBIT || pData->getState() == sBazaarManager::cBazaarCharListData::STATE_TIMEOVER) {
                if (pData->getState() == sBazaarManager::cBazaarCharListData::STATE_EXHIBIT) {
                    listNum++;
                }
                if (viewCount < 5) {
                    mDealData[viewCount].mpObjNullSale->setVisible(true);
                    setObjectMessage(mDealData[viewCount].mpObjMsgSaleTxt, getMsg(54), 0u, false);
                    viewCount++;
                }
            } else {
                if (viewCount < 5) {
                    mDealData[viewCount].mpObjNullSale->setVisible(false);
                    viewCount++;
                }
            }
        }
    }
    setObjectMessage(mpObjMsgStatusTotalSaleTxt, getMsg(64), 0u, false);
    MtString strTotal;
    cGUIUtility::makeNumberString(strTotal, totalSale, false);
    setObjectMessage(mpObjMsgStatusTotalSaleNum, strTotal.ptr(), 0u, false);
    setObjectMessage(mpObjMsgStatusTotalSaleG, getCmnMsg(10), 0u, false);
    setObjectMessage(mpObjMsgStatusDealTxt, getMsg(63), 0u, false);
    MtString strDeal;
    strDeal.format("%d", listNum);
    setObjectMessage(mpObjMsgStatusDealNum, strDeal.ptr(), 0u, false);
    if (totalSale != 0) {
        mSaleBtn.setEnable(true);
    } else {
        mSaleBtn.setEnable(false);
    }
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->setFocus(true);
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_SALE) {
            mSaleBtn.setFocus(true);
        } else {
            mSaleBtn.setFocus(false);
        }
        mpPageCtrl->setFocus(true);
        sBazaarManager::cBazaarCharListCtrl* pListCtrl = sBazaarManager::getInstance()->getBazaarCharListCtrl();
        pListCtrl->setSelectNo(mpMenuCtrl->getCurrentTag());
    }
    for (u32 i = 0; i < 5; i++) {
        setInstanceExecuteTree(mDealData[i].mpInstDealNull, true);
    }
    resetMenuCtrl();
    mCurrentOld = MENU_TAG_NUM;
    mFlag.onoff(FLAG_TYPE_UPDATE_LIST, true);
    updateDealList();
}

void uGUIBazaarDealSheet::updateMove() {
    updateDealList();
    mDealData[0].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mDealData[1].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mDealData[2].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mDealData[3].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mDealData[4].mItemIcon.uGUIBase::cReferenceUIIconItem::update();
    mNumPageBtn.uGUIBase::cReferenceUINumPager::update();
    mButtonGuide.uGUIBase::cReferenceUIBtnGuide::update();
}

void uGUIBazaarDealSheet::updateDealList() {
    if (!mFlag.check(FLAG_TYPE_UPDATE_LIST)) { return; }
    if (mpMenuCtrl == nullptr) { return; }
    mFlag.onoff(FLAG_TYPE_UPDATE_LIST, false);
    s32 listTop = mpPageCtrl != nullptr ? mpPageCtrl->getCurrentPos() : 0;
    if (listTop > 0) { listTop *= 5; }
    mCurrentOld = mpMenuCtrl->getCurrentTag();
    u32 currentTag = mpMenuCtrl->getCurrentTag();
    u32 currentPos = 0;
    if (currentTag == MENU_TAG_SALE) { currentPos = 5; }
    else {
        u32 count = 0;
        for (u32 i = 1; i < 6; i++, count++) {
            if (currentTag == mTagList[i]) { currentPos = count; break; }
        }
    }
    u32 listMax = mListDataMax;
    u32 pageNum = listMax / 5;
    if (listMax % 5 != 0) { pageNum++; }
    mNumPageBtn.setVisible(true);
    mpPageCtrl->resetItemNum(pageNum, nullptr, mPageOld);
    mNumPageBtn.setOwnerCtrl(mpPageCtrl);
    if (listTop >= static_cast<s32>(pageNum * 5)) { listTop = 0; }
    for (u32 i = 0; i < 5; i++) {
        sBazaarManager::cBazaarCharListData* pData = nullptr;
        if (listTop + i < listMax) {
            u32 listNo = mTagList[i + 1];
            if (listNo < sBazaarManager::getInstance()->mCharInfoCtrl.mData.length()) {
                pData = sBazaarManager::getInstance()->mCharInfoCtrl.mData.at(listNo);
            }
        }
        u8 state = sBazaarManager::cBazaarCharListData::STATE_NONE;
        rItemList::rItemParam* prItemParam = nullptr;
        if (pData == nullptr) { setInstanceVisibleTree(mDealData[i].mpInstDealNull, false); }
        else {
            setInstanceVisibleTree(mDealData[i].mpInstDealNull, true);
            prItemParam = pData->getItemParam();
            state = pData->mState;
            pData->calcElapsedTime();
        }
        if (currentPos == i) {
            if (state == sBazaarManager::cBazaarCharListData::STATE_LOCK) { mDealData[i].mpInstAnimDealList->setSequenceId(1000006); }
            else if (state == sBazaarManager::cBazaarCharListData::STATE_PROCEEDS) { mDealData[i].mpInstAnimDealList->setSequenceId(1000009); }
            else if (state == sBazaarManager::cBazaarCharListData::STATE_NONE) { mDealData[i].mpInstAnimDealList->setSequenceId(1000011); }
            else { mDealData[i].mpInstAnimDealList->setSequenceId(4); }
        } else {
            if (state == sBazaarManager::cBazaarCharListData::STATE_LOCK) { mDealData[i].mpInstAnimDealList->setSequenceId(7); }
            else if (state == sBazaarManager::cBazaarCharListData::STATE_PROCEEDS) { mDealData[i].mpInstAnimDealList->setSequenceId(1000008); }
            else if (state == sBazaarManager::cBazaarCharListData::STATE_NONE) { mDealData[i].mpInstAnimDealList->setSequenceId(1000010); }
            else { mDealData[i].mpInstAnimDealList->setSequenceId(1); }
        }
        switch (state) {
        case sBazaarManager::cBazaarCharListData::STATE_NONE:
            setObjectMessage(mDealData[i].mpObjMsgInfoTxt, getMsg(66), 0, false);
            mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(false);
            mDealData[i].mpObjMsgDate->setVisible(false);
            mDealData[i].mpObjTexIcon->setVisible(false);
            mDealData[i].mpObjNullItem->setVisible(false);
            mDealData[i].mpObjNullSale->setVisible(false);
            mDealData[i].mpObjNullInfo->setVisible(true);
            mDealData[i].mpObjNullProfit->setVisible(false);
            break;
        case sBazaarManager::cBazaarCharListData::STATE_EXHIBIT: {
            setObjectMessage(mDealData[i].mpObjMsgDate, pData->getElapsedTimeStr(), 0, false);
            if (prItemParam != nullptr) {
                mDealData[i].mItemIcon.setIconFromParam(prItemParam);
                mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(true);
                setObjectMessage(mDealData[i].mpObjMsgCate, getMsg(getGmdToCategory(pData->getItemParam())), 0, false);
                setObjectMessage(mDealData[i].mpObjMsgName, pData->getItemParam()->getItemName(), 0, false);
            } else { mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(false); }
            MtString strNum; MtString strNum2; MtString strNum3;
            cGUIUtility::makeNumberString(strNum2, pData->mNum, false);
            cGUIUtility::makeNumberString(strNum3, pData->getPrice(), false);
            strNum.format("%s:%sx%s", getMsg(54), strNum2.ptr(), strNum3.ptr());
            setObjectMessage(mDealData[i].mpObjMsgSaleTxt, strNum.ptr(), 0, false);
            setObjectMessage(mDealData[i].mpObjMsgSaleNum, getCmnMsg(10), 0, false);
            MtString strGoldNum;
            cGUIUtility::makeNumberString(strGoldNum, pData->mNum * pData->getPrice(), false);
            setObjectMessage(mDealData[i].mpObjMsgGoldNum, strGoldNum.ptr(), 0, false);
            setObjectMessage(mDealData[i].mpObjMsgGoldG, getCmnMsg(10), 0, false);
            mDealData[i].mpObjMsgDate->setVisible(true);
            setDateColor(mDealData[i].mpObjMsgDate, pData->getColorType());
            mDealData[i].mpObjTexIcon->setCurrentFrame(1.0f, true);
            mDealData[i].mpObjTexIcon->setVisible(true);
            mDealData[i].mpObjNullItem->setVisible(true);
            mDealData[i].mpObjNullSale->setVisible(true);
            mDealData[i].mpObjNullInfo->setVisible(false);
            mDealData[i].mpObjNullProfit->setVisible(false);
            break;
        }
        case sBazaarManager::cBazaarCharListData::STATE_TIMEOVER: {
            setObjectMessage(mDealData[i].mpObjMsgDate, pData->getElapsedTimeStr(), 0, false);
            if (pData->getItemParam() != nullptr) {
                mDealData[i].mItemIcon.setIconFromParam(prItemParam);
                mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(true);
                setObjectMessage(mDealData[i].mpObjMsgCate, getMsg(getGmdToCategory(pData->getItemParam())), 0, false);
                setObjectMessage(mDealData[i].mpObjMsgName, pData->getItemParam()->getItemName(), 0, false);
            } else { mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(false); }
            MtString strNum; MtString strNum2; MtString strNum3;
            cGUIUtility::makeNumberString(strNum2, pData->mNum, false);
            cGUIUtility::makeNumberString(strNum3, pData->getPrice(), false);
            strNum.format("%s:%sx%s", getMsg(54), strNum2.ptr(), strNum3.ptr());
            setObjectMessage(mDealData[i].mpObjMsgSaleTxt, strNum.ptr(), 0, false);
            setObjectMessage(mDealData[i].mpObjMsgSaleNum, getCmnMsg(10), 0, false);
            MtString strGoldNum;
            cGUIUtility::makeNumberString(strGoldNum, pData->mNum * pData->getPrice(), false);
            setObjectMessage(mDealData[i].mpObjMsgGoldNum, strGoldNum.ptr(), 0, false);
            setObjectMessage(mDealData[i].mpObjMsgGoldG, getCmnMsg(10), 0, false);
            mDealData[i].mpObjMsgDate->setVisible(true);
            setDateColor(mDealData[i].mpObjMsgDate, pData->getColorType());
            mDealData[i].mpObjTexIcon->setCurrentFrame(2.0f, true);
            mDealData[i].mpObjTexIcon->setVisible(true);
            mDealData[i].mpObjNullItem->setVisible(true);
            mDealData[i].mpObjNullSale->setVisible(true);
            mDealData[i].mpObjNullInfo->setVisible(false);
            mDealData[i].mpObjNullProfit->setVisible(false);
            break;
        }
        case sBazaarManager::cBazaarCharListData::STATE_PROCEEDS: {
            MtString strGoldNum;
            setMsgAnalyzerWork(0, "");
            setObjectMessage(mDealData[i].mpObjMsgProfitTxt, getMsg(70), 0, false);
            cGUIUtility::makeNumberString(strGoldNum, pData->getProceeds(), false);
            setObjectMessage(mDealData[i].mpObjMsgProfitNum, strGoldNum.ptr(), 0, false);
            setObjectMessage(mDealData[i].mpObjMsgProfitNumG, getCmnMsg(10), 0, false);
            mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(false);
            mDealData[i].mpObjMsgDate->setVisible(false);
            mDealData[i].mpObjTexIcon->setVisible(false);
            mDealData[i].mpObjNullItem->setVisible(false);
            mDealData[i].mpObjNullSale->setVisible(false);
            mDealData[i].mpObjNullInfo->setVisible(false);
            mDealData[i].mpObjNullProfit->setVisible(true);
            break;
        }
        case sBazaarManager::cBazaarCharListData::STATE_LOCK:
            setMsgAnalyzerWork(0, pData->getElapsedTimeStr());
            setObjectMessage(mDealData[i].mpObjMsgInfoTxt, getMsg(67), 0, false);
            mDealData[i].mItemIcon.uGUIBase::cReferenceUIIconItem::setVisible(false);
            mDealData[i].mpObjMsgDate->setCurrentFrame(0.0f, true);
            mDealData[i].mpObjMsgDate->setVisible(false);
            mDealData[i].mpObjNullItem->setVisible(false);
            mDealData[i].mpObjNullSale->setVisible(false);
            mDealData[i].mpObjNullInfo->setCurrentFrame(1.0f, true);
            mDealData[i].mpObjNullProfit->setVisible(false);
            break;
        }
    }
}

void uGUIBazaarDealSheet::begin() {
    replacePriority(11u);
    mIsBegin = true;
    mIsShortCut = false;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarDealSheet::updateInit);
}

void uGUIBazaarDealSheet::hide() {
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->setFocus(false);
        setWindowActive(false);
        mPageOld = 0;
        mpPageCtrl->setCurrentPos(0, false);
        mpMenuCtrl->setCurrentPos(0, false);
        mNumPageBtn.mNum = 0;
        mNumPageBtn.changeString();
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5980) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5980)) | 1;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mIsBegin = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarDealSheet::updateWait);
    } else {
        setWindowActive(false);
        mPageOld = 0;
        mpPageCtrl->setCurrentPos(0, false);
        mpMenuCtrl->setCurrentPos(0, false);
        mNumPageBtn.mNum = 0;
        mNumPageBtn.changeString();
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5980) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 5980)) | 1;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mIsBegin = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarDealSheet::updateWait);
    }
}

void uGUIBazaarDealSheet::updateWait() {
}

void uGUIBazaarDealSheet::stay() {
    if (mpMenuCtrl != nullptr) {
        mpMenuCtrl->setFocus(false);
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->setFocus(false);
    }
    setWindowActive(false);
    mIsBegin = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarDealSheet::updateWait);
}

u32 uGUIBazaarDealSheet::getSelectNo() {
    u32 v0_1 = mCurrentOld;
    unsigned int i0_2 = 0;
    for (u32* v0_3 = &mDealData[0].mTag; i0_2 <= 4u; i0_2 += 1u, v0_3 += 140) {
        if ((*v0_3) == v0_1) {
            return i0_2;
        }
    }
    return 0;
}

u32 uGUIBazaarDealSheet::getSelectTag() {
    return mCurrentOld;
}

s32 uGUIBazaarDealSheet::getSelectBazaarListIdx() {
    return static_cast<s32>((mCurrentOld == 10) ? 0xFFFFFFFFu : mCurrentOld);
}

bool uGUIBazaarDealSheet::sortByCustomSort(const uGUIBazaarDealSheet::cListData* src, const uGUIBazaarDealSheet::cListData* dst, u32 param) {
    if (param != 0) {
        if (dst->mSortState < src->mSortState) {
            return false;
        }
    } else {
        if (src->mSortState < dst->mSortState) {
            return false;
        }
    }
    return true;
}

const MtDTI& uGUIBazaarDealSheet::getDTI() const {
    return uGUIBazaarDealSheet::DTI;
}

const MtDTI& uGUIBazaarDealSheet::cDealData::getDTI() const {
    return uGUIBazaarDealSheet::cDealData::DTI;
}

const MtDTI& uGUIBazaarDealSheet::cListData::getDTI() const {
    return uGUIBazaarDealSheet::cListData::DTI;
}

inline uGUIBazaarDealSheet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarDealSheet::MyDTI uGUIBazaarDealSheet::DTI("uGUIBazaarDealSheet", &::uGUIBase::DTI, 6032ul, 0u, 0u);

inline uGUIBazaarDealSheet::cListData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarDealSheet::cListData::MyDTI uGUIBazaarDealSheet::cListData::DTI("uGUIBazaarDealSheet::cListData", &::MtObject::DTI, 16ul, 0u, 0u);

inline uGUIBazaarDealSheet::cDealData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarDealSheet::cDealData::MyDTI uGUIBazaarDealSheet::cDealData::DTI("uGUIBazaarDealSheet::cDealData", &::MtObject::DTI, 560ul, 0u, 0u);

template MtTypedArray<uGUIBazaarDealSheet::cListData>::~MtTypedArray();

