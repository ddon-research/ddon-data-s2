// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "MtRandom.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtRandom::MtRandom() {
    mRandomX = 0xCAB55256;
    mRandomY = 0x8501947;
    mRandomZ = 0x5C500E44;
    mRandomW = 0xD9A8FDA2;
}

MtRandom::MtRandom(u32 seed) {
    DDON_STUB("MtRandom::MtRandom")
    /* stub */
}

__attribute__((weak)) void MtRandom::init(u32 seed) {
    DDON_STUB("MtRandom::init")
    /* stub */
}

__attribute__((weak)) MtFloat3 MtRandom::randomSphericalSurface() {
    DDON_STUB("MtRandom::randomSphericalSurface")
    __builtin_unreachable();
}

u32 MtRandom::nrand() {
    u32 t0 = mRandomX;
    mRandomX = mRandomY;
    mRandomY = mRandomZ;
    u32 t1 = mRandomW;
    mRandomZ = t1;
    mRandomW = (((t0 ^ t1) ^ (t0 * 32768u)) ^ (t1 >> 21)) ^ ((t0 ^ (t0 * 32768u)) >> 4);
    return mRandomW;
}

alignas(4) unsigned char MtRandom_instance_bytes[16] __asm__("_ZN8MtRandom8instanceE") = {0x56, 0x52, 0xb5, 0xca, 0x47, 0x19, 0x50, 0x08, 0x44, 0x0e, 0x50, 0x5c, 0xa2, 0xfd, 0xa8, 0xd9};

