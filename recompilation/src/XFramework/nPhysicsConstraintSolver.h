#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct MtFloat2;
struct MtFloat4A;
class MtPropertyList;
namespace nPhysics { struct CONSTRAINT; }
namespace nPhysics { struct CONSTRAINT_CACHE; }
namespace nPhysics { struct CONSTRAINT_CACHE2; }
namespace nPhysics { struct CONTACT; }
namespace nPhysics { class CONTACT_PAIR; }
namespace nPhysics { struct CURRENT_RIGID_BODY_DATA; }
namespace nPhysics { struct DELTA_VELOCITY; }
namespace nPhysics { namespace IoSPU { struct SOLVE_CONSTRAINT; } }
namespace nPhysics { namespace Math { class Vector3; } }
namespace nPhysics { struct ORDERED_ID; }
namespace nPhysics { struct RIGID_BODY_DATA; }
namespace nPhysics { struct SOLVER_CONFIG; }

// Declarations
namespace nPhysics { struct ConstraintSolver; }

// Type aliases from DWARF
using f32 = float;
using u32 = unsigned int;

namespace nPhysics {
    struct ConstraintSolver
    {
    public:
        using INITIALIZE_CONTACT = void(*)(nPhysics::CONTACT_PAIR&, const nPhysics::CURRENT_RIGID_BODY_DATA*, const nPhysics::CURRENT_RIGID_BODY_DATA*, nPhysics::DELTA_VELOCITY*, nPhysics::DELTA_VELOCITY*, const nPhysics::SOLVER_CONFIG&);
        using SOLVE_CONTACT = void(*)(nPhysics::CONTACT_PAIR&, nPhysics::DELTA_VELOCITY&, nPhysics::DELTA_VELOCITY&, const nPhysics::SOLVER_CONFIG&);
        using INITIALIZE_CONSTRAINT = void(*)(nPhysics::CONSTRAINT&, const nPhysics::CURRENT_RIGID_BODY_DATA&, const nPhysics::CURRENT_RIGID_BODY_DATA&, nPhysics::DELTA_VELOCITY&, nPhysics::DELTA_VELOCITY&, const nPhysics::SOLVER_CONFIG&);
        using CALCULATE_AXIS_AND_ERROR = void(*)(nPhysics::CONSTRAINT&, const nPhysics::RIGID_BODY_DATA&, const nPhysics::RIGID_BODY_DATA&, MtFloat4A&, MtFloat4A&);
        using SOLVE_CONSTRAINT = void(*)(nPhysics::CONSTRAINT&, nPhysics::DELTA_VELOCITY&, nPhysics::DELTA_VELOCITY&, const nPhysics::SOLVER_CONFIG&);
    private:
        static void CreateProperty(MtPropertyList& s);
        static void InitializeContactDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContactDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContactFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContactFixedAndFixed(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContactElasticDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContactElasticDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContactElasticFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactFixedAndFixed(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactElasticDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactElasticDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveContactElasticFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeLinearConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeLinearConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeLinearConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeAngularConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeAngularConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeAngularConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeConstraintFixedAndFixed(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveLinearConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveLinearConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveLinearConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveAngularConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveAngularConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveAngularConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void SolveConstraintFixedAndFixed(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config);
        static void InitializeContact(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint);
        static void SolveContact(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint);
        static void InitializeConstraint(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint);
        static void SolveConstraint(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint);
        static f32 CalculateContactNormal(nPhysics::CONSTRAINT_CACHE& constraint_cache, const nPhysics::Math::Vector3& relative_velocity, const nPhysics::Math::Vector3& axis, f32& normal_impulse);
        static f32 CalculateContactFriction(nPhysics::CONSTRAINT_CACHE& constraint_cache, const nPhysics::Math::Vector3& relative_velocity, const nPhysics::Math::Vector3& axis, const f32 friction, u32& judge_friction_value);
        static f32 CalculateConstraintSIMD(nPhysics::CONSTRAINT_CACHE2& constraint_cache, const nPhysics::Math::Vector3& relative_velocity, const nPhysics::Math::Vector3& axis);
        static void CalculateContactElasticFriction(nPhysics::CONTACT& contact, const nPhysics::Math::Vector3& relative_velocity, const f32 friction, MtFloat2& result);
    private:
        static const INITIALIZE_CONTACT InitializeContactTable[];
        static const SOLVE_CONTACT SolveContactTable[];
        static const INITIALIZE_CONSTRAINT InitializeConstraintTable[];
        static const CALCULATE_AXIS_AND_ERROR CalculateAxisAndErrorTable[];
        static const SOLVE_CONSTRAINT SolveConstraintTable[];
    };
}  // namespace nPhysics

// Included after the classes: the generic bodies below need these complete.
#include "nPhysicsMathVector3.h"
#include "nPhysicsStruct.h"

inline f32 nPhysics::ConstraintSolver::CalculateConstraintSIMD(nPhysics::CONSTRAINT_CACHE2& constraint_cache, const nPhysics::Math::Vector3& relative_velocity, const nPhysics::Math::Vector3& axis) {
    const f32 accumulated_impulse = constraint_cache.Axis.getW();
    const f32 initial_value = constraint_cache.InitialValue;
    const f32 inverse_constant = constraint_cache.InverseConstant;
    const f32 minimum = constraint_cache.Minimum;
    const f32 maximum = constraint_cache.Maximum;
    const f32 relative_velocity_of_axis = relative_velocity.dot(axis);
    f32 delta_impulse = relative_velocity_of_axis * inverse_constant - initial_value;
    f32 new_impulse = accumulated_impulse - delta_impulse;
    if (new_impulse > maximum) {
        new_impulse = maximum;
    } else if (new_impulse < minimum) {
        new_impulse = minimum;
    }
    delta_impulse = new_impulse - accumulated_impulse;
    constraint_cache.Axis.setW(new_impulse);
    return delta_impulse;
}
