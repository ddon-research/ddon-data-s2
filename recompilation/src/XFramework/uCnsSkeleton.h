#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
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
class uModel;

// Declarations
class uCnsSkeleton;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uCnsSkeleton : public uConstraint
{
public:
    class MyDTI;
    class cCnsChild;
    class cNode;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cCnsChild : public uConstraint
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
        cCnsChild();
        virtual ~cCnsChild() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual void adjust(uModel::Joint* pjnt, uModel* pmod);  // vtable slot 29
        virtual void setResource(cResource* pRes) {}  // vtable slot 32
        virtual cResource* getResource();  // vtable slot 33
        virtual u32 getDependentJointNum();  // vtable slot 26
        virtual uModel::Joint* getDependentJoint(u32 Idx);  // vtable slot 27
    public:
        uCnsSkeleton* mpCnsSkeleton;  // offset: 0x98
        u32 mIndex;  // offset: 0xa0
        static MyDTI DTI;
    };
public:
    class cNode : public MtObject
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
        cNode();
        virtual ~cNode() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mJointNo;  // offset: 0x8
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
    uCnsSkeleton();
    virtual ~uCnsSkeleton();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void setResource(cResource* pRes) {}  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void adjust(uModel::Joint* pjnt, uModel* pmod) {}  // vtable slot 29
    virtual void adjust(u32 idx, uModel::Joint* pjnt, uModel* pmod) {}  // vtable slot 39
    virtual void remove();  // vtable slot 31
    virtual void update();  // vtable slot 30
    virtual void setPri(u32 pri);  // vtable slot 28
    virtual u32 getDependentJointNumIndex(u32 cnsIdx);  // vtable slot 40
    virtual uModel::Joint* getDependentJointIndex(u32 cnsIdx, u32 dependIdx);  // vtable slot 41
    virtual void reset() {}  // vtable slot 42
    void setNodeNum(u32 num);
    u32 getNodeNum();
    void setNode(cNode* pNode, u32 idx);
    cNode* getNode(u32 idx);
    bool insertNode(u32 idx);
    bool deleteNode(u32 idx);
protected:
    virtual cNode* createNode();  // vtable slot 43
    virtual void resetNodeRef() {}  // vtable slot 44
    virtual void resizeCnsChild();  // vtable slot 45
    virtual u32 getCnsChildNum();  // vtable slot 46
private:
    void clearNode();
protected:
    u32 mNodeNum;  // offset: 0x94
    cCnsChild* mpCnsChild;  // offset: 0x98
    cNode* * mppNodes;  // offset: 0xa0
    bool mIsReady;  // offset: 0xa8
public:
    static MyDTI DTI;
    static const u32 NODE_MAX = 255;
};

inline void* uCnsSkeleton::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uCnsSkeleton::getNodeNum() {
    return this->mNodeNum;
}

inline uCnsSkeleton::cNode* uCnsSkeleton::getNode(u32 idx) {
    return this->mppNodes[idx];
}

inline void* uCnsSkeleton::cCnsChild::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uCnsSkeleton::cNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uCnsSkeleton::cNode::cNode() {
    this->mJointNo = 255;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uCnsSkeleton::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uCnsSkeleton::cCnsChild::cCnsChild() {
    // unproven
}

inline MtAllocator* uCnsSkeleton::cCnsChild::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsSkeleton::cCnsChild::DTI);
}

inline void uCnsSkeleton::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsSkeleton::DTI)->memFree(p_addr);
}

inline void uCnsSkeleton::cCnsChild::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsSkeleton::cCnsChild::DTI)->memFree(p_addr);
}

inline void* uCnsSkeleton::cNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCnsSkeleton::cNode::DTI)->memAlloc(sz, align, ::uCnsSkeleton::cNode::DTI.::MtDTI::mID);
}

inline void uCnsSkeleton::cNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsSkeleton::cNode::DTI)->memFree(p_addr);
}
