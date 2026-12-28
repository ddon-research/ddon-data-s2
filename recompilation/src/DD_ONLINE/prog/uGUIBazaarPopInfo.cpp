// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIBazaarPopInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIBazaarPopInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBazaarPopInfo::MyDTI uGUIBazaarPopInfo::DTI("uGUIBazaarPopInfo", &::uGUIBase::DTI, 2272ul, 0u, 0u);

MtObject* uGUIBazaarPopInfo::MyDTI::newInstance() const {
    return new (16u) uGUIBazaarPopInfo;
}

void* uGUIBazaarPopInfo::operator new(size_t sz, u32 align) {
    return uGUIBazaarPopInfo::getAllocator()->memAlloc(sz, align, uGUIBazaarPopInfo::DTI.getID());
}

uGUIBazaarPopInfo::uGUIBazaarPopInfo() : uGUIBase(0u, false) {
    mBaseF = mBaseF | 64u;
    mpGUIRes = nullptr;
    setArcTag(rArchiveListArray::convTagId("uGUIBazaar"), 0u, false);
    mIsBegin = false;
}

uGUIBazaarPopInfo::~uGUIBazaarPopInfo() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIBazaarPopInfo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIBazaarPopInfo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_BAZZARINFO_GUI"), 129u, 1418994382l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIBazaarPopInfo::move() {
    this->uGUIBase::move();
}

void uGUIBazaarPopInfo::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPlay(true);
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlayingFlow(getFlow(6u), true);
    play(0.0f);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIBazaarPopInfo::updateInit);
}

void uGUIBazaarPopInfo::updateInit() {
    if (mIsBegin) {
        setPlayingFlow(getFlow(6), true);
        play(0.0f);
        setVisible(true);
        setDraw(true);
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIBazaarPopInfo::updateMove);
    }
}

void uGUIBazaarPopInfo::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIBazaarPopInfo::updatePtr() {
}

void uGUIBazaarPopInfo::updateMove() {
}

const MtDTI& uGUIBazaarPopInfo::getDTI() const {
    return uGUIBazaarPopInfo::DTI;
}

