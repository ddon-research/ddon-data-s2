// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUISaveListComment.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterEdit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUISaveListComment::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISaveListComment::MyDTI uGUISaveListComment::DTI("uGUISaveListComment", &::uGUIBase::DTI, 3456ul, 0u, 0u);

MtObject* uGUISaveListComment::MyDTI::newInstance() const {
    return new (16u) uGUISaveListComment;
}

void* uGUISaveListComment::operator new(size_t sz, u32 align) {
    return uGUISaveListComment::getAllocator()->memAlloc(sz, align, uGUISaveListComment::DTI.getID());
}

uGUISaveListComment::uGUISaveListComment() : uGUIBase(1u, false), mpInstNull(nullptr), mpInstMsgTxt(nullptr), mpMsgTxtMsgJpn(nullptr), mpMsgTxtMsgTxt000(nullptr), mpMsgTxtMsgTxt01(nullptr), mpMsgTxtMsgTxt02(nullptr), mpMsgTxtMsgTxt03(nullptr), mpMsgTxtMsgTxt04(nullptr), mpMsgTxtMsgTxt07(nullptr), mUpdateFlowNo(static_cast<uGUISaveListComment::UPDATE_FLOW>(0)), mpGUIRes(nullptr), mpGMDRes(nullptr), mpGUISystemMsg(nullptr), mSaveLoadMode(static_cast<nCharacterEdit::SAVE_LOAD_MODE>(0)) {
    mIsEnd = false;
    mExitType = static_cast<uGUISaveListComment::EXIT_TYPE>(0);
    mpCtrlRefButton = nullptr;
    mpCtrlV = nullptr;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUISaveListComment"), 0u, false);
    mSaveDataType = static_cast<SAVEDATA_TYPE>(1);
}

uGUISaveListComment::~uGUISaveListComment() {
}

void uGUISaveListComment::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->kill();
    mpGUISystemMsg = nullptr;
}

void uGUISaveListComment::updatePtr() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

bool uGUISaveListComment::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SAVE01_GUI"), 129u, 1421658471l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CHARACTER_EDIT_DIALOG_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUISaveListComment::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setWindowActive(true);
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(0u), true);
    setPlay(true);
    setFlowAndInit(1u, false);
    setUpInstObj();
    setUpCtrl();
    mUpdateFlowNo = UPDATE_INIT;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateInit);
    mRoutine = 0;
}

void uGUISaveListComment::setUpInstObj() {
    getCastInstance(mpInstNull, 321);
    getCastInstance(mpInstMsgTxt, 572);
    getCastObjectMessage(mpMsgTxtMsgJpn, mpInstMsgTxt, 8, getSaveListMsg(17));
    getCastObjectMessage(mpMsgTxtMsgTxt01, mpInstMsgTxt, 15, getCommonMsg(88));
    getCastObjectMessage(mpMsgTxtMsgTxt03, mpInstMsgTxt, 17, getCommonMsg(89));
    getCastObjectMessage(mpMsgTxtMsgTxt02, mpInstMsgTxt, 16, "");
    if (mpMsgTxtMsgTxt02) {
        mpMsgTxtMsgTxt02->setAnalyzeTag(false);
        setObjectMessage(mpMsgTxtMsgTxt02, mSaveDataHeader.playerName, 0, false);
    }
    getCastObjectMessage(mpMsgTxtMsgTxt04, mpInstMsgTxt, 18, mSaveDataHeader.bodyType == 0 ? getSaveListMsg(52) : getSaveListMsg(51));
    getCastObjectMessage(mpMsgTxtMsgTxt07, mpInstMsgTxt, 21, getCommonMsg(90));
    s32 textboxX = getVariableInitParamS32FromId(29);
    s32 textboxY = getVariableInitParamS32FromId(30);
    mRefTextBox.setup(this, getInstance(577, false), MtFloat2(textboxX, textboxY), "", 22, true);
    mRefButton.setup(this, getInstance(578, false), getSaveListMsg(9), -1.0f);
    mRefCloseBtn.setup(this, getInstance(686, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUISaveListComment::evCtrlCancel));
}

void uGUISaveListComment::setUpCtrl() {
    deleteControl(mpCtrlV);
    mpCtrlV = createControl<uGUIBase::cVerticalList>(2, nullptr, 2);
    if (mpCtrlV != nullptr) {
        mpCtrlV->setMessageEvent<uGUISaveListComment>(&uGUISaveListComment::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrlV->setMessageEvent<uGUISaveListComment>(&uGUISaveListComment::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrlV->setMessageEvent<uGUISaveListComment>(&uGUISaveListComment::evCtrlMoveV, nGUIExt::TRG_UP, nullptr);
        mpCtrlV->setMessageEvent<uGUISaveListComment>(&uGUISaveListComment::evCtrlMoveV, nGUIExt::TRG_DOWN, nullptr);
        mpCtrlV->setUsePresetSE(true);
        mpCtrlV->setTrgLoop(true);
        mpCtrlV->setCurrentPos(0, false);
        mpCtrlV->setFocus(true);
        mpCtrlV->setMessageEvent<uGUISaveListComment>(&uGUISaveListComment::evCtrlMouseClickText, nGUIExt::MOUSE_LCLICK, nullptr);
        mRefTextBox.addMouseTouchList(mpCtrlV, 0, -1, true);
    }
    mpCtrlRefButton = createControl<cControl>(1, nullptr, 1);
    if (mpCtrlRefButton != nullptr) {
        mpCtrlRefButton->setMessageEvent<uGUISaveListComment>(&uGUISaveListComment::evCtrlMouseClickDecide, nGUIExt::MOUSE_LCLICK, nullptr);
        mpCtrlRefButton->setUsePresetSE(true);
        mpCtrlRefButton->setTrgLoop(true);
        mpCtrlRefButton->setCurrentPos(0, false);
        mpCtrlRefButton->setFocus(true);
        mRefButton.addMouseTouchList(mpCtrlRefButton, 1, -1, true);
    }
}

void uGUISaveListComment::move() {
    this->uGUIBase::move();
}

void uGUISaveListComment::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

void uGUISaveListComment::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (mUpdateFlowNo == UPDATE_CANCEL_DIALOG) {
        return;
    }
    if (mpCtrlV != nullptr) {
        mpCtrlV->execute();
    }
    mRefTextBox.execute();
    if (mUpdateFlowNo != UPDATE_WAIT) {
        return;
    }
    mRefCloseBtn.execute();
    if (mpCtrlRefButton == nullptr) {
        return;
    }
    mpCtrlRefButton->execute();
}

void uGUISaveListComment::moveEvent() {
    if (getInputEvent() != 68) {
        if (getInputEvent() == 67) {
            if (mpCtrlV != nullptr) {
                mpCtrlV->setCurrentPos(0, false);
            }
            mRefTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
            (&mRefButton)->setFocus(false);
            mUpdateFlowNo = UPDATE_INPUT_COMMENT;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateInputComment);
            mRoutine = 0;
        } else {
            if (getInputEvent() == 66) {
                mUpdateFlowNo = UPDATE_CANCEL_DIALOG;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateCnacelDialog);
                mRoutine = 0;
            }
        }
    } else {
        if (mpCtrlV != nullptr) {
            mpCtrlV->setCurrentPos(1, false);
        }
        mRefTextBox.uGUIBase::cReferenceUITextBox::setFocus(false);
        (&mRefButton)->setFocus(true);
        mExitType = EXIT_TYPE_SUCCESS;
        mUpdateFlowNo = UPDATE_EXIT;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateExit);
        mRoutine = 0;
    }
}

u32 uGUISaveListComment::evCtrlCancel(cControl::Message* msg) {
    if (mUpdateFlowNo == UPDATE_WAIT) {
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUISaveListComment::evCtrlDecide(cControl::Message* msg) {
    const s32 vPos = getSelectPos();
    if (mUpdateFlowNo == 2) {
        if (vPos == 1) {
            setInputEvent(68);
        } else if (vPos == 0) {
            setInputEvent(67);
        }
    }
    return 0;
}

u32 uGUISaveListComment::evCtrlMouseClickText(cControl::Message* msg) {
    if (mUpdateFlowNo == UPDATE_WAIT) {
        setInputEvent(67u);
    }
    return 0;
}

u32 uGUISaveListComment::evCtrlMouseClickDecide(cControl::Message* msg) {
    if (mUpdateFlowNo == UPDATE_WAIT) {
        setInputEvent(68u);
    }
    return 0;
}

u32 uGUISaveListComment::evCtrlMoveV(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

void uGUISaveListComment::updateInit() {
    mUpdateFlowNo = UPDATE_WAIT;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateWait);
    mRoutine = 0;
}

void uGUISaveListComment::updateWait() {
    cVerticalList* t0 = mpCtrlV;
    if (t0 != nullptr) {
        s32 vPos = t0->getCurrentPos();
        if (vPos == 0) {
            mRefTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
            unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2768);
            unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2768)) + 120);
            (&mRefButton)->setFocus(false);
            mRefTextBox.uGUIBase::cReferenceUITextBox::update();
            UPDATE_FLOW t9 = mUpdateFlowNo;
            if (t9 == UPDATE_WAIT) {
                (&mRefButton)->update();
                mRefCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
            }
        } else {
            if (vPos == 1) {
                mRefTextBox.uGUIBase::cReferenceUITextBox::setFocus(false);
                unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2768);
                unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2768)) + 120);
                (&mRefButton)->setFocus(true);
                mRefTextBox.uGUIBase::cReferenceUITextBox::update();
                UPDATE_FLOW t9 = mUpdateFlowNo;
                if (t9 == UPDATE_WAIT) {
                    (&mRefButton)->update();
                    mRefCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                }
            } else {
                mRefTextBox.uGUIBase::cReferenceUITextBox::update();
                UPDATE_FLOW t9 = mUpdateFlowNo;
                if (t9 == UPDATE_WAIT) {
                    (&mRefButton)->update();
                    mRefCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
                }
            }
        }
    } else {
        mRefTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
        unsigned long t2 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2768);
        unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 2768)) + 120);
        (&mRefButton)->setFocus(false);
        mRefTextBox.uGUIBase::cReferenceUITextBox::update();
        UPDATE_FLOW t9 = mUpdateFlowNo;
        if (t9 == UPDATE_WAIT) {
            (&mRefButton)->update();
            mRefCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
        }
    }
}

void uGUISaveListComment::updateCnacelDialog() {
    if (mRoutine == 1) {
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                s32 pos = mpGUISystemMsg->getChoicePos(-1);
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                }
                if (pos == 1) {
                    mUpdateFlowNo = UPDATE_WAIT;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateWait);
                    mRoutine = 0;
                } else {
                    if (pos == 0) {
                        mExitType = EXIT_TYPE_CANCEL;
                        mUpdateFlowNo = UPDATE_EXIT;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateExit);
                        mRoutine = 0;
                    }
                }
            }
        }
    } else {
        if (mRoutine == 0) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            if (mpGMDRes != nullptr) {
                MT_CTSTR t0 = mpGMDRes->getMessage(49u);
                if (mpGMDRes != nullptr) {
                    MT_CTSTR t1 = mpGMDRes->getMessage(0u);
                    if (mpGMDRes != nullptr) {
                        mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, mpGMDRes->getMessage(1u), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    } else {
                        mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, t1, "", static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                    }
                } else {
                    mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 1, "", "", static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                }
            } else {
                mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, "", 1, "", "", static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
            }
            mRoutine = mRoutine + 1u;
        }
    }
}

void uGUISaveListComment::updateInputComment() {
    if (mRoutine == 0) {
        mRefTextBox.uGUIBase::cReferenceUITextBox::setFocus(true);
        mRefTextBox.wakeupKeyboard(2, &mSaveDataHeader.comment[0]);
        mRoutine = mRoutine + 1u;
    } else {
        if (mRoutine == 1) {
            if (mRefTextBox.isEndKeyboard()) {
                snprintf(&mSaveDataHeader.comment[0], 128ul, "%s", mRefTextBox.mMsg.ptr());
                mRefTextBox.closeKeyboard(true);
                mUpdateFlowNo = UPDATE_WAIT;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUISaveListComment::updateWait);
                mRoutine = 0;
            }
        }
    }
    mRefTextBox.uGUIBase::cReferenceUITextBox::update();
}

void uGUISaveListComment::updateExit() {
    mIsEnd = true;
}

void uGUISaveListComment::setUseHeader(const cStorageDataBase::UserHeader& header) {
    static_cast<sSavedataExt*>(sSavedata::getInstance())->copySaveHeader(mSaveDataHeader, header);
}

const MtDTI& uGUISaveListComment::getDTI() const {
    return uGUISaveListComment::DTI;
}

