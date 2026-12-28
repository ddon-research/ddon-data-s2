#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
namespace nPhysics { class System; }

// Declarations
namespace nPhysics { class ISLAND_FACTORY; }

// Type aliases from DWARF
using u32 = unsigned int;

namespace nPhysics {
    class ISLAND_FACTORY
    {
        friend class nPhysics::System;
    public:
        ISLAND_FACTORY(u32* island_index_of_rigid_body, const u32 max_rigid_body, const u32 max_material);
        ~ISLAND_FACTORY();
        void assign(const u32 rigid_body_id1, const u32 rigid_body_id2);
        u32 get_island_index(const u32 index);
        void operator=(const nPhysics::ISLAND_FACTORY&) const;
        u32 get_num_island() const;
        u32 get_max_island() const;
    private:
        u32* __restrict mIslandIndexOfRigidBody;  // offset: 0x0
        u32 mNumIsland;  // offset: 0x8
        u32 mIslandIndex;  // offset: 0xc
        const u32 mMaxRigidBody;  // offset: 0x10
        const u32 mMaxMaterial;  // offset: 0x14
        u32 mForwardIslandLink[256];  // offset: 0x18
        u32 mBackwardIslandLink[256];  // offset: 0x418
    };
}  // namespace nPhysics
