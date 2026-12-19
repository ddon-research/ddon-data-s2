// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

const MtDTI& uGUIBrowserBG::getDTI() const {
    return uGUIBrowserBG::DTI;
}

void* uGUIBrowserBG::operator new(size_t sz, u32 align) {
    return uGUIBrowserBG::getAllocator()->memAlloc(sz, align, uGUIBrowserBG::DTI.getID());
}

MtPoint uGUIBrowserBG::getBrowserPos() {
    MtPoint webpos;
    f32 scale = cGUIUtility::getScaleForDefaultResolution(1.0f);
    webpos.x = static_cast<int>(mPos.x - (mWebSizeW * scale));
    webpos.y = static_cast<int>(mPos.y + (32.0f * scale));
    return webpos;
}

__attribute__((weak)) void uGUIBrowserBG::setWebSize(f32 WebSizeW, f32 WebSizeH) {
    DDON_STUB("uGUIBrowserBG::setWebSize")
    /* stub */
}

void uGUIBrowserBG::restart() {
    restart(mIsMenu, true);
}

__attribute__((weak)) void uGUIBrowserBG::restart(bool isMenu, bool isShareNG) {
    DDON_STUB("uGUIBrowserBG::restart")
    /* stub */
}

void uGUIBrowserBG::reactive() {
    setWindowActive(true);
    mGuide.setVisible(true);
    sBrowser::getInstance()->mIsInputEnable = true;
    mIsBGDispOff = false;
    mIsKeyOff = false;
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

void uGUIBrowserBG::clearGuide() {
    mGuide.clearGuide();
}

__attribute__((weak)) void uGUIBrowserBG::addGuide(sGUIExt::BROWSER_GUIDE Type) {
    DDON_STUB("uGUIBrowserBG::addGuide")
    /* stub */
}

__attribute__((weak)) void uGUIBrowserBG::sleep() {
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

uGUIBrowserBG::uGUIBrowserBG() : uGUIBase(9u, false), mpCtrl(static_cast<uGUIBase::cHorizontalList*>(nullptr)), mpGMDRes(static_cast<rGUIMessage*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)), mWebSizeW(10.0f), mWebSizeH(10.0f), mCloseButtonOfsY(0.0f), mActiveBarOfsY(0.0f), mCloseButtonOfsX(0.0f), mHeaderOfsX(0.0f), mHeaderOfsY(0.0f), mDefaultLineTopOfsY(0.0f), mDefaultLineButtomOfsY(0.0f), mDefaultTopH(0.0f), mDefaultButtomH(0.0f), mDefaultLeftW(0.0f), mDefaultRightW(0.0f), mDefaultW(0.0f), mDefaultH(0.0f), mpOrgTex(static_cast<rTexture*>(nullptr)), mIsKeyOff(false), mIsMenu(false), mIsBGDispOff(false), mCancelMode(0u) {
    // Approximate from the ELF
    mEndType = 1;
    mBaseF = mBaseF | 80u;
    setArcTag(rArchiveListArray::convTagId("uGUIBrowserBG"), 0u, false);
}

uGUIBrowserBG::~uGUIBrowserBG() {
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

void uGUIBrowserBG::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

MtUI* uGUIBrowserBG::createUI(MtProperty& prop) {
    return this->uGUI::createUI(prop);
}

__attribute__((weak)) void uGUIBrowserBG::setup() {
    DDON_STUB("uGUIBrowserBG::setup")
    /* stub */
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

bool uGUIBrowserBG::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_WEB_GUI"), 129u, 1440476842l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_BROWSERBG_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIBrowserBG::updatePtr() {
}

void uGUIBrowserBG::moveInput() {
    // Approximate from the ELF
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

u32 uGUIBrowserBG::evCtrlCancel(cControl::Message* pMsg) {
    mBrowserResult = nGUIExt::BROWSER_RESULT_CANCEL;
    if (mCancelMode == 1) {
        setInputEvent(67u);
    } else {
        setInputEvent(66u);
    }
    return 1;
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

__attribute__((weak)) void uGUIBrowserBG::initCommon() {
    DDON_STUB("uGUIBrowserBG::initCommon")
    /* stub */
}

__attribute__((weak)) void uGUIBrowserBG::manageBrowserTex() {
    DDON_STUB("uGUIBrowserBG::manageBrowserTex")
    /* stub */
}

inline uGUIBrowserBG::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBrowserBG::MyDTI uGUIBrowserBG::DTI("uGUIBrowserBG", &::uGUIBase::DTI, 2944ul, 0u, 0u);

__attribute__((flatten)) MtObject* uGUIBrowserBG::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIBrowserBG;
}

