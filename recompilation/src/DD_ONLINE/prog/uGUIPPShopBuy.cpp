// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPPShopBuy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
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
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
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

inline uGUIPPShopBuy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPPShopBuy::MyDTI uGUIPPShopBuy::DTI("uGUIPPShopBuy", &::uGUIBase::DTI, 3936ul, 0u, 0u);

MtObject* uGUIPPShopBuy::MyDTI::newInstance() const {
    return new (16u) uGUIPPShopBuy;
}

void* uGUIPPShopBuy::operator new(size_t sz, u32 align) {
    return uGUIPPShopBuy::getAllocator()->memAlloc(sz, align, uGUIPPShopBuy::DTI.getID());
}

uGUIPPShopBuy::uGUIPPShopBuy() : uGUIBase(0u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpCtrl(nullptr), mpDialog(nullptr), mpMoney(nullptr), mItemId(0u), mItemPrice(0u), mSavePrice(0u), mBuyLimit(0u), mBagNum(0u), mBagPrice(0u), mStorageNum(0u), mStoragePrice(0u), mLimit(), mIsDecide(false), mIsCancel(false), mIsFocus(false), mIsActive(false), mButtonPos(BUTTON_POS_OK) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIShopBuy"), 0, false);
}

uGUIPPShopBuy::~uGUIPPShopBuy() {
    if (mpDialog != nullptr) {
        mpDialog->mEndType = 0;
        mpDialog->end();
    }
    mpDialog = nullptr;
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

void uGUIPPShopBuy::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12u), true);
    setPlay(true);
    initBuy();
}

void uGUIPPShopBuy::initBuy() {
    cGUIInstAnimation* pInst;
    cGUIObjMessage* pMsg;
    setPlayingFlow(getFlow(4), true);
    play(0.0f);
    getCastObject<cGUIObjMessage*>(pMsg, 4, 3);
    if (pMsg != nullptr) {
        setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 9), 0, false);
    }
    getCastInstance<cGUIInstAnimation*>(pInst, 238);
    if (pInst != nullptr) {
        cGUIUtility::setCurrentFrame(pInst, 2.0f, true);
        getCastObject<cGUIObjMessage*>(pMsg, pInst, 12);
        if (pMsg != nullptr) {
            setObjectMessage(pMsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
        }
        getCastObject<cGUIObjMessage*>(mpMoney, pInst, 8);
    }
    getCastInstance<cGUIInstAnimation*>(pInst, 253);
    if (pInst != nullptr) {
        mBagBox.setup(this, pInst, 0, 99, 0);
        mBagBox.useComma();
    }
    getCastInstance<cGUIInstAnimation*>(pInst, 255);
    if (pInst != nullptr) {
        mStorageBox.setup(this, pInst, 0, 99, 0);
        mStorageBox.useComma();
    }
    const f32 btnSize = static_cast<f32>(getVariableInitParamS32FromId(6));
    getCastInstance<cGUIInstAnimation*>(pInst, 248);
    mDecide.setup(this, pInst, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6), btnSize);
    mDecide.setBtnSize(btnSize, true);
    getCastInstance<cGUIInstAnimation*>(pInst, 249);
    mCancel.setup(this, pInst, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8), btnSize);
    mCancel.setBtnSize(btnSize, true);
    getCastInstance<cGUIInstAnimation*>(pInst, 273);
    mGuide.setup(this, pInst, 0.0f);
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData tblGuide[1] = { uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM) };
    for (u32 i = 0; i < 1; i++) {
        mTblGuide[i].copy(tblGuide[i]);
    }
    mGuide.setGuideTable(mTblGuide);
    deleteControl(mpCtrl);
    mpCtrl = static_cast<uGUIBase::cVerticalList*>(createControl<uGUIBase::cVerticalList>(3, nullptr, 1));
    if (mpCtrl != nullptr) {
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlCursorUD, nGUIExt::BTN_START, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlCursorUD, nGUIExt::TRG_DOWN, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlCursorLR, nGUIExt::TRG_LEFT, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlCursorLR, nGUIExt::TRG_RIGHT, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlStartNumEdit, nGUIExt::TRG_START, nullptr);
        mpCtrl->setMessageEvent<uGUIPPShopBuy>(&uGUIPPShopBuy::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        mpCtrl->setTrgLoop(true);
        mpCtrl->setCurrentPos(0, false);
        mpCtrl->setFocus(true);
        mDecide.addMouseTouchList(mpCtrl, 2, 0, true);
        mCancel.addMouseTouchList(mpCtrl, 2, 1, true);
        mBagBox.addMouseTouchList(mpCtrl, 0);
        mStorageBox.addMouseTouchList(mpCtrl, 1);
    }
    mIsActive = false;
    mIsFocus = false;
    if (mpCtrl != nullptr) {
        mpCtrl->orCtrlF(8u);
        mpCtrl->setFocus(false);
    }
    setWindowActive(false);
    setVisible(false);
    setDraw(false);
    setNextFunc(&uGUIPPShopBuy::updateWait);
}

void uGUIPPShopBuy::kill() {
    this->uGUIBase::kill();
}

bool uGUIPPShopBuy::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SHOP_BUY_GUI"), 129u, 1469516269l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SHOP_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPPShopBuy::updatePtr() {
}

void uGUIPPShopBuy::moveInput() {
    const cReferenceUINumBox::MODE bagbox_mode = mBagBox.getMode();
    const cReferenceUINumBox::MODE storage_mode = mStorageBox.getMode();
    mBagBox.moveInput();
    mStorageBox.moveInput();
    if (bagbox_mode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        return;
    }
    if (storage_mode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        return;
    }
    if (mpCtrl == nullptr) {
        return;
    }
    mpCtrl->execute();
}

void uGUIPPShopBuy::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            updateCursor();
            mIsFocus = false;
            cVerticalList* t0 = mpCtrl;
            if (t0 != nullptr) {
                t0->mCtrlF = t0->mCtrlF | 8u;
                t0->setFocus(false);
                setWindowActive(false);
                mIsCancel = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            } else {
                setWindowActive(false);
                mIsCancel = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            }
            break;
        }
        case 1:
        {
            updateCursor();
            mBagBox.pushLArrow(-1);
            updateItem();
            break;
        }
        case 2:
        {
            updateCursor();
            mBagBox.pushRArrow(1);
            updateItem();
            break;
        }
        case 3:
        {
            updateCursor();
            mStorageBox.pushLArrow(-1);
            updateItem();
            break;
        }
        case 4:
        {
            updateCursor();
            mStorageBox.pushRArrow(1);
            updateItem();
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
            mIsFocus = false;
            cVerticalList* t1 = mpCtrl;
            if (t1 != nullptr) {
                t1->mCtrlF = t1->mCtrlF | 8u;
                t1->setFocus(false);
                setWindowActive(false);
                openDialog();
            } else {
                setWindowActive(false);
                openDialog();
            }
            break;
        }
        case 9:
        {
            updateCursor();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
            break;
        }
        case 11:
        {
            updateCursor();
            if (mpCtrl != nullptr) {
                if (mpCtrl->mCurrentPos != 0) {
                    mStorageBox.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
                } else {
                    mBagBox.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
                }
            } else {
                mBagBox.setMode(uGUIBase::cReferenceUINumBox::MODE_EDIT);
            }
            break;
        }
        default:
        {
            mBagBox.moveEvent();
            mStorageBox.moveEvent();
            updateItem();
            break;
        }
    }
}

void uGUIPPShopBuy::updateItem() {
    mBagNum = mBagBox.getNum();
    mStorageNum = mStorageBox.getNum();
    if (mBagNum + mStorageNum > mBuyLimit) {
        if (mpCtrl == nullptr || mpCtrl->getCurrentPos() == LIST_V_BUY_MYBAG) {
            mStorageNum = mBuyLimit - mBagNum;
        } else if (mpCtrl->getCurrentPos() == LIST_V_BUY_BOX) {
            mBagNum = mBuyLimit - mStorageNum;
        }
        mBagBox.setNum(mBagNum);
        mStorageBox.setNum(mStorageNum);
    }
    if (mpMoney != nullptr) {
        MtString str;
        cGUIUtility::makeNumberString(str, (mBagNum + mStorageNum) * mItemPrice, false);
        setObjectMessage(mpMoney, str.ptr(), 0u, false);
    }
    if (isBuyCheck()) {
        mDecide.setEnable(true);
    } else {
        mDecide.setEnable(false);
    }
}

void uGUIPPShopBuy::updateCursor() {
    if (mpCtrl != nullptr) {
        if (mpCtrl->getCurrentPos() != 2) {
            if (mpCtrl->getCurrentPos() == 1) {
                mBagBox.uGUIBase::cReferenceUINumBox::setFocus(false);
                mStorageBox.uGUIBase::cReferenceUINumBox::setFocus(true);
                mDecide.uGUIBase::cReferenceUIButton::setFocus(false);
                mCancel.uGUIBase::cReferenceUIButton::setFocus(false);
                mGuide.setDispBit(1u);
            } else {
                if (mpCtrl->getCurrentPos() == 0) {
                    mBagBox.uGUIBase::cReferenceUINumBox::setFocus(true);
                    mStorageBox.uGUIBase::cReferenceUINumBox::setFocus(false);
                    mDecide.uGUIBase::cReferenceUIButton::setFocus(false);
                    mCancel.uGUIBase::cReferenceUIButton::setFocus(false);
                    mGuide.setDispBit(1u);
                } else {
                    mGuide.setDispBit(0u);
                }
            }
        } else {
            u32 t0 = mButtonPos;
            mBagBox.uGUIBase::cReferenceUINumBox::setFocus(false);
            mStorageBox.uGUIBase::cReferenceUINumBox::setFocus(false);
            if (t0 != 0) {
                mDecide.uGUIBase::cReferenceUIButton::setFocus(false);
                mCancel.uGUIBase::cReferenceUIButton::setFocus(true);
            } else {
                mDecide.uGUIBase::cReferenceUIButton::setFocus(true);
                mCancel.uGUIBase::cReferenceUIButton::setFocus(false);
            }
            mGuide.setDispBit(0u);
        }
    } else {
        mBagBox.uGUIBase::cReferenceUINumBox::setFocus(true);
        mStorageBox.uGUIBase::cReferenceUINumBox::setFocus(false);
        mDecide.uGUIBase::cReferenceUIButton::setFocus(false);
        mCancel.uGUIBase::cReferenceUIButton::setFocus(false);
        mGuide.setDispBit(1u);
    }
}

void uGUIPPShopBuy::openDialog() {
    uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
    if ((mpDialog = t0) == nullptr) {
        return;
    }
    t0->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
    t0->mPointerPrioRange = 1;
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(mItemId);
    if (pParam != nullptr) {
        uGUISystemMsg* t1 = mpDialog;
        t1->setMsgAnalyzeWorkText(0u, pParam->getItemName(), -1);
        mpDialog->setMsgAnalyzeWorkText(1u, static_cast<s32>(mStorageNum + mBagNum), -1);
        mpDialog->setMsgAnalyzeWorkText(2u, static_cast<s32>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3848)) * (mStorageNum + mBagNum)), -1);
        uGUISystemMsg* t2 = mpDialog;
        t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 39u), -1);
        mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
        mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
        uGUISystemMsg* t3 = mpDialog;
        t3->mMode = 2;
        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t4 = mpDialog;
        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpDialog->setDefaultChoicePos(0, -1);
        mpDialog->setCancelChoicePos(1, -1);
        sUnit* t5 = sUnit::getInstance();
        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
    } else {
        mpDialog->setMsgAnalyzeWorkText(1u, static_cast<s32>(mStorageNum + mBagNum), -1);
        mpDialog->setMsgAnalyzeWorkText(2u, static_cast<s32>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3848)) * (mStorageNum + mBagNum)), -1);
        uGUISystemMsg* t2 = mpDialog;
        t2->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 39u), -1);
        mpDialog->setSE(nGUIExt::TRG_DECIDE, 182u, static_cast<rSoundRequest*>(nullptr));
        mpDialog->setSE(nGUIExt::TRG_CANCEL, 5u, static_cast<rSoundRequest*>(nullptr));
        uGUISystemMsg* t3 = mpDialog;
        t3->mMode = 2;
        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t4 = mpDialog;
        t4->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 8u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpDialog->setDefaultChoicePos(0, -1);
        mpDialog->setCancelChoicePos(1, -1);
        sUnit* t5 = sUnit::getInstance();
        t5->addBottom(static_cast<MOVE_LINE>(t5->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpDialog), getUnitGroup());
    }
    mpDialog->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIPPShopBuy::beginBuy(u32 itemId, u64 price, u64 savePrice, s32 limit) {
    mIsActive = true;
    mItemId = itemId;
    mItemPrice = price;
    mSavePrice = savePrice;
    mBuyLimit = static_cast<u32>(limit);
    mBagNum = 0;
    mStorageNum = 0;
    mIsDecide = false;
    mIsCancel = false;
    mButtonPos = 0;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPPShopBuy::updateInit);
}

void uGUIPPShopBuy::updateInit() {
    setupBuy();
    setFocusBuy(true);
    setVisible(true);
    setDraw(true);
    setNextFunc(&uGUIPPShopBuy::updateMove);
}

__attribute__((weak)) void uGUIPPShopBuy::endBuy() {
    DDON_STUB("uGUIPPShopBuy::endBuy")
    /* stub */
}

void uGUIPPShopBuy::updateWait() {
}

u32 uGUIPPShopBuy::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIPPShopBuy::evCtrlDecide(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (mpCtrl->getCurrentPos() != 2) {
            if (static_cast<unsigned int>(mpCtrl->getCurrentPos()) <= 1) {
                mpCtrl->setCurrentPos(2, false);
                mButtonPos = 0;
                setInputEvent(71u);
            }
        } else {
            if (mButtonPos != 0) {
                setInputEvent(66u);
            } else {
                if ((getItemNum() + mBagNum) != 0) {
                    if (mSavePrice < (getItemPrice() * (getItemNum() + mBagNum))) {
                        setInputEvent(75u);
                    } else {
                        setInputEvent(72u);
                    }
                } else {
                    setInputEvent(75u);
                }
            }
        }
    } else {
        mButtonPos = 0;
        setInputEvent(71u);
    }
    return 1;
}

u32 uGUIPPShopBuy::evCtrlCursorUD(cControl::Message* pMsg) {
    setInputEvent(71u);
    return 1;
}

u32 uGUIPPShopBuy::evCtrlCursorLR(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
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
            mButtonPos = static_cast<u32>(mButtonPos == 0);
            setInputEvent(71u);
        }
    } else {
        if (pMsg->reason == nGUIExt::TRG_RIGHT) {
            setInputEvent(68u);
        } else {
            if (pMsg->reason == nGUIExt::TRG_LEFT) {
                setInputEvent(67u);
            }
        }
    }
    return 1;
}

u32 uGUIPPShopBuy::evCtrlStartNumEdit(cControl::Message* pMsg) {
    if (mpCtrl != nullptr) {
        if (mpCtrl->mCurrentPos != 2) {
            setInputEvent(77u);
        }
    } else {
        setInputEvent(77u);
    }
    return 1;
}

u32 uGUIPPShopBuy::evCtrlMouseClick(cControl::Message* pMsg) {
    switch (mpCtrl != nullptr ? mpCtrl->getCurrentPos() : 0) {
    case LIST_V_BUY_MYBAG:
    case LIST_V_BUY_BOX:
        switch (pMsg->click_vol) {
        case 0:
            if ((mpCtrl != nullptr ? mpCtrl->getCurrentPos() : 0) == LIST_V_BUY_MYBAG) {
                setInputEvent(INPUTEVENT_PUSH0_LARROW);
            } else {
                setInputEvent(INPUTEVENT_PUSH1_LARROW);
            }
            break;
        case 1:
            if ((mpCtrl != nullptr ? mpCtrl->getCurrentPos() : 0) == LIST_V_BUY_MYBAG) {
                setInputEvent(INPUTEVENT_PUSH0_RARROW);
            } else {
                setInputEvent(INPUTEVENT_PUSH1_RARROW);
            }
            break;
        case 2:
            setInputEvent(INPUTEVENT_STARTEDIT);
            break;
        }
        break;
    case LIST_V_BUY_BUTTON:
        if (pMsg->click_vol == CLICK_OK) {
            mButtonPos = BUTTON_POS_OK;
            if (isBuyCheck()) {
                setInputEvent(INPUTEVENT_DECIDE);
            } else {
                setInputEvent(INPUTEVENT_DENY);
            }
        } else {
            mButtonPos = BUTTON_POS_NG;
            setInputEvent(INPUTEVENT_END);
        }
        break;
    }
    return 1;
}

void uGUIPPShopBuy::setupBuy() {
    if (mItemPrice != 0) {
        mBuyLimit = (mBuyLimit < (mSavePrice / mItemPrice)) ? mBuyLimit : static_cast<unsigned int>(mSavePrice / mItemPrice);
        calcBagHaveNum();
        u32 t0 = mBuyLimit;
        unsigned int t1 = mLimit[0];
        mBagBox.resetInputRange(0, static_cast<s32>((mLimit[1] < t0) ? mLimit[1] : t0));
        mStorageBox.resetInputRange(0, static_cast<s32>((t1 < t0) ? t1 : t0));
        mBagBox.setNum(0);
        mStorageBox.setNum(0);
        updateItem();
        if (mpCtrl != nullptr) {
            mpCtrl->setCurrentPos(0, false);
        }
        updateCursor();
    } else {
        calcBagHaveNum();
        u32 t0 = mBuyLimit;
        unsigned int t1 = mLimit[0];
        mBagBox.resetInputRange(0, static_cast<s32>((mLimit[1] < t0) ? mLimit[1] : t0));
        mStorageBox.resetInputRange(0, static_cast<s32>((t1 < t0) ? t1 : t0));
        mBagBox.setNum(0);
        mStorageBox.setNum(0);
        updateItem();
        if (mpCtrl != nullptr) {
            mpCtrl->setCurrentPos(0, false);
        }
        updateCursor();
    }
}

void uGUIPPShopBuy::calcBagHaveNum() {
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
    if (pBag != nullptr) {
        mLimit[0] = pBag->getItemAddMaxNum(mItemId);
        sItemManager::cItemBag* t0 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
        if (t0 != nullptr) {
            mLimit[1] = t0->getItemAddMaxNum(mItemId);
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mLimit[2] = t1->getItemAddMaxNum(mItemId);
            }
        } else {
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mLimit[2] = t1->getItemAddMaxNum(mItemId);
            }
        }
    } else {
        sItemManager::cItemBag* t0 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
        if (t0 != nullptr) {
            mLimit[1] = t0->getItemAddMaxNum(mItemId);
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mLimit[2] = t1->getItemAddMaxNum(mItemId);
            }
        } else {
            sItemManager::cItemBag* t1 = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
            if (t1 != nullptr) {
                mLimit[2] = t1->getItemAddMaxNum(mItemId);
            }
        }
    }
}

void uGUIPPShopBuy::updateMove() {
    mBagBox.uGUIBase::cReferenceUINumBox::update();
    mStorageBox.uGUIBase::cReferenceUINumBox::update();
    if (mpDialog == nullptr) {
        return;
    }
    if (mpDialog->mResult != RESULT_EXIT) {
        return;
    }
    if (mpDialog->getChoicePos(-1) != 0) {
        mIsFocus = true;
        cVerticalList* t0 = mpCtrl;
        if (t0 != nullptr) {
            t0->mCtrlF = t0->mCtrlF & 0xFFFFFFF7u;
            t0->setFocus(true);
        }
        setWindowActive(true);
        if (mpDialog != nullptr) {
            mpDialog->mEndType = 0;
            mpDialog->end();
        }
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    } else {
        mIsDecide = true;
        if (mpDialog != nullptr) {
            mpDialog->mEndType = 0;
            mpDialog->end();
        }
        mpDialog = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    }
}

const MtDTI& uGUIPPShopBuy::getDTI() const {
    return uGUIPPShopBuy::DTI;
}

