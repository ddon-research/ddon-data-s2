// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nPhysicsIslandFactory.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::ISLAND_FACTORY::ISLAND_FACTORY(u32* island_index_of_rigid_body, const u32 max_rigid_body, const u32 max_material) : mMaxRigidBody(max_rigid_body), mMaxMaterial(max_material) {
    mIslandIndexOfRigidBody = island_index_of_rigid_body;
    mNumIsland = 0;
    mIslandIndex = 0;
    memset(mIslandIndexOfRigidBody, 0xff, (max_rigid_body + max_material) * 4);
}

nPhysics::ISLAND_FACTORY::~ISLAND_FACTORY() {
}

void nPhysics::ISLAND_FACTORY::assign(const u32 rigid_body_id1, const u32 rigid_body_id2) {
    if (rigid_body_id2 >= mMaxRigidBody) {
        return;
    }
    u32& island_index1 = mIslandIndexOfRigidBody[rigid_body_id1];
    u32& island_index2 = mIslandIndexOfRigidBody[rigid_body_id2];
    if (island_index1 == 0xFFFFFFFFu) {
        if (island_index2 == 0xFFFFFFFFu) {
            island_index1 = mIslandIndex;
            island_index2 = mIslandIndex;
            mForwardIslandLink[mIslandIndex] = mIslandIndex;
            mBackwardIslandLink[mIslandIndex] = mIslandIndex;
            if (mIslandIndex < 255) {
                mNumIsland++;
                mIslandIndex++;
            }
        } else {
            island_index1 = island_index2;
        }
    } else if (island_index2 == 0xFFFFFFFFu) {
        island_index2 = island_index1;
    } else if (mForwardIslandLink[island_index1] != mForwardIslandLink[island_index2]) {
        u32 output_index;
        u32 input_index;
        mNumIsland--;
        output_index = mForwardIslandLink[island_index1] < mForwardIslandLink[island_index2] ? mForwardIslandLink[island_index1] : mForwardIslandLink[island_index2];
        input_index = mForwardIslandLink[island_index1] < mForwardIslandLink[island_index2] ? mForwardIslandLink[island_index2] : mForwardIslandLink[island_index1];
        u32 index = input_index;
        u32 temp_index = input_index;
        const u32 top_island_index = mForwardIslandLink[output_index];
        while (true) {
            const u32 backward_index = mBackwardIslandLink[index];
            mForwardIslandLink[index] = top_island_index;
            if (backward_index == index) {
                break;
            }
            index = backward_index;
        }
        index = output_index;
        while (mBackwardIslandLink[index] != index) {
            index = mBackwardIslandLink[index];
        }
        mBackwardIslandLink[index] = temp_index;
    }
    memset(mIslandIndexOfRigidBody + mMaxRigidBody, 0xFF, mMaxMaterial * 4);
}

