// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUIPhoto.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sRender.h"
#include "sScreenShot.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPhoto::getDTI() const {
    return uGUIPhoto::DTI;
}

void* uGUIPhoto::operator new(size_t sz, u32 align) {
    return uGUIPhoto::getAllocator()->memAlloc(sz, align, uGUIPhoto::DTI.getID());
}

__attribute__((weak)) bool uGUIPhoto::isNoStartPhoto() {
    DDON_STUB("uGUIPhoto::isNoStartPhoto")
    return {};
}

uGUIPhoto::uGUIPhoto() : uGUIBase(1u, false), mpFrameGMDRes(static_cast<rGUIMessage*>(nullptr)), mpGMDRes(static_cast<rGUIMessage*>(nullptr)), mpGUIRes(static_cast<rGUI*>(nullptr)), mMode(0u), mOldFrame(0u), mFrameNum(0u) {
    // Approximate from the ELF
    mIsStopCameraOperation = false;
    mSelectFrame = 9999;
    mViewFrame = 9999;
    mpInstNullCopyRight = nullptr;
    mpInstNullOverWrite = nullptr;
    mpInstNullLeftTop = nullptr;
    mpInstNullRightBottom = nullptr;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIPhoto"), 0u, false);
    mpCheckExitGUIFunc = static_cast<bool(uGUIBase::*)()>(&::uGUIPhoto::isExitMyPhoto);
    mOpenSeNo = 37;
}

__attribute__((noinline)) uGUIPhoto::~uGUIPhoto() {
    auto* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
    t1->mIsPhotoMode = false;
    t1->mNDispGUIFromBaseF &= ~static_cast<u32>(BASEF_HUD);
    t1->mMouse.setAnmTypeReq(sGUIExt::cMousePointer::ANMTYPE_NONE,
                            sGUIExt::cMousePointer::ANMTYPEREQPRIO_MAX);
    
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpFrameGMDRes != nullptr) {
        mpFrameGMDRes->release();
        mpFrameGMDRes = nullptr;
    }
    
    if (auto* t2 = sScreenShot::getInstance()) {
        t2->requestKill();
    }
}

bool uGUIPhoto::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PHOTO_GUI"), 129u, 1421229316l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PHOTO_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpFrameGMDRes == nullptr) && ((mpFrameGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PHOTO_FRAME_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIPhoto::updatePtr() {
}

void uGUIPhoto::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    mControls.setup(static_cast<uGUIBase*>(this));
    setPlay(true);
    initCommon();
    static_cast<sGUIExt*>(sGUI::getInstance())->mIsPhotoMode = true;
    static_cast<sCameraExt*>(sCamera::getInstance())->setPhotoMode();
    sGame::getInstance()->mDisableActionPlayer = true;
    initPhoto();
    mIsRenderDetailControl = sRender::getInstance()->getRenderDetailControl();
    sRender::getInstance()->setRenderDetailControl(false);
}

__attribute__((weak)) void uGUIPhoto::kill() {
    DDON_STUB("uGUIPhoto::kill")
    /* stub */
}

__attribute__((weak)) void uGUIPhoto::moveInput() {
    DDON_STUB("uGUIPhoto::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIPhoto::moveEvent() {
    DDON_STUB("uGUIPhoto::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIPhoto::updateWait() {
    DDON_STUB("uGUIPhoto::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIPhoto::updateShot() {
    DDON_STUB("uGUIPhoto::updateShot")
    /* stub */
}

u32 uGUIPhoto::evCtrlCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIPhoto::evCtrlDecide(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

u32 uGUIPhoto::evCtrlStart(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIPhoto::evCtrlStartBGChange(cControl::Message* pMsg) {
    if (mMode == 0) {
        setInputEvent(69u);
    }
    return 1;
}

u32 uGUIPhoto::evCtrlCancelFrame(cControl::Message* pMsg) {
    mControls.setCurrentPos(1u, static_cast<s32>(mOldFrame));
    setInputEvent(72u);
    return 1;
}

u32 uGUIPhoto::evCtrlDecideFrame(cControl::Message* pMsg) {
    setInputEvent(73u);
    mSelectFrame = static_cast<u32>(mControls.getCurrentPos(1u));
    return 1;
}

u32 uGUIPhoto::evCtrlMoveUDFrame(cControl::Message* pMsg) {
    setInputEvent(71u);
    return 1;
}

u32 uGUIPhoto::evCtrlMouseDecideFrame(cControl::Message* pMsg) {
    mSelectFrame = static_cast<u32>(mControls.getCurrentPos(1u));
    setInputEvent(73u);
    return 1;
}

u32 uGUIPhoto::evCtrlMouseSelectFrame(cControl::Message* pMsg) {
    // Approximate from the ELF
    if (mControls.mControl[1].mpScrollList != nullptr) {
        if (mControls.mControl[1].mpScrollList->getCtrl() != nullptr) {
            if (mControls.mControl[1].mpScrollList->getCtrl()->getCurrentPos() != mControls.mControl[1].mpScrollList->getCtrl()->mOldPos) {
                setInputEvent(71u);
            }
        }
    } else {
        if (mControls.mControl[1].mpCtrl != nullptr) {
            if (mControls.mControl[1].mpCtrl->getCurrentPos() != mControls.mControl[1].mpCtrl->mOldPos) {
                setInputEvent(71u);
            }
        }
    }
    return 1;
}

__attribute__((weak)) void uGUIPhoto::initCommon() {
    DDON_STUB("uGUIPhoto::initCommon")
    /* stub */
}

__attribute__((weak)) void uGUIPhoto::initPhoto() {
    mMode = 0;
    setPlayingFlow(getFlow(7u), true);
    play(0.0f);
    mControls.setCategoryFocus(0u, true);
    mControls.setCategoryFocus(1u, false);
    if (mCursor.mpInstance != nullptr) {
        mCursor.mpInstance->setVisible(false);
    }
    mClose.mEnable = false;
    mCounter = 0.0f;
    mControls.setCategoryFocus(0u, true);
    mIsStopCameraOperation = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPhoto::updateWait);
    mRoutine = 0;
}

void uGUIPhoto::initFrame() {
    mMode = 2;
    mOldFrame = static_cast<u32>(mControls.getCurrentPos(1u));
    setPlayingFlow(getFlow(3u), true);
    play(0.0f);
    if (mpScrbar != nullptr) {
        mpScrbar->setVisible(false);
    }
    mControls.setCategoryFocus(0u, false);
    mControls.setCategoryFocus(1u, true);
    updateCursor();
    if (mCursor.mpInstance != nullptr) {
        mCursor.mpInstance->setVisible(true);
    }
    mClose.mEnable = true;
}

void uGUIPhoto::initList(u32 Index, cGUIInstAnimation* pInst) {
    // Approximate from the ELF
    if (pInst == nullptr) {
        return;
    }
    if (mpList[0] == nullptr) {
        return;
    }
    pInst->setExecute(true);
    pInst->setVisible(true);
    cGUIObject* t0 = getObjectFromId(static_cast<cGUIInstance*>(pInst), 2u);
    if (t0 != nullptr) {
        setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpFrameGMDRes, Index), 0u, false);
        f32 t1 = mpList[0]->::cGUIInstNull::mPosition.y;
        pInst->setPositionY(t1 + (static_cast<float>(getVariableParamS32FromId(4u)) * static_cast<float>(Index)));
        mControls.addMouseTouchList(1u, static_cast<cGUIInstance*>(pInst), getObjectFromId(static_cast<cGUIInstance*>(pInst), 3u), static_cast<s32>(Index), static_cast<cGUIObject*>(nullptr), 1u, 1u, -1);
    } else {
        f32 t1 = mpList[0]->::cGUIInstNull::mPosition.y;
        pInst->setPositionY(t1 + (static_cast<float>(getVariableParamS32FromId(4u)) * static_cast<float>(Index)));
        mControls.addMouseTouchList(1u, static_cast<cGUIInstance*>(pInst), getObjectFromId(static_cast<cGUIInstance*>(pInst), 3u), static_cast<s32>(Index), static_cast<cGUIObject*>(nullptr), 1u, 1u, -1);
    }
}

__attribute__((weak)) void uGUIPhoto::updateCursor() {
    DDON_STUB("uGUIPhoto::updateCursor")
    /* stub */
}

__attribute__((weak)) bool uGUIPhoto::isExitMyPhoto() {
    DDON_STUB("uGUIPhoto::isExitMyPhoto")
    return {};
}

__attribute__((weak)) void uGUIPhoto::adjustScale() {
    DDON_STUB("uGUIPhoto::adjustScale")
    /* stub */
}

bool uGUIPhoto::isForceSamplerLinear(cGUIObject* pObj) const {
    // Approximate from the ELF
    if (!this->uGUIBase::isForceSamplerLinear(pObj)) {
        if (mpFinder != nullptr) {
            if (mpFinder->mScale.x > 1.0f) {
                return true;
            }
        }
        return false;
    } else {
        return true;
    }
}

__attribute__((flatten)) MtObject* uGUIPhoto::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uGUIPhoto;
}

