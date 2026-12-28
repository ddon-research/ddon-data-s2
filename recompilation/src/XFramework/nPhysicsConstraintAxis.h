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
namespace nPhysics { namespace Constraint { class Axis; } }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nPhysics {
    namespace Constraint {
        class Axis : public nPhysics::Constraint::Object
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
                MtFloat3A Position;  // offset: 0x0
                f32 MinimumLength;  // offset: 0xc
                MtFloat3A Axis;  // offset: 0x10
                f32 MaximumLength;  // offset: 0x1c
                nPhysics::RigidBody* RigidBody1;  // offset: 0x20
                nPhysics::RigidBody* RigidBody2;  // offset: 0x28
                f32 SpringPower;  // offset: 0x30
                f32 DampingPower;  // offset: 0x34
                f32 SpringConstant;  // offset: 0x38
                f32 FastReboundDamping;  // offset: 0x3c
                f32 FastBumpDamping;  // offset: 0x40
                f32 SlowReboundDamping;  // offset: 0x44
                f32 SlowBumpDamping;  // offset: 0x48
                bool EnableSpring;  // offset: 0x4c
            };
        private:
            static void CalculateAxisAndError(nPhysics::CONSTRAINT& constraint, const nPhysics::RIGID_BODY_DATA& rigid_body1, const nPhysics::RIGID_BODY_DATA& rigid_body2, MtFloat4A& position_error, MtFloat4A& velocity_error);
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
            Axis();
            virtual ~Axis();
            void initialize(const INITIALIZER& initializer);
            virtual void setStatus(const u32 status);  // vtable slot 6
            virtual u32 getStatus() const;  // vtable slot 7
            f32 getSpringConstant() const;
            void setSpringConstant(const f32 constant);
            MtVector3 getBasePosition() const;
            f32 getSpringLoad() const;
            f32 getDistanceOnAxis() const;
            void setFastReboundDamping(const f32 damping);
            f32 getFastReboundDamping() const;
            void setFastBumpDamping(const f32 damping);
            f32 getFastBumpDamping() const;
            void setSlowReboundDamping(const f32 damping);
            f32 getSlowReboundDamping() const;
            void setSlowBumpDamping(const f32 damping);
            f32 getSlowBumpDamping() const;
            void setAdditionalSpringPower(const f32 power);
            f32 getAdditionalSpringPower() const;
        protected:
            nPhysics::CONSTRAINT* mAxisInstance;  // offset: 0x68
        public:
            static MyDTI DTI;
        };
    }  // namespace Constraint
}  // namespace nPhysics

inline void* nPhysics::Constraint::Axis::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nPhysics::Constraint::Axis::INITIALIZER::INITIALIZER() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* nPhysics::Constraint::Axis::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Axis::DTI);
}

inline void nPhysics::Constraint::Axis::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Axis::DTI)->memFree(p_addr);
}
