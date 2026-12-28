// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsConstraintSolver.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "nPhysicsConstant.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsSPU.h"
#include "nPhysicsStruct.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static f32 SLIP_DEAD_ZONE = 0x1p+0f;

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeContactDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeContactDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeContactDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeContactDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeContactFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeContactFixedAndDynamic")
    /* stub */
}

void nPhysics::ConstraintSolver::InitializeContactFixedAndFixed(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeContactElasticDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeContactElasticDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeContactElasticDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeContactElasticDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeContactElasticFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA* rigid_body2, nPhysics::DELTA_VELOCITY* delta_velocity1, nPhysics::DELTA_VELOCITY* delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeContactElasticFixedAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveContactDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveContactDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveContactDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveContactDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveContactFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveContactFixedAndDynamic")
    /* stub */
}

void nPhysics::ConstraintSolver::SolveContactFixedAndFixed(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveContactElasticDynamicAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveContactElasticDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveContactElasticDynamicAndFixed(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveContactElasticDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveContactElasticFixedAndDynamic(nPhysics::CONTACT_PAIR& contact_pair, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveContactElasticFixedAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeLinearConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeLinearConstraintDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeLinearConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeLinearConstraintDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeLinearConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeLinearConstraintFixedAndDynamic")
    /* stub */
}

void nPhysics::ConstraintSolver::InitializeConstraintFixedAndFixed(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeAngularConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeAngularConstraintDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeAngularConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeAngularConstraintDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::InitializeAngularConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1, const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::InitializeAngularConstraintFixedAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveLinearConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveLinearConstraintDynamicAndDynamic")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveLinearConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveLinearConstraintDynamicAndFixed")
    /* stub */
}

__attribute__((weak)) void nPhysics::ConstraintSolver::SolveLinearConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    DDON_STUB("nPhysics::ConstraintSolver::SolveLinearConstraintFixedAndDynamic")
    /* stub */
}

void nPhysics::ConstraintSolver::SolveConstraintFixedAndFixed(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
}

void nPhysics::ConstraintSolver::SolveAngularConstraintDynamicAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    nPhysics::Math::Vector3 delta_angular_velocity1 = delta_velocity1.Angular;
    nPhysics::Math::Vector3 delta_angular_velocity2 = delta_velocity2.Angular;
    const nPhysics::Math::Matrix3& inverse_inertia_tensor1 = constraint.InverseInertiaTensor1;
    const nPhysics::Math::Matrix3& inverse_inertia_tensor2 = constraint.InverseInertiaTensor2;
    for (u32 i = 0; i < constraint.Header.NumConstraint; i++) {
        nPhysics::CONSTRAINT_CACHE2& constraint_cache = constraint.ConstraintCache[i];
        const nPhysics::Math::Vector3 axis = constraint_cache.Axis;
        const nPhysics::Math::Vector3 relative_velocity = delta_angular_velocity1 - delta_angular_velocity2;
        const f32 delta_impulse = CalculateConstraintSIMD(constraint_cache, relative_velocity, axis);
        const nPhysics::Math::Vector3 cross_axis_mass1(
            (axis.mF32[0] * inverse_inertia_tensor1[0].mF32[0] + axis.mF32[1] * inverse_inertia_tensor1[1].mF32[0]) + axis.mF32[2] * inverse_inertia_tensor1[2].mF32[0],
            (axis.mF32[0] * inverse_inertia_tensor1[0].mF32[1] + axis.mF32[1] * inverse_inertia_tensor1[1].mF32[1]) + axis.mF32[2] * inverse_inertia_tensor1[2].mF32[1],
            (axis.mF32[0] * inverse_inertia_tensor1[0].mF32[2] + axis.mF32[1] * inverse_inertia_tensor1[1].mF32[2]) + axis.mF32[2] * inverse_inertia_tensor1[2].mF32[2]);
        const nPhysics::Math::Vector3 cross_axis_mass2(
            (axis.mF32[0] * inverse_inertia_tensor2[0].mF32[0] + axis.mF32[1] * inverse_inertia_tensor2[1].mF32[0]) + axis.mF32[2] * inverse_inertia_tensor2[2].mF32[0],
            (axis.mF32[0] * inverse_inertia_tensor2[0].mF32[1] + axis.mF32[1] * inverse_inertia_tensor2[1].mF32[1]) + axis.mF32[2] * inverse_inertia_tensor2[2].mF32[1],
            (axis.mF32[0] * inverse_inertia_tensor2[0].mF32[2] + axis.mF32[1] * inverse_inertia_tensor2[1].mF32[2]) + axis.mF32[2] * inverse_inertia_tensor2[2].mF32[2]);
        delta_angular_velocity1 = nPhysics::Math::Vector3::MultiplyAdd(cross_axis_mass1, delta_impulse, delta_angular_velocity1);
        delta_angular_velocity2.multiply_subtract(cross_axis_mass2, delta_impulse);
    }
    delta_velocity1.Angular = delta_angular_velocity1;
    delta_velocity2.Angular = delta_angular_velocity2;
}

void nPhysics::ConstraintSolver::SolveAngularConstraintDynamicAndFixed(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    nPhysics::Math::Vector3 delta_angular_velocity1 = delta_velocity1.Angular;
    const nPhysics::Math::Matrix3& inverse_inertia_tensor1 = constraint.get_inverse_inertia_tensor1();
    for (u32 i = 0; i < constraint.get_num_constraint(); i++) {
        nPhysics::CONSTRAINT_CACHE2& constraint_cache = constraint.ConstraintCache[i];
        const nPhysics::Math::Vector3 axis = constraint_cache.Axis;
        const nPhysics::Math::Vector3 relative_velocity = delta_angular_velocity1;
        const f32 delta_impulse = CalculateConstraintSIMD(constraint_cache, relative_velocity, axis);
        struct Local {
            // workaround
            __attribute__((used)) static inline nPhysics::Math::Vector3 transformNormal(const nPhysics::Math::Vector3& self, const nPhysics::Math::Matrix3& value) {
                nPhysics::Math::Vector3 result;
                result.mF32[0] = self.mF32[0] * value[0].mF32[0] + self.mF32[1] * value[1].mF32[0];
                result.mF32[0] = self.mF32[2] * value[2].mF32[0] + result.mF32[0];
                result.mF32[1] = self.mF32[0] * value[0].mF32[1] + self.mF32[1] * value[1].mF32[1];
                result.mF32[1] = self.mF32[2] * value[2].mF32[1] + result.mF32[1];
                result.mF32[2] = self.mF32[0] * value[0].mF32[2] + self.mF32[1] * value[1].mF32[2];
                result.mF32[2] = self.mF32[2] * value[2].mF32[2] + result.mF32[2];
                return result;
            }
        };
        const nPhysics::Math::Vector3 cross_axis_mass1 = Local::transformNormal(axis, inverse_inertia_tensor1);
        delta_angular_velocity1.multiply_add(cross_axis_mass1, delta_impulse);
    }
    delta_velocity1.Angular = delta_angular_velocity1;
}

void nPhysics::ConstraintSolver::SolveAngularConstraintFixedAndDynamic(nPhysics::CONSTRAINT& constraint, nPhysics::DELTA_VELOCITY& delta_velocity1, nPhysics::DELTA_VELOCITY& delta_velocity2, const nPhysics::SOLVER_CONFIG& config) {
    nPhysics::Math::Vector3 delta_angular_velocity2 = delta_velocity2.Angular;
    const nPhysics::Math::Matrix3& inverse_inertia_tensor2 = constraint.get_inverse_inertia_tensor2();
    for (u32 i = 0; i < constraint.get_num_constraint(); i++) {
        nPhysics::CONSTRAINT_CACHE2& constraint_cache = constraint.ConstraintCache[i];
        const nPhysics::Math::Vector3 axis = constraint_cache.Axis;
        const nPhysics::Math::Vector3 relative_velocity = -delta_angular_velocity2;
        const f32 delta_impulse = CalculateConstraintSIMD(constraint_cache, relative_velocity, axis);
        struct Local {
            // workaround
            __attribute__((used)) static inline nPhysics::Math::Vector3 transformNormal(const nPhysics::Math::Vector3& self, const nPhysics::Math::Matrix3& value) {
                nPhysics::Math::Vector3 result;
                result.mF32[0] = self.mF32[0] * value[0].mF32[0] + self.mF32[1] * value[1].mF32[0];
                result.mF32[0] = self.mF32[2] * value[2].mF32[0] + result.mF32[0];
                result.mF32[1] = self.mF32[0] * value[0].mF32[1] + self.mF32[1] * value[1].mF32[1];
                result.mF32[1] = self.mF32[2] * value[2].mF32[1] + result.mF32[1];
                result.mF32[2] = self.mF32[0] * value[0].mF32[2] + self.mF32[1] * value[1].mF32[2];
                result.mF32[2] = self.mF32[2] * value[2].mF32[2] + result.mF32[2];
                return result;
            }
        };
        const nPhysics::Math::Vector3 cross_axis_mass2 = Local::transformNormal(axis, inverse_inertia_tensor2);
        delta_angular_velocity2.multiply_subtract(cross_axis_mass2, delta_impulse);
    }
    delta_velocity2.Angular = delta_angular_velocity2;
}

void nPhysics::ConstraintSolver::InitializeContact(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint) {
    const nPhysics::CURRENT_RIGID_BODY_DATA* __restrict rigid_body_data = solve_constraint.AddressCurrentRigidBodyData;
    nPhysics::CONTACT_PAIR* __restrict contact_pair = solve_constraint.AddressContactPair;
    nPhysics::DELTA_VELOCITY* __restrict delta_velocity = solve_constraint.AddressDeltaVelocity;
    if (num_id == 0) {
        return;
    }
    const u32 loop_count = num_id - 1;
    for (u32 i = 0; i < loop_count; i++) {
        const nPhysics::ORDERED_ID& current_id = id[i];
        nPhysics::CONTACT_PAIR& current_contact_pair = contact_pair[current_id.ID];
        const u32 current_rigid_body_id1 = current_id.RigidBodyID1;
        const u32 current_rigid_body_id2 = current_id.RigidBodyID2;
        const nPhysics::CURRENT_RIGID_BODY_DATA* current_rigid_body1 = &rigid_body_data[current_rigid_body_id1];
        const nPhysics::CURRENT_RIGID_BODY_DATA* current_rigid_body2 = &rigid_body_data[current_rigid_body_id2];
        current_contact_pair.set_function_id(((current_rigid_body1->get_status() | current_rigid_body2->get_status()) & nPhysics::RIGID_BODY_STATUS::STATE_ELASTIC) |
            (current_rigid_body1->is_static() << 1) | current_rigid_body2->is_static());
        InitializeContactTable[current_contact_pair.get_function_id()](current_contact_pair, current_rigid_body1, current_rigid_body2,
            &delta_velocity[current_rigid_body_id1], &delta_velocity[current_rigid_body_id2], solve_constraint.SolverConfig);
    }
    const nPhysics::ORDERED_ID& current_id = id[loop_count];
    nPhysics::CONTACT_PAIR& current_contact_pair = contact_pair[current_id.ID];
    const u32 current_rigid_body_id1 = current_id.RigidBodyID1;
    const u32 current_rigid_body_id2 = current_id.RigidBodyID2;
    const nPhysics::CURRENT_RIGID_BODY_DATA* current_rigid_body1 = &rigid_body_data[current_rigid_body_id1];
    const nPhysics::CURRENT_RIGID_BODY_DATA* current_rigid_body2 = &rigid_body_data[current_rigid_body_id2];
    current_contact_pair.set_function_id(((current_rigid_body1->get_status() | current_rigid_body2->get_status()) & nPhysics::RIGID_BODY_STATUS::STATE_ELASTIC) |
        (current_rigid_body1->is_static() << 1) | current_rigid_body2->is_static());
    InitializeContactTable[current_contact_pair.get_function_id()](current_contact_pair, current_rigid_body1, current_rigid_body2,
        &delta_velocity[current_rigid_body_id1], &delta_velocity[current_rigid_body_id2], solve_constraint.SolverConfig);
}

void nPhysics::ConstraintSolver::SolveContact(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint) {
    nPhysics::CONTACT_PAIR* __restrict contact_pair = solve_constraint.AddressContactPair;
    nPhysics::DELTA_VELOCITY* __restrict delta_velocity = solve_constraint.AddressDeltaVelocity;
    if (num_id == 0) {
        return;
    }
    const u32 loop_count = num_id - 1;
    for (u32 i = 0; i < loop_count; i++) {
        const nPhysics::ORDERED_ID& current_id = id[i];
        nPhysics::CONTACT_PAIR& current_contact_pair = contact_pair[current_id.ID];
        const u32 current_rigid_body_id1 = current_id.RigidBodyID1;
        const u32 current_rigid_body_id2 = current_id.RigidBodyID2;
        nPhysics::DELTA_VELOCITY& current_delta_velocity1 = delta_velocity[current_rigid_body_id1];
        nPhysics::DELTA_VELOCITY& current_delta_velocity2 = delta_velocity[current_rigid_body_id2];
        SolveContactTable[current_contact_pair.get_function_id()](current_contact_pair, current_delta_velocity1, current_delta_velocity2,
            solve_constraint.SolverConfig);
    }
    const nPhysics::ORDERED_ID& current_id = id[loop_count];
    nPhysics::CONTACT_PAIR& current_contact_pair = contact_pair[current_id.ID];
    const u32 current_rigid_body_id1 = current_id.RigidBodyID1;
    const u32 current_rigid_body_id2 = current_id.RigidBodyID2;
    nPhysics::DELTA_VELOCITY& current_delta_velocity1 = delta_velocity[current_rigid_body_id1];
    nPhysics::DELTA_VELOCITY& current_delta_velocity2 = delta_velocity[current_rigid_body_id2];
    SolveContactTable[current_contact_pair.get_function_id()](current_contact_pair, current_delta_velocity1, current_delta_velocity2,
        solve_constraint.SolverConfig);
}

void nPhysics::ConstraintSolver::InitializeConstraint(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint) {
    const nPhysics::CURRENT_RIGID_BODY_DATA* __restrict rigid_body_data = solve_constraint.AddressCurrentRigidBodyData;
    nPhysics::CONSTRAINT* __restrict constraint = solve_constraint.AddressConstraint;
    nPhysics::DELTA_VELOCITY* __restrict delta_velocity = solve_constraint.AddressDeltaVelocity;
    for (u32 i = 0; i < num_id; i++) {
        const u32 constraint_id = id[i].ID;
        nPhysics::CONSTRAINT& current_constraint = constraint[constraint_id];
        const u32 rigid_body_id1 = id[i].RigidBodyID1;
        const u32 rigid_body_id2 = id[i].RigidBodyID2;
        const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body1 = rigid_body_data[rigid_body_id1];
        const nPhysics::CURRENT_RIGID_BODY_DATA& rigid_body2 = rigid_body_data[rigid_body_id2];
        nPhysics::DELTA_VELOCITY& delta_velocity1 = delta_velocity[rigid_body_id1];
        nPhysics::DELTA_VELOCITY& delta_velocity2 = delta_velocity[rigid_body_id2];
        current_constraint.Header.FunctionID = (current_constraint.Header.Type << 2) |
        (rigid_body1.is_static() << 1) |
        rigid_body2.is_static();
        InitializeConstraintTable[current_constraint.Header.FunctionID](current_constraint, rigid_body1, rigid_body2, delta_velocity1, delta_velocity2, solve_constraint.SolverConfig);
    }
}

void nPhysics::ConstraintSolver::SolveConstraint(const nPhysics::ORDERED_ID* id, const u32 num_id, const nPhysics::IoSPU::SOLVE_CONSTRAINT& solve_constraint) {
    nPhysics::DELTA_VELOCITY* __restrict delta_velocity = solve_constraint.AddressDeltaVelocity;
    nPhysics::CONSTRAINT* __restrict constraint = solve_constraint.AddressConstraint;
    for (u32 i = 0; i < num_id; i++) {
        const u32 constraint_id = id[i].ID;
        nPhysics::CONSTRAINT& current_constraint = constraint[constraint_id];
        const u32 rigid_body_id1 = id[i].RigidBodyID1;
        const u32 rigid_body_id2 = id[i].RigidBodyID2;
        nPhysics::DELTA_VELOCITY& delta_velocity1 = delta_velocity[rigid_body_id1];
        nPhysics::DELTA_VELOCITY& delta_velocity2 = delta_velocity[rigid_body_id2];
        SolveConstraintTable[current_constraint.Header.FunctionID](current_constraint, delta_velocity1, delta_velocity2, solve_constraint.SolverConfig);
    }
}

