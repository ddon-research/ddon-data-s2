// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtSH.h"
#include "MtMath.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtSH::setDirectionalLight(const MtVector3& dir, const MtVector3& intensity, f32* r, f32* g, f32* b) {
    f32 coef[9];
    MtVector3 lh_dir;
    lh_dir.x = -dir.x;
    lh_dir.y = dir.y;
    lh_dir.z = dir.z;
    f32 scaling = 2.956793f;
    coef[0] = 0.282095f;
    coef[1] = -0.488603f * lh_dir.y;
    coef[2] = 0.488603f * lh_dir.z;
    coef[3] = 0.488603f * lh_dir.x;
    coef[4] = -1.0952548f * lh_dir.y * lh_dir.x;
    coef[5] = -1.0952548f * lh_dir.y * lh_dir.z;
    coef[6] = 0.315392f * (3.0f * lh_dir.z * lh_dir.z - 1.0f);
    coef[7] = 1.0952548f * lh_dir.z * lh_dir.x;
    coef[8] = 0.546274f * (lh_dir.x * lh_dir.x - lh_dir.y * lh_dir.y);
    for (u32 i = 0; i < 9; ++i) {
        r[i] = coef[i] * intensity.x * scaling;
    }
    for (u32 i = 0; i < 9; ++i) {
        g[i] = coef[i] * intensity.y * scaling;
    }
    for (u32 i = 0; i < 9; ++i) {
        b[i] = coef[i] * intensity.z * scaling;
    }
}

void MtSH::setHemisphereLight(const MtVector3& dir, const MtVector3& top_col, const MtVector4& bottom_col, f32* r, f32* g, f32* b) {
    MtVector3 lh_dir;
    lh_dir.x = -dir.x;
    lh_dir.y = -dir.y;
    lh_dir.z = dir.z;
    f32 scaling = 1.5000013f;
        f32 coef0 = 1.0f / 0.282095f * scaling;
    f32 coef1 = lh_dir.y / 0.488603f * scaling;
    f32 coef2 = lh_dir.z / 0.488603f * scaling;
    f32 coef3 = lh_dir.x / 0.488603f * scaling;
    MtVector3 col_ave = (top_col + MtVector3(bottom_col)) * 0.5f;
    MtVector3 col_sub = (top_col - MtVector3(bottom_col)) * 0.5f;
    r[0] = col_ave.x * coef0;
    r[1] = col_sub.x * coef1;
    r[2] = col_sub.x * coef2;
    r[3] = col_sub.x * coef3;
    r[4] = r[5] = r[6] = r[7] = r[8] = 0.0f;
    g[0] = col_ave.y * coef0;
    g[1] = col_sub.y * coef1;
    g[2] = col_sub.y * coef2;
    g[3] = col_sub.y * coef3;
    g[4] = g[5] = g[6] = g[7] = g[8] = 0.0f;
    b[0] = col_ave.z * coef0;
    b[1] = col_sub.z * coef1;
    b[2] = col_sub.z * coef2;
    b[3] = col_sub.z * coef3;
    b[4] = b[5] = b[6] = b[7] = b[8] = 0.0f;
}

