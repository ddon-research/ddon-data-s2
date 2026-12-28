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

inline uGUIPopPartyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPartyList::MyDTI uGUIPopPartyList::DTI("uGUIPopPartyList", &::uGUIBase::DTI, 8880ul, 0u, 0u);

inline uGUIPopPartyList::cJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPartyList::cJob::MyDTI uGUIPopPartyList::cJob::DTI("uGUIPopPartyList::cJob", &::MtObject::DTI, 192ul, 0u, 0u);

inline uGUIQuickPartyCancel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuickPartyCancel::MyDTI uGUIQuickPartyCancel::DTI("uGUIQuickPartyCancel", &::uGUIPopPartyList::DTI, 8880ul, 0u, 0u);

MtObject* uGUIPopPartyList::MyDTI::newInstance() const {
    return new (16u) uGUIPopPartyList(uGUIPopPartyList::PR_PLAYER_SEARCH);
}

void* uGUIPopPartyList::operator new(size_t sz, u32 align) {
    return uGUIPopPartyList::getAllocator()->memAlloc(sz, align, uGUIPopPartyList::DTI.getID());
}

MtObject* uGUIPopPartyList::cJob::MyDTI::newInstance() const {
    return new (16u) uGUIPopPartyList::cJob;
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

uGUIPopPartyList::~uGUIPopPartyList() {
    if (mpGUIRes) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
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

u32 uGUIPopPartyList::evCtrlCancel(cControl::Message* msg) {
    for (unsigned int i0_1 = 0; i0_1 <= 1u; i0_1 += 1u) {
        if (mPulldowns.elems[i0_1].mPulldown.mState != uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            return 0;
        }
    }
    setInputEvent(5u);
    return 0;
}

void uGUIPopPartyList::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    u32 vlist_item_num = 1;
    switch (mProc) {
    case PR_PLAYER_SEARCH:
        vlist_item_num = 7;
        break;
    case PR_QUICK_PARTY_AREA:
    case PR_QUICK_PARTY_MAIN:
    case PR_QUICK_PARTY_NEWS:
        vlist_item_num = 4;
        break;
    default:
        break;
    }
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, 0, 0, vlist_item_num, 0);
    mControlMgr.setEvent(0, &uGUIPopPartyList::evCtrlMove, nGUIExt::TRG_UP, nullptr);
    mControlMgr.setEvent(0, &uGUIPopPartyList::evCtrlMove, nGUIExt::TRG_DOWN, nullptr);
    mControlMgr.setEvent(0, &uGUIPopPartyList::evCtrlMoveNumBoxL, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(0, &uGUIPopPartyList::evCtrlMoveNumBoxR, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(0, &uGUIPopPartyList::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    if (mProc == PR_PLAYER_SEARCH) {
        mControlMgr.addChildControl(0, 3, 0, cGUIControlMgr::KIND_HLIST, 1, mJobArray.size(), 0);
        mControlMgr.setEvent(1, &uGUIPopPartyList::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
        mControlMgr.setEvent(1, &uGUIPopPartyList::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
        mControlMgr.setEvent(1, &uGUIPopPartyList::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    }
    const s32 button_move_pos = vlist_item_num - 1;
    mControlMgr.addChildControl(0, button_move_pos, 0, cGUIControlMgr::KIND_HLIST, 2, 2, 0);
    mControlMgr.setEvent(2, &uGUIPopPartyList::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(2, &uGUIPopPartyList::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(2, &uGUIPopPartyList::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    cControl *const control_v = mControlMgr.getControl(0);
    if (control_v != nullptr) {
        switch (mProc) {
        case PR_PLAYER_SEARCH: {
            cPulldown &pulldown_purpose_main = mPulldowns[0];
            pulldown_purpose_main.mPulldown.addMouseTouchListDefault(control_v, 0, -1);
            cPulldown &pulldown_play_style = mPulldowns[1];
            pulldown_play_style.mPulldown.addMouseTouchListDefault(control_v, 1, -1);
            uGUIBase::cReferenceUICheckbox &checkbox_job_all = mRefCheckBoxs[1];
            checkbox_job_all.addMouseTouchListDefault(control_v, 2, -1);
            cControl *const control_job = mControlMgr.getControl(1);
            if (control_job != nullptr) {
                for (u32 i = 0; i < mJobArray.size(); i++) {
                    cJob *const job = mJobArray[i];
                    if (job != nullptr) {
                        job->mRefIconJob.addMouseTouchListDefault(control_job, i, 3);
                    }
                }
            }
            for (u32 i = 0; i < 2; i++) {
                mRefNumBoxs[i].addMouseTouchList(control_v, i + 4);
            }
            break;
        }
        case PR_QUICK_PARTY_AREA:
        case PR_QUICK_PARTY_MAIN:
        case PR_QUICK_PARTY_NEWS: {
            uGUIBase::cReferenceUICheckbox &checkbox_balance_job = mRefCheckBoxs[0];
            checkbox_balance_job.addMouseTouchListDefault(control_v, 0, -1);
            uGUIBase::cReferenceUICheckbox &checkbox_balance_level = mRefCheckBoxs[1];
            checkbox_balance_level.addMouseTouchListDefault(control_v, 1, -1);
            uGUIBase::cReferenceUICheckbox &checkbox_party_leader_ok = mRefCheckBoxs[2];
            checkbox_party_leader_ok.addMouseTouchListDefault(control_v, 2, -1);
            break;
        }
        default:
            break;
        }
    }
    cControl *const control_button = mControlMgr.getControl(2);
    if (control_button != nullptr) {
        for (u32 i = 0; i < 2; i++) {
            uGUIBase::cReferenceUIButton &button = mRefButtons[i];
            button.addMouseTouchList(control_button, i, button_move_pos, false);
        }
    }
    mControlMgr.setCategoryFocus(0, true);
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

__attribute__((weak)) void uGUIPopPartyList::updateInit() {
    DDON_STUB("uGUIPopPartyList::updateInit")
    /* stub */
}

void uGUIPopPartyList::updateWait() {
    executeFocus();
    for (u32 i = 0; i < NUMBOX_NUM; i++) {
        uGUIBase::cReferenceUINumBox &numbox = mRefNumBoxs[i];
        if (numbox.getMode() == uGUIBase::cReferenceUINumBox::MODE_EDIT && !numbox.isFocus()) {
            numbox.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
        }
        const uGUIBase::cReferenceUINumBox::MODE numbox_mode = numbox.getMode();
        if (numbox_mode != numbox.getModeOld() && numbox_mode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            onChangeNumBox(i);
        }
    }
    bool is_pulldown_wakeup[2];
    for (u32 i = 0; i < PULLDOWN_NUM; i++) {
        is_pulldown_wakeup[i] = mPulldowns[i].mPulldown.isWakeup();
    }
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    MtStringEx<128> tmp;
    if (mProc == PR_PLAYER_SEARCH) {
        cCharacterData::stSearchFilterSetting &setting = refSetting();
        for (u32 i = 0; i < PULLDOWN_NUM; i++) {
            cPulldown &pulldown = mPulldowns[i];
            const bool is_wakeup = pulldown.mPulldown.isWakeup();
            const u32 priority = is_wakeup ? 1 : 0;
            pulldown.mInst.setRefPriority(priority);
            if (!is_wakeup && is_pulldown_wakeup[i]) {
                const s32 index = pulldown.mPulldown.getIdx();
                if (i == PULLDOWN_ID_PLAYER_SEARCH_PURPOSE_MAIN) {
                    setting.mPlayPurpose1 = cMenuMatchingProfile::getPurposeMainList(index);
                } else if (i == PULLDOWN_ID_PLAYER_SEARCH_PLAY_STYLE) {
                    setting.mPlayStyle = cMenuMatchingProfile::getPlayStyleList(index);
                }
            }
        }
    } else if (mProc == PR_QUICK_PARTY_AREA || mProc == PR_QUICK_PARTY_MAIN || mProc == PR_QUICK_PARTY_NEWS) {
        mRefCheckBoxs[CHECKBOX_ID_BALANCE_JOB].setCheck(sMenu::getInstance()->mQuickMatch.getJobBalance());
        mRefCheckBoxs[CHECKBOX_ID_BALANCE_LEVEL].setCheck(sMenu::getInstance()->mQuickMatch.getLevelBalance());
        mRefCheckBoxs[CHECKBOX_ID_LEADER_OK].setCheck(sMenu::getInstance()->mQuickMatch.getLeaderOK());
    }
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

u32 uGUIPopPartyList::evCtrlMoveNumBoxR(cControl::Message* msg) {
    if (msg != nullptr) {
        if ((msg->current & -2) == 4) {
            setInputEvent(68u);
        }
    }
    return 0;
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

void uGUIPopPartyList::evMoveNumBoxL() {
    const s32 pos_v = mControlMgr.getCurrentPos(CONTROL_V);
    if (pos_v == VL_PR_PLAYER_SEARCH_LEVEL_LOW || pos_v == VL_PR_PLAYER_SEARCH_LEVEL_HIGH) {
        const s32 numbox_index = pos_v - VL_PR_PLAYER_SEARCH_LEVEL_LOW;
        uGUIBase::cReferenceUINumBox &numbox = mRefNumBoxs[numbox_index];
        numbox.pushLArrow(-1);
        if (numbox.getMode() == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            onChangeNumBox(numbox_index);
        } else {
            numbox.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
        }
    }
}

void uGUIPopPartyList::evMoveNumBoxR() {
    const s32 pos_v = mControlMgr.getCurrentPos(CONTROL_V);
    if (pos_v != VL_PR_PLAYER_SEARCH_LEVEL_LOW && pos_v != VL_PR_PLAYER_SEARCH_LEVEL_HIGH) {
        return;
    }
    const s32 numbox_index = pos_v - VL_PR_PLAYER_SEARCH_LEVEL_LOW;
    uGUIBase::cReferenceUINumBox &numbox = mRefNumBoxs[numbox_index];
    numbox.pushRArrow(1);
    if (numbox.getMode() == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
        onChangeNumBox(numbox_index);
    } else {
        numbox.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
    }
}

__attribute__((weak)) void uGUIPopPartyList::evDecide() {
    DDON_STUB("uGUIPopPartyList::evDecide")
    /* stub */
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

MtObject* uGUIQuickPartyCancel::MyDTI::newInstance() const {
    return new (16u) uGUIQuickPartyCancel;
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

const MtDTI& uGUIPopPartyList::getDTI() const {
    return uGUIPopPartyList::DTI;
}

const MtDTI& uGUIQuickPartyCancel::getDTI() const {
    return uGUIQuickPartyCancel::DTI;
}

const MtDTI& uGUIPopPartyList::cJob::getDTI() const {
    return uGUIPopPartyList::cJob::DTI;
}

template MtTypedArray<uGUIPopPartyList::cJob>::~MtTypedArray();

