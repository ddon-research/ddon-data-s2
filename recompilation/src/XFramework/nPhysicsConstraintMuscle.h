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
struct MtFloat4A;
class MtMatrix;
class MtObject;
class MtQuaternion;
class MtVector3;
namespace nPhysics { struct CONSTRAINT; }
namespace nPhysics { struct RIGID_BODY_DATA; }
namespace nPhysics { class RigidBody; }

// Declarations
namespace nPhysics { namespace Constraint { class Muscle; } }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nPhysics {
    namespace Constraint {
        class Muscle : public nPhysics::Constraint::Object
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
            public:
                nPhysics::RigidBody* RigidBody[2];  // offset: 0x0
                f32 SpringPower;  // offset: 0x10
                f32 DampingPower;  // offset: 0x14
                MtQuaternion LocalRotation[2];  // offset: 0x20
                f32 MaxSwingTorque;  // offset: 0x40
                f32 MaxTwistTorque;  // offset: 0x44
                f32 MaxCorrectTorque;  // offset: 0x48
                f32 reserve3;  // offset: 0x4c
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
            Muscle();
            virtual ~Muscle();
            void initialize(const INITIALIZER& initializer);
            virtual void setStatus(const u32 status);  // vtable slot 6
            virtual u32 getStatus() const;  // vtable slot 7
            MtVector3 getAccumulatedImpulse() const;
            void setAccumulatedImpulse(const MtVector3& impulse);
            void setLocalTransform1(const MtMatrix& transform);
            void setLocalTransform2(const MtMatrix& transform);
            MtMatrix getLocalTransform1() const;
            MtMatrix getLocalTransform2() const;
            void setLocalRotation1(const MtQuaternion& rotation);
            void setLocalRotation2(const MtQuaternion& rotation);
            MtQuaternion getLocalRotation1() const;
            MtQuaternion getLocalRotation2() const;
            void setDesireRotation(const MtQuaternion& rotation);
            MtQuaternion getDesireRotation() const;
            void setDesireVelocity(const MtVector3& velocity);
            MtVector3 getDesireVelocity() const;
            void setAdditionalRotation(const MtQuaternion& rotation);
            void setMaxSwingTorque(const f32 torque);
            f32 getMaxSwingTorque();
            void setMaxCorrectTorque(const f32 torque);
            f32 getMaxCorrectTorque();
            void setMaxTwistTorque(const f32 torque);
            f32 getMaxTwistTorque();
            void setSpringPower(const f32 power);
            f32 getSpringPower();
            void setDampingPower(const f32 power);
            f32 getDampingPower();
        private:
            nPhysics::CONSTRAINT* mMuscleInstance;  // offset: 0x68
        public:
            static MyDTI DTI;
        };
    }  // namespace Constraint
}  // namespace nPhysics

inline void* nPhysics::Constraint::Muscle::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* nPhysics::Constraint::Muscle::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Muscle::DTI);
}

inline void nPhysics::Constraint::Muscle::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Muscle::DTI)->memFree(p_addr);
}
