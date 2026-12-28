#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtMath.h"

// Forward declarations
struct MtFloat2;
class MtMatrix;
class MtVector3;
class MtVector4;

// Declarations
class MtBezier;
class MtSpline;

// Type aliases from DWARF
using f32 = float;

class MtBezier
{
public:
    MtBezier();
    MtBezier(const MtVector3* pv);
    MtBezier(const MtVector3& v0, const MtVector3& v1, const MtVector3& v2, const MtVector3& v3);
    MtBezier(const MtVector4* pv);
    MtBezier(const MtVector4& v0, const MtVector4& v1, const MtVector4& v2, const MtVector4& v3);
    MtBezier(const f32* pv);
    MtBezier(f32 v0, f32 v1, f32 v2, f32 v3);
    MtBezier(const MtVector4& v);
    MtBezier(const MtFloat2* pv);
    MtBezier(const MtFloat2& v0, const MtFloat2& v1, const MtFloat2& v2, const MtFloat2& v3);
    virtual ~MtBezier();
    void setVector3(const MtVector3* pv);
    void setVector3(const MtVector3& v0, const MtVector3& v1, const MtVector3& v2, const MtVector3& v3);
    MtVector3 calcVector3(f32);
    void setVector4(const MtVector4* pv);
    void setVector4(const MtVector4& v0, const MtVector4& v1, const MtVector4& v2, const MtVector4& v3);
    MtVector4 calcVector4(f32 Ratio);
    void setF32(const f32* pv);
    void setF32(f32 v0, f32 v1, f32 v2, f32 v3);
    void setF32(const MtVector4& v);
    f32 calcF32(f32);
    void setFloat2(const MtFloat2* pv);
    void setFloat2(const MtFloat2& v0, const MtFloat2& v1, const MtFloat2& v2, const MtFloat2& v3);
    MtFloat2 calcFloat2(f32);
private:
    MtVector4 mParam[4];  // offset: 0x10
    static const MtMatrix BezierMatrix;
};

class MtSpline
{
public:
    MtSpline();
    MtSpline(const MtVector3* pv);
    MtSpline(const MtVector3& v0, const MtVector3& v1, const MtVector3& v2, const MtVector3& v3);
    MtSpline(const MtVector4* pv);
    MtSpline(const MtVector4& v0, const MtVector4& v1, const MtVector4& v2, const MtVector4& v3);
    MtSpline(const f32* pv);
    MtSpline(f32 v0, f32 v1, f32 v2, f32 v3);
    MtSpline(const MtVector4& v);
    MtSpline(const MtFloat2* pv);
    MtSpline(const MtFloat2& v0, const MtFloat2& v1, const MtFloat2& v2, const MtFloat2& v3);
    virtual ~MtSpline();
    void setVector3(const MtVector3* pv);
    void setVector3(const MtVector3& v0, const MtVector3& v1, const MtVector3& v2, const MtVector3& v3);
    MtVector3 calcVector3(f32 Ratio);
    void setVector4(const MtVector4* pv);
    void setVector4(const MtVector4& v0, const MtVector4& v1, const MtVector4& v2, const MtVector4& v3);
    MtVector4 calcVector4(f32 Ratio);
    void setF32(const f32* pv);
    void setF32(f32 v0, f32 v1, f32 v2, f32 v3);
    void setF32(const MtVector4& v);
    f32 calcF32(f32 Ratio);
    void setFloat2(const MtFloat2* pv);
    void setFloat2(const MtFloat2& v0, const MtFloat2& v1, const MtFloat2& v2, const MtFloat2& v3);
    MtFloat2 calcFloat2(f32 Ratio);
private:
    MtVector4 mParam[4];  // offset: 0x10
    static const MtMatrix SplineMatrix;
};

inline MtBezier::MtBezier() {
    // unproven
}

inline MtVector4 MtBezier::calcVector4(f32 Ratio) {
    // unproven
    return ((mParam[0] * Ratio + mParam[1]) * Ratio + mParam[2]) * Ratio + mParam[3];
}

inline void MtBezier::setVector4(const MtVector4* pv) {
    // unproven
    MtVector4 vec;
    for (u32 ctr = 0; ctr < 4; ctr++) {
        vec = MtVector4(pv[0][ctr], pv[1][ctr], pv[2][ctr], pv[3][ctr]).transform(BezierMatrix);
        mParam[0][ctr] = vec.x;
        mParam[1][ctr] = vec.y;
        mParam[2][ctr] = vec.z;
        mParam[3][ctr] = vec.w;
    }
}

__attribute__((used)) inline MtBezier::~MtBezier() {
    // unproven
}

inline MtSpline::MtSpline() {
    // unproven
}

inline f32 MtSpline::calcF32(f32 Ratio) {
    f32 t = Ratio * 3.0f;
    return mParam[0].x + (mParam[0].y + (mParam[0].z + mParam[0].w * t) * t) * t;
}

inline MtFloat2 MtSpline::calcFloat2(f32 Ratio) {
    f32 t = Ratio * 3.0f;
    return MtFloat2(mParam[0] + (mParam[1] + (mParam[2] + mParam[3] * t) * t) * t);
}

inline MtVector3 MtSpline::calcVector3(f32 Ratio) {
    f32 t = Ratio * 3.0f;
    return MtVector3(mParam[0] + (mParam[1] + (mParam[2] + mParam[3] * t) * t) * t);
}

inline MtVector4 MtSpline::calcVector4(f32 Ratio) {
    // unproven
    f32 ratio = Ratio * 3.0f;
    return ((mParam[3] * ratio + mParam[2]) * ratio + mParam[1]) * ratio + mParam[0];
}

inline void MtSpline::setFloat2(const MtFloat2* pv) {
    setFloat2(pv[0], pv[1], pv[2], pv[3]);
}

inline void MtSpline::setFloat2(const MtFloat2& v0, const MtFloat2& v1, const MtFloat2& v2, const MtFloat2& v3) {
    MtVector4 v = MtVector4(v0.x, v1.x, v2.x, v3.x).transform(SplineMatrix);
    mParam[0].x = v.x;
    mParam[1].x = v.y;
    mParam[2].x = v.z;
    mParam[3].x = v.w;
    v = MtVector4(v0.y, v1.y, v2.y, v3.y).transform(SplineMatrix);
    mParam[0].y = v.x;
    mParam[1].y = v.y;
    mParam[2].y = v.z;
    mParam[3].y = v.w;
    mParam[0].z = mParam[1].z = mParam[2].z = mParam[3].z = mParam[0].w = mParam[1].w = mParam[2].w = mParam[3].w = 0.0f;
}

inline void MtSpline::setVector3(const MtVector3* pv) {
    setVector3(pv[0], pv[1], pv[2], pv[3]);
}

inline void MtSpline::setVector3(const MtVector3& v0, const MtVector3& v1, const MtVector3& v2, const MtVector3& v3) {
    MtVector4 v = MtVector4(v0.x, v1.x, v2.x, v3.x).transform(SplineMatrix);
    mParam[0].x = v.x;
    mParam[1].x = v.y;
    mParam[2].x = v.z;
    mParam[3].x = v.w;
    v = MtVector4(v0.y, v1.y, v2.y, v3.y).transform(SplineMatrix);
    mParam[0].y = v.x;
    mParam[1].y = v.y;
    mParam[2].y = v.z;
    mParam[3].y = v.w;
    v = MtVector4(v0.z, v1.z, v2.z, v3.z).transform(SplineMatrix);
    mParam[0].z = v.x;
    mParam[1].z = v.y;
    mParam[2].z = v.z;
    mParam[3].z = v.w;
    mParam[0].w = mParam[1].w = mParam[2].w = mParam[3].w = 0.0f;
}

inline void MtSpline::setVector4(const MtVector4* pv) {
    // unproven
    MtVector4 vec;
    for (u32 ctr = 0; ctr < 4; ctr++) {
        vec = MtVector4(pv[0][ctr], pv[1][ctr], pv[2][ctr], pv[3][ctr]).transform(SplineMatrix);
        mParam[0][ctr] = vec.x;
        mParam[1][ctr] = vec.y;
        mParam[2][ctr] = vec.z;
        mParam[3][ctr] = vec.w;
    }
}

__attribute__((used)) inline MtSpline::~MtSpline() {
    // unproven
}
