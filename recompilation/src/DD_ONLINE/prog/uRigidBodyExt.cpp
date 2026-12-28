// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uRigidBodyExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nPhysicsRigidBody.h"
#include "../../XFramework/nPhysicsStruct.h"
#include "../../XFramework/rRigidBody.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uRigidBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uRigidBodyExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uRigidBodyExt::MyDTI uRigidBodyExt::DTI("uRigidBodyExt", &::uRigidBody::DTI, 472ul, 0u, 0u);

MtObject* uRigidBodyExt::MyDTI::newInstance() const {
    return new (16u) uRigidBodyExt;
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

void uRigidBodyExt::moveAfter() {
    if (mState & STATE_ACTIVE) {
        uRigidBody::moveAfter();
        if (mSbcHandle != 0xffffffff && mBaseModelUnit != nullptr) {
            MtMatrix mat = mBaseModelUnit->mWmat;
            sCollision::getInstance()->reserveMatrixById(mSbcHandle, mPartsId, mat, false);
        }
    }
}

void uRigidBodyExt::setRigidBodyFix(bool Flag) {
    if (mRigidBodyResource != nullptr) {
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
}

void uRigidBodyExt::setRigidBodySleep(bool Flag) {
    if (mRigidBodyResource != nullptr) {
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
}

void uRigidBodyExt::setLinearVelocityExt(f32 velocity, const MtVector3& Pos) {
    if (mRigidBodyResource != nullptr) {
        for (u32 i = 0; i < mRigidBodyResource->getNumRigidBody(); i++) {
            nPhysics::RigidBody* pRP = getRigidBody(i);
            MtVector3 vec, pos;
            pos = pRP->getPosition();
            vec = pos - Pos;
            if (vec.length() > 1.1920929e-07f) {
                vec = vec.normalize();
                vec *= velocity;
                pRP->setLinearVelocity(vec);
            }
        }
    }
}

void uRigidBodyExt::setForceExt(f32 Force, MtVector3& Pos, f32 ForceTime) {
    MtVector3 vec;
    setForceExt(0, Force, vec, Pos, ForceTime);
}

void uRigidBodyExt::setForceExt(u32 ForceType, f32 Force, MtVector3& ForceVec, MtVector3& Pos, f32 ForceTime) {
    if (mRigidBodyResource != nullptr) {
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
}

void uRigidBodyExt::setTorqueExt(u32 ForceType, MtVector3& Torque, f32 TorqueTime) {
    if (mRigidBodyResource == nullptr) {
        return;
    }
    if (mRigidBodyResource->mHeader.NumRigidBody <= 0u) {
        return;
    }
    u32 i = 0;
    do {
        getRigidBody(i)->addTorque(Torque, TorqueTime);
        i += 1u;
    } while (i < mRigidBodyResource->mHeader.NumRigidBody);
}

void uRigidBodyExt::setListener(nPhysics::Listener::Collision* pListener) {
    if (mRigidBodyResource == nullptr) {
        return;
    }
    if (mRigidBodyResource->mHeader.NumRigidBody <= 0u) {
        return;
    }
    u32 i = 0;
    do {
        getRigidBody(i)->mCollisionListener2 = pListener;
        i += 1u;
    } while (i < mRigidBodyResource->mHeader.NumRigidBody);
}

const MtDTI& uRigidBodyExt::getDTI() const {
    return uRigidBodyExt::DTI;
}

