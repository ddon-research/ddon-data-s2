// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "uRigidBody.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "cResource.h"
#include "cSoundPhysicsRigidBody.h"
#include "nPhysicsInertiaTensor.h"
#include "nPhysicsMass.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#include "rRigidBody.h"
#include "rSoundPhysicsList.h"
#include "rSoundPhysicsRigidBody.h"
#include "sMain.h"
#include "uBaseModel.h"
#include "uModel.h"
#include "uPhysics.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cuSoundPhysicsRigidBody::~cuSoundPhysicsRigidBody() {
}

__attribute__((weak)) bool uRigidBody::createRigidBody(const u32 level) {
    DDON_STUB("uRigidBody::createRigidBody")
    return {};
}

const MtDTI& uRigidBody::getDTI() const {
    return uRigidBody::DTI;
}

uRigidBody::uRigidBody() {
    DDON_STUB("uRigidBody::uRigidBody")
    /* stub */
}

uRigidBody::~uRigidBody() {
    clearRigidBodyResource();
    mModelUnit = nullptr;
    mBaseModelUnit = nullptr;
}

__attribute__((weak)) void uRigidBody::setup() {
}

__attribute__((weak)) void uRigidBody::move() {
    DDON_STUB("uRigidBody::move")
    /* stub */
}

__attribute__((weak)) void uRigidBody::sync() {
}

__attribute__((weak)) void uRigidBody::moveAfter() {
    DDON_STUB("uRigidBody::moveAfter")
    /* stub */
}

void uRigidBody::kill() {
    // Approximate from the ELF
    (nPhysics::System::mInstance)->nPhysics::System::removeStepEndCallback(static_cast<MtObject*>(this), static_cast<MT_MFUNC>(&::uRigidBody::processSoundCallback));
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uRigidBody::setModelUnit(uBaseModel* model) {
    // Approximate from the ELF
    if (model != nullptr) {
        mBaseModelUnit = model;
        const MtDTI& t0 = model->getDTI();
        MT_CTSTR v0_1 = uModel::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                mModelUnit = static_cast<uModel*>(model);
                return;
            }
        }
        mModelUnit = nullptr;
    } else {
        mModelUnit = nullptr;
        mBaseModelUnit = nullptr;
    }
}

__attribute__((weak)) bool uRigidBody::setRigidBodyResource(rRigidBody* resource, const f32 scale) {
    DDON_STUB("uRigidBody::setRigidBodyResource")
    return {};
}

__attribute__((weak)) void uRigidBody::clearRigidBodyResource() {
    DDON_STUB("uRigidBody::clearRigidBodyResource")
    /* stub */
}

__attribute__((weak)) void uRigidBody::update_rigid_body_posture(MtVector3* linear_velocity, MtVector3* angular_velocity, bool is_update_world_matrix) {
    DDON_STUB("uRigidBody::update_rigid_body_posture")
    /* stub */
}

__attribute__((weak)) void uRigidBody::relocateToMotion() {
    DDON_STUB("uRigidBody::relocateToMotion")
    /* stub */
}

void uRigidBody::setBlendRate(const f32 blend_rate) {
    mBlendRate = blend_rate;
}

void uRigidBody::setPosture(const MtVector3& position, const MtQuaternion& rotation) {
    // Approximate from the ELF
    uBaseModel* t0 = mBaseModelUnit;
    t0->mPos.x = position.x;
    t0->mPos.y = position.y;
    t0->mPos.z = position.z;
    t0->mPos.pad_ = 0.0f;
    t0->mQuat.x = rotation.x;
    t0->mQuat.y = rotation.y;
    t0->mQuat.z = rotation.z;
    t0->mQuat.w = rotation.w;
    if (mRigidBodyResource == nullptr) {
        return;
    }
    t0->updateLocalMatrix();
    mBaseModelUnit->updateWorldMatrix();
    relocateToMotion();
}

void uRigidBody::setLinearVelocity(const MtVector3& velocity) {
    // Approximate from the ELF
    if (mRigidBodyResource != nullptr) {
        rRigidBody* v0_0 = mRigidBodyResource;
        unsigned int i0_3 = 0;
        rRigidBody* v1_0;
        for (;;) {
            if (v0_0 != nullptr) {
                if (i0_3 >= ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_0) + 120)) >> 8)) {
                    break;
                } else {
                    if (mRigidBody[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        mRigidBody[i0_3]->nPhysics::RigidBody::setLinearVelocity(velocity);
                        v1_0 = mRigidBodyResource;
                    }
                }
            } else {
                break;
            }
            v0_0 = v1_0;
            i0_3 += 1u;
        }
    }
}

u32 uRigidBody::getNumRigidBody() const {
    // Approximate from the ELF
    if (mRigidBodyResource != nullptr) {
        return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mRigidBodyResource) + 120)) >> 8;
    } else {
        return 0;
    }
}

nPhysics::RigidBody* uRigidBody::getRigidBody(const u32 index) {
    return mRigidBody[index];
}

__attribute__((weak)) void uRigidBody::setRigidBodySoundResource(rSoundPhysicsList* resource, void* callback_function, void* callback_argument) {
    DDON_STUB("uRigidBody::setRigidBodySoundResource")
    /* stub */
}

__attribute__((weak)) void uRigidBody::processSoundCallback() {
    DDON_STUB("uRigidBody::processSoundCallback")
    /* stub */
}

void uRigidBody::requestSound(s32 self_material_no, s32 target_material_no, const u32 contact_keep_count, f32 normal_force, f32 slide_speed, f32 roll_speed, uCoord* coord, s32 joint_no, u32 id) {
    // Approximate from the ELF
    s32 index = mRigidBodySoundResource->getIndex(self_material_no);
    if (index == -1) {
        return;
    }
    if (contact_keep_count == 1) {
        mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::PHYSICS, static_cast<signed char>(target_material_no), normal_force, coord, joint_no, id);
        mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::SLIDE, static_cast<signed char>(target_material_no), slide_speed, coord, joint_no, id);
        mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::ROLL, static_cast<signed char>(target_material_no), roll_speed, coord, joint_no, id);
    } else {
        rSoundPhysicsRigidBody* resource = mRigidBodySoundResource->getResource(static_cast<const u32>(index));
        if (resource->mEnableRequestDuringContact[4]) {
            mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::PHYSICS, static_cast<signed char>(target_material_no), normal_force, coord, joint_no, id);
        }
        if (resource->mEnableRequestDuringContact[2]) {
            mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::SLIDE, static_cast<signed char>(target_material_no), slide_speed, coord, joint_no, id);
        }
        if (resource->mEnableRequestDuringContact[3]) {
            mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::ROLL, static_cast<signed char>(target_material_no), roll_speed, coord, joint_no, id);
        }
    }
}

__attribute__((weak)) void uRigidBody::clearRigidBodySoundResource() {
    DDON_STUB("uRigidBody::clearRigidBodySoundResource")
    /* stub */
}

inline uRigidBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRigidBody::MyDTI uRigidBody::DTI("uRigidBody", &::uPhysics::DTI, 464ul, 0u, 0u);

__attribute__((weak)) MtObject* uRigidBody::MyDTI::newInstance() const {
    DDON_STUB("uRigidBody::MyDTI::newInstance")
    return nullptr;
}

