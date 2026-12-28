// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtCharSet.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) u32 MtCharset::fromUTF8toSJIS(const u8* pUTF8, const s32 nUTF8, char* pSJIS, const s32 nSJIS) {
    DDON_STUB("MtCharset::fromUTF8toSJIS")
    return {};
}

u32 MtCharset::getCharLengthUTF8(const u8 c) {
    u32 nLegnth = 0;
    if (c <= 0x7f) {
        nLegnth = 1;
    }
    if (0xc0 <= c && c <= 0xdf) {
        nLegnth = 2;
    } else if (0xe0 <= c && c <= 0xef) {
        nLegnth = 3;
    } else if (0xf0 <= c && c <= 0xf7) {
        nLegnth = 4;
    } else if (0xf8 <= c && c <= 0xfb) {
        nLegnth = 5;
    } else if (0xfc <= c && c <= 0xfd) {
        nLegnth = 6;
    }
    return nLegnth;
}

__attribute__((weak)) u32 MtCharset::fromSJIStoUTF8(const char* pSJIS, const s32 nSJIS, u8* pUTF8, const s32 nUTF8) {
    DDON_STUB("MtCharset::fromSJIStoUTF8")
    return {};
}

u32 MtCharset::getCharLengthSJIS(const u8 c, const u8 c2, MtCharset::eElementType* pType) {
    u32 nLegnth = 0;
    eElementType type = TYPE_UNKNOWN;
    if (c <= 0x7f) {
        nLegnth = 1;
        type = TYPE_ASCII;
    } else if (0x81 <= c && c <= 0x9f && ((0x40 <= c2 && c2 <= 0x7e) || (0x80 <= c2 && c2 <= 0xfc))) {
        nLegnth = 2;
        type = TYPE_KANJI;
    } else if (0xa1 <= c && c <= 0xdf) {
        nLegnth = 1;
        type = TYPE_KANA;
    } else if (0xe0 <= c && c <= 0xef && ((0x40 <= c2 && c2 <= 0x7e) || (0x80 <= c2 && c2 <= 0xfc))) {
        nLegnth = 2;
        type = TYPE_KANJI;
    }
    if (pType != nullptr) {
        *pType = type;
    }
    return nLegnth;
}

u32 MtCharset::fromUTF16toUTF8(const u16* pUTF16, const s32 nUTF16, u8* pUTF8, const s32 nUTF8, bool isBEIfNonBOM) {
    if (pUTF8 != nullptr && nUTF8 <= 0) {
        return -1;
    }
    s32 tmpUTF16 = nUTF16;
    if (nUTF16 < 0) {
        tmpUTF16 = 0;
        for (const u16* p = pUTF16; *p != 0; ++p) {
            ++tmpUTF16;
        }
    }
    s32 tmpUTF8 = pUTF8 != nullptr ? nUTF8 : 0;
    if (pUTF8 != nullptr) {
        --tmpUTF8;
    }
    bool isBE = *pUTF16 == 0xfffe;
    bool isLE = *pUTF16 == 0xfeff;
    const bool hasBOM = isLE || isBE;
    if (hasBOM) {
        ++pUTF16;
        --tmpUTF16;
    } else {
        isBE = isBEIfNonBOM;
    }
    for (; *pUTF16 != 0 && tmpUTF16 != 0 && (pUTF8 == nullptr || tmpUTF8 != 0); ++pUTF16, --tmpUTF16) {
        const u16 c = isBE ? static_cast<u16>((*pUTF16 << 8) | (*pUTF16 >> 8)) : *pUTF16;
        const u32 byte = getCharLengthUTF16(c, nullptr);
        switch (byte) {
        case 1:
            if (pUTF8 != nullptr) {
                *pUTF8 = c & 0x7f;
                ++pUTF8;
                --tmpUTF8;
            } else {
                ++tmpUTF8;
            }
            break;
        case 2:
            if (pUTF8 != nullptr) {
                pUTF8[0] = 0xc0 | ((c >> 6) & 0x1f);
                pUTF8[1] = 0x80 | (c & 0x3f);
                pUTF8 += 2;
                tmpUTF8 -= 2;
            } else {
                tmpUTF8 += 2;
            }
            break;
        case 3:
            if (pUTF8 != nullptr) {
                pUTF8[0] = 0xe0 | (c >> 12);
                pUTF8[1] = 0x80 | ((c >> 6) & 0x3f);
                pUTF8[2] = 0x80 | (c & 0x3f);
                pUTF8 += 3;
                tmpUTF8 -= 3;
            } else {
                tmpUTF8 += 3;
            }
            break;
        default:
            if (pUTF8 != nullptr) {
                *pUTF8 = ' ';
                ++pUTF8;
                --tmpUTF8;
            } else {
                ++tmpUTF8;
            }
            break;
        }
    }
    if (pUTF8 != nullptr) {
        *pUTF8 = 0;
        return nUTF8 - tmpUTF8;
    }
    return tmpUTF8 + 1;
}

u32 MtCharset::convertUTF8toSJIS(MT_CTSTR pUtf8Str, s32 nUtf8Len, char* pSjisBuffer, s32 nSjisLen) {
    return MtCharset::fromUTF8toSJIS(reinterpret_cast<const u8*>(pUtf8Str), nUtf8Len, pSjisBuffer, nSjisLen);
}

u32 MtCharset::convertSJIStoUTF8(const char* pSjisStr, s32 nSjisLen, MT_STR pUtf8Buffer, s32 nUtf8Len) {
    return MtCharset::fromSJIStoUTF8(pSjisStr, nSjisLen, reinterpret_cast<u8*>(pUtf8Buffer), nUtf8Len);
}

MtCharset::eEncodingType MtCharset::estimateCharEncoding(const void* pStringIn, s32 nLength) {
    const u8* pString = static_cast<const u8*>(pStringIn);
    eEncodingType ret = ET_UNKNOWN;
    enum eSearchState {
        SS_FIND_SIZE,
        SS_CHECK_RANGE,
        SS_FATAL,
    };
    if (isAsciiString(reinterpret_cast<MT_CTSTR>(pString), nLength)) {
        ret = ET_ASCII;
    }
    u32 sjis_byte = 0;
    if (ret == ET_UNKNOWN) {
        eSearchState state = SS_FIND_SIZE;
        u32 sizeByte = 0;
        eElementType typeElement = TYPE_UNKNOWN;
        for (s32 i = 0; i < nLength && state != SS_FATAL; i++) {
            const u8 c = pString[i];
            const u8 c2 = (i == nLength - 1) ? 0 : pString[i + 1];
            switch (state) {
            case SS_FIND_SIZE:
                sizeByte = getCharLengthSJIS(c, c2, &typeElement);
                if (sizeByte == 0) {
                    sjis_byte = 0;
                    state = SS_FATAL;
                    break;
                }
                if (typeElement == TYPE_KANJI) {
                    sjis_byte += 2;
                }
                state = SS_CHECK_RANGE;
            case SS_CHECK_RANGE:
                sizeByte--;
                if (sizeByte == 0) {
                    state = SS_FIND_SIZE;
                    if (typeElement == TYPE_KANJI && !((0x40 <= c && c <= 0x7e) || (0x80 <= c && c <= 0xfc))) {
                        sjis_byte = 0;
                        state = SS_FATAL;
                    }
                }
                break;
            }
        }
        if (state != SS_FATAL) {
            ret = ET_SJIS;
        }
    }
    u32 utf8_byte = 0;
    if (ret != ET_ASCII) {
        static const u8 bom[3] = {0xef, 0xbb, 0xbf};
        const bool isFoundBom = memcmp(pString, bom, 3) == 0;
        eSearchState state = SS_FIND_SIZE;
        u32 sizeByte = 0;
        u32 sizeByteOrigin = 0;
        for (s32 i = isFoundBom ? 3 : 0; i < nLength && state != SS_FATAL; i++) {
            const u8 c = pString[i];
            switch (state) {
            case SS_FIND_SIZE:
                sizeByte = getCharLengthUTF8(c);
                if (sizeByte == 0) {
                    utf8_byte = 0;
                    state = SS_FATAL;
                } else {
                    state = SS_CHECK_RANGE;
                }
                utf8_byte += sizeByte;
                sizeByteOrigin = sizeByte;
            case SS_CHECK_RANGE:
                if (sizeByteOrigin > sizeByte) {
                    if (!(0x80 <= c && c <= 0xbf)) {
                        utf8_byte = 0;
                        state = SS_FATAL;
                        break;
                    }
                }
                sizeByte--;
                if (sizeByte == 0) {
                    state = SS_FIND_SIZE;
                }
                break;
            }
        }
        if (state != SS_FATAL) {
            ret = isFoundBom ? ET_UTF8 : ET_UTF8N;
        }
    }
    if ((ret == ET_UTF8 || ret == ET_UTF8N) && sjis_byte > utf8_byte) {
        ret = ET_SJIS;
    }
    return ret;
}

bool MtCharset::isAsciiString(MT_CTSTR pString, s32 nLength) {
    bool isConsistOfAscii = true;
    const u8* pCheck = reinterpret_cast<const u8*>(pString);
    const u8* pTail = pCheck + (nLength < 0 ? strlen(pString) : nLength);
    while (pCheck != pTail && *pCheck != 0) {
        if ((*pCheck & 0x80) != 0) {
            isConsistOfAscii = false;
            break;
        }
        ++pCheck;
    }
    return isConsistOfAscii;
}

u32 MtCharset::lengthUTF8(MT_CTSTR pUtf8Str, s32 nUtf8Len) {
    if (nUtf8Len == -1) {
        nUtf8Len = strlen(pUtf8Str);
    }
    u32 count = 0;
    s32 pos = 0;
    const u8* ptr = reinterpret_cast<const u8*>(pUtf8Str);
    while (pos < nUtf8Len) {
        if ((ptr[pos] & 0x80) == 0) {
            pos += 1;
        } else if ((ptr[pos] & 0xe0) == 0xc0) {
            pos += 2;
        } else if ((ptr[pos] & 0xf0) == 0xe0) {
            pos += 3;
        } else if ((ptr[pos] & 0xf8) == 0xf0) {
            pos += 4;
        } else if ((ptr[pos] & 0xfc) == 0xf8) {
            pos += 5;
        } else if ((ptr[pos] & 0xfe) == 0xfc) {
            pos += 6;
        } else {
            return 0;
        }
        ++count;
    }
    return count;
}

u32 MtCharset::getCharUTF8(MT_STR pChar, MT_CTSTR pUtf8Str, u32 index) {
    u32 count = 0;
    u32 add = 0;
    u32 length = strlen(pUtf8Str);
    const u8* ptr = reinterpret_cast<const u8*>(pUtf8Str);
    for (u32 pos = 0; pos < length; pos += add) {
        if ((ptr[pos] & 0x80) == 0) {
            add = 1;
        } else if ((ptr[pos] & 0xe0) == 0xc0) {
            add = 2;
        } else if ((ptr[pos] & 0xf0) == 0xe0) {
            add = 3;
        } else if ((ptr[pos] & 0xf8) == 0xf0) {
            add = 4;
        } else if ((ptr[pos] & 0xfc) == 0xf8) {
            add = 5;
        } else if ((ptr[pos] & 0xfe) == 0xfc) {
            add = 6;
        } else {
            return 0;
        }
        if (count == index) {
            for (u32 i = 0; i < add; ++i) {
                pChar[i] = ptr[pos + i];
            }
            break;
        }
        ++count;
    }
    return add;
}

u32 MtCharset::getUnicodeUTF8(MT_CTSTR pUtf8Str) {
    const u8* ptr = reinterpret_cast<const u8*>(pUtf8Str);
    if ((ptr[0] & 0x80) == 0) {
        return ptr[0];
    }
    u32 ret = 0;
    if ((ptr[0] & 0xe0) == 0xc0) {
        ret = ((ptr[0] & 0x1f) << 6) | (ptr[1] & 0x3f);
    } else if ((ptr[0] & 0xf0) == 0xe0) {
        ret = ((ptr[0] & 0x0f) << 12) | ((ptr[1] & 0x3f) << 6) | (ptr[2] & 0x3f);
    } else if ((ptr[0] & 0xf8) == 0xf0) {
        ret = ((ptr[0] & 0x07) << 18) | ((ptr[1] & 0x3f) << 12) | ((ptr[2] & 0x3f) << 6) | (ptr[3] & 0x3f);
    } else if ((ptr[0] & 0xfc) == 0xf8) {
        ret = ((ptr[0] & 0x03) << 24) | ((ptr[1] & 0x3f) << 18) | ((ptr[2] & 0x3f) << 12) | ((ptr[3] & 0x3f) << 6) | (ptr[4] & 0x3f);
    } else if ((ptr[0] & 0xfe) == 0xfc) {
        ret = ((ptr[0] & 0x01) << 30) | ((ptr[1] & 0x3f) << 24) | ((ptr[2] & 0x3f) << 18) | ((ptr[3] & 0x3f) << 12) | ((ptr[4] & 0x3f) << 6) | (ptr[5] & 0x3f);
    }
    return ret;
}

u32 MtCharset::convertUTF16toUTF8(const void* pUtf16Str, s32 nUtf16Len, void* pUtf8Buffer, s32 nUtf8Len, bool isBEIfNonBOM) {
    return fromUTF16toUTF8(static_cast<const u16*>(pUtf16Str), nUtf16Len, static_cast<u8*>(pUtf8Buffer), nUtf8Len, isBEIfNonBOM);
}

MtCharset::cMultiByteSolver::cMultiByteSolver() {
    mLeadByte = 0;
    mCurrentByte = 0;
    mByteLength = 0;
    mEndIndex = 0;
}

void MtCharset::cMultiByteSolver::init(MT_CTSTR str) {
    mEncoding = MtCharset::estimateCharEncoding(static_cast<const void*>(str), static_cast<s32>(static_cast<unsigned int>(strlen(str))));
}

MtCharset::cMultiByteSolver::~cMultiByteSolver() {
}

void MtCharset::cMultiByteSolver::solve(MT_CTSTR str, u32 at, u32 len) {
    const u8 c = str[at];
    switch (mEncoding) {
    case ET_SJIS:
        if (mLeadByte == 0) {
            if ((0x80 <= c && c <= 0x9f) || (0xe0 <= c && c <= 0xfc)) {
                mLeadByte = c;
                mByteLength = mEndIndex = 2;
            }
        }
        break;
    case ET_UTF8:
    case ET_UTF8N:
        if (mLeadByte == 0) {
            const u32 size = (0xc0 <= c && c <= 0xdf) ? 2 : (0xe0 <= c && c <= 0xef) ? 3 : (0xf0 <= c && c <= 0xf7) ? 4 : (0xf8 <= c && c <= 0xfb) ? 5 : (0xfc <= c && c <= 0xfd) ? 6 : 0;
            if (size != 0) {
                mLeadByte = c;
                mByteLength = mEndIndex = size;
            }
        }
        break;
    default:
        break;
    }
    mCurrentByte = c;
    if (mEndIndex != 0) {
        --mEndIndex;
        if (mEndIndex == 0) {
            mLeadByte = 0;
            mByteLength = 0;
        }
    }
}

bool MtCharset::cMultiByteSolver::isDividable() const {
    return mEndIndex == 0;
}

bool MtCharset::cMultiByteSolver::isLeadByte() const {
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

inline u32 MtCharset::getCharLengthUTF16(const u16 c, bool* pSurrogate) {
    // unproven
    const u16 t1 = c & 0xfc00;
    if (t1 == 0xd800 || t1 == 0xdc00) {
        return 0;
    }
    if (c < 0x80) {
        return 1;
    }
    if (c < 0x800) {
        return 2;
    }
    return 3;
}

