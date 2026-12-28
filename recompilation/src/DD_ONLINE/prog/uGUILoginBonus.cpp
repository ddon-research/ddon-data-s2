// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUILoginBonus.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/StampBonus.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUILoginBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUILoginBonus::MyDTI uGUILoginBonus::DTI("uGUILoginBonus", &::uGUIBase::DTI, 11824ul, 0u, 0u);

MtObject* uGUILoginBonus::MyDTI::newInstance() const {
    return new (16u) uGUILoginBonus;
}

void* uGUILoginBonus::operator new(size_t sz, u32 align) {
    return uGUILoginBonus::getAllocator()->memAlloc(sz, align, uGUILoginBonus::DTI.getID());
}

uGUILoginBonus::uGUILoginBonus() : uGUIBase(1u, false) {
    mStat = 0;
    mObj.date = nullptr;
    mObj.name = nullptr;
    mObj.title_jap = nullptr;
    mObj.title_eng = nullptr;
    mInst.close = nullptr;
    mInst.scrbar = nullptr;
    mInst.msg_btn = nullptr;
    mInst.msg_tab = nullptr;
    mInst.msg_date = nullptr;
    mInst.msg_name = nullptr;
    mInst.msg_title = nullptr;
    mInst.null_detail = nullptr;
    mInst.null_scr = nullptr;
    mInst.null_all = nullptr;
    mInst.null = nullptr;
    mpPopDetail = nullptr;
    mpCtrl = nullptr;
    mpSeRes = nullptr;
    mpGUIRes = nullptr;
    mCtrlStat = 1;
    mOldLocateCum = 0;
    mOldLocateSeq = 0;
    mpMatCtrl = nullptr;
    mpBtnCtrl = nullptr;
    mpTabCtrl = nullptr;
    mPointerPos = MtVector2::Zero;
    mIsCallFromMenu = false;
    mIsPushUpBtn = false;
    mIsMatrixClick = false;
    mDrawItemId = 0;
    mSelectItemId = 0;
    for (u32 i = 0; i < 10; ++i) {
        mAnmIdx[i] = -1;
    }
    mBaseF |= 2128u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUILoginBonus"), 0u, false);
    mOpenSeNo = 39u;
}

uGUILoginBonus::~uGUILoginBonus() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSeRes == nullptr) {
        return;
    }
    mpSeRes->release();
    mpSeRes = nullptr;
}

void uGUILoginBonus::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUILoginBonus::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_LOGINBONUS_GUI"), 129u, 1434077486l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_STAMPBONUS_GMD", 0u)) {
                if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_LOGIN_SRQR"), 129u, 0l))) == nullptr)) {
                    return false;
                }
                return true;
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_STAMPBONUS_GMD", 0u)) {
            if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_LOGIN_SRQR"), 129u, 0l))) == nullptr)) {
                return false;
            }
            return true;
        }
    }
    return false;
}

void uGUILoginBonus::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_MENU), true);
    getCastInstance(mInst.null, 3);
    getCastInstance(mInst.null_all, 4);
    getCastInstance(mInst.null_scr, 20);
    getCastInstance(mInst.null_detail, 130);
    getCastInstance(mInst.msg_title, 9);
    getCastInstance(mInst.msg_name, 14);
    getCastInstance(mInst.msg_date, 15);
    getCastInstance(mInst.msg_tab, 10);
    getCastInstance(mInst.msg_btn, 12);
    getCastInstance(mInst.scrbar, 33);
    getCastInstance(mInst.close, 7);
    if (mInst.scrbar != nullptr) {
        mInst.scrbar->setVisible(false);
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStampBonusList();
    setupCtrl();
    if (mIsCallFromMenu) {
        setupMenu();
    } else if (mStat == LOGINBONUS_SEQUENCIAL) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->recieveStampBonus(1);
    } else if (mStat == LOGINBONUS_CUMULATIVE) {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->recieveStampBonus(2);
    }
    mpPopDetail = new (16u) uGUIPopDetail01(this, false);
    if (mpPopDetail != nullptr) {
        mpPopDetail->setDraw(false);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopDetail, getUnitGroup());
        mpPopDetail->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
    setFlowAndInit(getFlow(mStat), false);
    if (mInst.null_all != nullptr) {
        mInst.null_all->setVisible(false);
    }
    setPlay(true);
    setNextFunc(&uGUILoginBonus::setupServer);
}

__attribute__((weak)) void uGUILoginBonus::setupCtrl() {
    DDON_STUB("uGUILoginBonus::setupCtrl")
    /* stub */
}

__attribute__((weak)) void uGUILoginBonus::setupMenu() {
    DDON_STUB("uGUILoginBonus::setupMenu")
    /* stub */
}

void uGUILoginBonus::setupServer() {
    if (initServerData()) {
        setFlowAndInit(getFlow(mStat), false);
        setupList();
        setNextFunc(&uGUILoginBonus::updateInit);
    }
}

u32 uGUILoginBonus::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(72u);
    return 0;
}

u32 uGUILoginBonus::evCtrlAdjCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        cMatrix* t0 = mpMatCtrl;
        if (t0 != nullptr) {
            cControl* t1 = msg->pSender;
            if (t0 == t1) {
                nGUIExt::MSG_REASON t2 = msg->reason;
                s32 t3 = t0->getCurrentRow();
                if ((t3 == 0) && (t2 == nGUIExt::TRG_DOWN)) {
                    s32 t5 = t0->getOldPos();
                    t0->setCurrentPos(t5, false);
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        nGUIExt::MSG_REASON t8 = msg->reason;
                        if (t8 == nGUIExt::BTN_START) {
                            mIsPushUpBtn = true;
                        }
                    }
                    setInputEvent(70u);
                    return 0;
                }
                s32 t4 = t0->getRow();
                if (t3 == (t4 - 1)) {
                    if (t2 == nGUIExt::BTN_START) {
                        s32 t5 = t0->getOldPos();
                        t0->setCurrentPos(t5, false);
                        if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                            nGUIExt::MSG_REASON t8 = msg->reason;
                            if (t8 == nGUIExt::BTN_START) {
                                mIsPushUpBtn = true;
                            }
                        }
                        setInputEvent(70u);
                        return 0;
                    }
                }
                if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                    nGUIExt::MSG_REASON t8 = msg->reason;
                    if (t8 == nGUIExt::BTN_START) {
                        mIsPushUpBtn = true;
                    }
                }
                setInputEvent(70u);
                return 0;
            } else {
                if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                    nGUIExt::MSG_REASON t8 = msg->reason;
                    if (t8 == nGUIExt::BTN_START) {
                        mIsPushUpBtn = true;
                    }
                }
                setInputEvent(70u);
                return 0;
            }
        } else {
            if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                nGUIExt::MSG_REASON t8 = msg->reason;
                if (t8 == nGUIExt::BTN_START) {
                    mIsPushUpBtn = true;
                }
            }
            setInputEvent(70u);
            return 0;
        }
    } else {
        setInputEvent(70u);
        return 0;
    }
}

u32 uGUILoginBonus::evCtrlLClick(cControl::Message* msg) {
    s32 t0 = msg->click_vol;
    if (t0 != -1) {
        mCtrlStat = 0;
        cMatrix* t1 = mpMatCtrl;
        if (t1 != nullptr) {
            t1->setCurrentPos(t0, false);
            mIsMatrixClick = true;
            cMatrix* t3 = mpMatCtrl;
            if (t3 != nullptr) {
                cControl* t4 = msg->pSender;
                if (t3 == t4) {
                    nGUIExt::MSG_REASON t5 = msg->reason;
                    s32 t6 = t3->getCurrentRow();
                    if ((t6 == 0) && (t5 == nGUIExt::TRG_DOWN)) {
                        s32 t8 = t3->getOldPos();
                        t3->setCurrentPos(t8, false);
                        if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                            nGUIExt::MSG_REASON t11 = msg->reason;
                            if (t11 == nGUIExt::BTN_START) {
                                mIsPushUpBtn = true;
                            }
                        }
                        setInputEvent(70u);
                        return 0;
                    }
                    s32 t7 = t3->getRow();
                    if (t6 == (t7 - 1)) {
                        if (t5 == nGUIExt::BTN_START) {
                            s32 t8 = t3->getOldPos();
                            t3->setCurrentPos(t8, false);
                            if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                                nGUIExt::MSG_REASON t11 = msg->reason;
                                if (t11 == nGUIExt::BTN_START) {
                                    mIsPushUpBtn = true;
                                }
                            }
                            setInputEvent(70u);
                            return 0;
                        }
                    }
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        nGUIExt::MSG_REASON t11 = msg->reason;
                        if (t11 == nGUIExt::BTN_START) {
                            mIsPushUpBtn = true;
                        }
                    }
                    setInputEvent(70u);
                    return 0;
                } else {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        nGUIExt::MSG_REASON t11 = msg->reason;
                        if (t11 == nGUIExt::BTN_START) {
                            mIsPushUpBtn = true;
                        }
                    }
                    setInputEvent(70u);
                    return 0;
                }
            } else {
                if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                    nGUIExt::MSG_REASON t11 = msg->reason;
                    if (t11 == nGUIExt::BTN_START) {
                        mIsPushUpBtn = true;
                    }
                }
                setInputEvent(70u);
                return 0;
            }
        } else {
            mIsMatrixClick = true;
            if (msg != nullptr) {
                if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                    nGUIExt::MSG_REASON t11 = msg->reason;
                    if (t11 == nGUIExt::BTN_START) {
                        mIsPushUpBtn = true;
                    }
                }
            }
            setInputEvent(70u);
            return 0;
        }
    } else {
        mCtrlStat = 1;
        setInputEvent(66u);
        return 0;
    }
}

u32 uGUILoginBonus::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUILoginBonus::evCtrlAdjTab(cControl::Message* msg) {
    setInputEvent(71u);
    return 0;
}

void uGUILoginBonus::updateInit() {
    unsigned int v0_2;
    if (static_cast<unsigned long>(static_cast<int>(mStat)) > 3) {
        v0_2 = 0;
    } else {
        v0_2 = [](unsigned int x) -> unsigned int { switch (x) { case 0u: return 6; case 1u: return 3; case 2u: return 7; case 3u: return 4; default: return 6; } }(static_cast<int>(mStat));
    }
    setFlowAndInit(v0_2, false);
    if (mInst.null_all != nullptr) {
        mInst.null_all->setVisible(true);
    }
    switch (mStat) {
        case 0:
        {
            initCumulative();
            break;
        }
        case 1:
        {
            initSequencial();
            break;
        }
        case 2:
        {
            initCumulative();
            break;
        }
        case 3:
        {
            initSequencial();
            break;
        }
        default:
        {
            break;
        }
    }
    reset();
    setupFocus();
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->setFocus(true);
    }
    if (mpMatCtrl != nullptr) {
        mpMatCtrl->setFocus(true);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setFocus(true);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUILoginBonus::updateWait);
}

__attribute__((weak)) void uGUILoginBonus::setupListData(u32 idx) {
    DDON_STUB("uGUILoginBonus::setupListData")
    /* stub */
}

void uGUILoginBonus::kill() {
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUILoginBonus::updatePtr() {
    if (mpPopDetail == nullptr) {
        return;
    }
    if (mpPopDetail->isEnable()) {
        return;
    }
    mpPopDetail = nullptr;
}

void uGUILoginBonus::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    
    cGUIInstNull* const t1 = mpInstNullBase;
    if (t1 != nullptr) {
        t1->setScaleX(fScaleRate);
        t1->setScaleY(fScaleRate);
        t1->setScaleZ(fScaleRate);
    }
    
    if (mpPopDetail != nullptr) {
        cGUIInstNull* const t2 = mInst.null_detail;
        if (t2 != nullptr) {
            t2->setScaleX(fScaleRate);
            t2->setScaleY(fScaleRate);
            t2->setScaleZ(fScaleRate);
        }
        MtVector2 pos = getInstanceScreenPos(mInst.null_detail, mPos);
        mpPopDetail->mPos = MtVector3(pos.x, pos.y, 0.0f);
    }
}

void uGUILoginBonus::initCumulative() {
    getCastObjectMessage(mObj.name, mInst.msg_name, 4, getGMDMsg(0, 0));
    for (u32 cnt = 0; cnt < 10; cnt++) {
        mListCumIcon[cnt].mIcon.update();
        cGUIUtility::setCurrentFrame(mListCumIcon[cnt].mpTexEf, 1.0f, true);
        cGUIUtility::setCurrentFrame(mListCumIcon[cnt].mpTexMsk, 1.0f, true);
        cGUIUtility::setCurrentFrame(mListCumIcon[cnt].mpTexSt, 1.0f, true);
    }
}

void uGUILoginBonus::initSequencial() {
    getCastObjectMessage(mObj.name, mInst.msg_name, 4, getGMDMsg(1, 0));
    for (u32 cnt = 0; cnt < 8; cnt++) {
        mListSeqIcon[cnt].mIcon.update();
        cGUIUtility::setCurrentFrame(mListSeqIcon[cnt].mpTexEf, 0.0f, true);
        cGUIUtility::setCurrentFrame(mListSeqIcon[cnt].mpTexMsk, 0.0f, true);
        cGUIUtility::setCurrentFrame(mListSeqIcon[cnt].mpTexSt, 0.0f, true);
    }
}

void uGUILoginBonus::reset() {
    mCtrlStat = LOGINBONUS_BTN_CTRL;
    mOldLocateCum = 0;
    mOldLocateSeq = 0;
    mPointerPos = MtVector2::Zero;
    hideItemDetail();
    mpMatCtrl->setCurrentPos(0, false);
    switch (mStat) {
    case LOGINBONUS_CUMULATIVE:
    case LOGINBONUS_CUMULATIVE_MENU:
        resetDispAndExecute(mListCumIcon, 10, true);
        resetDispAndExecute(mListSeqIcon, 8, false);
        break;
    case LOGINBONUS_SEQUENCIAL:
    case LOGINBONUS_SEQUENCIAL_MENU:
        resetDispAndExecute(mListCumIcon, 10, false);
        resetDispAndExecute(mListSeqIcon, 8, true);
        break;
    }
}

void uGUILoginBonus::setupFocus() {
    for (u32 cnt = 0; cnt < getSum(mStat); cnt++) {
        stIconInfo* pIcon = getIcon(cnt);
        if (pIcon != nullptr) {
            pIcon->mIcon.setFocus(false);
        }
    }
    switch (mCtrlStat) {
    case LOGINBONUS_MAT_CTRL:
        mBtn.setFocus(false);
        switch (mStat) {
        case LOGINBONUS_CUMULATIVE:
        case LOGINBONUS_CUMULATIVE_MENU:
            mListCumIcon[mpMatCtrl->getCurrentPos()].mIcon.setFocus(true);
            break;
        case LOGINBONUS_SEQUENCIAL:
        case LOGINBONUS_SEQUENCIAL_MENU:
            mListSeqIcon[mpMatCtrl->getCurrentPos()].mIcon.setFocus(true);
            break;
        }
        break;
    case LOGINBONUS_BTN_CTRL:
        mBtn.setFocus(true);
        break;
    }
}

void uGUILoginBonus::updateWait() {
    switch (mStat) {
        case 0:
        {
            initCumulative();
            mpMatCtrl->resetItemNum(10, 5, static_cast<const u32*>(nullptr), mOldLocateCum, 0u);
            mListCumIcon[mpMatCtrl->mCurrentPos].mIcon.uGUIBase::cReferenceUIIconItem::update();
            if (mCtrlStat == 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(getBasePointerPriority());
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            } else {
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            }
            break;
        }
        case 1:
        {
            initSequencial();
            mpMatCtrl->resetItemNum(8, 4, static_cast<const u32*>(nullptr), mOldLocateSeq, 0u);
            mListSeqIcon[mpMatCtrl->mCurrentPos].mIcon.uGUIBase::cReferenceUIIconItem::update();
            if (mCtrlStat == 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(getBasePointerPriority());
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            } else {
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            }
            break;
        }
        case 2:
        {
            initCumulative();
            mpMatCtrl->resetItemNum(10, 5, static_cast<const u32*>(nullptr), mOldLocateCum, 0u);
            mListCumIcon[mpMatCtrl->mCurrentPos].mIcon.uGUIBase::cReferenceUIIconItem::update();
            if (mCtrlStat == 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(getBasePointerPriority());
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            } else {
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            }
            break;
        }
        case 3:
        {
            initSequencial();
            mpMatCtrl->resetItemNum(8, 4, static_cast<const u32*>(nullptr), mOldLocateSeq, 0u);
            mListSeqIcon[mpMatCtrl->mCurrentPos].mIcon.uGUIBase::cReferenceUIIconItem::update();
            if (mCtrlStat == 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(getBasePointerPriority());
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            } else {
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            }
            break;
        }
        default:
        {
            if (mCtrlStat == 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(getBasePointerPriority());
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            } else {
                callStampEffect();
                if (mpBtnCtrl != nullptr) {
                    if (mBtn.uGUIBase::cReferenceUIButton::isFocus()) {
                        (&mBtn)->update();
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    } else {
                        mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                        updateItemDetail();
                    }
                } else {
                    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                    updateItemDetail();
                }
            }
            break;
        }
    }
}

void uGUILoginBonus::makeItemName(MtString& rStr, MT_CTSTR name, u32 plus_value, u32 idx) {
    if (name == nullptr) {
        rStr = "";
        return;
    }
    MT_CTSTR strUnit = getUnit(idx);
    if (plus_value != 0) {
        if (strUnit != nullptr) {
            rStr.format("%s %d%s", name, plus_value, strUnit);
        } else {
            rStr.format("%s %d", name, plus_value);
        }
    } else {
        rStr = name;
    }
}

void uGUILoginBonus::callStampEffect() {
    if (!isEndFlowAnimation(false)) {
        return;
    }
    if (mStat != LOGINBONUS_CUMULATIVE && mStat != LOGINBONUS_SEQUENCIAL) {
        return;
    }
    bool reqSe = false;
    for (u32 cnt = 0; cnt < getSum(mStat); cnt++) {
        if (mAnmIdx[cnt] == 0 && waitServerChk()) {
            setStampEffect(cnt);
            mAnmIdx[cnt] = -1;
            MtString dispStr;
            MtString str1;
            MtString str2;
            MtString itemName;
            stIconInfo* pIcon = getIcon(cnt);
            if (pIcon != nullptr) {
                rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(convItemId(pIcon->mItemIdx));
                if (pParam != nullptr) {
                    str2.format("%s", getGMDMsg(6, 0));
                    makeItemName(itemName, pParam->getItemName(), pIcon->mItemVal, pIcon->mItemIdx);
                }
            }
            if (mStat == LOGINBONUS_SEQUENCIAL) {
                str1.format("%s", getGMDMsg(4, 0));
            } else {
                str1.format("%s", getGMDMsg(5, 0));
            }
            dispStr.format("%s\n%s%s", str1.ptr(), itemName.ptr(), str2.ptr());
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(dispStr.ptr(), 0, nullptr, nullptr, pIcon->mDate, 0, true);
            reqSe = true;
        }
    }
    if (reqSe) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 1, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    }
}

void uGUILoginBonus::updateItemDetail() {
    bool isMouseOver = false;
    if (mpMatCtrl != nullptr) {
        isMouseOver = mpMatCtrl->isMouseOver();
    }
    if (isMouseOver) {
        stIconInfo* pIcon = nullptr;
        const s32 top = mpMatCtrl->getVisibleTopPosY();
        const s32 pos = mpMatCtrl->getMouseOverPos();
        const s32 hWidth = getHWidth(mStat);
        const s32 locate = top * hWidth;
        if (pos - locate >= 0 && pos - locate < hWidth * LIST_V_MAX) {
            pIcon = getIcon(pos - locate);
            if (pIcon != nullptr) {
                const u32 item_id = convItemId(pIcon->mItemIdx);
                if (item_id != mDrawItemId) {
                    setupItemDetail(item_id);
                }
                return;
            }
        }
    }
    if (mSelectItemId != 0) {
        if (mDrawItemId != mSelectItemId) {
            setupItemDetail(mSelectItemId);
        }
    } else {
        hideItemDetail();
    }
}

void uGUILoginBonus::setStampEffect(u32 idx) {
    switch (mStat) {
        case 0:
        {
            setSequenceId(mListCumIcon[idx].mpInstEffect, 2u, true);
            setSequenceId(mListCumIcon[idx].mpInstStamp, 2u, true);
            if (mListCumIcon[idx].mpTexEf != nullptr) {
                mListCumIcon[idx].mpTexEf->setCurrentFrame(1.0f, true);
                if (mListCumIcon[idx].mpTexMsk != nullptr) {
                    mListCumIcon[idx].mpTexMsk->setCurrentFrame(1.0f, true);
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                } else {
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                }
            } else {
                if (mListCumIcon[idx].mpTexMsk != nullptr) {
                    mListCumIcon[idx].mpTexMsk->setCurrentFrame(1.0f, true);
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                } else {
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                }
            }
            break;
        }
        case 1:
        {
            setSequenceId(mListSeqIcon[idx].mpInstEffect, 2u, true);
            setSequenceId(mListSeqIcon[idx].mpInstStamp, 2u, true);
            if (mListSeqIcon[idx].mpTexEf != nullptr) {
                mListSeqIcon[idx].mpTexEf->setCurrentFrame(0.0f, true);
                if (mListSeqIcon[idx].mpTexMsk != nullptr) {
                    mListSeqIcon[idx].mpTexMsk->setCurrentFrame(0.0f, true);
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                } else {
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                }
            } else {
                if (mListSeqIcon[idx].mpTexMsk != nullptr) {
                    mListSeqIcon[idx].mpTexMsk->setCurrentFrame(0.0f, true);
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                } else {
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                }
            }
            break;
        }
        case 2:
        {
            setSequenceId(mListCumIcon[idx].mpInstEffect, 2u, true);
            setSequenceId(mListCumIcon[idx].mpInstStamp, 2u, true);
            if (mListCumIcon[idx].mpTexEf != nullptr) {
                mListCumIcon[idx].mpTexEf->setCurrentFrame(1.0f, true);
                if (mListCumIcon[idx].mpTexMsk != nullptr) {
                    mListCumIcon[idx].mpTexMsk->setCurrentFrame(1.0f, true);
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                } else {
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                }
            } else {
                if (mListCumIcon[idx].mpTexMsk != nullptr) {
                    mListCumIcon[idx].mpTexMsk->setCurrentFrame(1.0f, true);
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                } else {
                    if (mListCumIcon[idx].mpTexSt != nullptr) {
                        mListCumIcon[idx].mpTexSt->setCurrentFrame(1.0f, true);
                    }
                }
            }
            break;
        }
        case 3:
        {
            setSequenceId(mListSeqIcon[idx].mpInstEffect, 2u, true);
            setSequenceId(mListSeqIcon[idx].mpInstStamp, 2u, true);
            if (mListSeqIcon[idx].mpTexEf != nullptr) {
                mListSeqIcon[idx].mpTexEf->setCurrentFrame(0.0f, true);
                if (mListSeqIcon[idx].mpTexMsk != nullptr) {
                    mListSeqIcon[idx].mpTexMsk->setCurrentFrame(0.0f, true);
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                } else {
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                }
            } else {
                if (mListSeqIcon[idx].mpTexMsk != nullptr) {
                    mListSeqIcon[idx].mpTexMsk->setCurrentFrame(0.0f, true);
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
                } else {
                    if (mListSeqIcon[idx].mpTexSt != nullptr) {
                        mListSeqIcon[idx].mpTexSt->setCurrentFrame(0.0f, true);
                    }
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

void uGUILoginBonus::updateExit() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[481] == sNetworkExt::NET_STAT_REQ) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[483] == sNetworkExt::NET_STAT_REQ) {
        return;
    }
    end();
    if (mpPopDetail == nullptr) {
        return;
    }
    mpPopDetail->mIsDraw = false;
}

void uGUILoginBonus::moveInput() {
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
    }
    mCloseBtn.execute();
    if ((mStat & 0xFFFFFFFEu) == 2) {
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
    }
    if (mInputEventId == 70) {
        return;
    }
    if (mpMatCtrl != nullptr) {
        mpMatCtrl->execute();
    }
    if (mpBtnCtrl == nullptr) {
        return;
    }
    mpBtnCtrl->execute();
}

void uGUILoginBonus::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            if (mCtrlStat == 1) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUILoginBonus::updateExit);
            }
            break;
        }
        case 4:
        {
            evAdjustCursor();
            break;
        }
        case 5:
        {
            s32 t0 = mpTabCtrl->getCurrentPos();
            mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(t0), true, true);
            mStat = static_cast<u32>(static_cast<unsigned long>(t0 == 0) | 2);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUILoginBonus::updateInit);
            break;
        }
        case 6:
        {
            evEnd();
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) void uGUILoginBonus::evAdjustCursor() {
    DDON_STUB("uGUILoginBonus::evAdjustCursor")
    /* stub */
}

void uGUILoginBonus::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUILoginBonus::updateExit);
}

const MtDTI& uGUILoginBonus::getDTI() const {
    return uGUILoginBonus::DTI;
}

