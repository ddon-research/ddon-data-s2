// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nMotion.h"
#include "../MT/MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

f32 nMotion::fromFloat16(f32 t, const void* pkey, f32 bottom, f32 range) {
    // Approximate from the ELF
    if (t == 0.0f) {
        return bottom + (range * (1.5262516e-5f * static_cast<float>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(pkey) + 0)) - 8)));
    } else {
        return (t * (bottom + (range * (1.5262516e-5f * static_cast<float>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(pkey) + 4)) - 8))))) + ((bottom + (range * (1.5262516e-5f * static_cast<float>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(pkey) + 0)) - 8)))) * (1.0f - t));
    }
}

f32 nMotion::fromFloat8(f32 t, const void* pkey, f32 bottom, f32 range) {
    // Approximate from the ELF
    if (t == 0.0f) {
        return bottom + (range * (0.004166667f * static_cast<float>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pkey) + 0)) - 8)));
    } else {
        return (t * (bottom + (range * (0.004166667f * static_cast<float>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pkey) + 2)) - 8))))) + ((bottom + (range * (0.004166667f * static_cast<float>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pkey) + 0)) - 8)))) * (1.0f - t));
    }
}

__attribute__((weak)) void nMotion::setupParam(nMotion::MPARAM_WORK* pwk, const nMotion::MOTION_PARAM* pparam) {
    DDON_STUB("nMotion::setupParam")
    /* stub */
}

__attribute__((weak)) MtFloat4 nMotion::calcMotionKey(nMotion::MPARAM_WORK* pwork, f32 frame) {
    DDON_STUB("nMotion::calcMotionKey")
    __builtin_unreachable();
}

__attribute__((weak)) void nMotion::setupCurveParam(nMotion::CPARAM_WORK* pwk, const nMotion::CURVE_PARAM* pparam) {
    DDON_STUB("nMotion::setupCurveParam")
    /* stub */
}

__attribute__((weak)) f32 nMotion::calcCurveKey(nMotion::CPARAM_WORK* pwork, f32 frame) {
    DDON_STUB("nMotion::calcCurveKey")
    return {};
}

f32 nMotion::getFrame_Dummy(const void* pkey) {
    return 0.0f;
}

f32 nMotion::getFrame_UNCOMPRESSKEY(const void* pkey) {
    return 1.0f;
}

__attribute__((weak)) MtFloat4 nMotion::fromDummy(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromDummy")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromLinear(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromLinear")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromLinear16(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromLinear16")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromLinear8(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromLinear8")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQuat32(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQuat32")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQuat64(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQuat64")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQAxisX32(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQAxisX32")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQAxisY32(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQAxisY32")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQAxisZ32(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQAxisZ32")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQuat48(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQuat48")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQuat40(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQuat40")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromLinear96(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromLinear96")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat4 nMotion::fromQuat128(f32 t, const void* pkey, const void* pe) {
    DDON_STUB("nMotion::fromQuat128")
    __builtin_unreachable();
}

f32 nMotion::fromCurveDummy(f32 t, const void* pkey, f32 bottom, f32 range) {
    return 0.0f;
}

__attribute__((weak)) f32 nMotion::fromFloat(f32 t, const void* pkey, f32 bottom, f32 range) {
    DDON_STUB("nMotion::fromFloat")
    return {};
}

