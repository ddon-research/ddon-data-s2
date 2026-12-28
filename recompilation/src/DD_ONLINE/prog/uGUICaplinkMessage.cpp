// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkMessage.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUICaplinkMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMessage::MyDTI uGUICaplinkMessage::DTI("uGUICaplinkMessage", &::uGUIBase::DTI, 3552ul, 0u, 0u);

MtObject* uGUICaplinkMessage::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkMessage;
}

void* uGUICaplinkMessage::operator new(size_t sz, u32 align) {
    return uGUICaplinkMessage::getAllocator()->memAlloc(sz, align, uGUICaplinkMessage::DTI.getID());
}

uGUICaplinkMessage::uGUICaplinkMessage() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(0u), mIsDecide(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpUDCtrl(nullptr), mpButtonCtrl(nullptr) {
    setEndType(ENDTYPE_EXIT);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkMessage"), 0u, false);
}

uGUICaplinkMessage::~uGUICaplinkMessage() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkMessage::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkMessage::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_REQUEST_GUI"), 129u, 1429100366l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkMessage::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkMessage::move() {
    this->uGUIBase::move();
}

void uGUICaplinkMessage::updatePtr() {
}

void uGUICaplinkMessage::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUICaplinkMessage::setData(MT_CTSTR title, MT_CTSTR msg, MT_CTSTR text, MT_CTSTR decide, MT_CTSTR cancel, bool isInput) {
    mData.mTitle = title;
    mData.mMessage = msg;
    mData.mText = text;
    mData.mYes = decide;
    mData.mNo = cancel;
    mData.mIsInputMode = isInput;
}

__attribute__((weak)) void uGUICaplinkMessage::setup() {
    DDON_STUB("uGUICaplinkMessage::setup")
    /* stub */
}

u32 uGUICaplinkMessage::evCtrlDecide(cControl::Message* msg) {
    if (mData.mIsInputMode) {
        if (mpUDCtrl != nullptr) {
            if (mpUDCtrl->mCurrentPos == 1) {
                if (mpButtonCtrl != nullptr) {
                    if ((mpButtonCtrl->mCurrentPos == 0) && !sCaplinkManager::getInstance()->isEnableMessage(mMain.mTextBox.mMsg.ptr())) {
                        sGUI* t0 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 207u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        if (msg != nullptr) {
                            msg->changeSE = 20;
                        }
                        setInputEvent(2u);
                        return 0;
                    }
                    setInputEvent(66u);
                    return 1;
                } else {
                    if (sCaplinkManager::getInstance()->isEnableMessage(mMain.mTextBox.mMsg.ptr())) {
                        setInputEvent(66u);
                        return 1;
                    } else {
                        sGUI* t0 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 207u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        if (msg != nullptr) {
                            msg->changeSE = 20;
                        }
                        setInputEvent(2u);
                        return 0;
                    }
                }
            } else {
                setInputEvent(66u);
                return 1;
            }
        } else {
            setInputEvent(66u);
            return 1;
        }
    } else {
        setInputEvent(66u);
        return 1;
    }
}

u32 uGUICaplinkMessage::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkMessage::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUICaplinkMessage::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpUDCtrl) {
                adjustSelectCursor();
                return evCtrlDecide(msg);
            } else if (msg->pSender == mpButtonCtrl) {
                if (mpUDCtrl != nullptr) {
                    mpUDCtrl->setCurrentPos(SELECT_BUTTON, false);
                }
                adjustSelectCursor();
                return evCtrlDecide(msg);
            }
        }
    }
    return 0;
}

void uGUICaplinkMessage::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    cControl* v0_0 = mpDecideCtrl;
    if (v0_0 != nullptr) {
        v0_0->mCtrlF = v0_0->mCtrlF | 8u;
    }
    cControl* v1_1 = mpCancelCtrl;
    if (v1_1 != nullptr) {
        v1_1->mCtrlF = v1_1->mCtrlF | 8u;
    }
    cVerticalList* v2_2 = mpUDCtrl;
    if (v2_2 != nullptr) {
        v2_2->mCtrlF = v2_2->mCtrlF | 8u;
    }
    cHorizontalList* v3_3 = mpButtonCtrl;
    if (v3_3 != nullptr) {
        v3_3->mCtrlF = v3_3->mCtrlF | 8u;
    }
    if (flow_id == 3) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMessage::updateExit);
        return;
    }
    if (flow_id == 2) {
        mMain.mTextBox.wakeupKeyboard(2);
        return;
    }
    if (flow_id != 1) {
        return;
    }
    if (v0_0 != nullptr) {
        v0_0->mCtrlF = v0_0->mCtrlF & 0xFFFFFFF7u;
    }
    if (v1_1 != nullptr) {
        v1_1->mCtrlF = v1_1->mCtrlF & 0xFFFFFFF7u;
    }
    if (v2_2 != nullptr) {
        v2_2->mCtrlF = v2_2->mCtrlF & 0xFFFFFFF7u;
    }
    if (v3_3 != nullptr) {
        v3_3->mCtrlF = v3_3->mCtrlF & 0xFFFFFFF7u;
    }
    (&mMain.mButton[0])->setFocus(false);
    (&mMain.mButton[1])->setFocus(false);
    mMain.mTextBox.uGUIBase::cReferenceUITextBox::setFocus(false);
    cHorizontalList* v11_0 = mpButtonCtrl;
    if (v11_0 != nullptr) {
        v11_0->mCtrlF = v11_0->mCtrlF | 8u;
    }
    if (mpUDCtrl != nullptr) {
        if (mpUDCtrl->mCurrentPos != 0) {
            s32 v12_1;
            if (v11_0 != nullptr) {
                v11_0->mCtrlF = v11_0->mCtrlF & 0xFFFFFFF7u;
                if (static_cast<unsigned int>(v11_0->getCurrentPos()) <= 1) {
                    v12_1 = v11_0->getCurrentPos();
                    mMain.mButton[static_cast<unsigned int>(v12_1)].setFocus(true);
                }
            } else {
                v12_1 = 0;
                mMain.mButton[static_cast<unsigned int>(v12_1)].setFocus(true);
            }
        } else {
            mMain.mTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
        }
    } else {
        mMain.mTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
    }
}

void uGUICaplinkMessage::updateMove() {
    mMain.mTextBox.uGUIBase::cReferenceUITextBox::update();
    (&mMain.mButton[0])->update();
    (&mMain.mButton[1])->update();
    if (mFlowId != 2) {
        return;
    }
    if (!mMain.mTextBox.isEndKeyboard()) {
        return;
    }
    setFlowId(1u);
}

void uGUICaplinkMessage::updateExit() {
    end();
}

void uGUICaplinkMessage::moveInput() {
    if (mFlowId == 2) {
        mMain.mTextBox.execute();
    } else {
        if (mFlowId == 1) {
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->execute();
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mpUDCtrl != nullptr) {
                mpUDCtrl->execute();
            }
            if (mpButtonCtrl != nullptr) {
                mpButtonCtrl->execute();
            }
        }
    }
}

void uGUICaplinkMessage::moveEvent() {
    switch (getInputEvent()) {
        case INPUTEVENT_DECIDE:
            eventDecide();
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
    }
}

void uGUICaplinkMessage::eventDecide() {
    cVerticalList* t0 = mpUDCtrl;
    if (t0 != nullptr) {
        if (t0->mCurrentPos != 0) {
            cHorizontalList* t1 = mpButtonCtrl;
            if (t1 != nullptr) {
                if (t1->mCurrentPos == 0) {
                    mIsDecide = true;
                }
                mFlowId = 3;
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
                }
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
                }
                t0->mCtrlF = t0->mCtrlF | 8u;
                t1->mCtrlF = t1->mCtrlF | 8u;
            } else {
                mIsDecide = true;
                mFlowId = 3;
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
                }
                if (mpCancelCtrl != nullptr) {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
                }
                t0->mCtrlF = t0->mCtrlF | 8u;
            }
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkMessage::updateExit);
        } else {
            mFlowId = 2;
            if (mpDecideCtrl != nullptr) {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
            }
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
            }
            t0->mCtrlF = t0->mCtrlF | 8u;
            if (mpButtonCtrl != nullptr) {
                mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
            }
            mMain.mTextBox.wakeupKeyboard(2);
        }
    } else {
        mFlowId = 2;
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
        }
        mMain.mTextBox.wakeupKeyboard(2);
    }
}

const MtDTI& uGUICaplinkMessage::getDTI() const {
    return uGUICaplinkMessage::DTI;
}

