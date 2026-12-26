// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nInputText.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../generated/shared/nUnicode.h"
#include "sIME.h"
#include "sIMEPS4.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nInputText::CandidateList::CandidateList() {
}

nInputText::CandidateList::~CandidateList() {
}

nInputText::CandidateList& nInputText::CandidateList::operator=(const nInputText::CandidateList& other) {
    mCandidateDispInfo = other.mCandidateDispInfo;
    return *this;
}

u32 nInputText::CandidateList::getDispStartIndex() const {
    return mCandidateDispInfo.getDispStartIndex();
}

u32 nInputText::CandidateList::getDispNum() const {
    return mCandidateDispInfo.getDispNum();
}

MT_CWSTR nInputText::CandidateList::getDispString(u32 dispIndex) const {
    return static_cast<const ::nIMEPS4::CandidateDispInfo&>(mCandidateDispInfo).::nIMEPS4::CandidateDispInfo::getDispString(dispIndex);
}

u32 nInputText::CandidateList::getCandidateListCount() const {
    return mCandidateDispInfo.mListNum;
}

u32 nInputText::CandidateList::getCandidateListSelectIndex() const {
    return mCandidateDispInfo.mListSelectIndex;
}

nInputText::Context::Context() {
    mState = 0;
    mInputString.mIndex = 0;
    mInputString.mSelectIndex = 0xFFFFFFFF;
    mInputString.mBuffer[0] = static_cast<wchar_t>(0);
    mInputString.mBufferUtf8[0] = 0;
    mConvertInfo.mString.mIndex = 0;
    mConvertInfo.mString.mSelectIndex = 0xFFFFFFFF;
    mConvertInfo.mString.mBuffer[0] = static_cast<wchar_t>(0);
    mConvertInfo.mString.mBufferUtf8[0] = 0;
    mConvertInfo.mInputInfo.::nIMEPS4::InputInfo::clear();
    mCandidateList.mCandidateDispInfo.::nIMEPS4::CandidateDispInfo::clear();
    mCaretDisp = false;
    mIsImeAvailable = false;
    mIsImeOn = false;
    mConversionMode = 0;
}

void nInputText::Context::clear() {
    mState = 0;
    mInputString.mIndex = 0;
    mInputString.mSelectIndex = 0xFFFFFFFF;
    mInputString.mBuffer[0] = static_cast<wchar_t>(0);
    mInputString.mBufferUtf8[0] = 0;
    mConvertInfo.mString.mIndex = 0;
    mConvertInfo.mString.mSelectIndex = 0xFFFFFFFF;
    mConvertInfo.mString.mBuffer[0] = static_cast<wchar_t>(0);
    mConvertInfo.mString.mBufferUtf8[0] = 0;
    mConvertInfo.mInputInfo.::nIMEPS4::InputInfo::clear();
    mCandidateList.mCandidateDispInfo.::nIMEPS4::CandidateDispInfo::clear();
    mCaretDisp = false;
    mIsImeAvailable = false;
    mIsImeOn = false;
    mConversionMode = 0;
}

void nInputText::Context::copy(const nInputText::Context& other) {
    mState = other.mState;
    mInputString.copy(other.mInputString);
    mConvertInfo.mString.copy(other.mConvertInfo.mString);
    mConvertInfo.mInputInfo = other.mConvertInfo.mInputInfo;
    mCandidateList.mCandidateDispInfo = other.mCandidateList.mCandidateDispInfo;
    mCaretDisp = other.mCaretDisp;
    mIsImeAvailable = other.mIsImeAvailable;
    mIsImeOn = other.mIsImeOn;
    mConversionMode = other.mConversionMode;
}

void nInputText::Context::clearComp() {
    mConvertInfo.mString.mIndex = 0;
    mConvertInfo.mString.mSelectIndex = 0xFFFFFFFF;
    mConvertInfo.mString.mBuffer[0] = static_cast<wchar_t>(0);
    mConvertInfo.mString.mBufferUtf8[0] = 0;
    mConvertInfo.mInputInfo.::nIMEPS4::InputInfo::clear();
}

nInputText::ConvertInfo::ConvertInfo() {
    mString.mIndex = 0;
    mString.mSelectIndex = 0xFFFFFFFF;
    mString.mBuffer[0] = static_cast<wchar_t>(0);
    mString.mBufferUtf8[0] = 0;
    mInputInfo.::nIMEPS4::InputInfo::clear();
}

void nInputText::ConvertInfo::copy(const nInputText::ConvertInfo& other) {
    mString.copy(other.mString);
    mInputInfo = other.mInputInfo;
}

u32 nInputText::ConvertInfo::getCaretPos() const {
    return static_cast<const ::nIMEPS4::InputInfo&>(mInputInfo).::nIMEPS4::InputInfo::getCaretIndex();
}

nInputText::CHARACTER_ATTRIBUTE nInputText::ConvertInfo::getCharacterAttribute(u32 charcterIndex) const {
    switch (static_cast<unsigned int>(mInputInfo.::nIMEPS4::InputInfo::getCharacterAttribute(charcterIndex) - 1)) {
        case 0:
        {
            return ::nInputText::CHARACTER_ATTRIBUTE_SELECTED;
        }
        case 1:
        {
            return ::nInputText::CHARACTER_ATTRIBUTE_BEFORE_CONVERT;
        }
        case 2:
        {
            return ::nInputText::CHARACTER_ATTRIBUTE_CONVERTING;
        }
        default:
        {
            return ::nInputText::CHARACTER_ATTRIBUTE_CONFIRMED;
        }
    }
}

nInputText::cUnicodeString::cUnicodeString() {
    mIndex = 0;
    mSelectIndex = 0xFFFFFFFF;
    mBuffer[0] = static_cast<wchar_t>(0);
    mBufferUtf8[0] = 0;
}

nInputText::cUnicodeString::~cUnicodeString() {
}

void nInputText::cUnicodeString::clear() {
    mIndex = 0;
    mSelectIndex = 0xFFFFFFFF;
    mBuffer[0] = static_cast<wchar_t>(0);
    mBufferUtf8[0] = 0;
}

bool nInputText::cUnicodeString::getSelectRange(u32* pTop, u32* pLen, u32* pEnd) const {
    // Approximate from the ELF
    const u32 t0 = mSelectIndex;
    if (t0 != 0xFFFFFFFFu) {
        const u32 t1 = mIndex;
        if (t0 == t1) {
            return false;
        } else {
            if (pTop != nullptr) {
                *pTop = (t0 < t1) ? t0 : t1;
            }
            if (pLen != nullptr) {
                *pLen = ((t0 < t1) ? t1 : t0) - ((t0 < t1) ? t0 : t1);
            }
            if (pEnd != nullptr) {
                *pEnd = (t0 < t1) ? t1 : t0;
            }
            return true;
        }
    } else {
        return false;
    }
}

bool nInputText::cUnicodeString::forward() {
    const u32 forward_index = ::nUnicode::GetForward(&mBuffer[0], mIndex);
    if (forward_index != 0xFFFFFFFFu) {
        mIndex = forward_index;
        return true;
    } else {
        return false;
    }
}

u32 nInputText::cUnicodeString::insert(MT_CWSTR src) {
    const u32 insert_num = ::nUnicode::Insert(&mBuffer[0], src, mIndex, 1023u);
    if (insert_num != 0) {
        mIndex = mIndex + insert_num;
    }
    return insert_num;
}

u32 nInputText::cUnicodeString::copy(MT_CWSTR src) {
    mIndex = ::nUnicode::Copy(&mBuffer[0], src, 1023u);
    return mIndex;
}

void nInputText::cUnicodeString::copy(const nInputText::cUnicodeString& other) {
    ::memcpy(static_cast<void*>(&mBuffer[0]), static_cast<const void*>(&other.mBuffer[0]), 4096ul);
    mIndex = other.getIndex();
    mSelectIndex = other.getSelectIndex();
}

void nInputText::cUnicodeString::cut(u32 maxCharacterCount) {
    const u32 index = ::nUnicode::GetIndexFromCount(&mBuffer[0], maxCharacterCount);
    mBuffer[index] = static_cast<wchar_t>(0);
    if (index < mIndex) {
        mIndex = index;
        if (mSelectIndex != 0xFFFFFFFFu) {
            if (mIndex < mSelectIndex) {
                mSelectIndex = mIndex;
            }
        }
    } else {
        if (mSelectIndex != 0xFFFFFFFFu) {
            if (index < mSelectIndex) {
                mSelectIndex = index;
            }
        }
    }
}

u32 nInputText::cUnicodeString::getCharacterIndex() const {
    return ::nUnicode::GetCharacterCount(&mBuffer[0], mIndex);
}

u32 nInputText::cUnicodeString::getCharacterCount() const {
    return ::nUnicode::GetCharacterCount(&mBuffer[0], 0xFFFFFFFFu);
}

MT_CTSTR nInputText::cUnicodeString::getUtf8() {
    ::nUnicode::ConvertUcs16toUtf8(&mBufferUtf8[0], &mBuffer[0], 1023u);
    return &mBufferUtf8[0];
}

