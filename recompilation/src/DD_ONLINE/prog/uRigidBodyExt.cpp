// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uRigidBodyExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nPhysicsListenerCollision.h"
#include "../../XFramework/nPhysicsRigidBody.h"
#include "../../XFramework/nPhysicsStruct.h"
#include "../../XFramework/rRigidBody.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uRigidBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uRigidBodyExt::getDTI() const {
    return uRigidBodyExt::DTI;
}

void* uRigidBodyExt::operator new(size_t sz, u32 align) {
    return uRigidBodyExt::getAllocator()->memAlloc(sz, align, uRigidBodyExt::DTI.getID());
}

uRigidBodyExt::uRigidBodyExt() {
    mState = 0;
    mSbcHandle = 0xFFFFFFFF;
    mPartsId = 0;
}

uRigidBodyExt::~uRigidBodyExt() {
}

void uRigidBodyExt::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
}

void uRigidBodyExt::move() {
    this->uRigidBody::move();
}

__attribute__((weak)) void uRigidBodyExt::moveAfter() {
    DDON_STUB("uRigidBodyExt::moveAfter")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setRigidBodySleep(bool Flag) {
    DDON_STUB("uRigidBodyExt::setRigidBodySleep")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setRigidBodyFix(bool Flag) {
    DDON_STUB("uRigidBodyExt::setRigidBodyFix")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setForceExt(f32 Force, MtVector3& Pos, f32 ForceTime) {
    DDON_STUB("uRigidBodyExt::setForceExt")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setForceExt(u32 ForceType, f32 Force, MtVector3& ForceVec, MtVector3& Pos, f32 ForceTime) {
    DDON_STUB("uRigidBodyExt::setForceExt")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setTorqueExt(u32 ForceType, MtVector3& Torque, f32 TorqueTime) {
    DDON_STUB("uRigidBodyExt::setTorqueExt")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setLinearVelocityExt(f32 velocity, const MtVector3& Pos) {
    DDON_STUB("uRigidBodyExt::setLinearVelocityExt")
    /* stub */
}

__attribute__((weak)) void uRigidBodyExt::setListener(nPhysics::Listener::Collision* pListener) {
    DDON_STUB("uRigidBodyExt::setListener")
    /* stub */
}

inline uRigidBodyExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRigidBodyExt::MyDTI uRigidBodyExt::DTI("uRigidBodyExt", &::uRigidBody::DTI, 472ul, 0u, 0u);

MtObject* uRigidBodyExt::MyDTI::newInstance() const {
    return new (16u) uRigidBodyExt;
}

