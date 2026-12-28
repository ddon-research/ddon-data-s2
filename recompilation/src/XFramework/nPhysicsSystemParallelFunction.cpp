// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <sce_atomic.h>
#include <string.h>
#include <ymath.h>
#include "nPhysicsSystem.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDebug.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#include "nPhysicsBarrier.h"
#include "nPhysicsCallback.h"
#include "nPhysicsCollision.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsConstraintSolver.h"
#include "nPhysicsEventCollision.h"
#include "nPhysicsIDArray.h"
#include "nPhysicsIsland.h"
#include "nPhysicsIslandFactory.h"
#include "nPhysicsList.h"
#include "nPhysicsListenerCollision.h"
#include "nPhysicsLockFreePipe.h"
#include "nPhysicsMathMatrix.h"
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsPhantom.h"
#include "nPhysicsPower.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSPU.h"
#include "nPhysicsShape.h"
#include "nPhysicsShapes.h"
#include "nPhysicsStackMemory.h"
#include "nPhysicsStruct.h"
#include "sCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void nPhysics::System::sync_rigid_body_function(const u32 index) {
    DDON_STUB("nPhysics::System::sync_rigid_body_function")
    /* stub */
}

__attribute__((weak)) void nPhysics::System::setup_rigid_body_function(const u32 index) {
    DDON_STUB("nPhysics::System::setup_rigid_body_function")
    /* stub */
}

void nPhysics::System::calculate_variance_function(const u32 index) {
    nPhysics::IoSPU::CALCULATE_VARIANCE& io = mCalculateVariance[index];
    nPhysics::Math::Vector3 power_sum;
    nPhysics::Math::Vector3 sum;
    power_sum.clear();
    sum.clear();
    const u32 num_aabb = io.getNumRigidBody();
    const nPhysics::AABB* __restrict aabb_top = io.getAddressRigidBodyAABB();
    for (u32 i = 0; i < num_aabb; i++) {
        const nPhysics::Math::Vector3 center = aabb_top[i].get_center();
        power_sum += center * center;
        sum += center;
    }
    io.PowerSum = power_sum;
    io.Sum = sum;
}

void nPhysics::System::quantize_aabb_function(const u32 index) {
    if (mQuantizeAABB[index].MaxVariance != 2) {
        if (mQuantizeAABB[index].MaxVariance == 1) {
            this->::nPhysics::System::quantize_aabb_function<1>(mQuantizeAABB[index]);
        } else {
            if (mQuantizeAABB[index].MaxVariance == 0) {
                this->::nPhysics::System::quantize_aabb_function<0>(mQuantizeAABB[index]);
            } else {
                ::MtDebug::mInstance.abort("quantize aabb function variance error = %d.\n", mQuantizeAABB[index].MaxVariance);
            }
        }
    } else {
        this->::nPhysics::System::quantize_aabb_function<2>(mQuantizeAABB[index]);
    }
}

void nPhysics::System::detect_phantom_pair_function(const u32 index) {
    if (mDetectPhantomPair[index].MaxVariance != 2) {
        if (mDetectPhantomPair[index].MaxVariance == 1) {
            this->::nPhysics::System::detect_phantom_pair_function<1>(mDetectPhantomPair[index]);
        } else {
            if (mDetectPhantomPair[index].MaxVariance == 0) {
                this->::nPhysics::System::detect_phantom_pair_function<0>(mDetectPhantomPair[index]);
            } else {
                ::MtDebug::mInstance.abort("detect phantom pair function variance error = %d.\n", mDetectPhantomPair[index].MaxVariance);
            }
        }
    } else {
        this->::nPhysics::System::detect_phantom_pair_function<2>(mDetectPhantomPair[index]);
    }
}

void nPhysics::System::detect_pair_function(const u32 index) {
    if (mDetectPair[index].MaxVariance != 2) {
        if (mDetectPair[index].MaxVariance == 1) {
            this->::nPhysics::System::detect_pair_function<1>(mDetectPair[index]);
        } else {
            if (mDetectPair[index].MaxVariance == 0) {
                this->::nPhysics::System::detect_pair_function<0>(mDetectPair[index]);
            } else {
                ::MtDebug::mInstance.abort("detect pair function variance error = %d.\n", mDetectPair[index].MaxVariance);
            }
        }
    } else {
        this->::nPhysics::System::detect_pair_function<2>(mDetectPair[index]);
    }
}

void nPhysics::System::detect_collision_with_scroll_function(const u32 index) {
    nPhysics::IoSPU::DETECT_COLLISION_WITH_SCROLL& io = mDetectCollisionWithScroll[index];
    nPhysics::AABB* __restrict aabb_top = io.AddressRigidBodyAABB;
    nPhysics::SORTED_PAIR* __restrict pair_top = io.OutputNewPair;
    u32* __restrict ground_layer_rigid_body_id_top = io.OutputGroundLayerRigidBodyID;
    nPhysics::CONTACT_INFO* __restrict scroll_contact_info_top = io.AddressRigidBodyScrollContactInfo;
    nPhysics::SHAPES* __restrict rigid_body_shapes_top = io.AddressRigidBodyShapes;
    u32 num_scroll_pair = 0;
    for (u32 i = 0; i < io.NumBatch; i++) {
        const nPhysics::AABB& aabb = aabb_top[i];
        const u32 rigid_body_id = aabb.get_id();
        volatile nPhysics::CONTACT_INFO* __restrict scroll_contact_info = &scroll_contact_info_top[rigid_body_id * 4];
        for (u32 j = 0; j < 4; j++) {
            scroll_contact_info[j].Distance = 10000.0f;
        }
        if ((aabb.get_status() & (nPhysics::RIGID_BODY_STATUS::STATE_OUTSIDE_AREA | nPhysics::RIGID_BODY_STATUS::STATE_FIXED | nPhysics::RIGID_BODY_STATUS::STATE_KEY_FRAME | nPhysics::RIGID_BODY_STATUS::STATE_DISABLE)) != 0) {
            continue;
        }
        if ((aabb.get_status() & nPhysics::RIGID_BODY_STATUS::STATE_SLEEP) != 0) {
            if ((aabb.get_status() & nPhysics::RIGID_BODY_STATUS::STATE_SCROLL) != 0) {
                const u32 scroll_id = io.MaxRigidBody;
                nPhysics::SORTED_PAIR& pair = pair_top[num_scroll_pair];
                u32& ground_layer_rigid_body_id = ground_layer_rigid_body_id_top[num_scroll_pair];
                pair.set_contact_pair(0xFFFFFFFFu);
                pair.set_num_contact(0);
                pair.setSearchKey((rigid_body_id << 16) | scroll_id);
                pair.set_rigid_body_id1(rigid_body_id);
                pair.set_rigid_body_id2(scroll_id);
                pair.set_rigid_body_status1(aabb.get_status());
                pair.set_rigid_body_status2(nPhysics::RIGID_BODY_STATUS::STATE_FIXED | nPhysics::RIGID_BODY_STATUS::STATE_SLEEP);
                ground_layer_rigid_body_id = rigid_body_id;
                num_scroll_pair++;
            }
        } else if ((aabb.get_status() & nPhysics::RIGID_BODY_STATUS::STATE_AGGRESSIVE_SLEEP) != 0) {
            if ((aabb.get_status() & nPhysics::RIGID_BODY_STATUS::STATE_SCROLL) != 0) {
                const u32 scroll_id = io.MaxRigidBody;
                nPhysics::SORTED_PAIR& pair = pair_top[num_scroll_pair];
                u32& ground_layer_rigid_body_id = ground_layer_rigid_body_id_top[num_scroll_pair];
                pair.set_contact_pair(0xFFFFFFFFu);
                pair.set_num_contact(0);
                pair.setSearchKey((rigid_body_id << 16) | scroll_id);
                pair.set_rigid_body_id1(rigid_body_id);
                pair.set_rigid_body_id2(scroll_id);
                pair.set_rigid_body_status1(aabb.get_status());
                pair.set_rigid_body_status2(nPhysics::RIGID_BODY_STATUS::STATE_FIXED | nPhysics::RIGID_BODY_STATUS::STATE_AGGRESSIVE_SLEEP);
                ground_layer_rigid_body_id = rigid_body_id;
                num_scroll_pair++;
            }
        } else {
            const u32 scroll_type = rigid_body_shapes_top[rigid_body_id].get_scroll_type();
            const u32 scroll_filter = rigid_body_shapes_top[rigid_body_id].get_scroll_filter();
            sCollision::Param parameter(scroll_type, scroll_filter, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
            sCollision::getInstance()->originalScrCollision(MtGeomAABB(aabb), parameter, this, static_cast<sCollision::CONTACT_CALLBACK_ORGFUNC>(&nPhysics::System::collide_vs_scroll), rigid_body_id);
            if (scroll_contact_info[0].Distance <= 0.0f) {
                const u32 scroll_id = io.MaxRigidBody;
                nPhysics::SORTED_PAIR& pair = pair_top[num_scroll_pair];
                u32& ground_layer_rigid_body_id = ground_layer_rigid_body_id_top[num_scroll_pair];
                pair.set_contact_pair(0xFFFFFFFFu);
                pair.set_num_contact(0);
                pair.setSearchKey((rigid_body_id << 16) | scroll_id);
                pair.set_rigid_body_id1(rigid_body_id);
                pair.set_rigid_body_id2(scroll_id);
                pair.set_rigid_body_status1(aabb.get_status());
                pair.set_rigid_body_status2(nPhysics::RIGID_BODY_STATUS::STATE_FIXED);
                ground_layer_rigid_body_id = rigid_body_id;
                num_scroll_pair++;
            }
        }
    }
    io.OutputNumNewPair = num_scroll_pair;
}

void nPhysics::System::merge_pair_function(const u32 index) {
    nPhysics::IoSPU::MERGE_PAIR& merge_pair = mMergePair[index];
    const u32 num_new_pair = merge_pair.NumNewPair;
    const u32 num_old_pair = merge_pair.NumOldPair;
    nPhysics::SORTED_PAIR* __restrict new_pair_top = merge_pair.AddressNewPair;
    nPhysics::SORTED_PAIR* __restrict old_pair_top = merge_pair.AddressOldPair;
    u32 new_pair_index = 0;
    u32 enable_pair_index = 0;
    u32 disable_pair_index = 0;
    u32 start_old_pair_index = 0;
    const u32 top_new_pair_key = new_pair_top[0].getSearchKey();
    for (u32 i = 0; i < num_old_pair; i++) {
        const nPhysics::SORTED_PAIR& old_pair = old_pair_top[i];
        const u32 old_pair_key = old_pair.getSearchKey();
        if (top_new_pair_key <= old_pair_key) {
            break;
        }
        start_old_pair_index++;
    }
    u32 current_old_pair_index = start_old_pair_index;
    nPhysics::SORTED_PAIR* __restrict disable_old_pair_top = merge_pair.AddressDisableOldPair + start_old_pair_index;
    for (u32 i = 0; i < num_new_pair; i++) {
        nPhysics::SORTED_PAIR& new_pair = new_pair_top[i];
        const u32 new_pair_key = new_pair.getSearchKey();
        bool exist = false;
        while (current_old_pair_index < num_old_pair) {
            const nPhysics::SORTED_PAIR& old_pair = old_pair_top[current_old_pair_index];
            const u32 old_pair_key = old_pair.getSearchKey();
            if (old_pair_key > new_pair_key) {
                break;
            }
            if (old_pair_key == new_pair_key) {
                enable_pair_index++;
                current_old_pair_index++;
                new_pair.merge_old_pair(old_pair);
                exist = true;
                break;
            }
            disable_old_pair_top[disable_pair_index] = old_pair;
            disable_pair_index++;
            current_old_pair_index++;
        }
        if (!exist) {
            new_pair_index++;
        }
    }
    const nPhysics::SORTED_PAIR& new_pair = new_pair_top[num_new_pair];
    const u32 new_pair_key = new_pair.getSearchKey();
    while (current_old_pair_index < num_old_pair) {
        const nPhysics::SORTED_PAIR& old_pair = old_pair_top[current_old_pair_index];
        const u32 old_pair_key = old_pair.getSearchKey();
        if (old_pair_key >= new_pair_key) {
            break;
        }
        disable_old_pair_top[disable_pair_index] = old_pair;
        disable_pair_index++;
        current_old_pair_index++;
    }
    merge_pair.OutputNumNewPair = new_pair_index;
    merge_pair.OutputNumEnablePair = enable_pair_index;
    merge_pair.OutputNumDisablePair = disable_pair_index;
    merge_pair.OutputStartOldPairIndex = start_old_pair_index;
}

void nPhysics::System::detect_collision_pair_function(const u32 index) {
    nPhysics::IoSPU::DETECT_COLLISION_PAIR& io = mDetectCollisionPair[index];
    if (io.NumPair == 0) {
        return;
    }
    const nPhysics::SHAPES* __restrict shapes_top = io.AddressRigidBodyShapes;
    const nPhysics::CONTACT_INFO* __restrict scroll_contact_info_top = io.AddressRigidBodyScrollContactInfo;
    const nPhysics::RIGID_BODY_DATA* __restrict preserved_rigid_body_data_top = io.AddressPreservedRigidBodyData;
    const nPhysics::SORTED_PAIR* __restrict input_pair_top = io.AddressNewPair;
    nPhysics::SORTED_PAIR* __restrict output_pair_top = io.AddressPair;
    nPhysics::CONTACT_PAIR* __restrict contact_pair_top = io.AddressContactPair;
    const nPhysics::SORTED_PAIR* __restrict stock_pair = io.AddressStockPair;
    for (u32 i = 0; i < io.NumPair; i++) {
        nPhysics::SORTED_PAIR pair = input_pair_top[i];
        if (pair.get_contact_pair() == 0xffffffffu) {
            contact_pair_top[stock_pair->get_contact_pair()].clear();
            pair.set_contact_pair(stock_pair->get_contact_pair());
            pair.clear_keep_count();
            pair.set_num_contact(0);
            stock_pair++;
        }
        if ((pair.get_rigid_body_status1() & pair.get_rigid_body_status2() & nPhysics::RIGID_BODY_STATUS::STATE_SLEEP) != 0) {
            output_pair_top[i] = pair;
            continue;
        }
        const u32 rigid_body_id1 = pair.get_rigid_body_id1();
        const u32 rigid_body_id2 = pair.get_rigid_body_id2();
        const nPhysics::SHAPES& shapes1 = shapes_top[rigid_body_id1];
        const nPhysics::SHAPES& shapes2 = shapes_top[rigid_body_id2];
        const nPhysics::RIGID_BODY_DATA& next_rigid_body_data1 = preserved_rigid_body_data_top[rigid_body_id1 * 2 + 1];
        const nPhysics::RIGID_BODY_DATA& next_rigid_body_data2 = preserved_rigid_body_data_top[rigid_body_id2 * 2 + 1];
        nPhysics::CONTACT_PAIR& contact_pair = contact_pair_top[pair.get_contact_pair()];
        contact_pair.set_num_contact(pair.get_num_contact());
        contact_pair.set_rigid_body_id1(rigid_body_id1);
        contact_pair.set_rigid_body_id2(rigid_body_id2);
        if ((pair.get_rigid_body_status1() & pair.get_rigid_body_status2() & nPhysics::RIGID_BODY_STATUS::STATE_AGGRESSIVE_SLEEP) != 0) {
            contact_pair.update(next_rigid_body_data1, next_rigid_body_data2, io.ContactUpdateParameter);
        } else if (io.MaxRigidBody > rigid_body_id2) {
            // workaround
            auto t2 = [](const nPhysics::SHAPES& shapes1, const nPhysics::SHAPES& shapes2) -> nPhysics::CONTACT_INFO {
                nPhysics::CONTACT_INFO contact_info;
                contact_info.Distance = 10000.0f;
                if (((shapes1.Status | shapes2.Status) & nPhysics::RIGID_BODY_STATUS::STATE_CCD) != 0) {
                    for (u32 j = 0; j < shapes1.NumShape; j++) {
                        const nPhysics::SHAPE shape1 = shapes1.Shape[j].move(-shapes1.get_velocity());
                        for (u32 k = 0; k < shapes2.NumShape; k++) {
                            const nPhysics::SHAPE shape2 = shapes2.Shape[k].move(-shapes2.get_velocity());
                            nPhysics::CONTACT_INFO info;
                            if (nPhysics::Collision::ContactXenoCollide(shape1, shapes1.get_velocity(), shape2, shapes2.get_velocity(), info) && info.Distance < contact_info.Distance) {
                                contact_info = info;
                                const u32 t0 = shapes1.Shape[j].get_material_no();
                                const u32 t1 = shapes2.Shape[k].get_material_no();
                                contact_info.MaterialNo1 = t0;
                                contact_info.MaterialNo2 = t1;
                            }
                        }
                    }
                } else {
                    for (u32 j = 0; j < shapes1.NumShape; j++) {
                        const nPhysics::SHAPE& shape1 = shapes1.Shape[j];
                        for (u32 k = 0; k < shapes2.NumShape; k++) {
                            nPhysics::CONTACT_INFO info;
                            if (nPhysics::Collision::Closest(shape1, shapes2.Shape[k], info) && info.Distance < contact_info.Distance) {
                                contact_info = info;
                                const u32 t0 = shape1.get_material_no();
                                const u32 t1 = shapes2.Shape[k].get_material_no();
                                contact_info.MaterialNo1 = t0;
                                contact_info.MaterialNo2 = t1;
                            }
                        }
                    }
                }
                return contact_info;
            };
            nPhysics::CONTACT_INFO contact_info = t2(shapes1, shapes2);
            if (contact_info.Distance <= 0.0f) {
                contact_pair.update(next_rigid_body_data1, next_rigid_body_data2, io.ContactUpdateParameter);
                contact_pair.add_contact(next_rigid_body_data1, next_rigid_body_data2, contact_info, io.ContactUpdateParameter);
                contact_pair.set_material_no1(contact_info.MaterialNo1);
                contact_pair.set_material_no2(contact_info.MaterialNo2);
                contact_pair.increment_contact_keep_count();
            } else {
                contact_pair.clear();
                io.OutputDisablePairCount++;
            }
        } else {
            const nPhysics::CONTACT_INFO* __restrict scroll_contact_info = &scroll_contact_info_top[rigid_body_id1 * 4];
            if (scroll_contact_info->Distance <= 0.0f) {
                contact_pair.update(next_rigid_body_data1, next_rigid_body_data2, io.ContactUpdateParameter);
                contact_pair.set_material_no1(scroll_contact_info->MaterialNo1);
                contact_pair.set_material_no2(scroll_contact_info->MaterialNo2 + io.MaxRigidBody);
                for (u32 j = 0; j < 4; j++) {
                    if (scroll_contact_info[j].Distance > 0.0f) {
                        break;
                    }
                    contact_pair.add_contact(next_rigid_body_data1, next_rigid_body_data2, scroll_contact_info[j], io.ContactUpdateParameter);
                }
                contact_pair.increment_contact_keep_count();
            } else {
                contact_pair.clear();
                io.OutputDisablePairCount++;
            }
        }
        pair.set_num_contact(contact_pair.get_num_contact());
        output_pair_top[i] = pair;
    }
}

__attribute__((weak)) void nPhysics::System::split_constraint_function(const u32 index) {
    DDON_STUB("nPhysics::System::split_constraint_function")
    /* stub */
}

void nPhysics::System::calculate_island_function(const u32) {
    nPhysics::IoSPU::CALCULATE_ISLAND& io = mCalculateIsland;
    nPhysics::ISLAND_FACTORY island_factory(io.AddressIslandIndexOfRigidBody, io.MaxRigidBody, io.MaxMaterial);
    for (u32 i = 0; i < io.NumConstraint; i++) {
        const nPhysics::CONSTRAINT_HEADER& constraint = io.AddressConstraintHeader[i];
        const u32 id1 = constraint.RigidBodyID1;
        const u32 id2 = constraint.RigidBodyID2;
        island_factory.assign(id1, id2);
    }
    for (u32 i = 0; i < io.NumPair; i++) {
        const nPhysics::SORTED_PAIR& pair = io.AddressPair[i];
        const u32 id1 = pair.get_rigid_body_id1();
        const u32 id2 = pair.get_rigid_body_id2();
        island_factory.assign(id1, id2);
    }
    u32 num_island = 0;
    memset(mCurrentIslandHash, 0, 256 * sizeof(u32));
    memset(mIslandIndexTable, 0xff, 256 * sizeof(u32));
    for (u32 i = 0; i < io.NumRigidBody; i++) {
        const u32 id = io.AddressRigidBodyID[i];
        u32& island_index = io.AddressIslandIndexOfRigidBody[id];
        if (island_index == 0xffffffff) {
            island_index = 255;
        } else {
            const u32 island_id = island_factory.mForwardIslandLink[island_index];
            if (mIslandIndexTable[island_id] == 0xffffffff) {
                mIslandIndexTable[island_id] = num_island++;
            }
            island_index = mIslandIndexTable[island_id];
            u32& island_hash = mCurrentIslandHash[island_index];
            island_hash += (id + 1) * 0xab5;
        }
    }
    memset(mMergeIslandTable, 0xff, (num_island * 4 + 12) & ~15);
    u32 start = 0;
    for (u32 i = 0; i < num_island; i++) {
        bool first_flag = true;
        for (u32 j = start; j < io.NumIsland; j++) {
            if (mCurrentIslandHash[i] == mTemporaryIsland[j].mHash) {
                if (first_flag) {
                    start++;
                }
                mMergeIslandTable[i] = j;
                break;
            }
            first_flag = false;
        }
    }
    nPhysics::ISLAND* island = io.AddressIsland;
    for (u32 i = 0; i < num_island; i++) {
        if (mMergeIslandTable[i] == 0xffffffff) {
            island[i].clear();
            island[i].mHash = mCurrentIslandHash[i];
        } else {
            *static_cast<__m128*>(static_cast<void*>(&island[i])) = *static_cast<const __m128*>(static_cast<const void*>(&mTemporaryIsland[mMergeIslandTable[i]]));
            island[i].increment_stationary_count();
        }
    }
    io.OutputNumIsland = num_island;
}

__attribute__((weak)) void nPhysics::System::solve_constraint_function(const u32 index) {
    DDON_STUB("nPhysics::System::solve_constraint_function")
    /* stub */
}

void nPhysics::System::update_rigid_body_function(const u32 index) {
    nPhysics::IoSPU::UPDATE_RIGID_BODY& io = mUpdateRigidBody[index];
    const u32* __restrict id_top = io.AddressRigidBodyID + io.StartBatch;
    const u32* __restrict island_index_top = io.AddressIslandIndexOfRigidBody;
    nPhysics::CURRENT_RIGID_BODY_DATA* __restrict data_top = io.AddressRigidBodyData;
    const nPhysics::DELTA_VELOCITY* __restrict delta_velocity_top = io.AddressDeltaVelocity;
    nPhysics::RIGID_BODY_INFORMATION* __restrict information_top = io.AddressRigidBodyInformation;
    nPhysics::RIGID_BODY_STATUS* __restrict status_top = io.AddressRigidBodyStatus;
    u32* __restrict island_status_top = io.AddressIslandStatus;
    memset(island_status_top, 0, sizeof(mIslandStatus[0]));
    for (u32 i = 0; i < io.NumBatch; i++) {
        const u32 rigid_body_id = id_top[i];
        const u32 island_index = island_index_top[rigid_body_id];
        nPhysics::CURRENT_RIGID_BODY_DATA& data = data_top[rigid_body_id];
        const nPhysics::DELTA_VELOCITY& delta_velocity = delta_velocity_top[rigid_body_id];
        nPhysics::RIGID_BODY_INFORMATION& information = information_top[rigid_body_id];
        nPhysics::RIGID_BODY_STATUS& status = status_top[rigid_body_id];
        data.update(delta_velocity, information, status, io.Config);
        if (!status.check_state(nPhysics::RIGID_BODY_STATUS::STATE_AGGRESSIVE_SLEEP)) {
            island_status_top[island_index] |= 1;
        }
    }
}

void nPhysics::System::callback_collision(const u32) {
    for (;;) {
        const s32 index = ::sceAtomicAdd32(&mJobIndex[0], 1);
        if (static_cast<u32>(index) >= mNumContactPair) {
            break;
        }
        nPhysics::SORTED_PAIR& pair = mSortedContactPair[index];
        const nPhysics::CONTACT_PAIR& contact_pair = mContactPair[pair.get_contact_pair()];
        const u32 id1 = pair.get_rigid_body_id1();
        const u32 id2 = pair.get_rigid_body_id2();
        const nPhysics::RIGID_BODY_DATA& data1 = mCurrentRigidBodyData[id1];
        const nPhysics::RIGID_BODY_DATA& data2 = mCurrentRigidBodyData[id2];
        if (contact_pair.get_num_contact() == 0) {
            continue;
        }
        nPhysics::RigidBody* __restrict rigid_body1 = &mRigidBodyInstance[id1];
        nPhysics::RigidBody* __restrict rigid_body2 = nullptr;
        if (id2 < mMaxRigidBody) {
            rigid_body2 = &mRigidBodyInstance[id2];
        }
        if (pair.is_new_pair()) {
            {
                nPhysics::Listener::Collision::COLLIDE_EVENT event(data1, data2);
                event.mPair = &pair;
                event.mContactPair = &contact_pair;
                event.mRigidBody1 = rigid_body1;
                event.mRigidBody2 = rigid_body2;
                if (rigid_body1->mCollisionListener2 != nullptr) {
                    rigid_body1->mCollisionListener2->callbackCollide(event);
                }
                if (rigid_body2 != nullptr && rigid_body2->mCollisionListener2 != nullptr) {
                    rigid_body2->mCollisionListener2->callbackCollide(event);
                }
            }
            {
                nPhysics::Event::Collide event(data1, data2);
                event.mPair = &pair;
                event.mContactPair = &contact_pair;
                event.mRigidBody1 = rigid_body1;
                event.mRigidBody2 = rigid_body2;
                if (rigid_body1->mCollideFunction != nullptr) {
                    (rigid_body1->mCollisionListener->*rigid_body1->mCollideFunction)(event);
                }
                if (rigid_body2 != nullptr && rigid_body2->mCollideFunction != nullptr) {
                    (rigid_body2->mCollisionListener->*rigid_body2->mCollideFunction)(event);
                }
            }
            if (pair.get_num_contact() != 0) {
                pair.increment_keep_count();
            }
        } else {
            {
                nPhysics::Listener::Collision::CONTACT_EVENT event(data1, data2);
                event.mPair = &pair;
                event.mContactPair = &contact_pair;
                event.mRigidBody1 = rigid_body1;
                event.mRigidBody2 = rigid_body2;
                if (rigid_body1->mCollisionListener2 != nullptr) {
                    rigid_body1->mCollisionListener2->callbackContact(event);
                }
                if (rigid_body2 != nullptr && rigid_body2->mCollisionListener2 != nullptr) {
                    rigid_body2->mCollisionListener2->callbackContact(event);
                }
            }
            {
                nPhysics::Event::Contact event(data1, data2);
                event.mPair = &pair;
                event.mContactPair = &contact_pair;
                event.mRigidBody1 = rigid_body1;
                event.mRigidBody2 = rigid_body2;
                if (rigid_body1->mContactFunction != nullptr) {
                    (rigid_body1->mCollisionListener->*rigid_body1->mContactFunction)(event);
                }
                if (rigid_body2 != nullptr && rigid_body2->mContactFunction != nullptr) {
                    (rigid_body2->mCollisionListener->*rigid_body2->mContactFunction)(event);
                }
            }
            pair.increment_keep_count();
        }
    }
    for (;;) {
        const s32 index = ::sceAtomicAdd32(&mJobIndex[1], 1);
        if (static_cast<u32>(index) >= mNumDisablePair) {
            break;
        }
        const nPhysics::SORTED_PAIR& pair = mDisableContactPair[index];
        nPhysics::RigidBody* __restrict rigid_body1 = &mRigidBodyInstance[pair.get_rigid_body_id1()];
        nPhysics::RigidBody* __restrict rigid_body2 = nullptr;
        if (pair.get_rigid_body_id2() < mMaxRigidBody) {
            rigid_body2 = &mRigidBodyInstance[pair.get_rigid_body_id2()];
        }
        {
            nPhysics::Listener::Collision::SEPARATE_EVENT event;
            event.mRigidBody1 = rigid_body1;
            event.mRigidBody2 = rigid_body2;
            if (rigid_body1->mCollisionListener2 != nullptr) {
                rigid_body1->mCollisionListener2->callbackSeparate(event);
            }
            if (rigid_body2 != nullptr && rigid_body2->mCollisionListener2 != nullptr) {
                rigid_body2->mCollisionListener2->callbackSeparate(event);
            }
        }
        {
            nPhysics::Event::Separate event;
            event.mRigidBody1 = rigid_body1;
            event.mRigidBody2 = rigid_body2;
            if (rigid_body1->mSeparateFunction != nullptr) {
                (rigid_body1->mCollisionListener->*rigid_body1->mSeparateFunction)(event);
            }
            if (rigid_body2 != nullptr && rigid_body2->mSeparateFunction != nullptr) {
                (rigid_body2->mCollisionListener->*rigid_body2->mSeparateFunction)(event);
            }
        }
    }
}

void nPhysics::System::callback_step_end(const u32) {
    for (;;) {
        const s32 index = sceAtomicIncrement32(&mJobIndex[0]);
        if (static_cast<u32>(index) >= mStepEnd.get_num()) {
            break;
        }
        mStepEnd.execute(index);
    }
}

