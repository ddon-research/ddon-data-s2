#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "nPhysicsStruct.h"

// Forward declarations
class MtCapsule;
class MtLineSegment;
class MtSphere;
class MtTriangle;
class MtVector3;
namespace nPhysics { struct CONTACT_INFO; }
namespace nPhysics { namespace Math { class Vector3; } }
namespace nPhysics { class SHAPE; }

// Declarations
namespace nPhysics { class Collision; }

// Type aliases from DWARF
using s32 = int;
using u32 = unsigned int;

namespace nPhysics {
    class Collision
    {
    public:
        using INTERSECT_TRIANGLE_FUNCTION = bool(*)(const nPhysics::SHAPE&, const nPhysics::SHAPE&);
        using CLOSEST_FUNCTION = bool(*)(const nPhysics::SHAPE&, const nPhysics::SHAPE&, nPhysics::CONTACT_INFO&);
        using CONTACT_FUNCTION = bool(*)(const nPhysics::SHAPE&, const nPhysics::Math::Vector3&, const nPhysics::SHAPE&, const nPhysics::Math::Vector3&, nPhysics::CONTACT_INFO&);
    private:
        static bool ClosestSphereVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestSphereVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestSphereVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestSphereVsTriangle(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestCapsuleVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestCapsuleVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestCapsuleVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestCapsuleVsTriangle(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestOBBVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestOBBVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestLineSegmentVsSphere(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestLineSegmentVsCapsule(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestLineSegmentVsCylinder(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ClosestLineSegmentVsOBB(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
    public:
        Collision();
        ~Collision();
        static bool IntersectTriangle(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle);
        static bool Closest(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool Contact(const nPhysics::SHAPE& shape1, const nPhysics::Math::Vector3& velocity1, const nPhysics::SHAPE& shape2, const nPhysics::Math::Vector3& velocity2, nPhysics::CONTACT_INFO& contact_info);
        static bool IntersectTriangleXenoCollide(const nPhysics::SHAPE& shape, const nPhysics::SHAPE& triangle);
        static bool ClosestXenoCollide(const nPhysics::SHAPE& shape1, const nPhysics::SHAPE& shape2, nPhysics::CONTACT_INFO& contact_info);
        static bool ContactXenoCollide(const nPhysics::SHAPE& shape1, const nPhysics::Math::Vector3& velocity1, const nPhysics::SHAPE& shape2, const nPhysics::Math::Vector3& velocity2, nPhysics::CONTACT_INFO& contact_info);
        static bool Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtSphere& sphere, nPhysics::CONTACT_INFO& contact_info);
        static bool Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtCapsule& capsule, nPhysics::CONTACT_INFO& contact_info);
        static u32 Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtVector3& vertex, nPhysics::CONTACT_INFO& contact_info);
        static bool Closest(const MtTriangle& triangle, const MtVector3& normal, const u32 attribute, const MtLineSegment& segment, nPhysics::CONTACT_INFO& contact_info);
        static nPhysics::CUBE_MAP_ID LookUpCubeMap(const MtVector3& normal);
        static void MergeScrollContactInfo(nPhysics::CONTACT_INFO* output_contact_info, const nPhysics::CONTACT_INFO& input_contact_info, const s32 rigid_body_material_id, const s32 scroll_material_id);
    private:
        static INTERSECT_TRIANGLE_FUNCTION IntersectTriangleFunctionTable[7];
        static CLOSEST_FUNCTION ClosestFunctionTable[7][7];
        static CONTACT_FUNCTION ContactFunctionTable[7][7];
    };
}  // namespace nPhysics

inline nPhysics::Collision::Collision() {
}
