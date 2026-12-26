// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionMath.h"
#include "MtCollisionPrimitive3D.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) bool MtCollision::findCore(const MtLineSegment& ls, const MtTriangle& tri, const MtVector3& triNormal, MtContact& contact, bool FlgEnableFlatCheck, bool FlgEnableFrontCheck) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtLineSegment& ls, const MtRect3D_XZ& rect3dXZ, f32& t, MtContact& contact, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

__attribute__((weak)) bool MtCollision::findCore(const MtLineSegment& ls, const MtCollisionUtil::MtRect3DC& rect3D, f32& t, MtContact& contact, bool FlgBackCulling) {
    DDON_STUB("MtCollision::findCore")
    return {};
}

u32 MtCollision::clipObbByPlane(const MtOBB& obb, const MtPlane& plane, MtLineSegment* OutputEdge) {
    static const u32 PlaneVertexIndexTable[6][4] = {
        {8, 5, 10, 4},
        {9, 6, 11, 7},
        {8, 1, 9, 0},
        {10, 3, 11, 2},
        {0, 7, 2, 4},
        {1, 6, 3, 5},
    };
    MtVector3 v[8];
    MtLineSegment edge[12];
    obb.getVertex(v);
    obb.getEdge(edge, v);
    u32 i, j, k;
    MtVector3 HitPos[12];
    u32 HitFlag = 0;
    u32 HitNum = 0;
    for (i = 0; i < 12; i++) {
        f32 t;
        if (intersect(edge[i], plane, t, 1.1920929e-07f)) {
            HitFlag |= 1 << i;
            HitPos[i] = edge[i].getPos(t);
        }
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            for (k = j + 1; k < 4; k++) {
                const u32 EdgeIndex0 = PlaneVertexIndexTable[i][j];
                const u32 EdgeIndex1 = PlaneVertexIndexTable[i][k];
                const u32 CheckPattern = (1UL << EdgeIndex0) | (1UL << EdgeIndex1);
                if ((HitFlag & CheckPattern) == CheckPattern) {
                    OutputEdge[HitNum].p0 = HitPos[EdgeIndex0];
                    OutputEdge[HitNum].p1 = HitPos[EdgeIndex1];
                    HitNum++;
                    j = 4;
                    break;
                }
            }
        }
    }
    return HitNum;
}

bool MtCollision::getCrossLine(const MtPlane& plane0, const MtPlane& plane1, MtLine& line) {
    const f32 t0 = plane1.normal.x;
    const f32 t1 = plane1.normal.y;
    const f32 t2 = plane0.normal.x;
    const f32 t3 = plane0.normal.y;
    const f32 t4 = plane1.normal.z;
    const f32 t5 = plane0.normal.z;
    if ((((t0 * t2) + (t1 * t3)) + (t4 * t5)) >= 0.9999999f) {
        return false;
    } else {
        const f32 t6 = plane0.dist;
        const f32 t7 = plane1.dist;
        if (1.1920929e-7f > __builtin_sqrtf(((((t0 * t5) - (t2 * t4)) * ((t0 * t5) - (t2 * t4))) + (((t3 * t4) - (t1 * t5)) * ((t3 * t4) - (t1 * t5)))) + (((t1 * t2) - (t0 * t3)) * ((t1 * t2) - (t0 * t3))))) {
            line.from.x = (((t1 * t2) - (t0 * t3)) * ((t3 * t7) - (t1 * t6))) - (((t0 * t5) - (t2 * t4)) * ((t5 * t7) - (t4 * t6)));
            line.from.y = (((t3 * t4) - (t1 * t5)) * ((t5 * t7) - (t4 * t6))) - (((t1 * t2) - (t0 * t3)) * ((t2 * t7) - (t0 * t6)));
            line.from.z = (((t0 * t5) - (t2 * t4)) * ((t2 * t7) - (t0 * t6))) - (((t3 * t4) - (t1 * t5)) * ((t3 * t7) - (t1 * t6)));
            line.from.pad_ = 0.0f;
            line.dir.x = (t3 * t4) - (t1 * t5);
            line.dir.y = (t0 * t5) - (t2 * t4);
            line.dir.z = (t1 * t2) - (t0 * t3);
        } else {
            line.from.x = (((t1 * t2) - (t0 * t3)) * ((t3 * t7) - (t1 * t6))) - (((t0 * t5) - (t2 * t4)) * ((t5 * t7) - (t4 * t6)));
            line.from.y = (((t3 * t4) - (t1 * t5)) * ((t5 * t7) - (t4 * t6))) - (((t1 * t2) - (t0 * t3)) * ((t2 * t7) - (t0 * t6)));
            line.from.z = (((t0 * t5) - (t2 * t4)) * ((t2 * t7) - (t0 * t6))) - (((t3 * t4) - (t1 * t5)) * ((t3 * t7) - (t1 * t6)));
            line.from.pad_ = 0.0f;
            line.dir.x = ((t3 * t4) - (t1 * t5)) * (1.0f / __builtin_sqrtf(((((t0 * t5) - (t2 * t4)) * ((t0 * t5) - (t2 * t4))) + (((t3 * t4) - (t1 * t5)) * ((t3 * t4) - (t1 * t5)))) + (((t1 * t2) - (t0 * t3)) * ((t1 * t2) - (t0 * t3)))));
            line.dir.y = ((t0 * t5) - (t2 * t4)) * (1.0f / __builtin_sqrtf(((((t0 * t5) - (t2 * t4)) * ((t0 * t5) - (t2 * t4))) + (((t3 * t4) - (t1 * t5)) * ((t3 * t4) - (t1 * t5)))) + (((t1 * t2) - (t0 * t3)) * ((t1 * t2) - (t0 * t3)))));
            line.dir.z = ((t1 * t2) - (t0 * t3)) * (1.0f / __builtin_sqrtf(((((t0 * t5) - (t2 * t4)) * ((t0 * t5) - (t2 * t4))) + (((t3 * t4) - (t1 * t5)) * ((t3 * t4) - (t1 * t5)))) + (((t1 * t2) - (t0 * t3)) * ((t1 * t2) - (t0 * t3)))));
        }
        line.dir.pad_ = 0.0f;
        return true;
    }
}

bool MtCollision::clipLineSegmentByPlane(const MtPlane& ClipPlane, const MtVector3* InputVertexArray, u32 InputVertexNum, MtVector3* OutputVertexArray, f32* OutputDepthArray, u32& OutputVertexNum) {
    OutputVertexNum = 0;
    if (InputVertexNum == 0) {
        return false;
    }
    f32 DistanceBefore;
    f32 DistanceNow = ClipPlane.dist + InputVertexArray[InputVertexNum - 1].innerProduct(ClipPlane.getNormalFast());
    u32 BeforeIndex;
    u32 NowIndex = InputVertexNum - 1;
    for (u32 i = 0; i < InputVertexNum; i++) {
        BeforeIndex = NowIndex;
        NowIndex = i;
        DistanceBefore = DistanceNow;
        DistanceNow = ClipPlane.dist + InputVertexArray[NowIndex].innerProduct(ClipPlane.getNormalFast());
        if (DistanceBefore >= 0.0f) {
            OutputDepthArray[OutputVertexNum] = DistanceBefore;
            OutputVertexArray[OutputVertexNum] = InputVertexArray[BeforeIndex];
            OutputVertexNum++;
            if (DistanceBefore == 0.0f || DistanceNow >= 0.0f) {
                continue;
            }
        } else if (DistanceNow <= 0.0f) {
            continue;
        }
        const MtVector3 VecBefore_to_Now = InputVertexArray[NowIndex] - InputVertexArray[BeforeIndex];
        const f32 toi = DistanceBefore / (DistanceBefore - DistanceNow);
        OutputDepthArray[OutputVertexNum] = 0.0f;
        OutputVertexArray[OutputVertexNum++] = InputVertexArray[BeforeIndex] + VecBefore_to_Now * toi;
    }
    return OutputVertexNum != 0;
}

u32 MtCollision::closestSeparateAxis(f32 MinA, f32 MaxA, f32 MinB, f32 MaxB, f32& depth, bool& FlgHitPlusDirection) {
    if ((MinA == MaxA) && (MinB == MaxB)) {
        return 2;
    }
    if ((MinA == MinB) && (MaxA == MaxB)) {
        return 2;
    }
    if (MinA >= MaxB) {
        depth = MinA - MaxB;
        FlgHitPlusDirection = false;
        return 0;
    } else {
        if (MinB >= MaxA) {
            depth = MinB - MaxA;
            FlgHitPlusDirection = true;
            return 0;
        } else {
            depth = !((MinB - MaxA) > (MinA - MaxB)) ? (MinA - MaxB) : (MinB - MaxA);
            FlgHitPlusDirection = (MinB - MaxA) > (MinA - MaxB);
            return 1;
        }
    }
}

u32 MtCollision::getCoGId(const MtTriangle& tri, const MtVector3& pos, f32* pu, f32* pv, f32* pw) {
    const MtVector3 v0 = tri.p1 - tri.p0;
    const MtVector3 v1 = tri.p2 - tri.p0;
    const MtVector3 v2 = pos - tri.p0;
    const f32 d00 = v0.innerProduct(v0);
    const f32 d01 = v0.innerProduct(v1);
    const f32 d11 = v1.innerProduct(v1);
    const f32 d20 = v2.innerProduct(v0);
    const f32 d21 = v2.innerProduct(v1);
    const f32 denom = d00 * d11 - d01 * d01;
    const f32 v = (d11 * d20 - d01 * d21) / denom;
    const f32 w = (d00 * d21 - d01 * d20) / denom;
    const f32 u = 1.0f - v - w;
    u32 id = 0;
    if (u < 0.0f) {
        id |= 4;
    }
    if (v < 0.0f) {
        id |= 2;
    }
    if (w < 0.0f) {
        id |= 1;
    }
    if (pu != nullptr) {
        *pu = u;
    }
    if (pv != nullptr) {
        *pv = v;
    }
    if (pw != nullptr) {
        *pw = w;
    }
    return id;
}

void MtCollision::getCoGId2(MtCollisionUtil::MtVectorU4& ret, const MtTriangle& tri, const MtVector3& pos0, const MtVector3& pos1) {
    // Approximate from the ELF
    if (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))))) >= (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))))) + ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z))))))) {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) {
            ret.u4[0] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) | 2);
        } else {
            ret.u4[0] = static_cast<unsigned int>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z))))));
        }
    } else {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) {
            ret.u4[0] = 6;
        } else {
            ret.u4[0] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos0.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos0.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos0.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos0.z - tri.p0.z)))))) | 4);
        }
    }
    if (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))))) >= (((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))))) + ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z))))))) {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) {
            ret.u4[1] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) | 2);
        } else {
            ret.u4[1] = static_cast<unsigned int>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z))))));
        }
    } else {
        if (0.0f > ((((((tri.p2.x - tri.p0.x) * (tri.p2.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p2.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p2.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) {
            ret.u4[1] = 6;
        } else {
            ret.u4[1] = static_cast<unsigned int>(static_cast<unsigned long>(0.0f > ((((((tri.p2.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (pos1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (tri.p1.z - tri.p0.z)))) - (((((tri.p2.x - tri.p0.x) * (tri.p1.x - tri.p0.x)) + ((tri.p2.y - tri.p0.y) * (tri.p1.y - tri.p0.y))) + ((tri.p2.z - tri.p0.z) * (tri.p1.z - tri.p0.z))) * ((((tri.p1.x - tri.p0.x) * (pos1.x - tri.p0.x)) + ((tri.p1.y - tri.p0.y) * (pos1.y - tri.p0.y))) + ((tri.p1.z - tri.p0.z) * (pos1.z - tri.p0.z)))))) | 4);
        }
    }
}

u32 MtCollision::getVoronoiId(const MtAABB& aabb, const MtVector3& pos) {
    if (aabb.minpos.x > pos.x) {
        if (aabb.minpos.y > pos.y) {
            if (aabb.minpos.z > pos.z) {
                return 21;
            } else {
                if (pos.z > aabb.maxpos.z) {
                    return 37;
                } else {
                    return 5;
                }
            }
        } else {
            if (pos.y > aabb.maxpos.y) {
                if (aabb.minpos.z > pos.z) {
                    return 25;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 41;
                    } else {
                        return 9;
                    }
                }
            } else {
                if (aabb.minpos.z > pos.z) {
                    return 17;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 33;
                    } else {
                        return 1;
                    }
                }
            }
        }
    } else {
        if (pos.x > aabb.maxpos.x) {
            if (aabb.minpos.y > pos.y) {
                if (aabb.minpos.z > pos.z) {
                    return 22;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 38;
                    } else {
                        return 6;
                    }
                }
            } else {
                if (pos.y > aabb.maxpos.y) {
                    if (aabb.minpos.z > pos.z) {
                        return 26;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 42;
                        } else {
                            return 10;
                        }
                    }
                } else {
                    if (aabb.minpos.z > pos.z) {
                        return 18;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 34;
                        } else {
                            return 2;
                        }
                    }
                }
            }
        } else {
            if (aabb.minpos.y > pos.y) {
                if (aabb.minpos.z > pos.z) {
                    return 20;
                } else {
                    if (pos.z > aabb.maxpos.z) {
                        return 36;
                    } else {
                        return 4;
                    }
                }
            } else {
                if (pos.y > aabb.maxpos.y) {
                    if (aabb.minpos.z > pos.z) {
                        return 24;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 40;
                        } else {
                            return 8;
                        }
                    }
                } else {
                    if (aabb.minpos.z > pos.z) {
                        return 16;
                    } else {
                        if (pos.z > aabb.maxpos.z) {
                            return 32;
                        } else {
                            return 0;
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) f32 MtCollision::getMinimumDistSq(const MtAABB& aabb, const MtLine& line, MtCollisionUtil::AABB_VORONOI_ID voronoi, f32* pLine_t) {
    DDON_STUB("MtCollision::getMinimumDistSq")
    return {};
}

__attribute__((weak)) f32 MtCollision::getMinimumDistSq(const MtAABB& aabb, const MtRay& ray, MtCollisionUtil::AABB_VORONOI_ID voronoi, f32* pLine_t) {
    DDON_STUB("MtCollision::getMinimumDistSq")
    return {};
}

bool MtCollision::getMinimumDistSqEdge(const MtAABB& aabb, MtLineSegment& edge_ls, bool* edge, u32 index) {
    if (edge[index]) {
        switch (index) {
            case 0:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = aabb.maxpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 1:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.minpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 2:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = aabb.minpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 3:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.maxpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.maxpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 4:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = aabb.maxpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 5:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.minpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 6:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = aabb.minpos.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 7:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = aabb.maxpos.y;
                edge_ls.p1.z = edge_ls.p0.z;
                return true;
            }
            case 8:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            case 9:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.maxpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            case 10:
            {
                edge_ls.p0.x = aabb.maxpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            case 11:
            {
                edge_ls.p0.x = aabb.minpos.x;
                edge_ls.p0.y = aabb.minpos.y;
                edge_ls.p0.z = aabb.minpos.z;
                edge_ls.p1.x = edge_ls.p0.x;
                edge_ls.p1.y = edge_ls.p0.y;
                edge_ls.p1.z = aabb.maxpos.z;
                return true;
            }
            default:
            {
                return true;
            }
        }
    } else {
        return false;
    }
}

bool MtCollision::getAABBEdge(MtLineSegment& edge, const MtAABB& aabb, u32 VoronoiID) {
    return aabb.getEdge(edge.p0, edge.p1, VoronoiID);
}

__attribute__((weak)) u32 MtCollision::getAABBEdgeList(MtLineSegment* edge, const MtAABB& aabb, u32 VoronoiID) {
    DDON_STUB("MtCollision::getAABBEdgeList")
    return {};
}

bool MtCollision::getAABBVertex(MtVector3& pos, const MtAABB& aabb, u32 VoronoiID) {
    if (static_cast<int>(VoronoiID) <= 36) {
        switch (VoronoiID - 21u) {
            case 0:
            {
                pos.x = aabb.minpos.x;
                pos.y = aabb.minpos.y;
                pos.z = aabb.minpos.z;
                pos.pad_ = 0.0f;
                return true;
            }
            case 1:
            {
                const f32 t1 = aabb.minpos.y;
                const f32 t2 = aabb.minpos.z;
                pos.x = aabb.maxpos.x;
                pos.y = t1;
                pos.z = t2;
                pos.pad_ = 0.0f;
                return true;
            }
            case 4:
            {
                const f32 t3 = aabb.maxpos.y;
                const f32 t4 = aabb.minpos.z;
                pos.x = aabb.minpos.x;
                pos.y = t3;
                pos.z = t4;
                pos.pad_ = 0.0f;
                return true;
            }
            case 5:
            {
                const f32 t5 = aabb.minpos.z;
                const f32 t6 = aabb.maxpos.y;
                pos.x = aabb.maxpos.x;
                pos.y = t6;
                pos.z = t5;
                pos.pad_ = 0.0f;
                return true;
            }
            default:
            {
                return false;
            }
        }
    } else {
        switch (VoronoiID - 37u) {
            case 0:
            {
                const f32 t0 = aabb.minpos.y;
                const f32 t10 = aabb.maxpos.z;
                pos.x = aabb.minpos.x;
                pos.y = t0;
                pos.z = t10;
                pos.pad_ = 0.0f;
                return true;
            }
            case 1:
            {
                const f32 t7 = aabb.minpos.y;
                const f32 t8 = aabb.maxpos.z;
                pos.x = aabb.maxpos.x;
                pos.y = t7;
                pos.z = t8;
                pos.pad_ = 0.0f;
                return true;
            }
            case 4:
            {
                const f32 t9 = aabb.maxpos.y;
                const f32 t10 = aabb.maxpos.z;
                pos.x = aabb.minpos.x;
                pos.y = t9;
                pos.z = t10;
                pos.pad_ = 0.0f;
                return true;
            }
            case 5:
            {
                pos.x = aabb.maxpos.x;
                pos.y = aabb.maxpos.y;
                pos.z = aabb.maxpos.z;
                pos.pad_ = 0.0f;
                return true;
            }
            default:
            {
                return false;
            }
        }
    }
}

