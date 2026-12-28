// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "cpRigidBody.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#include "../../XFramework/nCollision.h"
#include "../../XFramework/nPhysicsListenerCollision.h"
#include "../../XFramework/nPhysicsRigidBody.h"
#include "../../XFramework/nPhysicsShapes.h"
#include "../../XFramework/nPhysicsSystem.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/rRagdoll.h"
#include "../../XFramework/rRigidBody.h"
#include "../../XFramework/rSoundPhysicsJoint.h"
#include "../../XFramework/rSoundPhysicsList.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sMain.h"
#include "sPhysicsExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uRagdoll.h"
#include "uRagdollExt.h"
#include "../../XFramework/uRigidBody.h"
#include "uRigidBodyExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpRigidBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpRigidBody::MyDTI cpRigidBody::DTI("cpRigidBody", &::cpComponent::DTI, 256ul, 0u, 0u);

u16 cpRigidBody::mUseCounter;

MtObject* cpRigidBody::MyDTI::newInstance() const {
    return new (16u) cpRigidBody;
}

void* cpRigidBody::operator new(size_t sz, u32 align) {
    return cpRigidBody::getAllocator()->memAlloc(sz, align, cpRigidBody::DTI.getID());
}

cpRigidBody::cpRigidBody() : mpOwnerModel(nullptr), mIsActive(false), mIsMotionConst(false), mIsRootConst(false), mIsMotFixForActive(false), mIsRelocateToMotion(false), mBlendRate(1.0f), mprRigidBody(nullptr), mprRagdoll(nullptr), mpRigidBodyUnit(nullptr), mpRagdollUnit(nullptr), mprSoundPhysicsList(nullptr), mprSoundPhysicsJoint(nullptr), mpCollideCallback(nullptr), mIsSleepFix(false), mIsSleepFixed(false), mForceSleepFixTimer(0.0f) {
    mListener.setOwnerClass(this);
}

cpRigidBody::~cpRigidBody() {
    if (mpRagdollUnit != nullptr) {
        mpRagdollUnit->setListener(static_cast<nPhysics::Listener::Collision*>(nullptr));
    }
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->setListener(static_cast<nPhysics::Listener::Collision*>(nullptr));
    }
    if (mContactArray[0].mLength != 0) {
        u32 v0_0 = mContactArray[0].mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mContactArray[0].mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mContactArray[0].mpArray[i0_3];
                v1_0 = mContactArray[0].mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mContactArray[0].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mContactArray[0].mpArray));
    }
    mContactArray[0].mpArray = nullptr;
    mContactArray[0].mBufsiz = 0;
    mContactArray[0].mLength = 0;
    if (mContactArray[1].mLength != 0) {
        u32 v3_0 = mContactArray[1].mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mContactArray[1].mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mContactArray[1].mpArray[i3_3];
                v4_0 = mContactArray[1].mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mContactArray[1].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mContactArray[1].mpArray));
    }
    mContactArray[1].mpArray = nullptr;
    mContactArray[1].mBufsiz = 0;
    mContactArray[1].mLength = 0;
    release();
    if (mprSoundPhysicsList != nullptr) {
        mprSoundPhysicsList->release();
        mprSoundPhysicsList = nullptr;
    }
    if (mprSoundPhysicsJoint != nullptr) {
        mprSoundPhysicsJoint->release();
        mprSoundPhysicsJoint = nullptr;
    }
}

void cpRigidBody::move() {
    if (!mActive) {
        return;
    }
    update();
}

void cpRigidBody::update() {
    if (mpRagdollUnit) {
        uRagdollExt* pUnit = mpRagdollUnit;
        if (mIsActive) {
            if (!pUnit->isActive()) {
                pUnit->enableRagdoll();
                pUnit->setRigidBodySleep(false);
            }
        } else {
            pUnit->disableRagdoll();
            pUnit->setRigidBodySleep(true);
        }
        if (mIsMotionConst) {
            pUnit->enableMarionette();
        } else {
            pUnit->disableMarionette();
        }
        if (mIsMotFixForActive) {
            pUnit->fixMotion();
        } else {
            pUnit->unfixMotion();
        }
        if (mIsRelocateToMotion) {
            mIsRelocateToMotion = false;
            pUnit->relocateToMotion();
        }
        pUnit->setBlendRate(mBlendRate);
    }
    if (mpRigidBodyUnit) {
        uRigidBodyExt* pUnit = mpRigidBodyUnit;
        if (mIsActive) {
            if (!(pUnit->getState() & uRigidBodyExt::STATE_ACTIVE)) {
                pUnit->onState(uRigidBodyExt::STATE_ACTIVE);
                pUnit->setRigidBodyFix(false);
                pUnit->setRigidBodySleep(false);
            }
        } else {
            pUnit->offState(uRigidBodyExt::STATE_ACTIVE);
            pUnit->setLinearVelocity(MtVector3::Zero);
            pUnit->setRigidBodyFix(true);
            pUnit->setRigidBodySleep(true);
        }
        pUnit->setBlendRate(mBlendRate);
    }
    if (mIsActive) {
        if (mIsSleepFix && !mIsSleepFixed) {
            mForceSleepFixTimer -= sMain::getInstance()->getDeltaTime();
            if (mForceSleepFixTimer <= 0.0f) {
                setRigidBodyEnable(false);
                mIsSleepFixed = true;
            }
        }
    } else {
        mIsSleepFix = false;
    }
}

void cpRigidBody::setup() {
    this->cpComponent::setup();
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpRigidBody::compMoveAfter, "");
}

void cpRigidBody::compMoveAfter() {
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->moveAfter();
    }
    if (mpRagdollUnit != nullptr) {
        mpRagdollUnit->moveAfter();
    }
    checkCallback();
}

void cpRigidBody::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (mpOwnerModel->isEnable()) {
        return;
    }
    mpOwnerModel = nullptr;
}

void cpRigidBody::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUseCounter", &cpRigidBody::mUseCounter, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpOwner", &mpOwner, 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Release", static_cast<MT_MFUNC>(&::cpRigidBody::release), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprRagdoll", "resource", reinterpret_cast<MT_MFUNC>(&::cpRigidBody::getRagdollResource), reinterpret_cast<MT_MFUNC>(&::cpRigidBody::setRagdollResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mIsActive", &mIsActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMotionConst", &mIsMotionConst, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsRootConst", &mIsRootConst, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsRelocateToMotion", &mIsRelocateToMotion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMotFixForActive", &mIsMotFixForActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendRate", &mBlendRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRagdollUnit", reinterpret_cast<MtObject* *>(&mpRagdollUnit), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSleepFix", &mIsSleepFix, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsSleepFixed", &mIsSleepFixed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForceSleepFixTimer", &mForceSleepFixTimer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprRigidBody", "resource", static_cast<void*>(&mprRigidBody), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRigidBodyUnit", reinterpret_cast<MtObject* *>(&mpRigidBodyUnit), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Set Force", static_cast<MT_MFUNC>(&::cpRigidBody::setForce), 0u);
}

void cpRigidBody::release() {
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->kill();
        delete mpRigidBodyUnit;
        mpRigidBodyUnit = nullptr;
        releaseUsage();
    }
    if (mpRagdollUnit != nullptr) {
        mpRagdollUnit->kill();
        delete mpRagdollUnit;
        mpRagdollUnit = nullptr;
        releaseUsage();
    }
    if (mprRigidBody != nullptr) {
        mprRigidBody->release();
        mprRigidBody = nullptr;
    }
    if (mprRagdoll != nullptr) {
        mprRagdoll->release();
        mprRagdoll = nullptr;
    }
}

rRagdoll* cpRigidBody::getRagdollResource() {
    return mprRagdoll;
}

void cpRigidBody::setRagdollResource(rRagdoll* pRes) {
    if (setUsage()) {
        if (mpOwner == nullptr) {
            return;
        }
        release();
        mprRagdoll = pRes;
        if (pRes != nullptr) {
            pRes->addRef();
            mpRagdollUnit = new (16u) uRagdollExt;
            if (mpRagdollUnit != nullptr) {
                mpRagdollUnit->setModelUnit(static_cast<uBaseModel*>(mpOwner));
                mpRagdollUnit->setRagdollResource(mprRagdoll, 1.0f);
                mpRagdollUnit->setConstrainPrio(2000, 0);
                setScrollType(1);
                setScrollFilter(sCollisionExt::SCR_TARGET_FILTER_EM);
            } else {
                releaseUsage();
                if (mprRagdoll != nullptr) {
                    mprRagdoll->release();
                    mprRagdoll = nullptr;
                }
            }
        }
    }
}

void cpRigidBody::setForce() {
}

void cpRigidBody::setScrollType(u32 Type) {
    if (mpRagdollUnit != nullptr) {
        if (mpRagdollUnit->mRigidBodyResource->mHeader.NumRigidBody > 0u) {
            unsigned int i0_3 = 0;
            for (uRagdollExt* v0_5 = mpRagdollUnit;;) {
                if (v0_5 != nullptr) {
                    nPhysics::RigidBody* t0 = v0_5->getRigidBody(i0_3);
                    if (t0 != nullptr) {
                        t0->mShapes->ScrollType = Type;
                    }
                }
                if (mpRigidBodyUnit != nullptr) {
                    nPhysics::RigidBody* t1 = mpRigidBodyUnit->getRigidBody(i0_3);
                    if (t1 != nullptr) {
                        t1->mShapes->ScrollType = Type;
                    }
                }
                if ((i0_3 + 1u) < mpRagdollUnit->mRigidBodyResource->mHeader.NumRigidBody) {
                    i0_3 += 1u;
                    v0_5 = mpRagdollUnit;
                } else {
                    break;
                }
            }
        }
    }
    if (mpRigidBodyUnit != nullptr) {
        if (mpRigidBodyUnit->getNumRigidBody() != 0) {
            for (unsigned int i3_3 = 0;;) {
                if (mpRagdollUnit != nullptr) {
                    nPhysics::RigidBody* t2 = mpRagdollUnit->getRigidBody(i3_3);
                    if (t2 != nullptr) {
                        t2->mShapes->ScrollType = Type;
                    }
                }
                if (mpRigidBodyUnit != nullptr) {
                    nPhysics::RigidBody* t3 = mpRigidBodyUnit->getRigidBody(i3_3);
                    if (t3 != nullptr) {
                        t3->mShapes->ScrollType = Type;
                    }
                }
                if ((i3_3 + 1u) < mpRigidBodyUnit->getNumRigidBody()) {
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpRigidBody::setScrollFilter(u32 Filter) {
    if (mpRagdollUnit != nullptr) {
        if (mpRagdollUnit->mRigidBodyResource->mHeader.NumRigidBody > 0u) {
            unsigned int i0_3 = 0;
            for (uRagdollExt* v0_5 = mpRagdollUnit;;) {
                if (v0_5 != nullptr) {
                    nPhysics::RigidBody* t0 = v0_5->getRigidBody(i0_3);
                    if (t0 != nullptr) {
                        t0->mShapes->ScrollFilter = Filter;
                    }
                }
                if (mpRigidBodyUnit != nullptr) {
                    nPhysics::RigidBody* t1 = mpRigidBodyUnit->getRigidBody(i0_3);
                    if (t1 != nullptr) {
                        t1->mShapes->ScrollFilter = Filter;
                    }
                }
                if ((i0_3 + 1u) < mpRagdollUnit->mRigidBodyResource->mHeader.NumRigidBody) {
                    i0_3 += 1u;
                    v0_5 = mpRagdollUnit;
                } else {
                    break;
                }
            }
        }
    }
    if (mpRigidBodyUnit != nullptr) {
        if (mpRigidBodyUnit->getNumRigidBody() != 0) {
            for (unsigned int i3_3 = 0;;) {
                if (mpRagdollUnit != nullptr) {
                    nPhysics::RigidBody* t2 = mpRagdollUnit->getRigidBody(i3_3);
                    if (t2 != nullptr) {
                        t2->mShapes->ScrollFilter = Filter;
                    }
                }
                if (mpRigidBodyUnit != nullptr) {
                    nPhysics::RigidBody* t3 = mpRigidBodyUnit->getRigidBody(i3_3);
                    if (t3 != nullptr) {
                        t3->mShapes->ScrollFilter = Filter;
                    }
                }
                if ((i3_3 + 1u) < mpRigidBodyUnit->getNumRigidBody()) {
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cpRigidBody::kill() {
    if (mpRagdollUnit != nullptr) {
        mpRagdollUnit->setListener(static_cast<nPhysics::Listener::Collision*>(nullptr));
    }
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->setListener(static_cast<nPhysics::Listener::Collision*>(nullptr));
    }
    resetCallbackAll();
    release();
}

void cpRigidBody::resetCallbackAll() {
    if (mContactArray[0].mLength != 0) {
        u32 v0_0 = mContactArray[0].mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mContactArray[0].mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mContactArray[0].mpArray[i0_3];
                v1_0 = mContactArray[0].mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mContactArray[0].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mContactArray[0].mpArray));
    }
    mContactArray[0].mpArray = nullptr;
    mContactArray[0].mBufsiz = 0;
    mContactArray[0].mLength = 0;
    if (mContactArray[1].mLength != 0) {
        u32 v3_0 = mContactArray[1].mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mContactArray[1].mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mContactArray[1].mpArray[i3_3];
                v4_0 = mContactArray[1].mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mContactArray[1].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mContactArray[1].mpArray));
    }
    mContactArray[1].mpArray = nullptr;
    mContactArray[1].mBufsiz = 0;
    mContactArray[1].mLength = 0;
}

bool cpRigidBody::setRigidBody(uBaseModel* pOwner, rRigidBody* pr) {
    if (!setUsage()) {
        return false;
    }
    if (pOwner == nullptr) {
        return false;
    }
    release();
    mpOwnerModel = pOwner;
    mprRigidBody = pr;
    if (pr != nullptr) {
        pr->addRef();
    }
    if (mprRigidBody != nullptr) {
        mpOwner = pOwner;
        mpRigidBodyUnit = setRigidBodyUnit();
        setScrollType(2);
        setScrollFilter(sCollisionExt::EFF_TARGET_FILTER_OBJ_PHYSICS);
    } else {
        releaseUsage();
    }
    return mprRigidBody != nullptr;
}

uRigidBodyExt* cpRigidBody::setRigidBodyUnit() {
    uRigidBodyExt* pRigidBodyUnit = nullptr;
    if (mpRigidBodyUnit != nullptr) {
        return mpRigidBodyUnit;
    }
    if (mpOwner == nullptr) {
        return nullptr;
    }
    if (mprRigidBody == nullptr) {
        return nullptr;
    }
    if (mprRigidBody->isUsage()) {
        pRigidBodyUnit = new (16u) uRigidBodyExt;
        if (pRigidBodyUnit != nullptr) {
            pRigidBodyUnit->setModelUnit(mpOwnerModel);
            pRigidBodyUnit->setRigidBodyResource(mprRigidBody, mpOwnerModel->mScale.x);
            pRigidBodyUnit->setRigidBodySoundResource(mprSoundPhysicsList, nullptr, nullptr);
        } else {
            if (mprRigidBody != nullptr) {
                mprRigidBody->release();
                mprRigidBody = nullptr;
            }
            releaseUsage();
        }
    } else if (mprRigidBody->isFailed()) {
        mprRigidBody->release();
        mprRigidBody = nullptr;
        releaseUsage();
    }
    return pRigidBodyUnit;
}

void cpRigidBody::addForceRadial(f32 Force, MtVector3& Pos, f32 ForceTime) {
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->setRigidBodyFix(false);
        mpRigidBodyUnit->setRigidBodySleep(false);
        mpRigidBodyUnit->setForceExt(Force, Pos, ForceTime);
    }
    if (mpRagdollUnit == nullptr) {
        return;
    }
    mpRagdollUnit->setRigidBodyFix(false);
    mpRagdollUnit->setRigidBodySleep(false);
    mpRagdollUnit->setForceExt(Force, Pos, ForceTime);
}

void cpRigidBody::addTorqueAll(MtVector3& Torque, f32 TorqueTime) {
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->setRigidBodyFix(false);
        mpRigidBodyUnit->setRigidBodySleep(false);
        mpRigidBodyUnit->setTorqueExt(0u, Torque, TorqueTime);
    }
    if (mpRagdollUnit == nullptr) {
        return;
    }
    mpRagdollUnit->setRigidBodyFix(false);
    mpRagdollUnit->setRigidBodySleep(false);
    mpRagdollUnit->setTorqueExt(0u, Torque, TorqueTime);
}

void cpRigidBody::setLinearVelocityRadial(f32 velocity, const MtVector3& Pos) {
    if (mpRigidBodyUnit == nullptr) {
        return;
    }
    mpRigidBodyUnit->setRigidBodyFix(false);
    mpRigidBodyUnit->setRigidBodySleep(false);
    mpRigidBodyUnit->setLinearVelocityExt(velocity, Pos);
}

void cpRigidBody::setLinearVelocity(const MtVector3& velocity) {
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->setRigidBodyFix(false);
        mpRigidBodyUnit->setRigidBodySleep(false);
        mpRigidBodyUnit->setLinearVelocity(velocity);
    }
    if (mpRagdollUnit == nullptr) {
        return;
    }
    mpRagdollUnit->setRigidBodyFix(false);
    mpRagdollUnit->setRigidBodySleep(false);
    mpRagdollUnit->setLinearVelocity(velocity);
}

void cpRigidBody::setRagdollUnit() {
    if (mprRagdoll == nullptr) {
        return;
    }
    if (mpRagdollUnit != nullptr) {
        return;
    }
    if (mprRagdoll->isUsage()) {
        mpRagdollUnit = new (16u) uRagdollExt;
        if (mpRagdollUnit != nullptr) {
            mpRagdollUnit->setModelUnit(mpOwnerModel);
            mpRagdollUnit->setRagdollResource(mprRagdoll, mpOwnerModel->mScale.x);
            mpRagdollUnit->setConstrainPrio(2000, 0);
            mpRagdollUnit->move();
            mpRagdollUnit->setRigidBodySoundResource(mprSoundPhysicsList, nullptr, nullptr);
            mpRagdollUnit->setJointSoundResource(mprSoundPhysicsJoint, nullptr, nullptr);
            setScrollType(1);
            setScrollFilter(sCollisionExt::EFF_TARGET_FILTER_OBJ_PHYSICS);
        } else {
            if (mprRagdoll != nullptr) {
                mprRagdoll->release();
                mprRagdoll = nullptr;
            }
            releaseUsage();
        }
    } else if (mprRagdoll->isFailed()) {
        mprRagdoll->release();
        mprRagdoll = nullptr;
        releaseUsage();
    }
}

void cpRigidBody::sync() {
    mpRigidBodyUnit = setRigidBodyUnit();
    setScrollType(2u);
    setScrollFilter(0x20000206u);
    setRagdollUnit();
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->sync();
    }
    if (mpRagdollUnit == nullptr) {
        return;
    }
    mpRagdollUnit->sync();
}

void cpRigidBody::checkCallback() {
    MtTypedArray<cPhysicsContactInfo>* p_array = &mContactArray[static_cast<sPhysicsExt*>(nPhysics::System::getInstance())->getContactArrayIndex() ^ 1];
    if (mpCollideCallback != nullptr) {
        for (u32 i = 0; i < p_array->length(); i++) {
            COLLIDE_CALLBACK callback = getCollideCallback();
            uBaseModel* pOwner = getOwnerModel();
            cPhysicsContactInfo* p_info = p_array->at(i);
            (pOwner->*callback)(p_info);
        }
    }
    resetCallback(static_cast<sPhysicsExt*>(nPhysics::System::getInstance())->getContactArrayIndex() ^ 1);
}

void cpRigidBody::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpRigidBodyUnit != nullptr) {
        mpRigidBodyUnit->applyWorldOffset(offset, absolute_offset);
    }
    if (mpRagdollUnit == nullptr) {
        return;
    }
    mpRagdollUnit->applyWorldOffset(offset, absolute_offset);
}

void cpRigidBody::setListener() {
    if (mpRagdollUnit != nullptr) {
        mpRagdollUnit->setListener(static_cast<nPhysics::Listener::Collision*>(&mListener));
    }
    if (mpRigidBodyUnit == nullptr) {
        return;
    }
    mpRigidBodyUnit->setListener(static_cast<nPhysics::Listener::Collision*>(&mListener));
}

void cpRigidBody::Listener::callbackCollide(const nPhysics::Listener::Collision::COLLIDE_EVENT& event) {
    for (u32 i = 0; i < event.getNumContact(); i++) {
        MtVector3 hitPos = event.getContactPosition(i);
        if (mpOwnerClass->mpCollideCallback != nullptr) {
            cPhysicsContactInfo* p_info = new cPhysicsContactInfo();
            p_info->setHitPos(hitPos);
            p_info->setMaterialNo(event.getMaterialNo2());
            mpOwnerClass->addContactInfo(p_info);
        }
    }
}

u32 cpRigidBody::getMaterialId(const sCollision::SbcInfo& sbc_info) {
    u32 UserAttr;
    if (sbc_info.HitHeightFieldHandle != 0xFFFFFFFFu) {
        UserAttr = sCollision::getInstance()->getSbcHeightFieldByHandle(sbc_info.HitHeightFieldHandle)->getHeightFieldResource()->getGridMaterial(static_cast<u32>(sbc_info.HitHeightFieldU), static_cast<u32>(sbc_info.HitHeightFieldV), sbc_info.HitHeightFieldTriID).attr[0];
    } else {
        if (sbc_info.pPartsInfo != nullptr) {
            UserAttr = sbc_info.pMaterialInfo->attr[0];
        } else {
            if (sbc_info.pHitScrGeometry != nullptr) {
                UserAttr = sbc_info.getBasicCollisionUserAttribute(0u);
            } else {
                if (sbc_info.isHitDynamicSbc()) {
                    UserAttr = sbc_info.getDynamicSbcUserAttribute(0u);
                } else {
                    UserAttr = 0x3FFFFFFF;
                }
            }
        }
    }
    unsigned int i0_1 = 0;
    unsigned int v1_1;
    for (;;) {
        if (((UserAttr >> (i0_1 & 31u)) & 1u) != 0) {
            v1_1 = i0_1;
            break;
        } else {
            if ((i0_1 + 1u) <= 31u) {
                i0_1 += 1u;
            } else {
                v1_1 = i0_1 + 1u;
                break;
            }
        }
    }
    return v1_1;
}

const MtDTI& cpRigidBody::getDTI() const {
    return cpRigidBody::DTI;
}

void cpRigidBody::setActive(bool IsActive) {
    mIsActive = IsActive;
}

cPhysicsContactInfo::~cPhysicsContactInfo() {
}

template MtTypedArray<cPhysicsContactInfo>::~MtTypedArray();

