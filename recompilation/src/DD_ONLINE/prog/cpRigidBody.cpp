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
#include "../../XFramework/rCollision.h"
#include "../../XFramework/rCollisionHeightField.h"
#include "../../XFramework/rRagdoll.h"
#include "../../XFramework/rRigidBody.h"
#include "../../XFramework/rSoundPhysicsJoint.h"
#include "../../XFramework/rSoundPhysicsList.h"
#include "../../XFramework/sCollision.h"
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

cPhysicsContactInfo::~cPhysicsContactInfo() {
}

const MtDTI& cpRigidBody::getDTI() const {
    return cpRigidBody::DTI;
}

void* cpRigidBody::operator new(size_t sz, u32 align) {
    return cpRigidBody::getAllocator()->memAlloc(sz, align, cpRigidBody::DTI.getID());
}

__attribute__((weak)) uRigidBodyExt* cpRigidBody::setRigidBodyUnit() {
    DDON_STUB("cpRigidBody::setRigidBodyUnit")
    return nullptr;
}

cpRigidBody::cpRigidBody() {
    DDON_STUB("cpRigidBody::cpRigidBody")
    /* stub */
}

__attribute__((noinline)) cpRigidBody::~cpRigidBody() {
    // Approximate from the ELF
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

__attribute__((weak)) void cpRigidBody::setup() {
    DDON_STUB("cpRigidBody::setup")
    /* stub */
}

void cpRigidBody::move() {
    if (!mActive) {
        return;
    }
    update();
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
    s << MtProperty(static_cast<MtObject*>(this), "Release", static_cast<MT_MFUNC>(&::cpRigidBody::release), 10u);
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
    s << MtProperty(static_cast<MtObject*>(this), "Set Force", static_cast<MT_MFUNC>(&::cpRigidBody::setForce), 10u);
}

__attribute__((weak)) bool cpRigidBody::setRigidBody(uBaseModel* pOwner, rRigidBody* pr) {
    DDON_STUB("cpRigidBody::setRigidBody")
    return {};
}

__attribute__((weak)) void cpRigidBody::update() {
    DDON_STUB("cpRigidBody::update")
    /* stub */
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

__attribute__((weak)) void cpRigidBody::release() {
    DDON_STUB("cpRigidBody::release")
    /* stub */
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

__attribute__((weak)) void cpRigidBody::checkCallback() {
    DDON_STUB("cpRigidBody::checkCallback")
    /* stub */
}

__attribute__((weak)) void cpRigidBody::resetCallbackAll() {
    // Approximate from the ELF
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

void cpRigidBody::setActive(bool IsActive) {
    mIsActive = IsActive;
}

__attribute__((weak)) void cpRigidBody::setForce() {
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

void cpRigidBody::setLinearVelocityRadial(f32 velocity, const MtVector3& Pos) {
    if (mpRigidBodyUnit == nullptr) {
        return;
    }
    mpRigidBodyUnit->setRigidBodyFix(false);
    mpRigidBodyUnit->setRigidBodySleep(false);
    mpRigidBodyUnit->setLinearVelocityExt(velocity, Pos);
}

__attribute__((weak)) void cpRigidBody::setScrollType(u32 Type) {
    DDON_STUB("cpRigidBody::setScrollType")
    /* stub */
}

__attribute__((weak)) void cpRigidBody::setScrollFilter(u32 Filter) {
    DDON_STUB("cpRigidBody::setScrollFilter")
    /* stub */
}

u32 cpRigidBody::getMaterialId(const sCollision::SbcInfo& sbc_info) {
    // Approximate from the ELF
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
        if (((static_cast<unsigned long>(UserAttr) >> static_cast<unsigned long>(i0_1 & 31u)) & 1ul) != 0) {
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

rRagdoll* cpRigidBody::getRagdollResource() {
    return mprRagdoll;
}

__attribute__((weak)) void cpRigidBody::setRagdollResource(rRagdoll* pRes) {
    DDON_STUB("cpRigidBody::setRagdollResource")
    /* stub */
}

__attribute__((weak)) void cpRigidBody::setRagdollUnit() {
    DDON_STUB("cpRigidBody::setRagdollUnit")
    /* stub */
}

inline cpRigidBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpRigidBody::MyDTI cpRigidBody::DTI("cpRigidBody", &::cpComponent::DTI, 256ul, 0u, 0u);

u16 cpRigidBody::mUseCounter;

__attribute__((weak)) MtObject* cpRigidBody::MyDTI::newInstance() const {
    DDON_STUB("cpRigidBody::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) void cpRigidBody::Listener::callbackCollide(const nPhysics::Listener::Collision::COLLIDE_EVENT& event) {
    DDON_STUB("cpRigidBody::Listener::callbackCollide")
    /* stub */
}

template MtTypedArray<cPhysicsContactInfo>::~MtTypedArray();

