#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "uConstraint.h"
#include "uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class cResource;
class uModel;
class uRagdoll;

// Declarations
class uCnsRagdoll;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uCnsRagdoll : public uConstraint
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
    uCnsRagdoll();
    virtual ~uCnsRagdoll();
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    bool setJoint(u32 JntNo);
    u32 getJoint();
    void set(uModel* pModel, u32 JntNo);
    virtual void move();  // vtable slot 9
    virtual void adjust(uModel::Joint* joint, uModel* model);  // vtable slot 29
    virtual void remove();  // vtable slot 31
    virtual void update();  // vtable slot 30
    void setMatrix(MtMatrix&);
    void setJointForProperty(u32 JntNo);
public:
    cResource* mpCnsRagdollRes;  // offset: 0x98
    s32 mJoint;  // offset: 0xa0
    uRagdoll* mpRagdoll;  // offset: 0xa8
    s32 mRigidBodyNo;  // offset: 0xb0
    MtVector3 mPosition;  // offset: 0xc0
    MtMatrix mMat;  // offset: 0xd0
    bool mReset;  // offset: 0x110
    static MyDTI DTI;
};

inline void* uCnsRagdoll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uCnsRagdoll::getJoint() {
    return static_cast<u32>(this->mJoint);
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void uCnsRagdoll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsRagdoll::DTI)->memFree(p_addr);
}
