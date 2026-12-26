// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nMotion.h"
#include "../MT/MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

f32 nMotion::fromFloat16(f32 t, const void* pkey, f32 bottom, f32 range) {
    if (t == 0.0f) {
        const nMotion::CPARAM_FLOATKEY_16* pk = static_cast<const nMotion::CPARAM_FLOATKEY_16*>(pkey);
        return bottom + (range * (1.5262516e-5f * static_cast<float>(pk->v - 8)));
    } else {
        const nMotion::CPARAM_FLOATKEY_16* pk = static_cast<const nMotion::CPARAM_FLOATKEY_16*>(pkey);
        return (t * (bottom + (range * (1.5262516e-5f * static_cast<float>((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(pkey) + 4)) - 8))))) + ((bottom + (range * (1.5262516e-5f * static_cast<float>(pk->v - 8)))) * (1.0f - t));
    }
}

f32 nMotion::fromFloat8(f32 t, const void* pkey, f32 bottom, f32 range) {
    if (t == 0.0f) {
        const nMotion::CPARAM_FLOATKEY_8* pk = static_cast<const nMotion::CPARAM_FLOATKEY_8*>(pkey);
        return bottom + (range * (0.004166667f * static_cast<float>(pk->v - 8)));
    } else {
        const nMotion::CPARAM_FLOATKEY_8* pk = static_cast<const nMotion::CPARAM_FLOATKEY_8*>(pkey);
        return (t * (bottom + (range * (0.004166667f * static_cast<float>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(pkey) + 2)) - 8))))) + ((bottom + (range * (0.004166667f * static_cast<float>(pk->v - 8)))) * (1.0f - t));
    }
}

void nMotion::setupParam(nMotion::MPARAM_WORK* pwk, const nMotion::MOTION_PARAM* pparam) {
    pwk->cur_frame = 0.0f;
    pwk->pcur_param = pparam->pparam;
    pwk->pparam = pparam;
    pwk->weight = pparam->weight;
}

__attribute__((weak)) MtFloat4 nMotion::calcMotionKey(nMotion::MPARAM_WORK* pwork, f32 frame) {
    DDON_STUB("nMotion::calcMotionKey")
    __builtin_unreachable();
}

void nMotion::setupCurveParam(nMotion::CPARAM_WORK* pwk, const nMotion::CURVE_PARAM* pparam) {
    pwk->cur_frame = 0.0f;
    pwk->pcur_param = pparam->pparam;
    pwk->pparam = pparam;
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

MtFloat4 nMotion::fromDummy(f32 t, const void* pkey, const void* pe) {
    return MtVector4::Identity;
}

MtFloat4 nMotion::fromLinear(f32 t, const void* pkey, const void* pe) {
    const MPARAM_LINEARKEY* pk = static_cast<const MPARAM_LINEARKEY*>(pkey);
    if (t == 0.0f) {
        return MtFloat4(pk->x, pk->y, pk->z, 0.0f);
    }
    const MPARAM_LINEARKEY* pk2 = pk + 1;
    const MtVector4 a(pk->x, pk->y, pk->z, 0.0f);
    const MtVector4 b(pk2->x, pk2->y, pk2->z, 0.0f);
    return a * (1.0f - t) + b * t;
}

MtFloat4 nMotion::fromLinear16(f32 t, const void* pkey, const void* pe) {
    const MPARAM_LINEARKEY_16* pk = static_cast<const MPARAM_LINEARKEY_16*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        return MtFloat4((pk->x - 8) / 65520.0f * vrange.x + vbottom.x,
                        (pk->y - 8) / 65520.0f * vrange.y + vbottom.y,
                        (pk->z - 8) / 65520.0f * vrange.z + vbottom.z,
                        0.0f);
    }
    const MPARAM_LINEARKEY_16* pk2 = pk + 1;
    MtVector4 a((pk->x - 8) / 65520.0f * vrange.x + vbottom.x,
                (pk->y - 8) / 65520.0f * vrange.y + vbottom.y,
                (pk->z - 8) / 65520.0f * vrange.z + vbottom.z,
                0.0f);
    MtVector4 b((pk2->x - 8) / 65520.0f * vrange.x + vbottom.x,
                (pk2->y - 8) / 65520.0f * vrange.y + vbottom.y,
                (pk2->z - 8) / 65520.0f * vrange.z + vbottom.z,
                0.0f);
    return a * (1.0f - t) + b * t;
}

MtFloat4 nMotion::fromLinear8(f32 t, const void* pkey, const void* pe) {
    const MPARAM_LINEARKEY_8* pk = static_cast<const MPARAM_LINEARKEY_8*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        return MtFloat4((pk->x - 8) / 240.0f * vrange.x + vbottom.x,
                        (pk->y - 8) / 240.0f * vrange.y + vbottom.y,
                        (pk->z - 8) / 240.0f * vrange.z + vbottom.z,
                        0.0f);
    }
    const MPARAM_LINEARKEY_8* pk2 = pk + 1;
    MtVector4 a((pk->x - 8) / 240.0f * vrange.x + vbottom.x,
                (pk->y - 8) / 240.0f * vrange.y + vbottom.y,
                (pk->z - 8) / 240.0f * vrange.z + vbottom.z,
                0.0f);
    MtVector4 b((pk2->x - 8) / 240.0f * vrange.x + vbottom.x,
                (pk2->y - 8) / 240.0f * vrange.y + vbottom.y,
                (pk2->z - 8) / 240.0f * vrange.z + vbottom.z,
                0.0f);
    return a * (1.0f - t) + b * t;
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

MtFloat4 nMotion::fromLinear96(f32 t, const void* pkey, const void* pe) {
    const MPARAM_VECTOR3* pk = static_cast<const MPARAM_VECTOR3*>(pkey);
    if (t == 0.0f) {
        return MtFloat4(pk->x, pk->y, pk->z, 0.0f);
    }
    const MPARAM_VECTOR3* pk2 = pk + 1;
    MtVector4 a(pk->x, pk->y, pk->z, 0.0f);
    MtVector4 b(pk2->x, pk2->y, pk2->z, 0.0f);
    return a * (1.0f - t) + b * t;
}

MtFloat4 nMotion::fromQuat128(f32 t, const void* pkey, const void* pe) {
    const MPARAM_QUATERNION4* pk = static_cast<const MPARAM_QUATERNION4*>(pkey);
    if (t == 0.0f) {
        return MtFloat4(pk->x, pk->y, pk->z, pk->w);
    }
    const MPARAM_QUATERNION4* pk2 = pk + 1;
    MtQuaternion a(pk->x, pk->y, pk->z, pk->w);
    MtQuaternion b(pk2->x, pk2->y, pk2->z, pk2->w);
    return MtQuaternion::lerp(a, b, t);
}

f32 nMotion::fromCurveDummy(f32 t, const void* pkey, f32 bottom, f32 range) {
    return 0.0f;
}

f32 nMotion::fromFloat(f32 t, const void* pkey, f32 bottom, f32 range) {
    typedef CPARAM_FLOATKEY T;
    const T* pk = static_cast<const T*>(pkey);
    if (t == 0.0f) {
        return pk->v;
    }
    const T* pk2 = pk + 1;
    return pk->v * (1.0f - t) + pk2->v * t;
}

template float nMotion::getFrame_KEY<nMotion::CPARAM_FLOATKEY>(const void*);

template float nMotion::getFrame_KEY<nMotion::CPARAM_FLOATKEY_16>(const void*);

template float nMotion::getFrame_KEY<nMotion::CPARAM_FLOATKEY_8>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_LINEARKEY>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_LINEARKEY_16>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_LINEARKEY_8>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_POLAR3KEY>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_POLAR3KEY_32>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_QUNIAXIAL_32>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_QUATKEY_48>(const void*);

template float nMotion::getFrame_KEY<nMotion::MPARAM_QUATKEY_40>(const void*);

