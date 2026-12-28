// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsMathVector3.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nPhysics { namespace Math { void create_tangent(const nPhysics::Math::Vector3& normal, nPhysics::Math::Vector3& tangent1, nPhysics::Math::Vector3& tangent2); } }

void nPhysics::Math::create_tangent(const nPhysics::Math::Vector3& normal, nPhysics::Math::Vector3& tangent1, nPhysics::Math::Vector3& tangent2) {
    nPhysics::Math::Vector3 result1;
    nPhysics::Math::Vector3 result2;
    if (fabsf(normal.getZ()) > 0.707106769f) {
        f32 work = normal.getZ() * normal.getZ() + static_cast<double>(normal.getY()) * normal.getY();
        f32 temp = 1.0f / sqrtf(work);
        result1.setX(0.0f);
        result1.setY(-(temp * normal.getZ()));
        result1.setZ(temp * normal.getY());
        result2.setX(work * temp);
        result2.setY(-(normal.getX() * result1.getZ()));
        result2.setZ(normal.getX() * result1.getY());
    } else {
        f32 work = static_cast<double>(normal.getX()) * normal.getX() + normal.getY() * normal.getY();
        f32 temp = 1.0f / sqrtf(work);
        result1.setX(-(temp * normal.getY()));
        result1.setY(temp * normal.getX());
        result1.setZ(0.0f);
        result2.setX(-(normal.getZ() * result1.getY()));
        result2.setY(normal.getZ() * result1.getX());
        result2.setZ(work * temp);
    }
    tangent1 = result1;
    tangent2 = result2;
    tangent1 = tangent1.normalize();
    tangent2 = tangent2.normalize();
}

