#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtMath.h"

// Forward declarations
class MtVector3;

// Declarations
namespace MtCollisionUtil { template <typename TYPE0, typename TYPE1> class MtMinkowskiDiffBase; }

namespace MtCollisionUtil {
    template <typename TYPE0, typename TYPE1>
    class MtMinkowskiDiffBase
    {
    public:
        MtMinkowskiDiffBase(const TYPE0* pA, const TYPE1* pB);
        ~MtMinkowskiDiffBase();
        MtVector3 getSupportMargin(const MtVector3& v);
        void getSupportCore(const MtVector3& v);
        MtVector3 getSupport(const MtVector3& v);
        void trace() const;
        const MtVector3& getLastSupportA();
        const MtVector3& getLastSupportB();
    protected:
        const TYPE0* mpConvexA;  // offset: 0x0
        const TYPE1* mpConvexB;  // offset: 0x8
        MtVector3 mLastSupportA;  // offset: 0x10
        MtVector3 mLastSupportB;  // offset: 0x20
    };
}  // namespace MtCollisionUtil

template <typename TYPE0, typename TYPE1>
MtVector3 MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>::getSupportMargin(const MtVector3& v) {
    const f32 DEFAULT_MARGIN = 0.04f;
    getSupportCore(v);
    const f32 margin = DEFAULT_MARGIN * 2.0f;
    const MtVector3 support = mLastSupportA - mLastSupportB;
    return support + v * margin;
}

template <typename TYPE0, typename TYPE1>
inline MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>::MtMinkowskiDiffBase(const TYPE0* pA, const TYPE1* pB) {
    mpConvexA = pA;
    mpConvexB = pB;
}

template <typename TYPE0, typename TYPE1>
inline const MtVector3& MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>::getLastSupportA() {
    return mLastSupportA;
}

template <typename TYPE0, typename TYPE1>
inline const MtVector3& MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>::getLastSupportB() {
    return mLastSupportB;
}

template <typename TYPE0, typename TYPE1>
inline void MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>::getSupportCore(const MtVector3& v) {
    mLastSupportA = mpConvexA->getSupportConst(v);
    mLastSupportB = mpConvexB->getSupportConst(-v);
}

template <typename TYPE0, typename TYPE1>
inline MtCollisionUtil::MtMinkowskiDiffBase<TYPE0, TYPE1>::~MtMinkowskiDiffBase() {
}
