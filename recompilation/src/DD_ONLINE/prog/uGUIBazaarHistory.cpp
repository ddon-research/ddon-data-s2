// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIBazaarHistory.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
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

inline uGUIBazaarHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarHistory::MyDTI uGUIBazaarHistory::DTI("uGUIBazaarHistory", &::uGUIBase::DTI, 3152ul, 0u, 0u);

inline uGUIBazaarHistory::cItemHistory::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarHistory::cItemHistory::MyDTI uGUIBazaarHistory::cItemHistory::DTI("uGUIBazaarHistory::cItemHistory", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* uGUIBazaarHistory::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarHistory;
}

void* uGUIBazaarHistory::operator new(size_t sz, u32 align) {
    return uGUIBazaarHistory::getAllocator()->memAlloc(sz, align, uGUIBazaarHistory::DTI.getID());
}

MtObject* uGUIBazaarHistory::cItemHistory::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarHistory::cItemHistory;
}

uGUIBazaarHistory::uGUIBazaarHistory() : uGUIBase(0u, false) {
    mBaseF = mBaseF | 64u;
    mpSNDRes = nullptr;
    mpGMDRes = nullptr;
    mpGUIRes = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
    mFocus = false;
    mpCtrl = nullptr;
    mStay = false;
    mpObjMsgHeader03 = nullptr;
    mpObjMsgHeader02 = nullptr;
    mpObjMsgHeader01 = nullptr;
    mpObjMsgHeader00 = nullptr;
    mpObjMsgTitle = nullptr;
    mListNum = 0;
    mItemNo = 0;
    mMode = 0;
    mListType = 0;
}

uGUIBazaarHistory::~uGUIBazaarHistory() {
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

void uGUIBazaarHistory::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "開始", static_cast<MT_MFUNC>(&::uGUIBazaarHistory::begin), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarHistory::hide), 0u);
}

void uGUIBazaarHistory::begin() {
    replacePriority(11u);
    mFocus = true;
    mpCtrl->setFocus(true);
    (&mBtnGuide)->setFocus(true);
    mStay = false;
    mIsBegin = true;
    mListType = 1;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateInit);
}

void uGUIBazaarHistory::hide() {
    mFocus = false;
    mpCtrl->setFocus(false);
    (&mBtnGuide)->setFocus(false);
    mStay = false;
    mIsBegin = false;
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateWait);
}

bool uGUIBazaarHistory::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_BAZZARINFO_GUI"), 129u, 1418994382l))) == nullptr)) {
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

void uGUIBazaarHistory::move() {
    this->uGUIBase::move();
}

void uGUIBazaarHistory::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPlay(true);
        setDraw(false);
        cGUIInstance* pInst = getInstance(104, false);
        applyCast(mpObjMsgTitle, getObjectFromId(pInst, 2));
        pInst = getInstance(105, false);
        applyCast(mpObjMsgHeader00, getObjectFromId(pInst, 3));
        applyCast(mpObjMsgHeader01, getObjectFromId(pInst, 7));
        applyCast(mpObjMsgHeader02, getObjectFromId(pInst, 10));
        applyCast(mpObjMsgHeader03, getObjectFromId(pInst, 15));
        const f32 selListH = getVariableInitParamS32FromId(17);
        cGUIInstance* pInstOrg = getInstance(107, false);
        for (s32 i = 0; i < 10; i++) {
            cItemHistory* pItemHistory = &mItemHistory[i];
            applyCast(pItemHistory->mpInstHistory, ManageDuplicateAuto(getInstance(107, false)));
            copyInstanceExecuteTree(getInstance(106, false), pItemHistory->mpInstHistory);
            setInstanceVisibleTree(pItemHistory->mpInstHistory, false);
            pItemHistory->mpInstHistory->setPositionY(static_cast<cGUIInstNull*>(pInstOrg)->getPositionY() + i * selListH);
            applyCast(pItemHistory->mpObjMsgPrice, pItemHistory->mpInstHistory->getObjectFromId(3));
            applyCast(pItemHistory->mpObjMsgPriceG, pItemHistory->mpInstHistory->getObjectFromId(5));
            applyCast(pItemHistory->mpObjMsgNum, pItemHistory->mpInstHistory->getObjectFromId(11));
            applyCast(pItemHistory->mpObjMsgDate, pItemHistory->mpInstHistory->getObjectFromId(14));
            applyCast(pItemHistory->mpObjMsgTotalPrice, pItemHistory->mpInstHistory->getObjectFromId(16));
            applyCast(pItemHistory->mpObjMsgTotalPriceG, pItemHistory->mpInstHistory->getObjectFromId(17));
        }
        setInstanceVisibleTree(pInstOrg, false);
        setInstanceExecuteTree(pInstOrg, false);
        mpCtrl = createControl<cControl>(2, nullptr, 2);
        if (mpCtrl != nullptr) {
            mpCtrl->setMessageEvent(&uGUIBazaarHistory::evCtrlTopBtn, static_cast<nGUIExt::MSG_REASON>(7), nullptr);
            mpCtrl->setFocus(false);
        }
        pInst = getInstance(132, false);
        mBtnGuide.setup(this, pInst, 0.0f);
        mBtnGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
        setPlayingFlow(getFlow(6), true);
        play(0.0f);
        setNextFunc(&uGUIBazaarHistory::updateInit);
    }
}

u32 uGUIBazaarHistory::evCtrlTopBtn(cControl::Message* msg) {
    mpCtrl->setFocus(false);
    mListType = static_cast<u32>(mListType == 0);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSNDRes, 12u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarHistory::updateChange);
    return 0;
}

void uGUIBazaarHistory::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(6), true);
        play(0.0f);
        if (mMode != 0) {
            mpCtrl->setFocus(true);
        } else {
            mpCtrl->setFocus(false);
        }
        initialize();
        setVisible(true);
        setDraw(true);
        setNextFunc(&uGUIBazaarHistory::updateChange);
    }
}

void uGUIBazaarHistory::kill() {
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

void uGUIBazaarHistory::moveInput() {
    if (!mpCtrl->getFocus()) {
        return;
    }
    mpCtrl->execute();
}

void uGUIBazaarHistory::moveEvent() {
}

void uGUIBazaarHistory::updatePtr() {
}

void uGUIBazaarHistory::initialize() {
    cGUIObjMessage* t0 = mpObjMsgTitle;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 51u), 0u, false);
    cGUIObjMessage* t1 = mpObjMsgHeader00;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 53u), 0u, false);
    cGUIObjMessage* t2 = mpObjMsgHeader01;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 41u), 0u, false);
    cGUIObjMessage* t3 = mpObjMsgHeader02;
    setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 54u), 0u, false);
    cGUIObjMessage* t4 = mpObjMsgHeader03;
    setObjectMessage(static_cast<cGUIObject*>(t4), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 42u), 0u, false);
    mListNum = -1;
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[0].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[0].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[1].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[1].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[2].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[2].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[3].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[3].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[4].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[4].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[5].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[5].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[6].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[6].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[7].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[7].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[8].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[8].mpInstHistory), false);
    setInstanceVisibleTree(static_cast<cGUIInstance*>(mItemHistory[9].mpInstHistory), false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(mItemHistory[9].mpInstHistory), false);
}

void uGUIBazaarHistory::updateChange() {
    if (mListType == LIST_TYPE_TRADE) {
        switch (sBazaarManager::getInstance()->getGetAnExhibitItemHistoryReqResult()) {
        case sBazaarManager::GET_ANEXHIBIT_ITEM_HISTORY_REQ_RESULT_NONE:
            sBazaarManager::getInstance()->reqGetAnExhibitItemHistory(mItemNo);
            break;
        case sBazaarManager::GET_ANEXHIBIT_ITEM_HISTORY_REQ_RESULT_SUCCESS:
        case sBazaarManager::GET_ANEXHIBIT_ITEM_HISTORY_REQ_RESULT_ERROR:
            mListNum = -1;
            if (mMode == MODE_TYPE_PURCHASE) {
                mpCtrl->setFocus(false);
            } else {
                mpCtrl->setFocus(true);
            }
            setNextFunc(&uGUIBazaarHistory::updateMove);
            break;
        default:
            break;
        }
    } else {
        switch (sBazaarManager::getInstance()->getResultAnExhibitItemInfo()) {
        case sBazaarManager::GET_ANEXHIBIT_ITEM_INFO_REQ_RESULT_NONE:
            sBazaarManager::getInstance()->reqGetAnExhibitItemInfo(mItemNo);
            break;
        case sBazaarManager::GET_ANEXHIBIT_ITEM_INFO_REQ_RESULT_SUCCESS:
        case sBazaarManager::GET_ANEXHIBIT_ITEM_INFO_REQ_RESULT_ERROR:
            mListNum = -1;
            if (mMode == MODE_TYPE_PURCHASE) {
                mpCtrl->setFocus(false);
            } else {
                mpCtrl->setFocus(true);
            }
            setNextFunc(&uGUIBazaarHistory::updateMove);
            break;
        default:
            break;
        }
    }
}

void uGUIBazaarHistory::updateMove() {
    if (mListType == 1) {
        updateTradeList();
    } else {
        updateExhibitList();
    }
}

void uGUIBazaarHistory::updateTradeList() {
    u32 listTop = 0;
    u32 listMax = sBazaarManager::getInstance()->getBazaarItemInfoCtrl()->mItemHistory.length();
    if (mListNum >= 0 && listMax == mListNum) {
        return;
    }
    if (mMode == MODE_TYPE_PURCHASE) {
        mBtnGuide.setVisible(false);
    } else {
        mBtnGuide.setVisible(true);
    }
    setObjectMessage(mpObjMsgTitle, getMsg(51), 0, false);
    mListNum = listMax;
    for (u32 i = 0; i < HISTORY_LIST_NUM; i++) {
        sBazaarManager::cBazaarItemHistoryData* pData = nullptr;
        if (i < listMax) {
            pData = sBazaarManager::getInstance()->getBazaarItemInfoCtrl()->mItemHistory.at(listTop + i);
        }
        if (pData == nullptr) {
            setInstanceVisibleTree(mItemHistory[i].mpInstHistory, false);
            setInstanceExecuteTree(mItemHistory[i].mpInstHistory, false);
        } else {
            setInstanceVisibleTree(mItemHistory[i].mpInstHistory, true);
            setInstanceExecuteTree(mItemHistory[i].mpInstHistory, true);
            MtString strTotalPrice;
            MtString strPrice;
            MtString strNum;
            MtString strDate;
            u32 price = pData->getPrice();
            u16 num = pData->mNum;
            MtTime rTime(pData->getCreated());
            cGUIUtility::makeNumberString(strPrice, price, false);
            cGUIUtility::makeNumberString(strNum, num, false);
            cGUIUtility::makeDateString(rTime, strDate);
            cGUIUtility::makeNumberString(strTotalPrice, price * num, false);
            setObjectMessage(mItemHistory[i].mpObjMsgPrice, strPrice.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgPriceG, getCmnMsg(10), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgNum, strNum.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgDate, strDate.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgTotalPrice, strTotalPrice.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgTotalPriceG, getCmnMsg(10), 0, false);
        }
    }
}

void uGUIBazaarHistory::updateExhibitList() {
    u32 listTop = 0;
    u32 listMax = sBazaarManager::getInstance()->getBazaarItemInfoCtrl()->mItemInfo.length();
    if (mListNum >= 0 && listMax == mListNum) {
        return;
    }
    if (mMode == MODE_TYPE_PURCHASE) {
        mBtnGuide.setVisible(false);
    } else {
        mBtnGuide.setVisible(true);
    }
    setObjectMessage(mpObjMsgTitle, getMsg(52), 0, false);
    mListNum = listMax;
    for (u32 i = 0; i < 10; i++) {
        sBazaarManager::cBazaarItemInfoData* pData = nullptr;
        if (i + listTop < listMax) {
            pData = sBazaarManager::getInstance()->getBazaarItemInfoCtrl()->mItemInfo.at(i + listTop);
        }
        if (pData == nullptr) {
            setInstanceVisibleTree(mItemHistory[i].mpInstHistory, false);
            setInstanceExecuteTree(mItemHistory[i].mpInstHistory, false);
        } else {
            setInstanceVisibleTree(mItemHistory[i].mpInstHistory, true);
            setInstanceExecuteTree(mItemHistory[i].mpInstHistory, true);
            MtString strTotalPrice;
            MtString strPrice;
            MtString strNum;
            MtString strDate;
            u32 price = pData->getPrice();
            u16 num = pData->getNum();
            MtTime rTime(pData->getTime());
            cGUIUtility::makeNumberString(strPrice, price, false);
            strNum.format("%d", num);
            cGUIUtility::makeDateString(rTime, strDate);
            cGUIUtility::makeNumberString(strTotalPrice, price * num, false);
            setObjectMessage(mItemHistory[i].mpObjMsgPrice, strPrice.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgPriceG, getCmnMsg(10), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgNum, strNum.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgDate, strDate.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgTotalPrice, strTotalPrice.ptr(), 0, false);
            setObjectMessage(mItemHistory[i].mpObjMsgTotalPriceG, getCmnMsg(10), 0, false);
        }
    }
}

void uGUIBazaarHistory::updateWait() {
}

const MtDTI& uGUIBazaarHistory::getDTI() const {
    return uGUIBazaarHistory::DTI;
}

const MtDTI& uGUIBazaarHistory::cItemHistory::getDTI() const {
    return uGUIBazaarHistory::cItemHistory::DTI;
}

