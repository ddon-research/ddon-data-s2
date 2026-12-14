// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

const MtDTI& uGUIBazaarPopPriceSetting::getDTI() const {
    return uGUIBazaarPopPriceSetting::DTI;
}

void* uGUIBazaarPopPriceSetting::operator new(size_t sz, u32 align) {
    return uGUIBazaarPopPriceSetting::getAllocator()->memAlloc(sz, align, uGUIBazaarPopPriceSetting::DTI.getID());
}

__attribute__((noinline)) uGUIBazaarPopPriceSetting::~uGUIBazaarPopPriceSetting() {
    // Approximate from the ELF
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
    s << MtProperty(static_cast<MtObject*>(this), "開始", static_cast<MT_MFUNC>(&::uGUIBazaarPopPriceSetting::begin), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "終了", static_cast<MT_MFUNC>(&::uGUIBazaarPopPriceSetting::hide), 10u);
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

__attribute__((weak)) void uGUIBazaarPopPriceSetting::updatePtr() {
}

void uGUIBazaarPopPriceSetting::begin() {
    replacePriority(11u);
    mFocus = true;
    mIsBegin = true;
    setWindowActive(true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopPriceSetting::updateInit);
}

void uGUIBazaarPopPriceSetting::hide() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIBazaarPopPriceSetting::moveInput() {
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

__attribute__((weak)) void uGUIBazaarPopPriceSetting::updateInit() {
    DDON_STUB("uGUIBazaarPopPriceSetting::updateInit")
    /* stub */
}

void uGUIBazaarPopPriceSetting::updateMove() {
    // Approximate from the ELF
    if (mGoldBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
        if (mGoldBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpMenuCtrl->setFocus(true);
            mpDecToCanCtrl->setFocus(true);
            if (mpDecToCanCtrl != nullptr) {
                mpDecToCanCtrl->mCtrlF = mpDecToCanCtrl->mCtrlF | 8u;
            }
        }
        if (mNumBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
            if (mMode != 0) {
            }
            if (mNumBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
                mpMenuCtrl->setFocus(true);
                mpDecToCanCtrl->setFocus(true);
                if (mpDecToCanCtrl != nullptr) {
                    mpDecToCanCtrl->mCtrlF = mpDecToCanCtrl->mCtrlF | 8u;
                }
            }
        }
        mBtnGuide.setDispBit(1u);
    } else {
        if (mNumBoxBtn.uGUIBase::cReferenceUINumBox::isFocus()) {
            if (mMode != 0) {
                if (mNumBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
                    mpMenuCtrl->setFocus(true);
                    mpDecToCanCtrl->setFocus(true);
                    if (mpDecToCanCtrl != nullptr) {
                        mpDecToCanCtrl->mCtrlF = mpDecToCanCtrl->mCtrlF | 8u;
                    }
                }
                mBtnGuide.setDispBit(0u);
            } else {
                if (mNumBoxBtn.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
                    mpMenuCtrl->setFocus(true);
                    mpDecToCanCtrl->setFocus(true);
                    if (mpDecToCanCtrl != nullptr) {
                        mpDecToCanCtrl->mCtrlF = mpDecToCanCtrl->mCtrlF | 8u;
                    }
                }
                mBtnGuide.setDispBit(1u);
            }
        } else {
            mBtnGuide.setDispBit(0u);
        }
    }
    mGoldBoxBtn.uGUIBase::cReferenceUINumBox::update();
    mNumBoxBtn.uGUIBase::cReferenceUINumBox::update();
}

__attribute__((weak)) void uGUIBazaarPopPriceSetting::updateWait() {
}

__attribute__((weak)) void uGUIBazaarPopPriceSetting::initialize() {
    DDON_STUB("uGUIBazaarPopPriceSetting::initialize")
    /* stub */
}

void uGUIBazaarPopPriceSetting::setItem() {
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUIBazaarPopPriceSetting::evCtrlSelectMenu(cControl::Message* msg) {
    DDON_STUB("uGUIBazaarPopPriceSetting::evCtrlSelectMenu")
    return {};
}

u32 uGUIBazaarPopPriceSetting::evCtrlDecideMenu(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg->pSender != mpDecToCanCtrl) {
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) + (static_cast<long>(static_cast<int>(msg->pSender->getCurrentTag())) * 4)) + 0)) == 2) {
                mpMenuCtrl->setFocus(false);
                mpDecToCanCtrl->setFocus(false);
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpDecToCanCtrl) + 3120)) != 0) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpDecToCanCtrl) + 3120)) + (static_cast<long>(static_cast<int>(mpDecToCanCtrl->getCurrentTag())) * 4)) + 0)) != 0) {
                        setInputEvent(67u);
                    } else {
                        setInputEvent(66u);
                    }
                } else {
                    if (mpDecToCanCtrl->getCurrentTag() != 0) {
                        setInputEvent(67u);
                    } else {
                        setInputEvent(66u);
                    }
                }
            }
        } else {
            if (msg->pSender->getCurrentTag() == 2) {
                mpMenuCtrl->setFocus(false);
                mpDecToCanCtrl->setFocus(false);
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpDecToCanCtrl) + 3120)) != 0) {
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpDecToCanCtrl) + 3120)) + (static_cast<long>(static_cast<int>(mpDecToCanCtrl->getCurrentTag())) * 4)) + 0)) != 0) {
                        setInputEvent(67u);
                    } else {
                        setInputEvent(66u);
                    }
                } else {
                    if (mpDecToCanCtrl->getCurrentTag() != 0) {
                        setInputEvent(67u);
                    } else {
                        setInputEvent(66u);
                    }
                }
            }
        }
    } else {
        mpMenuCtrl->setFocus(false);
        mpDecToCanCtrl->setFocus(false);
        mpMenuCtrl->setCurrentPos(2, false);
        mGoldBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
        mNumBoxBtn.uGUIBase::cReferenceUINumBox::setFocus(false);
        cHorizontalList* t0 = mpDecToCanCtrl;
        if (t0 != nullptr) {
            t0->mCtrlF = t0->mCtrlF & 0xFFFFFFF7u;
        }
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 3120)) != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 3120)) + (static_cast<long>(static_cast<int>(t0->getCurrentTag())) * 4)) + 0)) != 0) {
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(true);
            } else {
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(true);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            }
        } else {
            if (t0->getCurrentTag() != 0) {
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(true);
            } else {
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(true);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            }
        }
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpDecToCanCtrl) + 3120)) != 0) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpDecToCanCtrl) + 3120)) + (static_cast<long>(static_cast<int>(mpDecToCanCtrl->getCurrentTag())) * 4)) + 0)) != 0) {
                setInputEvent(67u);
            } else {
                setInputEvent(66u);
            }
        } else {
            if (mpDecToCanCtrl->getCurrentTag() != 0) {
                setInputEvent(67u);
            } else {
                setInputEvent(66u);
            }
        }
    }
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlCancelMenu(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlStartMenu(cControl::Message* msg) {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpMenuCtrl) + 3120)) != 0) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpMenuCtrl) + 3120)) + (static_cast<long>(static_cast<int>(mpMenuCtrl->getCurrentTag())) * 4)) + 0)) == 1) {
            mNumBoxBtn.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
            mpMenuCtrl->setFocus(false);
            mpDecToCanCtrl->setFocus(false);
        } else {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpMenuCtrl) + 3120)) + (static_cast<long>(static_cast<int>(mpMenuCtrl->getCurrentTag())) * 4)) + 0)) == 0) {
                mGoldBoxBtn.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
                mpMenuCtrl->setFocus(false);
                mpDecToCanCtrl->setFocus(false);
            }
        }
    } else {
        if (mpMenuCtrl->getCurrentTag() == 1) {
            mNumBoxBtn.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
            mpMenuCtrl->setFocus(false);
            mpDecToCanCtrl->setFocus(false);
        } else {
            if (mpMenuCtrl->getCurrentTag() == 0) {
                mGoldBoxBtn.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
                mpMenuCtrl->setFocus(false);
                mpDecToCanCtrl->setFocus(false);
            }
        }
    }
    return 0;
}

u32 uGUIBazaarPopPriceSetting::evCtrlDecSelectMenu(cControl::Message* msg) {
    // Approximate from the ELF
    setInputEvent(68u);
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) != 0) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) + (static_cast<long>(static_cast<int>(msg->pSender->getCurrentTag())) * 4)) + 0)) == 1) {
            mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(true);
        } else {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(msg->pSender) + 3120)) + (static_cast<long>(static_cast<int>(msg->pSender->getCurrentTag())) * 4)) + 0)) == 0) {
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(true);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            }
        }
    } else {
        if (msg->pSender->getCurrentTag() == 1) {
            mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(true);
        } else {
            if (msg->pSender->getCurrentTag() == 0) {
                mDecideBtn.uGUIBase::cReferenceUIButton::setFocus(true);
                mCancelBtn.uGUIBase::cReferenceUIButton::setFocus(false);
            }
        }
    }
    return 0;
}

inline uGUIBazaarPopPriceSetting::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopPriceSetting::MyDTI uGUIBazaarPopPriceSetting::DTI("uGUIBazaarPopPriceSetting", &::uGUIBase::DTI, 4384ul, 0u, 0u);

alignas(4) unsigned char uGUIBazaarPopPriceSetting_mMenuTag_bytes[12] __asm__("_ZN25uGUIBazaarPopPriceSetting8mMenuTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00};

alignas(4) unsigned char uGUIBazaarPopPriceSetting_mDecideTag_bytes[8] __asm__("_ZN25uGUIBazaarPopPriceSetting10mDecideTagE") = {0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00};

MtObject* uGUIBazaarPopPriceSetting::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopPriceSetting;
}

const MtDTI& uGUIBazaarPopPriceSetting::cItemData::getDTI() const {
    return uGUIBazaarPopPriceSetting::cItemData::DTI;
}

inline uGUIBazaarPopPriceSetting::cItemData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopPriceSetting::cItemData::MyDTI uGUIBazaarPopPriceSetting::cItemData::DTI("uGUIBazaarPopPriceSetting::cItemData", &::MtObject::DTI, 416ul, 0u, 0u);

MtObject* uGUIBazaarPopPriceSetting::cItemData::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopPriceSetting::cItemData;
}

