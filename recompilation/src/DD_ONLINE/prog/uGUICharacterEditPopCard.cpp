// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUICharacterEditPopCard.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "cControl.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "uGUIBase.h"
#include "uGUIKeyConfig.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

// Type aliases from DWARF
using u8 = unsigned char;

static const u8 ShareRanges[5] = {
    1,
    2,
    3,
    4,
    5,
};

inline uGUICharacterEditPopCard::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacterEditPopCard::MyDTI uGUICharacterEditPopCard::DTI("uGUICharacterEditPopCard", &::uGUIsMenuBase::DTI, 4784ul, 0u, 0u);

MtObject* uGUICharacterEditPopCard::MyDTI::newInstance() const {
    return new (16u) uGUICharacterEditPopCard;
}

void* uGUICharacterEditPopCard::operator new(size_t sz, u32 align) {
    return uGUICharacterEditPopCard::getAllocator()->memAlloc(sz, align, uGUICharacterEditPopCard::DTI.getID());
}

uGUICharacterEditPopCard::uGUICharacterEditPopCard() : uGUIsMenuBase(0u, false) {
    mpGUIRes = nullptr;
    mpCtrlH = nullptr;
    mpCtrlV = nullptr;
    mProc = PR_DEFAULT;
    mUnitType = TYPE_PLAYER;
    mBaseF = mBaseF | 1088u;
    mEndType = 1;
    mBasePointerPrio = 9;
    mPointerPrioRange = 1;
    setArcTag(rArchiveListArray::convTagId("uGUICharacterEditPopCard"), 0u, false);
}

uGUICharacterEditPopCard::~uGUICharacterEditPopCard() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setSCMModeEdit(0);
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUICharacterEditPopCard::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_EDIT_GUI"), 129u, 1418975633l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_JOB_GMD", 0u);
}

void uGUICharacterEditPopCard::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12), true);
    setPlay(true);
    const u32 title_msg_id = mUnitType == TYPE_PLAYER ? 10 : 11;
    setObjectMessageFromId  (239, 22, getGMDMsg(title_msg_id, 0), 0, false);
    mRefPulldown.setup(this, 244, 248, 246, 252, 247, 245, 251, 254, 253, 0.0f, 5);
    const nNet::PAWN_SHARE_RANGE init_share_range = sMenu::getInstance()->mPawnShareRange.isMove() ? sMenu::getInstance()->mPawnShareRange.mRange : nNet::PAWN_SHARE_RANGE_ANYONE;
    for (u32 i = 0; i < 5; i++) {
        const u8 share_range = ShareRanges[i];
        const MT_CTSTR share_range_str = cGUIUtility::getPawnShareRangeStr(this, share_range);
        mRefPulldown.addMessage(share_range_str, true);
        if (share_range == init_share_range) {
            mRefPulldown.setIdx(i);
        }
    }
    mRefButtons[0].setup(this, getInstance(240, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3), -1.0f);
    mRefButtons[1].setup(this, getInstance(255, false), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4), -1.0f);
    mpCtrlV = createControl<cVerticalList>(2, nullptr, 1);
    if (mpCtrlV != nullptr) {
        mpCtrlV->setMessageEvent(&uGUIBase::evCtrlDummy, nGUIExt::TRG_UP, nullptr);
        mpCtrlV->setMessageEvent(&uGUIBase::evCtrlDummy, nGUIExt::TRG_DOWN, nullptr);
        mpCtrlV->setMessageEvent(&uGUICharacterEditPopCard::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpCtrlV->setMessageEvent(&uGUICharacterEditPopCard::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCtrlV->setMessageEvent(&uGUICharacterEditPopCard::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
        mpCtrlV->setUsePresetSE(true);
        mpCtrlV->setFocus(true);
        mpCtrlV->setTrgLoop(true);
        mRefPulldown.addMouseTouchList(mpCtrlV, 0, -1, true);
        mRefButtons[0].addMouseTouchList(mpCtrlV, 1, -1, true);
        mRefButtons[1].addMouseTouchList(mpCtrlV, 2, -1, true);
    }
    mpCtrlH = createControl<cHorizontalList>(2, nullptr, 1);
    if (mpCtrlH != nullptr) {
        mpCtrlH->setMessageEvent(&uGUIBase::evCtrlDummy, nGUIExt::TRG_LEFT, nullptr);
        mpCtrlH->setMessageEvent(&uGUIBase::evCtrlDummy, nGUIExt::TRG_RIGHT, nullptr);
        mpCtrlH->setUsePresetSE(true);
        mpCtrlH->setFocus(false);
        mpCtrlH->setTrgLoop(true);
        mpCtrlH->setCurrentPos(0, false);
    }
    setNextFunc(&uGUICharacterEditPopCard::updateInit);
}

u32 uGUICharacterEditPopCard::evCtrlDecide(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        if (mpCtrlV->getCurrentPos() == 1) {
            if (mpCtrlH != nullptr) {
                if (mpCtrlH->mCurrentPos != 0) {
                    if (sMenu::getInstance()->mPawnManager.isMove()) {
                        setInputEvent(5u);
                    } else {
                        setInputEvent(67u);
                    }
                } else {
                    if (sMenu::getInstance()->mPawnManager.isMove()) {
                        setInputEvent(4u);
                    } else {
                        setInputEvent(66u);
                    }
                }
            } else {
                if (sMenu::getInstance()->mPawnManager.isMove()) {
                    setInputEvent(4u);
                } else {
                    setInputEvent(66u);
                }
            }
        } else {
            if (mpCtrlV->getCurrentPos() == 0) {
                setInputEvent(66u);
            }
        }
    } else {
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUICharacterEditPopCard::evCtrlCancel(cControl::Message* msg) {
    if (sMenu::getInstance()->mPawnManager.isMove()) {
        setInputEvent(5u);
    } else {
        setInputEvent(67u);
    }
    return 0;
}

u32 uGUICharacterEditPopCard::evCtrlMouseClick(cControl::Message* msg) {
    if (msg->mouse_hit_id != 2) {
        if (msg->mouse_hit_id == 1) {
            if (sMenu::getInstance()->mPawnManager.isMove()) {
                setInputEvent(4u);
            } else {
                setInputEvent(69u);
            }
        } else {
            if (msg->mouse_hit_id == 0) {
                setInputEvent(68u);
            }
        }
    } else {
        if (sMenu::getInstance()->mPawnManager.isMove()) {
            setInputEvent(5u);
        } else {
            setInputEvent(70u);
        }
    }
    return 0;
}

void uGUICharacterEditPopCard::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICharacterEditPopCard::move() {
    this->uGUIsMenuBase::move();
    mRefPulldown.uGUIBase::cReferenceUIPullDown::update();
}

void uGUICharacterEditPopCard::updatePtr() {
}

nNet::PAWN_SHARE_RANGE uGUICharacterEditPopCard::getShareRange() const {
    if (mRefPulldown.mCursorIdx > -1) {
        if (static_cast<unsigned int>(mRefPulldown.mCursorIdx) <= 4) {
            return static_cast<nNet::PAWN_SHARE_RANGE>(ShareRanges[mRefPulldown.mCursorIdx]);
        }
    }
    return nNet::PAWN_SHARE_RANGE_ANYONE;
}

void uGUICharacterEditPopCard::updateInit() {
    if (sMenu::getInstance()->mPawnManager.isMove()) {
        mEndType = 1;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateWait);
}

void uGUICharacterEditPopCard::updateWait() {
    setAllFocusOffForReferenceUI();
    if (mProc == static_cast<PR>(1)) {
        mRefPulldown.setFocus(true);
        if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            mProc = static_cast<PR>(0);
        }
    } else if (mProc == static_cast<PR>(0)) {
        const s32 vpos = mpCtrlV != nullptr ? mpCtrlV->mCurrentPos : 0;
        if (vpos == 1) {
            s32 button_id = 0;
            if (mpCtrlH != nullptr) {
                mpCtrlH->setFocus(true);
                if (mpCtrlH != nullptr) {
                    button_id = mpCtrlH->mCurrentPos;
                }
            }
            uGUIBase::cReferenceUIBase* t0 = &mRefButtons[0];
            t0->setFocus(button_id == 0);
            uGUIBase::cReferenceUIBase* t1 = &mRefButtons[1];
            t1->setFocus(button_id == 1);
        } else if (vpos == 0) {
            mRefPulldown.setFocus(true);
            if (mpCtrlH != nullptr) {
                mpCtrlH->setFocus(false);
            }
        }
    }
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
}

void uGUICharacterEditPopCard::updateExit() {
    end();
}

void uGUICharacterEditPopCard::moveInput() {
    mRefPulldown.execute();
    if (mProc != PR_DEFAULT) {
        return;
    }
    if (mpCtrlV != nullptr) {
        mpCtrlV->execute();
    }
    if (mpCtrlH == nullptr) {
        return;
    }
    mpCtrlH->execute();
}

void uGUICharacterEditPopCard::moveEvent() {
    if (mRefPulldown.moveEvent()) {
        return;
    }
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() != 4) {
            if (getInputEvent() == 5) {
                mExitType = EXIT_TYPE_CANCEL;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateExit);
            }
        } else {
            if (mpCtrlV != nullptr) {
                if (mpCtrlV->getCurrentPos() != 1) {
                    if (mpCtrlV->getCurrentPos() == 0) {
                        mProc = PR_PULLDOWN;
                        if (!mRefPulldown.mIsForbid) {
                            if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                                mRefPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
                            }
                        }
                    }
                } else {
                    mExitType = EXIT_TYPE_OK;
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateExit);
                }
            } else {
                mProc = PR_PULLDOWN;
                if (!mRefPulldown.mIsForbid) {
                    if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                        mRefPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
                    }
                }
            }
        }
    } else {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                if (mpCtrlV != nullptr) {
                    if (mpCtrlV->getCurrentPos() != 1) {
                        if (mpCtrlV->getCurrentPos() == 0) {
                            mProc = PR_PULLDOWN;
                            if (!mRefPulldown.mIsForbid) {
                                if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                                    mRefPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
                                }
                            }
                        }
                    } else {
                        mExitType = EXIT_TYPE_OK;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateExit);
                    }
                } else {
                    mProc = PR_PULLDOWN;
                    if (!mRefPulldown.mIsForbid) {
                        if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                            mRefPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
                        }
                    }
                }
                break;
            }
            case 1:
            {
                mExitType = EXIT_TYPE_CANCEL;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateExit);
                break;
            }
            case 2:
            {
                mProc = PR_PULLDOWN;
                if (!mRefPulldown.mIsForbid) {
                    if (mRefPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                        mRefPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
                    }
                }
                break;
            }
            case 3:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                mExitType = EXIT_TYPE_OK;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateExit);
                break;
            }
            case 4:
            {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
                mExitType = EXIT_TYPE_CANCEL;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacterEditPopCard::updateExit);
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

s32 uGUICharacterEditPopCard::getSMenuCursorY() {
    static const s32 menu_cursor_values[5] = {
        0,
        1,
        2,
        3,
        4,
    };
    s32 ret = uGUIBase::DISABLE_IDX;
    sMenu* t0 = sMenu::getInstance();
    if (t0->mPawnManager.isMove()) {
        if (mRefPulldown.mCursorIdx > -1) {
            if (static_cast<unsigned int>(mRefPulldown.mCursorIdx) <= 4) {
                return menu_cursor_values[mRefPulldown.mCursorIdx];
            }
        }
    }
    return ret;
}

const MtDTI& uGUICharacterEditPopCard::getDTI() const {
    return uGUICharacterEditPopCard::DTI;
}

