// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIQuickParty.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIQuickParty::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuickParty::MyDTI uGUIQuickParty::DTI("uGUIQuickParty", &::uGUIBase::DTI, 2256ul, 0u, 0u);

MtObject* uGUIQuickParty::MyDTI::newInstance() const {
    return new (16u) uGUIQuickParty;
}

void* uGUIQuickParty::operator new(size_t sz, u32 align) {
    return uGUIQuickParty::getAllocator()->memAlloc(sz, align, uGUIQuickParty::DTI.getID());
}

uGUIQuickParty::uGUIQuickParty() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mBaseF = mBaseF | 32u;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUIQuickParty"), 0u, false);
}

uGUIQuickParty::~uGUIQuickParty() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIQuickParty::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUICKPARTY_GUI"), 129u, 1433819021l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_QUICK_PARTY_RES_GMD", 0u);
}

void uGUIQuickParty::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setFlowAndInit(11u, false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuickParty::updateWait);
}

void uGUIQuickParty::updateWait() {
}

void uGUIQuickParty::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuickParty::move() {
    this->uGUIBase::move();
}

const MtDTI& uGUIQuickParty::getDTI() const {
    return uGUIQuickParty::DTI;
}

