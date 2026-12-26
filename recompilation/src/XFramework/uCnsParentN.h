#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "uCnsSkeleton.h"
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
class rCnsParentN;
class uModel;

// Declarations
class uCnsParentN;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uCnsParentN : public uCnsSkeleton
{
public:
    enum ATTR
    {
        ATTR_ROTATE = 1,
        ATTR_TRANS = 2,
        ATTR_SCALE = 4,
        ATTR_SRT = 7,
    };
public:
    class MyDTI;
    class cParentNode;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cParentNode : public uCnsSkeleton::cNode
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
        cParentNode();
        virtual ~cParentNode();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        u8 mParentJointNo;  // offset: 0xc
        static MyDTI DTI;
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
    uCnsParentN();
    virtual ~uCnsParentN();
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    void setCnsParentNRes(rCnsParentN* pRes);
    rCnsParentN* getCnsParentNRes();
    virtual void evSetJoints(uModel::Joint* * pJnts, u32 Num);  // vtable slot 37
    virtual u32 getDependentJointNumIndex(u32 cnsIdx);  // vtable slot 40
    virtual uModel::Joint* getDependentJointIndex(u32 cnsIdx, u32 dependIdx);  // vtable slot 41
    virtual void adjustChild(u32 idx, uModel::Joint* pJnt);  // vtable slot 47
protected:
    virtual uCnsSkeleton::cNode* createNode();  // vtable slot 43
    virtual void resetNodeRef();  // vtable slot 44
public:
    void set(uModel* pModel, u32 jointNum, u32 Pri);
    void set(uModel* pModel, uModel* pParentModel, rCnsParentN* pRes);
    void setJoint(u32 jntNo, u32 idx);
    s32 getJoint(u32 idx);
    void setParentJoint(u32 jntNo, u32 idx);
    s32 getParentJoint(u32 idx);
    void setParentModel(uModel* pModel);
    uModel* getParentModel();
    void setAttr(u32 attr);
    u32 getAttr();
protected:
    rCnsParentN* mpResource;  // offset: 0xb0
    uModel* mpParentModel;  // offset: 0xb8
    cParentNode* * mppParentNodes;  // offset: 0xc0
    u32 mAttr;  // offset: 0xc8
public:
    static MyDTI DTI;
};

inline void* uCnsParentN::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uCnsParentN::uCnsParentN() {
    this->mppParentNodes = nullptr;
    this->mpParentModel = nullptr;
    this->mpResource = nullptr;
    this->mAttr = 7;
}

inline void* uCnsParentN::cParentNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uCnsParentN::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCnsParentN::DTI)->memAlloc(sz, align, ::uCnsParentN::DTI.::MtDTI::mID);
}

inline void uCnsParentN::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsParentN::DTI)->memFree(p_addr);
}

inline void uCnsParentN::cParentNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsParentN::cParentNode::DTI)->memFree(p_addr);
}
