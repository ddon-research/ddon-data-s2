// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsListenerCollision.h"
#include "../MT/MtMath.h"
#include "nPhysicsStruct.h"
#include "nPhysicsSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::Listener::Collision::Collision() {
}

nPhysics::Listener::Collision::~Collision() {
}

u32 nPhysics::Listener::Collision::COLLIDE_EVENT::getNumContact() const {
    // Approximate from the ELF
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mPair) + 24);
}

__attribute__((weak)) MtVector3 nPhysics::Listener::Collision::COLLIDE_EVENT::getContactPosition(const u32 index) const {
    DDON_STUB("nPhysics::Listener::Collision::COLLIDE_EVENT::getContactPosition")
    __builtin_unreachable();
}

s32 nPhysics::Listener::Collision::COLLIDE_EVENT::getMaterialNo2() const {
    // Approximate from the ELF
    if (mRigidBody2 == nullptr) {
        return static_cast<s32>((static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(mContactPair) + 12)) >> 16) - (::nPhysics::System::mInstance)->mMaxRigidBody);
    } else {
        return static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(mContactPair) + 12)) >> 16;
    }
}

