// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cCamellia.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u8 SIGMA[48] = {
    160,
    158,
    102,
    127,
    59,
    204,
    144,
    139,
    182,
    122,
    232,
    88,
    76,
    170,
    115,
    178,
    198,
    239,
    55,
    47,
    233,
    79,
    130,
    190,
    84,
    255,
    83,
    165,
    241,
    211,
    111,
    28,
    16,
    229,
    39,
    250,
    222,
    104,
    45,
    29,
    176,
    86,
    136,
    194,
    179,
    230,
    193,
    253,
};

static const s32 KIDX1[26] = {
    0,
    0,
    4,
    4,
    0,
    0,
    4,
    4,
    4,
    4,
    0,
    0,
    4,
    0,
    4,
    4,
    0,
    0,
    0,
    0,
    4,
    4,
    0,
    0,
    4,
    4,
};

static const s32 KSFT1[26] = {
    0,
    64,
    0,
    64,
    15,
    79,
    15,
    79,
    30,
    94,
    45,
    109,
    45,
    124,
    60,
    124,
    77,
    13,
    94,
    30,
    94,
    30,
    111,
    47,
    111,
    47,
};

static const s32 KIDX2[34] = {
    0,
    0,
    12,
    12,
    8,
    8,
    4,
    4,
    8,
    8,
    12,
    12,
    0,
    0,
    4,
    4,
    0,
    0,
    8,
    8,
    12,
    12,
    0,
    0,
    4,
    4,
    8,
    8,
    4,
    4,
    0,
    0,
    12,
    12,
};

static const s32 KSFT2[34] = {
    0,
    64,
    0,
    64,
    15,
    79,
    15,
    79,
    30,
    94,
    30,
    94,
    45,
    109,
    45,
    109,
    60,
    124,
    60,
    124,
    60,
    124,
    77,
    13,
    77,
    13,
    94,
    30,
    94,
    30,
    111,
    47,
    111,
    47,
};

static u8 SBOX[256] = {
    112,
    130,
    44,
    236,
    179,
    39,
    192,
    229,
    228,
    133,
    87,
    53,
    234,
    12,
    174,
    65,
    35,
    239,
    107,
    147,
    69,
    25,
    165,
    33,
    237,
    14,
    79,
    78,
    29,
    101,
    146,
    189,
    134,
    184,
    175,
    143,
    124,
    235,
    31,
    206,
    62,
    48,
    220,
    95,
    94,
    197,
    11,
    26,
    166,
    225,
    57,
    202,
    213,
    71,
    93,
    61,
    217,
    1,
    90,
    214,
    81,
    86,
    108,
    77,
    139,
    13,
    154,
    102,
    251,
    204,
    176,
    45,
    116,
    18,
    43,
    32,
    240,
    177,
    132,
    153,
    223,
    76,
    203,
    194,
    52,
    126,
    118,
    5,
    109,
    183,
    169,
    49,
    209,
    23,
    4,
    215,
    20,
    88,
    58,
    97,
    222,
    27,
    17,
    28,
    50,
    15,
    156,
    22,
    83,
    24,
    242,
    34,
    254,
    68,
    207,
    178,
    195,
    181,
    122,
    145,
    36,
    8,
    232,
    168,
    96,
    252,
    105,
    80,
    170,
    208,
    160,
    125,
    161,
    137,
    98,
    151,
    84,
    91,
    30,
    149,
    224,
    255,
    100,
    210,
    16,
    196,
    0,
    72,
    163,
    247,
    117,
    219,
    138,
    3,
    230,
    218,
    9,
    63,
    221,
    148,
    135,
    92,
    131,
    2,
    205,
    74,
    144,
    51,
    115,
    103,
    246,
    243,
    157,
    127,
    191,
    226,
    82,
    155,
    216,
    38,
    200,
    55,
    198,
    59,
    129,
    150,
    111,
    75,
    19,
    190,
    99,
    46,
    233,
    121,
    167,
    140,
    159,
    110,
    188,
    142,
    41,
    245,
    249,
    182,
    47,
    253,
    180,
    89,
    120,
    152,
    6,
    106,
    231,
    70,
    113,
    186,
    212,
    37,
    171,
    66,
    136,
    162,
    141,
    250,
    114,
    7,
    185,
    85,
    248,
    238,
    172,
    10,
    54,
    73,
    42,
    104,
    60,
    56,
    241,
    164,
    64,
    40,
    211,
    123,
    187,
    201,
    67,
    193,
    21,
    227,
    173,
    244,
    119,
    199,
    128,
    158,
};

const MtDTI& cCamellia::getDTI() const {
    return cCamellia::DTI;
}

cCamellia::cCamellia() {
    mKeyBitLength = 0;
}

cCamellia::~cCamellia() {
}

void cCamellia::setKeyBytes(const u8* key, const s32 keyBitLength) {
    if (keyBitLength != 128) {
        if (keyBitLength != 192) {
            if (keyBitLength == 256) {
                ekeygen(keyBitLength, key, &mKeyTable[0]);
                mKeyBitLength = keyBitLength;
            }
        } else {
            ekeygen(keyBitLength, key, &mKeyTable[0]);
            mKeyBitLength = keyBitLength;
        }
    } else {
        ekeygen(keyBitLength, key, &mKeyTable[0]);
        mKeyBitLength = keyBitLength;
    }
}

u32 cCamellia::getOutputLength(u32 lInputLong) const {
    if ((lInputLong & 15u) != 0) {
        return (lInputLong - (lInputLong & 15u)) + 16u;
    } else {
        return lInputLong;
    }
}

__attribute__((weak)) void cCamellia::ekeygen(const s32 n, const u8* k, u8* e) {
    DDON_STUB("cCamellia::ekeygen")
    /* stub */
}

__attribute__((weak)) void cCamellia::encryptBlock(const s32 n, const u8* p, const u8* e, u8* c) const {
    DDON_STUB("cCamellia::encryptBlock")
    /* stub */
}

__attribute__((weak)) void cCamellia::decryptBlock(const s32 n, const u8* c, const u8* e, u8* p) const {
    DDON_STUB("cCamellia::decryptBlock")
    /* stub */
}

__attribute__((weak)) void cCamellia::feistel(const u8* x, const u8* k, u8* y) const {
    u8 t[8];
    t[0] = SBOX[x[0] ^ k[0]];
    t[1] = static_cast<u8>(((SBOX[x[1] ^ k[1]] >> 7) ^ (SBOX[x[1] ^ k[1]] << 1)) & 0xff);
    t[2] = static_cast<u8>(((SBOX[x[2] ^ k[2]] >> 1) ^ (SBOX[x[2] ^ k[2]] << 7)) & 0xff);
    t[3] = SBOX[(((x[3] ^ k[3]) << 1) ^ ((x[3] ^ k[3]) >> 7)) & 0xff];
    t[4] = static_cast<u8>(((SBOX[x[4] ^ k[4]] >> 7) ^ (SBOX[x[4] ^ k[4]] << 1)) & 0xff);
    t[5] = static_cast<u8>(((SBOX[x[5] ^ k[5]] >> 1) ^ (SBOX[x[5] ^ k[5]] << 7)) & 0xff);
    t[6] = SBOX[(((x[6] ^ k[6]) << 1) ^ ((x[6] ^ k[6]) >> 7)) & 0xff];
    t[7] = SBOX[x[7] ^ k[7]];
    y[0] ^= t[0] ^ t[2] ^ t[3] ^ t[5] ^ t[6] ^ t[7];
    y[1] ^= t[0] ^ t[1] ^ t[3] ^ t[4] ^ t[6] ^ t[7];
    y[2] ^= t[0] ^ t[1] ^ t[2] ^ t[4] ^ t[5] ^ t[7];
    y[3] ^= t[1] ^ t[2] ^ t[3] ^ t[4] ^ t[5] ^ t[6];
    y[4] ^= t[0] ^ t[1] ^ t[5] ^ t[6] ^ t[7];
    y[5] ^= t[1] ^ t[2] ^ t[4] ^ t[6] ^ t[7];
    y[6] ^= t[2] ^ t[3] ^ t[4] ^ t[5] ^ t[7];
    y[7] ^= t[0] ^ t[3] ^ t[4] ^ t[5] ^ t[6];
}

inline cCamellia::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamellia::MyDTI cCamellia::DTI("cCamellia", &::MtObject::DTI, 288ul, 0u, 0u);

MtObject* cCamellia::MyDTI::newInstance() const {
    return new (16u) cCamellia;
}

