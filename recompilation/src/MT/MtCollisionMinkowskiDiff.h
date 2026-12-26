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
