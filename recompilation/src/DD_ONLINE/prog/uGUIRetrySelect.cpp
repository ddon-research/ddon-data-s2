// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIRetrySelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIRetrySelect::getDTI() const {
    return uGUIRetrySelect::DTI;
}

void* uGUIRetrySelect::operator new(size_t sz, u32 align) {
    return uGUIRetrySelect::getAllocator()->memAlloc(sz, align, uGUIRetrySelect::DTI.getID());
}

uGUIRetrySelect::~uGUIRetrySelect() {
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

void uGUIRetrySelect::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIRetrySelect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_RETRY_SELECT_GUI"), 129u, 1436533414l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIRetrySelect::setup() {
    DDON_STUB("uGUIRetrySelect::setup")
    /* stub */
}

void uGUIRetrySelect::kill() {
    this->uGUIBase::kill();
}

void uGUIRetrySelect::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIRetrySelect::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIRetrySelect::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIRetrySelect::moveInput() {
    DDON_STUB("uGUIRetrySelect::moveInput")
    /* stub */
}

void uGUIRetrySelect::moveEvent() {
    if (getInputEvent() == 67) {
        eventAdjustCursor();
    } else {
        if (getInputEvent() == 66) {
            if (mFlowId == 2) {
                mIsDecide = true;
            }
        }
    }
}

void uGUIRetrySelect::updateInit() {
    // Approximate from the ELF
    if (!mIsBegin) {
        return;
    }
    setPlay(false);
    setPlay(true);
    play(0.0f);
    mFlowId = 2;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setWindowActive(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->mCtrlF = mpListCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        setupSelect();
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 | 2048u;
        if ((t0 & 18439u) == 18434) {
            if (((t0 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setWindowActive(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->mCtrlF = mpListCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        setupSelect();
    }
    mIsBegin = false;
}

void uGUIRetrySelect::updateFinish() {
    // Approximate from the ELF
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow == nullptr) {
        return;
    }
    if (pFlow->id != 2) {
        return;
    }
    mFlowId = 4;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetrySelect::updateExit);
    } else {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIRetrySelect::updateExit);
    }
}

void uGUIRetrySelect::updateExit() {
    end();
}

__attribute__((weak)) void uGUIRetrySelect::setupSelect() {
    DDON_STUB("uGUIRetrySelect::setupSelect")
    /* stub */
}

__attribute__((weak)) void uGUIRetrySelect::updateText() {
    DDON_STUB("uGUIRetrySelect::updateText")
    /* stub */
}

__attribute__((weak)) void uGUIRetrySelect::eventAdjustCursor() {
    DDON_STUB("uGUIRetrySelect::eventAdjustCursor")
    /* stub */
}

u32 uGUIRetrySelect::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIRetrySelect::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(67u);
    return 0;
}

__attribute__((weak)) u32 uGUIRetrySelect::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUIRetrySelect::evCtrlMouseClick")
    return {};
}

inline uGUIRetrySelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIRetrySelect::MyDTI uGUIRetrySelect::DTI("uGUIRetrySelect", &::uGUIBase::DTI, 2592ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIRetrySelect::MyDTI::newInstance() const {
    DDON_STUB("uGUIRetrySelect::MyDTI::newInstance")
    return nullptr;
}

