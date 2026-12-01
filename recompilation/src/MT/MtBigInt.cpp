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
    DDON_STUB("MtBigInt::MtBigInt")
    /* stub */
}

__attribute__((noinline)) MtBigInt::MtBigInt(const MtBigInt& bi) {
    memcpy(mNumArray, bi.mNumArray, sizeof(mNumArray));
}

MtBigInt::operator unsigned int() const {
    // Approximate from the ELF
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0);
}

__attribute__((weak)) MtBigInt& MtBigInt::addBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::addBigInt")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::subBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::subBigInt")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::mulBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::mulBigInt")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::divBigInt(const MtBigInt& num) {
    DDON_STUB("MtBigInt::divBigInt")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::operator<<=(u32 shift_num) {
    DDON_STUB("MtBigInt::operator<<=")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::operator>>=(u32 shift_num) {
    DDON_STUB("MtBigInt::operator>>=")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt& MtBigInt::operator&=(const MtBigInt& num) {
    DDON_STUB("MtBigInt::operator&=")
    __builtin_unreachable();
}

__attribute__((weak)) MtBigInt MtBigInt::operator&(const MtBigInt& num) const {
    DDON_STUB("MtBigInt::operator&")
    __builtin_unreachable();
}

__attribute__((weak)) void MtBigInt::square() {
    DDON_STUB("MtBigInt::square")
    /* stub */
}

__attribute__((weak)) bool MtBigInt::isZero() const {
    DDON_STUB("MtBigInt::isZero")
    return {};
}

u32 MtBigInt::getUsedByteSize() const {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void MtBigInt::getFromBuffer(const u8* in, u32 size) {
    DDON_STUB("MtBigInt::getFromBuffer")
    /* stub */
}

__attribute__((weak)) void MtBigInt::set2Buffer(u8* out, u32 size) const {
    DDON_STUB("MtBigInt::set2Buffer")
    /* stub */
}

