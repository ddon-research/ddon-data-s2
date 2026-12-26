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

void uRagdollExt::moveAfter() {
}

void uRagdollExt::setConstrainPrio(u32 Prio, u32 JointNo) {
    setConstraintPriorityForModelJointUpdate(Prio);
}

void uRagdollExt::disableRigidBodyAll() {
    u32 i = 0;
    if (mRigidBodyResource->mHeader.NumRigidBody > 0u) {
        do {
            getRigidBody(i)->disable();
            i += 1u;
        } while (i < mRigidBodyResource->mHeader.NumRigidBody);
    }
}

void uRagdollExt::enableRigidBodyAll() {
    u32 i = 0;
    if (mRigidBodyResource->mHeader.NumRigidBody > 0u) {
        do {
            getRigidBody(i)->enable();
            i += 1u;
        } while (i < mRigidBodyResource->mHeader.NumRigidBody);
    }
}

void uRagdollExt::setForceExt(f32 Force, MtVector3& Pos, f32 ForceTime) {
    MtVector3 vec;
    setForceExt(0, Force, vec, Pos, ForceTime);
}

void uRagdollExt::setForceExt(u32 ForceType, f32 Force, MtVector3& ForceVec, MtVector3& Pos, f32 ForceTime) {
    for (u32 i = 0; i < mRigidBodyResource->getNumRigidBody(); i++) {
        nPhysics::RigidBody* pRP = getRigidBody(i);
        MtVector3 vec, pos;
        pos = pRP->getPosition();
        vec = pos - Pos;
        if (vec.length() > 1.1920929e-07f) {
            vec = vec.normalize();
            vec *= Force;
            pRP->addForce(vec, Pos, ForceTime);
        }
    }
}

void uRagdollExt::setTorqueExt(u32 ForceType, MtVector3& Torque, f32 TorqueTime) {
    for (u32 i = 0u; i < this->mRigidBodyResource->getNumRigidBody(); ++i) {
        nPhysics::RigidBody* pRP = this->getRigidBody(i);
        pRP->addTorque(Torque, TorqueTime);
    }
}

void uRagdollExt::setRigidBodySleep(bool Flag) {
    if (mRigidBodyResource->mHeader.NumRigidBody > 0u) {
        if (!Flag) {
            for (unsigned int i2_3 = 0;;) {
                getRigidBody(i2_3)->wakeup();
                if ((i2_3 + 1u) < mRigidBodyResource->mHeader.NumRigidBody) {
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        } else {
            for (unsigned int i0_3 = 0;;) {
                getRigidBody(i0_3)->sleep();
                if ((i0_3 + 1u) < mRigidBodyResource->mHeader.NumRigidBody) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void uRagdollExt::setRigidBodyFix(bool Flag) {
    if (mRigidBodyResource->mHeader.NumRigidBody > 0u) {
        if (!Flag) {
            for (unsigned int i2_3 = 0;;) {
                nPhysics::RIGID_BODY_STATUS* t1 = getRigidBody(i2_3)->mStatus;
                t1->AddState = t1->AddState & 0xFFFF7FFFu;
                t1->RemoveState = t1->RemoveState | 32768u;
                t1->CurrentStatus = t1->CurrentStatus & 0xFFFF7FFFu;
                if ((i2_3 + 1u) < mRigidBodyResource->mHeader.NumRigidBody) {
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        } else {
            for (unsigned int i0_3 = 0;;) {
                nPhysics::RIGID_BODY_STATUS* t0 = getRigidBody(i0_3)->mStatus;
                t0->AddState = t0->AddState | 32768u;
                t0->RemoveState = t0->RemoveState & 0xFFFF7FFFu;
                t0->CurrentStatus = t0->CurrentStatus | 32768u;
                if ((i0_3 + 1u) < mRigidBodyResource->mHeader.NumRigidBody) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void uRagdollExt::setListener(nPhysics::Listener::Collision* pListener) {
    u32 i = 0;
    if (mRigidBodyResource->mHeader.NumRigidBody > 0u) {
        do {
            getRigidBody(i)->mCollisionListener2 = pListener;
            i += 1u;
        } while (i < mRigidBodyResource->mHeader.NumRigidBody);
    }
}

inline uRagdollExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRagdollExt::MyDTI uRagdollExt::DTI("uRagdollExt", &::uRagdoll::DTI, 544ul, 0u, 0u);

MtObject* uRagdollExt::MyDTI::newInstance() const {
    return new (16u) uRagdollExt;
}

