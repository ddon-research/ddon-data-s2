#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "nPhysicsConstraintBallJoint.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat3A;
struct MtFloat4A;
class MtObject;
class MtQuaternion;
class MtVector3;
namespace nPhysics { struct CONSTRAINT; }
namespace nPhysics { struct RIGID_BODY_DATA; }
namespace nPhysics { class RigidBody; }

// Declarations
namespace nPhysics { namespace Constraint { class ConeTwist; } }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nPhysics {
    namespace Constraint {
        class ConeTwist : public nPhysics::Constraint::BallJoint
        {
        public:
            class MyDTI;
            struct INITIALIZER;
        public:
            class MyDTI : public ::MtDTI
            {
            public:
                MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
                virtual MtObject* newInstance() const;  // vtable slot 2
            };
        public:
            struct INITIALIZER
            {
            public:
                INITIALIZER();
                ~INITIALIZER();
                operator INITIALIZER() const;
            public:
                MtFloat3A Position;  // offset: 0x0
            private:
                u32 reserve;  // offset: 0xc
            public:
                nPhysics::RigidBody* RigidBody[2];  // offset: 0x10
                f32 SpringPower;  // offset: 0x20
                f32 DampingPower;  // offset: 0x24
                MtQuaternion LocalRotation[2];  // offset: 0x30
                f32 SwingLimit;  // offset: 0x50
                f32 MinTwistLimit;  // offset: 0x54
                f32 MaxTwistLimit;  // offset: 0x58
                f32 Stiffness;  // offset: 0x5c
            };
        private:
            static void CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& output_angle_error, MtFloat4A& output_velocity_error);
        public:
            static MtDTI* getMyDTIPtr();
            static void usage();
            virtual const MtDTI& getDTI() const;  // vtable slot 5
            static MtAllocator* getAllocator();
            static void setAllocator(u32);
            static void* operator new(size_t sz, u32 align);
            static void* operator new[](size_t sz, u32 align);
            static void* operator new(size_t sz, void* p_addr);
            static void* operator new[](size_t sz, void* p_addr);
            static void operator delete(void* p_addr);
            static void operator delete[](void* p_addr);
            static void operator delete(void* p_addr, u32 align);
            static void operator delete[](void* p_addr, u32 align);
            ConeTwist();
            virtual ~ConeTwist();
            void initialize(const INITIALIZER& initializer);
            virtual void setStatus(const u32 status);  // vtable slot 6
            virtual u32 getStatus() const;  // vtable slot 7
            void updateRotation(const MtQuaternion& rotation);
            void setAdditionalRelativeVelocity(const MtVector3& linear_velocity, const MtVector3& angular_velocity);
            void setStiffness(const f32 stiffness);
            f32 getStiffness() const;
        private:
            nPhysics::CONSTRAINT* mConeTwistInstance;  // offset: 0x70
        public:
            static MyDTI DTI;
        };
    }  // namespace Constraint
}  // namespace nPhysics

inline void* nPhysics::Constraint::ConeTwist::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nPhysics::Constraint::ConeTwist::INITIALIZER::INITIALIZER() {
    Position = MtVector3::Zero;
    RigidBody[0] = nullptr;
    RigidBody[1] = nullptr;
    SpringPower = 0.0f;
    DampingPower = 0.0f;
    LocalRotation[0] = MtQuaternion::Identity;
    LocalRotation[1] = MtQuaternion::Identity;
    SwingLimit = 0.0f;
    MinTwistLimit = 0.0f;
    MaxTwistLimit = 0.0f;
    Stiffness = 0.0f;
}

inline nPhysics::Constraint::ConeTwist::INITIALIZER::~INITIALIZER() {
    // unproven
}

inline void nPhysics::Constraint::ConeTwist::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::ConeTwist::DTI)->memFree(p_addr);
}
