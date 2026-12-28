// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtBigInt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtBigInt::MtBigInt() {
    memset(static_cast<void*>(this), 0, 1056ul);
}

MtBigInt::MtBigInt(s64 num) {
    setLongLong(num);
}

MtBigInt::MtBigInt(const MtBigInt& bi) {
    memcpy(mNumArray, bi.mNumArray, sizeof(mNumArray));
}

MtBigInt& MtBigInt::operator<<=(u32 shift_num) {
    u32 q = shift_num / BI_WORD_SIZE;
    u32 mod = shift_num % BI_WORD_SIZE;
    if (mod != 0) {
        for (u32 i = BI_ARRAY_MAX - q; i > 1; i--) {
            mNumArray[i + q - 1] = mNumArray[i - 1] << mod;
            mNumArray[i + q - 1] |= mNumArray[i - 2] >> (BI_WORD_SIZE - mod);
        }
        mNumArray[q] = mNumArray[0] << mod;
    } else if (q != 0) {
        for (u32 i = BI_ARRAY_MAX - q; i > 0; i--) {
            mNumArray[i + q - 1] = mNumArray[i - 1];
        }
    }
    for (u32 i = q; i > 0; i--) {
        mNumArray[i - 1] = 0;
    }
    return *this;
}

__attribute__((weak)) void MtBigInt::getFromBuffer(const u8* in, u32 size) {
    DDON_STUB("MtBigInt::getFromBuffer")
    /* stub */
}

void MtBigInt::set2Buffer(u8* out, u32 size) const {
    MtBigInt temp(*this);
    out += size;
    for (u32 i = 0; i < size; i++) {
        *--out = (u8)temp.mNumArray[0];
        temp >>= 8;
    }
}

MtBigInt::operator unsigned int() const {
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0);
}

MtBigInt& MtBigInt::operator>>=(u32 shift_num) {
    u32 q = shift_num / BI_WORD_SIZE;
    u32 mod = shift_num % BI_WORD_SIZE;
    if (mod != 0) {
        for (u32 i = 0; i < BI_ARRAY_MAX - q - 1; i++) {
            mNumArray[i] = mNumArray[i + q] >> mod;
            mNumArray[i] |= mNumArray[i + q + 1] << (BI_WORD_SIZE - mod);
        }
        mNumArray[BI_ARRAY_MAX - q - 1] = mNumArray[BI_ARRAY_MAX - 1] >> mod;
    } else if (q != 0) {
        for (u32 i = 0; i < BI_ARRAY_MAX - q; i++) {
            mNumArray[i] = mNumArray[i + q];
        }
    }
    for (u32 i = BI_ARRAY_MAX - q; i < BI_ARRAY_MAX; i++) {
        mNumArray[i] = 0;
    }
    return *this;
}

__attribute__((weak)) void MtBigInt::square() {
    DDON_STUB("MtBigInt::square")
    /* stub */
}

bool MtBigInt::isZero() const {
    return getUsedWordSize() == 0;
}

u32 MtBigInt::getUsedByteSize() const {
    unsigned int i0_1 = 132;
    long unsigned int v1_0;
    unsigned int v1_1;
    for (;;) {
        if (i0_1 == 0) {
            return 0;
        } else {
            v1_0 = mNumArray[i0_1 - 1u];
            if (v1_0 == 0) {
                i0_1 += 0xFFFFFFFFu;
            } else {
                v1_1 = i0_1 - 1u;
                break;
            }
        }
    }
    long unsigned int v2_0 = v1_0;
    unsigned int i2_2 = 0;
    unsigned int v3_2;
    for (;;) {
        if ((v2_0 >> 8) != 0) {
            v2_0 = v2_0 >> 8;
            i2_2 += 1u;
        } else {
            v3_2 = i2_2 + 1u;
            break;
        }
    }
    return (v1_1 * 8u) + v3_2;
}

u32 MtBigInt::getUsedBitSize() const {
    unsigned int i0_1 = 132;
    unsigned int v1_0;
    long unsigned int v1_1;
    for (;;) {
        if (i0_1 == 0) {
            return 0;
        } else {
            v1_1 = mNumArray[i0_1 - 1u];
            if (v1_1 == 0) {
                i0_1 += 0xFFFFFFFFu;
            } else {
                v1_0 = i0_1 - 1u;
                break;
            }
        }
    }
    unsigned int i2_0 = 0;
    long unsigned int v2_2 = v1_1;
    unsigned int v3_0;
    for (;;) {
        if ((v2_2 >> 1) != 0) {
            i2_0 += 1u;
            v2_2 = v2_2 >> 1;
        } else {
            v3_0 = i2_0 + 1u;
            break;
        }
    }
    return v3_0 + (v1_0 * 64u);
}

__attribute__((weak)) MtBigInt& MtBigInt::addBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::addBigInt")
    __builtin_unreachable();
}

MtBigInt& MtBigInt::subBigInt(const MtBigInt& num) {
    if (this == &num) {
        setZero();
    } else {
        u8 t0 = 0;
        for (u32 i = 0; i < BI_ARRAY_MAX; i++) {
            word t1 = mNumArray[i];
            mNumArray[i] = t1 - num.mNumArray[i] - t0;
            t0 = (mNumArray[i] > t1) | (mNumArray[i] == t1 ? t0 : 0);
        }
    }
    return *this;
}

__attribute__((weak)) MtBigInt& MtBigInt::mulBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::mulBigInt")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::divBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::divBigInt")
    __builtin_unreachable();
}

MtBigInt& MtBigInt::operator&=(const MtBigInt& num) {
    for (u32 i = 0; i < BI_ARRAY_MAX; i++) {
        mNumArray[i] &= num.mNumArray[i];
    }
    return *this;
}

MtBigInt MtBigInt::operator&(const MtBigInt& num) const {
    MtBigInt res(*this);
    res &= num;
    return res;
}

inline u32 MtBigInt::getUsedWordSize() const {
    for (u32 i = BI_ARRAY_MAX; i > 0; i--) {
        if (mNumArray[i - 1] != 0) {
            return i;
        }
    }
    return 0;
}

inline void MtBigInt::setLongLong(s64 num) {
    setZero();
    if (num < 0) {
        setNot();
    }
    mNumArray[0] = num;
}

inline void MtBigInt::setNot() {
    // unproven
    for (u32 i = 0; i < BI_ARRAY_MAX; i++) {
        mNumArray[i] = ~mNumArray[i];
    }
}

inline void MtBigInt::setZero() {
    for (u32 i = 0; i < BI_ARRAY_MAX; i++) {
        mNumArray[i] = 0;
    }
}

