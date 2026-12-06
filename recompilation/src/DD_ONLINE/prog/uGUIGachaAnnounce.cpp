// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uGUIGachaAnnounce.h"
#include "Protocol/PacketData/BoxGacha.h"
#include "Protocol/PacketData/Gacha.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUI.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "uEffect2DExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIEventSkip.h"
#include "../../XFramework/uScreenSpace.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIGachaAnnounce::getDTI() const {
    return uGUIGachaAnnounce::DTI;
}

void* uGUIGachaAnnounce::operator new(size_t sz, u32 align) {
    return uGUIGachaAnnounce::getAllocator()->memAlloc(sz, align, uGUIGachaAnnounce::DTI.getID());
}

__attribute__((noinline)) uGUIGachaAnnounce::~uGUIGachaAnnounce() {
    // Approximate from the ELF
    if (mpGUISkip != nullptr) {
        mpGUISkip->kill();
        mpGUISkip = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGachaAnnounce::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GACHA_ANNOUNCE_GUI"), 129u, 1433988814l))) == nullptr)) {
        return false;
    }
    if ((mpEffectRes == nullptr) && ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI005_EPV"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_GACHA_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGachaAnnounce::setup() {
    DDON_STUB("uGUIGachaAnnounce::setup")
    /* stub */
}

void uGUIGachaAnnounce::kill() {
    this->uGUIBase::kill();
    if (mpGUISkip != nullptr) {
        mpGUISkip->kill();
        mpGUISkip = nullptr;
    }
    if (mpScreenSpace != nullptr) {
        mpScreenSpace->kill();
        mpScreenSpace = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGachaAnnounce::updatePtr() {
    if (mpGUISkip != nullptr) {
        if (!mpGUISkip->isEnable()) {
            mpGUISkip = nullptr;
        }
    }
    if (mpScreenSpace == nullptr) {
        return;
    }
    if (mpScreenSpace->isEnable()) {
        return;
    }
    mpScreenSpace = nullptr;
}

__attribute__((weak)) void uGUIGachaAnnounce::moveAfter() {
    DDON_STUB("uGUIGachaAnnounce::moveAfter")
    /* stub */
}

__attribute__((weak)) void uGUIGachaAnnounce::setupItem() {
    DDON_STUB("uGUIGachaAnnounce::setupItem")
    /* stub */
}

__attribute__((weak)) void uGUIGachaAnnounce::updateInit() {
    DDON_STUB("uGUIGachaAnnounce::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIGachaAnnounce::updateWait() {
}

void uGUIGachaAnnounce::updateExit() {
    end();
}

void uGUIGachaAnnounce::moveInput() {
    if (mGetItemNum == 0) {
        return;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    mMain.mIcon.uGUIBase::cReferenceUIIconItem::update();
}

void uGUIGachaAnnounce::moveEvent() {
    if (getInputEvent() == 67) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGachaAnnounce::updateExit);
    } else {
        if (getInputEvent() == 66) {
            evDecide();
        }
    }
}

__attribute__((weak)) void uGUIGachaAnnounce::evDecide() {
    DDON_STUB("uGUIGachaAnnounce::evDecide")
    /* stub */
}

u32 uGUIGachaAnnounce::evCtrlDecide(cControl::Message* msg) {
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow != nullptr) {
        if (pFlow->id == 11) {
            setInputEvent(66u);
        } else {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
        }
    }
    return 0;
}

u32 uGUIGachaAnnounce::evCtrlStart(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

__attribute__((weak)) void uGUIGachaAnnounce::callEffect(u32 element_no) {
    DDON_STUB("uGUIGachaAnnounce::callEffect")
    /* stub */
}

inline uGUIGachaAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGachaAnnounce::MyDTI uGUIGachaAnnounce::DTI("uGUIGachaAnnounce", &::uGUIBase::DTI, 3040ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIGachaAnnounce::MyDTI::newInstance() const {
    DDON_STUB("uGUIGachaAnnounce::MyDTI::newInstance")
    return nullptr;
}

