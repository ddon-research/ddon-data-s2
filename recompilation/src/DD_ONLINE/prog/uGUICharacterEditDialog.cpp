// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUICharacterEditDialog.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "cControl.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICharacterEditDialog::getDTI() const {
    return uGUICharacterEditDialog::DTI;
}

__attribute__((noinline)) uGUICharacterEditDialog::~uGUICharacterEditDialog() {
    DDON_STUB("uGUICharacterEditDialog::~uGUICharacterEditDialog")
    /* stub */
}

bool uGUICharacterEditDialog::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SAVE_GUI"), 129u, 1448857027l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUICharacterEditDialog::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_HIGH), true);
        setPlay(true);
        mpCtrlButton = createControl<cControl>(1, nullptr, 1);
        mpCtrlButton->setMessageEvent(&uGUICharacterEditDialog::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrlButton->setMessageEvent(&uGUICharacterEditDialog::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrlButton->setFocus(true);
        mpCtrlV = createControl<uGUIBase::cVerticalList>(2, nullptr, 1);
        mpCtrlV->setFocus(false);
        mpCtrlH = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
        mpCtrlH->setFocus(true);
        mpCtrlH->setTrgLoop(true);
        setNextFunc(&uGUICharacterEditDialog::updateInit);
    }
}

void uGUICharacterEditDialog::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICharacterEditDialog::move() {
    this->uGUIsMenuBase::move();
}

void uGUICharacterEditDialog::updatePtr() {
}

void uGUICharacterEditDialog::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditDialog::updateWait);
}

void uGUICharacterEditDialog::updateWait() {
}

u32 uGUICharacterEditDialog::evCtrlDecide(cControl::Message* msg) {
    return 0;
}

u32 uGUICharacterEditDialog::evCtrlCancel(cControl::Message* msg) {
    return 0;
}

inline uGUICharacterEditDialog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEditDialog::MyDTI uGUICharacterEditDialog::DTI("uGUICharacterEditDialog", &::uGUIsMenuBase::DTI, 2928ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICharacterEditDialog::MyDTI::newInstance() const {
    DDON_STUB("uGUICharacterEditDialog::MyDTI::newInstance")
    return nullptr;
}

