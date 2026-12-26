// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsRigidBody.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive3D.h"
#include "nPhysicsBase.h"
#include "nPhysicsInertiaTensor.h"
#include "nPhysicsList.h"
#include "nPhysicsMass.h"
#include "nPhysicsShapes.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::RigidBody::INITIALIZER::INITIALIZER() {
    mMaxRadianPerStep = 2.96706f;
}

nPhysics::RigidBody::INITIALIZER::~INITIALIZER() {
}

void nPhysics::RigidBody::INITIALIZER::add_shape(const MtSphere& sphere, const f32 density, const s32 material_no, const u32 flag) {
    // workaround
    if (*reinterpret_cast<const u32*>(&mShapes) < 4) {
        f32 mass = nPhysics::Mass::calculate(sphere, density);
        if ((flag & 1) != 0) {
            mShapes.add(sphere, material_no);
        }
        if ((flag & 4) != 0) {
            mMass.add(mass);
        }
        if ((flag & 2) != 0) {
            mInertiaTensor.add(nPhysics::InertiaTensor::calculate(sphere, mass));
        }
    }
}

void nPhysics::RigidBody::INITIALIZER::add_shape(const MtCapsule& capsule, const f32 density, const s32 material_no, const u32 flag) {
    // workaround
    if (*reinterpret_cast<const u32*>(&mShapes) < 4) {
        f32 mass = nPhysics::Mass::calculate(capsule, density);
        if ((flag & 1) != 0) {
            mShapes.add(capsule, material_no);
        }
        if ((flag & 4) != 0) {
            mMass.add(mass);
        }
        if ((flag & 2) != 0) {
            mInertiaTensor.add(nPhysics::InertiaTensor::calculate(capsule, mass));
        }
    }
}

void nPhysics::RigidBody::INITIALIZER::add_shape(const MtCylinder& cylinder, const f32 density, const s32 material_no, const u32 flag) {
    // workaround
    if (*reinterpret_cast<const u32*>(&mShapes) < 4) {
        f32 mass = nPhysics::Mass::calculate(cylinder, density);
        if ((flag & 1) != 0) {
            mShapes.add(cylinder, material_no);
        }
        if ((flag & 4) != 0) {
            mMass.add(mass);
        }
        if ((flag & 2) != 0) {
            mInertiaTensor.add(nPhysics::InertiaTensor::calculate(cylinder, mass));
        }
    }
}

void nPhysics::RigidBody::INITIALIZER::add_shape(const MtOBB& obb, const f32 density, const s32 material_no, const u32 flag) {
    // workaround
    if (*reinterpret_cast<const u32*>(&mShapes) < 4) {
        f32 mass = nPhysics::Mass::calculate(obb, density);
        if ((flag & 1) != 0) {
            mShapes.add(obb, material_no);
        }
        if ((flag & 4) != 0) {
            mMass.add(mass);
        }
        if ((flag & 2) != 0) {
            mInertiaTensor.add(nPhysics::InertiaTensor::calculate(obb, mass));
        }
    }
}

