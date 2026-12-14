// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICaplinkMailNotice.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkMailNotice::getDTI() const {
    return uGUICaplinkMailNotice::DTI;
}

void* uGUICaplinkMailNotice::operator new(size_t sz, u32 align) {
    return uGUICaplinkMailNotice::getAllocator()->memAlloc(sz, align, uGUICaplinkMailNotice::DTI.getID());
}

uGUICaplinkMailNotice::~uGUICaplinkMailNotice() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkMailNotice::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkMailNotice::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_MAIL_GUI"), 129u, 1430977997l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkMailNotice::setup() {
    DDON_STUB("uGUICaplinkMailNotice::setup")
    /* stub */
}

void uGUICaplinkMailNotice::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkMailNotice::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUICaplinkMailNotice::updatePtr() {
}

void uGUICaplinkMailNotice::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkMailNotice::setupElement() {
    DDON_STUB("uGUICaplinkMailNotice::setupElement")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMailNotice::setFlowId(u32 flow_id) {
    DDON_STUB("uGUICaplinkMailNotice::setFlowId")
    /* stub */
}

void uGUICaplinkMailNotice::moveInput() {
    if ((mFlowId - 1u) <= 1u) {
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->execute();
        }
        if (mpBtnCtrl != nullptr) {
            mpBtnCtrl->execute();
        }
    }
}

void uGUICaplinkMailNotice::moveEvent() {
    // Approximate from the ELF
    if (getInputEvent() != 68) {
        if (getInputEvent() == 67) {
            mFlowId = 3;
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
            }
            if (mpListCtrl != nullptr) {
                mpListCtrl->mCtrlF = mpListCtrl->mCtrlF | 8u;
            }
            if (mpBtnCtrl != nullptr) {
                mpBtnCtrl->mCtrlF = mpBtnCtrl->mCtrlF | 8u;
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMailNotice::updateExit);
            } else {
                unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
                if ((t0 & 18439u) == 18434) {
                    callbackChangeVisibleTrueToFalse();
                }
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMailNotice::updateExit);
            }
        } else {
            if (getInputEvent() == 66) {
                eventDecide();
            }
        }
    } else {
        adjustCursor();
    }
}

void uGUICaplinkMailNotice::updateMove() {
    // Approximate from the ELF
    mTop.mCheckItem[0].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[1].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[2].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[3].mCheck.uGUIBase::cReferenceUICheckbox::update();
    mTop.mCheckItem[4].mCheck.uGUIBase::cReferenceUICheckbox::update();
    (&mTop.mBtn[0])->update();
    (&mTop.mBtn[1])->update();
}

void uGUICaplinkMailNotice::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkMailNotice::initMail() {
    DDON_STUB("uGUICaplinkMailNotice::initMail")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMailNotice::initTime() {
    DDON_STUB("uGUICaplinkMailNotice::initTime")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMailNotice::adjustCursor() {
    DDON_STUB("uGUICaplinkMailNotice::adjustCursor")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkMailNotice::eventDecide() {
    DDON_STUB("uGUICaplinkMailNotice::eventDecide")
    /* stub */
}

u32 uGUICaplinkMailNotice::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 0;
}

u32 uGUICaplinkMailNotice::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkMailNotice::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkMailNotice::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpBtnCtrl) {
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(mpListCtrl->getItemNum() - 1, false);
                }
            }
        }
        adjustCursor();
        msg->changeSE = 4;
    } else {
        adjustCursor();
    }
    setInputEvent(66u);
    return 0;
}

inline uGUICaplinkMailNotice::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMailNotice::MyDTI uGUICaplinkMailNotice::DTI("uGUICaplinkMailNotice", &::uGUIBase::DTI, 4592ul, 0u, 0u);

MtObject* uGUICaplinkMailNotice::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkMailNotice;
}

