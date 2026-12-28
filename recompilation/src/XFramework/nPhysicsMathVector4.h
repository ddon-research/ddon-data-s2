#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct MtFloat3A;
struct MtFloat4A;
class MtVector3;
class MtVector4;
namespace nPhysics { namespace Constraint { class BallJoint; } }
namespace nPhysics { namespace Constraint { class Muscle; } }
namespace nPhysics { namespace Math { class Quaternion; } }
namespace nPhysics { namespace Math { class Vector3; } }
namespace nPhysics { class SHAPE; }

// Declarations
namespace nPhysics { namespace Math { class Vector4; } }

// Type aliases from DWARF
using f32 = float;
using s16 = short;
using s32 = int;
using u16 = unsigned short;
using u32 = unsigned int;

namespace nPhysics {
    namespace Math {
        class Vector4
        {
            friend class nPhysics::Constraint::BallJoint;
            friend class nPhysics::Constraint::Muscle;
            friend class nPhysics::SHAPE;
        public:
            Vector4();
            Vector4(const f32 x, const f32 y, const f32 z, const f32 w);
            Vector4(const u32, const u32, const u32, const u32);
            Vector4(const f32*);
            Vector4(const f32 value);
            Vector4(const MtVector4& value);
            Vector4(const MtFloat4A&);
            Vector4(const nPhysics::Math::Vector3& value);
            Vector4(const nPhysics::Math::Quaternion&);
            void load(const f32*);
            void load(const f32 value);
            void load(const MtVector3& value);
            void load(const MtVector4& value);
            void load(const MtFloat3A& value);
            void load(const MtFloat4A&);
            void load(const nPhysics::Math::Vector3& value);
            void load(const nPhysics::Math::Vector4& value);
            void load(const nPhysics::Math::Quaternion& value);
            void store(f32*) const;
            void store(MtFloat3A& output) const;
            void store(MtFloat4A&) const;
            void store(MtVector3& output) const;
            void store(MtVector4& output) const;
            f32 getX() const;
            f32 getY() const;
            f32 getZ() const;
            f32 getW() const;
            u32 getXu() const;
            u32 getYu() const;
            u32 getZu() const;
            u32 getWu() const;
            void setX(const f32 value);
            void setY(const f32 value);
            void setZ(const f32 value);
            void setW(const f32 value);
            void setXu(const u32 value);
            void setYu(const u32);
            void setZu(const u32);
            void setWu(const u32);
            void clear();
            operator MtVector4() const;
            nPhysics::Math::Vector4 operator-() const;
            nPhysics::Math::Vector4 maximize(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 minimize(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 packToU16x8FromU32x4x2(const nPhysics::Math::Vector4&) const;
            void operator=(const nPhysics::Math::Vector3& value);
            void operator=(const nPhysics::Math::Vector4& value);
            void operator=(const nPhysics::Math::Quaternion& value);
            void operator=(const MtVector4&);
            void operator=(const MtFloat4A&);
            void operator+=(const nPhysics::Math::Vector4& value);
            void operator-=(const nPhysics::Math::Vector4& value);
            void operator*=(const nPhysics::Math::Vector4& value);
            void operator&=(const nPhysics::Math::Vector4&);
            void operator|=(const nPhysics::Math::Vector4&);
            void operator^=(const nPhysics::Math::Vector4&);
            nPhysics::Math::Vector4 operator+(const nPhysics::Math::Vector4& value) const;
            nPhysics::Math::Vector4 operator-(const nPhysics::Math::Vector4& value) const;
            nPhysics::Math::Vector4 operator*(const nPhysics::Math::Vector4& value) const;
            nPhysics::Math::Vector4 operator&(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator|(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator^(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator>(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator<(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator>=(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator<=(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator==(const nPhysics::Math::Vector4&) const;
            nPhysics::Math::Vector4 operator!=(const nPhysics::Math::Vector4&) const;
            void add_int(const nPhysics::Math::Vector4&);
            void subtract_int(const nPhysics::Math::Vector4&);
            static nPhysics::Math::Vector4 MultiplyAdd(const nPhysics::Math::Vector4&, const nPhysics::Math::Vector4&, const nPhysics::Math::Vector4&);
            static nPhysics::Math::Vector4 MultiplySubtract(const nPhysics::Math::Vector4&, const nPhysics::Math::Vector4&, const nPhysics::Math::Vector4&);
            static void check(const nPhysics::Math::Vector3&);
            nPhysics::Math::Vector4 reciprocal() const;
            nPhysics::Math::Vector4 reciprocal_estimate() const;
            void greaterInt(const nPhysics::Math::Vector4&, const nPhysics::Math::Vector4&);
            void rotateLeft32();
            void rotateRight32();
            bool isNull() const;
            bool collideAABB(const nPhysics::Math::Vector4& value) const;
        private:
            union
            {
            public:
                f32 mF32[4];  // offset: 0x0
                u32 mU32[4];  // offset: 0x0
                s32 mS32[4];  // offset: 0x0
                u16 mU16[8];  // offset: 0x0
                s16 mS16[8];  // offset: 0x0
            };  // offset: 0x0
        };
    }  // namespace Math
}  // namespace nPhysics

inline nPhysics::Math::Vector4::Vector4() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtMath.h"
#include "nPhysicsMathVector3.h"

inline nPhysics::Math::Vector4::Vector4(const f32 x, const f32 y, const f32 z, const f32 w) {
    // unproven
    mF32[0] = x;
    mF32[1] = y;
    mF32[2] = z;
    mF32[3] = w;
}

inline nPhysics::Math::Vector4::Vector4(const MtVector4& value) {
    mF32[0] = value.x;
    mF32[1] = value.y;
    mF32[2] = value.z;
    mF32[3] = value.w;
}

inline void nPhysics::Math::Vector4::clear() {
    mF32[0] = 0.0f;
    mF32[1] = 0.0f;
    mF32[2] = 0.0f;
    mF32[3] = 0.0f;
}

inline f32 nPhysics::Math::Vector4::getW() const {
    return mF32[3];
}

inline f32 nPhysics::Math::Vector4::getX() const {
    return mF32[0];
}

inline f32 nPhysics::Math::Vector4::getY() const {
    return mF32[1];
}

inline f32 nPhysics::Math::Vector4::getZ() const {
    return mF32[2];
}

inline void nPhysics::Math::Vector4::load(const f32 value) {
    mF32[0] = value;
    mF32[1] = value;
    mF32[2] = value;
    mF32[3] = value;
}

inline void nPhysics::Math::Vector4::load(const MtVector3& value) {
    mF32[0] = value.x;
    mF32[1] = value.y;
    mF32[2] = value.z;
    mF32[3] = 0.0f;
}

inline void nPhysics::Math::Vector4::load(const MtFloat3A& value) {
    mF32[0] = value.x;
    mF32[1] = value.y;
    mF32[2] = value.z;
    mF32[3] = 0.0f;
}

inline void nPhysics::Math::Vector4::load(const nPhysics::Math::Vector3& value) {
    // unproven
    mF32[0] = value.getX();
    mF32[1] = value.getY();
    mF32[2] = value.getZ();
    mF32[3] = 0.0f;
}

inline void nPhysics::Math::Vector4::load(const nPhysics::Math::Vector4& value) {
    mF32[0] = value.mF32[0];
    mF32[1] = value.mF32[1];
    mF32[2] = value.mF32[2];
    mF32[3] = value.mF32[3];
}

inline nPhysics::Math::Vector4 nPhysics::Math::Vector4::operator+(const nPhysics::Math::Vector4& value) const {
    // unproven
    nPhysics::Math::Vector4 result = *this;
    result += value;
    return result;
}

inline void nPhysics::Math::Vector4::operator+=(const nPhysics::Math::Vector4& value) {
    // unproven
    mF32[0] += value.mF32[0];
    mF32[1] += value.mF32[1];
    mF32[2] += value.mF32[2];
    mF32[3] += value.mF32[3];
}

inline nPhysics::Math::Vector4 nPhysics::Math::Vector4::operator-(const nPhysics::Math::Vector4& value) const {
    // unproven
    nPhysics::Math::Vector4 result = *this;
    result -= value;
    return result;
}

inline void nPhysics::Math::Vector4::operator-=(const nPhysics::Math::Vector4& value) {
    // unproven
    mF32[0] -= value.mF32[0];
    mF32[1] -= value.mF32[1];
    mF32[2] -= value.mF32[2];
    mF32[3] -= value.mF32[3];
}

inline void nPhysics::Math::Vector4::operator=(const nPhysics::Math::Vector3& value) {
    // unproven
    load(value);
}

inline void nPhysics::Math::Vector4::operator=(const nPhysics::Math::Vector4& value) {
    // unproven
    load(value);
}

inline void nPhysics::Math::Vector4::setW(const f32 value) {
    mF32[3] = value;
}

inline void nPhysics::Math::Vector4::setX(const f32 value) {
    mF32[0] = value;
}

inline void nPhysics::Math::Vector4::setY(const f32 value) {
    mF32[1] = value;
}

inline void nPhysics::Math::Vector4::setZ(const f32 value) {
    mF32[2] = value;
}

inline void nPhysics::Math::Vector4::store(MtVector3& output) const {
    output.x = mF32[0];
    output.y = mF32[1];
    output.z = mF32[2];
}
