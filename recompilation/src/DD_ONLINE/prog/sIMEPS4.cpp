// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sIMEPS4.h"
#include "../../generated/shared/ime_types.h"
#include "../../generated/shared/nUnicode.h"
#include "sIME.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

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

__attribute__((weak)) void nIMEPS4::CandidateDispInfo::setDispString(u32 dispIndex, MT_CWSTR str) {
    if (dispIndex < 10u && str != nullptr) {
        nUnicode::Copy(mDispList[dispIndex], str, 55u);
    }
}

__attribute__((weak)) MT_CWSTR nIMEPS4::CandidateDispInfo::getDispString(u32 dispIndex) const {
    DDON_STUB("nIMEPS4::CandidateDispInfo::getDispString")
    return {};
}

u32 nIMEPS4::CandidateDispInfo::getDispNumMax() const {
    return 10;
}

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

__attribute__((weak)) nIMEPS4::InputInfo& nIMEPS4::InputInfo::operator=(const nIMEPS4::InputInfo& other) {
    DDON_STUB("nIMEPS4::InputInfo::operator=")
    __builtin_unreachable();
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

__attribute__((weak)) nIME::CHARACTER_ATTRIBUTE nIMEPS4::InputInfo::getCharacterAttribute(u32 characterIndex) const {
    DDON_STUB("nIMEPS4::InputInfo::getCharacterAttribute")
    return {};
}

