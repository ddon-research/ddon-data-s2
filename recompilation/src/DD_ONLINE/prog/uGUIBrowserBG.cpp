// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIBrowserBG.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rTexture.h"
#include "sBrowser.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBrowserBG::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBrowserBG::MyDTI uGUIBrowserBG::DTI("uGUIBrowserBG", &::uGUIBase::DTI, 2944ul, 0u, 0u);

__attribute__((flatten)) MtObject* uGUIBrowserBG::MyDTI::newInstance() const {
    return new (16u) uGUIBrowserBG;
}

void* uGUIBrowserBG::operator new(size_t sz, u32 align) {
    return uGUIBrowserBG::getAllocator()->memAlloc(sz, align, uGUIBrowserBG::DTI.getID());
}

uGUIBrowserBG::uGUIBrowserBG() : uGUIBase(9u, false), mpCtrl(static_cast<uGUIBase::cHorizontalList*>(nullptr)), mpGMDRes(static_cast<rGUIMessage*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)), mWebSizeW(10.0f), mWebSizeH(10.0f), mCloseButtonOfsY(0.0f), mActiveBarOfsY(0.0f), mCloseButtonOfsX(0.0f), mHeaderOfsX(0.0f), mHeaderOfsY(0.0f), mDefaultLineTopOfsY(0.0f), mDefaultLineButtomOfsY(0.0f), mDefaultTopH(0.0f), mDefaultButtomH(0.0f), mDefaultLeftW(0.0f), mDefaultRightW(0.0f), mDefaultW(0.0f), mDefaultH(0.0f), mpOrgTex(static_cast<rTexture*>(nullptr)), mIsKeyOff(false), mIsMenu(false), mIsBGDispOff(false), mCancelMode(0u) {
    mEndType = 1;
    mBaseF = mBaseF | 80u;
    setArcTag(rArchiveListArray::convTagId("uGUIBrowserBG"), 0u, false);
}

uGUIBrowserBG::~uGUIBrowserBG() {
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

void uGUIBrowserBG::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

MtUI* uGUIBrowserBG::createUI(MtProperty& prop) {
    return this->uGUI::createUI(prop);
}

bool uGUIBrowserBG::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_WEB_GUI"), 129u, 1440476842l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BROWSERBG_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBrowserBG::updatePtr() {
}

void uGUIBrowserBG::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_MENU), true);
    setPlay(true);
    setGUIMove(false);
    initCommon();
    deleteControl(mpCtrl);
    mpCtrl = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
    if (mpCtrl != nullptr) {
        mpCtrl->setMessageEvent(&uGUIBrowserBG::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrl->setFocus(false);
    }
    setNextFunc(&uGUIBrowserBG::updateWait);
}

void uGUIBrowserBG::initCommon() {
    cGUIObjMessage* pmsg = nullptr;
    getCastInstance(mpHeader, 382);
    getCastObject(pmsg, mpHeader, 2);
    if (pmsg != nullptr) {
        pmsg->setPositionX(pmsg->getPositionX() + 1.0f);
        setObjectMessage(pmsg, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 0), 0, false);
    }
    getCastObject(mpHeaderBar0, mpHeader, 6);
    getCastObject(mpHeaderBar1, mpHeader, 4);
    getCastObject(mpHeaderBar2, mpHeader, 5);
    getCastObject(mpCaption, mpHeader, 2);
    getCastInstance(mpCloseButton, 589);
    mClose.setup(this, mpCloseButton, static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIBrowserBG::evCtrlCancel));
    getCastInstance(mpGuide, 390);
    mGuide.setup(this, mpGuide, 0.0f);
    getCastInstance(mpLoadIcon, 594);
    if (mpLoadIcon != nullptr) {
        mpLoadIcon->setVisible(false);
    }
    getCastInstance(mpPanel, 380);
    getCastObject(mpPanelBase, mpPanel, 11);
    getCastObject(mpPanelUL, mpPanel, 2);
    getCastObject(mpPanelUC, mpPanel, 3);
    getCastObject(mpPanelUR, mpPanel, 4);
    getCastObject(mpPanelCL, mpPanel, 8);
    getCastObject(mpPanelCC, mpPanel, 10);
    getCastObject(mpPanelCR, mpPanel, 9);
    getCastObject(mpPanelDL, mpPanel, 5);
    getCastObject(mpPanelDC, mpPanel, 6);
    getCastObject(mpPanelDR, mpPanel, 7);
    getCastObject(mpPanelULine, mpPanel, 15);
    if (mpPanelULine != nullptr) {
        mpPanelULine->setVisible(false);
    }
    getCastObject(mpPanelDLine, mpPanel, 19);
    if (mpPanelDLine != nullptr) {
        mpPanelDLine->setVisible(false);
    }
    getCastObject(mpWebArea, 595, 2);
    mBrowserArea.setup(this, mpWebArea, 47);
    mBrowserArea.setBlendState(mpWebArea->getBlendState());
    if (mpPanelCL != nullptr) {
        mDefaultLeftW = mpPanelCL->getSize().x - 8.0f;
    }
    if (mpPanelCR != nullptr) {
        mDefaultRightW = mpPanelCR->getSize().x - 8.0f;
    }
    if (mpPanelUC != nullptr) {
        mDefaultTopH = mpPanelUC->getSize().y - 8.0f;
    }
    if (mpPanelDC != nullptr) {
        mDefaultButtomH = mpPanelDC->getSize().y - 8.0f;
    }
    f32 ccw = 0.0f;
    f32 cch = 0.0f;
    if (mpPanelCC != nullptr) {
        ccw = mpPanelCC->getSize().x;
        cch = mpPanelCC->getSize().y;
    }
    mDefaultW = ccw + mDefaultLeftW + mDefaultRightW;
    mDefaultH = cch + mDefaultTopH + mDefaultButtomH;
    mOfsActiveBarXFromUC = static_cast<f32>(getVariableInitParamS32FromId(20));
    mOfsActiveBarYFromUC = static_cast<f32>(getVariableInitParamS32FromId(21));
    mOfsCloseButtonXFromUR = static_cast<f32>(getVariableInitParamS32FromId(22));
    mOfsCloseButtonYFromUR = static_cast<f32>(getVariableInitParamS32FromId(23));
    mOfsGuideXFromDL = static_cast<f32>(getVariableInitParamS32FromId(24));
    mOfsGuideYFromDL = static_cast<f32>(getVariableInitParamS32FromId(25));
}

u32 uGUIBrowserBG::evCtrlCancel(cControl::Message* pMsg) {
    mBrowserResult = nGUIExt::BROWSER_RESULT_CANCEL;
    if (mCancelMode == 1) {
        setInputEvent(67u);
    } else {
        setInputEvent(66u);
    }
    return 1;
}

void uGUIBrowserBG::updateWait() {
    if (!mIsBGDispOff) {
        if (mCancelMode != 1) {
            mClose.uGUIBase::cReferenceUICloseBtn::update();
        }
        mGuide.setVisible(mIsWindowActive);
        mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    }
    if (mIsKeyOff) {
        sBrowser::getInstance()->mIsCursorDraw = false;
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
    } else {
        sBrowser::getInstance()->mIsCursorDraw = !static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isActiveMouse();
        if (isWindowActive()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getBasePointerPriority());
        }
    }
    manageBrowserTex();
}

void uGUIBrowserBG::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpOrgTex != nullptr) {
        mBrowserArea.replaceTex(mpOrgTex, false);
    }
    if (mBrowserArea.mpObjTex == nullptr) {
        return;
    }
    mBrowserArea.mpObjTex->setVisible(false);
}

void uGUIBrowserBG::adjustScale() {
    this->uGUIBase::adjustScale();
    sGUI* t0 = sGUI::getInstance();
    f32 t1 = cGUIUtility::getScaleForDefaultResolution(1.0f);
    f32 t2 = mPos.y;
    static_cast<sGUIExt*>(t0)->mBrowserDispPos.x = static_cast<int>(mPos.x - (mWebSizeW * t1));
    static_cast<sGUIExt*>(t0)->mBrowserDispPos.y = static_cast<int>(t2 + (32.0f * t1));
}

MtPoint uGUIBrowserBG::getBrowserPos() {
    MtPoint webpos;
    f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    webpos.x = static_cast<int>(mPos.x - (mWebSizeW * scale));
    webpos.y = static_cast<int>(mPos.y + (32.0f * scale));
    return webpos;
}

void uGUIBrowserBG::moveInput() {
    if (sBrowser::getInstance()->isBusy()) {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->mIsStopBrowserOperate) {
            if (!mIsKeyOff) {
                if (mCancelMode != 1) {
                    mClose.execute();
                }
                if (mBrowserArea.mpObjTex != nullptr) {
                    if ((mBrowserArea.mpObjTex->mAttr & 1u) != 0) {
                        if (mpCtrl != nullptr) {
                            mpCtrl->execute();
                        }
                    }
                }
            }
        }
    } else {
        setInputEvent(68u);
    }
}

void uGUIBrowserBG::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            sBrowser::getInstance()->close();
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 10u);
            sleep();
            break;
        }
        case 1:
        {
            setWindowActive(false);
            mGuide.setVisible(false);
            sBrowser::getInstance()->mIsInputEnable = false;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            break;
        }
        case 2:
        {
            sleep();
            break;
        }
        case 3:
        {
            setWindowActive(true);
            mGuide.setVisible(true);
            sBrowser::getInstance()->mIsInputEnable = true;
            mIsBGDispOff = false;
            mIsKeyOff = false;
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIBrowserBG::sleep() {
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(false);
    }
    if (mpHeader != nullptr) {
        mpHeader->setVisible(true);
    }
    if (mClose.mpInstance != nullptr) {
        mClose.mpInstance->setVisible(true);
    }
    mGuide.setVisible(true);
    mIsActiveBarForceDispOff = false;
    if (mpPanelBase != nullptr) {
        mpPanelBase->setVisible(true);
    }
    mIsBGDispOff = true;
    mCancelMode = 1;
    setPS4ShareNG(false);
    setWindowActive(false);
    mGuide.setVisible(false);
    setGUIMove(false);
    if (mpOrgTex != nullptr) {
        mBrowserArea.replaceTex(mpOrgTex, false);
    }
    if (mBrowserArea.mpObjTex != nullptr) {
        mBrowserArea.mpObjTex->setVisible(false);
    }
    mIsBGDispOff = false;
    mIsKeyOff = false;
}

void uGUIBrowserBG::setNoActive() {
    setWindowActive(false);
    mGuide.setVisible(false);
    sBrowser::getInstance()->mIsInputEnable = false;
}

void uGUIBrowserBG::reactive() {
    setWindowActive(true);
    mGuide.setVisible(true);
    sBrowser::getInstance()->mIsInputEnable = true;
    mIsBGDispOff = false;
    mIsKeyOff = false;
}

void uGUIBrowserBG::manageBrowserTex() {
    if (isBaseF(BASEF_OFFMOVE)) {
        return;
    }
    if (mBrowserArea.isVisible()) {
        mBrowserArea.update(getDeltaTime());
        if (mpLoadIcon) {
            mpLoadIcon->setVisible(false);
        }
    } else if (sBrowser::getInstance()->getBrowserTexture()) {
        if (mpOrgTex) {
            mBrowserArea.replaceTex(sBrowser::getInstance()->getBrowserTexture(), false);
        } else {
            mpOrgTex = mBrowserArea.replaceTex(sBrowser::getInstance()->getBrowserTexture(), false);
        }
        mBrowserArea.setVisible(true);
        if (mpLoadIcon) {
            mpLoadIcon->setVisible(false);
        }
    } else if (mpLoadIcon) {
        mpLoadIcon->setVisible(true);
    }
}

u32 uGUIBrowserBG::evCtrlExit(cControl::Message* pMsg) {
    mBrowserResult = nGUIExt::BROWSER_RESULT_CANCEL;
    if (mCancelMode == 1) {
        setInputEvent(67u);
    } else {
        setInputEvent(66u);
    }
    mBrowserResult = nGUIExt::BROWSER_RESULT_EXIT;
    return 1;
}

u32 uGUIBrowserBG::evCtrlMouseClick(cControl::Message* pMsg) {
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->isEnableBrowser()) {
        setInputEvent(69u);
    }
    return 1;
}

void uGUIBrowserBG::setWebSize(f32 WebSizeW, f32 WebSizeH) {
    mWebSizeW = WebSizeW;
    mWebSizeH = WebSizeH;
    f32 totalsizew = WebSizeW + getVariableInitParamS32FromId(13) + getVariableInitParamS32FromId(15);
    f32 resizew = totalsizew - mDefaultLeftW - mDefaultRightW;
    f32 totalsizeh = WebSizeH + getVariableInitParamS32FromId(14) + getVariableInitParamS32FromId(16);
    f32 resizeh = totalsizeh - mDefaultTopH - mDefaultButtomH;
    if (resizew > 0.0f && resizeh > 0.0f) {
        MtFloat2 size;
        if (mpPanel != nullptr) {
            mpPanel->setPositionX(totalsizew * -0.5f);
            mpPanel->setPositionY(totalsizeh * 0.5f);
        }
        if (mpPanelUL != nullptr) {
            mpPanelUL->setPositionX(resizew * -0.5f);
            mpPanelUL->setPositionY(resizeh * -0.5f);
        }
        if (mpPanelUC != nullptr) {
            mpPanelUC->setPositionY(resizeh * -0.5f);
            size = mpPanelUC->getSize();
            size.x = resizew;
            mpPanelUC->setSize(size);
        }
        if (mpPanelUR != nullptr) {
            mpPanelUR->setPositionX(resizew * 0.5f);
            mpPanelUR->setPositionY(resizeh * -0.5f);
        }
        if (mpPanelCL != nullptr) {
            mpPanelCL->setPositionX(resizew * -0.5f);
            size = mpPanelCL->getSize();
            size.y = resizeh;
            mpPanelCL->setSize(size);
        }
        if (mpPanelCC != nullptr) {
            size.x = resizew;
            size.y = resizeh;
            mpPanelCC->setSize(size);
        }
        if (mpPanelCR != nullptr) {
            mpPanelCR->setPositionX(resizew * 0.5f);
            size = mpPanelCR->getSize();
            size.y = resizeh;
            mpPanelCR->setSize(size);
        }
        if (mpPanelDL != nullptr) {
            mpPanelDL->setPositionX(resizew * -0.5f);
            mpPanelDL->setPositionY(resizeh * 0.5f - 14.0f);
        }
        if (mpPanelDC != nullptr) {
            mpPanelDC->setPositionY(resizeh * 0.5f - 14.0f);
            size = mpPanelDC->getSize();
            size.x = resizew;
            mpPanelDC->setSize(size);
        }
        if (mpPanelDR != nullptr) {
            mpPanelDR->setPositionX(resizew * 0.5f);
            mpPanelDR->setPositionY(resizeh * 0.5f - 14.0f);
        }
        if (mpWebArea != nullptr) {
            mBrowserArea.resizeTex(WebSizeW, WebSizeH);
            MtFloat4 rect(0.0f, 0.0f, WebSizeW, WebSizeH);
            mpWebArea->setTextureRect(rect);
            size.x = WebSizeW;
            size.y = WebSizeH;
            mpWebArea->setSize(size);
        }
    }
    if (mpHeader != nullptr) {
        mpHeader->setPositionX(totalsizew * -0.5f + resizew * -0.5f - 13.0f);
    }
    if (mpHeaderBar0 != nullptr) {
        MtFloat2 size = mpHeaderBar0->getSize();
        size.x = totalsizew;
        mpHeaderBar0->setSize(size);
    }
    if (mpHeaderBar1 != nullptr) {
        MtFloat2 size = mpHeaderBar1->getSize();
        size.x = totalsizew;
        mpHeaderBar1->setSize(size);
    }
    if (mpHeaderBar2 != nullptr) {
        MtFloat2 size = mpHeaderBar2->getSize();
        size.x = totalsizew;
        mpHeaderBar2->setSize(size);
    }
    if (getActiveBar() != nullptr) {
        getActiveBar()->setPositionX(getPanelObjectPosX(mpPanelUC) + mOfsActiveBarXFromUC);
        getActiveBar()->setPositionY(getPanelObjectPosY(mpPanelUC) + mOfsActiveBarYFromUC);
        if (mDefaultW != 0.0f) {
            getActiveBar()->setScaleX(totalsizew / mDefaultW);
        }
    }
    if (mpCloseButton != nullptr) {
        mpCloseButton->setPositionX(getPanelObjectPosX(mpPanelUR) + mOfsCloseButtonXFromUR);
        mpCloseButton->setPositionY(getPanelObjectPosY(mpPanelUR) + mOfsCloseButtonYFromUR);
    }
    if (mpGuide != nullptr) {
        mpGuide->setPositionX(getPanelObjectPosX(mpPanelDL) + mOfsGuideXFromDL);
        mpGuide->setPositionY(getPanelObjectPosY(mpPanelDL) + mOfsGuideYFromDL);
        clearGuide();
    }
}

void uGUIBrowserBG::clearGuide() {
    mGuide.clearGuide();
}

void uGUIBrowserBG::restart(bool isMenu, bool isShareNG) {
    replacePriority(11u);
    mCancelMode = 0;
    mBrowserResult = nGUIExt::BROWSER_RESULT_NONE;
    mIsMenu = isMenu;
    setGUIMove(true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
    if ((t0 & 18439u) == 18434) {
        if (((t0 | 2048u) & 18439u) != 18434) {
            callbackChangeVisibleTrueToFalse();
        }
    }
    if (isShareNG) {
        setPS4ShareNG(true);
    }
    if (mpOrgTex != nullptr) {
        mBrowserArea.replaceTex(mpOrgTex, false);
    }
    if (mBrowserArea.mpObjTex != nullptr) {
        mBrowserArea.mpObjTex->setVisible(false);
    }
    if (mpCtrl == nullptr) {
        if (mpCloseButton != nullptr) {
            mpCloseButton->setVisible(true);
        }
        mGuide.clearGuide();
        addGuide(sGUIExt::BROWSER_GUIDE_CLOSE);
    } else {
        mpCtrl->setFocus(true);
        mpCtrl->resetMessageEvent();
        mpCtrl->clearMouseTouchList();
        cHorizontalList* t1 = mpCtrl;
        t1->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBrowserBG::evCtrlMouseClick);
        t1->mpMessageEventData[37] = nullptr;
        t1->mAutoDispatch = true;
        mpCtrl->addMouseTouchList(static_cast<cGUIInstance*>(mpPanel), 0, 0u, 1u);
        if (!mIsMenu) {
            if (mpCloseButton != nullptr) {
                mpCloseButton->setVisible(true);
            }
            mGuide.clearGuide();
            addGuide(sGUIExt::BROWSER_GUIDE_CLOSE);
        } else {
            cHorizontalList* t2 = mpCtrl;
            t2->messageEvent[8] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBrowserBG::evCtrlExit);
            t2->mpMessageEventData[8] = nullptr;
            t2->mAutoDispatch = true;
            if (mpCloseButton != nullptr) {
                mpCloseButton->setVisible(true);
            }
            mGuide.clearGuide();
            addGuide(sGUIExt::BROWSER_GUIDE_CLOSE);
        }
    }
}

void uGUIBrowserBG::addGuide(sGUIExt::BROWSER_GUIDE Type) {
    if (Type == sGUIExt::BROWSER_GUIDE_CHANGE_FOCUS_RETURN) {
        mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_CANCEL, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 1u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
        mGuide.addBtnIcon(0u, nKeyCustom::KEY_CUSTOM_UI_X);
        cHorizontalList* t0 = mpCtrl;
        if (t0 != nullptr) {
            t0->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBrowserBG::evCtrlCancel);
            t0->mpMessageEventData[5] = nullptr;
            t0->mAutoDispatch = true;
            cHorizontalList* t1 = mpCtrl;
            t1->messageEvent[6] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBrowserBG::evCtrlCancel);
            t1->mpMessageEventData[6] = nullptr;
            t1->mAutoDispatch = true;
            if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
                if (mWebSizeW >= 300.0f) {
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_LB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_RB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                }
            }
        } else {
            if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
                if (mWebSizeW >= 300.0f) {
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_LB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_RB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                }
            }
        }
    } else {
        if (Type == sGUIExt::BROWSER_GUIDE_CLOSE) {
            mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CLOSE);
            cHorizontalList* t2 = mpCtrl;
            if (t2 != nullptr) {
                t2->messageEvent[5] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUIBrowserBG::evCtrlCancel);
                t2->mpMessageEventData[5] = nullptr;
                t2->mAutoDispatch = true;
            }
            if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
                if (mWebSizeW >= 300.0f) {
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_LB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_RB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                }
            }
        } else {
            if (static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType == 0) {
                if (mWebSizeW >= 300.0f) {
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_Y, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 4u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_LB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 2u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                    mGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_RB, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 3u), nGUIExt::ICONTAGKB_2WAY, static_cast<MT_CTSTR>(nullptr), false);
                }
            }
        }
    }
}

void uGUIBrowserBG::restart() {
    restart(mIsMenu, true);
}

void uGUIBrowserBG::setCancelNoActive() {
    mCancelMode = 1;
    setWindowActive(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->eraseHistoryWindowActive(mWindowActive);
    if (mpCloseButton != nullptr) {
        mpCloseButton->setVisible(false);
    }
    mGuide.clearGuide();
}

void uGUIBrowserBG::setBGDispOffMode(bool IsOn) {
    if (mpHeader != nullptr) {
        mpHeader->setVisible(!IsOn);
    }
    if (mClose.mpInstance != nullptr) {
        mClose.mpInstance->setVisible(!IsOn);
    }
    mGuide.setVisible(!IsOn);
    mIsActiveBarForceDispOff = IsOn;
    if (mpPanelBase != nullptr) {
        mpPanelBase->setVisible(!IsOn);
    }
    mIsBGDispOff = true;
    mCancelMode = 1;
}

const MtDTI& uGUIBrowserBG::getDTI() const {
    return uGUIBrowserBG::DTI;
}

