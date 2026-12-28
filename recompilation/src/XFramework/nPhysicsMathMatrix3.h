#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "nPhysicsMathVector3.h"

// Forward declarations
class MtMatrix;
namespace nPhysics { namespace Math { class Matrix; } }
namespace nPhysics { namespace Math { class Quaternion; } }
namespace nPhysics { namespace Math { class Vector3; } }

// Declarations
namespace nPhysics { namespace Math { class Matrix3; } }

// Type aliases from DWARF
using f32 = float;
using u32 = unsigned int;

namespace nPhysics {
    namespace Math {
        class Matrix3
        {
        public:
            Matrix3();
            Matrix3(const MtMatrix& value);
            Matrix3(const nPhysics::Math::Vector3& value);
            Matrix3(const nPhysics::Math::Vector3& value1, const nPhysics::Math::Vector3& value2, const nPhysics::Math::Vector3& value3);
            Matrix3(const nPhysics::Math::Matrix3& value);
            Matrix3(const nPhysics::Math::Matrix& value);
            Matrix3(const nPhysics::Math::Quaternion& value);
            ~Matrix3();
            void load(const MtMatrix& value);
            void load(const nPhysics::Math::Vector3& value);
            void load(const nPhysics::Math::Vector3& value1, const nPhysics::Math::Vector3& value2, const nPhysics::Math::Vector3& value3);
            void load(const nPhysics::Math::Matrix3& value);
            void load(const nPhysics::Math::Matrix& value);
            void load(const nPhysics::Math::Quaternion& value);
            void operator=(const nPhysics::Math::Quaternion&);
            void operator=(const nPhysics::Math::Matrix3& value);
            void operator+=(const nPhysics::Math::Matrix3& value);
            void operator*=(const f32 value);
            void operator*=(const nPhysics::Math::Vector3& value);
            nPhysics::Math::Matrix3 operator+(const nPhysics::Math::Matrix3& value) const;
            nPhysics::Math::Matrix3 operator*(const nPhysics::Math::Matrix3& value) const;
            nPhysics::Math::Matrix3 operator*(const f32) const;
            nPhysics::Math::Matrix3 operator*(const nPhysics::Math::Vector3& value) const;
            nPhysics::Math::Vector3& operator[](const u32 index);
            const nPhysics::Math::Vector3& operator[](const u32 index) const;
            void identity();
            void setRotation(const nPhysics::Math::Quaternion& rotation);
            nPhysics::Math::Matrix3 transpose() const;
            nPhysics::Math::Matrix3 orthogonalize() const;
            nPhysics::Math::Quaternion convert() const;
        private:
            nPhysics::Math::Vector3 mInstance[3];  // offset: 0x0
        };
    }  // namespace Math
}  // namespace nPhysics

inline nPhysics::Math::Matrix3::Matrix3() {
}

// Included after the classes: the generic bodies below need these complete.
#include "nPhysicsMathQuaternion.h"

inline nPhysics::Math::Matrix3::Matrix3(const MtMatrix& value) {
    // unproven
    mInstance[0] = nPhysics::Math::Vector3(MtVector3(&value.m[0].x));
    mInstance[1] = nPhysics::Math::Vector3(MtVector3(&value.m[1].x));
    mInstance[2] = nPhysics::Math::Vector3(MtVector3(&value.m[2].x));
}

inline nPhysics::Math::Matrix3::Matrix3(const nPhysics::Math::Quaternion& value) {
    load(value);
}

inline void nPhysics::Math::Matrix3::load(const nPhysics::Math::Quaternion& value) {
    // unproven
    const f32 x2 = value.getX() * 2.0f;
    const f32 y2 = value.getY() * 2.0f;
    const f32 z2 = value.getZ() * 2.0f;
    const f32 wx = x2 * value.getW();
    const f32 wy = y2 * value.getW();
    const f32 wz = z2 * value.getW();
    const f32 xx = value.getX() * x2;
    const f32 xy = value.getX() * y2;
    const f32 xz = value.getX() * z2;
    const f32 yy = value.getY() * y2;
    const f32 yz = value.getY() * z2;
    const f32 zz = value.getZ() * z2;
    mInstance[0].setX(1.0f - (yy + zz));
    mInstance[0].setY(xy + wz);
    mInstance[0].setZ(xz - wy);
    mInstance[1].setX(xy - wz);
    mInstance[1].setY(1.0f - (xx + zz));
    mInstance[1].setZ(yz + wx);
    mInstance[2].setX(xz + wy);
    mInstance[2].setY(yz - wx);
    mInstance[2].setZ(1.0f - (xx + yy));
}

inline nPhysics::Math::Matrix3 nPhysics::Math::Matrix3::operator*(const nPhysics::Math::Matrix3& value) const {
    // unproven
    nPhysics::Math::Matrix3 result;
    for (u32 i = 0; i < 3; ++i) {
        result.mInstance[i].setX(mInstance[i].getX() * value.mInstance[0].getX() + mInstance[i].getY() * value.mInstance[1].getX() + mInstance[i].getZ() * value.mInstance[2].getX());
        result.mInstance[i].setY(mInstance[i].getX() * value.mInstance[0].getY() + mInstance[i].getY() * value.mInstance[1].getY() + mInstance[i].getZ() * value.mInstance[2].getY());
        result.mInstance[i].setZ(mInstance[i].getX() * value.mInstance[0].getZ() + mInstance[i].getY() * value.mInstance[1].getZ() + mInstance[i].getZ() * value.mInstance[2].getZ());
    }
    return result;
}

inline void nPhysics::Math::Matrix3::operator=(const nPhysics::Math::Matrix3& value) {
    // unproven
    mInstance[0] = value.mInstance[0];
    mInstance[1] = value.mInstance[1];
    mInstance[2] = value.mInstance[2];
}

inline nPhysics::Math::Vector3& nPhysics::Math::Matrix3::operator[](const u32 index) {
    // unproven
    return mInstance[index];
}

inline const nPhysics::Math::Vector3& nPhysics::Math::Matrix3::operator[](const u32 index) const {
    // unproven
    return mInstance[index];
}

inline nPhysics::Math::Matrix3::~Matrix3() {
    // unproven
}
