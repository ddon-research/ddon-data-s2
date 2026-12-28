#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct MtFloat3A;
struct MtFloat4A;
class MtVector3;
class MtVector4;
namespace nPhysics { class CONTACT_PAIR; }
namespace nPhysics { struct ConstraintSolver; }
namespace nPhysics { namespace Math { class Matrix; } }
namespace nPhysics { namespace Math { class Matrix3; } }
namespace nPhysics { namespace Math { class Quaternion; } }
namespace nPhysics { namespace Math { class Vector4; } }
namespace nPhysics { class SHAPE; }

// Declarations
namespace nPhysics { namespace Math { class Vector3; } }

// Type aliases from DWARF
using f32 = float;
using s16 = short;
using s32 = int;
using u16 = unsigned short;
using u32 = unsigned int;

namespace nPhysics {
    namespace Math {
        class alignas(16) Vector3
        {
            friend class nPhysics::CONTACT_PAIR;
            friend struct nPhysics::ConstraintSolver;
            friend class nPhysics::SHAPE;
        public:
            Vector3();
            Vector3(const f32 x, const f32 y, const f32 z);
            Vector3(const f32* value);
            Vector3(const f32 value);
            Vector3(const u32 value);
            Vector3(const MtVector3& value);
            Vector3(const MtFloat3A& value);
            Vector3(const nPhysics::Math::Vector4& value);
            void load(const f32* value);
            void load(const f32 value);
            void load(const u32 value);
            void load(const MtVector3& value);
            void load(const MtVector4& value);
            void load(const MtFloat3A& value);
            void load(const nPhysics::Math::Vector3& value);
            void load(const nPhysics::Math::Vector4& value);
            void store(MtFloat3A& output) const;
            void store(MtFloat4A& output) const;
            void store(MtVector3& output) const;
            void store(f32* output) const;
            f32 getX() const;
            f32 getY() const;
            f32 getZ() const;
            f32 getW() const;
            u32 getXu() const;
            u32 getYu() const;
            u32 getZu() const;
            u32 getWu() const;
            s32 getXs() const;
            s32 getYs() const;
            s32 getZs() const;
            s32 getWs() const;
            void setX(const f32 value);
            void setY(const f32 value);
            void setZ(const f32 value);
            void setW(const f32 value);
            void setXu(const u32 value);
            void setYu(const u32 value);
            void setZu(const u32);
            void setWu(const u32 value);
            void setXs(const s32);
            void setYs(const s32);
            void setZs(const s32);
            void setWs(const s32 value);
            void setX(const nPhysics::Math::Vector3&);
            void setY(const nPhysics::Math::Vector3&);
            void setZ(const nPhysics::Math::Vector3&);
            void setW(const nPhysics::Math::Vector3& value);
            void clear();
            operator MtVector3() const;
            nPhysics::Math::Vector3 operator-() const;
            void operator=(const f32* value);
            void operator=(const nPhysics::Math::Vector3& value);
            void operator=(const nPhysics::Math::Vector4& value);
            void operator=(const MtVector3& value);
            void operator=(const MtVector4& value);
            void operator=(const MtFloat3A& value);
            void operator+=(const nPhysics::Math::Vector3& value);
            void operator-=(const nPhysics::Math::Vector3& value);
            void operator*=(const nPhysics::Math::Vector3& value);
            void operator*=(const f32 value);
            void operator&=(const nPhysics::Math::Vector3&);
            void operator|=(const nPhysics::Math::Vector3& value);
            void operator^=(const nPhysics::Math::Vector3&);
            nPhysics::Math::Vector3 operator+(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 operator-(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 operator*(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 operator*(const f32 value) const;
            nPhysics::Math::Vector3 operator*(const nPhysics::Math::Quaternion&) const;
            nPhysics::Math::Vector3 operator&(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 operator|(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 operator^(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 operator>(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 operator<(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 operator>=(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 operator<=(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 operator==(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 operator!=(const nPhysics::Math::Vector3&) const;
            void multiply_add(const nPhysics::Math::Vector3& value1, const f32 value2);
            void multiply_subtract(const nPhysics::Math::Vector3& value1, const f32 value2);
            static nPhysics::Math::Vector3 Multiply(const nPhysics::Math::Vector3&, const nPhysics::Math::Vector3&);
            static nPhysics::Math::Vector3 MultiplyAdd(const nPhysics::Math::Vector3& value1, const f32 value2, const nPhysics::Math::Vector3& value3);
            static nPhysics::Math::Vector3 MultiplySubtract(const nPhysics::Math::Vector3& value1, const f32 value2, const nPhysics::Math::Vector3& value3);
            static nPhysics::Math::Vector3 MultiplyAdd(const nPhysics::Math::Vector3& value1, const nPhysics::Math::Vector3& value2, const nPhysics::Math::Vector3& value3);
            static nPhysics::Math::Vector3 MultiplySubtract(const nPhysics::Math::Vector3& value1, const nPhysics::Math::Vector3& value2, const nPhysics::Math::Vector3& value3);
            static void Check(const nPhysics::Math::Vector3& value);
            void lerp(const nPhysics::Math::Vector3& start, const nPhysics::Math::Vector3& end, const f32 t);
            nPhysics::Math::Vector3 maximize(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 minimize(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 packToS16x8FromS32x4x2(const nPhysics::Math::Vector3&) const;
            nPhysics::Math::Vector3 convertU32() const;
            nPhysics::Math::Vector3 convertS32() const;
            nPhysics::Math::Vector3 convertF32() const;
            f32 dot(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 cross(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3 square_root() const;
            nPhysics::Math::Vector3 reciprocal_square_root() const;
            nPhysics::Math::Vector3 reciprocal_square_root_estimate() const;
            nPhysics::Math::Vector3 reciprocal() const;
            nPhysics::Math::Vector3 reciprocal_estimate() const;
            f32 length2() const;
            nPhysics::Math::Vector3 normalize() const;
            nPhysics::Math::Vector3 absolute() const;
            nPhysics::Math::Vector3 sin() const;
            nPhysics::Math::Vector3 sin_estimate() const;
            nPhysics::Math::Vector3 acos() const;
            nPhysics::Math::Vector3 acos_estimate() const;
            nPhysics::Math::Vector3 transformNormal(const nPhysics::Math::Matrix3& value) const;
            nPhysics::Math::Vector3 transformCoord(const nPhysics::Math::Matrix& value) const;
            bool isNull() const;
            template <unsigned int INDEX> s32 getS32() const;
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

inline nPhysics::Math::Vector3::Vector3() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtMath.h"
#include "nPhysicsMathVector4.h"

#include <math.h>
inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::MultiplyAdd(const nPhysics::Math::Vector3& value1, const f32 value2, const nPhysics::Math::Vector3& value3) {
    nPhysics::Math::Vector3 result;
    result.mF32[0] = value1.mF32[0] * value2 + value3.mF32[0];
    result.mF32[1] = value1.mF32[1] * value2 + value3.mF32[1];
    result.mF32[2] = value1.mF32[2] * value2 + value3.mF32[2];
    return result;
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::MultiplyAdd(const nPhysics::Math::Vector3& value1, const nPhysics::Math::Vector3& value2, const nPhysics::Math::Vector3& value3) {
    nPhysics::Math::Vector3 result;
    result.mF32[0] = value1.mF32[0] * value2.mF32[0] + value3.mF32[0];
    result.mF32[1] = value1.mF32[1] * value2.mF32[1] + value3.mF32[1];
    result.mF32[2] = value1.mF32[2] * value2.mF32[2] + value3.mF32[2];
    return result;
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::MultiplySubtract(const nPhysics::Math::Vector3& value1, const f32 value2, const nPhysics::Math::Vector3& value3) {
    nPhysics::Math::Vector3 result;
    result.mF32[0] = -(value1.mF32[0] * value2 - value3.mF32[0]);
    result.mF32[1] = -(value1.mF32[1] * value2 - value3.mF32[1]);
    result.mF32[2] = -(value1.mF32[2] * value2 - value3.mF32[2]);
    return result;
}

inline nPhysics::Math::Vector3::Vector3(const f32 x, const f32 y, const f32 z) {
    mF32[0] = x;
    mF32[1] = y;
    mF32[2] = z;
}

inline nPhysics::Math::Vector3::Vector3(const f32 value) {
    load(value);
}

inline nPhysics::Math::Vector3::Vector3(const MtVector3& value) {
    // unproven
    load(value);
}

inline nPhysics::Math::Vector3::Vector3(const MtFloat3A& value) {
    load(value);
}

inline nPhysics::Math::Vector3::Vector3(const nPhysics::Math::Vector4& value) {
    mF32[0] = value.getX();
    mF32[1] = value.getY();
    mF32[2] = value.getZ();
}

inline void nPhysics::Math::Vector3::clear() {
    mF32[0] = 0.0f;
    mF32[1] = 0.0f;
    mF32[2] = 0.0f;
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::cross(const nPhysics::Math::Vector3& value) const {
    const nPhysics::Math::Vector3 right(value.mF32[1] * mF32[2], value.mF32[2] * mF32[0], value.mF32[0] * mF32[1]);
    return nPhysics::Math::Vector3(mF32[1] * value.mF32[2] - right.mF32[0], mF32[2] * value.mF32[0] - right.mF32[1], mF32[0] * value.mF32[1] - right.mF32[2]);
}

inline f32 nPhysics::Math::Vector3::dot(const nPhysics::Math::Vector3& value) const {
    return mF32[0] * value.mF32[0] + (mF32[1] * value.mF32[1] + mF32[2] * value.mF32[2]);
}

inline f32 nPhysics::Math::Vector3::getW() const {
    // unproven
    return mF32[3];
}

inline s32 nPhysics::Math::Vector3::getWs() const {
    // unproven
    return mS32[3];
}

inline u32 nPhysics::Math::Vector3::getWu() const {
    // unproven
    return mU32[3];
}

inline f32 nPhysics::Math::Vector3::getX() const {
    return mF32[0];
}

inline u32 nPhysics::Math::Vector3::getXu() const {
    // unproven
    return mU32[0];
}

inline f32 nPhysics::Math::Vector3::getY() const {
    return mF32[1];
}

inline u32 nPhysics::Math::Vector3::getYu() const {
    // unproven
    return mU32[1];
}

inline f32 nPhysics::Math::Vector3::getZ() const {
    return mF32[2];
}

inline f32 nPhysics::Math::Vector3::length2() const {
    return dot(*this);
}

inline void nPhysics::Math::Vector3::load(const f32 value) {
    // unproven
    mF32[0] = value;
    mF32[1] = value;
    mF32[2] = value;
}

inline void nPhysics::Math::Vector3::load(const MtVector3& value) {
    // unproven
    mF32[0] = value.x;
    mF32[1] = value.y;
    mF32[2] = value.z;
}

inline void nPhysics::Math::Vector3::load(const MtFloat3A& value) {
    // unproven
    mF32[0] = value.x;
    mF32[1] = value.y;
    mF32[2] = value.z;
}

inline void nPhysics::Math::Vector3::load(const nPhysics::Math::Vector3& value) {
    mF32[0] = value.mF32[0];
    mF32[1] = value.mF32[1];
    mF32[2] = value.mF32[2];
}

inline void nPhysics::Math::Vector3::load(const nPhysics::Math::Vector4& value) {
    // unproven
    mF32[0] = value.getX();
    mF32[1] = value.getY();
    mF32[2] = value.getZ();
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::maximize(const nPhysics::Math::Vector3& value) const {
    return nPhysics::Math::Vector3(mF32[0] > value.mF32[0] ? mF32[0] : value.mF32[0], mF32[1] > value.mF32[1] ? mF32[1] : value.mF32[1], mF32[2] > value.mF32[2] ? mF32[2] : value.mF32[2]);
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::minimize(const nPhysics::Math::Vector3& value) const {
    return nPhysics::Math::Vector3(mF32[0] < value.mF32[0] ? mF32[0] : value.mF32[0], mF32[1] < value.mF32[1] ? mF32[1] : value.mF32[1], mF32[2] < value.mF32[2] ? mF32[2] : value.mF32[2]);
}

inline void nPhysics::Math::Vector3::multiply_add(const nPhysics::Math::Vector3& value1, const f32 value2) {
    mF32[0] = value1.mF32[0] * value2 + mF32[0];
    mF32[1] = value1.mF32[1] * value2 + mF32[1];
    mF32[2] = value1.mF32[2] * value2 + mF32[2];
}

inline void nPhysics::Math::Vector3::multiply_subtract(const nPhysics::Math::Vector3& value1, const f32 value2) {
    mF32[0] = -(value1.mF32[0] * value2 - mF32[0]);
    mF32[1] = -(value1.mF32[1] * value2 - mF32[1]);
    mF32[2] = -(value1.mF32[2] * value2 - mF32[2]);
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::normalize() const {
    return *this * (1.0f / sqrtf(length2()));
}

inline nPhysics::Math::Vector3::operator MtVector3() const {
    // unproven
    MtVector3 output;
    output.x = mF32[0];
    output.y = mF32[1];
    output.z = mF32[2];
    return output;
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::operator*(const nPhysics::Math::Vector3& value) const {
    // unproven
    return nPhysics::Math::Vector3(mF32[0] * value.mF32[0], mF32[1] * value.mF32[1], mF32[2] * value.mF32[2]);
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::operator*(const f32 value) const {
    // unproven
    return nPhysics::Math::Vector3(mF32[0] * value, mF32[1] * value, mF32[2] * value);
}

inline void nPhysics::Math::Vector3::operator*=(const f32 value) {
    // unproven
    mF32[0] *= value;
    mF32[1] *= value;
    mF32[2] *= value;
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::operator+(const nPhysics::Math::Vector3& value) const {
    // unproven
    nPhysics::Math::Vector3 result = *this;
    result += value;
    return result;
}

inline void nPhysics::Math::Vector3::operator+=(const nPhysics::Math::Vector3& value) {
    // unproven
    mF32[0] += value.mF32[0];
    mF32[1] += value.mF32[1];
    mF32[2] += value.mF32[2];
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::operator-() const {
    // unproven
    return nPhysics::Math::Vector3(-mF32[0], -mF32[1], -mF32[2]);
}

inline nPhysics::Math::Vector3 nPhysics::Math::Vector3::operator-(const nPhysics::Math::Vector3& value) const {
    // unproven
    nPhysics::Math::Vector3 result = *this;
    result -= value;
    return result;
}

inline void nPhysics::Math::Vector3::operator-=(const nPhysics::Math::Vector3& value) {
    // unproven
    mF32[0] -= value.mF32[0];
    mF32[1] -= value.mF32[1];
    mF32[2] -= value.mF32[2];
}

inline void nPhysics::Math::Vector3::operator=(const nPhysics::Math::Vector3& value) {
    // unproven
    load(value);
}

inline void nPhysics::Math::Vector3::operator=(const nPhysics::Math::Vector4& value) {
    // unproven
    load(value);
}

inline void nPhysics::Math::Vector3::operator=(const MtVector3& value) {
    // unproven
    load(value);
}

inline void nPhysics::Math::Vector3::operator=(const MtVector4& value) {
    // unproven
    mF32[0] = value.x;
    mF32[1] = value.y;
    mF32[2] = value.z;
    mF32[3] = value.w;
}

inline void nPhysics::Math::Vector3::setW(const f32 value) {
    // unproven
    mF32[3] = value;
}

inline void nPhysics::Math::Vector3::setWu(const u32 value) {
    // unproven
    mU32[3] = value;
}

inline void nPhysics::Math::Vector3::setX(const f32 value) {
    // unproven
    mF32[0] = value;
}

inline void nPhysics::Math::Vector3::setXu(const u32 value) {
    // unproven
    mU32[0] = value;
}

inline void nPhysics::Math::Vector3::setY(const f32 value) {
    // unproven
    mF32[1] = value;
}

inline void nPhysics::Math::Vector3::setYu(const u32 value) {
    // unproven
    mU32[1] = value;
}

inline void nPhysics::Math::Vector3::setZ(const f32 value) {
    // unproven
    mF32[2] = value;
}

inline void nPhysics::Math::Vector3::store(MtFloat3A& output) const {
    output.x = mF32[0];
    output.y = mF32[1];
    output.z = mF32[2];
}

inline void nPhysics::Math::Vector3::store(MtFloat4A& output) const {
    output.x = mF32[0];
    output.y = mF32[1];
    output.z = mF32[2];
}
