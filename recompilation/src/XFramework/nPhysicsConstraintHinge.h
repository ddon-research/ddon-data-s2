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
namespace nPhysics { struct CONSTRAINT; }
namespace nPhysics { struct RIGID_BODY_DATA; }
namespace nPhysics { class RigidBody; }

// Declarations
namespace nPhysics { namespace Constraint { class Hinge; } }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nPhysics {
    namespace Constraint {
        class Hinge : public nPhysics::Constraint::BallJoint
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
                operator INITIALIZER() const;
            public:
                MtFloat3A Position;  // offset: 0x0
                u32 reserve;  // offset: 0xc
                MtFloat3A Axis;  // offset: 0x10
                u32 reserve1;  // offset: 0x1c
                nPhysics::RigidBody* RigidBody[2];  // offset: 0x20
                f32 SpringPower;  // offset: 0x30
                f32 DampingPower;  // offset: 0x34
                f32 MinLimit;  // offset: 0x38
                f32 MaxLimit;  // offset: 0x3c
                f32 Stiffness;  // offset: 0x40
                f32 reserve2[1];  // offset: 0x44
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
            Hinge();
            virtual ~Hinge();
            void initialize(const INITIALIZER& initializer);
            virtual void setStatus(const u32 status);  // vtable slot 6
            virtual u32 getStatus() const;  // vtable slot 7
            void setStiffness(const f32 stiffness);
            f32 getStiffness() const;
        private:
            nPhysics::CONSTRAINT* mHingeInstance;  // offset: 0x70
        public:
            static MyDTI DTI;
        };
    }  // namespace Constraint
}  // namespace nPhysics

inline void* nPhysics::Constraint::Hinge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* nPhysics::Constraint::Hinge::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Hinge::DTI);
}

inline void nPhysics::Constraint::Hinge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nPhysics::Constraint::Hinge::DTI)->memFree(p_addr);
}
