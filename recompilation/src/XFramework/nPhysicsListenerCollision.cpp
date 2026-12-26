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
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mPair) + 24);
}

MtVector3 nPhysics::Listener::Collision::COLLIDE_EVENT::getContactPosition(const u32 index) const {
    return ((mRigidBody2 != nullptr ? mContactPair->WorldRelativePosition1[index].operator MtVector3() + mPosition1 + mPosition2 : mContactPair->WorldRelativePosition1[index].operator MtVector3() + mPosition1) + mContactPair->WorldRelativePosition2[index].operator MtVector3()) * 0.5f;
}

s32 nPhysics::Listener::Collision::COLLIDE_EVENT::getMaterialNo2() const {
    if (mRigidBody2 == nullptr) {
        return static_cast<s32>((static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(mContactPair) + 12)) >> 16) - (::nPhysics::System::mInstance)->mMaxRigidBody);
    } else {
        return static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(mContactPair) + 12)) >> 16;
    }
}

nPhysics::Listener::Collision::COLLIDE_EVENT::COLLIDE_EVENT(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2) : mPosition1(data1.Position), mPosition2(data2.Position), mRotation1(reinterpret_cast<const f32*>(&data1.Rotation)[0], reinterpret_cast<const f32*>(&data1.Rotation)[1], reinterpret_cast<const f32*>(&data1.Rotation)[2], reinterpret_cast<const f32*>(&data1.Rotation)[3]), mRotation2(reinterpret_cast<const f32*>(&data2.Rotation)[0], reinterpret_cast<const f32*>(&data2.Rotation)[1], reinterpret_cast<const f32*>(&data2.Rotation)[2], reinterpret_cast<const f32*>(&data2.Rotation)[3]), mLinearVelocity1(data1.LinearVelocity), mLinearVelocity2(data2.LinearVelocity), mAngularVelocity1(data1.AngularVelocity), mAngularVelocity2(data2.AngularVelocity) {
}

nPhysics::Listener::Collision::CONTACT_EVENT::CONTACT_EVENT(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2) : nPhysics::Listener::Collision::COLLIDE_EVENT(data1, data2) {
}

