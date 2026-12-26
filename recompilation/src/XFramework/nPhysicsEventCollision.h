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
namespace nPhysics { namespace Event { class Collide; } }
namespace nPhysics { namespace Event { class Contact; } }
namespace nPhysics { namespace Event { class Separate; } }

// Type aliases from DWARF
using s32 = int;
using u32 = unsigned int;

namespace nPhysics {
    namespace Event {
        class Collide
        {
            friend class nPhysics::System;
        protected:
            Collide(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2);
            ~Collide();
        public:
            u32 getNumContact() const;
            MtVector3 getContactPosition(const u32 index) const;
            MtVector3 getContactNormal(const u32 index) const;
            MtVector3 getRelativeVelocity(const u32 index) const;
            nPhysics::RigidBody* getRigidBody1() const;
            nPhysics::RigidBody* getRigidBody2() const;
            s32 getMaterialNo1() const;
            s32 getMaterialNo2() const;
            u32 getKeepCount() const;
            void operator=(const nPhysics::Event::Collide&) const;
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
    }  // namespace Event
}  // namespace nPhysics

namespace nPhysics {
    namespace Event {
        class Contact : public nPhysics::Event::Collide
        {
            friend class nPhysics::System;
        private:
            Contact(const nPhysics::RIGID_BODY_DATA& data1, const nPhysics::RIGID_BODY_DATA& data2);
            ~Contact();
        };
    }  // namespace Event
}  // namespace nPhysics

namespace nPhysics {
    namespace Event {
        class Separate
        {
            friend class nPhysics::System;
        public:
            Separate();
            ~Separate();
            nPhysics::RigidBody* getRigidBody1() const;
            nPhysics::RigidBody* getRigidBody2() const;
        private:
            nPhysics::RigidBody* mRigidBody1;  // offset: 0x0
            nPhysics::RigidBody* mRigidBody2;  // offset: 0x8
        };
    }  // namespace Event
}  // namespace nPhysics

inline nPhysics::Event::Separate::Separate() {
}

inline nPhysics::Event::Collide::~Collide() {
    // unproven
}

inline nPhysics::Event::Contact::~Contact() {
    // unproven
}

inline nPhysics::Event::Separate::~Separate() {
    // unproven
}
