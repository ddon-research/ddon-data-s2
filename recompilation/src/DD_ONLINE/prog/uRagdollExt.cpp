// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uRagdollExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nPhysicsListenerCollision.h"
#include "../../XFramework/nPhysicsRigidBody.h"
#include "../../XFramework/nPhysicsStruct.h"
#include "../../XFramework/rRigidBody.h"
#include "../../XFramework/uRagdoll.h"
#include "../../XFramework/uRigidBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uRagdollExt::getDTI() const {
    return uRagdollExt::DTI;
}

void* uRagdollExt::operator new(size_t sz, u32 align) {
    return uRagdollExt::getAllocator()->memAlloc(sz, align, uRagdollExt::DTI.getID());
}

uRagdollExt::uRagdollExt() {
}

uRagdollExt::~uRagdollExt() {
}

void uRagdollExt::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "All Enable", static_cast<MT_MFUNC>(&::uRagdollExt::enableRigidBodyAll), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "All Disable", static_cast<MT_MFUNC>(&::uRagdollExt::disableRigidBodyAll), 10u);
}

MtUI* uRagdollExt::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uRagdollExt::move() {
    this->uRagdoll::move();
}

__attribute__((weak)) void uRagdollExt::moveAfter() {
}

void uRagdollExt::setConstrainPrio(u32 Prio, u32 JointNo) {
    setConstraintPriorityForModelJointUpdate(Prio);
}

__attribute__((weak)) void uRagdollExt::disableRigidBodyAll() {
    DDON_STUB("uRagdollExt::disableRigidBodyAll")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::enableRigidBodyAll() {
    DDON_STUB("uRagdollExt::enableRigidBodyAll")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::setForceExt(f32 Force, MtVector3& Pos, f32 ForceTime) {
    DDON_STUB("uRagdollExt::setForceExt")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::setForceExt(u32 ForceType, f32 Force, MtVector3& ForceVec, MtVector3& Pos, f32 ForceTime) {
    DDON_STUB("uRagdollExt::setForceExt")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::setTorqueExt(u32 ForceType, MtVector3& Torque, f32 TorqueTime) {
    DDON_STUB("uRagdollExt::setTorqueExt")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::setRigidBodySleep(bool Flag) {
    DDON_STUB("uRagdollExt::setRigidBodySleep")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::setRigidBodyFix(bool Flag) {
    DDON_STUB("uRagdollExt::setRigidBodyFix")
    /* stub */
}

__attribute__((weak)) void uRagdollExt::setListener(nPhysics::Listener::Collision* pListener) {
    DDON_STUB("uRagdollExt::setListener")
    /* stub */
}

inline uRagdollExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdollExt::MyDTI uRagdollExt::DTI("uRagdollExt", &::uRagdoll::DTI, 544ul, 0u, 0u);

MtObject* uRagdollExt::MyDTI::newInstance() const {
    return new (16u) uRagdollExt;
}

