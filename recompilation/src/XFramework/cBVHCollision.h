#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollisionMath.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"

#include "../MT/MtMemory.h"

// Forward declarations
class MtAABB;
class MtAABB4;
class MtAllocator;
namespace MtCollisionUtil { class MtVectorU4; }
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtGeometry;
class MtLineSegment;
class MtMatrix;
class MtRay;
class MtRayY;
namespace nCollisionUtil { struct LoadBuffer; }
class uDynamicSbc;

// Declarations
class cBVHCollision;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using u64 = __uint64_t;
using JOBHANDLE = u64;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uintptr_t = __uint64_t;
using u32 = unsigned int;
using uintptr = __uintptr_t;
namespace nCollision { using TRAVERSE_CALLBACK = u32(MtObject::*)(uintptr, u32, uintptr); }
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u8 = unsigned char;

class cBVHCollision : public MtObject
{
    friend class uDynamicSbc;
public:
    enum
    {
        CHILD_ID_LEFT = 0,
        CHILD_ID_RIGHT = 1,
        CHILD_ID_NUM = 2,
        CHILD_ID_OPT_LEFT_L = 0,
        CHILD_ID_OPT_LEFT_R = 1,
        CHILD_ID_OPT_RIGHT_L = 2,
        CHILD_ID_OPT_RIGHT_R = 3,
        CHILD_ID_OPT_NUM = 4,
    };
public:
    class MyDTI;
    struct TraverseStack;
    class NodeBinaryBasic;
    class NodeBinaryCommon;
    struct NodeQuad;
    struct NodeQuadBase;
    struct Header;
    struct NodeBinaryOptimize;
    class cWorkBuildOnlineFast;
    struct JobParamOfLine;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct alignas(16) TraverseStack
    {
    public:
        enum EREGIST_NODE_ID
        {
            eNODE_ID_COMMON = 0,
            eNODE_ID_NUM = 1,
        };
    public:
        void initializeBinary(cBVHCollision::NodeBinaryBasic*);
        void initializeQuad(cBVHCollision::NodeQuad*);
        cBVHCollision::TraverseStack& copy(cBVHCollision::TraverseStack& src);
        static void* operator new(size_t);
        static void* operator new[](size_t sz);
        static void* operator new(size_t, void*);
        static void* operator new[](size_t, void*);
        static void operator delete(void*);
        static void operator delete[](void* padr);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
        static MtAllocator* getAllocator();
        template <typename CAST_TYPE> CAST_TYPE* getRegistNode(EREGIST_NODE_ID NodeID);
        template <unsigned int GEOM_TYPE> void initializeBinaryOptimize(cBVHCollision::NodeBinaryOptimize& node, const MtGeometry& TraverseConvex);
        template <unsigned int GEOM_TYPE> void initializeQuad(cBVHCollision::NodeQuad* _pNodeOpt, const MtGeometry& TraverseConvex);
        template <unsigned int GEOM_TYPE> void initializeBinary(cBVHCollision::NodeBinaryBasic* _pNode, const MtGeometry& TraverseConvex);
    public:
        MtCollisionUtil::MtVectorU4 aFlgHitAll;  // offset: 0x0
        union
        {
        public:
            struct
            {
            public:
                u8 aFlgNode[4];  // offset: 0x0
            };  // offset: 0x0
            u32 aFlgNodeAll;  // offset: 0x0
        };  // offset: 0x10
        union
        {
        public:
            struct
            {
            public:
                u8 aFlgLeaf[4];  // offset: 0x0
            };  // offset: 0x0
            u32 aFlgLeafAll;  // offset: 0x0
        };  // offset: 0x14
        void* pRegistNodePtr[1];  // offset: 0x18
        u8 aFlgHit[4];  // offset: 0x20
    };
public:
    class NodeBinaryCommon
    {
    public:
        NodeBinaryCommon();
        void registNode(u16 NodeIndex, u32 cid);
        u8 isRegistedNode(u32 cid) const;
        void registLeaf(u16 LeafIndex, u32 cid);
        u8 isRegistedLeaf(u32 cid) const;
        u8 isRegistedAny(u32 cid) const;
        u16 getChildIndex(u32 cid) const;
        void setStatus(u8);
        u8 getStatus() const;
        static void* operator new(size_t);
        static void operator delete(void*);
        static void* operator new[](size_t);
        static void operator delete[](void*);
        void* memAlloc(u32);
        void memFree(void*);
        size_t memSize(void*);
    public:
        u16 ChildIndex[2];  // offset: 0x0
        u8 Status;  // offset: 0x4
    };
public:
    struct NodeQuadBase
    {
    public:
        void setRegistNodeStatus(u32);
        void setRegistLeafStatus(u32);
        u8 isRegistNode(u32) const;
        u8 isRegistLeaf(u32) const;
        u8 isRegistAny(u32 cid) const;
        u32 isRegistNodeAll() const;
        u32 isRegistLeafAll() const;
        u16 isRegistedChild(u32) const;
        u16 getChildIndex(u32 cid) const;
        static void* operator new(size_t);
        static void operator delete(void*);
        static void* operator new[](size_t);
        static void operator delete[](void*);
        void* memAlloc(u32);
        void memFree(void*);
        size_t memSize(void*);
    public:
        union
        {
        public:
            struct
            {
            public:
                u8 Status;  // offset: 0x0
                u8 Status0;  // offset: 0x1
                u8 Status1;  // offset: 0x2
                u8 Status2;  // offset: 0x3
            };  // offset: 0x0
            u32 StatusU32;  // offset: 0x0
        };  // offset: 0x0
        u16 ChildIndex[4];  // offset: 0x4
        u32 _padding;  // offset: 0xc
    };
public:
    struct Header
    {
    public:
        const MtAABB& getBoundingAABB() const;
        static void* operator new(size_t);
        static void operator delete(void*);
        static void* operator new[](size_t);
        static void operator delete[](void*);
        void* memAlloc(u32);
        void memFree(void*);
        size_t memSize(void*);
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
        u32 type;  // offset: 0x8
        MtAABB aabb;  // offset: 0x10
        u32 NodeNum;  // offset: 0x30
        u32 LeafNum;  // offset: 0x34
        bool FlgBasicAllocedMultiple;  // offset: 0x38
        bool FlgNodeOutsideAllocateMemory;  // offset: 0x39
    };
public:
    struct NodeBinaryOptimize
    {
    public:
        const MtAABB& getChildAABB(u32) const;
        void setChildAABB(const MtAABB&, u32);
        void registNode(u16, u32);
        u8 isRegistedNode(u32 cid) const;
        void registLeaf(u16, u32);
        u8 isRegistedLeaf(u32 cid) const;
        u8 isRegistedAny(u32 cid) const;
        u16 getChildIndex(u32 cid) const;
        void setStatus(u8);
        u8 getStatus() const;
        static void* operator new(size_t);
        static void operator delete(void*);
        static void* operator new[](size_t);
        static void operator delete[](void*);
        void* memAlloc(u32);
        void memFree(void*);
        size_t memSize(void*);
    public:
        MtAABB ChildAABB[2];  // offset: 0x0
        cBVHCollision::NodeBinaryCommon NodeCommon;  // offset: 0x40
    };
public:
    class cWorkBuildOnlineFast : public MtObject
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
        cWorkBuildOnlineFast();
        virtual ~cWorkBuildOnlineFast();
        void allocateOnlineStack();
        void initializeBuildOnlineFastOutsideParam(MtAABB* aabbArray);
        void* memAlloc(size_t s);
        void memFree(void* padr);
        size_t memSize(void*);
    public:
        bool mFlgMyLocalAABB;  // offset: 0x8
        MtAABB* mpLocalAABB;  // offset: 0x10
        s32 mNowNodeUseID;  // offset: 0x18
        s32 mNowNodeMax;  // offset: 0x1c
        bool mFlgUsedBuildOnlineFast;  // offset: 0x20
        cBVHCollision::JobParamOfLine* mpStackOnlineBuildAll;  // offset: 0x28
        cBVHCollision::JobParamOfLine* mpStackOnlineBuild[19];  // offset: 0x30
        u32 mNestIndex[25];  // offset: 0xc8
        u32 mNestNum;  // offset: 0x12c
        static MyDTI DTI;
    };
public:
    struct JobParamOfLine
    {
    public:
        void initialize(cBVHCollision::NodeBinaryBasic*, u32, u32, u32);
    public:
        JOBHANDLE handle;  // offset: 0x0
        cBVHCollision::NodeBinaryBasic* pRootNode;  // offset: 0x8
        u32 LeafOffset;  // offset: 0x10
        u32 LeafNum;  // offset: 0x14
        u32 Nest;  // offset: 0x18
    };
public:
    class NodeBinaryBasic
    {
    public:
        NodeBinaryBasic();
        ~NodeBinaryBasic();
        void registNode(cBVHCollision::NodeBinaryBasic* pSet, u32 cid);
        cBVHCollision::NodeBinaryBasic* getNodePtr(u32 cid) const;
        void registNoDelete(u32 cid);
        void unregistNoDelete(u32);
        bool isRegistedNoDelete(u32 cid) const;
        const MtAABB& getAABB() const;
        void setAABB(const MtAABB& aabb);
        bool isIntersectRayY(const MtRayY&) const;
        bool isIntersectRay(const MtRay&) const;
        bool isIntersectLS(const MtLineSegment&) const;
        bool isIntersectAABB(const MtAABB&) const;
        bool isIntersectRayY(u32, const MtRayY&) const;
        bool isIntersectRay(u32, const MtRay&) const;
        bool isIntersectLS(u32, const MtLineSegment&) const;
        bool isIntersectAABB(u32, const MtAABB&) const;
        bool isIntersect(const MtGeometry&) const;
        bool isIntersect(u32, const MtGeometry&) const;
        void registNode(u16 NodeIndex, u32 cid);
        u8 isRegistedNode(u32 cid) const;
        void registLeaf(u16 LeafIndex, u32 cid);
        u8 isRegistedLeaf(u32 cid) const;
        u8 isRegistedAny(u32) const;
        u16 getChildIndex(u32 cid) const;
        void setStatus(u8);
        u8 getStatus() const;
        static void* operator new(size_t);
        static void* operator new[](size_t sz);
        static void* operator new(size_t, void*);
        static void* operator new[](size_t, void*);
        static void operator delete(void* padr);
        static void operator delete[](void* padr);
        void* memAlloc(size_t);
        void memFree(void*);
        size_t memSize(void*);
        static MtAllocator* getAllocator();
        template <unsigned int GEOM_TYPE_ID> bool isIntersectTemplate(u32 cid, const MtGeometry& geom) const;
        template <unsigned int GEOM_TYPE_ID> bool isIntersectTemplate(const MtGeometry& geom) const;
    public:
        MtAABB ThisAABB;  // offset: 0x0
        cBVHCollision::NodeBinaryCommon NodeCommon;  // offset: 0x20
        bool aFlgDelete[2];  // offset: 0x26
        cBVHCollision::NodeBinaryBasic* pChild[2];  // offset: 0x28
    };
public:
    struct NodeQuad : public cBVHCollision::NodeQuadBase
    {
    public:
        void initialize(const MtAABB& aabb);
        void initialize(const MtAABB4& aabb4);
        MtCollisionUtil::MtVectorU4 isIntersectRayYAll(const MtRayY& rayY) const;
        MtCollisionUtil::MtVectorU4 isIntersectRayAll(const MtRay& ray) const;
        MtCollisionUtil::MtVectorU4 isIntersectLSAll(const MtLineSegment& ls) const;
        MtCollisionUtil::MtVectorU4 isIntersectAABBAll(const MtAABB& aabb) const;
        MtCollisionUtil::MtVectorU4 isIntersectAABB4All(const MtAABB4& aabb) const;
        MtAABB getChildAABB(u32 ChildIdx) const;
        static void* operator new(size_t);
        static void operator delete(void*);
        static void* operator new[](size_t);
        static void operator delete[](void*);
        void* memAlloc(u32);
        void memFree(void*);
        size_t memSize(void*);
        template <unsigned int GEOM_TYPE_ID> MtCollisionUtil::MtVectorU4 isIntersectAll(const MtGeometry& geom) const;
    public:
        MtAABB4 NodeAABB;  // offset: 0x10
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
    cBVHCollision();
    virtual ~cBVHCollision();
    bool load(MtDataReader& fin, nCollisionUtil::LoadBuffer* pBuffer);
    bool save(MtDataWriter& fout);
    bool loadCore(MtDataReader& fin, bool FlgEndianChenge, nCollisionUtil::LoadBuffer* pBuffer);
    bool saveCore(MtDataWriter& fout, bool FlgEndianChange);
    void clear();
    void allocateOnlineStack();
    u32 getInsideWorkSize() const;
    void buildOnlineFast(const MtAABB& TotalAABB, MtAABB* aabbArray, bool FlgForceRebuild);
    bool copy(cBVHCollision& src, const MtMatrix& mat);
    void registOwnerOnlineFastOnly(MtObject* pOwner, u32 LeafNum);
    const MtAABB& getRootAABB() const;
    u32 getLeafNum() const;
protected:
    void buildOnlineFast_MemoryAllocate();
    void buildOnlineFastCore(bool FlgForceRebuild);
    void registOwnerCore(MtObject* pOwner, u32 LeafNum, bool FlgUseOnline, bool FlgUseOnlineFastOnly);
    void countNodeAndLeaf(NodeBinaryBasic& NowNode, u32& NodeCount, u32& LeafCount);
    void deleteNodeBinaryBase();
    void deleteNodeBinaryBaseCore(NodeBinaryBasic* pNowNode);
    static void initializeBVHSystemBuffer();
    static void releaseBVHSystemBuffer();
public:
    void* memAlloc(u32 size);
    void memFree(void* p_addr);
protected:
    template <typename FUNC_TYPE> u32 traverseQuad(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, const u32 ThreadIndex);
    template <typename FUNC_TYPE> u32 traverseBinaryOptimize(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, const u32 ThreadIndex);
    template <typename FUNC_TYPE> u32 traverseBinary(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, const u32 ThreadIndex);
public:
    template <typename FUNC_TYPE> u32 traverse(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, u32 ThreadIndex);
protected:
    template <typename FUNC_TYPE> u32 traverseBinaryOptimizeOnce(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, const u32 ThreadIndex);
    template <typename FUNC_TYPE> u32 traverseBinaryOnce(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, const u32 ThreadIndex);
public:
    template <typename FUNC_TYPE> u32 traverseOnce(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, u32 ThreadIndex);
protected:
    template <typename FUNC_TYPE> u32 traverseQuadOnce(const MtGeometry& TraverseConvex, MtObject* pOwner, FUNC_TYPE pCallback, uintptr CallbackParam, const u32 ThreadIndex);
    template <unsigned int GEOM_TYPE, bool FLG_HITEND> u32 traverseBinaryOptimizeCore(const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam, const u32 ThreadIndex);
    template <unsigned int GEOM_TYPE, bool FLG_HITEND> u32 traverseQuadCore(const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam, const u32 ThreadIndex);
    template <unsigned int GEOM_TYPE, bool FLG_HITEND> u32 traverseQuadCore_Recurcive(NodeQuad* pNowNode, const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam);
    template <unsigned int GEOM_TYPE, bool FLG_HITEND> u32 traverseBinaryCore(const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam, const u32 ThreadIndex);
protected:
    Header mHeader;  // offset: 0x10
    NodeBinaryBasic* mpRootNodeBinary;  // offset: 0x50
    NodeBinaryOptimize* mpRootNodeBinaryOptimize;  // offset: 0x58
    NodeQuad* mpRootNodeQuad;  // offset: 0x60
    u16* mpLeafIndexArray;  // offset: 0x68
    cWorkBuildOnlineFast* mpBuildOnlineWork;  // offset: 0x70
public:
    static MyDTI DTI;
    static const u32 CBVHCOLLISION_VERSION;
    static const u16 INVALID_INDEX = 65535;
    static const u32 MAX_JOBNUM = 32;
    static const u32 MAX_NEST = 25;
    static const u8 TRAVERSE_STACK_NUM = 255;
    static const u32 BUILD_ONLINE_MAX_STACK = 19;
    static const u8 TRAVERSE_MAX_NEST = 2;
protected:
    static TraverseStack* mpTraverseStack[2][19];
    static u32 mTraverseStackNest[19];
};

inline void* cBVHCollision::cWorkBuildOnlineFast::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cBVHCollision::NodeBinaryBasic::operator delete(void* padr) {
    MtMemory::mpAllocatorType[12]->memFree(padr);
}

inline void cBVHCollision::NodeBinaryBasic::operator delete[](void* padr) {
    MtMemory::mpAllocatorType[12]->memFree(padr);
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomRay.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMemoryAllocator.h"

template <unsigned int GEOM_TYPE, bool FLG_HITEND>
u32 cBVHCollision::traverseQuadCore(const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam, const u32 ThreadIndex) {
    if (ThreadIndex >= 19) {
        return traverseQuadCore_Recurcive<GEOM_TYPE, FLG_HITEND>(mpRootNodeQuad, TraverseConvex, pOwner, pCallback, CallbackParam);
    }
    __builtin_prefetch(mpRootNodeQuad);
    TraverseStack* pRootStack = mpTraverseStack[mTraverseStackNest[ThreadIndex]++][ThreadIndex];
    u32 StackNum = 0;
    u32 ret = 0;
    const bool FlgHitEnd = FLG_HITEND;
    TraverseStack NowStack;
    pRootStack[StackNum++].initializeQuad<GEOM_TYPE>(mpRootNodeQuad, TraverseConvex);
    do {
        NowStack.copy(pRootStack[--StackNum]);
        const NodeQuad& NowNode = *NowStack.getRegistNode<NodeQuad>(TraverseStack::eNODE_ID_COMMON);
        if (NowStack.aFlgHitAll.getElem(CHILD_ID_OPT_LEFT_L) != 0) {
            const u32 ChildIndex = NowNode.getChildIndex(CHILD_ID_OPT_LEFT_L);
            const u8 FlgNodeEnable = NowStack.aFlgNode[CHILD_ID_OPT_LEFT_L];
            const u8 FlgLeafEnable = NowStack.aFlgLeaf[CHILD_ID_OPT_LEFT_L];
            if (FlgNodeEnable) {
                __builtin_prefetch(&mpRootNodeQuad[ChildIndex]);
                TraverseStack& StackNew = pRootStack[StackNum++];
                StackNew.initializeQuad<GEOM_TYPE>(&mpRootNodeQuad[ChildIndex], TraverseConvex);
            } else if (FlgLeafEnable) {
                ret |= (pOwner->*pCallback)(CallbackParam, ChildIndex, 0);
                if (FlgHitEnd && ret != 0) {
                    mTraverseStackNest[ThreadIndex]--;
                    return ret;
                }
            }
        }
        if (NowStack.aFlgHitAll.getElem(CHILD_ID_OPT_LEFT_R) != 0) {
            const u32 ChildIndex = NowNode.getChildIndex(CHILD_ID_OPT_LEFT_R);
            const u8 FlgNodeEnable = NowStack.aFlgNode[CHILD_ID_OPT_LEFT_R];
            const u8 FlgLeafEnable = NowStack.aFlgLeaf[CHILD_ID_OPT_LEFT_R];
            if (FlgNodeEnable) {
                __builtin_prefetch(&mpRootNodeQuad[ChildIndex]);
                TraverseStack& StackNew = pRootStack[StackNum++];
                StackNew.initializeQuad<GEOM_TYPE>(&mpRootNodeQuad[ChildIndex], TraverseConvex);
            } else if (FlgLeafEnable) {
                ret |= (pOwner->*pCallback)(CallbackParam, ChildIndex, 0);
                if (FlgHitEnd && ret != 0) {
                    mTraverseStackNest[ThreadIndex]--;
                    return ret;
                }
            }
        }
        if (NowStack.aFlgHitAll.getElem(CHILD_ID_OPT_RIGHT_L) != 0) {
            const u32 ChildIndex = NowNode.getChildIndex(CHILD_ID_OPT_RIGHT_L);
            const u8 FlgNodeEnable = NowStack.aFlgNode[CHILD_ID_OPT_RIGHT_L];
            const u8 FlgLeafEnable = NowStack.aFlgLeaf[CHILD_ID_OPT_RIGHT_L];
            if (FlgNodeEnable) {
                __builtin_prefetch(&mpRootNodeQuad[ChildIndex]);
                TraverseStack& StackNew = pRootStack[StackNum++];
                StackNew.initializeQuad<GEOM_TYPE>(&mpRootNodeQuad[ChildIndex], TraverseConvex);
            } else if (FlgLeafEnable) {
                ret |= (pOwner->*pCallback)(CallbackParam, ChildIndex, 0);
                if (FlgHitEnd && ret != 0) {
                    mTraverseStackNest[ThreadIndex]--;
                    return ret;
                }
            }
        }
        if (NowStack.aFlgHitAll.getElem(CHILD_ID_OPT_RIGHT_R) != 0) {
            const u32 ChildIndex = NowNode.getChildIndex(CHILD_ID_OPT_RIGHT_R);
            const u8 FlgNodeEnable = NowStack.aFlgNode[CHILD_ID_OPT_RIGHT_R];
            const u8 FlgLeafEnable = NowStack.aFlgLeaf[CHILD_ID_OPT_RIGHT_R];
            if (FlgNodeEnable) {
                __builtin_prefetch(&mpRootNodeQuad[ChildIndex]);
                TraverseStack& StackNew = pRootStack[StackNum++];
                StackNew.initializeQuad<GEOM_TYPE>(&mpRootNodeQuad[ChildIndex], TraverseConvex);
            } else if (FlgLeafEnable) {
                ret |= (pOwner->*pCallback)(CallbackParam, ChildIndex, 0);
                if (FlgHitEnd && ret != 0) {
                    mTraverseStackNest[ThreadIndex]--;
                    return ret;
                }
            }
        }
    } while (StackNum != 0);
    mTraverseStackNest[ThreadIndex]--;
    return ret;
}

template <unsigned int GEOM_TYPE, bool FLG_HITEND>
u32 cBVHCollision::traverseQuadCore_Recurcive(cBVHCollision::NodeQuad* pNowNode, const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam) {
    u32 ret = 0;
    const bool FlgHitEnd = FLG_HITEND;
    TraverseStack NowStack;
    NowStack.initializeQuad<GEOM_TYPE>(pNowNode, TraverseConvex);
    for (u32 i = 0; i < CHILD_ID_OPT_NUM; i++) {
        if (NowStack.aFlgHitAll.getElem(i) != 0) {
            const u32 ChildIndex = NowStack.getRegistNode<NodeQuad>(TraverseStack::eNODE_ID_COMMON)->getChildIndex(i);
            const u8 FlgLeafEnable = NowStack.aFlgLeaf[i];
            const u8 FlgNodeEnable = NowStack.aFlgNode[i];
            if (FlgNodeEnable) {
                ret |= traverseQuadCore_Recurcive<GEOM_TYPE, FLG_HITEND>(&mpRootNodeQuad[ChildIndex], TraverseConvex, pOwner, pCallback, CallbackParam);
                if (FlgHitEnd && ret != 0) {
                    return ret;
                }
            } else if (FlgLeafEnable) {
                ret |= (pOwner->*pCallback)(CallbackParam, ChildIndex, 0);
                if (FlgHitEnd && ret != 0) {
                    return ret;
                }
            }
        }
    }
    return ret;
}

template <unsigned int GEOM_TYPE, bool FLG_HITEND>
u32 cBVHCollision::traverseBinaryCore(const MtGeometry& TraverseConvex, MtObject* pOwner, nCollision::TRAVERSE_CALLBACK pCallback, uintptr CallbackParam, const u32 ThreadIndex) {
    const u32 GeometryType = GEOM_TYPE;
    if (GeometryType == MtGeometry::TYPE_AABB) {
        if (!MtCollision::intersect(getRootAABB(), static_cast<const MtGeomAABB&>(TraverseConvex).mAABB)) {
            return 0;
        }
    } else if (GeometryType == MtGeometry::TYPE_LINESEGMENT) {
        if (!MtCollision::intersect(getRootAABB(), static_cast<const MtGeomLineSegment&>(TraverseConvex).mLineSegment)) {
            return 0;
        }
    } else {
        if (!TraverseConvex.isIntersect(getRootAABB())) {
            return 0;
        }
    }
    if (mpBuildOnlineWork == nullptr) {
        return 0;
    }
    TraverseStack* pRootStack = mpTraverseStack[mTraverseStackNest[ThreadIndex]++][ThreadIndex];
    u32 StackNum = 0;
    u32 ret = 0;
    u32 c = 0;
    const bool FlgHitEnd = FLG_HITEND;
    const bool FlgEnableLeafAABB = mpBuildOnlineWork->mpLocalAABB != nullptr;
    pRootStack[StackNum++].initializeBinary<GEOM_TYPE>(mpRootNodeBinary, TraverseConvex);
    do {
        TraverseStack NowStack = pRootStack[--StackNum];
        const NodeBinaryBasic& NowNode = *NowStack.getRegistNode<NodeBinaryBasic>(TraverseStack::eNODE_ID_COMMON);
        for (c = 0; c < CHILD_ID_NUM; c++) {
            if (NowStack.aFlgHit[c]) {
                if (NowStack.aFlgNode[c]) {
                    TraverseStack& StackNew = pRootStack[StackNum++];
                    StackNew.initializeBinary<GEOM_TYPE>(NowNode.getNodePtr(c), TraverseConvex);
                } else if (NowStack.aFlgLeaf[c]) {
                    const u32 ChildIndex = NowNode.getChildIndex(c);
                    if (FlgEnableLeafAABB) {
                        if (!TraverseConvex.isIntersect(mpBuildOnlineWork->mpLocalAABB[ChildIndex])) {
                            continue;
                        }
                    }
                    const u32 NowRet = (pOwner->*pCallback)(CallbackParam, ChildIndex, 0);
                    ret |= NowRet;
                    if (FlgHitEnd && ret != 0) {
                        return ret;
                    }
                }
            }
        }
    } while (StackNum != 0);
    mTraverseStackNest[ThreadIndex]--;
    return ret;
}

template <typename CAST_TYPE>
CAST_TYPE* cBVHCollision::TraverseStack::getRegistNode(cBVHCollision::TraverseStack::EREGIST_NODE_ID NodeID) {
    return static_cast<CAST_TYPE*>(pRegistNodePtr[NodeID]);
}

template <unsigned int GEOM_TYPE>
void cBVHCollision::TraverseStack::initializeQuad(cBVHCollision::NodeQuad* _pNodeOpt, const MtGeometry& TraverseConvex) {
    if (GEOM_TYPE == MtGeometry::TYPE_RAY_Y) {
        aFlgHitAll = _pNodeOpt->isIntersectRayYAll(static_cast<const MtGeomRayY&>(TraverseConvex).mRayY);
    } else if (GEOM_TYPE == MtGeometry::TYPE_RAY) {
        aFlgHitAll = _pNodeOpt->isIntersectRayAll(static_cast<const MtGeomRay&>(TraverseConvex).mRay);
    } else if (GEOM_TYPE == MtGeometry::TYPE_LINESEGMENT) {
        aFlgHitAll = _pNodeOpt->isIntersectLSAll(static_cast<const MtGeomLineSegment&>(TraverseConvex).mLineSegment);
    } else {
        aFlgHitAll = _pNodeOpt->isIntersectAABBAll(static_cast<const MtGeomAABB&>(TraverseConvex).mAABB);
    }
    pRegistNodePtr[eNODE_ID_COMMON] = _pNodeOpt;
    aFlgLeafAll = _pNodeOpt->isRegistLeafAll();
    aFlgNodeAll = _pNodeOpt->isRegistNodeAll();
}

template <unsigned int GEOM_TYPE>
void cBVHCollision::TraverseStack::initializeBinary(cBVHCollision::NodeBinaryBasic* _pNode, const MtGeometry& TraverseConvex) {
    pRegistNodePtr[eNODE_ID_COMMON] = _pNode;
    aFlgLeaf[CHILD_ID_LEFT] = _pNode->isRegistedLeaf(CHILD_ID_LEFT);
    aFlgLeaf[CHILD_ID_RIGHT] = _pNode->isRegistedLeaf(CHILD_ID_RIGHT);
    aFlgNode[CHILD_ID_LEFT] = _pNode->isRegistedNode(CHILD_ID_LEFT);
    aFlgNode[CHILD_ID_RIGHT] = _pNode->isRegistedNode(CHILD_ID_RIGHT);
    bool hitLeft = true;
    if (_pNode->isRegistedNode(CHILD_ID_LEFT)) {
        const cBVHCollision::NodeBinaryBasic* child = _pNode->pChild[CHILD_ID_LEFT];
        if (GEOM_TYPE == MtGeometry::TYPE_AABB) {
            hitLeft = MtCollision::intersect(child->getAABB(), static_cast<const MtGeomAABB&>(TraverseConvex).mAABB);
        } else if (GEOM_TYPE == MtGeometry::TYPE_LINESEGMENT) {
            hitLeft = MtCollision::intersect(child->getAABB(), static_cast<const MtGeomLineSegment&>(TraverseConvex).mLineSegment);
        } else {
            hitLeft = TraverseConvex.isIntersect(child->getAABB());
        }
    }
    aFlgHit[CHILD_ID_LEFT] = hitLeft;
    bool hitRight = true;
    if (_pNode->isRegistedNode(CHILD_ID_RIGHT)) {
        const cBVHCollision::NodeBinaryBasic* child = _pNode->pChild[CHILD_ID_RIGHT];
        if (GEOM_TYPE == MtGeometry::TYPE_AABB) {
            hitRight = MtCollision::intersect(child->getAABB(), static_cast<const MtGeomAABB&>(TraverseConvex).mAABB);
        } else if (GEOM_TYPE == MtGeometry::TYPE_LINESEGMENT) {
            hitRight = MtCollision::intersect(child->getAABB(), static_cast<const MtGeomLineSegment&>(TraverseConvex).mLineSegment);
        } else {
            hitRight = TraverseConvex.isIntersect(child->getAABB());
        }
    }
    aFlgHit[CHILD_ID_RIGHT] = hitRight;
}

inline MtAllocator* cBVHCollision::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline const MtAABB& cBVHCollision::getRootAABB() const {
    // unproven
    return mHeader.getBoundingAABB();
}

inline void* cBVHCollision::memAlloc(u32 size) {
    // unproven
    return getAllocator()->memAlloc(size, 16);
}

inline void cBVHCollision::memFree(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBVHCollision::DTI)->memFree(p_addr);
}

inline const MtAABB& cBVHCollision::Header::getBoundingAABB() const {
    // unproven
    return aabb;
}

inline cBVHCollision::NodeBinaryBasic::NodeBinaryBasic() {
    ThisAABB = MtAABB::Empty;
    aFlgDelete[0] = false;
    aFlgDelete[1] = false;
    pChild[0] = nullptr;
    pChild[1] = nullptr;
}

inline const MtAABB& cBVHCollision::NodeBinaryBasic::getAABB() const {
    // unproven
    return ThisAABB;
}

inline u16 cBVHCollision::NodeBinaryBasic::getChildIndex(u32 cid) const {
    // unproven
    return NodeCommon.getChildIndex(cid);
}

inline cBVHCollision::NodeBinaryBasic* cBVHCollision::NodeBinaryBasic::getNodePtr(u32 cid) const {
    // unproven
    return pChild[cid];
}

inline u8 cBVHCollision::NodeBinaryBasic::isRegistedLeaf(u32 cid) const {
    // unproven
    return NodeCommon.isRegistedLeaf(cid);
}

inline u8 cBVHCollision::NodeBinaryBasic::isRegistedNode(u32 cid) const {
    // unproven
    return NodeCommon.isRegistedNode(cid);
}

inline void* cBVHCollision::NodeBinaryBasic::operator new[](size_t sz) {
    // unproven
    return MtMemory::getAllocator(12)->memAlloc(sz, 16);
}

inline void cBVHCollision::NodeBinaryBasic::registLeaf(u16 LeafIndex, u32 cid) {
    NodeCommon.registLeaf(LeafIndex, cid);
}

inline void cBVHCollision::NodeBinaryBasic::registNode(cBVHCollision::NodeBinaryBasic* pSet, u32 cid) {
    pChild[cid] = pSet;
    NodeCommon.registNode(0, cid);
}

inline void cBVHCollision::NodeBinaryBasic::setAABB(const MtAABB& aabb) {
    ThisAABB = aabb;
}

inline cBVHCollision::NodeBinaryCommon::NodeBinaryCommon() {
    // unproven
    ChildIndex[0] = 0;
    ChildIndex[1] = 0;
    Status = 0;
}

inline u16 cBVHCollision::NodeBinaryCommon::getChildIndex(u32 cid) const {
    // unproven
    return ChildIndex[cid];
}

inline u8 cBVHCollision::NodeBinaryCommon::isRegistedLeaf(u32 cid) const {
    // unproven
    return Status & (4 << cid);
}

inline u8 cBVHCollision::NodeBinaryCommon::isRegistedNode(u32 cid) const {
    // unproven
    return Status & (1 << cid);
}

inline void cBVHCollision::NodeBinaryCommon::registLeaf(u16 LeafIndex, u32 cid) {
    Status |= (4u << cid);
    ChildIndex[cid] = LeafIndex;
}

inline void cBVHCollision::NodeBinaryCommon::registNode(u16 NodeIndex, u32 cid) {
    Status |= (1u << cid);
    ChildIndex[cid] = NodeIndex;
}

inline MtAABB cBVHCollision::NodeQuad::getChildAABB(u32 ChildIdx) const {
    return NodeAABB.getAABB(ChildIdx);
}

inline u16 cBVHCollision::NodeQuadBase::getChildIndex(u32 cid) const {
    // unproven
    return ChildIndex[cid];
}

inline u8 cBVHCollision::NodeQuadBase::isRegistAny(u32 cid) const {
    return Status & (0x11 << cid);
}

inline u32 cBVHCollision::NodeQuadBase::isRegistLeafAll() const {
    // unproven
    return StatusU32 & 0x80402010;
}

inline u32 cBVHCollision::NodeQuadBase::isRegistNodeAll() const {
    // unproven
    return StatusU32 & 0x08040201;
}

inline cBVHCollision::TraverseStack& cBVHCollision::TraverseStack::copy(cBVHCollision::TraverseStack& src) {
    // unproven
    __builtin_memcpy(this, &src, sizeof(*this));
    return *this;
}

inline void* cBVHCollision::TraverseStack::operator new[](size_t sz) {
    // unproven
    return MtMemory::getAllocator(13)->memAlloc(sz, 16);
}

inline void cBVHCollision::cWorkBuildOnlineFast::memFree(void* padr) {
    ::MtMemoryAllocator::getAllocator(::cBVHCollision::cWorkBuildOnlineFast::DTI)->memFree(padr);
}

inline void cBVHCollision::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBVHCollision::DTI)->memFree(p_addr);
}

inline void* cBVHCollision::cWorkBuildOnlineFast::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cBVHCollision::cWorkBuildOnlineFast::DTI)->memAlloc(sz, align, ::cBVHCollision::cWorkBuildOnlineFast::DTI.::MtDTI::mID);
}

inline void cBVHCollision::cWorkBuildOnlineFast::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cBVHCollision::cWorkBuildOnlineFast::DTI)->memFree(p_addr);
}
