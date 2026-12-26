// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "MtCollisionSimplexSolver.h"
#include "MtCollision.h"
#include "MtMath.h"
#include "MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool MtCollisionUtil::MtSimplexSolver::addVertex(const MtVector3& w, const MtVector3& a, const MtVector3& b) {
    mLastVec = w;
    mUpdate = true;
    const MtVector3 epsilon(mAddVertexEpsilon, mAddVertexEpsilon, mAddVertexEpsilon);
    switch (mSimplexType) {
    case 1:
        if (w.isNearEqual(mSimplexVec[0], epsilon)) {
            return false;
        }
        break;
    case 2: {
        const MtLineSegment ls(mSimplexVec[0], mSimplexVec[1]);
        const f32 distSq = MtCollision::sqrDistance(ls, w, nullptr);
        if (distSq < mAddVertexEpsilon) {
            return false;
        }
        break;
    }
    case 3: {
        const MtTriangle tri(mSimplexVec[0], mSimplexVec[1], mSimplexVec[2]);
        MtContact contact;
        const MtPlane triPlane(tri.p0, tri.p1, tri.p2);
        const f32 distancePlane = w.innerProduct(triPlane.normal) + triPlane.dist;
        const f32 distancePlaneA = fabsf(distancePlane);
        if (distancePlaneA < mAddVertexEpsilon) {
            return false;
        }
        break;
    }
    }
    mSimplexVec[mSimplexType] = w;
    mSimplexPosA[mSimplexType] = a;
    mSimplexPosB[mSimplexType] = b;
    ++mSimplexType;
    return true;
}

bool MtCollisionUtil::MtSimplexSolver::update(MtVector3& v, u32 LoopIndex) {
    if (!mUpdate) {
        v = mVec;
        return mValidClosest;
    }
    mUpdate = false;
    switch (mSimplexType) {
    case TYPE_ID_NONE:
        mValidClosest = false;
        return false;
    case TYPE_ID_POINT:
        mVec = mSimplexVec[0];
        break;
    case TYPE_ID_LINESEGMENT:
        closestLineSegment(mVec);
        break;
    case TYPE_ID_TRIANGLE:
        closestTriangle<true>(mVec, mSimplexVec[0], mSimplexVec[1], mSimplexVec[2]);
        break;
    case TYPE_ID_TETRAHEDRON:
        if (!closestTetrahedron(mVec, mSimplexVec[0], mSimplexVec[1], mSimplexVec[2], mSimplexVec[3])) {
            mVec = MtVector3::Zero;
        }
        break;
    default:
        return false;
    }
    v = mVec;
    return true;
}

__attribute__((weak)) void MtCollisionUtil::MtSimplexSolver::getClosestPosRegistedSimplex(MtVector3& posA, MtVector3& posB, MtVector3& normalA, MtVector3& normalB, const MtVector3& OffsetA, const MtVector3& OffsetB) {
    DDON_STUB("MtCollisionUtil::MtSimplexSolver::getClosestPosRegistedSimplex")
    /* stub */
}

void MtCollisionUtil::MtSimplexSolver::closestLineSegment(MtVector3& NextSeparateAxis) {
    f32 t0 = mSimplexVec[0].x;
    f32 t1 = mSimplexVec[0].y;
    f32 t2 = mSimplexVec[0].z;
    f32 t3 = mSimplexVec[1].x;
    f32 t4 = mSimplexVec[1].y;
    f32 t5 = mSimplexVec[1].z;
    if (0.0f > (((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2)))) {
        mSimplexType = 1;
        NextSeparateAxis.x = t0;
        NextSeparateAxis.y = t1;
        NextSeparateAxis.z = t2;
        NextSeparateAxis.pad_ = 0.0f;
    } else {
        if ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) > ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))) {
            mSimplexType = 1;
            NextSeparateAxis.x = t3;
            NextSeparateAxis.y = t4;
            NextSeparateAxis.z = t5;
            NextSeparateAxis.pad_ = 0.0f;
            mSimplexVec[0].x = mSimplexVec[1].x;
            mSimplexVec[0].y = mSimplexVec[1].y;
            mSimplexVec[0].z = mSimplexVec[1].z;
            mSimplexVec[0].pad_ = 0.0f;
            mSimplexPosA[0].x = mSimplexPosA[1].x;
            mSimplexPosA[0].y = mSimplexPosA[1].y;
            mSimplexPosA[0].z = mSimplexPosA[1].z;
            mSimplexPosA[0].pad_ = 0.0f;
            mSimplexPosB[0].x = mSimplexPosB[1].x;
            mSimplexPosB[0].y = mSimplexPosB[1].y;
            mSimplexPosB[0].z = mSimplexPosB[1].z;
            mSimplexPosB[0].pad_ = 0.0f;
        } else {
            f32 t7 = mSimplexPosA[0].y;
            f32 t8 = mSimplexPosA[1].y;
            f32 t9 = mSimplexPosA[1].z;
            f32 t10 = mSimplexPosA[0].z;
            f32 t11 = mSimplexPosB[1].y;
            f32 t12 = mSimplexPosB[0].y;
            f32 t13 = mSimplexPosB[1].z;
            f32 t14 = mSimplexPosB[0].z;
            NextSeparateAxis.x = (mSimplexPosA[0].x + ((mSimplexPosA[1].x - mSimplexPosA[0].x) * ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) / ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) - (mSimplexPosB[0].x + ((mSimplexPosB[1].x - mSimplexPosB[0].x) * ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) / ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))));
            NextSeparateAxis.y = (t7 + ((t8 - t7) * ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) / ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) - (t12 + ((t11 - t12) * ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) / ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))));
            NextSeparateAxis.z = (t10 + ((t9 - t10) * ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) / ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) - (t14 + ((t13 - t14) * ((((-(t1 * (t4 - t1))) - (t0 * (t3 - t0))) - (t2 * (t5 - t2))) / ((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))));
            NextSeparateAxis.pad_ = 0.0f;
        }
    }
}

__attribute__((weak)) bool MtCollisionUtil::MtSimplexSolver::closestTetrahedron(MtVector3& NextSeparateAxis, const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3) {
    DDON_STUB("MtCollisionUtil::MtSimplexSolver::closestTetrahedron")
    return {};
}

