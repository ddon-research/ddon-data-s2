// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sInputTextPS4.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nInputText.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sIME.h"
#include "sIMEPS4.h"
#include "sInputText.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sInputTextPS4::getDTI() const {
    return sInputTextPS4::DTI;
}

void* sInputTextPS4::operator new(size_t sz, u32 align) {
    return sInputTextPS4::getAllocator()->memAlloc(sz, align, sInputTextPS4::DTI.getID());
}

sInputTextPS4::sInputTextPS4() {
    sInputText::mpInstance = static_cast<sInputText*>(this);
}

sInputTextPS4::~sInputTextPS4() {
}

__attribute__((weak)) void sInputTextPS4::move() {
    DDON_STUB("sInputTextPS4::move")
    /* stub */
}

void sInputTextPS4::createProperty(MtPropertyList& s) {
    this->sInputText::createProperty(s);
}

MtUI* sInputTextPS4::createUI(MtProperty& prop) {
    return this->sInputText::createUI(prop);
}

bool sInputTextPS4::startInput(MT_CWSTR initText, u32 maxCharacterCount, sInputText::MODE mode, bool isImeOn, bool isPassword, cInputTextKeyboardHook* keyboardHook) {
    if (sIME::getInstance()->start(initText, keyboardHook)) {
        if (this->sInputText::startInput(static_cast<MT_CWSTR>(nullptr), maxCharacterCount, mode, true, isPassword, keyboardHook)) {
            mContext.mIsImeAvailable = true;
            mContext.mIsImeOn = true;
            mContext.mState = mContext.mState | 8u;
            return true;
        }
    }
    return false;
}

void sInputTextPS4::endInput() {
    if (sIME::getInstance()->isActive()) {
        sIME::getInstance()->end();
    }
    this->sInputText::endInput();
}

void sInputTextPS4::completeComposition() {
    if (sIME::getInstance()->isActive()) {
        sIME::getInstance()->confirm();
        mContext.mInputString.insert(sIME::getInstance()->getConfirmString());
        mContext.mInputString.cut(mCharCountMax);
        sIME::getInstance()->end();
    }
    mContext.clearComp();
    mContext.mState = (mContext.mState & 0xFFFFFFF5u) | 2u;
}

void sInputTextPS4::cancelComposition() {
    if (sIME::getInstance()->isActive()) {
        sIME::getInstance()->cancel();
        sIME::getInstance()->end();
    }
    mContext.clearComp();
    mContext.mState = (mContext.mState & 0xFFFFFFF3u) | 4u;
}

__attribute__((weak)) void sInputTextPS4::updateImeInput() {
    DDON_STUB("sInputTextPS4::updateImeInput")
    /* stub */
}

inline sInputTextPS4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sInputTextPS4::MyDTI sInputTextPS4::DTI("sInputTextPS4", &::sInputText::DTI, 65200ul, 0u, 0u);

MtObject* sInputTextPS4::MyDTI::newInstance() const {
    return new (16u) sInputTextPS4;
}

