// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIShopBuy.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIShopBuy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIShopBuy::MyDTI uGUIShopBuy::DTI("uGUIShopBuy", &::uGUIBase::DTI, 0xFF0ul, 0u, 0u);

MtObject* uGUIShopBuy::MyDTI::newInstance() const {
    return new (16u) uGUIShopBuy;
}

void* uGUIShopBuy::operator new(size_t sz, u32 align) {
    return uGUIShopBuy::getAllocator()->memAlloc(sz, align, uGUIShopBuy::DTI.getID());
}

uGUIShopBuy::uGUIShopBuy() : uGUIBase(5u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpCtrl(nullptr), mVerticalNum(1), mpCallUnit(nullptr), mpDialog(nullptr), mMode(0), mIsEditMode(false), mButtonCursorPos(0), mpMoney(nullptr), mpMoneyMark(nullptr), mpBuyItemInfo(nullptr), mBuyGoodsIdx(0), mPrice(0), mpSellItemInfo(nullptr), mNowSelectNum(0), mNowMoney(0), mIsBuyOK(false), mType(static_cast<sItemManager::cShop::ShopType>(0)), mIsGoldType(true), mSellHaveMax(99) {
    for (u32 i = 0; i < 7; ++i) {
        mBuyHaveMax[i] = 99;
    }
    mEndType = 1u;
    mItemList.mAutoDelete = true;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIShopBuy"), 0u, false);
}

uGUIShopBuy::~uGUIShopBuy() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpDialog == nullptr) {
        return;
    }
    mpDialog->kill();
    mpDialog = nullptr;
}

void uGUIShopBuy::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

MtUI* uGUIShopBuy::createUI(MtProperty& prop) {
    return this->uGUI::createUI(prop);
}

bool uGUIShopBuy::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SHOP_BUY_GUI"), 129u, 1469516269l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SHOP_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIShopBuy::updatePtr() {
    if (mpDialog != nullptr) {
        if (!mpDialog->isEnable()) {
            mpDialog = nullptr;
        }
    }
    if (mpCallUnit == nullptr) {
        return;
    }
    if (mpCallUnit->isEnable()) {
        return;
    }
    mpCallUnit = nullptr;
}

void uGUIShopBuy::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_HIGH), true);
    initCommon();
    if (mMode == MODE_BUY) {
        initBuy();
    } else if (mMode == MODE_SELL) {
        initSell();
    }
    setPlay(true);
    setGUIMove(false);
    deleteControl(mpCtrl);
    mpCtrl = createControl<cVerticalList>(mVerticalNum, nullptr, 1);
    if (mpCtrl != nullptr) {
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlCursorUD, nGUIExt::TRG_UP, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlCursorUD, nGUIExt::TRG_DOWN, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlCursorLR, nGUIExt::TRG_LEFT, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlCursorLR, nGUIExt::TRG_RIGHT, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlStartNumEdit, nGUIExt::NUMBOX_START_DIRECT_BTN, nullptr);
        mpCtrl->setMessageEvent(&uGUIShopBuy::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        mpCtrl->setTrgLoop(true);
        mpCtrl->setCurrentPos(0, false);
        mpCtrl->setFocus(true);
        if (mMode == MODE_BUY) {
            mButton0.addMouseTouchList(mpCtrl, 2, 0, true);
            mButton1.addMouseTouchList(mpCtrl, 2, 1, true);
            mNumBox0.addMouseTouchList(mpCtrl, 0);
            mNumBox1.addMouseTouchList(mpCtrl, 1);
        } else if (mMode == MODE_SELL) {
            mButton0.addMouseTouchList(mpCtrl, 1, 0, true);
            mButton1.addMouseTouchList(mpCtrl, 1, 1, true);
            mNumBox0.addMouseTouchList(mpCtrl, 0);
        }
    }
    setNextFunc(&uGUIShopBuy::updateWait);
}

void uGUIShopBuy::initCommon() {
    mpMessage = static_cast<cGUIObjMessage*>(getObjectFromId(4u, 3u));
    mpNumBox0 = static_cast<cGUIInstAnimation*>(getInstance(253u, false));
    mpNumBox1 = static_cast<cGUIInstAnimation*>(getInstance(255u, false));
    cGUIInstance* t0 = getInstance(238u, false);
    cGUIObject* t1 = getObjectFromId(t0, 8u);
    if ((mpMoney = static_cast<cGUIObjMessage*>(t1)) != nullptr) {
        setObjectMessage(t1, "0", 0u, false);
    }
    mpMoneyMark = static_cast<cGUIObjTexture*>(getObjectFromId(t0, 22u));
    mpMonetaryUnit = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 12u));
    mpButton0 = static_cast<cGUIInstAnimation*>(getInstance(248u, false));
    mpButton1 = static_cast<cGUIInstAnimation*>(getInstance(249u, false));
    mpRoot = static_cast<cGUIInstNull*>(getInstance(3u, false));
    mButtonSizeX = static_cast<float>(getVariableParamS32FromId(6u));
    mGuide.setup(static_cast<uGUIBase*>(this), getInstance(273u, false), 0.0f);
    mTblGuide[0].mType = uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM;
    mTblGuide[0].mKeyCustom = nKeyCustom::KEY_CUSTOM_NOTHING;
    mTblGuide[0].mWayType = nGUIExt::ICONTAGKB_NONE;
    mTblGuide[0].mIsIgnoreModifier = false;
    mTblGuide[0].mpKbdMsg = nullptr;
    mTblGuide[0].mpMsg = nullptr;
    mGuide.mpGuideDataPtr = &mTblGuide[0];
}

void uGUIShopBuy::initBuy() {
    changeFlow(3u, 1u, 4u);
    cGUIObjMessage* t0 = mpMessage;
    if (t0 != nullptr) {
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9u), 0u, false);
    }
    if (mpMonetaryUnit == nullptr) {
        cGUIInstAnimation* t3 = mpButton0;
        if (t3 == nullptr) {
            cGUIInstAnimation* t5 = mpButton1;
            if (t5 == nullptr) {
                if (mpNumBox0 != nullptr) {
                    mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                    mNumBox0.mIsUseComma = true;
                }
                if (mpNumBox1 != nullptr) {
                    mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                    mNumBox1.mIsUseComma = true;
                }
                updateMoney();
            } else {
                MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                if (mpNumBox0 != nullptr) {
                    mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                    mNumBox0.mIsUseComma = true;
                }
                if (mpNumBox1 != nullptr) {
                    mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                    mNumBox1.mIsUseComma = true;
                }
                updateMoney();
            }
        } else {
            MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u);
            mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t4, mButtonSizeX);
            cGUIInstAnimation* t5 = mpButton1;
            if (t5 == nullptr) {
                if (mpNumBox0 != nullptr) {
                    mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                    mNumBox0.mIsUseComma = true;
                }
                if (mpNumBox1 != nullptr) {
                    mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                    mNumBox1.mIsUseComma = true;
                }
                updateMoney();
            } else {
                MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                if (mpNumBox0 != nullptr) {
                    mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                    mNumBox0.mIsUseComma = true;
                }
                if (mpNumBox1 != nullptr) {
                    mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                    mNumBox1.mIsUseComma = true;
                }
                updateMoney();
            }
        }
    } else {
        if (static_cast<unsigned int>(mType - 4) <= 2) {
            mpMonetaryUnit->setCurrentFrame(1.0f, true);
            cGUIObjMessage* t1 = mpMonetaryUnit;
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 12u), 0u, false);
            if (mpMoneyMark == nullptr) {
                cGUIInstAnimation* t3 = mpButton0;
                if (t3 == nullptr) {
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                } else {
                    MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u);
                    mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t4, mButtonSizeX);
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                }
            } else {
                mpMoneyMark->setCurrentFrame(1.0f, true);
                cGUIInstAnimation* t3 = mpButton0;
                if (t3 == nullptr) {
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                } else {
                    MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u);
                    mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t4, mButtonSizeX);
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                }
            }
        } else {
            mpMonetaryUnit->setCurrentFrame(0.0f, true);
            cGUIObjMessage* t2 = mpMonetaryUnit;
            setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10u), 0u, false);
            if (mpMoneyMark == nullptr) {
                cGUIInstAnimation* t3 = mpButton0;
                if (t3 == nullptr) {
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                } else {
                    MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u);
                    mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t4, mButtonSizeX);
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                }
            } else {
                mpMoneyMark->setCurrentFrame(0.0f, true);
                cGUIInstAnimation* t3 = mpButton0;
                if (t3 == nullptr) {
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                } else {
                    MT_CTSTR t4 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u);
                    mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t3), t4, mButtonSizeX);
                    cGUIInstAnimation* t5 = mpButton1;
                    if (t5 == nullptr) {
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    } else {
                        MT_CTSTR t6 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                        mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t5), t6, mButtonSizeX);
                        if (mpNumBox0 != nullptr) {
                            mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                            mNumBox0.mIsUseComma = true;
                        }
                        if (mpNumBox1 != nullptr) {
                            mNumBox1.setup(static_cast<uGUIBase*>(this), mpNumBox1, 0, 99, 0);
                            mNumBox1.mIsUseComma = true;
                        }
                        updateMoney();
                    }
                }
            }
        }
    }
}

void uGUIShopBuy::initSell() {
    changeFlow(3u, 0u, 4u);
    cGUIObjMessage* t0 = mpMessage;
    if (t0 != nullptr) {
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 10u), 0u, false);
        cGUIObjMessage* t1 = mpMonetaryUnit;
        if (t1 != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10u), 0u, false);
            cGUIInstAnimation* t2 = mpButton0;
            if (t2 != nullptr) {
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u);
                mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t2), t3, mButtonSizeX);
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            } else {
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            }
        } else {
            cGUIInstAnimation* t2 = mpButton0;
            if (t2 != nullptr) {
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u);
                mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t2), t3, mButtonSizeX);
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            } else {
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            }
        }
    } else {
        cGUIObjMessage* t1 = mpMonetaryUnit;
        if (t1 != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 10u), 0u, false);
            cGUIInstAnimation* t2 = mpButton0;
            if (t2 != nullptr) {
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u);
                mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t2), t3, mButtonSizeX);
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            } else {
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            }
        } else {
            cGUIInstAnimation* t2 = mpButton0;
            if (t2 != nullptr) {
                MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 7u);
                mButton0.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t2), t3, mButtonSizeX);
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            } else {
                cGUIInstAnimation* t4 = mpButton1;
                if (t4 != nullptr) {
                    MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u);
                    mButton1.uGUIBase::cReferenceUIButton::setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(t4), t5, mButtonSizeX);
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                } else {
                    if (mpNumBox0 != nullptr) {
                        mNumBox0.setup(static_cast<uGUIBase*>(this), mpNumBox0, 0, 99, 0);
                        mNumBox0.mIsUseComma = true;
                    }
                    updateMoney();
                }
            }
        }
    }
}

u32 uGUIShopBuy::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIShopBuy::evCtrlDecide(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (uGUIShopBuy::mCTButtonIdTable[mMode] == mpCtrl->mCurrentPos) {
            if (mButtonCursorPos != 0) {
                setInputEvent(66u);
            } else {
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        setInputEvent(75u);
                    } else {
                        setInputEvent(72u);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                setInputEvent(72u);
                            } else {
                                setInputEvent(75u);
                            }
                        } else {
                            setInputEvent(72u);
                        }
                    } else {
                        setInputEvent(75u);
                    }
                }
            }
        } else {
            mpCtrl->setCurrentPos(uGUIShopBuy::mCTButtonIdTable[mMode], false);
            mButtonCursorPos = 0;
            setInputEvent(71u);
        }
        return 1;
    } else {
        return 0;
    }
}

u32 uGUIShopBuy::evCtrlCursorUD(cControl::Message* pMsg) {
    setInputEvent(71u);
    return 1;
}

u32 uGUIShopBuy::evCtrlCursorLR(cControl::Message* pMsg) {
    if (mMode == 2) {
        if (mpCtrl->getCurrentPos() == 1) {
            mButtonCursorPos = static_cast<u32>(mButtonCursorPos == 0);
            setInputEvent(71u);
        } else {
            if (mpCtrl->getCurrentPos() == 0) {
                if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                    setInputEvent(68u);
                } else {
                    if (pMsg->reason == nGUIExt::TRG_LEFT) {
                        setInputEvent(67u);
                    }
                }
            }
        }
    } else {
        if (mMode == 1) {
            evCtrlCursorLRBuy(pMsg);
        }
    }
    return 1;
}

u32 uGUIShopBuy::evCtrlStartNumEdit(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (mpCtrl->getCurrentPos() != uGUIShopBuy::mCTButtonIdTable[mMode]) {
            setInputEvent(77u);
            return 1;
        }
    }
    return 0;
}

u32 uGUIShopBuy::evCtrlMouseClick(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (pMsg != nullptr) {
            if (mpCtrl->getCurrentPos() == uGUIShopBuy::mCTButtonIdTable[mMode]) {
                if (pMsg->click_vol != 0) {
                    setInputEvent(66u);
                } else {
                    if (mMode == 2) {
                        if (mNumBox0.mCurrentNum == 0) {
                            setInputEvent(75u);
                        } else {
                            setInputEvent(72u);
                        }
                    } else {
                        if (mMode == 1) {
                            if (mNumBox0.mCurrentNum == 0) {
                                if (mNumBox1.mCurrentNum != 0) {
                                    setInputEvent(72u);
                                } else {
                                    setInputEvent(75u);
                                }
                            } else {
                                setInputEvent(72u);
                            }
                        } else {
                            setInputEvent(75u);
                        }
                    }
                }
            } else {
                if (pMsg->click_vol != 2) {
                    if (pMsg->click_vol == 1) {
                        if (mpCtrl->getCurrentPos() != 0) {
                            setInputEvent(70u);
                        } else {
                            setInputEvent(68u);
                        }
                    } else {
                        if (pMsg->click_vol == 0) {
                            if (mpCtrl->getCurrentPos() != 0) {
                                setInputEvent(69u);
                            } else {
                                setInputEvent(67u);
                            }
                        }
                    }
                } else {
                    setInputEvent(77u);
                }
            }
            return 1;
        }
    }
    return 0;
}

void uGUIShopBuy::updateWait() {
    if (mMode == MODE_BUY) {
        mNumBox0.resetInputRange(0, getBuyNumMax(nCharacterData::ITEM_BAG_TYPE_PL));
        mNumBox1.resetInputRange(0, getBuyNumMax(nCharacterData::ITEM_BAG_TYPE_STORAGE));
    } else {
        mNumBox0.resetInputRange(1, getSellNumMax());
    }
    mNumBox0.update();
    mNumBox1.update();
    mButton0.update();
    mButton1.update();
}

void uGUIShopBuy::setupBuy(sItemManager::cShop::ShopType Type) {
    mType = Type;
    mVerticalNum = 3;
    mMode = 1;
}

void uGUIShopBuy::setupSell() {
    mVerticalNum = 2;
    mMode = 2;
}

void uGUIShopBuy::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpDialog == nullptr) {
        return;
    }
    mpDialog->kill();
    mpDialog = nullptr;
}

void uGUIShopBuy::moveInput() {
    if (isMoveDialog()) {
        return;
    }
    const cReferenceUINumBox::MODE numbox0_mode = mNumBox0.getMode();
    const cReferenceUINumBox::MODE numbox1_mode = mNumBox1.getMode();
    mNumBox0.moveInput();
    mNumBox1.moveInput();
    if (numbox0_mode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        return;
    }
    if (numbox1_mode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        return;
    }
    if (mpCtrl == nullptr) {
        return;
    }
    mpCtrl->execute();
}

bool uGUIShopBuy::isMoveDialog() {
    if (mpDialog != nullptr) {
        if (mpDialog->mResult == RESULT_EXIT) {
            if (mpDialog->getChoicePos(-1) == 0) {
                if (mMode == 2) {
                    setInputEvent(74u);
                } else {
                    if (mMode == 1) {
                        setInputEvent(73u);
                    }
                }
            }
            if (mpDialog != nullptr) {
                mpDialog->mEndType = 0;
                mpDialog->end();
            }
            mpDialog = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            setWindowActive(true);
        }
        return true;
    } else {
        return false;
    }
}

void uGUIShopBuy::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() != 0) {
            mNumBox0.moveEvent();
            mNumBox1.moveEvent();
            updateMoney();
            if (mMode == 2) {
                if (mNumBox0.mCurrentNum == 0) {
                    mButton0.setEnable(false);
                } else {
                    mButton0.setEnable(true);
                }
            } else {
                if (mMode == 1) {
                    if (mNumBox0.mCurrentNum == 0) {
                        if (mNumBox1.mCurrentNum != 0) {
                            mButton0.setEnable(true);
                        } else {
                            mButton0.setEnable(false);
                        }
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    mButton0.setEnable(false);
                }
            }
            mButton0.setBtnSize(mButtonSizeX, true);
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                updateCursor();
                setGUIMove(false);
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                break;
            }
            case 1:
            {
                updateCursor();
                mNumBox0.pushLArrow(-1);
                updateMoney();
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        mButton0.setEnable(false);
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                mButton0.setEnable(true);
                            } else {
                                mButton0.setEnable(false);
                            }
                        } else {
                            mButton0.setEnable(true);
                        }
                    } else {
                        mButton0.setEnable(false);
                    }
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                break;
            }
            case 2:
            {
                updateCursor();
                mNumBox0.pushRArrow(1);
                updateMoney();
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        mButton0.setEnable(false);
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                mButton0.setEnable(true);
                            } else {
                                mButton0.setEnable(false);
                            }
                        } else {
                            mButton0.setEnable(true);
                        }
                    } else {
                        mButton0.setEnable(false);
                    }
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                break;
            }
            case 3:
            {
                updateCursor();
                mNumBox1.pushLArrow(-1);
                updateMoney();
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        mButton0.setEnable(false);
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                mButton0.setEnable(true);
                            } else {
                                mButton0.setEnable(false);
                            }
                        } else {
                            mButton0.setEnable(true);
                        }
                    } else {
                        mButton0.setEnable(false);
                    }
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                break;
            }
            case 4:
            {
                updateCursor();
                mNumBox1.pushRArrow(1);
                updateMoney();
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        mButton0.setEnable(false);
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                mButton0.setEnable(true);
                            } else {
                                mButton0.setEnable(false);
                            }
                        } else {
                            mButton0.setEnable(true);
                        }
                    } else {
                        mButton0.setEnable(false);
                    }
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                break;
            }
            case 5:
            {
                updateCursor();
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                break;
            }
            case 6:
            {
                updateCursor();
                setDecide();
                break;
            }
            case 7:
            {
                setBuy();
                break;
            }
            case 8:
            {
                setSell();
                break;
            }
            case 9:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                break;
            }
            case 10:
            {
                updateMoney();
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        mButton0.setEnable(false);
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                mButton0.setEnable(true);
                            } else {
                                mButton0.setEnable(false);
                            }
                        } else {
                            mButton0.setEnable(true);
                        }
                    } else {
                        mButton0.setEnable(false);
                    }
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                break;
            }
            case 11:
            {
                updateCursor();
                if (mpCtrl->mCurrentPos != 0) {
                    mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
                } else {
                    mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
                }
                break;
            }
            default:
            {
                mNumBox0.moveEvent();
                mNumBox1.moveEvent();
                updateMoney();
                if (mMode == 2) {
                    if (mNumBox0.mCurrentNum == 0) {
                        mButton0.setEnable(false);
                    } else {
                        mButton0.setEnable(true);
                    }
                } else {
                    if (mMode == 1) {
                        if (mNumBox0.mCurrentNum == 0) {
                            if (mNumBox1.mCurrentNum != 0) {
                                mButton0.setEnable(true);
                            } else {
                                mButton0.setEnable(false);
                            }
                        } else {
                            mButton0.setEnable(true);
                        }
                    } else {
                        mButton0.setEnable(false);
                    }
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                break;
            }
        }
    }
}

void uGUIShopBuy::updateMoney() {
    switch (mMode) {
    case MODE_BUY:
        mNowSelectNum = mNumBox0.mCurrentNum + mNumBox1.mCurrentNum;
        mNowMoney = mNowSelectNum * mPrice;
        break;
    case MODE_SELL:
        if (mpSellItemInfo != nullptr) {
            mNowSelectNum = mNumBox0.mCurrentNum;
            const rItemList::rItemParam* t1 = const_cast<nGUIItem::cItem*>(mpSellItemInfo)->getResourceParam();
            mNowMoney = static_cast<u64>(mNowSelectNum) * ((t1 != nullptr) ? static_cast<u64>(*reinterpret_cast<const u32*>(reinterpret_cast<const char*>(t1) + 0x14)) : u64(0));
            break;
        }
        mNowSelectNum = 0;
        mNowMoney = 0;
        break;
    default:
        mNowSelectNum = 0;
        mNowMoney = 0;
        break;
    }
    if (mpMoney != nullptr) {
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(mNowMoney), false);
        setObjectMessage(mpMoney, str.ptr(), 0u, false);
    }
}

void uGUIShopBuy::updateCursor() {
    if (mpCtrl == nullptr) {
        return;
    }
    if (mMode == 2) {
        mNumBox0.uGUIBase::cReferenceUINumBox::setFocus(mpCtrl->mCurrentPos == 0);
        if (!mNumBox0.uGUIBase::cReferenceUINumBox::isFocus()) {
            if (mNumBox1.uGUIBase::cReferenceUINumBox::isFocus()) {
                if (mpCtrl->mCurrentPos == 1) {
                    if (mButtonCursorPos != 0) {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(true);
                    } else {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(true);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                    }
                } else {
                    mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                    mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                mButton1.setBtnSize(mButtonSizeX, true);
                mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                mGuide.setDispBit(1u);
            } else {
                if (mpCtrl->mCurrentPos == 1) {
                    if (mButtonCursorPos != 0) {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(true);
                    } else {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(true);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                    }
                } else {
                    mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                    mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                mButton1.setBtnSize(mButtonSizeX, true);
                mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                mGuide.setDispBit(0u);
            }
        } else {
            if (mpCtrl->mCurrentPos == 1) {
                if (mButtonCursorPos != 0) {
                    mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                    mButton1.uGUIBase::cReferenceUIButton::setFocus(true);
                } else {
                    mButton0.uGUIBase::cReferenceUIButton::setFocus(true);
                    mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                }
            } else {
                mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
            }
            mButton0.setBtnSize(mButtonSizeX, true);
            mButton1.setBtnSize(mButtonSizeX, true);
            mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
            mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
            mGuide.setDispBit(1u);
        }
    } else {
        if (mMode == 1) {
            mNumBox0.uGUIBase::cReferenceUINumBox::setFocus(mpCtrl->mCurrentPos == 0);
            mNumBox1.uGUIBase::cReferenceUINumBox::setFocus(mpCtrl->mCurrentPos == 1);
            if (!mNumBox0.uGUIBase::cReferenceUINumBox::isFocus()) {
                if (mNumBox1.uGUIBase::cReferenceUINumBox::isFocus()) {
                    if (mpCtrl->mCurrentPos == 2) {
                        if (mButtonCursorPos != 0) {
                            mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                            mButton1.uGUIBase::cReferenceUIButton::setFocus(true);
                        } else {
                            mButton0.uGUIBase::cReferenceUIButton::setFocus(true);
                            mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                        }
                    } else {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                    }
                    mButton0.setBtnSize(mButtonSizeX, true);
                    mButton1.setBtnSize(mButtonSizeX, true);
                    mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                    mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                    mGuide.setDispBit(1u);
                } else {
                    if (mpCtrl->mCurrentPos == 2) {
                        if (mButtonCursorPos != 0) {
                            mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                            mButton1.uGUIBase::cReferenceUIButton::setFocus(true);
                        } else {
                            mButton0.uGUIBase::cReferenceUIButton::setFocus(true);
                            mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                        }
                    } else {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                    }
                    mButton0.setBtnSize(mButtonSizeX, true);
                    mButton1.setBtnSize(mButtonSizeX, true);
                    mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                    mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                    mGuide.setDispBit(0u);
                }
            } else {
                if (mpCtrl->mCurrentPos == 2) {
                    if (mButtonCursorPos != 0) {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(true);
                    } else {
                        mButton0.uGUIBase::cReferenceUIButton::setFocus(true);
                        mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                    }
                } else {
                    mButton0.uGUIBase::cReferenceUIButton::setFocus(false);
                    mButton1.uGUIBase::cReferenceUIButton::setFocus(false);
                }
                mButton0.setBtnSize(mButtonSizeX, true);
                mButton1.setBtnSize(mButtonSizeX, true);
                mNumBox0.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                mNumBox1.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
                mGuide.setDispBit(1u);
            }
        }
    }
}

void uGUIShopBuy::setDecide() {
    if (mpDialog != nullptr) {
        mpDialog->exitGUI();
    }
    mpDialog = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    
    mpDialog = new (16u) uGUISystemMsg(0, 0, false);
    if (mpDialog == nullptr) {
        return;
    }
    
    switch (mMode) {
    case MODE_BUY:
        mpDialog->setMsgAnalyzeWorkText(0, mpBuyItemInfo->getItemId(), -1);
        mpDialog->setMsgAnalyzeWorkText(1, mNumBox0.getNum() + mNumBox1.getNum(), -1);
        mpDialog->setMsgAnalyzeWorkText(2, static_cast<s32>(mNowMoney), -1);
        if (mIsGoldType) {
            if (checkEnableUse()) {
                mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 11), -1);
            } else {
                mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 14), -1);
            }
        } else {
            mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 35), -1);
        }
        mpDialog->setSE(nGUIExt::TRG_DECIDE, 0xb6, nullptr);
        mpDialog->setSE(nGUIExt::TRG_CANCEL, 5, nullptr);
        break;
    case MODE_SELL:
        mpDialog->setMsgAnalyzeWorkText(0, mpSellItemInfo->getItemNo(), -1);
        mpDialog->setMsgAnalyzeWorkText(1, mNumBox0.getNum(), -1);
        mpDialog->setMsgAnalyzeWorkText(2, static_cast<s32>(mNowMoney), -1);
        mpDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 12), -1);
        mpDialog->setSE(nGUIExt::TRG_DECIDE, 0xb7, nullptr);
        mpDialog->setSE(nGUIExt::TRG_CANCEL, 5, nullptr);
        break;
    default:
        mpDialog->kill();
        mpDialog = nullptr;
        return;
    }
    
    mpDialog->setMode(uGUISystemMsg::MODE_YON);
    mpDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3), 0, nHuman::JOB_ID_NONE, -1, true);
    mpDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4), 0, nHuman::JOB_ID_NONE, -1, true);
    mpDialog->setDefaultChoicePos(uGUISystemMsg::INSTYON_YES, -1);
    mpDialog->setCancelChoicePos(uGUISystemMsg::INSTYON_NO, -1);
    mpDialog->setBasePointerPriority(getNextBasePointerPriority(), 0);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpDialog, getUnitGroup());
    setWindowActive(false);
}

void uGUIShopBuy::setBuy() {
    sItemManager::cShop* pshop = sItemManager::getInstance()->getActiveShop();
    if (pshop == nullptr) {
        return;
    }
    if (mNumBox0.getNum() != 0) {
        setUseIItemMangerNetFunc(pshop->sItemManager::cShop::buyGoodsReq<uGUIShopBuy>(1u, mBuyGoodsIdx, static_cast<u32>(mNumBox0.getNum()), &::uGUIShopBuy::announceCallBack, static_cast<void*>(this)));
        static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF | 8192u;
    }
    if (mNumBox1.getNum() != 0) {
        if (mNumBox0.mCurrentNum != 0) {
            setUseIItemMangerNetFunc(pshop->sItemManager::cShop::buyGoodsReq<uGUIShopBuy>(0u, mBuyGoodsIdx, static_cast<u32>(mNumBox1.getNum()), &::uGUIShopBuy::dummyCallBack, static_cast<void*>(this)));
        } else {
            setUseIItemMangerNetFunc(pshop->sItemManager::cShop::buyGoodsReq<uGUIShopBuy>(0u, mBuyGoodsIdx, static_cast<u32>(mNumBox1.getNum()), &::uGUIShopBuy::announceCallBack1, static_cast<void*>(this)));
        }
        static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF | 8192u;
    }
    setGUIMove(false);
}

void uGUIShopBuy::setSell() {
    sItemManager::cShop* pshop = sItemManager::getInstance()->getActiveShop();
    if (pshop == nullptr) {
        return;
    }
    mItemList.deleteAll(true);
    if (mpSellItemInfo != nullptr) {
        CDataStorageItemUIDList* pNew = new (16u) CDataStorageItemUIDList(mpSellItemInfo->getUID(), mNowSelectNum, mpSellItemInfo->getBagType(), 0);
        if (pNew != nullptr) {
            mItemList.add(pNew);
            setUseIItemMangerNetFunc(pshop->sellItemReq(mItemList, &uGUIShopBuy::sellCallBack, this));
            static_cast<sGUIExt*>(sGUI::getInstance())->orItemCBF(sGUIExt::ITEMCBF_SELL);
        }
    }
    setGUIMove(false);
}

u32 uGUIShopBuy::evCtrlCursorLRBuy(cControl::Message* pMsg) {
    if (mpCtrl->getCurrentPos() != 2) {
        if (mpCtrl->getCurrentPos() == 1) {
            if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                setInputEvent(70u);
            } else {
                if (pMsg->reason == nGUIExt::TRG_LEFT) {
                    setInputEvent(69u);
                }
            }
        } else {
            if (mpCtrl->getCurrentPos() == 0) {
                if (pMsg->reason == nGUIExt::TRG_RIGHT) {
                    setInputEvent(68u);
                } else {
                    if (pMsg->reason == nGUIExt::TRG_LEFT) {
                        setInputEvent(67u);
                    }
                }
            }
        }
    } else {
        mButtonCursorPos = static_cast<u32>(mButtonCursorPos == 0);
        setInputEvent(71u);
    }
    return 1;
}

bool uGUIShopBuy::checkEnableUse() {
    if (mpBuyItemInfo != nullptr) {
        if (mpBuyItemInfo->mCategory != 3) {
            if (mpBuyItemInfo->mCategory == 5) {
                cContextInstHm* pcontext = sContextManager::getInstance()->getContextMyPlayer();
                if (pcontext != nullptr) {
                    u8 t0 = mpBuyItemInfo->getSex();
                    if (t0 == 3) {
                        if (cContextInterface::getSex(pcontext) != 1) {
                            return false;
                        } else {
                            u32 job = cContextInterface::getJob(pcontext);
                            if (mpBuyItemInfo->getUseJob(static_cast<unsigned char>(job))) {
                                u32 t1 = mpBuyItemInfo->getUseLv();
                                if (cContextInterface::getLv(static_cast<const cContextInstance*>(pcontext), static_cast<const cContextCharacter*>(nullptr)) >= static_cast<int>(t1)) {
                                    return true;
                                } else {
                                    return false;
                                }
                            } else {
                                return false;
                            }
                        }
                    } else {
                        if ((t0 == 2) && (cContextInterface::getSex(pcontext) != 0)) {
                            return false;
                        }
                        u32 job = cContextInterface::getJob(pcontext);
                        if (mpBuyItemInfo->getUseJob(static_cast<unsigned char>(job))) {
                            u32 t1 = mpBuyItemInfo->getUseLv();
                            if (cContextInterface::getLv(static_cast<const cContextInstance*>(pcontext), static_cast<const cContextCharacter*>(nullptr)) >= static_cast<int>(t1)) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    return true;
                }
            } else {
                return true;
            }
        } else {
            cContextInstHm* pcontext = sContextManager::getInstance()->getContextMyPlayer();
            if (pcontext != nullptr) {
                u8 t0 = mpBuyItemInfo->getSex();
                if (t0 == 3) {
                    if (cContextInterface::getSex(pcontext) != 1) {
                        return false;
                    } else {
                        u32 job = cContextInterface::getJob(pcontext);
                        if (mpBuyItemInfo->getUseJob(static_cast<unsigned char>(job))) {
                            u32 t1 = mpBuyItemInfo->getUseLv();
                            if (cContextInterface::getLv(static_cast<const cContextInstance*>(pcontext), static_cast<const cContextCharacter*>(nullptr)) >= static_cast<int>(t1)) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    }
                } else {
                    if ((t0 == 2) && (cContextInterface::getSex(pcontext) != 0)) {
                        return false;
                    }
                    u32 job = cContextInterface::getJob(pcontext);
                    if (mpBuyItemInfo->getUseJob(static_cast<unsigned char>(job))) {
                        u32 t1 = mpBuyItemInfo->getUseLv();
                        if (cContextInterface::getLv(static_cast<const cContextInstance*>(pcontext), static_cast<const cContextCharacter*>(nullptr)) >= static_cast<int>(t1)) {
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        return false;
                    }
                }
            } else {
                return true;
            }
        }
    } else {
        return true;
    }
}

void uGUIShopBuy::announceCallBack(void* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 136)) > -1) {
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->mItemCBF = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 8792)) & 0xFFFFDFFFu;
        if (mpBuyItemInfo != nullptr) {
            MT_CTSTR t1 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 5u);
            static_cast<sGUIExt*>(t0)->requestAnnounce(t1, 0u, mpBuyItemInfo->getItemName(), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        }
    }
}

void uGUIShopBuy::dummyCallBack(void*) {
    static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & 0xFFFFDFFFu;
}

void uGUIShopBuy::announceCallBack1(void* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pParam) + 136)) > -1) {
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->mItemCBF = (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 8792)) & 0xFFFFDFFFu;
        if (mpBuyItemInfo != nullptr) {
            MT_CTSTR t1 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 5u);
            static_cast<sGUIExt*>(t0)->requestAnnounce(t1, 0u, mpBuyItemInfo->getItemName(), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        }
    }
}

void uGUIShopBuy::sellCallBack(void*) {
    static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF = static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & 0xFFFFEFFFu;
    if (mItemList.mLength != 0) {
        u32 v0_0 = mItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mItemList.mpArray[i0_3];
                v1_0 = mItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mItemList.mpArray));
    }
    mItemList.mpArray = nullptr;
    mItemList.mBufsiz = 0;
    mItemList.mLength = 0;
}

void uGUIShopBuy::setInfoBuy(u32 GoodsIdx, const rItemList::rItemParam* pItem, u64 Price) {
    if (!mIsEndLoadResource) {
        setGUIMove(false);
        return;
    }
    
    if (pItem == nullptr) {
        return;
    }
    
    mpBuyItemInfo = pItem;
    mPrice = Price;
    mBuyGoodsIdx = GoodsIdx;
    mIsGoldType = true;
    setGUIMove(true);
    
    for (u32 i = 0; i < nCharacterData::ITEM_BAG_TYPE_MAX; ++i) {
        mBuyHaveMax[i] = 0;
    }
    
    CommonU32Vec storageList;
    storageList.setAutoDelete(true);
    sItemManager::getInstance()->getFillterStorageList(sItemManager::STORAGE_FILLTER_TYPE_SHOP, storageList);
    for (u32 idx = 0; idx < storageList.length(); ++idx) {
        nCharacterData::ITEM_BAG_TYPE storageType = static_cast<nCharacterData::ITEM_BAG_TYPE>(storageList.at(idx)->m_unvalue);
        if (!sItemManager::getInstance()->isInGameLimitBagType(storageType, sItemManager::LIMIT_TYPE_IN)) {
            mBuyHaveMax[storageType] = 0;
        } else {
            sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
            if (pBag != nullptr) {
                if (storageType == nCharacterData::ITEM_BAG_TYPE_EX_STORAGE) {
                    mBuyHaveMax[nCharacterData::ITEM_BAG_TYPE_STORAGE] += pBag->getItemAddMaxNum(mpBuyItemInfo->getItemId());
                } else {
                    mBuyHaveMax[storageType] += pBag->getItemAddMaxNum(mpBuyItemInfo->getItemId());
                }
            }
        }
    }
    
    initParams();
}

void uGUIShopBuy::initParams() {
    mNowSelectNum = 0;
    mNowMoney = 0;
    mNumBox0.setNum(0);
    mNumBox1.setNum(0);
    if (mpCtrl != nullptr) {
        mpCtrl->setCurrentPos(0, false);
    }
    if (mMode == 2) {
        if (mNumBox0.mCurrentNum == 0) {
            mButton0.setEnable(false);
        } else {
            mButton0.setEnable(true);
        }
    } else {
        if (mMode == 1) {
            if (mNumBox0.mCurrentNum == 0) {
                if (mNumBox1.mCurrentNum != 0) {
                    mButton0.setEnable(true);
                } else {
                    mButton0.setEnable(false);
                }
            } else {
                mButton0.setEnable(true);
            }
        } else {
            mButton0.setEnable(false);
        }
    }
    mButton0.setBtnSize(mButtonSizeX, true);
    updateMoney();
    updateCursor();
}

void uGUIShopBuy::setInfoSell(const nGUIItem::cItem* pItemInfo) {
    if (pItemInfo == nullptr) {
        return;
    }
    mpSellItemInfo = pItemInfo;
    mSellHaveMax = pItemInfo->getNum();
    setGUIMove(true);
    initParams();
    mNumBox0.resetInputRange(1, static_cast<s32>(getSellNumMax()));
    updateMoney();
    if (mMode == 2) {
        if (mNumBox0.mCurrentNum == 0) {
            mButton0.setEnable(false);
        } else {
            mButton0.setEnable(true);
        }
    } else {
        if (mMode == 1) {
            if (mNumBox0.mCurrentNum == 0) {
                if (mNumBox1.mCurrentNum != 0) {
                    mButton0.setEnable(true);
                } else {
                    mButton0.setEnable(false);
                }
            } else {
                mButton0.setEnable(true);
            }
        } else {
            mButton0.setEnable(false);
        }
    }
    mButton0.setBtnSize(mButtonSizeX, true);
}

bool uGUIShopBuy::isActive() {
    if ((mBaseF & 128u) != 0) {
        if (isNoRegistSystemCallBack()) {
            return false;
        }
    }
    return true;
}

void uGUIShopBuy::initIcon() {
    if (mpMoneyMark == nullptr) {
        return;
    }
    if (!mIsGoldType) {
        mpMoneyMark->setCurrentFrame(1.0f, true);
    } else {
        mpMoneyMark->setCurrentFrame(0.0f, true);
    }
}

const MtDTI& uGUIShopBuy::getDTI() const {
    return uGUIShopBuy::DTI;
}

template sItemManager::stRequest* sItemManager::cShop::sellItemReq<uGUIShopBuy>(MtTypedArray<CDataStorageItemUIDList>&, void(uGUIShopBuy::*)(void*), void*);

template sItemManager::stRequest* sItemManager::cShop::buyGoodsReq<uGUIShopBuy>(unsigned int, unsigned int, unsigned int, void(uGUIShopBuy::*)(void*), void*);

