// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sInputText.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cSystem.h"
#include "nInputText.h"
#include "../../XFramework/sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sInputText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sInputText::MyDTI sInputText::DTI("sInputText", &::cSystem::DTI, 65200ul, 0u, 0u);

sInputText* sInputText::mpInstance;

__attribute__((flatten)) MtObject* sInputText::MyDTI::newInstance() const {
    return new (16u) sInputText;
}

sInputText::sInputText() : mMode(static_cast<sInputText::MODE>(0)), mCharCountMax(1u), mKeyboardHook(static_cast<cInputTextKeyboardHook*>(nullptr)), mCaretReset(false), mIsPassword(false), mCaretTimer(0u), mDeltaTime(0u), mCaretBlinkTime(0u), mPrevTimer(0ul) {
}

sInputText::~sInputText() {
    sInputText::mpInstance = nullptr;
}

void sInputText::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sInputText::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sInputText::move() {
}

bool sInputText::startInput(MT_CWSTR initText, u32 maxCharacterCount, sInputText::MODE mode, bool isImeOn, bool isPassword, cInputTextKeyboardHook* keyboardHook) {
    mMode = mode;
    mCharCountMax = (maxCharacterCount <= 1023u) ? maxCharacterCount : 1023u;
    mContext.mState = 0;
    mContext.mInputString.clear();
    if (initText != nullptr) {
        if ((*initText) != static_cast<wchar_t>(0)) {
            mContext.mInputString.copy(initText);
            mContext.mInputString.cut(mCharCountMax);
        }
    }
    mContext.mState = mContext.mState | 1u;
    mCaretReset = true;
    mPrevTimer = 0;
    mIsPassword = isPassword;
    mKeyboardHook = keyboardHook;
    return true;
}

void sInputText::endInput() {
    mKeyboardHook = nullptr;
    mContext.clear();
    mContextBackup.clear();
}

void sInputText::completeComposition() {
}

void sInputText::cancelComposition() {
}

void sInputText::forceBackupContext() {
    mContextBackup.copy(mContext);
}

u32 sInputText::getCaretBlinkTime() const {
    return 1000;
}

void sInputText::updateCaret() {
    if (isState(STATE_INPUT)) {
        if (mCaretReset) {
            mPrevTimer = 0;
            mCaretBlinkTime = getCaretBlinkTime();
            mCaretTimer = mCaretBlinkTime;
            mCaretReset = false;
            mContext.mCaretDisp = true;
        } else {
            updateDeltaTime();
            if (mCaretTimer <= mDeltaTime) {
                mCaretTimer = getCaretBlinkTime();
                mCaretBlinkTime = mCaretTimer;
                mContext.mCaretDisp = !mContext.mCaretDisp;
            } else {
                mCaretTimer -= mDeltaTime;
            }
        }
    }
}

bool sInputText::processKeyEscape() {
    mContext.mState = mContext.mState | 4u;
    return true;
}

bool sInputText::processKeyEnter() {
    mContext.mState = mContext.mState | 2u;
    return true;
}

const MtDTI& sInputText::getDTI() const {
    return sInputText::DTI;
}

