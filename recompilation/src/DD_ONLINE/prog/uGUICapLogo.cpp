// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUICapLogo.h"
#include "../../MT/MtAllocator.h"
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

const MtDTI& uGUICapLogo::getDTI() const {
    return uGUICapLogo::DTI;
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
    // Approximate from the ELF
    this->uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(0u), true);
        setVariableParamFromId(2u, mFlowSwitch, true);
        setPlay(true);
        setInstNull(static_cast<cGUIInstNull*>(getInstance(4u, false)), false);
        cControl* v0_10 = mpCtrl;
        if (v0_10 != nullptr) {
            u32 v0_0 = mControls.mLength;
            if (v0_0 != 0) {
                MtObject* * v0_1 = mControls.mpArray;
                unsigned int i0_3 = 0;
                u32 v3_0;
                unsigned int v3_10;
                unsigned int v4_1;
                u32 v4_2;
                unsigned int v4_3;
                for (;;) {
                    if (v0_10 == v0_1[i0_3]) {
                        if (!mControls.mAutoDelete) {
                            v3_0 = v0_0;
                        } else {
                            delete v0_10;
                            v3_0 = mControls.mLength;
                        }
                        v3_10 = i0_3 + 1u;
                        if (v3_10 < v3_0) {
                            v4_1 = v3_10;
                            v4_2 = v3_0;
                            v4_3 = i0_3;
                            for (;;) {
                                mControls.mpArray[v4_3] = mControls.mpArray[v4_1];
                                if (v4_2 != (v4_1 + 1u)) {
                                    v4_3 = v4_1;
                                    v4_1 = v4_1 + 1u;
                                } else {
                                    break;
                                }
                            }
                        }
                        mControls.mLength = v3_0 - 1u;
                        break;
                    } else {
                        if ((i0_3 + 1u) < v0_0) {
                            i0_3 = i0_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
            delete v0_10;
        }
        cControl* t0 = this->uGUIBase::createControl<cControl>(1, static_cast<const u32*>(nullptr), 1);
        if ((mpCtrl = t0) != nullptr) {
            t0->messageEvent[4] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUICapLogo::evCtrlDecide);
            t0->mpMessageEventData[4] = nullptr;
            t0->mAutoDispatch = true;
            cControl* t1 = mpCtrl;
            t1->messageEvent[8] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUICapLogo::evCtrlDecide);
            t1->mpMessageEventData[8] = nullptr;
            t1->mAutoDispatch = true;
            cControl* t2 = mpCtrl;
            t2->messageEvent[37] = static_cast<unsigned int(MtObject::*)(cControl::Message*)>(&::uGUICapLogo::evCtrlDecide);
            t2->mpMessageEventData[37] = nullptr;
            t2->mAutoDispatch = true;
            cControl* t3 = mpCtrl;
            t3->addMouseTouchList(getInstance(2u, false), 0, 0u, 1u);
            cControl* t4 = mpCtrl;
            t4->addMouseTouchList(getInstance(3u, false), 0, 0u, 1u);
            cControl* t5 = mpCtrl;
            t5->addMouseTouchList(getInstance(5u, false), 0, 0u, 1u);
            mpCtrl->setFocus(true);
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICapLogo::updateInit);
    }
}

void uGUICapLogo::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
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

void uGUICapLogo::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICapLogo::updateWait);
}

__attribute__((weak)) void uGUICapLogo::updateWait() {
    DDON_STUB("uGUICapLogo::updateWait")
    /* stub */
}

void uGUICapLogo::updateExit() {
    end();
}

u32 uGUICapLogo::evCtrlDecide(cControl::Message* msg) {
    if (mSkipEnable) {
        mSkip = true;
        mpCtrl->setFocus(false);
    }
    return 0;
}

inline uGUICapLogo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICapLogo::MyDTI uGUICapLogo::DTI("uGUICapLogo", &::uGUIBase::DTI, 2288ul, 0u, 0u);

alignas(4) unsigned char uGUICapLogo_flowTbl_bytes[48] __asm__("_ZN11uGUICapLogo7flowTblE") = {0x0d, 0x00, 0x00, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

MtObject* uGUICapLogo::MyDTI::newInstance() const {
    return new (16u) uGUICapLogo;
}

