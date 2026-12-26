#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace nPhysics { class Constant; }

// Type aliases from DWARF
using f32 = float;
using s32 = int;

namespace nPhysics {
    class Constant
    {
    public:
        enum
        {
            MAX_USE_TASK = 3,
            MAX_THREAD = 3,
        };
    public:
        static const f32 DISTANCE_TOLERANCE;
        static const f32 SWING_TOLERANCE;
        static const f32 TWIST_TOLERANCE;
        static const f32 CONSTRAINT_TIME_STEP;
        static const s32 DEFAULT_STEP_PER_SECOND;
        static const f32 DEFAULT_MAX_LINEAR_VELOCITY;
        static const f32 DEFAULT_MAX_ANGULAR_VELOCITY;
    };
}  // namespace nPhysics
