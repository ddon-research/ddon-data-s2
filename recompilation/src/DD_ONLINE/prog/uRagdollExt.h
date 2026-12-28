#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/uRagdoll.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
namespace nPhysics { namespace Listener { class Collision; } }

// Declarations
class uRagdollExt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uRagdollExt : public uRagdoll
{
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
    uRagdollExt();
    virtual ~uRagdollExt();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    u32 getNumRigidBody();
    void setConstrainPrio(u32 Prio, u32 JointNo);
    void setRagdollConstraint(bool isFlag);
    void disableRigidBodyAll();
    void enableRigidBodyAll();
    void addForceExt(u32 Index, MtVector3& Force, f32 ForceTime);
    void addForceExt(MtVector3& Force, MtVector3& Pos, f32 ForceTime);
    void setForceExt(f32 Force, MtVector3& Pos, f32 ForceTime);
    void setForceExt(u32 ForceType, f32 Force, MtVector3& ForceVec, MtVector3& Pos, f32 ForceTime);
    void setTorqueExt(u32 ForceType, MtVector3& Torque, f32 TorqueTime);
    void setRigidBodyValidSleep(bool Flag);
    void setRigidBodySleep(bool Flag);
    void setRigidBodyFix(bool Flag);
    void setListener(nPhysics::Listener::Collision* pListener);
public:
    static MyDTI DTI;
};

inline void* uRagdollExt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 uRagdollExt::getNumRigidBody() {
    return getRigidBodyResource()->getNumRigidBody();
}

inline MtAllocator* uRagdollExt::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uRagdollExt::DTI);
}

inline void uRagdollExt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRagdollExt::DTI)->memFree(p_addr);
}
