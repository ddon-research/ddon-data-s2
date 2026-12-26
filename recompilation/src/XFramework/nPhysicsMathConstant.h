#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace nPhysics { namespace Math { class Constant; } }

// Type aliases from DWARF
using f32 = float;

namespace nPhysics {
    namespace Math {
        class Constant
        {
        public:
            static const f32 ZERO[];
            static const f32 ONE[];
            static const f32 AXIS_X[];
            static const f32 AXIS_Y[];
            static const f32 AXIS_Z[];
            static const f32 AXIS_W[];
        };
    }  // namespace Math
}  // namespace nPhysics
