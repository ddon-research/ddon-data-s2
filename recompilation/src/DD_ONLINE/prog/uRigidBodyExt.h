#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uRigidBody.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
namespace nPhysics { namespace Listener { class Collision; } }

// Declarations
class uRigidBodyExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using u32 = unsigned int;
namespace nCollision { using SBC_HANDLE = u32; }
using size_t = _Sizet;

class uRigidBodyExt : public uRigidBody
{
public:
    enum
    {
        STATE_ACTIVE = 1,
    };
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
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
    uRigidBodyExt();
    virtual ~uRigidBodyExt();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    void setRigidBodySleep(bool Flag);
    void setRigidBodyFix(bool Flag);
    void constrainRigidBodyMotion();
    void setRigidBodyValidSleep(bool Flag);
    void addForceExt(u32 Index, MtVector3& Force, f32 ForceTime);
    void addForceExt(MtVector3& Force, MtVector3& OffsetPos, f32 ForceTime);
    void setForceExt(f32 Force, MtVector3& Pos, f32 ForceTime);
    void setForceExt(u32 ForceType, f32 Force, MtVector3& ForceVec, MtVector3& Pos, f32 ForceTime);
    void setTorqueExt(u32 ForceType, MtVector3& Torque, f32 TorqueTime);
    void setLinearVelocityExt(f32 velocity, const MtVector3& Pos);
    void setListener(nPhysics::Listener::Collision* pListener);
    void onState(u32 State);
    void offState(u32 State);
    u32 getState();
    void setSbcHandle(sCollision::SBC_HANDLE);
    void setPartsId(u32);
    const MtVector3& getCenterOffset(u32);
private:
    u32 mState;  // offset: 0x1cc
    sCollision::SBC_HANDLE mSbcHandle;  // offset: 0x1d0
    u32 mPartsId;  // offset: 0x1d4
public:
    static MyDTI DTI;
};

inline void* uRigidBodyExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 uRigidBodyExt::getState() {
    // unproven
    return mState;
}

inline void uRigidBodyExt::offState(u32 State) {
    mState &= ~State;
}

inline void uRigidBodyExt::onState(u32 State) {
    mState |= State;
}

inline MtAllocator* uRigidBodyExt::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uRigidBodyExt::DTI);
}

inline void uRigidBodyExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRigidBodyExt::DTI)->memFree(p_addr);
}
