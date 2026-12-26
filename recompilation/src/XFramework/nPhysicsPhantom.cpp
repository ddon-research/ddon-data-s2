// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsPhantom.h"
#include "../MT/MtObject.h"
#include "nPhysicsCollision.h"
#include "nPhysicsList.h"
#include "nPhysicsMathVector4.h"
#include "nPhysicsShape.h"
#include "nPhysicsShapes.h"
#include "nPhysicsStruct.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::AABB nPhysics::Phantom::get_circumscribed_aabb() const {
    nPhysics::AABB output_aabb;
    if (!isEnable()) {
        output_aabb.Maximum.clear();
        output_aabb.Minimum.clear();
    } else {
        output_aabb = mShape.get_circumscribed_aabb();
    }
    return output_aabb;
}

void nPhysics::Phantom::update() {
    if (mUpdate) {
        mShape = mUpdateShape;
        mUpdate = false;
    }
}

nPhysics::CONTACT_INFO nPhysics::Phantom::closest(const nPhysics::SHAPES& shapes) const {
    nPhysics::CONTACT_INFO result;
    result.Distance = 1000.0f;
    for (u32 j = 0; j < shapes.NumShape; j++) {
        const nPhysics::SHAPE& shape = shapes.Shape[j];
        nPhysics::CONTACT_INFO work_contact_info;
        if (nPhysics::Collision::Closest(mShape, shape, work_contact_info)) {
            if (work_contact_info.Distance < result.Distance) {
                result = work_contact_info;
                result.MaterialNo1 = 0;
                result.MaterialNo2 = shape.get_material_no();
                result.CubeMapID = nPhysics::CUBE_MAP_ID_INVALID;
            }
        }
    }
    return result;
}

bool nPhysics::Phantom::is_enable_collide_callback() const {
    if (mSelfObject != nullptr) {
        if (mCollideCallbackFunction != static_cast<const nPhysics::Phantom::COLLIDE_CALLBACK>(0)) {
            return mShape.Type != 0;
        }
    }
    return false;
}

void nPhysics::Phantom::execute_begin_callback() const {
    if (mSelfObject == nullptr) {
        return;
    }
    if (mBeginCallbackFunction == static_cast<const nPhysics::Phantom::EVENT_CALLBACK>(0)) {
        return;
    }
    (mSelfObject->*mBeginCallbackFunction)();
}

void nPhysics::Phantom::execute_collide_callback(nPhysics::RigidBody& rigid_body, const nPhysics::CONTACT_INFO& contact_info) const {
    (mSelfObject->*mCollideCallbackFunction)(rigid_body, contact_info);
}

void nPhysics::Phantom::end() {
    if ((mStatus & 1u) != 0) {
        if (mKeepAliveTime != 0) {
            mKeepAliveTime = mKeepAliveTime - 1u;
        } else {
            mEnable = false;
        }
    }
    if (mSelfObject == nullptr) {
        return;
    }
    if (mEndCallbackFunction == static_cast<nPhysics::Phantom::EVENT_CALLBACK>(0)) {
        return;
    }
    (mSelfObject->*mEndCallbackFunction)();
}

