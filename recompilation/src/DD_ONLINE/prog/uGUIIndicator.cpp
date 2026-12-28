// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIIndicator.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIObject.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIIndicator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIIndicator::MyDTI uGUIIndicator::DTI("uGUIIndicator", &::uGUIBase::DTI, 2288ul, 0u, 0u);

MtObject* uGUIIndicator::MyDTI::newInstance() const {
    return new (16u) uGUIIndicator;
}

void* uGUIIndicator::operator new(size_t sz, u32 align) {
    return uGUIIndicator::getAllocator()->memAlloc(sz, align, uGUIIndicator::DTI.getID());
}

uGUIIndicator::uGUIIndicator() : uGUIBase(0u, false) {
    mType = 0;
    mpColAdjust = nullptr;
    mpObjMsg = nullptr;
    mpGUIRes = nullptr;
    mBaseF = mBaseF | 32u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIIndicator"), 0u, false);
}

uGUIIndicator::~uGUIIndicator() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIIndicator::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIIndicator::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SAVE_ICON_GUI"), 129u, 1421660773l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIIndicator::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(mType == TYPE_NETWORK ? sGUIExt::PRIOGRP_NET_INDICATOR : sGUIExt::PRIOGRP_ONFADE), true);
    setPlay(true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(20u, false)), true);
    if (mType == TYPE_NETWORK) {
        mpColAdjust = static_cast<cGUIObjColorAdjust*>(getObjectFromId(45u, 17u));
        mpColAdjust->setColorScale(MtVector4(1.0f, 0.6f, 0.4f, 1.0f));
        mpColAdjust->setAmbientColor(MtColor(200, 30, 0, 0));
        cGUIObjNull* pObj = static_cast<cGUIObjNull*>(getObjectFromId(45u, 29u));
        if (pObj != nullptr) {
            pObj->setVisible(false);
        }
    } else {
        mMessage = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 68u);
    }
    mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(45u, 8u));
    setObjectMessage(mpObjMsg, mMessage, 0u, false);
    setNextFunc(&uGUIIndicator::updateInit);
}

void uGUIIndicator::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIIndicator::updateWait);
}

void uGUIIndicator::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIIndicator::draw(cDraw* pDraw) {
    if (mType == 0) {
        return;
    }
    this->uGUIBase::draw(pDraw);
}

void uGUIIndicator::updateWait() {
}

const MtDTI& uGUIIndicator::getDTI() const {
    return uGUIIndicator::DTI;
}

