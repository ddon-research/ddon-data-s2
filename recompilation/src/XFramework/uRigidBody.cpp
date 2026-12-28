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
#include "../generated/shared/nSound.constants.h"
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

using s32 = int;
namespace nPhysics { bool IsValidMaterialID(const s32); }

inline uRigidBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRigidBody::MyDTI uRigidBody::DTI("uRigidBody", &::uPhysics::DTI, 464ul, 0u, 0u);

MtObject* uRigidBody::MyDTI::newInstance() const {
    return new (16u) uRigidBody;
}

uRigidBody::uRigidBody() {
    mRigidBodyResource = nullptr;
    mModelUnit = nullptr;
    mBaseModelUnit = nullptr;
    mRigidBodySound = nullptr;
    mRigidBodySoundResource = nullptr;
    mCheckMaterialIDFunction = &::nPhysics::IsValidMaterialID;
    mBlendRate = 1.0f;
    mCurrentLevel = 0;
    mStatus = 0;
    mRigidBodyPostureArray[2] = nullptr;
    mRigidBodyPostureArray[1] = nullptr;
    mRigidBodyPostureArray[0] = nullptr;
    mRigidBodyPosture = nullptr;
    mRigidBodySleepMaterial = nullptr;
    mRigidBodyOffset = nullptr;
    mRigidBodyStatus = nullptr;
    mRigidBody = nullptr;
}

uRigidBody::~uRigidBody() {
    clearRigidBodyResource();
    mModelUnit = nullptr;
    mBaseModelUnit = nullptr;
}

u32 uRigidBody::getNumRigidBody() const {
    if (mRigidBodyResource != nullptr) {
        return mRigidBodyResource->mHeader.NumRigidBody;
    } else {
        return 0;
    }
}

nPhysics::RigidBody* uRigidBody::getRigidBody(const u32 index) {
    return mRigidBody[index];
}

__attribute__((weak)) bool uRigidBody::createRigidBody(const u32 level) {
    DDON_STUB("uRigidBody::createRigidBody")
    return {};
}

void uRigidBody::clearRigidBodyResource() {
    clearRigidBodySoundResource();
    MtAllocator* allocator = MtMemoryAllocator::getAllocator(uRigidBody::DTI);
    if (mRigidBodyResource != nullptr) {
        for (u32 i = 0; i < getNumRigidBody(); i++) {
            if (mRigidBody[i] != nullptr) {
                mRigidBody[i]->destroy();
            }
        }
        mBlendRate = 0.0f;
        mRigidBodyResource->release();
        mRigidBodyResource = nullptr;
    }
    if (mRigidBody != nullptr) {
        allocator->memFree(mRigidBody);
        mRigidBody = nullptr;
    }
    if (mRigidBodyStatus != nullptr) {
        allocator->memFree(mRigidBodyStatus);
        mRigidBodyStatus = nullptr;
    }
    if (mRigidBodyOffset != nullptr) {
        allocator->memFree(mRigidBodyOffset);
        mRigidBodyOffset = nullptr;
    }
    if (mRigidBodySleepMaterial != nullptr) {
        allocator->memFree(mRigidBodySleepMaterial);
        mRigidBodySleepMaterial = nullptr;
    }
    if (mRigidBodyPosture != nullptr) {
        allocator->memFree(mRigidBodyPosture);
        mRigidBodyPosture = mRigidBodyPostureArray[0] = mRigidBodyPostureArray[1] = mRigidBodyPostureArray[2] = nullptr;
    }
    mStatus &= ~(1 << STATE_ENABLE_PREVIOUS_RIGID_BODY_POSTURE);
}

void uRigidBody::setModelUnit(uBaseModel* model) {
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

bool uRigidBody::setRigidBodyResource(rRigidBody* resource, const f32 scale) {
    clearRigidBodyResource();
    if (mBaseModelUnit == nullptr || resource == nullptr) {
        return false;
    }
    if (resource->getNumRigidBody() == 0) {
        return false;
    }
    resource->addRef();
    mRigidBodyResource = resource;
    mCurrentLevel = 0;
    mScale = scale;
    if (scale != 1.0f) {
        mStatus |= (1u << STATE_ENABLE_SCALE);
        mBaseModelUnit->mScale = MtVector3(scale, scale, scale);
    } else {
        mBaseModelUnit->mScale = MtVector3(resource->mHeader.ModelScale.x, resource->mHeader.ModelScale.y, resource->mHeader.ModelScale.z);
    }
    MtAllocator* allocator = MtMemoryAllocator::getAllocator(uRigidBody::DTI);
    {
        const u32 size = (sizeof(nPhysics::RigidBody*) * (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u) + 15) & ~15;
        mRigidBody = static_cast<nPhysics::RigidBody**>(allocator->memAlloc(size, 16));
        if (mRigidBody == nullptr) {
            if (mRigidBodyResource != nullptr) {
                mRigidBodyResource->release();
                mRigidBodyResource = nullptr;
            }
            return false;
        }
        memset(mRigidBody, 0, size);
    }
    {
        const u32 size = (sizeof(u32) * (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u) + 15) & ~15;
        mRigidBodyStatus = static_cast<u32*>(allocator->memAlloc(size, 16));
        if (mRigidBodyStatus == nullptr) {
            allocator->memFree(mRigidBody);
            mRigidBody = nullptr;
            if (mRigidBodyResource != nullptr) {
                mRigidBodyResource->release();
                mRigidBodyResource = nullptr;
            }
            return false;
        }
        memset(mRigidBodyStatus, 0, size);
    }
    {
        const u32 size = (sizeof(MtVector3) * (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u) + 15) & ~15;
        mRigidBodyOffset = static_cast<MtVector3*>(allocator->memAlloc(size, 16));
        if (mRigidBodyOffset == nullptr) {
            allocator->memFree(mRigidBodyStatus);
            allocator->memFree(mRigidBody);
            mRigidBodyStatus = nullptr;
            mRigidBody = nullptr;
            if (mRigidBodyResource != nullptr) {
                mRigidBodyResource->release();
                mRigidBodyResource = nullptr;
            }
            return false;
        }
        memset(mRigidBodyOffset, 0, size);
    }
    {
        const u32 size = (sizeof(SLEEP_MATERIAL) * (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u) + 15) & ~15;
        mRigidBodySleepMaterial = static_cast<SLEEP_MATERIAL*>(allocator->memAlloc(size, 16));
        if (mRigidBodySleepMaterial == nullptr) {
            allocator->memFree(mRigidBodyOffset);
            allocator->memFree(mRigidBodyStatus);
            allocator->memFree(mRigidBody);
            mRigidBodyOffset = nullptr;
            mRigidBodyStatus = nullptr;
            mRigidBody = nullptr;
            if (mRigidBodyResource != nullptr) {
                mRigidBodyResource->release();
                mRigidBodyResource = nullptr;
            }
            return false;
        }
        memset(mRigidBodySleepMaterial, 0, size);
    }
    {
        const u32 size = (sizeof(RIGID_BODY_POSTURE) * (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u) * 3 + 15) & ~15;
        mRigidBodyPosture = static_cast<RIGID_BODY_POSTURE*>(allocator->memAlloc(size, 16));
        if (mRigidBodyPosture == nullptr) {
            allocator->memFree(mRigidBodySleepMaterial);
            allocator->memFree(mRigidBodyOffset);
            allocator->memFree(mRigidBodyStatus);
            allocator->memFree(mRigidBody);
            mRigidBodySleepMaterial = nullptr;
            mRigidBodyOffset = nullptr;
            mRigidBodyStatus = nullptr;
            mRigidBody = nullptr;
            if (mRigidBodyResource != nullptr) {
                mRigidBodyResource->release();
                mRigidBodyResource = nullptr;
            }
            return false;
        }
    }
    mRigidBodyPostureArray[0] = mRigidBodyPosture;
    mRigidBodyPostureArray[1] = mRigidBodyPosture + (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u);
    mRigidBodyPostureArray[2] = mRigidBodyPosture + (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u) * 2;
    if (!createRigidBody(mCurrentLevel)) {
        return false;
    }
    if ((mStatus & (1u << STATE_AUTO_SHOW_PART)) != 0) {
        mBaseModelUnit->setPartsDispAll(false);
        for (u32 i = 0; i < rRigidBody::MAX_PART; i++) {
            if ((mRigidBodyResource->mHeader.StartShowBit[i >> 5] & (1u << (i & 31))) != 0) {
                mBaseModelUnit->setPartsDisp(true, i);
            }
        }
    }
    return true;
}

void uRigidBody::clearRigidBodySoundResource() {
    nPhysics::System::getInstance()->removeStepEndCallback(this, static_cast<MT_MFUNC>(&uRigidBody::processSoundCallback));
    if (mRigidBodySound != nullptr) {
        delete[] mRigidBodySound;
        mRigidBodySound = nullptr;
    }
    if (mRigidBodySoundResource != nullptr) {
        mRigidBodySoundResource->release();
        mRigidBodySoundResource = nullptr;
    }
}

__attribute__((weak)) void uRigidBody::update_rigid_body_posture(MtVector3* linear_velocity, MtVector3* angular_velocity, bool is_update_world_matrix) {
    DDON_STUB("uRigidBody::update_rigid_body_posture")
    /* stub */
}

void uRigidBody::relocateToMotion() {
    mStatus &= ~(1 << STATE_ENABLE_PREVIOUS_RIGID_BODY_POSTURE);
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        if (mRigidBody[i] == nullptr) {
            continue;
        }
        const rRigidBody::RIGID_BODY& rigid_body = mRigidBodyResource->getRigidBody(i);
        MtMatrix world_matrix = mBaseModelUnit->getWorldMatrix(rigid_body.JointNo);
        nPhysics::Math::Matrix3 rotation_matrix;
        rotation_matrix[0] = world_matrix.m[0].normalize();
        rotation_matrix[1] = world_matrix.m[1].normalize();
        rotation_matrix[2] = world_matrix.m[2].normalize();
        mRigidBody[i]->setPosture(mRigidBodyOffset[i].transformCoord(world_matrix), rotation_matrix.convert().normalize(), MtVector3::Zero, MtVector3::Zero);
    }
}

void uRigidBody::setRigidBodySoundResource(rSoundPhysicsList* resource, void* callback_function, void* callback_argument) {
    if (resource != nullptr) {
        resource->addRef();
    }
    clearRigidBodySoundResource();
    mRigidBodySoundResource = resource;
    if (resource != nullptr) {
        resource->addRef();
        mRigidBodySound = new cuSoundPhysicsRigidBody[mRigidBodySoundResource->getNumMaterial()];
        for (u32 i = 0; i < mRigidBodySoundResource->getNumMaterial(); i++) {
            mRigidBodySound[i].setResource(mRigidBodySoundResource->getResource(i));
            mRigidBodySound[i].setRequestCallback(callback_function, callback_argument);
        }
        nPhysics::System::getInstance()->addStepEndCallback(this, static_cast<MT_MFUNC>(&uRigidBody::processSoundCallback));
        resource->release();
    }
}

void uRigidBody::processSoundCallback() {
    if (mRigidBodySoundResource == nullptr) {
        return;
    }
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        if (mRigidBody[i] == nullptr) {
            continue;
        }
        const rRigidBody::RIGID_BODY& rigid_body = mRigidBodyResource->mRigidBody[i];
        if (mRigidBodyStatus[i] & nPhysics::RIGID_BODY_STATUS::STATE_SLEEP) {
            if (!(mRigidBody[i]->mStatus->CurrentStatus & nPhysics::RIGID_BODY_STATUS::STATE_SLEEP)) {
                for (u32 j = 0; j < mRigidBodySleepMaterial[i].Num; j++) {
                    s32 index = mRigidBodySoundResource->getIndex(mRigidBodySleepMaterial[i].Material1[j]);
                    if (index != -1) {
                        mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::FIRST, mRigidBodySleepMaterial[i].Material2[j], 0.0f, mModelUnit, rigid_body.JointNo, reinterpret_cast<uintptr>(mRigidBody[i]));
                    }
                }
            }
        } else {
            const nPhysics::RigidBody* self_rigid_body = mRigidBody[i];
            const nPhysics::RIGID_BODY_LINK& rigid_body_link = nPhysics::System::getInstance()->getNextRigidBodyLink(self_rigid_body->mID);
            const u32 num_link = nPhysics::System::getInstance()->getNumNextRigidBodyLink(self_rigid_body->mID);
            if (self_rigid_body->mStatus->CurrentStatus & nPhysics::RIGID_BODY_STATUS::STATE_SLEEP) {
                u16& num = mRigidBodySleepMaterial[i].Num;
                num = 0;
                for (u32 j = 0; j < num_link; j++) {
                    const nPhysics::CONTACT_PAIR& contact_pair = nPhysics::System::getInstance()->getContactPair(rigid_body_link.ID[j]);
                    if (contact_pair.get_num_contact() == 0) {
                        continue;
                    }
                    s32 self_material_no;
                    s32 target_material_no;
                    if (contact_pair.get_rigid_body_id1() == self_rigid_body->mID) {
                        self_material_no = contact_pair.get_material_no1();
                        target_material_no = contact_pair.get_material_no2();
                    } else {
                        self_material_no = contact_pair.get_material_no2();
                        target_material_no = contact_pair.get_material_no1();
                    }
                    if (target_material_no >= static_cast<s32>(nPhysics::System::getInstance()->getMaxRigidBody())) {
                        target_material_no -= nPhysics::System::getInstance()->getMaxRigidBody();
                    }
                    bool add_flag = true;
                    for (u32 k = 0; k < num; k++) {
                        if (mRigidBodySleepMaterial[i].Material1[k] == self_material_no && mRigidBodySleepMaterial[i].Material2[k] == target_material_no) {
                            add_flag = false;
                            break;
                        }
                    }
                    if (add_flag) {
                        s32 index = mRigidBodySoundResource->getIndex(self_material_no);
                        if (index != -1) {
                            mRigidBodySound[index].requestSe(rSoundPhysicsRigidBody::FINISH, static_cast<s8>(target_material_no), 0.0f, mModelUnit, rigid_body.JointNo, reinterpret_cast<uintptr>(self_rigid_body));
                            mRigidBodySleepMaterial[i].Material1[num] = static_cast<s8>(self_material_no);
                            mRigidBodySleepMaterial[i].Material2[num] = static_cast<s8>(target_material_no);
                            num++;
                            if (num == 7) {
                                break;
                            }
                        }
                    }
                }
            } else {
                for (u32 j = 0; j < num_link; j++) {
                    const nPhysics::CONTACT_PAIR& contact_pair = nPhysics::System::getInstance()->getContactPair(rigid_body_link.ID[j]);
                    if (contact_pair.get_num_contact() == 0) {
                        continue;
                    }
                    f32 power = 0.0f;
                    MtVector3 slide = MtVector3::Zero;
                    MtVector3 roll = MtVector3::Zero;
                    if (rigid_body_link.RigidBodyID[j] >= nPhysics::System::getInstance()->getMaxRigidBody()) {
                        for (u32 k = 0; k < contact_pair.get_num_contact(); k++) {
                            const nPhysics::CONTACT& contact = contact_pair.Contact[k];
                            slide += self_rigid_body->getVelocityOfPosition(contact_pair.WorldRelativePosition1[k]);
                            power += contact.get_contact_force();
                            roll += self_rigid_body->getAngularVelocity();
                        }
                        const f32 slide_speed = slide.length() / contact_pair.get_num_contact();
                        const f32 roll_speed = roll.length() / contact_pair.get_num_contact();
                        const s32 scroll_material_id = contact_pair.get_material_no2() - nPhysics::System::getInstance()->getMaxRigidBody();
                        if (mCheckMaterialIDFunction(scroll_material_id)) {
                            requestSound(contact_pair.get_material_no1(), scroll_material_id, contact_pair.get_contact_keep_count(), power, slide_speed, roll_speed, mModelUnit, rigid_body.JointNo, static_cast<u32>(reinterpret_cast<uintptr>(mRigidBody[i])));
                        }
                        nPhysics::System::getInstance()->requestGroundSound(scroll_material_id, contact_pair.get_material_no1(), contact_pair.get_contact_keep_count(), power, slide_speed, roll_speed, mModelUnit, rigid_body.JointNo, static_cast<u32>(reinterpret_cast<uintptr>(mRigidBody[i])));
                    } else {
                        const nPhysics::RigidBody* rigid_body1 = nPhysics::System::getInstance()->getRigidBodyFromID(contact_pair.get_rigid_body_id1());
                        const nPhysics::RigidBody* rigid_body2 = nPhysics::System::getInstance()->getRigidBodyFromID(contact_pair.get_rigid_body_id2());
                        s32 self_material_no;
                        s32 target_material_no;
                        if (contact_pair.get_rigid_body_id1() == mRigidBody[i]->mID) {
                            self_material_no = contact_pair.get_material_no1();
                            target_material_no = contact_pair.get_material_no2();
                        } else if (contact_pair.get_material_no1() == contact_pair.get_material_no2() && rigid_body1->mCollisionInformation->Group == rigid_body2->mCollisionInformation->Group) {
                            continue;
                        } else {
                            self_material_no = contact_pair.get_material_no2();
                            target_material_no = contact_pair.get_material_no1();
                        }
                        if (mCheckMaterialIDFunction(target_material_no)) {
                            for (u32 k = 0; k < contact_pair.get_num_contact(); k++) {
                                const nPhysics::CONTACT& contact = contact_pair.Contact[k];
                                slide += rigid_body1->getVelocityOfPosition(contact_pair.WorldRelativePosition1[k]) - rigid_body2->getVelocityOfPosition(contact_pair.WorldRelativePosition2[k]);
                                power += contact.get_contact_force();
                                roll += self_rigid_body->getAngularVelocity();
                            }
                            const f32 slide_speed = slide.length() / contact_pair.get_num_contact();
                            const f32 roll_speed = roll.length() / contact_pair.get_num_contact();
                            requestSound(self_material_no, target_material_no, contact_pair.get_contact_keep_count(), power, slide_speed, roll_speed, mModelUnit, rigid_body.JointNo, static_cast<u32>(reinterpret_cast<uintptr>(self_rigid_body)));
                        }
                    }
                }
            }
        }
        mRigidBodyStatus[i] = mRigidBody[i]->mStatus->CurrentStatus;
    }
}

cuSoundPhysicsRigidBody::~cuSoundPhysicsRigidBody() {
}

void uRigidBody::setBlendRate(const f32 blend_rate) {
    mBlendRate = blend_rate;
}

void uRigidBody::setPosture(const MtVector3& position, const MtQuaternion& rotation) {
    uBaseModel* t0 = mBaseModelUnit;
    t0->mPos.x = position.x;
    t0->mPos.y = position.y;
    t0->mPos.z = position.z;
    t0->mPos.pad_ = 0.0f;
    t0->mQuat = rotation;
    if (mRigidBodyResource == nullptr) {
        return;
    }
    t0->updateLocalMatrix();
    mBaseModelUnit->updateWorldMatrix();
    relocateToMotion();
}

void uRigidBody::setLinearVelocity(const MtVector3& velocity) {
    if (mRigidBodyResource == nullptr) {
        return;
    }
    for (u32 i = 0; i < getNumRigidBody(); i++) {
        if (mRigidBody[i] != nullptr) {
            mRigidBody[i]->setLinearVelocity(velocity);
        }
    }
}

void uRigidBody::requestSound(s32 self_material_no, s32 target_material_no, const u32 contact_keep_count, f32 normal_force, f32 slide_speed, f32 roll_speed, uCoord* coord, s32 joint_no, u32 id) {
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

void uRigidBody::setup() {
}

void uRigidBody::move() {
    if ((mStatus & (1u << STATE_KEY_FRAME_MOTION)) != 0) {
        MtVector3 linear_velocity[256];
        MtVector3 angular_velocity[256];
        update_rigid_body_posture(linear_velocity, angular_velocity, (mStatus & (1u << STATE_DISABLE_UPDATE_WORLD_MATRIX)) == 0);
        for (u32 i = 0; i < (mRigidBodyResource != nullptr ? mRigidBodyResource->mHeader.NumRigidBody : 0u); i++) {
            if (mRigidBody[i] != nullptr && (mRigidBody[i]->mStatus->CurrentStatus & nPhysics::RIGID_BODY_STATUS::STATE_DISABLE) == 0) {
                mRigidBody[i]->setPosture(mRigidBodyPostureArray[0][i].Position, mRigidBodyPostureArray[0][i].Rotation, linear_velocity[i], angular_velocity[i]);
            }
        }
    }
}

void uRigidBody::sync() {
}

__attribute__((weak)) void uRigidBody::moveAfter() {
    DDON_STUB("uRigidBody::moveAfter")
    /* stub */
}

void uRigidBody::kill() {
    (nPhysics::System::mInstance)->nPhysics::System::removeStepEndCallback(static_cast<MtObject*>(this), static_cast<MT_MFUNC>(&::uRigidBody::processSoundCallback));
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

const MtDTI& uRigidBody::getDTI() const {
    return uRigidBody::DTI;
}

inline cuSoundPhysicsRigidBody::cuSoundPhysicsRigidBody() {
    // unproven
}

inline void cuSoundPhysicsRigidBody::operator delete[](void* address) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::uRigidBody::DTI)->memFree(address);
}

inline void* cuSoundPhysicsRigidBody::operator new[](size_t size) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uRigidBody::DTI)->memAlloc(size, 16);
}

