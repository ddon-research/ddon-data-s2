// Reconstructed from the game's DWARF debug information.
#include <new>
#include <xmmintrin.h>
#include "nMotion.h"
#include "../MT/MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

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

MtFloat4 nMotion::fromQuat32(f32 t, const void* pkey, const void* pe) {
    const MPARAM_POLAR3KEY_32* pk = static_cast<const MPARAM_POLAR3KEY_32*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        const __m128 range = _mm_loadu_ps(&vrange.x);
        const __m128 bottom = _mm_loadu_ps(&vbottom.x);
        const __m128 quat_key = _mm_mul_ps(_mm_setr_ps(((pk->v >> 21) & 0x7f) - 8,
                                                           ((pk->v >> 14) & 0x7f) - 8,
                                                           ((pk->v >> 7) & 0x7f) - 8,
                                                           (pk->v & 0x7f) - 8),
                                           _mm_set1_ps(1.0f / 112.0f));
        const __m128 quat_value = _mm_add_ps(bottom, _mm_mul_ps(range, quat_key));
        const MtQuaternion quat(quat_value[0], quat_value[1], quat_value[2], quat_value[3]);
        return quat.normalize();
    }
    const MPARAM_POLAR3KEY_32* pk2 = pk + 1;
    const __m128 range = _mm_loadu_ps(&vrange.x);
    const __m128 bottom = _mm_loadu_ps(&vbottom.x);
    const __m128 a_key = _mm_mul_ps(_mm_setr_ps(((pk->v >> 21) & 0x7f) - 8,
                                                    ((pk->v >> 14) & 0x7f) - 8,
                                                    ((pk->v >> 7) & 0x7f) - 8,
                                                    (pk->v & 0x7f) - 8),
                                    _mm_set1_ps(1.0f / 112.0f));
    const __m128 a_value = _mm_add_ps(bottom, _mm_mul_ps(range, a_key));
    const MtQuaternion a(a_value[0], a_value[1], a_value[2], a_value[3]);
    const __m128 b_key = _mm_mul_ps(_mm_setr_ps(((pk2->v >> 21) & 0x7f) - 8,
                                                    ((pk2->v >> 14) & 0x7f) - 8,
                                                    ((pk2->v >> 7) & 0x7f) - 8,
                                                    (pk2->v & 0x7f) - 8),
                                    _mm_set1_ps(1.0f / 112.0f));
    const __m128 b_value = _mm_add_ps(bottom, _mm_mul_ps(range, b_key));
    const MtQuaternion b(b_value[0], b_value[1], b_value[2], b_value[3]);
    return MtQuaternion::lerp(a, b, t);
}

MtFloat4 nMotion::fromQuat64(f32 t, const void* pkey, const void* pe) {
    const MPARAM_POLAR3KEY* pk = static_cast<const MPARAM_POLAR3KEY*>(pkey);
    if (t == 0.0f) {
        const __m128 quat_key = _mm_mul_ps(_mm_setr_ps(static_cast<s16>((pk->v >> 42) << 2),
                                                           static_cast<s16>((pk->v >> 28) << 2),
                                                           static_cast<s16>((pk->v >> 14) << 2),
                                                           static_cast<s16>(static_cast<u32>(pk->v) << 2)),
                                           _mm_set1_ps(1.0f / 16384.0f));
        const MtQuaternion quat(quat_key[0], quat_key[1], quat_key[2], quat_key[3]);
        return quat.normalize();
    }
    const MPARAM_POLAR3KEY* pk2 = pk + 1;
    const __m128 a_key = _mm_mul_ps(_mm_setr_ps(static_cast<s16>((pk->v >> 42) << 2),
                                                    static_cast<s16>((pk->v >> 28) << 2),
                                                    static_cast<s16>((pk->v >> 14) << 2),
                                                    static_cast<s16>(static_cast<u32>(pk->v) << 2)),
                                    _mm_set1_ps(1.0f / 16384.0f));
    const MtQuaternion a(a_key[0], a_key[1], a_key[2], a_key[3]);
    const __m128 b_key = _mm_mul_ps(_mm_setr_ps(static_cast<s16>((pk2->v >> 42) << 2),
                                                    static_cast<s16>((pk2->v >> 28) << 2),
                                                    static_cast<s16>((pk2->v >> 14) << 2),
                                                    static_cast<s16>(static_cast<u32>(pk2->v) << 2)),
                                    _mm_set1_ps(1.0f / 16384.0f));
    const MtQuaternion b(b_key[0], b_key[1], b_key[2], b_key[3]);
    return MtQuaternion::lerp(a, b, t);
}

MtFloat4 nMotion::fromQAxisX32(f32 t, const void* pkey, const void* pe) {
    const MPARAM_QUNIAXIAL_32* pk = static_cast<const MPARAM_QUNIAXIAL_32*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        const __m128 range = _mm_loadu_ps(&vrange.x);
        const __m128 bottom = _mm_loadu_ps(&vbottom.x);
        const MtQuaternion quat((pk->value - 8) * (1.0f / 16368.0f) * range[0] + bottom[0],
                                bottom[1],
                                bottom[2],
                                (pk->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
        return quat.normalize();
    }
    const MPARAM_QUNIAXIAL_32* pk2 = pk + 1;
    const __m128 range = _mm_loadu_ps(&vrange.x);
    const __m128 bottom = _mm_loadu_ps(&vbottom.x);
    const MtQuaternion a((pk->value - 8) * (1.0f / 16368.0f) * range[0] + bottom[0],
                         bottom[1],
                         bottom[2],
                         (pk->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
    const MtQuaternion b((pk2->value - 8) * (1.0f / 16368.0f) * range[0] + bottom[0],
                         bottom[1],
                         bottom[2],
                         (pk2->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
    return MtQuaternion::lerp(a, b, t);
}

MtFloat4 nMotion::fromQAxisY32(f32 t, const void* pkey, const void* pe) {
    const MPARAM_QUNIAXIAL_32* pk = static_cast<const MPARAM_QUNIAXIAL_32*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        const __m128 range = _mm_loadu_ps(&vrange.x);
        const __m128 bottom = _mm_loadu_ps(&vbottom.x);
        const MtQuaternion quat(bottom[0],
                                (pk->value - 8) * (1.0f / 16368.0f) * range[1] + bottom[1],
                                bottom[2],
                                (pk->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
        return quat.normalize();
    }
    const MPARAM_QUNIAXIAL_32* pk2 = pk + 1;
    const __m128 range = _mm_loadu_ps(&vrange.x);
    const __m128 bottom = _mm_loadu_ps(&vbottom.x);
    const MtQuaternion a(bottom[0],
                         (pk->value - 8) * (1.0f / 16368.0f) * range[1] + bottom[1],
                         bottom[2],
                         (pk->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
    const MtQuaternion b(bottom[0],
                         (pk2->value - 8) * (1.0f / 16368.0f) * range[1] + bottom[1],
                         bottom[2],
                         (pk2->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
    return MtQuaternion::lerp(a, b, t);
}

MtFloat4 nMotion::fromQAxisZ32(f32 t, const void* pkey, const void* pe) {
    const MPARAM_QUNIAXIAL_32* pk = static_cast<const MPARAM_QUNIAXIAL_32*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        const __m128 range = _mm_loadu_ps(&vrange.x);
        const __m128 bottom = _mm_loadu_ps(&vbottom.x);
        const MtQuaternion quat(bottom[0],
                                bottom[1],
                                (pk->value - 8) * (1.0f / 16368.0f) * range[2] + bottom[2],
                                (pk->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
        return quat.normalize();
    }
    const MPARAM_QUNIAXIAL_32* pk2 = pk + 1;
    const __m128 range = _mm_loadu_ps(&vrange.x);
    const __m128 bottom = _mm_loadu_ps(&vbottom.x);
    const MtQuaternion a(bottom[0],
                         bottom[1],
                         (pk->value - 8) * (1.0f / 16368.0f) * range[2] + bottom[2],
                         (pk->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
    const MtQuaternion b(bottom[0],
                         bottom[1],
                         (pk2->value - 8) * (1.0f / 16368.0f) * range[2] + bottom[2],
                         (pk2->w - 8) * (1.0f / 16368.0f) * range[3] + bottom[3]);
    return MtQuaternion::lerp(a, b, t);
}

MtFloat4 nMotion::fromQuat48(f32 t, const void* pkey, const void* pe) {
    const MPARAM_QUATKEY_48* pk = static_cast<const MPARAM_QUATKEY_48*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        const __m128 range = _mm_loadu_ps(&vrange.x);
        const __m128 bottom = _mm_loadu_ps(&vbottom.x);
        const __m128 quat_key = _mm_mul_ps(_mm_setr_ps(pk->x0 - 8,
                                                           ((pk->y0 << 6) | pk->y1) - 8,
                                                           ((pk->z0 << 1) | pk->z1) - 8,
                                                           pk->w0 - 8),
                                           _mm_set1_ps(1.0f / 2032.0f));
        const __m128 quat_value = _mm_add_ps(bottom, _mm_mul_ps(range, quat_key));
        const MtQuaternion quat(quat_value[0], quat_value[1], quat_value[2], quat_value[3]);
        return quat.normalize();
    }
    const MPARAM_QUATKEY_48* pk2 = pk + 1;
    const __m128 range = _mm_loadu_ps(&vrange.x);
    const __m128 bottom = _mm_loadu_ps(&vbottom.x);
    const __m128 a_key = _mm_mul_ps(_mm_setr_ps(pk->x0 - 8,
                                                    ((pk->y0 << 6) | pk->y1) - 8,
                                                    ((pk->z0 << 1) | pk->z1) - 8,
                                                    pk->w0 - 8),
                                    _mm_set1_ps(1.0f / 2032.0f));
    const __m128 a_value = _mm_add_ps(bottom, _mm_mul_ps(range, a_key));
    const MtQuaternion a(a_value[0], a_value[1], a_value[2], a_value[3]);
    const __m128 b_key = _mm_mul_ps(_mm_setr_ps(pk2->x0 - 8,
                                                    ((pk2->y0 << 6) | pk2->y1) - 8,
                                                    ((pk2->z0 << 1) | pk2->z1) - 8,
                                                    pk2->w0 - 8),
                                    _mm_set1_ps(1.0f / 2032.0f));
    const __m128 b_value = _mm_add_ps(bottom, _mm_mul_ps(range, b_key));
    const MtQuaternion b(b_value[0], b_value[1], b_value[2], b_value[3]);
    return MtQuaternion::lerp(a, b, t);
}

MtFloat4 nMotion::fromQuat40(f32 t, const void* pkey, const void* pe) {
    const MPARAM_QUATKEY_40* pk = static_cast<const MPARAM_QUATKEY_40*>(pkey);
    const MOTION_PARAM_EX* ex = static_cast<const MOTION_PARAM_EX*>(pe);
    const MtFloat4& vrange = ex->vrange;
    const MtFloat4& vbottom = ex->vbottom;
    if (t == 0.0f) {
        const __m128 range = _mm_loadu_ps(&vrange.x);
        const __m128 bottom = _mm_loadu_ps(&vbottom.x);
        const __m128 quat_key = _mm_mul_ps(_mm_setr_ps(((pk->x0 << 1) | pk->x1) - 8,
                                                           ((pk->y0 << 2) | pk->y1) - 8,
                                                           ((pk->z0 << 3) | pk->z1) - 8,
                                                           ((pk->w0 << 4) | pk->w1) - 8),
                                           _mm_set1_ps(1.0f / 496.0f));
        const __m128 quat_value = _mm_add_ps(bottom, _mm_mul_ps(range, quat_key));
        const MtQuaternion quat(quat_value[0], quat_value[1], quat_value[2], quat_value[3]);
        return quat.normalize();
    }
    const MPARAM_QUATKEY_40* pk2 = pk + 1;
    const __m128 range = _mm_loadu_ps(&vrange.x);
    const __m128 bottom = _mm_loadu_ps(&vbottom.x);
    const __m128 a_key = _mm_mul_ps(_mm_setr_ps(((pk->x0 << 1) | pk->x1) - 8,
                                                    ((pk->y0 << 2) | pk->y1) - 8,
                                                    ((pk->z0 << 3) | pk->z1) - 8,
                                                    ((pk->w0 << 4) | pk->w1) - 8),
                                    _mm_set1_ps(1.0f / 496.0f));
    const __m128 a_value = _mm_add_ps(bottom, _mm_mul_ps(range, a_key));
    const MtQuaternion a(a_value[0], a_value[1], a_value[2], a_value[3]);
    const __m128 b_key = _mm_mul_ps(_mm_setr_ps(((pk2->x0 << 1) | pk2->x1) - 8,
                                                    ((pk2->y0 << 2) | pk2->y1) - 8,
                                                    ((pk2->z0 << 3) | pk2->z1) - 8,
                                                    ((pk2->w0 << 4) | pk2->w1) - 8),
                                    _mm_set1_ps(1.0f / 496.0f));
    const __m128 b_value = _mm_add_ps(bottom, _mm_mul_ps(range, b_key));
    const MtQuaternion b(b_value[0], b_value[1], b_value[2], b_value[3]);
    return MtQuaternion::lerp(a, b, t);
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

