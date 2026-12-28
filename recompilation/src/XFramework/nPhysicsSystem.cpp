// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <kernel.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <ymath.h>
#include "nPhysicsSystem.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "cSoundPhysicsRigidBody.h"
#include "cSystem.h"
#include "nPhysicsBarrier.h"
#include "nPhysicsCallback.h"
#include "nPhysicsCollision.h"
#include "nPhysicsConstant.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsIDArray.h"
#include "nPhysicsIsland.h"
#include "nPhysicsList.h"
#include "nPhysicsLockFreePipe.h"
#include "nPhysicsMaterial.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsPhantom.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSPU.h"
#include "nPhysicsShape.h"
#include "nPhysicsShapes.h"
#include "nPhysicsSort.h"
#include "nPhysicsStackMemory.h"
#include "nPhysicsStruct.h"
#include "../generated/shared/nSound.constants.h"
#include "rCollisionHeightField.h"
#include "rSoundPhysicsList.h"
#include "rSoundPhysicsRigidBody.h"
#include "sCollision.h"
#include "sMain.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nPhysics::System::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nPhysics::System::MyDTI nPhysics::System::DTI("nPhysics::System", &::cSystem::DTI, 38432ul, 0u, 0u);

nPhysics::System* nPhysics::System::mInstance;

__attribute__((weak)) MtObject* nPhysics::System::MyDTI::newInstance() const {
    DDON_STUB("nPhysics::System::MyDTI::newInstance")
    return nullptr;
}

nPhysics::System::System(const nPhysics::INITIALIZE_PARAMETER& parameter) {
    DDON_STUB("nPhysics::System::System")
    /* stub */
}

void nPhysics::System::setWorldCenter(const MtVector3& center) {
    mQuantizationOffset.x = center.x;
    mQuantizationOffset.y = center.y;
    mQuantizationOffset.z = center.z;
    mQuantizationOffset.pad_ = 0.0f;
}

nPhysics::System::~System() {
    destroy_thread();
    clearGroundSoundResource();
    this->reset();
    if (mRigidBodyInstance != nullptr) {
        delete[] mRigidBodyInstance;
    }
}

void nPhysics::System::clearGroundSoundResource() {
    mCriticalSectionCallback.lock();
    if (mGroundSoundResource != nullptr) {
        mGroundSoundResource->release();
        mGroundSoundResource = nullptr;
    }
    if (mGroundSound != nullptr) {
        // workaround
        cSoundPhysicsRigidBody* const top = reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound);
        size_t* const cookie = reinterpret_cast<size_t*>(mGroundSound) - 1;
        if (*cookie != 0) {
            cSoundPhysicsRigidBody* element = top + *cookie;
            do {
                (--element)->cSoundPhysicsRigidBody::~cSoundPhysicsRigidBody();
            } while (element != top);
        }
        memFree(cookie);
        mGroundSound = nullptr;
    }
    mCriticalSectionCallback.unlock();
}

void nPhysics::System::reset() {
    lock();
    mRigidBodyList.mNum = 0;
    mRigidBodyList.mBottom = nullptr;
    mRigidBodyList.mTop = nullptr;
    nPhysics::Constraint::Object* current = mConstraintList.mTop;
    while (current != nullptr) {
        nPhysics::Constraint::Object* next = current->mListComponent.mNext[0];
        delete current;
        current = next;
    }
    mConstraintList.mNum = 0;
    mConstraintList.mBottom = nullptr;
    mConstraintList.mTop = nullptr;
    for (u32 i = 0; i < 6; i++) {
        mRigidBodyDeleteList[i].mNum = 0;
        mRigidBodyDeleteList[i].mBottom = nullptr;
        mRigidBodyDeleteList[i].mTop = nullptr;
        mRigidBodyDisableList[i].mNum = 0;
        mRigidBodyDisableList[i].mBottom = nullptr;
        mRigidBodyDisableList[i].mTop = nullptr;
        mRigidBodyEnableList[i].mNum = 0;
        mRigidBodyEnableList[i].mBottom = nullptr;
        mRigidBodyEnableList[i].mTop = nullptr;
        mConstraintDeleteList[i].mNum = 0;
        mConstraintDeleteList[i].mBottom = nullptr;
        mConstraintDeleteList[i].mTop = nullptr;
    }
    mRigidBodyID.clear();
    mConstraintID.clear();
    for (u32 i = 0; i < mMaxContactPair; i++) {
        mSortedContactPair[i].set_contact_pair(i);
        mTemporaryContactPair[i].set_contact_pair(i);
    }
    mNumRunTask = 0;
    unlock();
}

__attribute__((weak)) void nPhysics::System::setup() {
    DDON_STUB("nPhysics::System::setup")
    /* stub */
}

void nPhysics::System::begin() {
    if (!mRunningThread) {
        return;
    }
    ::sceKernelSetEventFlag(mSyncThreadEventFlag, 1ul);
}

void nPhysics::System::end() {
    bool t0 = mRunningThread;
    if (!t0) {
        return;
    }
    SceKernelEventFlag t1 = mSyncThreadEventFlag;
    ::sceKernelWaitEventFlag(t1, 0x100000000ul, 33u, static_cast<uint64_t*>(nullptr), static_cast<SceKernelUseconds*>(nullptr));
    u8* t3 = mNumCurrentRigidBodyLink;
    u8* t4 = mNumNextRigidBodyLink;
    mNumNextRigidBodyLink = t3;
    mNumCurrentRigidBodyLink = t4;
    nPhysics::RIGID_BODY_LINK* t5 = mCurrentRigidBodyLink;
    nPhysics::RIGID_BODY_LINK* t6 = mNextRigidBodyLink;
    mNextRigidBodyLink = t5;
    mCurrentRigidBodyLink = t6;
}

void nPhysics::System::simulation(f32 delta_time) {
    lock();
    const f32 base_delta_time = 1.0f / sMain::getInstance()->getFps();
    if (delta_time > base_delta_time * 3.0f) {
        delta_time = base_delta_time * 3.0f;
    }
    mCurrentTime += delta_time;
    while (mCurrentTime > mNextTime) {
        step();
        if (mNumContactPair != 0 || mNumRigidBody != 0 || mNumDisablePair != 0) {
            execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::callback_collision), -1);
        }
        if (mStepEnd.get_num() != 0) {
            mCriticalSectionCallback.lock();
            execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::callback_step_end), mStepEnd.get_num());
            mCriticalSectionCallback.unlock();
        }
        mPreviousTime = mNextTime;
        mNextTime += mStepTime;
    }
    mInterpolationTime = (mCurrentTime - mPreviousTime) / mStepTime;
    if (mPreviousTime > 100.0f) {
        mPreviousTime -= 100.0f;
        mNextTime -= 100.0f;
        mCurrentTime -= 100.0f;
    }
    unlock();
}

__attribute__((weak)) void nPhysics::System::step() {
    DDON_STUB("nPhysics::System::step")
    /* stub */
}

void nPhysics::System::sortSPU(nPhysics::SORT_DATA* data, const u32 num_data, MT_CTSTR name) {
    void* t0 = mSort;
    memset(t0, 0, sizeof(mSort));
    if (num_data == 0) {
        return;
    }
    const u32 shelter_size = sizeof(nPhysics::SORT_DATA) * num_data;
    const u32 work_size = (sizeof(u32) + sizeof(uintptr) + sizeof(u32) + sizeof(uintptr)) * num_data;
    nPhysics::SORT_DATA* shelter = static_cast<nPhysics::SORT_DATA*>(mStackMemory.push(shelter_size, 128));
    u32* work = static_cast<u32*>(mStackMemory.push(work_size, 128));
    u32* key = work;
    uintptr* address = reinterpret_cast<uintptr*>(key + num_data);
    u32* key_shelter = reinterpret_cast<u32*>(address + num_data);
    uintptr* address_shelter = reinterpret_cast<uintptr*>(key_shelter + num_data);
    memcpy(shelter, data, sizeof(nPhysics::SORT_DATA) * num_data);
    for (u32 i = 0; i < num_data; i++) {
        key[i] = data[i].getSearchKey();
        address[i] = reinterpret_cast<uintptr>(&shelter[i]);
    }
    nPhysics::Sort::SortRadix(key, address, key_shelter, address_shelter, num_data);
    for (u32 i = 0; i < num_data; i++) {
        data[i] = *reinterpret_cast<const nPhysics::SORT_DATA*>(address[i]);
    }
    mStackMemory.pop(work);
    mStackMemory.pop(shelter);
}

nPhysics::RigidBody* nPhysics::System::createRigidBody() {
    const u32 instance_index = mRigidBodyID.create();
    if (instance_index != 0xFFFFFFFFu) {
        nPhysics::RigidBody* t0 = mRigidBodyInstance;
        mRigidBodyList.mNum = mRigidBodyList.mNum + 1;
        if (mRigidBodyList.mTop != nullptr) {
            mRigidBodyList.mBottom->mListComponent.mNext[0] = &t0[instance_index];
            t0[instance_index].mListComponent.mPrevious[0] = mRigidBodyList.mBottom;
            t0[instance_index].mListComponent.mNext[0] = nullptr;
            mRigidBodyList.mBottom = &t0[instance_index];
        } else {
            mRigidBodyList.mTop = &t0[instance_index];
            mRigidBodyList.mBottom = mRigidBodyList.mTop;
            t0[instance_index].mListComponent.mNext[0] = nullptr;
            mRigidBodyList.mTop->mListComponent.mPrevious[0] = nullptr;
        }
        t0[instance_index].clear();
        return &t0[instance_index];
    } else {
        return nullptr;
    }
}

void nPhysics::System::removeRigidBody(nPhysics::RigidBody* rigid_body) {
    if (rigid_body == nullptr) {
        return;
    }
    u32 t0 = (::sMain::mpInstance)->::sMain::getJobThreadIndex();
    mRigidBodyDeleteList[t0].mNum = mRigidBodyDeleteList[t0].mNum + 1;
    if (mRigidBodyDeleteList[t0].mTop != nullptr) {
        mRigidBodyDeleteList[t0].mBottom->mListComponent.mNext[3] = rigid_body;
        rigid_body->mListComponent.mPrevious[3] = mRigidBodyDeleteList[t0].mBottom;
        rigid_body->mListComponent.mNext[3] = nullptr;
        mRigidBodyDeleteList[t0].mBottom = rigid_body;
    } else {
        mRigidBodyDeleteList[t0].mTop = rigid_body;
        mRigidBodyDeleteList[t0].mBottom = rigid_body;
        rigid_body->mListComponent.mNext[3] = nullptr;
        mRigidBodyDeleteList[t0].mTop->mListComponent.mPrevious[3] = nullptr;
    }
}

nPhysics::RigidBody* nPhysics::System::getRigidBodyFromID(const u32 id) {
    return &mRigidBodyInstance[id];
}

void nPhysics::System::disable_rigid_body(nPhysics::RigidBody* rigid_body) {
    u32 t0 = (::sMain::mpInstance)->::sMain::getJobThreadIndex();
    mRigidBodyDisableList[t0].mNum = mRigidBodyDisableList[t0].mNum + 1;
    if (mRigidBodyDisableList[t0].mTop != nullptr) {
        mRigidBodyDisableList[t0].mBottom->mListComponent.mNext[2] = rigid_body;
        rigid_body->mListComponent.mPrevious[2] = mRigidBodyDisableList[t0].mBottom;
        rigid_body->mListComponent.mNext[2] = nullptr;
        mRigidBodyDisableList[t0].mBottom = rigid_body;
    } else {
        mRigidBodyDisableList[t0].mTop = rigid_body;
        mRigidBodyDisableList[t0].mBottom = rigid_body;
        rigid_body->mListComponent.mNext[2] = nullptr;
        mRigidBodyDisableList[t0].mTop->mListComponent.mPrevious[2] = nullptr;
    }
}

void nPhysics::System::enable_rigid_body(nPhysics::RigidBody* rigid_body) {
    u32 t0 = (::sMain::mpInstance)->::sMain::getJobThreadIndex();
    mRigidBodyEnableList[t0].mNum = mRigidBodyEnableList[t0].mNum + 1;
    if (mRigidBodyEnableList[t0].mTop != nullptr) {
        mRigidBodyEnableList[t0].mBottom->mListComponent.mNext[1] = rigid_body;
        rigid_body->mListComponent.mPrevious[1] = mRigidBodyEnableList[t0].mBottom;
        rigid_body->mListComponent.mNext[1] = nullptr;
        mRigidBodyEnableList[t0].mBottom = rigid_body;
    } else {
        mRigidBodyEnableList[t0].mTop = rigid_body;
        mRigidBodyEnableList[t0].mBottom = rigid_body;
        rigid_body->mListComponent.mNext[1] = nullptr;
        mRigidBodyEnableList[t0].mTop->mListComponent.mPrevious[1] = nullptr;
    }
}

nPhysics::Constraint::Object* nPhysics::System::createConstraint(const MtDTI& dti) {
    nPhysics::Constraint::Object* output = static_cast<nPhysics::Constraint::Object*>(dti.newInstance());
    if (output != nullptr) {
        mConstraintList.mNum = mConstraintList.mNum + 1;
        if (mConstraintList.mTop != nullptr) {
            mConstraintList.mBottom->mListComponent.mNext[0] = output;
            output->mListComponent.mPrevious[0] = mConstraintList.mBottom;
            output->mListComponent.mNext[0] = nullptr;
            mConstraintList.mBottom = output;
            return mConstraintList.mBottom;
        } else {
            mConstraintList.mTop = output;
            mConstraintList.mBottom = mConstraintList.mTop;
            output->mListComponent.mNext[0] = nullptr;
            mConstraintList.mTop->mListComponent.mPrevious[0] = nullptr;
            return output;
        }
    } else {
        return nullptr;
    }
}

void nPhysics::System::removeConstraint(nPhysics::Constraint::Object* constraint) {
    if (constraint == nullptr) {
        return;
    }
    u32 t0 = (::sMain::mpInstance)->::sMain::getJobThreadIndex();
    mConstraintDeleteList[t0].mNum = mConstraintDeleteList[t0].mNum + 1;
    if (mConstraintDeleteList[t0].mTop != nullptr) {
        mConstraintDeleteList[t0].mBottom->mListComponent.mNext[3] = constraint;
        constraint->mListComponent.mPrevious[3] = mConstraintDeleteList[t0].mBottom;
        constraint->mListComponent.mNext[3] = nullptr;
        mConstraintDeleteList[t0].mBottom = constraint;
    } else {
        mConstraintDeleteList[t0].mTop = constraint;
        mConstraintDeleteList[t0].mBottom = constraint;
        constraint->mListComponent.mNext[3] = nullptr;
        mConstraintDeleteList[t0].mTop->mListComponent.mPrevious[3] = nullptr;
    }
}

nPhysics::CONSTRAINT* nPhysics::System::create_constraint_instance() {
    nPhysics::CONSTRAINT_HEADER* t0 = mConstraintHeader;
    u32 t1 = mConstraintID.mNumValidID;
    const u32 id = mConstraintID.create();
    if (id != 0xFFFFFFFFu) {
        t0[t1].RigidBodyID1 = 0;
        t0[t1].RigidBodyID2 = 0;
        t0[t1].NumConstraint = 0;
        t0[t1].Type = 0;
        t0[t1].Status = 0;
        t0[t1].ID = id;
        return &mConstraint[id];
    } else {
        return nullptr;
    }
}

void nPhysics::System::remove_constraint_instance(nPhysics::CONSTRAINT* constraint) {
    if ((mConstraintID.mNumValidID - 1u) != 0) {
        mConstraintHeader[mConstraintID.mValidIDIndex[constraint->Header.ID]] = mConstraintHeader[mConstraintID.mNumValidID - 1u];
    }
    mConstraintID.remove(constraint->Header.ID);
}

void nPhysics::System::setMaterial(const u32 index, const nPhysics::Material& material) {
    nPhysics::Material* output_material = static_cast<nPhysics::Material*>(mMaterialList.at(index));
    *output_material = material;
}

void nPhysics::System::addStepEndCallback(MtObject* object, MT_MFUNC function) {
    if (::scePthreadMutexLock(&mCriticalSectionCallback.mCSection) != 0) {
        ::abort();
    }
    mStepEnd.add(object, function);
    if (::scePthreadMutexUnlock(&mCriticalSectionCallback.mCSection) != 0) {
        ::abort();
    }
}

void nPhysics::System::removeStepEndCallback(MtObject* object, MT_MFUNC function) {
    if (::scePthreadMutexLock(&mCriticalSectionCallback.mCSection) != 0) {
        ::abort();
    }
    mStepEnd.remove(object, function);
    if (::scePthreadMutexUnlock(&mCriticalSectionCallback.mCSection) != 0) {
        ::abort();
    }
}

void nPhysics::System::requestGroundSound(s32 self_material_no, s32 target_material_no, const u32 contact_keep_count, f32 normal_force, f32 slide_speed, f32 roll_speed, uCoord* coord, s32 joint_no, u32 id) {
    if (mGroundSoundResource == nullptr) {
        return;
    }
    if (!mCheckMaterialIDFunction(target_material_no)) {
        return;
    }
    s32 index = mGroundSoundResource->getIndex(self_material_no);
    if (index == -1) {
        return;
    }
    // workaround
    if (contact_keep_count == 1) {
        reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound)[index].requestSe(rSoundPhysicsRigidBody::PHYSICS, static_cast<signed char>(target_material_no), normal_force, coord, joint_no, id);
        reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound)[index].requestSe(rSoundPhysicsRigidBody::SLIDE, static_cast<signed char>(target_material_no), slide_speed, coord, joint_no, id);
        reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound)[index].requestSe(rSoundPhysicsRigidBody::ROLL, static_cast<signed char>(target_material_no), roll_speed, coord, joint_no, id);
    } else {
        rSoundPhysicsRigidBody* resource = mGroundSoundResource->getResource(static_cast<const u32>(index));
        if (resource->mEnableRequestDuringContact[4]) {
            reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound)[index].requestSe(rSoundPhysicsRigidBody::PHYSICS, static_cast<signed char>(target_material_no), normal_force, coord, joint_no, id);
        }
        if (resource->mEnableRequestDuringContact[2]) {
            reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound)[index].requestSe(rSoundPhysicsRigidBody::SLIDE, static_cast<signed char>(target_material_no), slide_speed, coord, joint_no, id);
        }
        if (resource->mEnableRequestDuringContact[3]) {
            reinterpret_cast<cSoundPhysicsRigidBody*>(mGroundSound)[index].requestSe(rSoundPhysicsRigidBody::ROLL, static_cast<signed char>(target_material_no), roll_speed, coord, joint_no, id);
        }
    }
}

__attribute__((weak)) u32 nPhysics::System::collide_vs_scroll(const sCollision::SbcInfo& sbc_info, uintptr parameter, u32 hit_convex_index) {
    DDON_STUB("nPhysics::System::collide_vs_scroll")
    return {};
}

const MtDTI& nPhysics::System::getDTI() const {
    return nPhysics::System::DTI;
}

