#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct MtFloat4A;
class MtQuaternion;
namespace nPhysics { namespace Math { class Vector3; } }
namespace nPhysics { namespace Math { class Vector4; } }

// Declarations
namespace nPhysics { namespace Math { class Quaternion; } }

// Type aliases from DWARF
using f32 = float;

namespace nPhysics {
    namespace Math {
        class Quaternion
        {
        public:
            Quaternion();
            Quaternion(const f32 x, const f32 y, const f32 z, const f32 w);
            Quaternion(const nPhysics::Math::Vector3& base_direction, const nPhysics::Math::Vector3& target_direction);
            Quaternion(const f32* value);
            Quaternion(const nPhysics::Math::Vector4& value);
            Quaternion(const MtQuaternion& value);
            Quaternion(const MtFloat4A& value);
            ~Quaternion();
            void load(const f32* value);
            void load(const MtQuaternion& value);
            void load(const MtFloat4A& value);
            void load(const nPhysics::Math::Vector4& value);
            void load(const nPhysics::Math::Quaternion& value);
            void store(MtFloat4A& output) const;
            operator MtQuaternion() const;
            void operator=(const MtQuaternion& value);
            void operator=(const MtFloat4A&);
            void operator=(const nPhysics::Math::Vector4&);
            void operator=(const nPhysics::Math::Quaternion& value);
            void operator+=(const nPhysics::Math::Quaternion&);
            void operator*=(const nPhysics::Math::Quaternion& value);
            nPhysics::Math::Quaternion operator*(const nPhysics::Math::Quaternion& value) const;
            void store(MtQuaternion& output) const;
            f32 getX() const;
            f32 getY() const;
            f32 getZ() const;
            f32 getW() const;
            void setX(const f32);
            void setY(const f32);
            void setZ(const f32);
            void setW(const f32);
            f32 dot(const nPhysics::Math::Quaternion& value) const;
            void slerp(const nPhysics::Math::Quaternion& start, const nPhysics::Math::Quaternion& end, const f32 t);
            nPhysics::Math::Quaternion conjugate() const;
            nPhysics::Math::Quaternion normalize() const;
            void identity();
            nPhysics::Math::Quaternion multiply(const nPhysics::Math::Vector3& value);
            void rotationDirection(const nPhysics::Math::Vector3& base_direction, const nPhysics::Math::Vector3& target_direction);
            void rotationMinimum();
            void getRotationAxis(nPhysics::Math::Vector3& output_axis, f32& output_angle) const;
            nPhysics::Math::Vector3 getDirection() const;
            nPhysics::Math::Vector3 get_angular_velocity() const;
            static void check(const nPhysics::Math::Quaternion&);
        private:
            f32 X;  // offset: 0x0
            f32 Y;  // offset: 0x4
            f32 Z;  // offset: 0x8
            f32 W;  // offset: 0xc
        };
    }  // namespace Math
}  // namespace nPhysics

inline nPhysics::Math::Quaternion::Quaternion() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtMath.h"
#include "nPhysicsMathVector3.h"

#include <math.h>
#include <xmmintrin.h>
inline nPhysics::Math::Quaternion::Quaternion(const f32 x, const f32 y, const f32 z, const f32 w) {
    // unproven
    X = x;
    Y = y;
    Z = z;
    W = w;
}

inline nPhysics::Math::Quaternion::Quaternion(const f32* value) {
    load(value);
}

inline nPhysics::Math::Quaternion::Quaternion(const MtQuaternion& value) {
    // unproven
    load(value);
}

inline nPhysics::Math::Quaternion nPhysics::Math::Quaternion::conjugate() const {
    return nPhysics::Math::Quaternion(-X, -Y, -Z, W);
}

inline f32 nPhysics::Math::Quaternion::dot(const nPhysics::Math::Quaternion& value) const {
    // unproven
    return X * value.X + (Y * value.Y + (Z * value.Z + W * value.W));
}

inline f32 nPhysics::Math::Quaternion::getW() const {
    // unproven
    return W;
}

inline f32 nPhysics::Math::Quaternion::getX() const {
    // unproven
    return X;
}

inline f32 nPhysics::Math::Quaternion::getY() const {
    // unproven
    return Y;
}

inline f32 nPhysics::Math::Quaternion::getZ() const {
    // unproven
    return Z;
}

inline void nPhysics::Math::Quaternion::load(const f32* value) {
    // unproven
    X = value[0];
    Y = value[1];
    Z = value[2];
    W = value[3];
}

inline void nPhysics::Math::Quaternion::load(const MtQuaternion& value) {
    // unproven
    X = value.x;
    Y = value.y;
    Z = value.z;
    W = value.w;
}

inline void nPhysics::Math::Quaternion::load(const nPhysics::Math::Quaternion& value) {
    // unproven
    X = value.X;
    Y = value.Y;
    Z = value.Z;
    W = value.W;
}

inline nPhysics::Math::Quaternion nPhysics::Math::Quaternion::multiply(const nPhysics::Math::Vector3& value) {
    // unproven
    const f32 t0 = value.getX();
    const f32 t1 = value.getY();
    const f32 t2 = value.getZ();
    // workaround
    nPhysics::Math::Quaternion t3;
    _mm_storeu_ps(&t3.X, _mm_loadu_ps(&X));
    return nPhysics::Math::Quaternion(
        t0 * t3.W + (t1 * t3.Z - (t2 * t3.Y - t3.X)),
        -(t0 * t3.Z - (t1 * t3.W + (t3.Y + t2 * t3.X))),
        t0 * t3.Y - (t1 * t3.X - (t3.Z + t2 * t3.W)),
        -(t0 * t3.X + (t1 * t3.Y + (t2 * t3.Z - t3.W))));
}

inline nPhysics::Math::Quaternion nPhysics::Math::Quaternion::normalize() const {
    // unproven
    const f32 t0 = 1.0f / sqrtf(dot(*this));
    return nPhysics::Math::Quaternion(X * t0, Y * t0, Z * t0, W * t0);
}

inline nPhysics::Math::Quaternion::operator MtQuaternion() const {
    // unproven
    MtQuaternion output;
    output.x = X;
    output.y = Y;
    output.z = Z;
    output.w = W;
    return output;
}

inline void nPhysics::Math::Quaternion::operator=(const MtQuaternion& value) {
    // unproven
    load(value);
}

inline void nPhysics::Math::Quaternion::operator=(const nPhysics::Math::Quaternion& value) {
    // unproven
    load(value);
}

inline nPhysics::Math::Quaternion::~Quaternion() {
    // unproven
}
