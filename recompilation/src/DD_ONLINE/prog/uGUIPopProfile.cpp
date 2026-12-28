// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUIPopProfile.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopProfile::MyDTI uGUIPopProfile::DTI("uGUIPopProfile", &::uGUIsMenuBase::DTI, 5456ul, 0u, 0u);

MtObject* uGUIPopProfile::MyDTI::newInstance() const {
    return new (16u) uGUIPopProfile;
}

uGUIPopProfile::uGUIPopProfile() : uGUIsMenuBase(0u, false), mpGUIRes(nullptr), mIsActiveKeyboard(false) {
    memset(&mData, 0, sizeof(mData));
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIPopProfile"), 0, false);
}

uGUIPopProfile::~uGUIPopProfile() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopProfile::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIPopProfile::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_PROFILE_GUI"), 129u, 1418981403l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_POP_PROFILE_RES_GMD", 0u);
}

__attribute__((weak)) void uGUIPopProfile::setup() {
    DDON_STUB("uGUIPopProfile::setup")
    /* stub */
}

bool uGUIPopProfile::msgEventFunc(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::TRG_CANCEL) {
            setInputEvent(5u);
            return false;
        } else {
            if (msg->reason == nGUIExt::TRG_DECIDE) {
                u32 pos = mControls.getCurrentPos(0u);
                if (pos == 5) {
                    setInputEvent(4u);
                    return false;
                } else {
                    if (pos == 3) {
                        s32 t0 = mControls.getCurrentPos(1u);
                        if (t0 == 1) {
                            if (!sMenu::getInstance()->mMatchingProfile.mProfile.mInviteWait) {
                                return false;
                            } else {
                                return true;
                            }
                        } else {
                            if (t0 == 0) {
                                if (!sMenu::getInstance()->mMatchingProfile.getProfileInviteWait()) {
                                    return true;
                                }
                            }
                            return false;
                        }
                    } else {
                        return true;
                    }
                }
            } else {
                return true;
            }
        }
    } else {
        return true;
    }
}

u32 uGUIPopProfile::evCtrlMouseClick(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        switch (pMsg->mouse_hit_id) {
            case 0:
            {
                mRefTextbox.closeKeyboard(true);
                if (mInputEventId == 0) {
                    setInputEvent(66u);
                    return 1;
                } else {
                    return 1;
                }
                break;
            }
            case 1:
            {
                mRefTextbox.closeKeyboard(true);
                if (mInputEventId == 0) {
                    setInputEvent(66u);
                    return 1;
                } else {
                    return 1;
                }
                break;
            }
            case 2:
            {
                mRefTextbox.closeKeyboard(true);
                if (mInputEventId == 0) {
                    setInputEvent(66u);
                    return 1;
                } else {
                    return 1;
                }
                break;
            }
            case 3:
            {
                mControls.setCurrentPos(1u, pMsg->click_vol);
                mRefTextbox.closeKeyboard(true);
                mControls.getCurrentPos(1u);
                if (mInputEventId == 0) {
                    setInputEvent(66u);
                    return 1;
                } else {
                    return 1;
                }
                break;
            }
            case 5:
            {
                mControls.setCurrentPos(1u, pMsg->click_vol);
                mRefTextbox.closeKeyboard(true);
                if (pMsg->click_vol != 0) {
                    setInputEvent(5u);
                    if (mInputEventId == 0) {
                        setInputEvent(66u);
                        return 1;
                    } else {
                        return 1;
                    }
                } else {
                    setInputEvent(4u);
                    if (mInputEventId == 0) {
                        setInputEvent(66u);
                        return 1;
                    } else {
                        return 1;
                    }
                }
                break;
            }
            default:
            {
                if (mInputEventId == 0) {
                    setInputEvent(66u);
                    return 1;
                } else {
                    return 1;
                }
                break;
            }
        }
    } else {
        return 0;
    }
}

void uGUIPopProfile::updateCursor() {
    for (u32 idx = 0; idx < mRefrenceUIArray.length(); idx++) {
        mRefrenceUIArray[idx]->setFocus(false);
    }
    mRefTextbox.setFocus(false);
    switch (mControls.getCurrentPos(MGR_ID_V)) {
    case ITEM_JOB:
        mPulldownArray[PULLDOWN_JOB]->mPulldown.setFocus(true);
        break;
    case ITEM_MAIN_PURPOSE:
        mPulldownArray[PULLDOWN_MAIN_PURPOSE]->mPulldown.setFocus(true);
        break;
    case ITEM_PLAYSTYLE:
        mPulldownArray[PULLDOWN_PLAYSTYLE]->mPulldown.setFocus(true);
        break;
    case ITEM_COMMENT:
        mRefTextbox.setFocus(true);
        break;
    case ITEM_WAIT:
        mRefRadioButtons[mControls.getCurrentPos(MGR_ID_H)].setFocus(true);
        mRefRadioButtons[0].setSelect(0, sMenu::getInstance()->mMatchingProfile.mProfile.mInviteWait);
        mRefRadioButtons[1].setSelect(0, !sMenu::getInstance()->mMatchingProfile.mProfile.mInviteWait);
        break;
    case ITEM_SELECT:
        mRefButtons[mControls.getCurrentPos(MGR_ID_H)].setFocus(true);
        break;
    default:
        break;
    }
}

void uGUIPopProfile::updateDispWait() {
    if (sMenu::getInstance()->mMatchingProfile.mMenuRno[0] != 2) {
        return;
    }
    updateInit();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopProfile::updateInit);
}

void uGUIPopProfile::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopProfile::moveInput() {
    if (!cmpCurrentFunc(&uGUIPopProfile::updateWait)) {
        return;
    }
    bool ispulldownmove = false;
    for (u32 idx = 0; idx < mPulldownArray.length(); idx++) {
        mPulldownArray[idx]->mPulldown.execute();
        if (mPulldownArray[idx]->mPulldown.isWakeup()) {
            ispulldownmove = true;
        }
    }
    if (ispulldownmove) {
        return;
    }
    mRefTextbox.execute();
    if (mIsActiveKeyboard) {
        return;
    }
    mControls.moveInput();
}

void uGUIPopProfile::updateWait() {
    if (mPulldownArray.length() >= PULLDOWN_MAX) {
        sMenu::getInstance()->getMenuMatchingProfile()->getProfile().mEntryJob = sMenu::getInstance()->getMenuMatchingProfile()->getEntryJobList(mPulldownArray[PULLDOWN_JOB]->mPulldown.getIdx());
        sMenu::getInstance()->getMenuMatchingProfile()->getProfile().mPlayPurposeMain = cMenuMatchingProfile::getPurposeMainList(mPulldownArray[PULLDOWN_MAIN_PURPOSE]->mPulldown.getIdx());
        sMenu::getInstance()->getMenuMatchingProfile()->getProfile().mPlayStyle = cMenuMatchingProfile::getPlayStyleList(mPulldownArray[PULLDOWN_PLAYSTYLE]->mPulldown.getIdx());
    }
    if (mIsActiveKeyboard && mRefTextbox.isEndKeyboard()) {
        mRefTextbox.closeKeyboard(true);
        snprintf(sMenu::getInstance()->getMenuMatchingProfile()->getProfile().mComment, sizeof(cCharacterData::stMatchProfile::mComment), "%s", mRefTextbox.getMessage());
        mIsActiveKeyboard = false;
    }
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
}

void uGUIPopProfile::moveEvent() {
    if (mPulldownArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (static_cast<cPulldown*>(mPulldownArray.getBuffer()[static_cast<int>(i0_3)])->mPulldown.moveEvent()) {
                return;
            } else {
                if ((i0_3 + 1u) < mPulldownArray.mLength) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (static_cast<int>(getInputEvent()) <= 17) {
            if (getInputEvent() != 4) {
                if (getInputEvent() == 5) {
                    updateCursor();
                    s32 t1 = mControls.getCurrentPos(0u);
                    if (t1 != 3) {
                        if (t1 == 5) {
                            mControls.enablePadControls(1u);
                        } else {
                            mControls.disablePadControls(1u);
                        }
                    } else {
                        mControls.enablePadControls(1u);
                    }
                }
            } else {
                updateCursor();
                s32 t0 = mControls.getCurrentPos(0u);
                if (t0 != 3) {
                    if (t0 == 5) {
                        mControls.enablePadControls(1u);
                    } else {
                        mControls.disablePadControls(1u);
                    }
                } else {
                    mControls.enablePadControls(1u);
                }
                updateDecide();
            }
        } else {
            if (getInputEvent() != 18) {
                if (getInputEvent() == 20) {
                    updateCursor();
                    s32 t1 = mControls.getCurrentPos(0u);
                    if (t1 != 3) {
                        if (t1 == 5) {
                            mControls.enablePadControls(1u);
                        } else {
                            mControls.disablePadControls(1u);
                        }
                    } else {
                        mControls.enablePadControls(1u);
                    }
                } else {
                    if (getInputEvent() == 21) {
                        updateCursor();
                    }
                }
            } else {
                updateDecide();
            }
        }
    } else {
        if (getInputEvent() == 66) {
            updateCursor();
            s32 t0 = mControls.getCurrentPos(0u);
            if (t0 != 3) {
                if (t0 == 5) {
                    mControls.enablePadControls(1u);
                } else {
                    mControls.disablePadControls(1u);
                }
            } else {
                mControls.enablePadControls(1u);
            }
            updateDecide();
        }
    }
}

void uGUIPopProfile::updateDecide() {
    u32 pos = mControls.getCurrentPos(MGR_ID_V);
    switch (pos) {
    case ITEM_JOB:
    case ITEM_MAIN_PURPOSE:
    case ITEM_PLAYSTYLE:
        for (u32 idx = 0; idx < mPulldownArray.size(); idx++) {
            mPulldownArray[idx]->mInst.setRefPriority(0);
        }
        mPulldownArray[pos]->mPulldown.wakeup();
        mPulldownArray[pos]->mInst.setRefPriority(1);
        break;
    case ITEM_COMMENT:
        if (mRefTextbox.wakeupKeyboard()) {
            mIsActiveKeyboard = true;
        }
        break;
    case ITEM_WAIT:
        switch (mControls.getCurrentPos(MGR_ID_H)) {
        case 0:
            sMenu::getInstance()->getMenuMatchingProfile()->setProfileInviteWait(true);
            updateCursor();
            break;
        case 1:
            sMenu::getInstance()->getMenuMatchingProfile()->setProfileInviteWait(false);
            updateCursor();
            break;
        }
        break;
    }
}

void uGUIPopProfile::updateInit() {
    for (u32 i = 0; i < mPulldownArray.length(); i++) {
        cPulldown* p = mPulldownArray[i];
        u32 num = 1;
        switch (i) {
        case 0:
            num = sMenu::getInstance()->getMenuMatchingProfile()->getSettingMenuNum(cMenuMatchingProfile::MATCHING_PROFILE_JOB);
            break;
        case 1:
            num = sMenu::getInstance()->getMenuMatchingProfile()->getSettingMenuNum(cMenuMatchingProfile::MATCHING_PROFILE_MAIN);
            break;
        case 2:
            num = sMenu::getInstance()->getMenuMatchingProfile()->getSettingMenuNum(cMenuMatchingProfile::MATCHING_PROFILE_PLAYSTYLE);
            break;
        }
        if (num == 0) {
            num = 1;
        }
        u32 visibleNum = num;
        if (visibleNum > 7) {
            visibleNum = 7;
        }
        p->mPulldown.deleteMsgList();
        p->mPulldown.setVisibleSize(visibleNum);
        if (i == 0) {
            for (u32 j = 0; j < num; j++) {
                p->mPulldown.addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(sMenu::getInstance()->getMenuMatchingProfile()->getEntryJobList(j)), true);
            }
            p->mPulldown.setIdx(sMenu::getInstance()->getMenuMatchingProfile()->getCursorPosFromParam(cMenuMatchingProfile::MATCHING_PROFILE_JOB));
        } else if (i == 1) {
            for (u32 j = 0; j < num; j++) {
                p->mPulldown.addMessage(cGUIUtility::getPlayPurposeMainStr(this, cMenuMatchingProfile::getPurposeMainList(j)), true);
            }
            p->mPulldown.setIdx(sMenu::getInstance()->getMenuMatchingProfile()->getCursorPosFromParam(cMenuMatchingProfile::MATCHING_PROFILE_MAIN));
        } else if (i == 2) {
            for (u32 j = 0; j < num; j++) {
                p->mPulldown.addMessage(cGUIUtility::getPlayStyleStr(this, cMenuMatchingProfile::getPlayStyleList(j)), true);
            }
            p->mPulldown.setIdx(sMenu::getInstance()->getMenuMatchingProfile()->getCursorPosFromParam(cMenuMatchingProfile::MATCHING_PROFILE_PLAYSTYLE));
        }
    }
    setNextFunc(&uGUIPopProfile::updateWait);
}

s32 uGUIPopProfile::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIPopProfile::getSMenuCursorY() {
    const s32 idxV = mControls.getCurrentPos(0);
    s32 ret = idxV;
    switch (idxV) {
    case 0:
        ret = 7;
        break;
    case 1:
        ret = 0;
        break;
    case 2:
        ret = 2;
        break;
    case 3:
        ret = 4;
        break;
    case 4:
        ret = 3;
        break;
    case 5:
        ret = (mControls.getCurrentPos(1) == 0) ? 5 : 6;
        break;
    default:
        break;
    }
    return ret;
}

const MtDTI& uGUIPopProfile::getDTI() const {
    return uGUIPopProfile::DTI;
}

