// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIEventSkip.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sEventManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sPad.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIEventSkip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEventSkip::MyDTI uGUIEventSkip::DTI("uGUIEventSkip", &::uGUIBase::DTI, 2448ul, 0u, 0u);

MtObject* uGUIEventSkip::MyDTI::newInstance() const {
    return new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
}

void* uGUIEventSkip::operator new(size_t sz, u32 align) {
    return uGUIEventSkip::getAllocator()->memAlloc(sz, align, uGUIEventSkip::DTI.getID());
}

uGUIEventSkip::uGUIEventSkip(uGUIEventSkip::SKIP_MODE mode) : uGUIBase(1u, false) {
    mAlpha = 0.0f;
    mTimeFade = 0.0f;
    mIsDisp = false;
    mpInstSkip = nullptr;
    mpGUIMsgGuide = nullptr;
    mpGUIRes = nullptr;
    mMode = mode;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIEventSkip"), 0u, false);
}

uGUIEventSkip::~uGUIEventSkip() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgGuide == nullptr) {
        return;
    }
    mpGUIMsgGuide->release();
    mpGUIMsgGuide = nullptr;
}

bool uGUIEventSkip::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_EVENT_SKIP_GUI"), 129u, 1433988778l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsgGuide == nullptr) && ((mpGUIMsgGuide = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_EVENTSKIP_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIEventSkip::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    mBtnGuide.setup(this, getInstance(8, false), 0.0f);
    mBtnGuide.addGuide(nKeyCustom::KEY_CUSTOM_UI_START, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgGuide, 0), nGUIExt::ICONTAGKB_2WAY, nullptr, false);
    mBtnGuide.setVisible(false);
    mpInstSkip = static_cast<cGUIInstAnimation*>(getInstance(5, false));
    if (mpInstSkip) {
        mpInstSkip->setColorControl(0);
        mpInstSkip->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
        if (mMode == GENERAL_SKIP_MODE) {
            setSequenceId(mpInstSkip, 1000000, false);
            mpInstSkip->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
        }
    }
    setNextFunc(&uGUIEventSkip::updateInit);
}

void uGUIEventSkip::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEventSkip::updateWait);
}

void uGUIEventSkip::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEventSkip::updateWait() {
    if (mpInstSkip == nullptr) {
        return;
    }
    if (mMode == GENERAL_SKIP_MODE) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        if (mIsDisp) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 16384u;
            if ((t0 & 18439u) == 18434) {
                if (((t0 | 16384u) & 18439u) != 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
            }
            mBtnGuide.setVisible(true);
        } else {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFBFFFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            mBtnGuide.setVisible(false);
        }
    } else {
        if (mMode == EVENT_SKIP_MODE) {
            updateEventMode();
        }
    }
}

void uGUIEventSkip::updateEventMode() {
    if (sEventManager::getInstance()->isPlayingNow() || sFlag::getInstance()->chkFlag_SystemFix(13)) {
        setVisible(true);
        updateAlpha();
        if (sFlag::getInstance()->chkFlag_SystemFix(13)) {
            mBtnGuide.setVisible(true);
            setSequenceId(mpInstSkip, 1000000, false);
        } else {
            switch (sEventManager::getInstance()->getRnoSkip()) {
            case sEventManager::RNOSKIP_EXEC:
                mBtnGuide.setVisible(true);
                setSequenceId(mpInstSkip, 1000000, false);
                break;
            case sEventManager::RNOSKIP_PMSKIP:
                mBtnGuide.setVisible(false);
                setSequenceId(mpInstSkip, 1000001, false);
                break;
            }
        }
    } else {
        mBtnGuide.setVisible(false);
        setVisible(false);
    }
}

void uGUIEventSkip::updateAlpha() {
    if (mpInstSkip == nullptr) {
        return;
    }
    if (mIsDisp) {
        mAlpha += 0.2f;
        if (mAlpha > 1.0f) {
            mAlpha = 1.0f;
        }
        mTimeFade += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
        if (mTimeFade >= 5.0f) {
            mIsDisp = false;
        }
    } else {
        mAlpha -= 0.2f;
        if (mAlpha < 0.0f) {
            mAlpha = 0.0f;
        }
    }
    if (sPad::getInstance()->getOn(0) != 0 || static_cast<sKeyboardExt*>(sKeyboard::getInstance())->isKbGetOn() || static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isMouseMode()) {
        mIsDisp = true;
        mTimeFade = 0.0f;
    }
    mpInstSkip->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, mAlpha));
}

const MtDTI& uGUIEventSkip::getDTI() const {
    return uGUIEventSkip::DTI;
}

