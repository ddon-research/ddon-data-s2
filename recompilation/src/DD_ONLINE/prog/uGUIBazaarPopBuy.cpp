// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBazaarPopBuy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sBazaarManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBazaarPopBuy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopBuy::MyDTI uGUIBazaarPopBuy::DTI("uGUIBazaarPopBuy", &::uGUIBase::DTI, 3920ul, 0u, 0u);

alignas(4) unsigned char uGUIBazaarPopBuy_mMenuTag_bytes[12] __asm__("_ZN16uGUIBazaarPopBuy8mMenuTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIBazaarPopBuy_mDecideTag_bytes[8] __asm__("_ZN16uGUIBazaarPopBuy10mDecideTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00};

MtObject* uGUIBazaarPopBuy::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopBuy;
}

void* uGUIBazaarPopBuy::operator new(size_t sz, u32 align) {
    return uGUIBazaarPopBuy::getAllocator()->memAlloc(sz, align, uGUIBazaarPopBuy::DTI.getID());
}

uGUIBazaarPopBuy::uGUIBazaarPopBuy() : uGUIBase(5u, false) {
    orBaseF(BASEF_WINDOW);
    mpGUIRes = nullptr;
    mpGMDRes = nullptr;
    mpObjMsgTitle = nullptr;
    mpObjMsgPrpTyNum = nullptr;
    mpObjMsgPrpTyG = nullptr;
    mpDecToCanCtrl = nullptr;
    mpBagNumBoxCtrl = nullptr;
    mpStorageNumBoxCtrl = nullptr;
    mpMenuCtrl = nullptr;
    mpItemData = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
    mFocus = false;
    mIsSelect = false;
    memset(&mBagNum[0], 0, sizeof(mBagNum));
    mIsCancel = false;
    mIsDecide = false;
    memset(&mTblGuide[0], 0, sizeof(mTblGuide));
}

uGUIBazaarPopBuy::~uGUIBazaarPopBuy() {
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

void uGUIBazaarPopBuy::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIBazaarPopBuy::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_SALE00_GUI"), 129u, 1469516269l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BAZAAR_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarPopBuy::move() {
    mIsCancel = false;
    mIsDecide = false;
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIBazaarPopBuy::setup() {
    DDON_STUB("uGUIBazaarPopBuy::setup")
    /* stub */
}

u32 uGUIBazaarPopBuy::evCtrlDecSelectMenu(cControl::Message* msg) {
    setInputEvent(INPUT_EVENT_MOVE);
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

u32 uGUIBazaarPopBuy::evCtrlDecideMenu(cControl::Message* msg) {
    if (msg->pSender == mpDecToCanCtrl) {
        mpMenuCtrl->setFocus(false);
        mpDecToCanCtrl->setFocus(false);
        mpMenuCtrl->setCurrentPos(MENU_TAG_DEC_TO_CAN, false);
        if (msg->pSender->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
            setInputEvent(INPUT_EVENT_DECIDE);
        } else {
            setInputEvent(INPUT_EVENT_CANCEL);
        }
    } else if (msg->pSender == mpMenuCtrl) {
        switch (msg->pSender->getCurrentTag()) {
        case MENU_TAG_BAG_SELECT:
        case MENU_TAG_STORAGE_SELECT:
            msg->pSender->setCurrentPos(MENU_TAG_DEC_TO_CAN, false);
            mBagBoxBtn.setFocus(false);
            mStorageBoxBtn.setFocus(false);
            mpDecToCanCtrl->setCurrentPos(MENU_TAG_SELECT_DECIDE, false);
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->clrCtrlF(8);
            }
            mDecideBtn.setFocus(true);
            mCancelBtn.setFocus(false);
            break;
        case MENU_TAG_DEC_TO_CAN:
            mpMenuCtrl->setFocus(false);
            mpDecToCanCtrl->setFocus(false);
            if (mpDecToCanCtrl->getCurrentTag() == MENU_TAG_SELECT_DECIDE) {
                setInputEvent(INPUT_EVENT_DECIDE);
            } else {
                setInputEvent(INPUT_EVENT_CANCEL);
            }
            break;
        default:
            break;
        }
    }
    return 0;
}

u32 uGUIBazaarPopBuy::evCtrlSelectMenu(cControl::Message* msg) {
    if (msg->pSender != mpMenuCtrl) {
        if (msg->pSender != mpBagNumBoxCtrl) {
            if (msg->pSender == mpStorageNumBoxCtrl) {
                setInputEvent(69u);
                mpMenuCtrl->setCurrentPos(1, false);
                if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                    if (msg->reason != nGUIExt::TRG_RIGHT) {
                        if (msg->reason == nGUIExt::TRG_LEFT) {
                            mStorageBoxBtn.pushLArrow(-1);
                        }
                    } else {
                        mStorageBoxBtn.pushRArrow(1);
                    }
                } else {
                    if (msg->click_vol != 2) {
                        if (msg->click_vol == 1) {
                            mStorageBoxBtn.pushRArrow(1);
                        } else {
                            if (msg->click_vol == 0) {
                                mStorageBoxBtn.pushLArrow(-1);
                            }
                        }
                    } else {
                        setInputEvent(70u);
                    }
                }
                if (mpItemData != nullptr) {
                    mBagBoxBtn.setNum(static_cast<unsigned short>(mpItemData->mNum + (mStorageBoxBtn.mCurrentNum * 0xFFFF)));
                    cHorizontalList* t2 = mpBagNumBoxCtrl;
                    t2->resetItemNum(mBagBoxBtn.getMaxNum(), static_cast<const u32*>(nullptr), mBagBoxBtn.getNum());
                    cHorizontalList* t3 = mpStorageNumBoxCtrl;
                    t3->resetItemNum(mStorageBoxBtn.getMaxNum(), static_cast<const u32*>(nullptr), mStorageBoxBtn.getNum());
                    mBagBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
                    mStorageBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(true);
                    mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                    mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                    return 0;
                }
                mBagBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
                mStorageBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(true);
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            }
        } else {
            setInputEvent(69u);
            mpMenuCtrl->setCurrentPos(0, false);
            if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                if (msg->reason != nGUIExt::TRG_RIGHT) {
                    if (msg->reason == nGUIExt::TRG_LEFT) {
                        mBagBoxBtn.pushLArrow(-1);
                    }
                } else {
                    mBagBoxBtn.pushRArrow(1);
                }
            } else {
                if (msg->click_vol != 2) {
                    if (msg->click_vol == 1) {
                        mBagBoxBtn.pushRArrow(1);
                    } else {
                        if (msg->click_vol == 0) {
                            mBagBoxBtn.pushLArrow(-1);
                        }
                    }
                } else {
                    setInputEvent(70u);
                }
            }
            if (mpItemData != nullptr) {
                mStorageBoxBtn.setNum(static_cast<unsigned short>(mpItemData->mNum + (mBagBoxBtn.mCurrentNum * 0xFFFF)));
                cHorizontalList* t0 = mpBagNumBoxCtrl;
                t0->resetItemNum(mBagBoxBtn.getMaxNum(), static_cast<const u32*>(nullptr), mBagBoxBtn.getNum());
                cHorizontalList* t1 = mpStorageNumBoxCtrl;
                t1->resetItemNum(mStorageBoxBtn.getMaxNum(), static_cast<const u32*>(nullptr), mStorageBoxBtn.getNum());
                mBagBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(true);
                mStorageBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                return 0;
            }
            mBagBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(true);
            mStorageBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
            mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
        }
    } else {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIBazaarPopBuy::evCtrlCancelMenu(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarPopBuy::evCtrlStartMenu(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

void uGUIBazaarPopBuy::updateInit() {
    if (mIsBegin) {
        initialize();
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIBazaarPopBuy::updateMove);
    }
}

void uGUIBazaarPopBuy::kill() {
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

void uGUIBazaarPopBuy::moveInput() {
    mBagBoxBtn.moveInput();
    mStorageBoxBtn.moveInput();
    if (mpMenuCtrl != nullptr) {
        if (mpMenuCtrl->getFocus()) {
            mpMenuCtrl->execute();
        }
    }
    if (mpDecToCanCtrl != nullptr) {
        if (mpDecToCanCtrl->getFocus()) {
            mpDecToCanCtrl->execute();
        }
    }
    if (mpBagNumBoxCtrl != nullptr) {
        if (mpBagNumBoxCtrl->getFocus()) {
            mpBagNumBoxCtrl->execute();
        }
    }
    if (mpStorageNumBoxCtrl == nullptr) {
        return;
    }
    if (!mpStorageNumBoxCtrl->getFocus()) {
        return;
    }
    mpStorageNumBoxCtrl->execute();
}

void uGUIBazaarPopBuy::moveEvent() {
    switch (getInputEvent()) {
    case INPUT_EVENT_DECIDE: {
        sBazaarManager::getInstance()->createAnExhibitItemProceedsList(mBagBoxBtn.getNum(), 1);
        sBazaarManager::getInstance()->createAnExhibitItemProceedsList(mStorageBoxBtn.getNum(), 0);
        mIsDecide = true;
        u32 reqSe = 4;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        break;
    }
    case INPUT_EVENT_CANCEL: {
        mIsCancel = true;
        u32 reqSe = 5;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, reqSe);
        break;
    }
    case INPUT_EVENT_SELECT:
        switch (mpMenuCtrl->getCurrentTag()) {
        case MENU_TAG_DEC_TO_CAN:
            mBagBoxBtn.setFocus(false);
            mStorageBoxBtn.setFocus(false);
            if (mpBagNumBoxCtrl != nullptr) {
                mpBagNumBoxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpStorageNumBoxCtrl != nullptr) {
                mpStorageNumBoxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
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
        case MENU_TAG_BAG_SELECT:
            eventSelectStorage(MENU_TAG_BAG_SELECT);
            break;
        case MENU_TAG_STORAGE_SELECT:
            eventSelectStorage(MENU_TAG_STORAGE_SELECT);
            break;
        }
        break;
    case INPUT_EVENT_DIRECT_SETTING:
        switch (mpMenuCtrl->getCurrentTag()) {
        case MENU_TAG_BAG_SELECT:
            eventSelectStorage(MENU_TAG_BAG_SELECT);
            eventDirectSetting(MENU_TAG_BAG_SELECT);
            break;
        case MENU_TAG_STORAGE_SELECT:
            eventSelectStorage(MENU_TAG_STORAGE_SELECT);
            eventDirectSetting(MENU_TAG_STORAGE_SELECT);
            break;
        }
        break;
    }
    mBagBoxBtn.moveEvent();
    mStorageBoxBtn.moveEvent();
}

void uGUIBazaarPopBuy::updatePtr() {
}

void uGUIBazaarPopBuy::initialize() {
    sBazaarManager::getInstance()->clearAnExhibitItemProceedsList();
    setObjectMessage(mpObjMsgTitle, getMsg(44), 0, false);
    setObjectMessage(mpObjMsgPrpTyG, getCmnMsg(10), 0, false);
    mpItemData = nullptr;
    s32 listNum = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.length();
    s32 selectNo = sBazaarManager::getInstance()->mItemInfoCtrl.getSelectNo();
        if (listNum > 0 && listNum > selectNo && selectNo >= 0) {
        mpItemData = sBazaarManager::getInstance()->mItemInfoCtrl.mItemInfo.at(selectNo);
        if (mpItemData != nullptr) {
            if (mpItemData->mpItemParam == nullptr) {
                mpItemData = nullptr;
            }
        }
    }
    if (mpItemData != nullptr) {
        MtString strPrice;
        cGUIUtility::makeNumberString(strPrice, mpItemData->mNum * mpItemData->mPrice, false);
        setObjectMessage(mpObjMsgPrpTyNum, strPrice.ptr(), 0, false);
        calcBagHaveNum(mpItemData->getItemId());
        s32 bagMax[7];
        s32 bagMin[7];
                s32 totalNum = mBagNum[1] + mBagNum[0];
        if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
            totalNum += mBagNum[2];
            mBagNum[0] += mBagNum[2];
        }
        if (totalNum >= mpItemData->mNum) {
            for (u32 i = 0; i < 7; i++) {
                                if (mBagNum[i] < mpItemData->mNum) {
                    bagMax[i] = mBagNum[i];
                } else {
                    bagMax[i] = mpItemData->mNum;
                }
                bagMin[i] = 0;
            }
            if (bagMax[1] < mpItemData->mNum) {
                bagMin[0] = mpItemData->mNum - bagMax[1];
                bagMin[1] = mpItemData->mNum - bagMax[0];
                if (bagMin[1] < 0) {
                    bagMin[1] = 0;
                }
            } else if (bagMax[0] < mpItemData->mNum && bagMax[0] == 0) {
                                bagMin[1] = bagMax[1];
            }
        }
        cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(253, false));
        s32 numMin = bagMin[1];
        s32 numMax = bagMax[1];
        mBagBoxBtn.setup(this, pInstAnim, numMin, numMax, numMax);
        mpBagNumBoxCtrl->resetItemNum(numMax, nullptr, mBagBoxBtn.getNum());
        mBagBoxBtn.addMouseTouchList(mpBagNumBoxCtrl, 0);
        pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(255, false));
        numMin = bagMin[0];
        numMax = bagMax[0];
        s32 nowNum = mpItemData->mNum - mBagBoxBtn.getNum();
        mStorageBoxBtn.setup(this, pInstAnim, numMin, numMax, nowNum);
        mpStorageNumBoxCtrl->resetItemNum(numMax, nullptr, mStorageBoxBtn.getNum());
        mStorageBoxBtn.addMouseTouchList(mpStorageNumBoxCtrl, 0);
    } else {
        for (u32 i = 0; i < 7; i++) {
            mBagNum[i] = 0;
        }
        cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(253, false));
        s32 numMin = 0;
        s32 numMax = 0;
        mBagBoxBtn.setup(this, pInstAnim, numMin, numMax, numMax);
        pInstAnim = static_cast<cGUIInstAnimation*>(getInstance(255, false));
        mStorageBoxBtn.setup(this, pInstAnim, numMin, numMax, numMax);
    }
    if (mpMenuCtrl != nullptr && mpDecToCanCtrl != nullptr) {
        mpMenuCtrl->setFocus(true);
        if (!mIsSelect) {
            mpMenuCtrl->setCurrentPos(0, false);
            mpDecToCanCtrl->setCurrentPos(0, false);
        }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_BAG_SELECT) {
            mBagBoxBtn.setFocus(true);
        } else {
            mBagBoxBtn.setFocus(false);
        }
        if (mpMenuCtrl->getCurrentTag() == MENU_TAG_STORAGE_SELECT) {
            mStorageBoxBtn.setFocus(true);
        } else {
            mStorageBoxBtn.setFocus(false);
        }
        if (mpMenuCtrl->getCurrentTag() == 2) {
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
}

void uGUIBazaarPopBuy::updateMove() {
    if (mBagBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
        if (mBagBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpMenuCtrl->setFocus(true);
            mpBagNumBoxCtrl->setFocus(true);
            mpStorageNumBoxCtrl->setFocus(true);
            mpDecToCanCtrl->setFocus(true);
        }
        mStorageBoxBtn.setNum(static_cast<unsigned short>(mpItemData->mNum + (mBagBoxBtn.mCurrentNum * 0xFFFF)));
        if (mStorageBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
            if (mStorageBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
                mpMenuCtrl->setFocus(true);
                mpBagNumBoxCtrl->setFocus(true);
                mpStorageNumBoxCtrl->setFocus(true);
                mpDecToCanCtrl->setFocus(true);
            }
            mBagBoxBtn.setNum(static_cast<unsigned short>(mpItemData->mNum + (mStorageBoxBtn.mCurrentNum * 0xFFFF)));
        }
        mBtnGuide.setDispBit(1u);
    } else {
        if (mStorageBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
            if (mStorageBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
                mpMenuCtrl->setFocus(true);
                mpBagNumBoxCtrl->setFocus(true);
                mpStorageNumBoxCtrl->setFocus(true);
                mpDecToCanCtrl->setFocus(true);
            }
            mBagBoxBtn.setNum(static_cast<unsigned short>(mpItemData->mNum + (mStorageBoxBtn.mCurrentNum * 0xFFFF)));
            mBtnGuide.setDispBit(1u);
        } else {
            mBtnGuide.setDispBit(0u);
        }
    }
    mBagBoxBtn.uGUIBase::cReferenceUINumBox::update();
    mStorageBoxBtn.uGUIBase::cReferenceUINumBox::update();
    (&mDecideBtn)->update();
    (&mCancelBtn)->update();
    mBtnGuide.uGUIBase::cReferenceUIBtnGuide::update();
}

void uGUIBazaarPopBuy::calcBagHaveNum(u32 itemNo) {
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag != nullptr) {
        mBagNum[0] = static_cast<int>(pBag->getItemAddMaxNum(itemNo));
        sItemManager::cItemBag* t0 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
        if (t0 != nullptr) {
            mBagNum[1] = static_cast<int>(t0->getItemAddMaxNum(itemNo));
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mBagNum[2] = static_cast<int>(t1->getItemAddMaxNum(itemNo));
            }
        } else {
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mBagNum[2] = static_cast<int>(t1->getItemAddMaxNum(itemNo));
            }
        }
    } else {
        sItemManager::cItemBag* t0 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
        if (t0 != nullptr) {
            mBagNum[1] = static_cast<int>(t0->getItemAddMaxNum(itemNo));
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mBagNum[2] = static_cast<int>(t1->getItemAddMaxNum(itemNo));
            }
        } else {
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mBagNum[2] = static_cast<int>(t1->getItemAddMaxNum(itemNo));
            }
        }
    }
}

void uGUIBazaarPopBuy::begin(bool isSelect) {
    replacePriority(11u);
    setFocus(true);
    mIsBegin = true;
    mIsSelect = isSelect;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopBuy::updateInit);
}

void uGUIBazaarPopBuy::setFocus(bool isFocus) {
    mFocus = isFocus;
    if (isFocus) {
        mpMenuCtrl->resetItemNum(MENU_TAG_NUM, mMenuTag, 0);
        mpDecToCanCtrl->resetItemNum(MENU_TAG_SELECT_NUM, mDecideTag, 0);
        mpMenuCtrl->setFocus(true);
        mpDecToCanCtrl->setFocus(true);
        mpBagNumBoxCtrl->setFocus(true);
        mpStorageNumBoxCtrl->setFocus(true);
        switch (mpMenuCtrl->getCurrentTag()) {
        case MENU_TAG_DEC_TO_CAN:
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpBagNumBoxCtrl != nullptr) {
                mpBagNumBoxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpStorageNumBoxCtrl != nullptr) {
                mpStorageNumBoxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            break;
        case MENU_TAG_STORAGE_SELECT:
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpBagNumBoxCtrl != nullptr) {
                mpBagNumBoxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpStorageNumBoxCtrl != nullptr) {
                mpStorageNumBoxCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            break;
        case MENU_TAG_BAG_SELECT:
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpBagNumBoxCtrl != nullptr) {
                mpBagNumBoxCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            if (mpStorageNumBoxCtrl != nullptr) {
                mpStorageNumBoxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            break;
        }
    } else {
        mpMenuCtrl->setFocus(false);
        mpDecToCanCtrl->setFocus(false);
        mpBagNumBoxCtrl->setFocus(false);
        mpStorageNumBoxCtrl->setFocus(false);
    }
}

void uGUIBazaarPopBuy::hide() {
    mFocus = false;
    mpMenuCtrl->setFocus(false);
    mpDecToCanCtrl->setFocus(false);
    mpBagNumBoxCtrl->setFocus(false);
    mpStorageNumBoxCtrl->setFocus(false);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    mIsBegin = false;
    mBagBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
    mStorageBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
    mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
    setWindowActive(false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopBuy::updateWait);
}

void uGUIBazaarPopBuy::updateWait() {
}

const MtDTI& uGUIBazaarPopBuy::getDTI() const {
    return uGUIBazaarPopBuy::DTI;
}

