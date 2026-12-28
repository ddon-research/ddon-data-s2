// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUICapLogo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cResource.h"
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

inline uGUICapLogo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICapLogo::MyDTI uGUICapLogo::DTI("uGUICapLogo", &::uGUIBase::DTI, 2288ul, 0u, 0u);

alignas(4) unsigned char uGUICapLogo_flowTbl_bytes[48] __asm__("_ZN11uGUICapLogo7flowTblE") = {0x0d, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

MtObject* uGUICapLogo::MyDTI::newInstance() const {
    return new (16u) uGUICapLogo;
}

void* uGUICapLogo::operator new(size_t sz, u32 align) {
    return uGUICapLogo::getAllocator()->memAlloc(sz, align, uGUICapLogo::DTI.getID());
}

uGUICapLogo::uGUICapLogo() : uGUIBase(0u, false) {
    mpCtrl = nullptr;
    mpGUIRes = nullptr;
    mAlpha = 1.0f;
    mFlowSwitch = 2;
    mSkip = false;
    mOldFlow = 0;
    mNextFlow = 0;
    mSkipEnable = false;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUICapLogo"), 0u, false);
}

uGUICapLogo::~uGUICapLogo() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICapLogo::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFlowSwitch", &mFlowSwitch, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlpha", &mAlpha, 0u, 0u);
}

bool uGUICapLogo::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAPLOGO_GUI"), 129u, 1425632732l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUICapLogo::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(0), true);
        setVariableParamFromId(2, mFlowSwitch, true);
        setPlay(true);
        setInstNull(static_cast<cGUIInstNull*>(getInstance(4, false)), false);
        deleteControl(mpCtrl);
        mpCtrl = createControl<cControl>(1, nullptr, 1);
        if (mpCtrl != nullptr) {
            mpCtrl->setMessageEvent(&uGUICapLogo::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
            mpCtrl->setMessageEvent(&uGUICapLogo::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(8), nullptr);
            mpCtrl->setMessageEvent(&uGUICapLogo::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
            mpCtrl->addMouseTouchList(getInstance(2, false), 0, 0u, 1u);
            mpCtrl->addMouseTouchList(getInstance(3, false), 0, 0u, 1u);
            mpCtrl->addMouseTouchList(getInstance(5, false), 0, 0u, 1u);
            mpCtrl->setFocus(true);
        }
        setNextFunc(&uGUICapLogo::updateInit);
    }
}

u32 uGUICapLogo::evCtrlDecide(cControl::Message* msg) {
    if (mSkipEnable) {
        mSkip = true;
        mpCtrl->setFocus(false);
    }
    return 0;
}

void uGUICapLogo::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICapLogo::updateWait);
}

void uGUICapLogo::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICapLogo::updateWait() {
    if (mpCtrl) {
        mpCtrl->execute();
    }
    skipFadeOut();
    if (mNextFlow != mOldFlow) {
        if (mNextFlow <= 2) {
            if (getInstNull()) {
                getInstNull()->setColorScale(MtVector4(1.0f, 1.0f, 1.0f, 1.0f));
            }
            setFlowAndInit(flowTbl[mNextFlow].startFlowId, false);
            mOldFlow = mNextFlow;
        } else {
            setNextFunc(&uGUICapLogo::updateExit);
        }
    }
}

void uGUICapLogo::updateExit() {
    end();
}

void uGUICapLogo::callbackFlowEvent(u32 flowID, u32 eventNo) {
    if (uGUICapLogo::flowTbl[mNextFlow].skipEventNo == eventNo) {
        mSkipEnable = true;
        mpCtrl->setFocus(true);
    } else {
        mAlpha = 1.0f;
        mSkipEnable = false;
        mSkip = false;
    }
    u32 v0_0 = mNextFlow;
    if (uGUICapLogo::flowTbl[v0_0].endFlowId == flowID) {
        if (uGUICapLogo::flowTbl[v0_0].eventNo == eventNo) {
            mNextFlow = v0_0 + 1u;
        }
    }
}

const MtDTI& uGUICapLogo::getDTI() const {
    return uGUICapLogo::DTI;
}

