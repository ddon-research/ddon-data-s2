// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sIMEPS4.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cInputTextKeyboardHook.h"
#include "../../generated/shared/ime_types.h"
#include "../../generated/shared/nUnicode.h"
#include "sIME.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardExt.h"
#include "../../XFramework/sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" int sceImeClose();

inline sIMEPS4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sIMEPS4::MyDTI sIMEPS4::DTI("sIMEPS4", &::sIME::DTI, 45288ul, 0u, 0u);

nIMEPS4::InputInfo::InputInfo() {
    mEditAreaPropertys[3].index = 0;
    mEditAreaPropertys[3].length = 0;
    mEditAreaPropertys[2].length = 0;
    mEditAreaPropertys[3].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[2].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[2].index = 0;
    mEditAreaPropertys[1].index = 0;
    mEditAreaPropertys[1].length = 0;
    mEditAreaPropertys[0].length = 0;
    mEditAreaPropertys[1].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[0].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[0].index = 0;
    mEditCaretIndex = 0;
    mEditAreaNum = 0;
}

nIMEPS4::InputInfo::~InputInfo() {
}

nIMEPS4::InputInfo& nIMEPS4::InputInfo::operator=(const nIMEPS4::InputInfo& other) {
    mEditCaretIndex = other.mEditCaretIndex;
    mEditAreaNum = other.mEditAreaNum;
    mEditAreaPropertys[0] = other.mEditAreaPropertys[0];
    mEditAreaPropertys[1] = other.mEditAreaPropertys[1];
    mEditAreaPropertys[2] = other.mEditAreaPropertys[2];
    mEditAreaPropertys[3] = other.mEditAreaPropertys[3];
    return *this;
}

void nIMEPS4::InputInfo::clear() {
    mEditAreaPropertys[3].index = 0;
    mEditAreaPropertys[3].length = 0;
    mEditAreaPropertys[2].length = 0;
    mEditAreaPropertys[3].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[2].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[2].index = 0;
    mEditAreaPropertys[1].index = 0;
    mEditAreaPropertys[1].length = 0;
    mEditAreaPropertys[0].length = 0;
    mEditAreaPropertys[1].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[0].mode = ::SCE_IME_TEXT_AREA_MODE_DISABLE;
    mEditAreaPropertys[0].index = 0;
    mEditCaretIndex = 0;
    mEditAreaNum = 0;
}

u32 nIMEPS4::InputInfo::getCaretIndex() const {
    return mEditCaretIndex;
}

nIME::CHARACTER_ATTRIBUTE nIMEPS4::InputInfo::getCharacterAttribute(u32 characterIndex) const {
    uint32_t v0_2 = mEditAreaNum;
    nIME::CHARACTER_ATTRIBUTE b3_0;
    if (v0_2 == 0) {
        b3_0 = ::nIME::CHARACTER_ATTRIBUTE_CONFIRMED;
    } else {
        for (unsigned int i0_0 = 0;;) {
            if (mEditAreaPropertys[i0_0].mode != ::SCE_IME_TEXT_AREA_MODE_DISABLE) {
                if (mEditAreaPropertys[i0_0].length > 0) {
                    if (characterIndex >= mEditAreaPropertys[i0_0].index) {
                        if (characterIndex < (mEditAreaPropertys[i0_0].length + mEditAreaPropertys[i0_0].index)) {
                            if (mEditAreaPropertys[i0_0].mode == ::SCE_IME_TEXT_AREA_MODE_SELECT) {
                                return ::nIME::CHARACTER_ATTRIBUTE_SELECTED;
                            } else {
                                if (mEditAreaPropertys[i0_0].mode == ::SCE_IME_TEXT_AREA_MODE_PREEDIT) {
                                    if (characterIndex >= mEditCaretIndex) {
                                        return ::nIME::CHARACTER_ATTRIBUTE_BEFORE_CONVERT;
                                    }
                                    b3_0 = ::nIME::CHARACTER_ATTRIBUTE_CONVERTING;
                                } else {
                                    b3_0 = ::nIME::CHARACTER_ATTRIBUTE_CONFIRMED;
                                }
                                return b3_0;
                            }
                        }
                    }
                }
            }
            if ((i0_0 + 1u) < v0_2) {
                i0_0 += 1u;
            } else {
                break;
            }
        }
        b3_0 = ::nIME::CHARACTER_ATTRIBUTE_CONFIRMED;
    }
    return b3_0;
}

nIMEPS4::CandidateDispInfo::CandidateDispInfo() {
    ::memset(static_cast<void*>(&mDispList[0][0]), 0, 1120ul);
}

nIMEPS4::CandidateDispInfo::~CandidateDispInfo() {
}

nIMEPS4::CandidateDispInfo& nIMEPS4::CandidateDispInfo::operator=(const nIMEPS4::CandidateDispInfo& other) {
    mListNum = other.getListNum();
    mListSelectIndex = other.getListSelectIndex();
    ::memcpy(static_cast<void*>(&mDispList[0][0]), static_cast<const void*>(&other.mDispList[0][0]), 1120ul);
    return *this;
}

void nIMEPS4::CandidateDispInfo::clear() {
    this->::nIME::CandidateDispInfo::clear();
    ::memset(static_cast<void*>(&mDispList[0][0]), 0, 1120ul);
}

void nIMEPS4::CandidateDispInfo::setDispString(u32 dispIndex, MT_CWSTR str) {
    if (dispIndex <= 9u) {
        if (str != nullptr) {
            ::nUnicode::Copy(&mDispList[dispIndex][0], str, 55u);
        }
    }
}

MT_CWSTR nIMEPS4::CandidateDispInfo::getDispString(u32 dispIndex) const {
    if (dispIndex < getDispNum()) {
        return &mDispList[dispIndex][0];
    } else {
        return nullptr;
    }
}

u32 nIMEPS4::CandidateDispInfo::getDispNumMax() const {
    return 10;
}

__attribute__((flatten)) MtObject* sIMEPS4::MyDTI::newInstance() const {
    return new (16u) sIMEPS4;
}

void* sIMEPS4::operator new(size_t sz, u32 align) {
    return sIMEPS4::getAllocator()->memAlloc(sz, align, sIMEPS4::DTI.getID());
}

sIMEPS4::sIMEPS4() : mCandidateListNum(0u), mCandidateSelectIndex(0) {
    memset(static_cast<void*>(&mCandidateBuffer[0][0]), 0, 11200ul);
    memset(static_cast<void*>(&mWork[0]), 0, 32834ul);
}

sIMEPS4::~sIMEPS4() {
}

__attribute__((weak)) void sIMEPS4::move() {
    DDON_STUB("sIMEPS4::move")
    /* stub */
}

void sIMEPS4::EventHandler(void* arg, const SceImeEvent* e) {
    if (arg != nullptr) {
        static_cast<sIMEPS4*>(arg)->eventHandler(e);
    }
}

__attribute__((weak)) bool sIMEPS4::start(MT_CWSTR initialString, cInputTextKeyboardHook* keyboardHook) {
    DDON_STUB("sIMEPS4::start")
    return {};
}

int sIMEPS4::KeyboardFilter(const SceImeKeycode* srcKeycode, uint16_t* outKeycode, uint32_t* outStatus, void* reserved) {
    int result;
    sIMEPS4* const instance = static_cast<sIMEPS4*>(sIME::getInstance());
    if (instance != nullptr) {
        result = static_cast<int>(cInputTextKeyboardHook::OnKeyEvent(instance->mKeyboardHook, srcKeycode, outKeycode, outStatus)) - 1;
    } else {
        result = -1;
    }
    return result;
}

void sIMEPS4::end() {
    if (!isActive()) {
        return;
    }
    this->sIME::end();
    sceImeClose();
}

bool sIMEPS4::confirm() {
    if (sceImeClose() != 0) {
        return false;
    } else {
        nUnicode::Copy(&mConfirmBuffer[0], &mEditBuffer[0], 2048u);
        return true;
    }
}

bool sIMEPS4::cancel() {
    if (sceImeClose() != 0) {
        return false;
    } else {
        mConfirmBuffer[0] = static_cast<wchar_t>(0);
        return true;
    }
}

MT_CWSTR sIMEPS4::getInputString() const {
    return &mEditBuffer[0];
}

MT_CWSTR sIMEPS4::getConfirmString() const {
    return &mConfirmBuffer[0];
}

void sIMEPS4::clearConfirmString() {
    mEditBuffer[0] = static_cast<wchar_t>(0);
    mConfirmBuffer[0] = static_cast<wchar_t>(0);
}

const nIME::InputInfo& sIMEPS4::refInputInfo() const {
    return mInputInfo;
}

const nIME::CandidateDispInfo& sIMEPS4::refCandidateDispInfo() const {
    return mCandidateDispInfo;
}

__attribute__((weak)) void sIMEPS4::eventHandler(const SceImeEvent* e) {
    DDON_STUB("sIMEPS4::eventHandler")
    /* stub */
}

const MtDTI& sIMEPS4::getDTI() const {
    return sIMEPS4::DTI;
}

