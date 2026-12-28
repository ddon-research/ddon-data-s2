// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cControl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cInputTextKeyboardHook.h"
#include "../../XFramework/cUnit.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cControl::MyDTI cControl::DTI("cControl", &::MtObject::DTI, 3144ul, 0u, 1u);

inline cControl::cMouseExecution::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cControl::cMouseExecution::MyDTI cControl::cMouseExecution::DTI("cControl::cMouseExecution", &::MtObject::DTI, 56ul, 0u, 1u);

inline cControl::cMouseExecution::cMouseTouchInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cControl::cMouseExecution::cMouseTouchInfo::MyDTI cControl::cMouseExecution::cMouseTouchInfo::DTI("cControl::cMouseExecution::cMouseTouchInfo", &::MtObject::DTI, 96ul, 0u, 1u);

MtObject* cControl::MyDTI::newInstance() const {
    return nullptr;
}

void* cControl::operator new(size_t sz, u32 align) {
    return cControl::getAllocator()->memAlloc(sz, align, cControl::DTI.getID());
}

MtObject* cControl::cMouseExecution::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* cControl::cMouseExecution::cMouseTouchInfo::MyDTI::newInstance() const {
    return nullptr;
}

bool cControl::IsSameKeycode(const nInputTextKeyboardHook::Keycode& keycode, nKeyCustom::KB_CUSTOM kbCustom) {
    u32 key = 0;
    u32 modifier = 0;
    if (sInputManager::getInstance()->getCustomKeySetting(kbCustom, key, modifier)) {
        return false;
    }
    if (keycode.keyType != key) {
        return false;
    }
    u16 modifier_flags = 0;
    if (modifier != 0) {
        if (modifier == 16) {
            modifier_flags = 1;
        }
        if (modifier == 17) {
            modifier_flags |= 2;
        }
        if (modifier == 18) {
            modifier_flags |= 4;
        }
    }
    return keycode.modifierFlags == modifier_flags;
}

bool cControl::IsTrigger(nGUIExt::MSG_REASON msgReason) {
    if (static_cast<int>(msgReason) > -1) {
        if (static_cast<unsigned int>(msgReason) <= 20) {
            u32 t0 = sInputManager::getInstance()->getKeyCommon(cControl::tblBtn[msgReason], nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u);
            if (msgReason == nGUIExt::TRG_CANCEL) {
                if (t0 == 0) {
                    u32 t1 = sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_MOUSE_CANCEL, nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u);
                    return t1 != 0;
                }
            }
            return t0 != 0;
        }
        if (static_cast<int>(msgReason) > 21) {
            if (static_cast<unsigned int>(msgReason - 22) <= 11) {
                u32 t1 = sInputManager::getInstance()->getKeyCommon(cControl::tblKey[static_cast<unsigned int>(msgReason - 22)], nKeyCustom::GET_TRG, nKeyCustom::MODE_CUSTOM, 0u);
                return t1 != 0;
            }
        }
    }
    return false;
}

bool cControl::IsRepeat(nGUIExt::MSG_REASON msgReason) {
    if (static_cast<int>(msgReason) > -1) {
        if (static_cast<unsigned int>(msgReason) <= 20) {
            u32 t0 = sInputManager::getInstance()->getKeyCommon(cControl::tblBtn[msgReason], nKeyCustom::GET_REP, nKeyCustom::MODE_CUSTOM, 0u);
            if (msgReason == nGUIExt::TRG_CANCEL) {
                if (t0 == 0) {
                    u32 t1 = sInputManager::getInstance()->getKeyCommon(nKeyCustom::KEY_CUSTOM_UI_MOUSE_CANCEL, nKeyCustom::GET_REP, nKeyCustom::MODE_CUSTOM, 0u);
                    return t1 != 0;
                }
            }
            return t0 != 0;
        }
        if (static_cast<int>(msgReason) > 21) {
            if (static_cast<unsigned int>(msgReason - 22) <= 11) {
                u32 t1 = sInputManager::getInstance()->getKeyCommon(cControl::tblKey[static_cast<unsigned int>(msgReason - 22)], nKeyCustom::GET_REP, nKeyCustom::MODE_CUSTOM, 0u);
                return t1 != 0;
            }
        }
    }
    return false;
}

cControl::cControl(s32 num, const u32* tags, s32 visible) {
    mCheckKeyNum = 17;
    mTags = nullptr;
    mItemNum = num;
    mDebugMode = false;
    if (tags != nullptr) {
        mTags = static_cast<u32*>(cUnit::getAllocator()->memAlloc(sizeof(u32) * mItemNum, 16));
        memcpy(mTags, tags, sizeof(u32) * mItemNum);
    }
    mFocus = false;
    mSingleInputMode = true;
    mEnableLoop = false;
    mEnableTrgLoop = true;
    mMovePosAuto = true;
    mMovePosMW = false;
    mpParentGUI = nullptr;
    mCurrentPos = 0;
    mOldPos = 0;
    mpChild = nullptr;
    mpNext = nullptr;
    for (u32 i = 0; i < 8; i++) {
        mMessageQueue[i].reason = nGUIExt::BTN_START;
        mMessageQueue[i].flags = 0;
        mMessageQueue[i].current = 0;
        mMessageQueue[i].old = 0;
        mMessageQueue[i].pSender = nullptr;
        mMessageQueue[i].pData = nullptr;
        mMessageQueue[i].changeSE = 0xffffffffu;
    }
    mQueueReadIndex = 0;
    mQueueWriteIndex = 0;
    mBindPos = -1;
    mAutoDispatch = false;
    mpParent = nullptr;
    mIsEnableLimitLeft = false;
    mDebugMode = false;
    for (u32 i = 0; i < 46; i++) {
        mIsEnableMsgEv[i] = true;
    }
    mCtrlF = 0;
    memset(mpMessageEventData, 0, sizeof(mpMessageEventData));
    memset(mpMessageEventDataOOMT, 0, sizeof(mpMessageEventDataOOMT));
    memset(mKeyInfoBuff, 0, sizeof(mKeyInfoBuff));
    mUsePresetSE = false;
    for (u32 i = 0; i < 50; i++) {
        mTblPresetSE[i] = 0;
    }
    mSpdUpChkCnt = 0;
    mSpdUpChk = 0;
    mSpdUpAdd = 0;
    mSpdUpAddAdd = 0;
    mSpdUpAddMax = 0;
    setPresetSE(4, 4);
    setPresetSE(5, 5);
    setPresetSE(0x2f, 0x14);
    setPresetSE(0x30, 0x14);
    mName = "";
    mMouseExec.setParentCtrl(this);
    resetMessageEvent();
    setCtrlF(3);
    mIsExecuteMsgEvent = false;
    mIsSetNoMoveEvent = true;
    mReserveAddKey = 0;
}

void cControl::resetMessageEvent() {
    for (s32 i = 0; i < 46; i++) {
        messageEvent[i] = nullptr;
        messageEventOOMT[i] = nullptr;
    }
}

cControl::~cControl() {
    if (mTags == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cUnit::DTI)->memFree(static_cast<void*>(mTags));
}

bool cControl::execute() {
    mIsExecuteMsgEvent = false;
    mOldPos = mCurrentPos;
    mReserveAddPos = 0;
    mReserveAddKey = 0;
    if (!isExecuteEnable()) {
        return false;
    }
    bool isPadMove = true;
    if (sKeyboardInterface::getInstance()->isBusy()) {
        const bool is_software_keyboard = sKeyboardInterface::getInstance()->isSoftwareKeyboard();
        if (!is_software_keyboard && !isCtrlF(CTRLF_EXECKBINPUT)) {
            isPadMove = false;
        } else if (is_software_keyboard && !isCtrlF(CTRLF_EXECSOFTKEYBOARD)) {
            isPadMove = false;
        }
    }
    if (isPadMove) {
        if ((!static_cast<sGUIExt*>(sGUI::getInstance())->isActiveNumBox() || isCtrlF(CTRLF_EXECNUMBOXEDIT)) && (mCtrlF & CTRLF_DISABLEKEY) == 0) {
            if (mpParentGUI == nullptr || mpParentGUI->isWindowActive()) {
                moveKey();
            }
        }
    }
    if (isMouseMove()) {
        mMouseExec.move();
    }
    if (mAutoDispatch) {
        if (mpParentGUI != nullptr) {
            while (Message* pmsg = dispatchMessage()) {
                if (mpParentGUI->mInputEventId == 0) {
                    moveMessageEvent(pmsg);
                }
            }
        }
    }
    moveChild();
    return true;
}

bool cControl::isExecuteEnable() {
    if (mpParentGUI != nullptr) {
        if (mpParentGUI->isEnableControlExecution() && ((mCtrlF & 32u) == 0)) {
            return mFocus;
        }
    }
    return false;
}

void cControl::moveKey() {
    for (s32 msg_reason = nGUIExt::BTN_START; msg_reason < mCheckKeyNum; msg_reason++) {
        if (moveKey(static_cast<nGUIExt::MSG_REASON>(msg_reason))) {
            return;
        }
    }
    for (s32 msg_reason = nGUIExt::KEYBOARD_START; msg_reason < nGUIExt::KEYBOARD_END; msg_reason++) {
        if (moveKey(static_cast<nGUIExt::MSG_REASON>(msg_reason))) {
            return;
        }
    }
    if (mpParentGUI == nullptr) {
        return;
    }
    const nInputTextKeyboardHook::Keycode input_text_key = mpParentGUI->getInputTextKey();
    if (!input_text_key.isValid()) {
        return;
    }
    for (u32 i = 0; i < 12; i++) {
        const nKeyCustom::KB_CUSTOM kb_custom = tblKey[i];
        if (IsSameKeycode(input_text_key, kb_custom)) {
            const nGUIExt::MSG_REASON msg_reason = static_cast<nGUIExt::MSG_REASON>(nGUIExt::KEYBOARD_START + i);
            sendMessage(msg_reason, 3, getCurrentTag(), getCurrentTag(), -1, -1);
            return;
        }
    }
}

bool cControl::isMouseMove() {
    return (mCtrlF & 16u) == 0;
}

__attribute__((weak)) void cControl::cMouseExecution::move() {
    DDON_STUB("cControl::cMouseExecution::move")
    /* stub */
}

bool cControl::moveKey(nGUIExt::MSG_REASON reason) {
    struct Local {
        static inline u32 checkKeyOn(cControl& self, nGUIExt::MSG_REASON msg) {
            u32 ret = 0;
            bool is_trigger = self.IsTrigger(msg);
            bool is_repeat = self.IsRepeat(msg);
            bool bMoveKey = false;
            if (msg >= nGUIExt::BTN_START && msg < nGUIExt::BTN_END_EXT) {
                switch (msg) {
                case nGUIExt::TRG_UP:
                case nGUIExt::TRG_DOWN:
                case nGUIExt::TRG_LEFT:
                case nGUIExt::TRG_RIGHT:
                    bMoveKey = true;
                    break;
                case nGUIExt::TRG_LB:
                case nGUIExt::TRG_RB:
                    if (self.isTabType()) {
                        bMoveKey = true;
                    }
                    break;
                default:
                    break;
                }
                if (!bMoveKey) {
                    is_trigger |= self.mpParentGUI != nullptr && self.mpParentGUI->isBtnGuideInput(msg);
                }
            }
            if (is_trigger || is_repeat) {
                if (is_trigger) {
                    ret |= KONF_ON | KONF_TRG;
                }
                if (is_repeat) {
                    ret |= KONF_REP;
                }
                if (bMoveKey) {
                    ret |= KONF_MOVEKEY;
                    if (is_repeat && (self.mCtrlF & CTRLF_REPMOVE)) {
                        ret |= KONF_ON;
                    }
                }
            }
            return ret;
        }
    };
    bool is_move_end = false;
    if (reason < sizeof(mKeyInfoBuff)) {
        const u32 input_flags = Local::checkKeyOn(*this, reason);
        mKeyInfoBuff[reason] = input_flags;
        if (input_flags & KONF_ON) {
            if (setkeyinfo(reason, input_flags)) {
                sendMessage(reason, input_flags, getCurrentTag(), getCurrentTag(), -1, -1);
            }
            if (mSingleInputMode) {
                is_move_end = !(mCtrlF & CTRLF_PRLLMOVE) || !(input_flags & KONF_MOVEKEY);
            }
        }
    }
    return is_move_end;
}

__attribute__((weak)) u32 cControl::moveMessageEvent(cControl::Message* pMsg) {
    DDON_STUB("cControl::moveMessageEvent")
    return {};
}

void cControl::setParent(cControl* parent, s32 bind_pos) {
    if (parent->mpChild != nullptr) {
        cControl* v0_0 = parent->mpChild;
        for (;;) {
            if (v0_0->mpNext != nullptr) {
                v0_0 = v0_0->mpNext;
            } else {
                break;
            }
        }
        v0_0->mpNext = this;
    } else {
        parent->mpChild = this;
    }
    mpParent = parent;
    mBindPos = bind_pos;
}

void cControl::setFocus(bool flag) {
    mFocus = flag;
    cControl* t0 = mpChild;
    if (t0 != nullptr) {
        if (t0->getBindPos() != -1) {
            if (t0->getBindPos() == mCurrentPos) {
                t0->setFocus(flag);
            } else {
                t0->setFocus(false);
            }
        } else {
            t0->setFocus(flag);
        }
        if (t0->mpNext != nullptr) {
            for (cControl* v0_3 = t0->mpNext;;) {
                if (v0_3->getBindPos() != -1) {
                    if (v0_3->getBindPos() == mCurrentPos) {
                        v0_3->setFocus(mFocus);
                    } else {
                        v0_3->setFocus(false);
                    }
                } else {
                    v0_3->setFocus(flag);
                }
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

void cControl::updateButton(nGUIExt::MSG_REASON Reason, cControl::BUTTON_INFO bt) {
    s32 dir = getInputDirection(Reason);
    if (isCtrlF(CTRLF_REVERSEMOVE)) {
        dir = -dir;
    }
    bt.sAddPos = dir * (mSpdUpAdd + 1);
    checkLoop(bt.uKeyOnF, dir, Reason, bt.sAddPos);
    if (dir != 0 && bt.sAddPos == 0) {
        bt.bSendMsg = false;
    }
}

void cControl::checkLoop(u32 uKeyOnF, s32 sMoveDir, nGUIExt::MSG_REASON Reason, s32& sAddPos) {
    if (mIsSetNoMoveEvent) {
        if (!mEnableLoop && !mEnableTrgLoop) {
            return;
        }
        if (getItemNum() < 2) {
            return;
        }
    }
    if (getItemNum() < 2 || sMoveDir == 0) {
        sAddPos = 0;
        return;
    }
    if (mEnableLoop && (uKeyOnF & (KONF_TRG | KONF_REP))) {
        return;
    }
    if (mEnableTrgLoop && (uKeyOnF & KONF_TRG)) {
        return;
    }
    if (sMoveDir < 0) {
        if (getCurrentPos() <= 0) {
            sAddPos = 0;
        }
    } else {
        if (getCurrentPos() >= getItemNum() - 1) {
            sAddPos = 0;
        }
    }
}

s32 cControl::getInputDirection(nGUIExt::MSG_REASON Reason) const {
    return 0;
}

void cControl::setCurrentPos(s32 sPos, bool bDisableLoop) {
    if (mItemNum <= 0) {
        return;
    }
    s32 sPosInit = sPos;
    if (mItemNum < 2) {
        sPos = 0;
    }
    if ((mEnableLoop || mEnableTrgLoop) && !bDisableLoop) {
        sPos = sPos % mItemNum;
        if (sPos < 0) {
            sPos += mItemNum;
        }
    } else {
        if (sPos < 0) {
            sPos = 0;
        }
        if (sPos >= mItemNum) {
            sPos = mItemNum - 1;
        }
    }
    if (sPos != sPosInit || mCurrentPos != sPosInit) {
        mOldPos = mCurrentPos;
        mCurrentPos = sPos;
    }
}

u32 cControl::resetItemNum(s32 num, const u32* tags, s32 pos) {
    u32* t1 = mTags;
    u32 oldTag = mCurrentPos;
    if (t1 != nullptr) {
        oldTag = t1[mCurrentPos];
    }
    
    if (num > 0) {
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(cUnit::DTI)->memFree(mTags);
            mTags = nullptr;
        }
        mItemNum = num;
        if (tags != nullptr) {
            mTags = static_cast<u32*>(MtMemoryAllocator::getAllocator(cUnit::DTI)->memAlloc(sizeof(u32) * mItemNum, 16));
            memcpy(mTags, tags, sizeof(u32) * mItemNum);
        }
        setCurrentPos(pos, false);
    }
    return oldTag;
}

u32 cControl::addMouseTouchList(cGUIInstance* pInst, cGUIObject* pObj, s32 sPos, cGUIObject* pObjMO, u32 uMOType, u32 uAnmType, s32 sClickVol) {
    if (pInst != nullptr) {
        cControl::cMouseExecution::cMouseTouchInfo* t0 = new (16u) cControl::cMouseExecution::cMouseTouchInfo;
        if (t0 != nullptr) {
            u32 t1 = mMouseExec.mMTI.mLength;
            u32 t2 = mMouseExec.mMTI.mBufsiz;
            if (t1 < t2) {
                mMouseExec.mMTI.mLength = t1 + 1u;
                mMouseExec.mMTI.mpArray[t1] = static_cast<MtObject*>(t0);
                t0->mFlg = 0;
                t0->mpInstMT = pInst;
                t0->mpObjMT = pObj;
                t0->mpObjMO = pObjMO;
                t0->mPos = sPos;
                t0->mMOType = uMOType;
                t0->mAnmType = uAnmType;
                t0->msgMT = nGUIExt::MOUSE_START;
                t0->mClickVol = sClickVol;
                return t1;
            } else {
                void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                memcpy(t3, static_cast<const void*>(mMouseExec.mMTI.mpArray), static_cast<size_t>(mMouseExec.mMTI.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMouseExec.mMTI.mpArray));
                mMouseExec.mMTI.mpArray = static_cast<MtObject* *>(t3);
                mMouseExec.mMTI.mBufsiz = t2 + 32u;
                u32 t4 = mMouseExec.mMTI.mLength;
                mMouseExec.mMTI.mLength = t4 + 1u;
                mMouseExec.mMTI.mpArray[t4] = static_cast<MtObject*>(t0);
                t0->mFlg = 0;
                t0->mpInstMT = pInst;
                t0->mpObjMT = pObj;
                t0->mpObjMO = pObjMO;
                t0->mPos = sPos;
                t0->mMOType = uMOType;
                t0->mAnmType = uAnmType;
                t0->msgMT = nGUIExt::MOUSE_START;
                t0->mClickVol = sClickVol;
                return t4;
            }
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        return 0xFFFFFFFF;
    }
}

u32 cControl::addMouseTouchList(cGUIInstance* pInst, s32 sPos, u32 uMOType, u32 uAnmType) {
    return addMouseTouchList(pInst, static_cast<cGUIObject*>(nullptr), sPos, static_cast<cGUIObject*>(nullptr), uMOType, uAnmType, -1);
}

u32 cControl::addMouseTouchListLight(cGUIInstance* pInstHit, cGUIObject* pObjHit, s32 sPos, s32 sClickVol) {
    return addMouseTouchList(pInstHit, pObjHit, sPos, static_cast<cGUIObject*>(nullptr), 1u, 1u, sClickVol);
}

void cControl::clearMouseTouchList() {
    if (mMouseExec.mMTI.mLength != 0) {
        u32 v0_0 = mMouseExec.mMTI.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMouseExec.mMTI.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMouseExec.mMTI.mpArray[i0_3];
                v1_0 = mMouseExec.mMTI.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMouseExec.mMTI.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMouseExec.mMTI.mpArray));
    }
    mMouseExec.mMTI.mBufsiz = 0;
    mMouseExec.mMTI.mLength = 0;
    mMouseExec.mIsMouseOver = false;
    mMouseExec.mIsOOMT = false;
    mMouseExec.mMouseOverIndex = 0;
    mMouseExec.mMTI.mpArray = nullptr;
}

void cControl::eraseMouseTouchList(s32 sPos) {
    for (u32 i = 0; i < this->mMouseExec.mMTI.length(); i++) {
        if (this->mMouseExec.mMTI[i]->mPos == sPos) {
            this->mMouseExec.mMTI.erase(i);
            break;
        }
    }
}

void cControl::eraseMouseTouchListVol(s32 sClickVol) {
    for (u32 i = 0; i < this->mMouseExec.mMTI.length(); i++) {
        if (this->mMouseExec.mMTI[i]->mClickVol == sClickVol) {
            this->mMouseExec.mMTI.erase(i);
            break;
        }
    }
}

void cControl::eraseMouseTouchListPosVol(s32 sPos, s32 sClickVol) {
    for (u32 i = 0; i < this->mMouseExec.mMTI.length(); i++) {
        if (this->mMouseExec.mMTI[i]->mClickVol == sClickVol && this->mMouseExec.mMTI[i]->mPos == sPos) {
            this->mMouseExec.mMTI.erase(i);
            break;
        }
    }
}

void cControl::setMouseTouchListPos(u32 uIdx, s32 sPos) {
    if (uIdx < mMouseExec.mMTI.mLength) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.getBuffer()[static_cast<int>(uIdx)]) + 56) = static_cast<unsigned int>(sPos);
    }
}

void cControl::setMouseTouchListMask(u32 uIdx, cGUIObject* pObjMask) {
    if (uIdx < mMouseExec.mMTI.length()) {
        mMouseExec.mMTI[uIdx]->mpObjMask = pObjMask;
        if (pObjMask != nullptr) {
            orMouseTouchListFlg(uIdx, 4);
        } else {
            clrMouseTouchListFlg(uIdx, 4);
        }
    }
}

s32 cControl::getMouseOverPos() const {
    if (mMouseExec.mIsMouseOver) {
        if (mMouseExec.mMouseOverIndex < mMouseExec.mMTI.mLength) {
            const cMouseExecution::cMouseTouchInfo* pInfo = static_cast<const cMouseExecution::cMouseTouchInfo*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]);
            if (pInfo != nullptr) {
                return pInfo->mPos;
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

s32 cControl::getMouseOverClickVol() const {
    if (mMouseExec.mIsMouseOver) {
        if (mMouseExec.mMouseOverIndex < mMouseExec.mMTI.mLength) {
            const cMouseExecution::cMouseTouchInfo* pInfo = static_cast<const cMouseExecution::cMouseTouchInfo*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]);
            if (pInfo != nullptr) {
                return pInfo->mClickVol;
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

void cControl::setMouseTouchListLimitedReason(u32 uIdx, u32 limitedReasonFlags) {
    if (uIdx < mMouseExec.mMTI.mLength) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.getBuffer()[static_cast<int>(uIdx)]) + 88) = limitedReasonFlags;
    }
}

void cControl::setMouseTouchListData(u32 uIdx, MtObject* pData) {
    if (uIdx < mMouseExec.mMTI.length()) {
        mMouseExec.mMTI[uIdx]->mpData = pData;
    }
}

void cControl::setUsePresetSE(bool bUse) {
    mUsePresetSE = bUse;
}

void cControl::reqPresetSE(cControl::Message* pMsg) {
    if (mUsePresetSE) {
        if (pMsg != nullptr) {
            if (pMsg->reason <= 49) {
                reqPresetSE(pMsg->reason);
            }
        }
    }
}

bool cControl::isCanUsePresetSE(cControl::Message* pMsg) {
    if (mUsePresetSE) {
        if (pMsg != nullptr) {
            return pMsg->reason <= 49;
        }
    }
    return false;
}

void cControl::reqPresetSE(nGUIExt::MSG_REASON reason) {
    if (mUsePresetSE) {
        if (reason <= 49) {
            if (mTblPresetSE[reason] != 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, mTblPresetSE[reason]);
            }
        }
    }
}

void cControl::setPresetSE(u32 uIdx, u32 uSEId) {
    if (uIdx <= 49u) {
        mTblPresetSE[uIdx] = uSEId;
    }
}

u32 cControl::getPresetSEId(nGUIExt::MSG_REASON reason) const {
    if (static_cast<unsigned int>(reason) <= 49) {
        return mTblPresetSE[reason];
    } else {
        return 0;
    }
}

cControl::cMouseExecution::~cMouseExecution() {
}

f32 cControl::getRatioMultiLine(s32 DispRange) const {
    s32 scrollMaxNum;
    if (mItemNum > DispRange) {
        scrollMaxNum = mItemNum - DispRange + 1;
    } else {
        scrollMaxNum = 1;
    }
    if (mCurrentPos >= scrollMaxNum) {
        return 1.0f;
    }
    if (scrollMaxNum < 2) {
        return 0.0f;
    }
    return static_cast<f32>(mCurrentPos) / static_cast<f32>(scrollMaxNum - 1);
}

s32 cControl::getDetailPos() const {
    if (mMouseExec.mIsMouseOver) {
        if (mMouseExec.mMouseOverIndex < mMouseExec.mMTI.mLength) {
            if (mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex] != nullptr) {
                if (static_cast<int>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]) + 56)) <= -1) {
                    return getCurrentPos();
                } else {
                    return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mMouseExec.mMTI.mpArray[mMouseExec.mMouseOverIndex]) + 56));
                }
            } else {
                return getCurrentPos();
            }
        } else {
            return getCurrentPos();
        }
    } else {
        return getCurrentPos();
    }
}

const MtDTI& cControl::getDTI() const {
    return cControl::DTI;
}

bool cControl::isTabType() const {
    return false;
}

void cControl::setLoop(bool flag) {
    mEnableLoop = flag;
}

void cControl::setTrgLoop(bool flag) {
    mEnableTrgLoop = flag;
}

f32 cControl::getRatio() const {
    if (mItemNum > 1) {
        return static_cast<float>(mCurrentPos) / static_cast<float>(mItemNum - 1);
    } else {
        return 0.0f;
    }
}

const MtDTI& cControl::cMouseExecution::getDTI() const {
    return cControl::cMouseExecution::DTI;
}

const MtDTI& cControl::cMouseExecution::cMouseTouchInfo::getDTI() const {
    return cControl::cMouseExecution::cMouseTouchInfo::DTI;
}

template MtTypedArray<cControl::cMouseExecution::cMouseTouchInfo>::~MtTypedArray();

