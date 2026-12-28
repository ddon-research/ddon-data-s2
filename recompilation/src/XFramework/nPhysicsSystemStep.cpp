// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nPhysicsSystem.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#include "nPhysicsBarrier.h"
#include "nPhysicsCallback.h"
#include "nPhysicsConstant.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsIDArray.h"
#include "nPhysicsIsland.h"
#include "nPhysicsList.h"
#include "nPhysicsLockFreePipe.h"
#include "nPhysicsMaterial.h"
#include "nPhysicsMathConstant.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsPhantom.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSPU.h"
#include "nPhysicsStackMemory.h"
#include "nPhysicsStruct.h"
#include "sCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nPhysics::System::sync_rigid_body() {
    if (mNumRigidBody == 0) {
        return;
    }
    const u32* rigid_body_id_top = mRigidBodyID.get_valid_id_top();
    const u32 island_wakeup_trigger_size = 768;
    const u32 island_wakeup_trigger_offset = 256;
    u8* island_wakeup_trigger = static_cast<u8*>(mStackMemory.push(island_wakeup_trigger_size, 128));
    u8* current_island_wakeup_trigger = island_wakeup_trigger;
    u32 num_thread = 0;
    u32 num_rigid_body_per_thread = (mNumRigidBody + mNumUseTask - 1) / mNumUseTask;
    num_rigid_body_per_thread = ((num_rigid_body_per_thread > 8 ? num_rigid_body_per_thread : 8) + 3) & ~3u;
    for (u32 i = 0, start = 0; i < mNumUseTask; i++) {
        nPhysics::IoSPU::SYNC_RIGID_BODY& io = mSyncRigidBody[i];
        io.NumRigidBody = mNumRigidBody - start < num_rigid_body_per_thread ? mNumRigidBody - start : num_rigid_body_per_thread;
        if (io.NumRigidBody == 0) {
            break;
        }
        io.AddressRigidBodyID = mRigidBodyID.get_valid_id_top() + start;
        io.AddressPreservedRigidBodyData = mPreservedRigidBodyData;
        io.AddressCurrentRigidBodyData = mCurrentRigidBodyData;
        io.OutputInterpolationRigidBodyData = mInterpolationRigidBodyData;
        io.AddressRigidBodyStatus = mRigidBodyStatus;
        io.InterpolationTime = mInterpolationTime;
        io.AddressIslandWakeupTrigger = current_island_wakeup_trigger;
        io.AddressIslandIndexOfRigidBody = mIslandIndexOfRigidBody;
        io.MaxRigidBody = mMaxRigidBody;
        current_island_wakeup_trigger += island_wakeup_trigger_offset;
        start += io.NumRigidBody;
        num_thread++;
    }
    if (mSyncRigidBody[num_thread - 1].NumRigidBody > mNumRigidBody) {
        mSyncRigidBody[num_thread - 1].NumRigidBody = mNumRigidBody;
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::sync_rigid_body_function), num_thread);
    current_island_wakeup_trigger = island_wakeup_trigger;
    for (u32 i = 1; i < num_thread; i++) {
        current_island_wakeup_trigger += island_wakeup_trigger_offset;
        u32* merge_island_wakeup_trigger = reinterpret_cast<u32*>(island_wakeup_trigger);
        const u32* input_island_wakeup_trigger = reinterpret_cast<const u32*>(current_island_wakeup_trigger);
        for (u32 j = 0; j < island_wakeup_trigger_offset / 4; j++) {
            merge_island_wakeup_trigger[j] |= input_island_wakeup_trigger[j];
        }
    }
    island_wakeup_trigger[island_wakeup_trigger_offset - 1] = 0;
    for (u32 i = 0; i < mNumRigidBody; i++) {
        const u32 rigid_body_id = rigid_body_id_top[i];
        const u32 island_index = mIslandIndexOfRigidBody[rigid_body_id] & 0xFF;
        if (island_wakeup_trigger[island_index] != 0) {
            mRigidBodyInstance[rigid_body_id].wakeupSystem();
            mIsland[island_index].wakeup();
        }
    }
    mStackMemory.pop(island_wakeup_trigger);
}

void nPhysics::System::setup_rigid_body() {
    u32 num_rigid_body_per_task = (mNumRigidBody + mNumUseTask - 1) / mNumUseTask;
    num_rigid_body_per_task = ((num_rigid_body_per_task > 8 ? num_rigid_body_per_task : 8) + 31) & ~31u;
    u32 num_use_task = 0;
    const u32 scroll_contact_info_size = sizeof(nPhysics::CONTACT_INFO) * 4 * mMaxRigidBody;
    nPhysics::CONTACT_INFO* scroll_contact_info = static_cast<nPhysics::CONTACT_INFO*>(mStackMemory.push(scroll_contact_info_size, 16));
    mDetectCollisionWithScroll[0].AddressRigidBodyScrollContactInfo = scroll_contact_info;
    const u32 rigid_body_aabb_size = sizeof(nPhysics::AABB) * ((mMaxRigidBody + mPhantomList.mNum + 1 + 3) & ~3u);
    mSetupRigidBody[0].OutputRigidBodyAABB = static_cast<nPhysics::AABB*>(mStackMemory.push(rigid_body_aabb_size, 128));
    memset(mSetupRigidBody[0].OutputRigidBodyAABB, 0, rigid_body_aabb_size);
    for (u32 start = 0, i = 0; i < mNumUseTask; i++) {
        nPhysics::IoSPU::SETUP_RIGID_BODY& io = mSetupRigidBody[i];
        io.NumBatch = mNumRigidBody - start < num_rigid_body_per_task ? mNumRigidBody - start : num_rigid_body_per_task;
        if (io.NumBatch == 0) {
            break;
        }
        io.StartBatch = start;
        io.AddressRigidBodyID = mRigidBodyID.get_valid_id_top();
        io.AddressRigidBodyShapes = mRigidBodyShapes;
        io.OutputTransformedRigidBodyShapes = mTransformedRigidBodyShapes;
        io.OutputRigidBodyAABB = mSetupRigidBody[0].OutputRigidBodyAABB;
        io.AddressRigidBodyStatus = mRigidBodyStatus;
        io.AddressRigidBodyPower = mRigidBodyPower;
        io.AddressCurrentRigidBodyData = mCurrentRigidBodyData;
        io.AddressRigidBodyInformation = mRigidBodyInformation;
        io.OutputPreservedRigidBodyData = mPreservedRigidBodyData;
        io.CollisionMargin = mCollisionMargin;
        io.StepGravity = mInstance->getStepGravity();
        start += io.NumBatch;
        num_use_task++;
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::setup_rigid_body_function), num_use_task);
}

void nPhysics::System::calculate_variance() {
    u32 num_rigid_body_per_task = (mNumRigidBody + mNumUseTask - 1) / mNumUseTask;
    num_rigid_body_per_task = ((num_rigid_body_per_task > 8 ? num_rigid_body_per_task : 8) + 3) & ~3u;
    u32 num_use_task = 0;
    memset(mNumRigidBodyPerTask, 0, sizeof(mNumRigidBodyPerTask));
    for (u32 start = 0, i = 0; i < mNumUseTask && start < mNumRigidBody; i++) {
        mNumRigidBodyPerTask[i] = mNumRigidBody - start < num_rigid_body_per_task ? mNumRigidBody - start : num_rigid_body_per_task;
        mCalculateVariance[i].setAddressRigidBodyAABB(&mSetupRigidBody[0].OutputRigidBodyAABB[start]);
        mCalculateVariance[i].setNumRigidBody(mNumRigidBodyPerTask[i]);
        if (mNumRigidBodyPerTask[i] == 0) {
            break;
        }
        num_use_task++;
        start += mNumRigidBodyPerTask[i];
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::calculate_variance_function), num_use_task);
    nPhysics::Math::Vector3 power_sum;
    nPhysics::Math::Vector3 sum;
    power_sum.clear();
    sum.clear();
    for (u32 i = 0; i < num_use_task; i++) {
        power_sum += mCalculateVariance[i].PowerSum;
        sum += mCalculateVariance[i].Sum;
    }
    MtFloat4A variance;
    const nPhysics::Math::Vector3 inverse(1.0f / mNumRigidBody);
    const nPhysics::Math::Vector3 power_average = power_sum * inverse;
    const nPhysics::Math::Vector3 average = sum * inverse;
    const nPhysics::Math::Vector3 axis = power_average - average * average;
    axis.store(variance);
    if (variance.x > variance.y) {
        if (variance.x > variance.z) {
            mMaxVariance = 0;
        } else {
            mMaxVariance = 2;
        }
    } else {
        if (variance.y > variance.z) {
            mMaxVariance = 1;
        } else {
            mMaxVariance = 2;
        }
    }
}

void nPhysics::System::quantize_aabb() {
    u32 num_use_task = 0;
    mNumProcessPhantom = 0;
    const u32 alignment = 96;
    const u32 max_quantization_rigid_body_aabb = (mMaxRigidBody + alignment - 1) / alignment * alignment;
    const u32 max_quantization_phantom_aabb = (mPhantomList.mNum + alignment - 1) / alignment * alignment;
    const u32 quantization_rigid_body_aabb_size = sizeof(nPhysics::QUANTIZATION_AABB) * max_quantization_rigid_body_aabb;
    const u32 quantization_phantom_size = sizeof(nPhysics::QUANTIZATION_AABB) * max_quantization_phantom_aabb;
    nPhysics::QUANTIZATION_AABB* quantization_rigid_body_aabb = static_cast<nPhysics::QUANTIZATION_AABB*>(mStackMemory.push(quantization_rigid_body_aabb_size, 128));
    nPhysics::QUANTIZATION_AABB* quantization_phantom_aabb = static_cast<nPhysics::QUANTIZATION_AABB*>(mStackMemory.push(quantization_phantom_size, 128));
    nPhysics::AABB* rigid_body_aabb = mSetupRigidBody[0].OutputRigidBodyAABB;
    mQuantizeAABB[0].OutputQuantizationRigidBodyAABB = quantization_rigid_body_aabb;
    mQuantizeAABB[0].OutputQuantizationPhantomAABB = quantization_phantom_aabb;
    mQuantizeAABB[0].NumRigidBodyOutsideArea = 0;
    {
        u32 phantom_index = 0;
        for (nPhysics::Phantom* current = mPhantomList.mTop; current != nullptr; current = current->mListComponent.mNext[0]) {
            if (current->mEnable) {
                nPhysics::AABB& phantom_aabb = rigid_body_aabb[mMaxRigidBody + phantom_index];
                phantom_aabb = current->get_circumscribed_aabb();
                phantom_aabb.set_id(phantom_index++);
                phantom_aabb.set_address(reinterpret_cast<uintptr>(current));
                current->execute_begin_callback();
            }
        }
        mNumProcessPhantom = phantom_index;
    }
    const u32 num_phantom_per_task = (mNumProcessPhantom + mNumUseTask - 1) / mNumUseTask > 8 ? (mNumProcessPhantom + mNumUseTask - 1) / mNumUseTask : 8;
    for (u32 i = 0, rigid_body_index = 0, phantom_index = 0; i < mNumUseTask; i++) {
        if (mNumRigidBodyPerTask[i] == 0) {
            break;
        }
        nPhysics::IoSPU::QUANTIZE_AABB& io = mQuantizeAABB[i];
        io.QuantizationOffset[0] = mQuantizationOffset.x;
        io.QuantizationOffset[1] = mQuantizationOffset.y;
        io.QuantizationOffset[2] = mQuantizationOffset.z;
        io.QuantizationScale = mQuantizationScale;
        io.AddressRigidBodyAABB = &rigid_body_aabb[rigid_body_index];
        io.NumRigidBody = mNumRigidBodyPerTask[i];
        io.OutputQuantizationRigidBodyAABB = &quantization_rigid_body_aabb[rigid_body_index];
        io.AddressPhantomAABB = rigid_body_aabb + mMaxRigidBody + phantom_index;
        io.NumPhantom = num_phantom_per_task < mNumProcessPhantom - phantom_index ? num_phantom_per_task : mNumProcessPhantom - phantom_index;
        io.OutputQuantizationPhantomAABB = &quantization_phantom_aabb[phantom_index];
        io.MaxVariance = mMaxVariance;
        io.NumRigidBodyOutsideArea = 0;
        io.OutputRigidBodyIDOutsideArea = &mProcessRigidBodyID[rigid_body_index];
        rigid_body_index += io.NumRigidBody;
        phantom_index += io.NumPhantom;
        num_use_task++;
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::quantize_aabb_function), num_use_task);
    mNumProcessRigidBody = mNumRigidBodyPerTask[0] - mQuantizeAABB[0].NumRigidBodyOutsideArea;
    for (u32 i = 1; i < num_use_task; i++) {
        const u32 num_rigid_body = mNumRigidBodyPerTask[i] - mQuantizeAABB[i].NumRigidBodyOutsideArea;
        nPhysics::QUANTIZATION_AABB* store_aabb = &quantization_rigid_body_aabb[mNumProcessRigidBody];
        nPhysics::QUANTIZATION_AABB* load_aabb = mQuantizeAABB[i].OutputQuantizationRigidBodyAABB;
        for (u32 j = 0; j < num_rigid_body; j++) {
            store_aabb[j] = load_aabb[j];
        }
        mNumProcessRigidBody += num_rigid_body;
    }
    for (u32 i = 0; i < num_use_task; i++) {
        for (u32 j = 0; j < mQuantizeAABB[i].NumRigidBodyOutsideArea; j++) {
            const u32 id = mQuantizeAABB[i].OutputRigidBodyIDOutsideArea[j];
            nPhysics::RIGID_BODY_DATA& data = mCurrentRigidBodyData[id];
            nPhysics::RIGID_BODY_STATUS& status = mRigidBodyStatus[id];
            data.LinearVelocity.clear();
            data.AngularVelocity.clear();
            status.add_state(nPhysics::RIGID_BODY_STATUS::STATE_OUTSIDE_AREA);
        }
    }
    sortSPU(quantization_rigid_body_aabb, mNumProcessRigidBody, "SAP AABB");
    sortSPU(quantization_phantom_aabb, mNumProcessPhantom, "Phantom AABB");
    const u32 collision_information_size = sizeof(nPhysics::COLLISION_INFORMATION) * (mNumProcessRigidBody + mNumProcessPhantom);
    nPhysics::COLLISION_INFORMATION* collision_information = static_cast<nPhysics::COLLISION_INFORMATION*>(mStackMemory.push(collision_information_size, 128));
    mDetectPair[0].AddressCollisionInformation = collision_information;
    {
        for (u32 i = 0; i < mNumProcessRigidBody; i++) {
            const u32 id = quantization_rigid_body_aabb[i].get_rigid_body_id();
            mProcessRigidBodyID[i] = id;
            collision_information[i] = mCollisionInformation[id];
        }
        u32 phantom_index = mNumProcessRigidBody;
        for (u32 i = 0; i < mNumProcessPhantom; i++) {
            const nPhysics::Phantom* current = reinterpret_cast<const nPhysics::Phantom*>(quantization_phantom_aabb[i].get_address());
            collision_information[phantom_index + i] = current->mCollisionInformation;
        }
    }
}

void nPhysics::System::detect_phantom_pair() {
    if (mNumProcessPhantom == 0) {
        return;
    }
    nPhysics::QUANTIZATION_AABB* quantization_rigid_body_aabb_top = mQuantizeAABB[0].OutputQuantizationRigidBodyAABB;
    nPhysics::QUANTIZATION_AABB* quantization_phantom_aabb_top = mQuantizeAABB[0].OutputQuantizationPhantomAABB;
    const u32 max_pair_per_task = (mMaxContactPair * 2 + mNumUseTask - 1) / mNumUseTask > 8 ? (mMaxContactPair * 2 + mNumUseTask - 1) / mNumUseTask : 8;
    const u32 num_phantom_per_task = ((mNumProcessPhantom + mNumUseTask - 1) / mNumUseTask + 3) / 4 * 4;
    u32 num_use_task = 0;
    mDetectPair[0].NumNewPair = 0;
    nPhysics::SORTED_PAIR* temp_new_pair = mTemporaryContactPair;
    for (u32 i = 0, phantom_index = 0; i < mNumUseTask; i++) {
        nPhysics::IoSPU::DETECT_PHANTOM_PAIR& io = mDetectPhantomPair[i];
        io.NumPhantomAABB = mNumProcessPhantom - phantom_index < num_phantom_per_task ? mNumProcessPhantom - phantom_index : num_phantom_per_task;
        if (io.NumPhantomAABB == 0) {
            break;
        }
        io.AddressRigidBodyAABB = quantization_rigid_body_aabb_top;
        io.AddressPhantomAABB = &quantization_phantom_aabb_top[phantom_index];
        io.NumRigidBodyAABB = mNumProcessRigidBody;
        io.NumNewPair = max_pair_per_task;
        io.AddressNewPair = reinterpret_cast<nPhysics::RIGID_BODY_ID*>(temp_new_pair);
        io.MaxVariance = mMaxVariance;
        io.AddressRigidBodyCollisionInformation = mDetectPair[0].AddressCollisionInformation;
        io.AddressPhantomCollisionInformation = mDetectPair[0].AddressCollisionInformation + mNumProcessRigidBody + phantom_index;
        num_use_task++;
        temp_new_pair += max_pair_per_task;
        phantom_index += io.NumPhantomAABB;
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::detect_phantom_pair_function), num_use_task);
    nPhysics::AABB* phantom_aabb = &mSetupRigidBody[0].OutputRigidBodyAABB[mMaxRigidBody];
    for (u32 i = 0; i < num_use_task; i++) {
        for (u32 j = 0; j < mDetectPhantomPair[i].NumNewPair; j++) {
            const nPhysics::RIGID_BODY_ID& current_pair = mDetectPhantomPair[i].AddressNewPair[j];
            const nPhysics::Phantom* phantom = reinterpret_cast<const nPhysics::Phantom*>(phantom_aabb[current_pair.RigidBodyID1].mpAddress);
            if (phantom->is_enable_collide_callback()) {
                const nPhysics::CONTACT_INFO contact_info = phantom->closest(mTransformedRigidBodyShapes[current_pair.RigidBodyID2]);
                if (contact_info.Distance < 0.0f) {
                    phantom->execute_collide_callback(mRigidBodyInstance[current_pair.RigidBodyID2], contact_info);
                }
            }
        }
    }
    for (u32 i = 0; i < mNumProcessPhantom; i++) {
        nPhysics::Phantom* current = reinterpret_cast<nPhysics::Phantom*>(quantization_phantom_aabb_top[i].get_address());
        current->end();
    }
}

void nPhysics::System::detect_pair() {
    nPhysics::QUANTIZATION_AABB* quantization_aabb_top = mQuantizeAABB[0].OutputQuantizationRigidBodyAABB;
    const u32 max_pair_per_task = (mMaxContactPair * 2 + mNumUseTask - 1) / mNumUseTask;
    const u32 t0 = (mNumProcessRigidBody + mNumUseTask - 1) / mNumUseTask;
    const u32 num_rigid_body_per_task = ((t0 > 8 ? t0 : 8) + 3) / 4 * 4;
    u32 num_use_task = 0;
    memset(mNumRigidBodyPerTask, 0, sizeof(mNumRigidBodyPerTask));
    mDetectPair[0].NumNewPair = 0;
    nPhysics::SORTED_PAIR* temp_new_pair = mTemporaryContactPair;
    for (u32 i = 0, start = 0; i < mNumUseTask; i++) {
        mNumRigidBodyPerTask[i] = mNumProcessRigidBody - start < num_rigid_body_per_task ? mNumProcessRigidBody - start : num_rigid_body_per_task;
        if (mNumRigidBodyPerTask[i] == 0) {
            break;
        }
        nPhysics::IoSPU::DETECT_PAIR& io = mDetectPair[i];
        io.NumNewPair = max_pair_per_task;
        io.AddressNewPair = temp_new_pair;
        io.AddressProcessAABB = &quantization_aabb_top[start];
        io.NumProcessAABB = mNumRigidBodyPerTask[i];
        io.AddressRestAABB = &quantization_aabb_top[start];
        io.NumRestAABB = mNumProcessRigidBody - start;
        io.MaxVariance = mMaxVariance;
        io.AddressCollisionInformation = &mDetectPair[0].AddressCollisionInformation[start];
        num_use_task++;
        temp_new_pair += max_pair_per_task;
        start += mNumRigidBodyPerTask[i];
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::detect_pair_function), num_use_task);
    mNumNewPair = mDetectPair[0].NumNewPair;
    for (u32 i = 1; i < num_use_task; i++) {
        nPhysics::SORTED_PAIR* current_store_new_pair = &mTemporaryContactPair[mNumNewPair];
        nPhysics::SORTED_PAIR* current_load_new_pair = mDetectPair[i].AddressNewPair;
        for (u32 j = 0; j < mDetectPair[i].NumNewPair; j++) {
            current_store_new_pair[j] = current_load_new_pair[j];
        }
        mNumNewPair += mDetectPair[i].NumNewPair;
    }
    if (mNumNewPair >= mMaxContactPair) {
        mNumNewPair = mMaxContactPair;
    }
    mStackMemory.pop(mDetectPair[0].AddressCollisionInformation);
    mStackMemory.pop(mQuantizeAABB[0].OutputQuantizationPhantomAABB);
    mStackMemory.pop(mQuantizeAABB[0].OutputQuantizationRigidBodyAABB);
}

void nPhysics::System::detect_collision_with_scroll() {
    u32 num_thread = 0;
    mDetectCollisionWithScroll[0].OutputNumNewPair = 0;
    const u32 num_rigid_body_per_thread = (((mNumRigidBody + mNumUseTask - 1) / mNumUseTask) + 3) & ~3;
    const u32 num_new_pair_space_per_thread = (((mMaxContactPair * 2 - mNumNewPair) / mNumUseTask) + 3) & ~3;
    u32 start = 0;
    for (u32 i = 0; i < mNumUseTask; i++) {
        nPhysics::IoSPU::DETECT_COLLISION_WITH_SCROLL& io = mDetectCollisionWithScroll[i];
        io.NumBatch = mNumRigidBody - start < num_rigid_body_per_thread ? mNumRigidBody - start : num_rigid_body_per_thread;
        if (io.NumBatch == 0) {
            break;
        }
        io.StartBatch = start;
        io.AddressRigidBodyAABB = mSetupRigidBody[0].OutputRigidBodyAABB + start;
        io.OutputGroundLayerRigidBodyID = mGroundLayerRigidBodyID + start;
        io.OutputNewPair = mTemporaryContactPair + mNumNewPair + i * num_new_pair_space_per_thread;
        io.AddressRigidBodyShapes = mTransformedRigidBodyShapes;
        io.AddressRigidBodyData = mCurrentRigidBodyData;
        io.AddressRigidBodyScrollContactInfo = mDetectCollisionWithScroll[0].AddressRigidBodyScrollContactInfo;
        io.AddressCollisionInformation = mCollisionInformation;
        io.MaxRigidBody = mMaxRigidBody;
        start += io.NumBatch;
        num_thread++;
    }
    sCollision::getInstance()->lockSystem();
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::detect_collision_with_scroll_function), num_thread);
    sCollision::getInstance()->unlockSystem();
    mNumGroundLayerRigidBody = mDetectCollisionWithScroll[0].OutputNumNewPair;
    for (u32 i = 0; i < mNumGroundLayerRigidBody; i++) {
        const u32 id = mGroundLayerRigidBodyID[i];
        mRigidBodyStatus[id].add_state(nPhysics::RIGID_BODY_STATUS::STATE_SCROLL);
    }
    mNumNewPair += mDetectCollisionWithScroll[0].OutputNumNewPair;
    for (u32 i = 1; i < num_thread; i++) {
        nPhysics::SORTED_PAIR* current_store_new_pair = mTemporaryContactPair + mNumNewPair;
        nPhysics::SORTED_PAIR* current_load_new_pair = mDetectCollisionWithScroll[i].OutputNewPair;
        for (u32 j = 0; j < mDetectCollisionWithScroll[i].OutputNumNewPair; j++) {
            current_store_new_pair[j] = current_load_new_pair[j];
        }
        u32* current_store_ground_layer_rigid_body_id = mGroundLayerRigidBodyID + mNumGroundLayerRigidBody;
        u32* current_load_ground_layer_rigid_body_id = mDetectCollisionWithScroll[i].OutputGroundLayerRigidBodyID;
        for (u32 j = 0; j < mDetectCollisionWithScroll[i].OutputNumNewPair; j++) {
            const u32 id = current_load_ground_layer_rigid_body_id[j];
            current_store_ground_layer_rigid_body_id[j] = id;
            mRigidBodyStatus[id].add_state(nPhysics::RIGID_BODY_STATUS::STATE_SCROLL);
        }
        mNumGroundLayerRigidBody += mDetectCollisionWithScroll[i].OutputNumNewPair;
        mNumNewPair += mDetectCollisionWithScroll[i].OutputNumNewPair;
    }
    if (mNumNewPair >= mMaxContactPair) {
        mNumNewPair = mMaxContactPair;
    }
}

void nPhysics::System::merge_pair() {
    if (mNumContactPair != 0) {
        const u32 num_new_pair_per_task = (mNumNewPair + mNumUseTask - 1) / mNumUseTask > 8 ? (mNumNewPair + mNumUseTask - 1) / mNumUseTask : 8;
        mMergePair[0].OutputNumEnablePair = mMergePair[0].OutputNumDisablePair = mMergePair[0].OutputNumNewPair = mMergePair[0].OutputStartOldPairIndex = 0;
        mTemporaryContactPair[mNumNewPair].setSearchKey(0xFFFFFFFFu);
        u32 num_merge_task = 0;
        for (u32 i = 0, start = 0; i < mNumUseTask; i++) {
            nPhysics::IoSPU::MERGE_PAIR& io = mMergePair[i];
            io.NumNewPair = mNumNewPair - start < num_new_pair_per_task ? mNumNewPair - start : num_new_pair_per_task;
            io.AddressNewPair = &mTemporaryContactPair[start];
            io.NumOldPair = mNumContactPair;
            io.AddressOldPair = mSortedContactPair;
            io.AddressDisableOldPair = mDisableContactPair;
            start += io.NumNewPair;
            num_merge_task++;
            if (io.NumNewPair == 0) {
                break;
            }
        }
        execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::merge_pair_function), num_merge_task);
        u32 num_add_new_pair = 0;
        u32 num_disable_pair = 0;
        {
            nPhysics::SORTED_PAIR* current_store_disable_old_pair = mDisableContactPair;
            nPhysics::SORTED_PAIR* current_load_disable_old_pair = mSortedContactPair;
            for (u32 i = 0; i < mMergePair[0].OutputStartOldPairIndex; i++) {
                current_store_disable_old_pair[i] = current_load_disable_old_pair[i];
            }
            num_disable_pair += mMergePair[0].OutputStartOldPairIndex;
        }
        for (u32 i = 0; i < num_merge_task; i++) {
            nPhysics::SORTED_PAIR* current_store_disable_old_pair = mDisableContactPair + num_disable_pair;
            nPhysics::SORTED_PAIR* current_load_disable_old_pair = mMergePair[i].AddressDisableOldPair + mMergePair[i].OutputStartOldPairIndex;
            for (u32 j = 0; j < mMergePair[i].OutputNumDisablePair; j++) {
                current_store_disable_old_pair[j] = current_load_disable_old_pair[j];
            }
            num_disable_pair += mMergePair[i].OutputNumDisablePair;
            num_add_new_pair += mMergePair[i].OutputNumNewPair;
        }
        mNumDisablePair = num_disable_pair;
        if (num_disable_pair > num_add_new_pair) {
            const u32 num_copy_pair = num_disable_pair - num_add_new_pair;
            nPhysics::SORTED_PAIR* current_store_disable_old_pair = mSortedContactPair + mNumContactPair - num_copy_pair;
            nPhysics::SORTED_PAIR* current_load_disable_old_pair = mDisableContactPair + num_add_new_pair;
            for (u32 j = 0; j < num_copy_pair; j++) {
                current_store_disable_old_pair[j] = current_load_disable_old_pair[j];
            }
        } else if (num_disable_pair < num_add_new_pair) {
            const u32 num_copy_pair = num_add_new_pair - num_disable_pair;
            nPhysics::SORTED_PAIR* current_store_disable_old_pair = mDisableContactPair + num_disable_pair;
            nPhysics::SORTED_PAIR* current_load_disable_old_pair = mSortedContactPair + mNumContactPair;
            for (u32 j = 0; j < num_copy_pair; j++) {
                current_store_disable_old_pair[j] = current_load_disable_old_pair[j];
            }
        }
    } else {
        nPhysics::SORTED_PAIR* current_store_disable_old_pair = mDisableContactPair;
        nPhysics::SORTED_PAIR* current_load_disable_old_pair = mSortedContactPair;
        for (u32 i = 0; i < mNumNewPair; i++) {
            current_store_disable_old_pair[i] = current_load_disable_old_pair[i];
        }
        const u32 num_new_pair_per_task = (mNumNewPair + mNumUseTask - 1) / mNumUseTask;
        for (u32 i = 0, start = 0; i < mNumUseTask; i++) {
            mMergePair[i].NumNewPair = mNumNewPair - start < num_new_pair_per_task ? mNumNewPair - start : num_new_pair_per_task;
            mMergePair[i].AddressNewPair = &mTemporaryContactPair[start];
            mMergePair[i].OutputNumNewPair = mMergePair[i].NumNewPair;
            start += mMergePair[i].NumNewPair;
        }
    }
}

void nPhysics::System::detect_collision_pair() {
    u32 num_thread = 0;
    if (mNumUseTask != 0) {
        const f32 step_scale = 60.0f / mRealStepPerSecond;
        const f32 t0 = step_scale * mInstance->mNormalSeparateLimit;
        const f32 t1 = step_scale * mInstance->mTangentSeparateLimit;
        const f32 t2 = step_scale * mInstance->mDistanceSeparateLimit;
        u32 start = 0;
        u32 stock_start = 0;
        for (; num_thread < mNumUseTask; num_thread++) {
            const u32 i = num_thread;
            nPhysics::IoSPU::DETECT_COLLISION_PAIR& io = mDetectCollisionPair[i];
            io.AddressContactPair = mContactPair;
            io.AddressPair = &mSortedContactPair[start];
            io.AddressNewPair = mMergePair[i].AddressNewPair;
            io.NumPair = mMergePair[i].NumNewPair;
            io.AddressStockPair = &mDisableContactPair[stock_start];
            io.NumStockPair = mMergePair[i].OutputNumNewPair;
            io.AddressRigidBodyShapes = mTransformedRigidBodyShapes;
            io.AddressRigidBodyScrollContactInfo = mDetectCollisionWithScroll[0].AddressRigidBodyScrollContactInfo;
            io.AddressPreservedRigidBodyData = mPreservedRigidBodyData;
            io.MaxRigidBody = mMaxRigidBody;
            io.MaxMaterial = mMaxMaterial;
            io.ContactUpdateParameter.NormalSeparateLimit = t0;
            io.ContactUpdateParameter.TangentSeparateLimit = t1;
            io.ContactUpdateParameter.DistanceLimit = t2;
            io.ContactUpdateParameter.reserve = 0.0f;
            if (io.NumPair == 0) {
                break;
            }
            stock_start += mMergePair[i].OutputNumNewPair;
            start += io.NumPair;
        }
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::detect_collision_pair_function), num_thread);
    mNumContactPair = mNumNewPair;
}

void nPhysics::System::split_constraint() {
    u32 t0 = mMaxConstraint;
    u32 t1 = mNumUseTask;
    mSplitConstraint.NumBatchOrderedPairID = ((((mMaxContactPair * 2u) + 4u) / t1) + 15u) & 0xFFFFFFF0u;
    mSplitConstraint.NumBatchOrderedConstraintID = ((((t0 * 2u) + 4u) / t1) + 15u) & 0xFFFFFFF0u;
    mSplitConstraint.AddressRigidBodyLink = mNextRigidBodyLink;
    mSplitConstraint.AddressNumRigidBodyLink = mNumNextRigidBodyLink;
    mSplitConstraint.AddressContactPair = mContactPair;
    mSplitConstraint.OutputOrderedPairID = static_cast<nPhysics::ORDERED_ID*>(mStackMemory.push(t1 * ((((((mMaxContactPair * 2u) + 4u) / t1) * 8u) + 120u) & 0xFFFFFF80u), 128u));
    mSplitConstraint.OutputNumPairIDPerBlock = static_cast<u32*>(mStackMemory.push(3072u, 128u));
    mSplitConstraint.OutputNumOrderedPairID = static_cast<u32*>(mStackMemory.push(((t1 * 4u) + 127u) & 0xFFFFFF80u, 128u));
    mSplitConstraint.NumPair = mNumContactPair;
    mSplitConstraint.AddressPair = mSortedContactPair;
    mSplitConstraint.NumDisablePair = 0;
    mSplitConstraint.OutputOrderedConstraintID = static_cast<nPhysics::ORDERED_ID*>(mStackMemory.push(t1 * ((((((t0 * 2u) + 4u) / t1) * 8u) + 120u) & 0xFFFFFF80u), 128u));
    mSplitConstraint.OutputNumConstraintIDPerBlock = static_cast<u32*>(mStackMemory.push(3072u, 128u));
    mSplitConstraint.OutputNumOrderedConstraintID = static_cast<u32*>(mStackMemory.push(((t1 * 4u) + 127u) & 0xFFFFFF80u, 128u));
    mSplitConstraint.AddressConstraintHeader = mConstraintHeader;
    mSplitConstraint.NumConstraint = mNumConstraint;
    mSplitConstraint.OutputNumBlockPerPhase = mNumBlockPerPhase;
    mSplitConstraint.AddressRigidBodyData = nullptr;
    mSplitConstraint.AddressGroundLayerRigidBodyID = mGroundLayerRigidBodyID;
    mSplitConstraint.AddressRigidBodyLayer = mRigidBodyLayer;
    mSplitConstraint.AddressProfiler = nullptr;
    mSplitConstraint.NumGroundLayerRigidBody = mNumGroundLayerRigidBody;
    mSplitConstraint.NumUseSPU = mNumUseTask;
    mSplitConstraint.MaxConstraint = mMaxConstraint;
    mSplitConstraint.MaxRigidBody = mMaxRigidBody;
    mSplitConstraint.MaxMaterial = mMaxMaterial;
    mSplitConstraint.MaxContactPair = mMaxContactPair;
}

void nPhysics::System::calculate_island() {
    mCalculateIsland.AddressPair = mSortedContactPair;
    mCalculateIsland.NumPair = mNumContactPair;
    mCalculateIsland.AddressConstraintHeader = mConstraintHeader;
    mCalculateIsland.NumConstraint = mNumConstraint;
    mCalculateIsland.MaxRigidBody = mMaxRigidBody;
    mCalculateIsland.MaxMaterial = mMaxMaterial;
    mCalculateIsland.NumRigidBody = mNumProcessRigidBody;
    mCalculateIsland.AddressRigidBodyID = mProcessRigidBodyID;
    mCalculateIsland.AddressIslandIndexOfRigidBody = mIslandIndexOfRigidBody;
    mCalculateIsland.AddressIsland = &mIsland[0];
    mCalculateIsland.NumIsland = mNumIsland;
    mCalculateIsland.OutputNumIsland = 0;
}

__attribute__((weak)) void nPhysics::System::solve_constraint() {
    DDON_STUB("nPhysics::System::solve_constraint")
    /* stub */
}

void nPhysics::System::update_rigid_body() {
    nPhysics::UPDATE_RIGID_BODY_CONFIG config;
    config.setLinearExtraDamping(mLinearExtraDamping);
    config.setLinearExtraDampingRange2(mLinearExtraDampingRange2);
    config.setAngularExtraDamping(mAngularExtraDamping);
    config.setAngularExtraDampingRange2(mAngularExtraDampingRange2);
    config.setLinearSleepRange2(mLinearSleepRange2);
    config.setAngularSleepRange2(mAngularSleepRange2);
    config.setWakeupPosition(mWakeupPosition);
    config.setWakeupRotation(mWakeupRotation);
    u32 num_use_task = 0;
    for (u32 start = 0, i = 0; i < mNumUseTask; i++) {
        if (mNumRigidBodyPerTask[i] == 0) {
            break;
        }
        nPhysics::IoSPU::UPDATE_RIGID_BODY &io = mUpdateRigidBody[i];
        io.AddressRigidBodyData = mCurrentRigidBodyData;
        io.AddressDeltaVelocity = mSolveConstraint[0].AddressDeltaVelocity;
        io.AddressRigidBodyInformation = mRigidBodyInformation;
        io.AddressRigidBodyStatus = mRigidBodyStatus;
        io.AddressRigidBodyID = mProcessRigidBodyID;
        io.AddressRigidBodyLayer = mRigidBodyLayer;
        io.AddressProfiler = nullptr;
        io.StartBatch = start;
        io.NumBatch = mNumRigidBodyPerTask[i];
        io.MaxRigidBody = mMaxRigidBody + 1;
        io.Config = config;
        io.AddressIslandIndexOfRigidBody = mIslandIndexOfRigidBody;
        io.AddressIslandStatus = mIslandStatus[i];
        num_use_task++;
        start += mNumRigidBodyPerTask[i];
    }
    execute_same_job(static_cast<MT_MFUNC32>(&nPhysics::System::update_rigid_body_function), num_use_task);
    for (u32 i = 1; i < num_use_task; i++) {
        for (u32 j = 0; j < mCalculateIsland.OutputNumIsland; j++) {
            mIslandStatus[0][j] |= mIslandStatus[i][j];
        }
    }
    for (u32 i = 0; i < mCalculateIsland.OutputNumIsland; i++) {
        mIsland[i].mStatus &= ~nPhysics::ISLAND::STATE_SLEEP;
        if (!(mIslandStatus[0][i] & nPhysics::ISLAND::STATE_ACTIVE)) {
            if (mIsland[i].mAggressiveSleepCount < mSleepStartCount) {
                mIsland[i].mAggressiveSleepCount++;
            } else {
                mIsland[i].mStatus |= nPhysics::ISLAND::STATE_SLEEP;
            }
        }
    }
    for (u32 i = 0; i < mNumRigidBody; i++) {
        const u32 rigid_body_id = mRigidBodyID.get_valid_id_top()[i];
        const u32 island_index = static_cast<u8>(mIslandIndexOfRigidBody[rigid_body_id]);
        if (island_index == 0xff) {
            const nPhysics::RIGID_BODY_INFORMATION &information = mRigidBodyInformation[rigid_body_id];
            if (information.AggressiveSleepCount < mSleepStartCount) {
                continue;
            }
        } else if (!(mIsland[island_index].mStatus & nPhysics::ISLAND::STATE_SLEEP)) {
            continue;
        }
        mRigidBodyInstance[rigid_body_id].sleepSystem();
    }
}

