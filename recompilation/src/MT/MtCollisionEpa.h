#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCollisionMinkowskiDiff.h"

// Forward declarations
namespace MtCollisionUtil { struct EpaFace; }
namespace MtCollisionUtil { class MtSimplexSolver; }
struct MtContact;
class MtVector3;

// Declarations
namespace MtCollisionUtil { struct EpaExpandEdge; }
template <typename TYPE0, typename TYPE1> class MtCollisionEpa;

// Type aliases from DWARF
using f32 = float;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace MtCollisionUtil {
    struct EpaExpandEdge
    {
    public:
        MtCollisionUtil::EpaFace* mpFace;  // offset: 0x0
        u8 mFaceEdgeIndex;  // offset: 0x8
    };
}  // namespace MtCollisionUtil

template <typename TYPE0, typename TYPE1>
class MtCollisionEpa
{
public:
    MtCollisionEpa(f32 EpaEpsilon);
    inline ~MtCollisionEpa();
    bool getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, MtCollisionUtil::MtSimplexSolver& GjkSimplex, MtContact& contactA, MtContact& contactB);
private:
    bool makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, MtCollisionUtil::MtSimplexSolver& GjkSimplex);
    inline const MtVector3& addVertex(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, const MtVector3& SupportDirection);
    void addVertex(const MtVector3& SupportCSO, const MtVector3& SupportA, const MtVector3& SupportB);
    MtCollisionUtil::EpaFace* addFace(u16 VertexIndex0, u16 VertexIndex1, u16 VertexIndex2);
    void setFaceAdjacent(MtCollisionUtil::EpaFace& face0, MtCollisionUtil::EpaFace& face1, u8 Face0EdgeIndex, u8 Face1EdgeIndex);
    u32 searchNearestFace(u32 LoopIndex);
    void searchExpandEdge(MtCollisionUtil::EpaFace& NearestFace, u32 TargetEdgeIndex, const MtVector3& NewSupportCSO, u32 LoopIndex);
    bool isInsideOriginInTetrahedronSingle(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3);
    bool isInsideOriginInTetrahedron(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3);
private:
    MtVector3* mpVertexBufferCSO;  // offset: 0x0
    MtVector3* mpVertexBufferA;  // offset: 0x8
    MtVector3* mpVertexBufferB;  // offset: 0x10
    u16 mVertexNum;  // offset: 0x18
    MtCollisionUtil::EpaFace* mpFaceBuffer;  // offset: 0x20
    u32 mFaceBufferNum;  // offset: 0x28
    MtCollisionUtil::EpaFace* mpFaceUseList[128];  // offset: 0x30
    u16 mFaceUseListNum;  // offset: 0x430
    MtCollisionUtil::EpaFace* mpFaceNoUseList[128];  // offset: 0x438
    u32 mFaceNoUseListNum;  // offset: 0x838
    MtCollisionUtil::EpaExpandEdge mEdgeBuffer[64];  // offset: 0x840
    u32 mEdgeBufferNum;  // offset: 0xc40
    f32 mEpsilon;  // offset: 0xc44
};

#include <float.h>

// Included after the classes: the generic bodies below need these complete.
#include "MtCollision.h"
#include "MtCollisionDefine.h"
#include "MtCollisionSimplexSolver.h"
#include "MtGeomLineSegment.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtPrimitive3D.h"

template <typename TYPE0, typename TYPE1>
MtCollisionUtil::EpaFace* MtCollisionEpa<TYPE0, TYPE1>::addFace(u16 VertexIndex0, u16 VertexIndex1, u16 VertexIndex2) {
    const MtPlane FacePlane(mpVertexBufferCSO[VertexIndex0], mpVertexBufferCSO[VertexIndex1], mpVertexBufferCSO[VertexIndex2]);
    const MtVector3& FacePlaneNormal = FacePlane.normal;
    if (FacePlaneNormal.lengthSq() < FLT_EPSILON) {
        return nullptr;
    }
    MtCollisionUtil::EpaFace* pNewFace;
    if (mFaceBufferNum >= 128) {
        if (mFaceNoUseListNum == 0) {
            return nullptr;
        }
        pNewFace = mpFaceNoUseList[mFaceNoUseListNum - 1];
        mFaceNoUseListNum--;
    } else {
        pNewFace = &mpFaceBuffer[mFaceBufferNum];
        mFaceBufferNum++;
    }
    const f32 distance = -FacePlane.dist;
    pNewFace->mNearestPos = FacePlaneNormal * distance;
    pNewFace->mFacePlaneDistanceSq = distance * distance;
    pNewFace->mFlgFaceReverse = FacePlane.dist < 0.0f;
    pNewFace->mFacePlane = FacePlane;
    pNewFace->mVertexIndex[0] = VertexIndex0;
    pNewFace->mVertexIndex[1] = VertexIndex1;
    pNewFace->mVertexIndex[2] = VertexIndex2;
    pNewFace->mFlgObsolute = 0;
    pNewFace->mUseFaceIndex = mFaceUseListNum;
    mpFaceUseList[mFaceUseListNum] = pNewFace;
    mFaceUseListNum++;
    return pNewFace;
}

template <typename TYPE0, typename TYPE1>
bool MtCollisionEpa<TYPE0, TYPE1>::getPenetrateDepth(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, MtCollisionUtil::MtSimplexSolver& GjkSimplex, MtContact& contactA, MtContact& contactB) {
    const u32 ADJACENT_EDGE_INDEX[5] = {0, 1, 2, 0, 1};
    if (mpVertexBufferCSO == nullptr) {
        const size_t VERTEX_SIZE = 16;
        const size_t FACE_SIZE = 80;
        MtVector3* pVertexBuffer = static_cast<MtVector3*>(MtMemory::getAllocator(MtMemoryAllocator::COLLISION)->memAlloc(VERTEX_SIZE * 128 * 3, 16));
        mpVertexBufferCSO = pVertexBuffer;
        mpVertexBufferA = pVertexBuffer + 128;
        mpVertexBufferB = pVertexBuffer + 256;
        mpFaceBuffer = static_cast<MtCollisionUtil::EpaFace*>(MtMemory::getAllocator(MtMemoryAllocator::COLLISION)->memAlloc(FACE_SIZE * 128, 16));
    }
    if (!makeFirstConvex(GjkCSO, GjkSimplex)) {
        return false;
    }
    const u32 ITERATION = 1024;
    u32 LastNearestFaceUseListIndex = 0;
    MtVector3 BeforeSupportCSO = MtVector3::Max;
    for (u32 i = 0; i < ITERATION; i++) {
        const u32 NearestFaceIndex = searchNearestFace(i);
        MtCollisionUtil::EpaFace& NearestFace = *mpFaceUseList[NearestFaceIndex];
        LastNearestFaceUseListIndex = NearestFaceIndex;
        const MtVector3 NearestFaceNormal = NearestFace.mFacePlane.dist > 0.0f ? NearestFace.mFacePlane.getNormalFast() * MtVector3::NegativeOne : NearestFace.mFacePlane.getNormalFast();
        const MtVector3 NewSupportCSO = GjkCSO.getSupportMargin(NearestFaceNormal);
        const MtVector3 NewSupportA = GjkCSO.getLastSupportA();
        const MtVector3 NewSupportB = GjkCSO.getLastSupportB();
        if (NewSupportCSO.isNearEqual(BeforeSupportCSO, MtVector3::Epsilon)) {
            break;
        }
        BeforeSupportCSO = NewSupportCSO;
        const MtVector3 w = NewSupportCSO;
        const MtVector3 v = NearestFace.mNearestPos;
        const f32 l0 = v.length();
        const f32 l1 = w.innerProduct(NearestFaceNormal);
        if (l1 - l0 < mEpsilon) {
            break;
        }
        mpFaceUseList[NearestFaceIndex] = mpFaceUseList[mFaceUseListNum - 1];
        mFaceUseListNum--;
        NearestFace.mFlgObsolute = 1;
        mpFaceNoUseList[mFaceNoUseListNum] = &NearestFace;
        mFaceNoUseListNum++;
        if (mVertexNum >= 128) {
            return false;
        }
        const u16 NewVertexIndex = mVertexNum;
        addVertex(NewSupportCSO, NewSupportA, NewSupportB);
        mEdgeBufferNum = 0;
        searchExpandEdge(NearestFace, 0, NewSupportCSO, i);
        searchExpandEdge(NearestFace, 1, NewSupportCSO, i);
        searchExpandEdge(NearestFace, 2, NewSupportCSO, i);
        if (mEdgeBufferNum == 0) {
            break;
        }
        MtCollisionUtil::EpaFace* pFirstFace = nullptr;
        MtCollisionUtil::EpaFace* pLastFace = nullptr;
        {
            MtCollisionUtil::EpaExpandEdge& EdgeNow = mEdgeBuffer[0];
            MtCollisionUtil::EpaFace& FaceNow = *EdgeNow.mpFace;
            const u32 ExpandEdgeIndex0 = ADJACENT_EDGE_INDEX[EdgeNow.mFaceEdgeIndex + 1];
            const u32 ExpandEdgeIndex1 = ADJACENT_EDGE_INDEX[EdgeNow.mFaceEdgeIndex];
            const u16 VertexIndex0 = FaceNow.mVertexIndex[ExpandEdgeIndex0];
            const u16 VertexIndex1 = FaceNow.mVertexIndex[ExpandEdgeIndex1];
            pFirstFace = addFace(VertexIndex0, VertexIndex1, NewVertexIndex);
            if (pFirstFace == nullptr) {
                break;
            }
            setFaceAdjacent(FaceNow, *pFirstFace, EdgeNow.mFaceEdgeIndex, 0);
            pLastFace = pFirstFace;
        }
        bool FlgBufferEmpty = false;
        for (u32 j = 1; j < mEdgeBufferNum; j++) {
            MtCollisionUtil::EpaExpandEdge& EdgeNow = mEdgeBuffer[j];
            MtCollisionUtil::EpaFace& FaceNow = *EdgeNow.mpFace;
            const u32 ExpandEdgeIndex0 = ADJACENT_EDGE_INDEX[EdgeNow.mFaceEdgeIndex + 1];
            const u32 ExpandEdgeIndex1 = ADJACENT_EDGE_INDEX[EdgeNow.mFaceEdgeIndex];
            const u16 VertexIndex0 = FaceNow.mVertexIndex[ExpandEdgeIndex0];
            const u16 VertexIndex1 = FaceNow.mVertexIndex[ExpandEdgeIndex1];
            MtCollisionUtil::EpaFace* pAddFace = addFace(VertexIndex0, VertexIndex1, NewVertexIndex);
            if (pAddFace == nullptr) {
                FlgBufferEmpty = true;
                break;
            }
            setFaceAdjacent(FaceNow, *pAddFace, EdgeNow.mFaceEdgeIndex, 0);
            setFaceAdjacent(*pAddFace, *pLastFace, 2, 1);
            pLastFace = pAddFace;
        }
        if (FlgBufferEmpty) {
            break;
        }
        setFaceAdjacent(*pLastFace, *pFirstFace, 1, 2);
        if (mFaceUseListNum == 0) {
            break;
        }
    }
    if (mpFaceUseList[LastNearestFaceUseListIndex] == nullptr) {
        return false;
    }
    const MtCollisionUtil::EpaFace& NearestFace = *mpFaceUseList[LastNearestFaceUseListIndex];
    const u32 NearestV0 = NearestFace.mVertexIndex[0];
    const u32 NearestV1 = NearestFace.mVertexIndex[1];
    const u32 NearestV2 = NearestFace.mVertexIndex[2];
    const MtVector3& npos = reinterpret_cast<const MtVector3&>(NearestFace.mNearestPos);
    const MtVector3 edge01 = mpVertexBufferCSO[NearestV1] - mpVertexBufferCSO[NearestV0];
    const MtVector3 edge02 = mpVertexBufferCSO[NearestV2] - mpVertexBufferCSO[NearestV0];
    const MtVector3 toNPos = npos - mpVertexBufferCSO[NearestV0];
    const MtVector3 triNormal = NearestFace.mFacePlane.normal;
    const MtVector3 crossS = triNormal.outerProduct(edge01);
    const MtVector3 crossT = triNormal.outerProduct(edge02);
    const f32 dot01 = edge01.innerProduct(crossT);
    const f32 dot02 = edge02.innerProduct(crossS);
    if (fabsf(dot01) < FLT_EPSILON || fabsf(dot02) < FLT_EPSILON) {
        return false;
    }
    const f32 lamda1 = toNPos.innerProduct(crossT) / dot01;
    const f32 lamda2 = toNPos.innerProduct(crossS) / dot02;
    const MtVector3 edge01_A = mpVertexBufferA[NearestV1] - mpVertexBufferA[NearestV0];
    const MtVector3 edge02_A = mpVertexBufferA[NearestV2] - mpVertexBufferA[NearestV0];
    const MtVector3 posA = mpVertexBufferA[NearestV0] + edge01_A * lamda1 + edge02_A * lamda2;
    const MtVector3 edge01_B = mpVertexBufferB[NearestV1] - mpVertexBufferB[NearestV0];
    const MtVector3 edge02_B = mpVertexBufferB[NearestV2] - mpVertexBufferB[NearestV0];
    const MtVector3 posB = mpVertexBufferB[NearestV0] + edge01_B * lamda1 + edge02_B * lamda2;
    const MtVector3 normal = posB - posA;
    const f32 distance = normal.length();
    const MtVector3 normalN = normal.normalize();
    contactA.initialize(posA, -normalN, -distance, 0.0f, true);
    contactB.initialize(posB, normalN, -distance, 0.0f, true);
    return true;
}

template <typename TYPE0, typename TYPE1>
bool MtCollisionEpa<TYPE0, TYPE1>::isInsideOriginInTetrahedron(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3) {
    return isInsideOriginInTetrahedronSingle(p0, p1, p2, p3)
        && isInsideOriginInTetrahedronSingle(p0, p2, p3, p1)
        && isInsideOriginInTetrahedronSingle(p0, p3, p1, p2)
        && isInsideOriginInTetrahedronSingle(p0, p3, p2, p1);
}

template <typename TYPE0, typename TYPE1>
bool MtCollisionEpa<TYPE0, TYPE1>::makeFirstConvex(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, MtCollisionUtil::MtSimplexSolver& GjkSimplex) {
    const u32 SimplexType = GjkSimplex.getSimplexType();
    switch (SimplexType) {
    case MtCollisionUtil::MtSimplexSolver::TYPE_ID_POINT:
        return false;
    case MtCollisionUtil::MtSimplexSolver::TYPE_ID_LINESEGMENT: {
        const MtVector3& CsoVertex0 = *GjkSimplex.getVertex(0);
        const MtVector3& CsoVertex1 = *GjkSimplex.getVertex(1);
        const MtLineSegment ls(CsoVertex0, CsoVertex1);
        const MtVector3 lsDir = ls.getDir();
        const MtVector3 lsDirA = lsDir.abs();
        MtVector3 BaseAxis;
        if (lsDirA.y > lsDirA.x) {
            BaseAxis = lsDirA.z > lsDirA.x ? MtVector3::AxisX : MtVector3::AxisZ;
        } else {
            BaseAxis = lsDirA.y < lsDirA.z ? MtVector3::AxisY : MtVector3::AxisZ;
        }
        const MtVector3 ExpandVecLS = lsDir.outerProduct(BaseAxis);
        MtMatrix RotateMat;
        RotateMat.setRotateAxis(lsDir, 3.141593f * 2.0f / 3.0f);
        const MtVector3 ExpandVecRotate0 = ExpandVecLS.transform(RotateMat);
        const MtVector3 ExpandVecRotate1 = ExpandVecRotate0.transform(RotateMat);
        const MtVector3& SupportCSO0 = addVertex(GjkCSO, ExpandVecLS);
        const MtVector3& SupportCSO1 = addVertex(GjkCSO, ExpandVecRotate0);
        const MtVector3& SupportCSO2 = addVertex(GjkCSO, ExpandVecRotate1);
        if (isInsideOriginInTetrahedron(SupportCSO0, SupportCSO1, SupportCSO2, CsoVertex0)) {
            addVertex(CsoVertex0, *GjkSimplex.getVertexA(0), *GjkSimplex.getVertexB(0));
        } else if (isInsideOriginInTetrahedron(SupportCSO0, SupportCSO1, SupportCSO2, CsoVertex1)) {
            addVertex(CsoVertex1, *GjkSimplex.getVertexA(1), *GjkSimplex.getVertexB(1));
        } else {
            return false;
        }
        break;
    }
    case MtCollisionUtil::MtSimplexSolver::TYPE_ID_TRIANGLE: {
        const MtVector3& SupportCSO0 = *GjkSimplex.getVertex(0);
        const MtVector3& SupportCSO1 = *GjkSimplex.getVertex(1);
        const MtVector3& SupportCSO2 = *GjkSimplex.getVertex(2);
        addVertex(SupportCSO0, *GjkSimplex.getVertexA(0), *GjkSimplex.getVertexB(0));
        addVertex(SupportCSO1, *GjkSimplex.getVertexA(1), *GjkSimplex.getVertexB(1));
        addVertex(SupportCSO2, *GjkSimplex.getVertexA(2), *GjkSimplex.getVertexB(2));
        const MtTriangle tri(SupportCSO0, SupportCSO1, SupportCSO2);
        const MtPlane triPlane(SupportCSO0, SupportCSO1, SupportCSO2);
        const MtVector3 triNormal = triPlane.normal;
        const MtVector3 UseDirection = triPlane.dist > 0.0f ? triNormal : triNormal * MtVector3::NegativeOne;
        const MtVector3 NewSupportCSO = GjkCSO.getSupportMargin(UseDirection);
        const MtVector3 NewSupportA = GjkCSO.getLastSupportA();
        const MtVector3 NewSupportB = GjkCSO.getLastSupportB();
        if (!isInsideOriginInTetrahedron(SupportCSO0, SupportCSO1, SupportCSO2, NewSupportCSO)) {
            return false;
        }
        addVertex(NewSupportCSO, NewSupportA, NewSupportB);
        break;
    }
    case MtCollisionUtil::MtSimplexSolver::TYPE_ID_TETRAHEDRON:
        addVertex(*GjkSimplex.getVertex(0), *GjkSimplex.getVertexA(0), *GjkSimplex.getVertexB(0));
        addVertex(*GjkSimplex.getVertex(1), *GjkSimplex.getVertexA(1), *GjkSimplex.getVertexB(1));
        addVertex(*GjkSimplex.getVertex(2), *GjkSimplex.getVertexA(2), *GjkSimplex.getVertexB(2));
        addVertex(*GjkSimplex.getVertex(3), *GjkSimplex.getVertexA(3), *GjkSimplex.getVertexB(3));
        if (!isInsideOriginInTetrahedron(mpVertexBufferCSO[0], mpVertexBufferCSO[1], mpVertexBufferCSO[2], mpVertexBufferCSO[3])) {
            return false;
        }
        break;
    }
    MtCollisionUtil::EpaFace* pFirstFace0 = addFace(0, 1, 2);
    MtCollisionUtil::EpaFace* pFirstFace1 = addFace(0, 3, 1);
    MtCollisionUtil::EpaFace* pFirstFace2 = addFace(0, 2, 3);
    MtCollisionUtil::EpaFace* pFirstFace3 = addFace(1, 3, 2);
    if (pFirstFace0 == nullptr || pFirstFace1 == nullptr || pFirstFace2 == nullptr || pFirstFace3 == nullptr) {
        return false;
    }
    setFaceAdjacent(*pFirstFace0, *pFirstFace1, 0, 2);
    setFaceAdjacent(*pFirstFace0, *pFirstFace3, 1, 2);
    setFaceAdjacent(*pFirstFace0, *pFirstFace2, 2, 0);
    setFaceAdjacent(*pFirstFace1, *pFirstFace2, 0, 2);
    setFaceAdjacent(*pFirstFace1, *pFirstFace3, 1, 0);
    setFaceAdjacent(*pFirstFace2, *pFirstFace3, 1, 1);
    return true;
}

template <typename TYPE0, typename TYPE1>
const MtVector3& MtCollisionEpa<TYPE0, TYPE1>::addVertex(MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>& GjkCSO, const MtVector3& SupportDirection) {
    mpVertexBufferCSO[mVertexNum] = GjkCSO.getSupportMargin(SupportDirection);
    mpVertexBufferA[mVertexNum] = GjkCSO.getLastSupportA();
    mpVertexBufferB[mVertexNum] = GjkCSO.getLastSupportB();
    const MtVector3& ret = mpVertexBufferCSO[mVertexNum];
    mVertexNum++;
    return ret;
}

template <typename TYPE0, typename TYPE1>
void MtCollisionEpa<TYPE0, TYPE1>::searchExpandEdge(MtCollisionUtil::EpaFace& NearestFace, u32 TargetEdgeIndex, const MtVector3& NewSupportCSO, u32 LoopIndex) {
    const u32 ADJACENT_EDGE_INDEX[5] = {0, 1, 2, 0, 1};
    MtCollisionUtil::EpaExpandEdge StackArray[64];
    u32 StackNum = 0;
    StackArray[StackNum].mpFace = NearestFace.mpAdjacentFace[TargetEdgeIndex];
    StackArray[StackNum].mFaceEdgeIndex = NearestFace.mAdjacentEdgeIndex[TargetEdgeIndex];
    StackNum++;
    do {
        MtCollisionUtil::EpaExpandEdge NowEdge = StackArray[StackNum - 1];
        StackNum--;
        MtCollisionUtil::EpaFace& NowFace = *NowEdge.mpFace;
        if (NowFace.mFlgObsolute == 1) {
            continue;
        }
        const f32 distance = NewSupportCSO.innerProduct(NowFace.mFacePlane.getNormalFast()) + NowFace.mFacePlane.dist;
        if ((!NowFace.mFlgFaceReverse && distance > 0.0f) || (NowFace.mFlgFaceReverse && distance < 0.0f)) {
            mEdgeBuffer[mEdgeBufferNum] = NowEdge;
            mEdgeBufferNum++;
        } else {
            NowFace.mFlgObsolute = 1;
            const u32 AdjacentOtherEdgeIndex0 = ADJACENT_EDGE_INDEX[NowEdge.mFaceEdgeIndex + 2];
            const u32 AdjacentOtherEdgeIndex1 = ADJACENT_EDGE_INDEX[NowEdge.mFaceEdgeIndex + 1];
            StackArray[StackNum].mpFace = NowFace.mpAdjacentFace[AdjacentOtherEdgeIndex0];
            StackArray[StackNum].mFaceEdgeIndex = NowFace.mAdjacentEdgeIndex[AdjacentOtherEdgeIndex0];
            StackArray[StackNum + 1].mpFace = NowFace.mpAdjacentFace[AdjacentOtherEdgeIndex1];
            StackArray[StackNum + 1].mFaceEdgeIndex = NowFace.mAdjacentEdgeIndex[AdjacentOtherEdgeIndex1];
            StackNum += 2;
        }
    } while (StackNum != 0);
}

template <typename TYPE0, typename TYPE1>
inline MtCollisionEpa<TYPE0, TYPE1>::MtCollisionEpa(f32 EpaEpsilon) {
    mpVertexBufferCSO = nullptr;
    mpVertexBufferA = nullptr;
    mpVertexBufferB = nullptr;
    mVertexNum = 0;
    mpFaceBuffer = nullptr;
    mFaceBufferNum = 0;
    mFaceUseListNum = 0;
    mEdgeBufferNum = 0;
    mFaceNoUseListNum = 0;
    mEpsilon = EpaEpsilon;
}

template <typename TYPE0, typename TYPE1>
inline bool MtCollisionEpa<TYPE0, TYPE1>::isInsideOriginInTetrahedronSingle(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3) {
    const MtTriangle tri012(p0, p1, p2);
    const MtVector3 triNormal = tri012.getNormal();
    const MtVector3 toAP = p0 * MtVector3::NegativeOne;
    const MtVector3 toAD = p3 - p0;
    const f32 dist_p = toAP.innerProduct(triNormal);
    const f32 dist_d = toAD.innerProduct(triNormal);
    return dist_p * dist_d > 0.0f;
}

template <typename TYPE0, typename TYPE1>
inline MtCollisionEpa<TYPE0, TYPE1>::~MtCollisionEpa() {
    if (mpVertexBufferCSO != nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::COLLISION)->memFree(mpVertexBufferCSO);
    }
    if (mpFaceBuffer != nullptr) {
        MtMemory::getAllocator(MtMemoryAllocator::COLLISION)->memFree(mpFaceBuffer);
    }
}

template <typename TYPE0, typename TYPE1>
inline u32 MtCollisionEpa<TYPE0, TYPE1>::searchNearestFace(u32 LoopIndex) {
    u32 NearestFaceIndex = 0;
    f32 NearestFaceDistanceSq = FLT_MAX;
    for (u32 i = 0; i < mFaceUseListNum;) {
        if (mpFaceUseList[i]->mFlgObsolute == 1) {
            mpFaceNoUseList[mFaceNoUseListNum] = mpFaceUseList[i];
            mFaceNoUseListNum++;
            mpFaceUseList[i] = mpFaceUseList[mFaceUseListNum - 1];
            mFaceUseListNum--;
            continue;
        }
        if (NearestFaceDistanceSq <= mpFaceUseList[i]->mFacePlaneDistanceSq) {
            i++;
            continue;
        }
        NearestFaceDistanceSq = mpFaceUseList[i]->mFacePlaneDistanceSq;
        NearestFaceIndex = i;
        i++;
    }
    return NearestFaceIndex;
}

template <typename TYPE0, typename TYPE1>
inline void MtCollisionEpa<TYPE0, TYPE1>::addVertex(const MtVector3& SupportCSO, const MtVector3& SupportA, const MtVector3& SupportB) {
    mpVertexBufferCSO[mVertexNum] = SupportCSO;
    mpVertexBufferA[mVertexNum] = SupportA;
    mpVertexBufferB[mVertexNum] = SupportB;
    mVertexNum++;
}

template <typename TYPE0, typename TYPE1>
inline void MtCollisionEpa<TYPE0, TYPE1>::setFaceAdjacent(MtCollisionUtil::EpaFace& face0, MtCollisionUtil::EpaFace& face1, u8 Face0EdgeIndex, u8 Face1EdgeIndex) {
    face0.mpAdjacentFace[Face0EdgeIndex] = &face1;
    face1.mpAdjacentFace[Face1EdgeIndex] = &face0;
    face0.mAdjacentEdgeIndex[Face0EdgeIndex] = Face1EdgeIndex;
    face1.mAdjacentEdgeIndex[Face1EdgeIndex] = Face0EdgeIndex;
}
