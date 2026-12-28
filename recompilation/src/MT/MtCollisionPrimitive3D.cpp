// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollisionPrimitive3D.h"
#include "MtColor.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtVector3 MtCollisionUtil::MtRect3DC::getCenter() const {
    return ::MtVector3((lt.x + (0.5f * DirLR.x)) + (0.5f * DirTB.x), (lt.y + (0.5f * DirLR.y)) + (0.5f * DirTB.y), (lt.z + (0.5f * DirLR.z)) + (0.5f * DirTB.z));
}

MtVector2 MtCollisionUtil::MtRect3DC::getSize() const {
    return MtVector2(DirLRLen, DirTBLen);
}

void MtCollisionUtil::MtRect3DC::initialize(const MtVector3& _normal, const MtVector3& center, const MtVector2& size) {
    MtQuaternion qt(MtVector3::AxisY, _normal);
    MtMatrix mat(qt);
    const MtVector3 MyAxisX = MtVector3::AxisX.transformNormal(mat).normalize();
    const MtVector3 MyAxisZ = MtVector3::AxisZ.transformNormal(mat).normalize();
    const MtVector3 AddX = MyAxisX * (0.5f * size.x);
    const MtVector3 AddZ = MyAxisZ * (0.5f * size.y);
    lt = center - AddX - AddZ;
    lb = center - AddX + AddZ;
    rt = center + AddX - AddZ;
    rb = center + AddX + AddZ;
    plane.initialize(_normal, center);
    DirLR = rt - lt;
    DirTB = lb - lt;
    DirLRLen = DirLR.length();
    DirTBLen = DirTB.length();
    DirLR_Normalize = DirLR.normalize();
    DirTB_Normalize = DirTB.normalize();
}

void MtCollisionUtil::MtRect3DC::initialize(const MtVector3& _lt, const MtVector3& _lb, const MtVector3& _rt, const MtVector3& _rb, const MtVector3& _normal) {
    const f32 t0 = _lt.x;
    lt.x = t0;
    const f32 t1 = _lt.y;
    lt.y = t1;
    const f32 t2 = _lt.z;
    lt.z = t2;
    lt.pad_ = 0.0f;
    const f32 t3 = _lb.x;
    lb.x = t3;
    const f32 t4 = _lb.y;
    lb.y = t4;
    const f32 t5 = _lb.z;
    lb.z = t5;
    lb.pad_ = 0.0f;
    const f32 t6 = _rt.x;
    rt.x = t6;
    const f32 t7 = _rt.y;
    rt.y = t7;
    const f32 t8 = _rt.z;
    rt.z = t8;
    rt.pad_ = 0.0f;
    rb.x = _rb.x;
    rb.y = _rb.y;
    rb.z = _rb.z;
    rb.pad_ = 0.0f;
    const f32 t9 = _normal.x;
    const f32 t10 = _normal.y;
    const f32 t11 = _lt.x;
    const f32 t12 = _lt.y;
    const f32 t13 = _normal.z;
    const f32 t14 = _lt.z;
    plane.normal.x = t9;
    plane.normal.y = t10;
    plane.normal.z = t13;
    plane.dist = -(((t9 * t11) + (t10 * t12)) + (t13 * t14));
    DirLR.x = t6 - t0;
    DirLR.y = t7 - t1;
    DirLR.z = t8 - t2;
    DirLR.pad_ = 0.0f;
    DirTB.x = t3 - t0;
    DirTB.y = t4 - t1;
    DirTB.z = t5 - t2;
    DirTB.pad_ = 0.0f;
    DirLRLen = ::__builtin_sqrtf((((t6 - t0) * (t6 - t0)) + ((t7 - t1) * (t7 - t1))) + ((t8 - t2) * (t8 - t2)));
    DirTBLen = ::__builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)));
    if (1.1920929e-7f > DirLRLen) {
        DirLR_Normalize.x = DirLR.x;
        DirLR_Normalize.y = DirLR.y;
        DirLR_Normalize.z = DirLR.z;
    } else {
        DirLR_Normalize.x = (t6 - t0) * (1.0f / ::__builtin_sqrtf((((t6 - t0) * (t6 - t0)) + ((t7 - t1) * (t7 - t1))) + ((t8 - t2) * (t8 - t2))));
        DirLR_Normalize.y = (t7 - t1) * (1.0f / ::__builtin_sqrtf((((t6 - t0) * (t6 - t0)) + ((t7 - t1) * (t7 - t1))) + ((t8 - t2) * (t8 - t2))));
        DirLR_Normalize.z = (t8 - t2) * (1.0f / ::__builtin_sqrtf((((t6 - t0) * (t6 - t0)) + ((t7 - t1) * (t7 - t1))) + ((t8 - t2) * (t8 - t2))));
    }
    DirLR_Normalize.pad_ = 0.0f;
    if (1.1920929e-7f > DirTBLen) {
        DirTB_Normalize.x = DirTB.x;
        DirTB_Normalize.y = DirTB.y;
        DirTB_Normalize.z = DirTB.z;
    } else {
        DirTB_Normalize.x = (t3 - t0) * (1.0f / ::__builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))));
        DirTB_Normalize.y = (t4 - t1) * (1.0f / ::__builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))));
        DirTB_Normalize.z = (t5 - t2) * (1.0f / ::__builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))));
    }
    DirTB_Normalize.pad_ = 0.0f;
}

