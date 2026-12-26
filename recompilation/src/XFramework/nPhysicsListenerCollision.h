#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtMath.h"

// Forward declarations
class MtQuaternion;
class MtVector3;
namespace nPhysics { class CONTACT_PAIR; }
namespace nPhysics { struct RIGID_BODY_DATA; }
namespace nPhysics { class RigidBody; }
namespace nPhysics { class SORTED_PAIR; }
namespace nPhysics { class System; }

// Declarations
namespace nPhysics { namespace Listener { class Collision; } }

// Type aliases from DWARF
using s32 = int;
using u32 = unsigned int;

namespace nPhysics {
    namespace Listener {
        class Collision
        {
        public:
            class COLLIDE_EVENT;
            class CONTACT_EVENT;
            class SEPARATE_EVENT;
        public:
            class COLLIDE_EVENT
            {
                friend class nPhysics::System;
            protected:
                ~COLLIDE_EVENT();
            public:
                u32 getNumContact() const;
                MtVector3 getContactPosition(const u32 index) const;
                s32 getMaterialNo2() const;
                void operator=(const nPhysics::Listener::Collision::COLLIDE_EVENT&) const;
            protected:
                COLLIDE_EVENT(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2);
            public:
                MtVector3 getContactNormal(const u32 index) const;
                MtVector3 getRelativeVelocity(const u32 index) const;
                nPhysics::RigidBody* getRigidBody1() const;
                nPhysics::RigidBody* getRigidBody2() const;
                s32 getMaterialNo1() const;
                u32 getKeepCount() const;
            private:
                nPhysics::SORTED_PAIR* mPair;  // offset: 0x0
                const nPhysics::CONTACT_PAIR* mContactPair;  // offset: 0x8
                nPhysics::RigidBody* mRigidBody1;  // offset: 0x10
                nPhysics::RigidBody* mRigidBody2;  // offset: 0x18
            public:
                const MtVector3 mPosition1;  // offset: 0x20
                const MtVector3 mPosition2;  // offset: 0x30
                const MtQuaternion mRotation1;  // offset: 0x40
                const MtQuaternion mRotation2;  // offset: 0x50
                const MtVector3 mLinearVelocity1;  // offset: 0x60
                const MtVector3 mLinearVelocity2;  // offset: 0x70
                const MtVector3 mAngularVelocity1;  // offset: 0x80
                const MtVector3 mAngularVelocity2;  // offset: 0x90
            };
        public:
            class CONTACT_EVENT : public nPhysics::Listener::Collision::COLLIDE_EVENT
            {
                friend class nPhysics::System;
            private:
                ~CONTACT_EVENT();
                CONTACT_EVENT(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2);
            };
        public:
            class SEPARATE_EVENT
            {
                friend class nPhysics::System;
            public:
                SEPARATE_EVENT();
                ~SEPARATE_EVENT();
                nPhysics::RigidBody* getRigidBody1() const;
                nPhysics::RigidBody* getRigidBody2() const;
            private:
                nPhysics::RigidBody* mRigidBody1;  // offset: 0x0
                nPhysics::RigidBody* mRigidBody2;  // offset: 0x8
            };
        public:
            Collision();
            virtual ~Collision();
            virtual void callbackCollide(const COLLIDE_EVENT& event) {}  // vtable slot 2
            virtual void callbackContact(const CONTACT_EVENT& event) {}  // vtable slot 3
            virtual void callbackSeparate(const SEPARATE_EVENT& event) {}  // vtable slot 4
        };
    }  // namespace Listener
}  // namespace nPhysics

inline nPhysics::Listener::Collision::SEPARATE_EVENT::SEPARATE_EVENT() {
}

inline nPhysics::Listener::Collision::COLLIDE_EVENT::~COLLIDE_EVENT() {
    // unproven
}

inline nPhysics::Listener::Collision::CONTACT_EVENT::~CONTACT_EVENT() {
    // unproven
}

inline nPhysics::Listener::Collision::SEPARATE_EVENT::~SEPARATE_EVENT() {
    // unproven
}
