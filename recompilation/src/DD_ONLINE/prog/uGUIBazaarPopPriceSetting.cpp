// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBazaarPopPriceSetting.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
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
#include "rItemList.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBazaarPopPriceSetting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopPriceSetting::MyDTI uGUIBazaarPopPriceSetting::DTI("uGUIBazaarPopPriceSetting", &::uGUIBase::DTI, 4384ul, 0u, 0u);

alignas(4) unsigned char uGUIBazaarPopPriceSetting_mMenuTag_bytes[12] __asm__("_ZN25uGUIBazaarPopPriceSetting8mMenuTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIBazaarPopPriceSetting_mDecideTag_bytes[8] __asm__("_ZN25uGUIBazaarPopPriceSetting10mDecideTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00};

inline uGUIBazaarPopPriceSetting::cItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopPriceSetting::cItemData::MyDTI uGUIBazaarPopPriceSetting::cItemData::DTI("uGUIBazaarPopPriceSetting::cItemData", &::MtObject::DTI, 416ul, 0u, 0u);

MtObject* uGUIBazaarPopPriceSetting::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopPriceSetting;
}

void* uGUIBazaarPopPriceSetting::operator new(size_t sz, u32 align) {
    return uGUIBazaarPopPriceSetting::getAllocator()->memAlloc(sz, align, uGUIBazaarPopPriceSetting::DTI.getID());
}

MtObject* uGUIBazaarPopPriceSetting::cItemData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopPriceSetting::cItemData;
}

uGUIBazaarPopPriceSetting::uGUIBazaarPopPriceSetting() : uGUIBase(5u, false) {
    orBaseF(BASEF_WINDOW);
    mpGUIRes = nullptr;
    mpGMDRes = nullptr;
    mpObjMsgTitle = nullptr;
    mpObjMsgTitleSub = nullptr;
    mpObjMsgPriceGold = nullptr;
    mpObjMsgPriceGoldTxt = nullptr;
    mpObjMsgPriceNum = nullptr;
    mpObjMsgPriceNumGold = nullptr;
    mpObjMsgPriceRestrict = nullptr;
    mpObjMsgNumRestrict = nullptr;
    mpObjMsgTotalPriceNum = nullptr;
    mpObjMsgTotalPriceSymbol = nullptr;
    mpItemParam = nullptr;
    mBagItemNum = 0;
    mRePriceNum = 0;
    mpDecToCanCtrl = nullptr;
    mpMenuCtrl = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
    mMode = 0;
    mFocus = false;
    mStay = false;
    mIsCancel = false;
    mIsDecide = false;
    mPrice = 0;
    mItemNum = 0;
    memset(&mTblGuide[0], 0, sizeof(mTblGuide));
}

uGUIBazaarPopPriceSetting::~uGUIBazaarPopPriceSetting() {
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

void uGUIBazaarPopPriceSetting::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "開始", static_cast<MT_MFUNC>(&::uGUIBazaarPopPriceSetting::begin), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarPopPriceSetting::hide), 0u);
}

void uGUIBazaarPopPriceSetting::begin() {
    replacePriority(11u);
    mFocus = true;
    mIsBegin = true;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopPriceSetting::updateInit);
}

void uGUIBazaarPopPriceSetting::hide() {
    setWindowActive(false);
    mGoldBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
    mNumBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
    mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mFocus = false;
    mStay = false;
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    mIsBegin = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopPriceSetting::updateWait);
}

bool uGUIBazaarPopPriceSetting::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_PRICESETTING_GUI"), 129u, 1449020412l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarPopPriceSetting::move() {
    mIsCancel = false;
    mIsDecide = false;
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIBazaarPopPriceSetting::setup() {
    DDON_STUB("uGUIBazaarPopPriceSetting::setup")
    /* stub */
}

u32 uGUIBazaarPopPriceSetting::evCtrlDecSelectMenu(cControl::Message* msg) {
    setInputEvent(INPUT_EVENT_MOVE_SELECT);
    switch (msg->pSender->getCurrentTag()) {
    case MENU_TAG_SELECT_DECIDE:
        mDecideBtn.setFocus(true);
        mCancelBtn.setFocus(false);
        break;
    case MENU_TAG_SELECT_CANCEL:
        mDecideBtn.setFocus(false);
        mCancelBtn.setFocus(true);
        break;
    }
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlDecideMenu(cControl::Message* msg) {
    if (msg->pSender == mpDecToCanCtrl) {
        mpMenuCtrl->setFocus(false);
        mpDecToCanCtrl->setFocus(false);
        mpMenuCtrl->setCurrentPos(MENU_TAG_DEC_TO_CAN, false);
        mGoldBoxBtn.setFocus(false);
        mNumBoxBtn.setFocus(false);
        if (mpDecToCanCtrl != nullptr) {
            mpDecToCanCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpDecToCanCtrl->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
            mDecideBtn.setFocus(true);
            mCancelBtn.setFocus(false);
        } else {
            mDecideBtn.setFocus(false);
            mCancelBtn.setFocus(true);
        }
        if (mpDecToCanCtrl->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
            setInputEvent(INPUT_EVENT_DECIDE);
        } else {
            setInputEvent(INPUT_EVENT_CANCEL);
        }
    } else if (msg->pSender->getCurrentTag() == MENU_TAG_DEC_TO_CAN) {
        mpMenuCtrl->setFocus(false);
        mpDecToCanCtrl->setFocus(false);
        if (mpDecToCanCtrl->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
            setInputEvent(INPUT_EVENT_DECIDE);
        } else {
            setInputEvent(INPUT_EVENT_CANCEL);
        }
    }
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlSelectMenu(cControl::Message* msg) {
    switch (msg->pSender->getCurrentTag()) {
    case MENU_TAG_GOLD_SELECT:
        setInputEvent(INPUT_EVENT_MOVE_SELECT);
        if (msg->reason == nGUIExt::TRG_LEFT || (msg->reason == nGUIExt::MOUSE_LCLICK && msg->click_vol == 0)) {
            mGoldBoxBtn.pushLArrow(-1);
        } else if (msg->reason == nGUIExt::TRG_RIGHT || (msg->reason == nGUIExt::MOUSE_LCLICK && msg->click_vol == 1)) {
            mGoldBoxBtn.pushRArrow(1);
        }
        mGoldBoxBtn.setFocus(true);
        mNumBoxBtn.setFocus(false);
        mDecideBtn.setFocus(false);
        mCancelBtn.setFocus(false);
        if (mpDecToCanCtrl != nullptr) {
            mpDecToCanCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (msg->reason == nGUIExt::MOUSE_LCLICK && msg->click_vol == 2) {
            eventDirectSetting(MENU_TAG_GOLD_SELECT);
        }
        break;
    case MENU_TAG_NUM_SELECT:
        setInputEvent(INPUT_EVENT_MOVE_SELECT);
        if (mMode == MODE_EXHIBIT) {
            if (msg->reason == nGUIExt::TRG_LEFT || (msg->reason == nGUIExt::MOUSE_LCLICK && msg->click_vol == 0)) {
                mNumBoxBtn.pushLArrow(-1);
            } else if (msg->reason == nGUIExt::TRG_RIGHT || (msg->reason == nGUIExt::MOUSE_LCLICK && msg->click_vol == 1)) {
                mNumBoxBtn.pushRArrow(1);
            }
        }
        mGoldBoxBtn.setFocus(false);
        mNumBoxBtn.setFocus(true);
        mDecideBtn.setFocus(false);
        mCancelBtn.setFocus(false);
        if (mpDecToCanCtrl != nullptr) {
            mpDecToCanCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (msg->reason == nGUIExt::MOUSE_LCLICK && msg->click_vol == 2) {
            eventDirectSetting(MENU_TAG_NUM_SELECT);
        }
        break;
    case MENU_TAG_DEC_TO_CAN:
        if (msg->reason != nGUIExt::TRG_LEFT && msg->reason != nGUIExt::TRG_RIGHT) {
            setInputEvent(INPUT_EVENT_MOVE_SELECT);
        }
        mGoldBoxBtn.setFocus(false);
        mNumBoxBtn.setFocus(false);
        if (mpDecToCanCtrl != nullptr) {
            mpDecToCanCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            if (mpDecToCanCtrl->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
                mDecideBtn.setFocus(true);
                mCancelBtn.setFocus(false);
            } else {
                mDecideBtn.setFocus(false);
                mCancelBtn.setFocus(true);
            }
        } else {
            mDecideBtn.setFocus(false);
            mCancelBtn.setFocus(false);
        }
        break;
    }
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlCancelMenu(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlStartMenu(cControl::Message* msg) {
    eventDirectSetting(mpMenuCtrl->getCurrentTag());
    return 0;
}

void uGUIBazaarPopPriceSetting::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(7), true);
        play(0.0f);
        initialize();
        setVisible(true);
        setDraw(true);
        u32 reqSe = 0;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(reqSe, 9);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIBazaarPopPriceSetting::updateMove);
    }
}

void uGUIBazaarPopPriceSetting::moveInput() {
    if (!mFocus) {
        return;
    }
    
    mGoldBoxBtn.moveInput();
    mNumBoxBtn.moveInput();
    
    if (mpMenuCtrl != nullptr && mpMenuCtrl->getFocus()) {
        mpMenuCtrl->execute();
    }
    if (mpDecToCanCtrl != nullptr && mpDecToCanCtrl->getFocus()) {
        mpDecToCanCtrl->execute();
    }
    
    static_cast<cReferenceUIBase*>(&mDecideBtn)->update();
    static_cast<cReferenceUIBase*>(&mCancelBtn)->update();
    
    s32 nowGold = mGoldBoxBtn.getNum();
    s32 nowItemNum = mNumBoxBtn.getNum();
    if (mPrice != nowGold || mItemNum != nowItemNum) {
        MtString strNum;
        cGUIUtility::makeNumberString(strNum, nowGold * nowItemNum, false);
        setObjectMessage(mpObjMsgTotalPriceNum, strNum.ptr(), 0u, false);
        mPrice = mGoldBoxBtn.getNum();
        mItemNum = mNumBoxBtn.getNum();
    }
}

void uGUIBazaarPopPriceSetting::moveEvent() {
    if (getInputEvent() == 67) {
        mIsCancel = true;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    } else {
        if (getInputEvent() == 66) {
            mIsDecide = true;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
        }
    }
    mGoldBoxBtn.moveEvent();
    mNumBoxBtn.moveEvent();
}

void uGUIBazaarPopPriceSetting::kill() {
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

void uGUIBazaarPopPriceSetting::updatePtr() {
}

void uGUIBazaarPopPriceSetting::initialize() {
    mpMenuCtrl->clearMouseTouchList();
    setObjectMessage(mpObjMsgTitle, getMsg(55), 0, false);
    setObjectMessage(mpObjMsgTitleSub, getMsg(57), 0, false);
    sBazaarManager::cBazaarItemPrimLimit* pCtrl = &sBazaarManager::getInstance()->mItemPrimCtrl;
    s32 goldMin = pCtrl->getLow();
    s32 goldMax = pCtrl->getHigh();
    setMsgAnalyzerWork(0, goldMin);
    setMsgAnalyzerWork(1, goldMax);
    setObjectMessage(mpObjMsgPriceRestrict, getMsg(56), 0, false);
    s32 numLimit = pCtrl->getNumLimit();
    setMsgAnalyzerWork(0, numLimit);
    setObjectMessage(mpObjMsgNumRestrict, getMsg(93), 0, false);
    setObjectMessage(mpObjMsgPriceGold, getCmnMsg(10), 0, false);
    mpObjMsgPriceGoldTxt->setVisible(false);
    setObjectMessage(mpObjMsgPriceNum, getMsg(43), 0, false);
    mpObjMsgPriceNumGold->setVisible(false);
    setObjectMessage(mpObjMsgTotalPriceSymbol, getCmnMsg(10), 0, false);
    setItem();
    s32 nowGold = goldMin;
    if (mStay) {
        if (mMode == MODE_RE_EXHIBIT) {
            nowGold = mRePriceNum;
        } else {
            nowGold = mGoldBoxBtn.getNum();
        }
        if (nowGold < goldMin) { nowGold = goldMin; }
        if (nowGold > goldMax) { nowGold = goldMax; }
    } else if (mMode == MODE_RE_EXHIBIT) {
        nowGold = mRePriceNum;
        if (nowGold < goldMin) { nowGold = goldMin; }
        if (nowGold > goldMax) { nowGold = goldMax; }
    }
    cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(111, false));
    mGoldBoxBtn.setup(this, pInstAnim, goldMin, goldMax, nowGold);
    mGoldBoxBtn.addMouseTouchList(mpMenuCtrl, MENU_TAG_GOLD_SELECT);
    pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(36, false));
    s32 numMin = 0;
    s32 numMax = 0;
    s32 nowNum = 0;
    if (mpItemParam != nullptr) {
        numMin = 1;
        nowNum = 1;
        if (mStay) { nowNum = mNumBoxBtn.getNum(); }
        if (mBagItemNum > pCtrl->getNumLimit()) { mBagItemNum = pCtrl->getNumLimit(); }
        numMax = mBagItemNum;
        if (mMode == MODE_RE_EXHIBIT) {
            numMin = numMax;
            nowNum = numMax;
        }
    }
    mNumBoxBtn.setup(this, pInstAnim, numMin, numMax, nowNum);
    mNumBoxBtn.addMouseTouchList(mpMenuCtrl, getMenuTagToPos(MENU_TAG_NUM_SELECT));
    MtString strNum;
    cGUIUtility::makeNumberString(strNum, nowGold * nowNum, false);
    setObjectMessage(mpObjMsgTotalPriceNum, strNum, 0, false);
    if (mpMenuCtrl != nullptr && mpDecToCanCtrl != nullptr) {
        mpMenuCtrl->setFocus(true);
        mpDecToCanCtrl->setFocus(true);
        if (mpDecToCanCtrl != nullptr) { mpDecToCanCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (!mStay) { mpMenuCtrl->setCurrentPos(0, false); }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_GOLD_SELECT) {
            mGoldBoxBtn.setFocus(true);
        } else {
            mGoldBoxBtn.setFocus(false);
        }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_NUM_SELECT) {
            mNumBoxBtn.setFocus(true);
        } else {
            mNumBoxBtn.setFocus(false);
        }
        if (!mStay) { mpDecToCanCtrl->setCurrentPos(0, false); }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_DEC_TO_CAN) {
            if (mpDecToCanCtrl->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
                mDecideBtn.setFocus(true);
                mCancelBtn.setFocus(false);
            } else {
                mDecideBtn.setFocus(false);
                mCancelBtn.setFocus(true);
            }
        } else {
            mDecideBtn.setFocus(false);
            mCancelBtn.setFocus(false);
        }
    }
    mStay = false;
}

void uGUIBazaarPopPriceSetting::updateMove() {
    u32 dispBit = 0;
    if (mGoldBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
        dispBit = 1;
        if (mGoldBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpMenuCtrl->setFocus(true);
            mpDecToCanCtrl->setFocus(true);
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->orCtrlF(8);
            }
        }
    }
    if (mNumBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
        if (mMode == 0) {
            dispBit = 1;
        }
        if (mNumBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpMenuCtrl->setFocus(true);
            mpDecToCanCtrl->setFocus(true);
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->orCtrlF(8);
            }
        }
    }
    mBtnGuide.setDispBit(dispBit);
    mGoldBoxBtn.uGUIBase::cReferenceUINumBox::update();
    mNumBoxBtn.uGUIBase::cReferenceUINumBox::update();
}

void uGUIBazaarPopPriceSetting::setItem() {
    if (mpItemParam == nullptr) {
        return;
    }
    cGUIObjMessage* t0 = mItemData.mpObjMsgItemName;
    setObjectMessage(static_cast<cGUIObject*>(t0), mpItemParam->getItemName(), 0u, false);
    setInstanceVisibleTree(mItemData.mpInstItemData, true);
    mItemData.mItemIcon.uGUIBase::cReferenceUIIconItem::setIconFromParam(mpItemParam);
    if (mItemData.mItemIcon.mpInstances.elems[0] != nullptr) {
        mItemData.mItemIcon.mpInstances.elems[0]->cGUIInstance::setVisible(true);
    }
    if (mItemData.mItemIcon.mpInstances.elems[1] != nullptr) {
        mItemData.mItemIcon.mpInstances.elems[1]->cGUIInstance::setVisible(true);
    }
    if (mItemData.mItemIcon.mpInstances.elems[2] == nullptr) {
        return;
    }
    mItemData.mItemIcon.mpInstances.elems[2]->cGUIInstance::setVisible(true);
}

void uGUIBazaarPopPriceSetting::updateWait() {
}

void uGUIBazaarPopPriceSetting::stay() {
    setWindowActive(false);
    mGoldBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
    mNumBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
    mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mFocus = false;
    mStay = true;
    mIsBegin = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopPriceSetting::updateWait);
}

u32 uGUIBazaarPopPriceSetting::getItemNo() {
    if (mpItemParam != nullptr) {
        return mpItemParam->getItemId();
    } else {
        return 0;
    }
}

void uGUIBazaarPopPriceSetting::setFocus(bool isFocus) {
    mFocus = isFocus;
    if (isFocus) {
        mpMenuCtrl->setFocus(true);
        mpDecToCanCtrl->setFocus(true);
    } else {
        mpMenuCtrl->setFocus(false);
        mpDecToCanCtrl->setFocus(false);
    }
}

const MtDTI& uGUIBazaarPopPriceSetting::getDTI() const {
    return uGUIBazaarPopPriceSetting::DTI;
}

const MtDTI& uGUIBazaarPopPriceSetting::cItemData::getDTI() const {
    return uGUIBazaarPopPriceSetting::cItemData::DTI;
}

