// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIPopNumber01.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "uGUIBase.h"
#include "uGUIPopBase.h"
#include "uGUIPopListDialog.h"
#include "uGUIUseItemBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopNumber01::getDTI() const {
    return uGUIPopNumber01::DTI;
}

void* uGUIPopNumber01::operator new(size_t sz, u32 align) {
    return uGUIPopNumber01::getAllocator()->memAlloc(sz, align, uGUIPopNumber01::DTI.getID());
}

uGUIPopNumber01::~uGUIPopNumber01() {
    // Approximate from the ELF
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpDialog == nullptr) {
        return;
    }
    mpDialog->kill();
    mpDialog = nullptr;
}

bool uGUIPopNumber01::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_NUMBER01_GUI"), 129u, 1421734081l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPopNumber01::updatePtr() {
    this->uGUIPopBase::updatePtr();
    if (mpDialog == nullptr) {
        return;
    }
    if (mpDialog->isEnable()) {
        return;
    }
    mpDialog = nullptr;
}

__attribute__((weak)) void uGUIPopNumber01::setup() {
    DDON_STUB("uGUIPopNumber01::setup")
    /* stub */
}

void uGUIPopNumber01::kill() {
    this->uGUIBase::kill();
    updatePtr();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpDialog == nullptr) {
        return;
    }
    mpDialog->kill();
    mpDialog = nullptr;
}

void uGUIPopNumber01::move() {
    this->uGUIPopBase::move();
}

__attribute__((weak)) void uGUIPopNumber01::reboot() {
    DDON_STUB("uGUIPopNumber01::reboot")
    /* stub */
}

void uGUIPopNumber01::setFlowId(uGUIPopNumber01::FLOW_ID flowId) {
    switch (flowId) {
        case FLOW_ID_INIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateInit);
            break;
        }
        case FLOW_ID_WAIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
            break;
        }
        case FLOW_ID_NUM_EDIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateNumEdit);
            break;
        }
        case FLOW_ID_POP_DIALOG_WAIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updatePopListDialog);
            break;
        }
        case FLOW_ID_EXIT:
        {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateExit);
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIPopNumber01::moveInput() {
    if (mpDialog != nullptr) {
        return;
    }
    const cReferenceUINumBox::MODE numbox_mode = mRefNumBox.getMode();
    mRefNumBox.moveInput();
    if (numbox_mode != uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        mpCtrlV->execute();
        mpCtrlHnumbox->execute();
        mpCtrlH->execute();
    }
}

__attribute__((weak)) void uGUIPopNumber01::moveEvent() {
    DDON_STUB("uGUIPopNumber01::moveEvent")
    /* stub */
}

void uGUIPopNumber01::updateInit() {
    // Approximate from the ELF
    if (mRefrenceUIArray.mLength == 0) {
        mRefNumBox.uGUIBase::cReferenceUINumBox::update();
        setKeyControl();
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
    setKeyControl();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
}

void uGUIPopNumber01::updateWait() {
    // Approximate from the ELF
    if (mRefrenceUIArray.mLength == 0) {
        mRefNumBox.uGUIBase::cReferenceUINumBox::update();
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
}

void uGUIPopNumber01::updateNumEdit() {
    // Approximate from the ELF
    if (mRefrenceUIArray.mLength == 0) {
        mRefNumBox.uGUIBase::cReferenceUINumBox::update();
        if (mRefNumBox.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            mpCtrlV->setFocus(true);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
        }
        return;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i3)])->update();
        i3 += 1u;
    } while (i3 < mRefrenceUIArray.mLength);
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
    if (mRefNumBox.mMode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
        mpCtrlV->setFocus(true);
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
    }
}

void uGUIPopNumber01::updatePopListDialog() {
    // Approximate from the ELF
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->update();
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mRefNumBox.uGUIBase::cReferenceUINumBox::update();
    uGUIBase* v2_10 = mpDialog;
    if (v2_10 != nullptr) {
        const MtDTI& t0 = v2_10->getDTI();
        MT_CTSTR v2_1 = uGUIPopListDialog::DTI.mName;
        for (const MtDTI* v2_0 = &t0;;) {
            if (v2_1 == v2_0->mName) {
                break;
            } else {
                if (v2_0->mpParent != nullptr) {
                    v2_0 = v2_0->mpParent;
                } else {
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateExit);
                    return;
                }
            }
        }
        uGUIPopListDialog* pUnit = static_cast<uGUIPopListDialog*>(v2_10);
        if (pUnit->getSelect() == uGUIPopListDialog::SELECT_ID_CANCEL) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateWait);
            return;
        } else {
            if (pUnit->getSelect() != uGUIPopListDialog::SELECT_ID_DECIDE) {
                return;
            }
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopNumber01::updateExit);
}

void uGUIPopNumber01::updateExit() {
    end();
}

__attribute__((weak)) void uGUIPopNumber01::_setFunc(uGUIBase* pUnit, uGUIPopBase::DATA_FUNC pFunc, MtObject* pParam) {
    DDON_STUB("uGUIPopNumber01::_setFunc")
    /* stub */
}

__attribute__((weak)) void uGUIPopNumber01::setKeyControl() {
    DDON_STUB("uGUIPopNumber01::setKeyControl")
    /* stub */
}

__attribute__((weak)) u32 uGUIPopNumber01::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIPopNumber01::evCtrlDecide")
    return {};
}

u32 uGUIPopNumber01::evCtrlCancel(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        if (mpCtrlH != nullptr) {
            setInputEvent(68u);
        }
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlNumStartMenu(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlMove(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        if (msg != nullptr) {
            if (msg->reason != nGUIExt::MOUSE_OVER) {
                msg->changeSE = 2;
            }
        }
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUIPopNumber01::evCtrlNumDecide(cControl::Message* msg) {
    if (mpCtrlHnumbox != nullptr) {
        if (mRefNumBox.mMode != uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            if (msg->reason != nGUIExt::MOUSE_LCLICK) {
                if (msg->reason != nGUIExt::TRG_RIGHT) {
                    if (msg->reason == nGUIExt::TRG_LEFT) {
                        setInputEvent(70u);
                    }
                } else {
                    setInputEvent(71u);
                }
            } else {
                if (mpCtrlV != nullptr) {
                    mpCtrlV->setCurrentPos(0, false);
                }
                if (msg->click_vol != 0) {
                    if (msg->click_vol == 2) {
                        setInputEvent(69u);
                    } else {
                        if (msg->click_vol == 1) {
                            setInputEvent(71u);
                        }
                    }
                } else {
                    setInputEvent(70u);
                }
            }
        }
    }
    return 0;
}

inline uGUIPopNumber01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopNumber01::MyDTI uGUIPopNumber01::DTI("uGUIPopNumber01", &::uGUIPopBase::DTI, 3824ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopNumber01::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopNumber01::MyDTI::newInstance")
    return nullptr;
}

