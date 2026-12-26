// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopPartyList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/QuickParty.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPopPartyList::getDTI() const {
    return uGUIPopPartyList::DTI;
}

void* uGUIPopPartyList::operator new(size_t sz, u32 align) {
    return uGUIPopPartyList::getAllocator()->memAlloc(sz, align, uGUIPopPartyList::DTI.getID());
}

uGUIPopPartyList::uGUIPopPartyList(uGUIPopPartyList::PR proc) : uGUIBase(1u, false) {
    mpButtonCtrl = nullptr;
    mpGUIRes = nullptr;
    mProc = (static_cast<u32>(proc) < PR_NUM) ? proc : PR_PLAYER_SEARCH;
    memset(&mData, 0, sizeof(mData));
    mJobArray.setAutoDelete(true);
    mSettingDummy.setDefaultData();
    for (u32 i = 0; i < PPL_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(8u, 1u);
    setArcTag(rArchiveListArray::convTagId("uGUIPopPartyList"), 0u, false);
}

__attribute__((noinline)) uGUIPopPartyList::~uGUIPopPartyList() {
    DDON_STUB("uGUIPopPartyList::~uGUIPopPartyList")
    /* stub */
}

bool uGUIPopPartyList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_PARTYLIST_GUI"), 129u, 1463726175l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_POP_PARTY_LIST_RES_GMD", 0u);
}

__attribute__((weak)) void uGUIPopPartyList::setup() {
    DDON_STUB("uGUIPopPartyList::setup")
    /* stub */
}

void uGUIPopPartyList::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopPartyList::move() {
    this->uGUIBase::move();
}

s32 uGUIPopPartyList::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIPopPartyList::getSMenuCursorY() {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    const s32 pos_button = mControlMgr.getCurrentPos(2u);
    if (static_cast<unsigned int>(mProc - 1) <= 2) {
        switch (static_cast<unsigned int>(pos_v)) {
            case 0:
            {
                return (sMenu::mpInstance)->mQuickMatch.cMenuBase::getMenuId(1);
            }
            case 1:
            {
                return (sMenu::mpInstance)->mQuickMatch.cMenuBase::getMenuId(2);
            }
            case 2:
            {
                return (sMenu::mpInstance)->mQuickMatch.cMenuBase::getMenuId(3);
            }
            case 3:
            {
                return (sMenu::mpInstance)->mQuickMatch.cMenuBase::getMenuId(static_cast<s32>(static_cast<unsigned long>(pos_button != 0) | 4));
            }
            default:
            {
                return (sMenu::mpInstance)->mQuickMatch.cMenuBase::getMenuId(0);
            }
        }
    } else {
        if (mProc == PR_PLAYER_SEARCH) {
            switch (static_cast<unsigned int>(pos_v)) {
                case 0:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(7);
                }
                case 1:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(9);
                }
                case 2:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(1);
                }
                case 3:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(1);
                }
                case 4:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(2);
                }
                case 5:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(2);
                }
                case 6:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(static_cast<s32>(static_cast<unsigned long>(pos_button != 0) | 42));
                }
                default:
                {
                    return (sMenu::mpInstance)->mSearchFilter.cMenuBase::getConvertCursorIdx(0);
                }
            }
        } else {
            return 0;
        }
    }
}

__attribute__((weak)) void uGUIPopPartyList::updateInit() {
    DDON_STUB("uGUIPopPartyList::updateInit")
    /* stub */
}

__attribute__((weak)) void uGUIPopPartyList::updateWait() {
    DDON_STUB("uGUIPopPartyList::updateWait")
    /* stub */
}

void uGUIPopPartyList::executeFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.mLength; i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    
    u32 dispBit = 0;
    switch (mProc) {
    case PR_PLAYER_SEARCH: {
        const s32 pos_v = mControlMgr.getCurrentPos(0);
        switch (pos_v) {
        case 0:
            mPulldowns[0].mPulldown.setFocus(true);
            break;
        case 1:
            mPulldowns[1].mPulldown.setFocus(true);
            break;
        case 2:
            mRefCheckBoxs[1].setFocus(true);
            break;
        case 3: {
            const s32 pos_job = mControlMgr.getCurrentPos(1);
            mJobArray[pos_job]->mRefIconJob.setFocus(true);
            break;
        }
        case 4:
            mRefNumBoxs[0].setFocus(true);
            dispBit = PPL_INP_NUM;
            break;
        case 5:
            mRefNumBoxs[1].setFocus(true);
            dispBit = PPL_INP_NUM;
            break;
        case 6: {
            const s32 pos_button = mControlMgr.getCurrentPos(2);
            mRefButtons[pos_button].setFocus(true);
            break;
        }
        default:
            break;
        }
        break;
    }
    case PR_QUICK_CANCEL: {
        const s32 pos_button = mControlMgr.getCurrentPos(2);
        mRefButtons[pos_button].setFocus(true);
        break;
    }
    case PR_QUICK_PARTY_AREA:
    case PR_QUICK_PARTY_MAIN:
    case PR_QUICK_PARTY_NEWS: {
        const s32 pos_v = mControlMgr.getCurrentPos(0);
        switch (pos_v) {
        case 0:
            mRefCheckBoxs[0].setFocus(true);
            break;
        case 1:
            mRefCheckBoxs[1].setFocus(true);
            break;
        case 2:
            mRefCheckBoxs[2].setFocus(true);
            break;
        case 3: {
            const s32 pos_button = mControlMgr.getCurrentPos(2);
            mRefButtons[pos_button].setFocus(true);
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
        break;
    }
    mGuide.setDispBit(dispBit);
}

__attribute__((weak)) void uGUIPopPartyList::setupControls() {
    DDON_STUB("uGUIPopPartyList::setupControls")
    /* stub */
}

void uGUIPopPartyList::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    mPulldowns.elems[0].mPulldown.execute();
    cReferenceUIPullDown::STATE t0 = mPulldowns.elems[0].mPulldown.mState;
    mPulldowns.elems[1].mPulldown.execute();
    if ((t0 | mPulldowns.elems[1].mPulldown.mState) != 0) {
        return;
    }
    cReferenceUINumBox::MODE t1 = mRefNumBoxs.elems[0].getMode();
    mRefNumBoxs.elems[0].moveInput();
    cReferenceUINumBox::MODE t2 = mRefNumBoxs.elems[1].mMode;
    mRefNumBoxs.elems[1].moveInput();
    if (t2 == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        return;
    }
    if (t1 == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
        return;
    }
    mControlMgr.moveInput();
    if (mpButtonCtrl == nullptr) {
        return;
    }
    mpButtonCtrl->execute();
}

void uGUIPopPartyList::moveEvent() {
    mPulldowns.elems[0].mPulldown.moveEvent();
    mPulldowns.elems[1].mPulldown.moveEvent();
    mRefNumBoxs.elems[0].moveEvent();
    mRefNumBoxs.elems[1].moveEvent();
    if (getInputEvent() != 69) {
        if (getInputEvent() == 68) {
            evMoveNumBoxR();
        } else {
            if (getInputEvent() == 67) {
                evMoveNumBoxL();
            }
        }
    } else {
        evDecide();
    }
}

u32 uGUIPopPartyList::evCtrlMove(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIPopPartyList::evCtrlMoveNumBoxL(cControl::Message* msg) {
    if (msg != nullptr) {
        if ((msg->current & -2) == 4) {
            setInputEvent(67u);
        }
    }
    return 0;
}

__attribute__((weak)) void uGUIPopPartyList::evMoveNumBoxL() {
    DDON_STUB("uGUIPopPartyList::evMoveNumBoxL")
    /* stub */
}

u32 uGUIPopPartyList::evCtrlMoveNumBoxR(cControl::Message* msg) {
    if (msg != nullptr) {
        if ((msg->current & -2) == 4) {
            setInputEvent(68u);
        }
    }
    return 0;
}

__attribute__((weak)) void uGUIPopPartyList::evMoveNumBoxR() {
    DDON_STUB("uGUIPopPartyList::evMoveNumBoxR")
    /* stub */
}

u32 uGUIPopPartyList::evCtrlDecideStart(cControl::Message* msg) {
    const s32 pos_v = mControlMgr.getCurrentPos(0u);
    if (mProc == PR_PLAYER_SEARCH) {
        if ((pos_v & -2) == 4) {
            setInputEvent(69u);
        }
    } else {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIPopPartyList::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr && msg->reason == nGUIExt::MOUSE_LCLICK) {
        const s32 click_vol = msg->click_vol;
        if (mProc == PR_PLAYER_SEARCH && msg->pSender == mControlMgr.getControl(0)) {
            const s32 pos_v = mControlMgr.getCurrentPos(0);
            if (pos_v == 4 || pos_v == 5) {
                switch (click_vol) {
                case 0:
                    msg->changeSE = 0;
                    setInputEvent(INPUTEVENT_MOVE_NUMBOX_L);
                    return 0;
                case 1:
                    msg->changeSE = 0;
                    setInputEvent(INPUTEVENT_MOVE_NUMBOX_R);
                    return 0;
                case 2:
                    setInputEvent(INPUTEVENT_DECIDE);
                    return 0;
                default:
                    break;
                }
            }
        } else if (click_vol >= 0) {
            mControlMgr.setCurrentPos(0, click_vol);
        }
    }
    const s32 pos_v = mControlMgr.getCurrentPos(0);
    switch (mProc) {
    case PR_PLAYER_SEARCH:
        switch (pos_v) {
        case 4:
        case 5:
            break;
        default:
            setInputEvent(uGUIBase::INPUTEVENT_SMENU_DECIDE);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            setInputEvent(INPUTEVENT_DECIDE);
            break;
        }
        break;
    case PR_QUICK_PARTY_AREA:
    case PR_QUICK_PARTY_MAIN:
    case PR_QUICK_PARTY_NEWS:
        setInputEvent(uGUIBase::INPUTEVENT_SMENU_DECIDE);
        break;
    default:
        setInputEvent(uGUIBase::INPUTEVENT_SMENU_DECIDE);
        break;
    }
    return 0;
}

__attribute__((weak)) void uGUIPopPartyList::evDecide() {
    DDON_STUB("uGUIPopPartyList::evDecide")
    /* stub */
}

u32 uGUIPopPartyList::evCtrlCancel(cControl::Message* msg) {
    for (unsigned int i0_1 = 0; i0_1 <= 1u; i0_1 += 1u) {
        if (mPulldowns.elems[i0_1].mPulldown.mState != uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            return 0;
        }
    }
    setInputEvent(5u);
    return 0;
}

inline uGUIPopPartyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPartyList::MyDTI uGUIPopPartyList::DTI("uGUIPopPartyList", &::uGUIBase::DTI, 8880ul, 0u, 0u);

MtObject* uGUIPopPartyList::MyDTI::newInstance() const {
    return new (16u) uGUIPopPartyList(uGUIPopPartyList::PR_PLAYER_SEARCH);
}

const MtDTI& uGUIPopPartyList::cJob::getDTI() const {
    return uGUIPopPartyList::cJob::DTI;
}

inline uGUIPopPartyList::cJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPartyList::cJob::MyDTI uGUIPopPartyList::cJob::DTI("uGUIPopPartyList::cJob", &::MtObject::DTI, 192ul, 0u, 0u);

MtObject* uGUIPopPartyList::cJob::MyDTI::newInstance() const {
    return new (16u) uGUIPopPartyList::cJob;
}

const MtDTI& uGUIQuickPartyCancel::getDTI() const {
    return uGUIQuickPartyCancel::DTI;
}

uGUIQuickPartyCancel::~uGUIQuickPartyCancel() {
}

void uGUIQuickPartyCancel::setup() {
    this->uGUIPopPartyList::setup();
}

void uGUIQuickPartyCancel::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    mControlMgr.moveInput();
    if (mpButtonCtrl == nullptr) {
        return;
    }
    mpButtonCtrl->execute();
}

s32 uGUIQuickPartyCancel::getSMenuCursorY() {
    const s32 pos_button = mControlMgr.getCurrentPos(2u);
    if (pos_button == 1) {
        return (sMenu::mpInstance)->mQuickMatchCancel.cMenuBase::getConvertCursorIdx(6);
    } else {
        if (pos_button == 0) {
            return (sMenu::mpInstance)->mQuickMatchCancel.cMenuBase::getConvertCursorIdx(5);
        } else {
            return (sMenu::mpInstance)->mQuickMatchCancel.cMenuBase::getConvertCursorIdx(0);
        }
    }
}

inline uGUIQuickPartyCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuickPartyCancel::MyDTI uGUIQuickPartyCancel::DTI("uGUIQuickPartyCancel", &::uGUIPopPartyList::DTI, 8880ul, 0u, 0u);

MtObject* uGUIQuickPartyCancel::MyDTI::newInstance() const {
    return new (16u) uGUIQuickPartyCancel;
}

template MtTypedArray<uGUIPopPartyList::cJob>::~MtTypedArray();

