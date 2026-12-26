// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsEventCollision.h"
#include "../MT/MtMath.h"
#include "nPhysicsStruct.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::Event::Collide::Collide(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2) : mPosition1(data1.Position), mPosition2(data2.Position), mRotation1(data1.Rotation), mRotation2(data2.Rotation), mLinearVelocity1(data1.LinearVelocity), mLinearVelocity2(data2.LinearVelocity), mAngularVelocity1(data1.AngularVelocity), mAngularVelocity2(data2.AngularVelocity) {
}

nPhysics::Event::Contact::Contact(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2) : nPhysics::Event::Collide(data1, data2) {
}

