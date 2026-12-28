// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "MtRandom.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

alignas(4) unsigned char MtRandom_instance_bytes[16] __asm__("_ZN8MtRandom8instanceE") = {0x56, 0x52, 0xb5, 0xca, 0x47, 0x19, 0x50, 0x08, 0x44, 0x0e, 0x50, 0x5c, 0xa2, 0xfd, 0xa8, 0xd9};

MtRandom::MtRandom() {
    mRandomX = 0xCAB55256;
    mRandomY = 0x8501947;
    mRandomZ = 0x5C500E44;
    mRandomW = 0xD9A8FDA2;
}

void MtRandom::init(u32 seed) {
    mRandomX = 123456789;
    mRandomY = 362436069;
    mRandomZ = 521288629;
    mRandomW = 88675123;
    u32 tmp = seed ^ 0xac9365;
    for (s32 i = 0; i < 100; i++) {
        tmp ^= 0x65ac9365 >> (tmp & 3);
        tmp ^= (tmp >> 4) ^ (tmp >> 3) ^ (tmp << 3) ^ (tmp << 4);
        mRandomX = tmp;
        nrand();
    }
}

MtRandom::MtRandom(u32 seed) {
    init(seed);
}

u32 MtRandom::nrand() {
    u32 t = mRandomX ^ (mRandomX << 15);
    mRandomX = mRandomY;
    mRandomY = mRandomZ;
    mRandomZ = mRandomW;
    return mRandomW = (mRandomW ^ (mRandomW >> 21)) ^ (t ^ (t >> 4));
}

MtFloat3 MtRandom::randomSphericalSurface() {
    f32 cos_theta = 2.0f * randomF32() - 1.0f;
    f32 sin_theta = sqrtf(1.0f - cos_theta * cos_theta);
    f32 phi = 2.0f * randomF32() * 3.14159274f;
    f32 cos_phi = cosf(phi);
    f32 sin_phi = sinf(phi);
    return MtFloat3(sin_theta * cos_phi, cos_theta, sin_theta * sin_phi);
}

