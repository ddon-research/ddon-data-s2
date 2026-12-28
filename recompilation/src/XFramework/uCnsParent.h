#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "uConstraint.h"
#include "uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cDraw;
class cResource;
class rCnsParent;
class uModel;

// Declarations
class uCnsParent;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uCnsParent : public uConstraint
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
    uCnsParent();
    virtual ~uCnsParent();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void adjust(uModel::Joint* pJnt, uModel* pModel);  // vtable slot 29
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void remove();  // vtable slot 31
    virtual void update();  // vtable slot 30
    virtual u32 getDependentJointNum();  // vtable slot 26
    virtual uModel::Joint* getDependentJoint(u32 Idx);  // vtable slot 27
    virtual void evSetJoints(uModel::Joint* * pJnts, u32 Num);  // vtable slot 37
    void set(uModel* pModel, u32 JntNo, u32 Pri);
    void set(uModel* pModel, uModel* pParentModel, rCnsParent* pRes);
    void setCnsParentRes(rCnsParent* pRes);
    rCnsParent* getCnsParentRes();
    bool setJoint(u32 JntNo);
    u32 getJoint();
    void setParentModel(uModel* pModel);
    uModel* getParentModel();
    void setParentJoint(s32 JntNo);
    s32 getParentJoint();
    void setAttr(u32 attr);
    u32 getAttr();
protected:
    void setJointForProperty(u32 JntNo);
protected:
    rCnsParent* mpCnsParentRes;  // offset: 0x98
    uModel* mpParentModel;  // offset: 0xa0
    u32 mAttr : 16;  // offset: 0xa8
    u32 mJoint : 8;  // offset: 0xa8
    u32 mParentJointNo : 8;  // offset: 0xa8
public:
    static MyDTI DTI;
    static const u32 ATTR_TRANS = 1;
    static const u32 ATTR_ROTATE = 2;
    static const u32 ATTR_SCALE = 4;
    static const u32 ATTR_SRT = 7;
};

inline void* uCnsParent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uCnsParent::getJoint() {
    return this->mJoint;
}

inline void uCnsParent::setParentJoint(s32 JntNo) {
    this->mParentJointNo = JntNo;
}

inline s32 uCnsParent::getParentJoint() {
    return static_cast<s32>(this->mParentJointNo);
}

inline void uCnsParent::setAttr(u32 attr) {
    this->mAttr = attr;
}

inline u32 uCnsParent::getAttr() {
    return this->mAttr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uCnsParent::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsParent::DTI);
}

inline void uCnsParent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsParent::DTI)->memFree(p_addr);
}
