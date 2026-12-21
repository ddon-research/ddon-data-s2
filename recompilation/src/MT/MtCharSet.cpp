// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtCharSet.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 MtCharset::convertUTF8toSJIS(MT_CTSTR pUtf8Str, s32 nUtf8Len, char* pSjisBuffer, s32 nSjisLen) {
    return MtCharset::fromUTF8toSJIS(reinterpret_cast<const u8*>(pUtf8Str), nUtf8Len, pSjisBuffer, nSjisLen);
}

u32 MtCharset::convertSJIStoUTF8(const char* pSjisStr, s32 nSjisLen, MT_STR pUtf8Buffer, s32 nUtf8Len) {
    return MtCharset::fromSJIStoUTF8(pSjisStr, nSjisLen, reinterpret_cast<u8*>(pUtf8Buffer), nUtf8Len);
}

__attribute__((weak)) MtCharset::eEncodingType MtCharset::estimateCharEncoding(const void* pStringIn, s32 nLength) {
    DDON_STUB("MtCharset::estimateCharEncoding")
    return {};
}

__attribute__((weak)) bool MtCharset::isAsciiString(MT_CTSTR pString, s32 nLength) {
    DDON_STUB("MtCharset::isAsciiString")
    return {};
}

u32 MtCharset::getCharLengthUTF8(const u8 c) {
    // Approximate from the ELF
    if ((c & 224) != 192) {
        if ((c & 240) != 224) {
            if ((c & 248) != 240) {
                if ((c & 252) != 248) {
                    return static_cast<u32>(((c & 254) == 252) ? 6ul : ((static_cast<unsigned long>(c) >> 7) ^ 1ul));
                } else {
                    return 5;
                }
            } else {
                return 4;
            }
        } else {
            return 3;
        }
    } else {
        return 2;
    }
}

__attribute__((weak)) u32 MtCharset::getCharLengthSJIS(const u8 c, const u8 c2, MtCharset::eElementType* pType) {
    DDON_STUB("MtCharset::getCharLengthSJIS")
    return {};
}

__attribute__((weak)) u32 MtCharset::lengthUTF8(MT_CTSTR pUtf8Str, s32 nUtf8Len) {
    DDON_STUB("MtCharset::lengthUTF8")
    return {};
}

__attribute__((weak)) u32 MtCharset::getCharUTF8(MT_STR pChar, MT_CTSTR pUtf8Str, u32 index) {
    DDON_STUB("MtCharset::getCharUTF8")
    return {};
}

__attribute__((weak)) u32 MtCharset::getUnicodeUTF8(MT_CTSTR pUtf8Str) {
    DDON_STUB("MtCharset::getUnicodeUTF8")
    return {};
}

__attribute__((weak)) u32 MtCharset::convertUTF16toUTF8(const void* pUtf16Str, s32 nUtf16Len, void* pUtf8Buffer, s32 nUtf8Len, bool isBEIfNonBOM) {
    DDON_STUB("MtCharset::convertUTF16toUTF8")
    return {};
}

__attribute__((weak)) u32 MtCharset::fromUTF8toSJIS(const u8* pUTF8, const s32 nUTF8, char* pSJIS, const s32 nSJIS) {
    DDON_STUB("MtCharset::fromUTF8toSJIS")
    return {};
}

__attribute__((weak)) u32 MtCharset::fromSJIStoUTF8(const char* pSJIS, const s32 nSJIS, u8* pUTF8, const s32 nUTF8) {
    DDON_STUB("MtCharset::fromSJIStoUTF8")
    return {};
}

__attribute__((weak)) u32 MtCharset::fromUTF16toUTF8(const u16* pUTF16, const s32 nUTF16, u8* pUTF8, const s32 nUTF8, bool isBEIfNonBOM) {
    DDON_STUB("MtCharset::fromUTF16toUTF8")
    return {};
}

MtCharset::cMultiByteSolver::cMultiByteSolver() {
    mLeadByte = 0;
    mCurrentByte = 0;
    mByteLength = 0;
    mEndIndex = 0;
}

MtCharset::cMultiByteSolver::~cMultiByteSolver() {
}

void MtCharset::cMultiByteSolver::init(MT_CTSTR str) {
    mEncoding = MtCharset::estimateCharEncoding(static_cast<const void*>(str), static_cast<s32>(static_cast<unsigned int>(strlen(str))));
}

__attribute__((weak)) void MtCharset::cMultiByteSolver::solve(MT_CTSTR str, u32 at, u32 len) {
    DDON_STUB("MtCharset::cMultiByteSolver::solve")
    /* stub */
}

bool MtCharset::cMultiByteSolver::isDividable() const {
    return mEndIndex == 0;
}

bool MtCharset::cMultiByteSolver::isLeadByte() const {
    // Approximate from the ELF
    if (mEncoding != MtCharset::ET_ASCII) {
        if (static_cast<unsigned int>(mEncoding - 2) <= 2) {
            if (mByteLength != 0) {
                if (mEndIndex == (mByteLength - 1u)) {
                    return mCurrentByte == mLeadByte;
                }
            }
        }
        return false;
    } else {
        return mCurrentByte == mLeadByte;
    }
}

u32 MtCharset::cMultiByteSolver::getRemainBytes() const {
    return mEndIndex;
}

