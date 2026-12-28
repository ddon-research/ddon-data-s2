#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtCollisionLinerTree.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "cAI.h"
#include "cAIService.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtArray;
class MtCapsule;
namespace MtCollisionUtil { class MtLinerTree; }
class MtDTI;
class MtMatrix;
class MtOBB;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtUI;
class MtVector3;
class cAIGraph;
class cAISvPathFinding;
class rAINavigationMeshList;
class uCoord;

// Declarations
class cAISvNavPathManager;
class cAISvPathManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;
using uintptr = __uintptr_t;

class cAISvPathManager : public cAIService
{
public:
    enum TREE_TRAVERSE_PARAMETER
    {
        GET_NODE = 1,
        GET_NODE_AROUND = 2,
        REPLACE_ATTRIBUTE = 4,
    };
    enum TYPE
    {
        DTI_ID = 0,
        UNIT_NAME = 1,
    };
public:
    class MyDTI;
    class ServiceInfo;
    class PartsInfo;
    struct Work;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ServiceInfo : public MtObject
    {
        friend class cAISvPathManager;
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
        ServiceInfo();
        virtual ~ServiceInfo();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void setPathFinding(cAISvPathFinding* pFind);
        cAISvPathFinding* getPathFinding();
        cAISvPathManager::PartsInfo* createUnit(uCoord* pUnit, bool f, u32& num);
        virtual bool GraphFunc(MtObject* adr1, u32& num, u32& index, f32& cost, u32& param);  // vtable slot 6
    protected:
        cAISvPathFinding* mpPath;  // offset: 0x8
        u32 mDTIid;  // offset: 0x10
    public:
        static MyDTI DTI;
    };
public:
    class PartsInfo : public MtObject
    {
        friend class cAISvPathManager;
    public:
        class MyDTI;
        struct Node;
        struct Link;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct Node
        {
        public:
            void init();
            void remove();
        public:
            bool mConnect;  // offset: 0x0
            u8 mNumberOfLink;  // offset: 0x1
            u16 mNumberOfAttribute;  // offset: 0x2
            u32* mpNodeAttribute;  // offset: 0x8
            u32 mIndex;  // offset: 0x10
            cAISvPathManager::PartsInfo::Link* mpLink;  // offset: 0x18
            cAIGraph::Link* mpParentToChild;  // offset: 0x20
            cAIGraph::Link* mpChildToParent;  // offset: 0x28
        };
    public:
        struct Link
        {
        public:
            void init();
            void remove();
        public:
            bool mEnable;  // offset: 0x0
            u16 mNumberOfAttribute;  // offset: 0x2
            u32* mpLinkAttribute;  // offset: 0x8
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
        PartsInfo();
        virtual ~PartsInfo();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void setMovement(bool f);
        void setNumberOfNode(u32 num);
        void setAABB(const MtAABB& aabb);
        void setUnit(uCoord* pCoord);
        void setService(u32 id);
        u32 getService();
        void setMatrixID(u32 id);
        u32 getMatrixID();
        void setKill(bool f);
        bool isKill();
        bool isMovement();
        bool isMove();
        u32 getNumberOfNode();
        Node* getNode(u32 index);
        MtAABB getAABB();
        uCoord* getUnit();
        void update(cAISvPathManager* pPath);
        void compellingUpdate(cAISvPathManager* pPath);
        void removeLink(u32 id);
        void removeLinkAll();
    protected:
        bool mKill;  // offset: 0x8
        bool mMovement;  // offset: 0x9
        bool mMove;  // offset: 0xa
        u8 mServiceID;  // offset: 0xb
        u16 mNumberOfNode;  // offset: 0xc
        u16 mNumberOfConnect;  // offset: 0xe
        u32 mMatrixID;  // offset: 0x10
        Node* mpNode;  // offset: 0x18
        u32* mpConnectNode;  // offset: 0x20
        cAIGraph* mpGraph;  // offset: 0x28
        MtAABB mAABB;  // offset: 0x30
        uCoord* mpUnit;  // offset: 0x50
        MtVector3 mOldPos;  // offset: 0x60
        MtVector3 mOldAngle;  // offset: 0x70
        MtCollisionUtil::MtLinerTree::cRegistInfo mColInfo;  // offset: 0x80
    public:
        static MyDTI DTI;
    };
public:
    struct Work
    {
    public:
        u32 param;  // offset: 0x0
        MtArray result;  // offset: 0x8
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
    cAISvPathManager();
    virtual ~cAISvPathManager();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void setNavigationList(rAINavigationMeshList* _pNavigationList);
    void removeNavigationList();
    cAISvPathFinding* getService(u32 index);
    u32 getNumberOfParts();
    PartsInfo* getParts(u32 index);
    u32 getNumberOfNode();
    cAIGraph::Node* getNode(const MtVector3& pos, bool f);
    cAIGraph::Node* getNodeCore(const MtVector3& pos, u32 param);
    virtual MtVector3 getNodePos(cAIGraph::Node* pNode);  // vtable slot 10
    PartsInfo* addUnit(uCoord* pUnit, bool f);
    void deleteUnit(uCoord* pUnit);
    void setAutoDelete(bool);
    void setManualUpdate(bool);
    void update();
    void setType(u8);
    void setLink(cAIGraph::Node* pNode, PartsInfo* pInfo, bool f);
    void setLink(const MtSphere& sphere, bool f, const MtMatrix& mat);
    void setLink(const MtCapsule& capsule, bool f, const MtMatrix& mat);
    void setLink(const MtAABB& aabb, bool f, const MtMatrix& mat);
    void setLink(const MtOBB& obb, bool f, const MtMatrix& mat);
    void setLink(u32 index, const MtVector3& pos, bool f);
    void setLink(u32 index, PartsInfo* pInfo, bool f);
    void setAttribute(cAIGraph::Node* pNode, PartsInfo* pInfo, u32 index, u32 attr, bool f);
    void setAttribute(const MtSphere& sphere, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtCapsule& capsule, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtAABB& aabb, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtOBB& obb, u32 index, u32 attr, bool f, const MtMatrix& mat);
protected:
    void autoUpdate();
    bool compare(uCoord* pUnit, u32 index);
    bool manualUpdate();
    u32 checkCollisionFunc(const MtAABB& TraverseAABB, void* pParam, uintptr param);
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtSphere& s, cAISvPathFinding* pPath);  // vtable slot 11
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, cAISvPathFinding* pPath);  // vtable slot 12
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtAABB& a, cAISvPathFinding* pPath);  // vtable slot 13
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtOBB& o, cAISvPathFinding* pPath);  // vtable slot 14
protected:
    u32 mNumberOfNode;  // offset: 0x30
    u16 mNumberOfService;  // offset: 0x34
    ServiceInfo* mpService;  // offset: 0x38
    MtArray mParts;  // offset: 0x40
    MtCollisionUtil::MtLinerTree mLinerTree;  // offset: 0x60
    MtCollisionUtil::MtLinerTree::CollisionCheckFunc mColFunc;  // offset: 0x130
    bool mListEnable;  // offset: 0x150
    bool mAutoDelete;  // offset: 0x151
    bool mManualUpdate;  // offset: 0x152
    bool mBeUpdate;  // offset: 0x153
    u8 mType;  // offset: 0x154
public:
    static MyDTI DTI;
};

class cAISvNavPathManager : public cAISvPathManager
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
    cAISvNavPathManager();
    virtual ~cAISvNavPathManager();
    virtual MtVector3 getNodePos(cAIGraph::Node* pNode);  // vtable slot 10
protected:
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtSphere& s, cAISvPathFinding* pPath);  // vtable slot 11
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, cAISvPathFinding* pPath);  // vtable slot 12
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtAABB& a, cAISvPathFinding* pPath);  // vtable slot 13
    virtual bool intersectNode(cAIGraph::Node* pNode, const MtOBB& o, cAISvPathFinding* pPath);  // vtable slot 14
public:
    static MyDTI DTI;
};

inline void* cAISvNavPathManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cAISvPathManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cAISvPathManager::ServiceInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAISvPathManager::ServiceInfo::ServiceInfo() {
    this->mpPath = nullptr;
    this->mDTIid = 0;
}

inline void* cAISvPathManager::PartsInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* cAISvNavPathManager::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvNavPathManager::DTI);
}

inline MtAllocator* cAISvPathManager::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvPathManager::DTI);
}

inline u32 cAISvPathManager::getNumberOfNode() {
    return mNumberOfNode;
}

inline cAISvPathManager::PartsInfo* cAISvPathManager::getParts(u32 index) {
    return index < mParts.length() ? static_cast<PartsInfo*>(mParts[index]) : nullptr;
}

inline cAISvPathFinding* cAISvPathManager::getService(u32 index) {
    return mpService[index].getPathFinding();
}

inline MtAllocator* cAISvPathManager::PartsInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvPathManager::PartsInfo::DTI);
}

inline u32 cAISvPathManager::PartsInfo::getMatrixID() {
    return mMatrixID;
}

inline cAISvPathManager::PartsInfo::Node* cAISvPathManager::PartsInfo::getNode(u32 index) {
    return index < mNumberOfNode ? &mpNode[index] : nullptr;
}

inline u32 cAISvPathManager::PartsInfo::getService() {
    return mServiceID;
}

inline void cAISvPathManager::PartsInfo::Link::remove() {
    if (mpLinkAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(mpLinkAttribute);
    }
}

inline cAISvPathFinding* cAISvPathManager::ServiceInfo::getPathFinding() {
    // unproven
    return mpPath;
}

inline void cAISvNavPathManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAISvNavPathManager::DTI)->memFree(p_addr);
}

inline void cAISvPathManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAISvPathManager::DTI)->memFree(p_addr);
}

inline void* cAISvPathManager::ServiceInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAISvPathManager::ServiceInfo::DTI)->memAlloc(sz, align, ::cAISvPathManager::ServiceInfo::DTI.::MtDTI::mID);
}

inline void cAISvPathManager::ServiceInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAISvPathManager::ServiceInfo::DTI)->memFree(p_addr);
}

inline void cAISvPathManager::PartsInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAISvPathManager::PartsInfo::DTI)->memFree(p_addr);
}
