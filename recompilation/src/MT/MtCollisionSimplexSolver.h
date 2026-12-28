#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtMath.h"

// Forward declarations
class MtVector3;

// Declarations
namespace MtCollisionUtil { class MtSimplexSolver; }

// Type aliases from DWARF
using f32 = float;
using u32 = unsigned int;

namespace MtCollisionUtil {
    class MtSimplexSolver
    {
    public:
        enum SIMPLEX_TYPE
        {
            TYPE_ID_NONE = 0,
            TYPE_ID_POINT = 1,
            TYPE_ID_LINESEGMENT = 2,
            TYPE_ID_TRIANGLE = 3,
            TYPE_ID_TETRAHEDRON = 4,
            TYPE_ID_NUM = 5,
        };
    public:
        MtSimplexSolver(f32 AddVertexEpsilon);
        ~MtSimplexSolver();
        void init();
        bool addVertex(const MtVector3& w, const MtVector3& a, const MtVector3& b);
        bool update(MtVector3& v, u32 LoopIndex);
        f32 getMaxSqDist();
        bool isFull() const;
        bool isEmpty() const;
        bool isExist(const MtVector3&);
        MtVector3* getVertex(u32 id);
        MtVector3* getVertexA(u32 id);
        MtVector3* getVertexB(u32 id);
        u32 getSimplexType();
        void getClosestPosRegistedSimplex(MtVector3& posA, MtVector3& posB, MtVector3& normalA, MtVector3& normalB, const MtVector3& OffsetA, const MtVector3& OffsetB);
    protected:
        void setSimplexType(u32 type);
        void copyData(u32 DestID, u32 SrcID);
        void closestPoint(MtVector3& NextSeparateAxis);
        void closestLineSegment(MtVector3& NextSeparateAxis);
        u32 closestTriangleForTest(bool FlgRegisterDelete, MtVector3& NextSeparateAxis, const MtVector3& p0, const MtVector3& p1, const MtVector3& p2);
        bool closestTetrahedron(MtVector3& NextSeparateAxis, const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3);
        bool isOutsideOriginTriangularPyramid(const MtVector3& p0, const MtVector3& p1, const MtVector3& p2, const MtVector3& p3);
        template <bool FLG_REGIST_DELETE> u32 closestTriangle(MtVector3& NextSeparateAxis, const MtVector3& p0, const MtVector3& p1, const MtVector3& p2);
    protected:
        u32 mSimplexType;  // offset: 0x0
        MtVector3 mSimplexVec[6];  // offset: 0x10
        MtVector3 mSimplexPosA[6];  // offset: 0x70
        MtVector3 mSimplexPosB[6];  // offset: 0xd0
        MtVector3 mPos1;  // offset: 0x130
        MtVector3 mPos2;  // offset: 0x140
        MtVector3 mVec;  // offset: 0x150
        MtVector3 mLastVec;  // offset: 0x160
        bool mValidClosest;  // offset: 0x170
        bool mUpdate;  // offset: 0x171
        f32 mAddVertexEpsilon;  // offset: 0x174
    public:
        static const u32 MAX_VERTEX = 6;
    };
}  // namespace MtCollisionUtil

template <bool FLG_REGIST_DELETE>
u32 MtCollisionUtil::MtSimplexSolver::closestTriangle(MtVector3& NextSeparateAxis, const MtVector3& p0, const MtVector3& p1, const MtVector3& p2) {
    const bool FlgRegDel = FLG_REGIST_DELETE;
    const MtVector3& origin = MtVector3::Zero;
    const MtVector3 v01 = p1 - p0;
    const MtVector3 v02 = p2 - p0;
    const MtVector3 vC0 = origin - p0;
    const f32 dot1 = v01.innerProduct(vC0);
    const f32 dot2 = v02.innerProduct(vC0);
    const bool cmp01 = dot1 <= 0.0f;
    const bool cmp02 = dot2 <= 0.0f;
    const bool cmp0 = cmp01 && cmp02;
    if (cmp0) {
        NextSeparateAxis = p0;
        return 3;
    }
    const MtVector3 vC1 = origin - p1;
    const f32 dot3 = v01.innerProduct(vC1);
    const f32 dot4 = v02.innerProduct(vC1);
    const bool cmp10 = dot3 >= 0.0f;
    const bool cmp11 = dot4 <= dot3;
    const bool cmp1 = cmp10 && cmp11;
    if (cmp1) {
        NextSeparateAxis = p1;
        return 5;
    }
    const f32 d14 = dot1 * dot4;
    const f32 d32 = dot3 * dot2;
    const f32 vc = d14 - d32;
    const bool cmp20 = vc <= 0.0f;
    const bool cmp21 = dot1 >= 0.0f;
    const bool cmp22 = dot3 <= 0.0f;
    const bool cmp2 = cmp20 && cmp21 && cmp22;
    if (cmp2) {
        const f32 diff = dot1 - dot3;
        const f32 diffR = diff != 0.0f ? 1.0f / diff : 0.0f;
        const f32 v = dot1 * diffR;
        const bool cmp23 = v < 0.0f;
        if (cmp23) {
            NextSeparateAxis = p0;
            return 3;
        }
        mSimplexType = TYPE_ID_LINESEGMENT;
        NextSeparateAxis = p0 + v01 * v;
        return 1;
    }
    const MtVector3 vC2 = origin - p2;
    const f32 dot5 = v01.innerProduct(vC2);
    const f32 dot6 = v02.innerProduct(vC2);
    const bool cmp30 = dot6 >= 0.0f;
    const bool cmp31 = dot5 <= dot6;
    const bool cmp3 = cmp30 && cmp31;
    if (cmp3) {
        NextSeparateAxis = p2;
        return 6;
    }
    const f32 vb = dot5 * dot2 - dot1 * dot6;
    const bool cmp40 = vb <= 0.0f;
    const bool cmp41 = dot2 >= 0.0f;
    const bool cmp42 = dot6 <= 0.0f;
    const bool cmp4 = cmp40 && cmp41 && cmp42;
    if (cmp4) {
        const f32 diff = dot2 - dot6;
        const f32 diffR = diff != 0.0f ? 1.0f / diff : 0.0f;
        const f32 w = dot2 * diffR;
        const bool cmp43 = w < 0.0f;
        if (cmp43) {
            NextSeparateAxis = p0;
            return 3;
        }
        NextSeparateAxis = p0 + v02 * w;
        return 2;
    }
    const f32 va = dot3 * dot6 - dot5 * dot4;
    const f32 diff43 = dot4 - dot3;
    const f32 diff56 = dot5 - dot5;
    const bool cmp50 = va <= 0.0f;
    const bool cmp51 = diff43 >= 0.0f;
    const bool cmp52 = diff56 >= 0.0f;
    const bool cmp5 = cmp50 && cmp51 && cmp52;
    if (cmp5) {
        const f32 Total = diff43 + diff56;
        const f32 TotalR = Total != 0.0f ? 1.0f / Total : 0.0f;
        const f32 w = diff43 * TotalR;
        const bool cmp53 = w < 0.0f;
        if (cmp53) {
            NextSeparateAxis = p1;
            return 5;
        }
        NextSeparateAxis = p1 + (p2 - p1) * w;
        return 4;
    }
    const f32 TotalABC = va + vb + vc;
    const f32 denom = 1.0f / TotalABC;
    const f32 v = vb * denom;
    const f32 w = vc * denom;
    NextSeparateAxis = p0 + v01 * v + v02 * w;
    return 0;
}

inline MtCollisionUtil::MtSimplexSolver::MtSimplexSolver(f32 AddVertexEpsilon) {
    mAddVertexEpsilon = AddVertexEpsilon;
    mValidClosest = false;
    init();
}

inline u32 MtCollisionUtil::MtSimplexSolver::getSimplexType() {
    // unproven
    return mSimplexType;
}

inline MtVector3* MtCollisionUtil::MtSimplexSolver::getVertex(u32 id) {
    // unproven
    return &mSimplexVec[id];
}

inline MtVector3* MtCollisionUtil::MtSimplexSolver::getVertexA(u32 id) {
    // unproven
    return &mSimplexPosA[id];
}

inline MtVector3* MtCollisionUtil::MtSimplexSolver::getVertexB(u32 id) {
    // unproven
    return &mSimplexPosB[id];
}

inline void MtCollisionUtil::MtSimplexSolver::init() {
    // unproven
    mValidClosest = false;
    mSimplexType = TYPE_ID_NONE;
    mUpdate = true;
    mVec = MtVector3::Zero;
    mLastVec = MtVector3::Max;
    __builtin_prefetch(&mSimplexVec[0]);
}

__attribute__((used)) inline bool MtCollisionUtil::MtSimplexSolver::update(MtVector3& v, u32 LoopIndex) {
    // unproven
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

inline MtCollisionUtil::MtSimplexSolver::~MtSimplexSolver() {
    // unproven
}
