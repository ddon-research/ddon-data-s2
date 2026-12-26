// Reconstructed from the game's DWARF debug information.
#include <new>
#include <emmintrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "cSoundEffect.h"
#include "../generated/shared/vectormath_aos.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cSoundEffect::cSoundEffect() {
}

cSoundEffect::~cSoundEffect() {
}

cSoundEffect::SoundVector cSoundEffect::zero() {
    SoundVector zero;
    zero.mVec128 = vec_float4(0.0f);
    return zero;
}

cSoundEffect::SoundVector cSoundEffect::replicate(const f32 val) {
    SoundVector _val;
    _val.mVec128 = vec_float4(val);
    return _val;
}

cSoundEffect::SoundVector cSoundEffect::load(f32* pVal) {
    SoundVector val;
    val.mVec128 = _mm_loadu_ps(pVal);
    return val;
}

cSoundEffect::SoundVector cSoundEffect::multiple(const cSoundEffect::SoundVector val1, const cSoundEffect::SoundVector val2) {
    SoundVector t0;
    t0.mVec128 = val1.mVec128 * val2.mVec128;
    return t0;
}

cSoundEffect::SoundVector cSoundEffect::abs(const cSoundEffect::SoundVector val) {
    SoundVector t0;
    t0.mVec128 = _mm_and_ps(val.mVec128, _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF)));
    return t0;
}

cSoundEffect::SoundVector cSoundEffect::max(const cSoundEffect::SoundVector val1, const cSoundEffect::SoundVector val2) {
    SoundVector t0;
    t0.mVec128 = _mm_max_ps(val1.mVec128, val2.mVec128);
    return t0;
}

void cSoundEffect::store(f32* pDst, const cSoundEffect::SoundVector src) {
    memcpy(pDst, &src, sizeof(src));
}

cSoundEffect::SoundVector cSoundEffect::clamp(const cSoundEffect::SoundVector src, const cSoundEffect::SoundVector min, const cSoundEffect::SoundVector max) {
    SoundVector t0;
    t0.mVec128 = _mm_min_ps(_mm_max_ps(src.mVec128, min.mVec128), max.mVec128);
    return t0;
}

