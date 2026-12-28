#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "nPhysicsConstraintObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat3A;
struct MtFloat4A;
class MtObject;
class MtVector3;
namespace nPhysics { struct CONSTRAINT; }
namespace nPhysics { struct RIGID_BODY_DATA; }
namespace nPhysics { class RigidBody; }

// Declarations
namespace nPhysics { namespace Constraint { class Motor; } }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nPhysics {
    namespace Constraint {
        class Motor : public nPhysics::Constraint::Object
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
            struct alignas(16) INITIALIZER
            {
            public:
                INITIALIZER();
                ~INITIALIZER();
            public:
                MtFloat3A Axis;  // offset: 0x0
                f32 MaximumTorque;  // offset: 0xc
                f32 MinimumTorque;  // offset: 0x10
                f32 Speed;  // offset: 0x14
                nPhysics::RigidBody* RigidBody1;  // offset: 0x18
                nPhysics::RigidBody* RigidBody2;  // offset: 0x20
            };
        private:
            static void CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& angle_error, MtFloat4A& velocity_error);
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
            Motor();
            virtual ~Motor();
            void initialize(const INITIALIZER& initializer);
            virtual void setStatus(const u32 status);  // vtable slot 6
            virtual u32 getStatus() const;  // vtable slot 7
            f32 getMaximumTorque();
            void setMaximumTorque(const f32 torque);
            f32 getMinimumTorque();
            void setMinimumTorque(const f32 torque);
            f32 getRotationalSpeed();
            void setRotationalSpeed(const f32 speed);
            void setAxis1(const MtVector3& axis);
            MtVector3 getAxis1();
            void setAxis2(const MtVector3& axis);
            MtVector3 getAxis2();
            MtVector3 getWorldAxis1();
            MtVector3 getWorldAxis2();
        private:
            nPhysics::CONSTRAINT* mMotorInstance;  // offset: 0x68
        public:
            static MyDTI DTI;
        };
    }  // namespace Constraint
}  // namespace nPhysics

inline void* nPhysics::Constraint::Motor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nPhysics::Constraint::Motor::INITIALIZER::INITIALIZER() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* nPhysics::Constraint::Motor::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Motor::DTI);
}

inline void nPhysics::Constraint::Motor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Motor::DTI)->memFree(p_addr);
}
