#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/sCollision.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtCapsule;
class MtDTI;
class MtMatrix;
class MtOBB;
class MtPropertyList;
class MtSphere;
class cAttackParam;
class cCollIndex;
class cCollNode;
class cpObjCollisionBase;
class cpPawnThink;
class rAttackParam;
class rCollNode;
class sAIPawnNotice;
class uDDOModel;

// Declarations
class cHitNode;
class cHitNodeIterator;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cHitNode : public MtObject
{
    friend class cpObjCollisionBase;
    friend class cpPawnThink;
    friend class sAIPawnNotice;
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
    cHitNode();
    virtual ~cHitNode();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    rCollNode* getCollNodeRes() const;
    rAttackParam* getAttackParamRes() const;
    const cCollNode* getCollNode() const;
    const cAttackParam* getAttackParam() const;
    cAttackParam* getAttackParamFromAttackNo(u32 no) const;
    const cCollIndex* getCollIndex() const;
    void setSCollisionNodeAttr(u32 attr);
    void setAttackParam(const cAttackParam* pAttackParam);
    void setAttackParamFromAttackNo(u32 no);
    void setAttackParamRes(rAttackParam* mpr);
    bool isMotionSync() const;
    void setMotionSync(bool);
    cpObjCollisionBase* getObjCollision() const;
    u32 getGeomNum();
    const MtSphere* getSphere(u32 index) const;
    void setSphere(u32 index, const MtSphere& sphere);
    const MtCapsule* getCapsule(u32 index) const;
    void setCapsule(u32 index, const MtCapsule& capsule);
    const MtOBB* getOBB(u32 index) const;
    void setOBB(u32 index, const MtOBB& obb);
    void updateNode();
    u32 getUID() const;
    void kill();
    bool isNodeActive() const;
    void setNodeActive(bool active);
    void resetHitNode();
    u32 getOwnerUnique() const;
    uDDOModel* getOwnerUnit() const;
public:
    MtMatrix mWmat;  // offset: 0x10
    MtArray mGeomArray;  // offset: 0x50
protected:
    u32 mUID;  // offset: 0x70
    cpObjCollisionBase* mpObjCollision;  // offset: 0x78
    sCollision::Node* mpNode;  // offset: 0x80
    rCollNode* mpCollNodeRes;  // offset: 0x88
    rAttackParam* mpAttackParamRes;  // offset: 0x90
    cCollIndex* mpCollIndex;  // offset: 0x98
    cCollNode* mpCollNode;  // offset: 0xa0
    cAttackParam* mpAttackParam;  // offset: 0xa8
    cAttackParam* mpOrgAttackParam;  // offset: 0xb0
    s32 mSeqNo;  // offset: 0xb8
    bool mMotionSync;  // offset: 0xbc
    bool mKillReq;  // offset: 0xbd
    bool mIsActive;  // offset: 0xbe
public:
    static MyDTI DTI;
    static const u32 INVALID_OWNER_ID = 4294967295;
};

class cHitNodeIterator : public MtObject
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
    cHitNodeIterator();
    void begin(cpObjCollisionBase* pObjCollision);
    void next();
    bool isEnd();
    const cHitNode* getNode();
private:
    const cHitNode* mpNode;  // offset: 0x8
    const cpObjCollisionBase* mpObjCollision;  // offset: 0x10
    u32 mNodeIndex;  // offset: 0x18
    bool mIsEnd;  // offset: 0x1c
public:
    static MyDTI DTI;
};

inline void* cHitNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCollNode* cHitNode::getCollNodeRes() const {
    return this->mpCollNodeRes;
}

inline rAttackParam* cHitNode::getAttackParamRes() const {
    return this->mpAttackParamRes;
}

inline const cCollNode* cHitNode::getCollNode() const {
    return this->mpCollNode;
}

inline const cAttackParam* cHitNode::getAttackParam() const {
    return this->mpAttackParam;
}

inline u32 cHitNode::getUID() const {
    return this->mUID;
}

inline void* cHitNodeIterator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHitNodeIterator::cHitNodeIterator() {
    this->mIsEnd = false;
    this->mNodeIndex = 0;
    this->mpObjCollision = nullptr;
    this->mpNode = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cpObjCollisionBase* cHitNode::getObjCollision() const {
    return mpObjCollision;
}

inline void cHitNode::kill() {
    mKillReq = true;
}

inline MtAllocator* cHitNode::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHitNode::DTI);
}

inline void cHitNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHitNode::DTI)->memFree(p_addr);
}

inline void* cHitNodeIterator::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHitNodeIterator::DTI)->memAlloc(sz, align, ::cHitNodeIterator::DTI.::MtDTI::getID());
}

inline void cHitNodeIterator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHitNodeIterator::DTI)->memFree(p_addr);
}
