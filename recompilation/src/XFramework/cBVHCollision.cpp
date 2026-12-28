// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cBVHCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "nCollision.h"

#include "../MT/MtDataReader.h"
#include "nCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cBVHCollision::TraverseStack* cBVHCollision::mpTraverseStack[2][19];

u32 cBVHCollision::mTraverseStackNest[19];

MtObject* cBVHCollision::cWorkBuildOnlineFast::MyDTI::newInstance() const {
    return new (16u) cBVHCollision::cWorkBuildOnlineFast;
}

cBVHCollision::cWorkBuildOnlineFast::~cWorkBuildOnlineFast() {
    if (mFlgMyLocalAABB && mpLocalAABB != nullptr) {
        memFree(mpLocalAABB);
    }
    if (mpStackOnlineBuildAll != nullptr) {
        memFree(mpStackOnlineBuildAll);
    }
}

MtObject* cBVHCollision::MyDTI::newInstance() const {
    return new (16u) cBVHCollision;
}

void* cBVHCollision::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cBVHCollision::DTI)->memAlloc(sz, align, cBVHCollision::DTI.mID);
}

void* cBVHCollision::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cBVHCollision::cBVHCollision() {
    memset(&mHeader, 0, sizeof(mHeader));
    mpRootNodeBinary = nullptr;
    mpRootNodeBinaryOptimize = nullptr;
    mpRootNodeQuad = nullptr;
    mpLeafIndexArray = nullptr;
    mpBuildOnlineWork = nullptr;
}

cBVHCollision::~cBVHCollision() {
    clear();
}

void cBVHCollision::clear() {
    if (mHeader.FlgBasicAllocedMultiple) {
        deleteNodeBinaryBaseCore(mpRootNodeBinary);
        if (mpRootNodeBinary != nullptr) {
            delete[] mpRootNodeBinary;
            mpRootNodeBinary = nullptr;
        }
    } else if (mpRootNodeBinary != nullptr) {
        delete mpRootNodeBinary;
        mpRootNodeBinary = nullptr;
    }
    if (mpRootNodeBinaryOptimize != nullptr) {
        void* t5 = mpRootNodeBinaryOptimize;
        MtMemoryAllocator::getAllocator(cBVHCollision::DTI)->memFree(t5);
        mpRootNodeBinaryOptimize = nullptr;
    }
    if (!mHeader.FlgNodeOutsideAllocateMemory) {
        if (mpRootNodeQuad != nullptr) {
            void* t6 = mpRootNodeQuad;
            MtMemoryAllocator::getAllocator(cBVHCollision::DTI)->memFree(t6);
            mpRootNodeQuad = nullptr;
        }
    } else {
        mpRootNodeQuad = nullptr;
    }
    if (mpLeafIndexArray != nullptr) {
        void* t7 = mpLeafIndexArray;
        MtMemoryAllocator::getAllocator(cBVHCollision::DTI)->memFree(t7);
        mpLeafIndexArray = nullptr;
    }
    if (mpBuildOnlineWork != nullptr) {
        delete mpBuildOnlineWork;
        mpBuildOnlineWork = nullptr;
    }
}

bool cBVHCollision::load(MtDataReader& fin, nCollisionUtil::LoadBuffer* pBuffer) {
    return loadCore(fin, false, pBuffer);
}

bool cBVHCollision::loadCore(MtDataReader& fin, bool FlgEndianChenge, nCollisionUtil::LoadBuffer* pBuffer) {
    clear();
    fin.read(&mHeader, sizeof(mHeader));
    const u32 MyMagic = 0x43485642;
    if (mHeader.magic != MyMagic) {
        memset(&mHeader, 0, sizeof(mHeader));
        return false;
    }
    if (mHeader.version != 0x77b17b24) {
        memset(&mHeader, 0, sizeof(mHeader));
        return false;
    }
    switch (mHeader.type) {
    case 1: {
        const u32 AllocateSize = sizeof(NodeQuad) * mHeader.NodeNum;
        if (pBuffer != nullptr) {
            mHeader.FlgNodeOutsideAllocateMemory = true;
            mpRootNodeQuad = static_cast<NodeQuad*>(pBuffer->allocate(AllocateSize));
        } else {
            mHeader.FlgNodeOutsideAllocateMemory = false;
            mpRootNodeQuad = static_cast<NodeQuad*>(MtMemoryAllocator::getAllocator(cBVHCollision::DTI)->memAlloc(AllocateSize, 16u));
        }
        fin.read(mpRootNodeQuad, AllocateSize);
        break;
    }
    case 2: {
        const u32 AllocateSize = sizeof(NodeBinaryOptimize) * mHeader.NodeNum;
        if (pBuffer != nullptr) {
            mHeader.FlgNodeOutsideAllocateMemory = true;
            mpRootNodeBinaryOptimize = static_cast<NodeBinaryOptimize*>(pBuffer->allocate(AllocateSize));
        } else {
            mHeader.FlgNodeOutsideAllocateMemory = false;
            mpRootNodeBinaryOptimize = static_cast<NodeBinaryOptimize*>(MtMemoryAllocator::getAllocator(cBVHCollision::DTI)->memAlloc(AllocateSize, 16u));
        }
        fin.read(mpRootNodeBinaryOptimize, sizeof(NodeBinaryOptimize) * mHeader.NodeNum);
        break;
    }
    }
    return true;
}

void cBVHCollision::buildOnlineFast(const MtAABB& TotalAABB, MtAABB* aabbArray, bool FlgForceRebuild) {
    buildOnlineFast_MemoryAllocate();
    mpBuildOnlineWork->mNowNodeUseID = 0;
    mpBuildOnlineWork->mFlgMyLocalAABB = false;
    mpBuildOnlineWork->mpLocalAABB = aabbArray;
    mHeader.aabb.minpos.x = TotalAABB.minpos.x;
    mHeader.aabb.minpos.y = TotalAABB.minpos.y;
    mHeader.aabb.minpos.z = TotalAABB.minpos.z;
    mHeader.aabb.minpos.pad_ = 0.0f;
    mHeader.aabb.maxpos.x = TotalAABB.maxpos.x;
    mHeader.aabb.maxpos.y = TotalAABB.maxpos.y;
    mHeader.aabb.maxpos.z = TotalAABB.maxpos.z;
    mHeader.aabb.maxpos.pad_ = 0.0f;
    buildOnlineFastCore(FlgForceRebuild);
}

void cBVHCollision::buildOnlineFast_MemoryAllocate() {
    if (mHeader.FlgBasicAllocedMultiple) {
        return;
    }
    if (mpBuildOnlineWork == nullptr) {
        return;
    }
    if (mpRootNodeBinary != nullptr) {
        delete mpRootNodeBinary;
        mpRootNodeBinary = nullptr;
    }
    if (mpRootNodeQuad != nullptr) {
        memFree(mpRootNodeQuad);
        mpRootNodeQuad = nullptr;
    }
    mHeader.FlgBasicAllocedMultiple = true;
    u32 NowNodeMax = 0;
    u32 BeforeCount = mHeader.LeafNum;
    while (BeforeCount > 1) {
        u32 NextLeafNum = BeforeCount / 2;
        if (NextLeafNum * 2 != BeforeCount) {
            NowNodeMax += NextLeafNum + 1;
            BeforeCount = NextLeafNum + 1;
        } else {
            NowNodeMax += NextLeafNum;
            BeforeCount = NextLeafNum;
        }
    }
    NowNodeMax++;
    mpRootNodeBinary = new NodeBinaryBasic[NowNodeMax];
    for (u32 i = 0; i < NowNodeMax; i++) {
        mpRootNodeBinary[i].aFlgDelete[0] = true;
        mpRootNodeBinary[i].aFlgDelete[1] = true;
    }
    mpBuildOnlineWork->mNowNodeMax = NowNodeMax;
}

void cBVHCollision::buildOnlineFastCore(bool FlgForceRebuild) {
    NodeBinaryBasic* pRootNodeBinary = mpRootNodeBinary;
    if (mpBuildOnlineWork == nullptr || mpBuildOnlineWork->mpLocalAABB == nullptr) {
        return;
    }
    if (!mpBuildOnlineWork->mFlgUsedBuildOnlineFast || FlgForceRebuild) {
        u32 NodeCount = 0;
        const u32 LoopNum = mHeader.LeafNum / 2;
        for (u32 i = 0; i < LoopNum; i++) {
            const u32 ofs = i * 2;
            const u32 UseIndex = NodeCount;
            const u32 LeafIndexL = ofs;
            const u32 LeafIndexR = ofs + 1;
            const MtAABB aabb = MtAABB::getMergeAABB(mpBuildOnlineWork->mpLocalAABB[LeafIndexL], mpBuildOnlineWork->mpLocalAABB[LeafIndexR]);
            (pRootNodeBinary + 1)[UseIndex].registLeaf(static_cast<u16>(LeafIndexL), CHILD_ID_LEFT);
            (pRootNodeBinary + 1)[UseIndex].registLeaf(static_cast<u16>(LeafIndexR), CHILD_ID_RIGHT);
            (pRootNodeBinary + 1)[UseIndex].setAABB(aabb);
            NodeCount++;
        }
        if (LoopNum * 2 != mHeader.LeafNum) {
            const u32 UseIndex = NodeCount;
            const u32 LeafIndexL = mHeader.LeafNum - 1;
            (pRootNodeBinary + 1)[UseIndex].registLeaf(static_cast<u16>(LeafIndexL), CHILD_ID_LEFT);
            (pRootNodeBinary + 1)[UseIndex].setAABB(mpBuildOnlineWork->mpLocalAABB[LeafIndexL]);
            NodeCount++;
        }
        mpBuildOnlineWork->mNestIndex[0] = 0;
        mpBuildOnlineWork->mNestNum = 1;
        u32 BeforeRootOffset = 0;
        u32 NowRootOffset = NodeCount;
        while (NodeCount > 1) {
            const u32 NowNodeNum = NodeCount;
            const u32 LoopNum = NowNodeNum / 2;
            mpBuildOnlineWork->mNestIndex[mpBuildOnlineWork->mNestNum] = NowRootOffset;
            NodeCount = 0;
            for (u32 i = 0; i < LoopNum; i++) {
                const u32 ofs = i * 2;
                const u32 UseIndex = NowRootOffset + NodeCount;
                const u32 LeafIndexL = BeforeRootOffset + ofs;
                const u32 LeafIndexR = BeforeRootOffset + ofs + 1;
                const MtAABB aabb = MtAABB::getMergeAABB((pRootNodeBinary + 1)[LeafIndexL].getAABB(), (pRootNodeBinary + 1)[LeafIndexR].getAABB());
                (pRootNodeBinary + 1)[UseIndex].registNode(&(pRootNodeBinary + 1)[LeafIndexL], CHILD_ID_LEFT);
                (pRootNodeBinary + 1)[UseIndex].registNode(&(pRootNodeBinary + 1)[LeafIndexR], CHILD_ID_RIGHT);
                (pRootNodeBinary + 1)[NodeCount].setAABB(aabb);
                NodeCount++;
            }
            if (LoopNum * 2 != NowNodeNum) {
                const u32 UseIndex = NowRootOffset + NodeCount;
                const u32 LeafIndexL = BeforeRootOffset + NowNodeNum - 1;
                (pRootNodeBinary + 1)[UseIndex].registNode(&(pRootNodeBinary + 1)[LeafIndexL], CHILD_ID_LEFT);
                (pRootNodeBinary + 1)[UseIndex].setAABB((pRootNodeBinary + 1)[LeafIndexL].getAABB());
                NodeCount++;
            }
            BeforeRootOffset = NowRootOffset;
            NowRootOffset += NodeCount;
            mpBuildOnlineWork->mNestNum++;
        }
        mpBuildOnlineWork->mNestIndex[mpBuildOnlineWork->mNestNum] = NowRootOffset;
        mHeader.NodeNum = NowRootOffset + 1;
        mpBuildOnlineWork->mNestNum++;
        mpBuildOnlineWork->mFlgUsedBuildOnlineFast = true;
    } else {
        if (mpBuildOnlineWork->mNestNum > 0) {
            const u32 LoopNumLeaf = mpBuildOnlineWork->mNestIndex[1] - mpBuildOnlineWork->mNestIndex[0];
            for (u32 i = 0; i < LoopNumLeaf; i++) {
                const u32 NowNodeIndex = mpBuildOnlineWork->mNestIndex[0] + i;
                NodeBinaryBasic& NowNode = (pRootNodeBinary + NowNodeIndex)[1];
                const u8 FlgRegistL = NowNode.isRegistedLeaf(CHILD_ID_LEFT);
                const u8 FlgRegistR = NowNode.isRegistedLeaf(CHILD_ID_RIGHT);
                if (FlgRegistL && FlgRegistR) {
                    const u32 LeafIndexL = NowNode.getChildIndex(CHILD_ID_LEFT);
                    const u32 LeafIndexR = NowNode.getChildIndex(CHILD_ID_RIGHT);
                    const MtAABB MergeAABBB = MtAABB::getMergeAABB(mpBuildOnlineWork->mpLocalAABB[LeafIndexL], mpBuildOnlineWork->mpLocalAABB[LeafIndexR]);
                    NowNode.setAABB(MergeAABBB);
                } else if (FlgRegistL) {
                    const u32 LeafIndexL = NowNode.getChildIndex(CHILD_ID_LEFT);
                    NowNode.setAABB(mpBuildOnlineWork->mpLocalAABB[LeafIndexL]);
                }
            }
            for (u32 NowNestIndex = 1; NowNestIndex < mpBuildOnlineWork->mNestNum - 1; NowNestIndex++) {
                const u32 LoopNumNode = mpBuildOnlineWork->mNestIndex[NowNestIndex + 1] - mpBuildOnlineWork->mNestIndex[NowNestIndex];
                for (u32 i = 0; i < LoopNumNode; i++) {
                    const u32 NowNodeIndex = mpBuildOnlineWork->mNestIndex[NowNestIndex] + i;
                    NodeBinaryBasic& NowNode = (pRootNodeBinary + NowNodeIndex)[1];
                    const u8 FlgRegistL = NowNode.isRegistedNode(CHILD_ID_LEFT);
                    const u8 FlgRegistR = NowNode.isRegistedNode(CHILD_ID_RIGHT);
                    if (FlgRegistL && FlgRegistR) {
                        const NodeBinaryBasic& ChildNodeL = *NowNode.getNodePtr(CHILD_ID_LEFT);
                        const NodeBinaryBasic& ChildNodeR = *NowNode.getNodePtr(CHILD_ID_RIGHT);
                        const MtAABB MergeAABBB = MtAABB::getMergeAABB(ChildNodeL.getAABB(), ChildNodeR.getAABB());
                        NowNode.setAABB(MergeAABBB);
                    } else if (FlgRegistL) {
                        const NodeBinaryBasic& ChildNodeL = *NowNode.getNodePtr(CHILD_ID_LEFT);
                        NowNode.setAABB(ChildNodeL.getAABB());
                    }
                }
            }
        }
    }
    mpRootNodeBinary[0] = mpRootNodeBinary[mHeader.NodeNum - 1];
}

void cBVHCollision::registOwnerCore(MtObject* pOwner, u32 LeafNum, bool FlgUseOnline, bool FlgUseOnlineFastOnly) {
        if (FlgUseOnline) {
            if (mHeader.LeafNum > LeafNum || mpBuildOnlineWork == nullptr) {
                if (mpBuildOnlineWork != nullptr) {
                    delete mpBuildOnlineWork;
                    mpBuildOnlineWork = nullptr;
                }
                if (FlgUseOnlineFastOnly) {
                    mpBuildOnlineWork = new (16u) cWorkBuildOnlineFast;
                }
            }
        }
    if (mHeader.LeafNum == LeafNum) {
            return;
        }
        if (FlgUseOnlineFastOnly && mHeader.LeafNum > LeafNum) {
            mHeader.LeafNum = LeafNum;
            return;
        }
        mHeader.LeafNum = LeafNum;
        if (mpLeafIndexArray != nullptr) {
            memFree(mpLeafIndexArray);
            mpLeafIndexArray = nullptr;
        }
        mpLeafIndexArray = static_cast<u16*>(memAlloc(sizeof(u16) * LeafNum));
        for (u32 i = 0; i < LeafNum; i++) {
            mpLeafIndexArray[i] = i;
        }
}

void cBVHCollision::deleteNodeBinaryBaseCore(cBVHCollision::NodeBinaryBasic* pNowNode) {
    if (pNowNode == nullptr) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        NodeBinaryBasic* pChildNode = pNowNode->pChild[i];
        pNowNode->pChild[i] = nullptr;
        deleteNodeBinaryBaseCore(pChildNode);
    }
}

void cBVHCollision::initializeBVHSystemBuffer() {
    TraverseStack* pTraverseStack = new TraverseStack[TRAVERSE_MAX_NEST * BUILD_ONLINE_MAX_STACK * TRAVERSE_STACK_NUM];
    u32 NowRootIndex = 0;
    for (u32 i = 0; i < TRAVERSE_MAX_NEST; i++) {
        for (u32 j = 0; j < BUILD_ONLINE_MAX_STACK; j++) {
            mpTraverseStack[i][j] = &pTraverseStack[NowRootIndex];
            NowRootIndex += TRAVERSE_STACK_NUM;
        }
    }
    memset(mTraverseStackNest, 0, sizeof(mTraverseStackNest));
}

void cBVHCollision::releaseBVHSystemBuffer() {
    if (cBVHCollision::mpTraverseStack[0][0]) {
        MtMemory::mpAllocatorType[13]->memFree(cBVHCollision::mpTraverseStack[0][0]);
        memset(cBVHCollision::mpTraverseStack, 0, 304);
    }
}

const MtDTI& cBVHCollision::cWorkBuildOnlineFast::getDTI() const {
    return cBVHCollision::cWorkBuildOnlineFast::DTI;
}

const MtDTI& cBVHCollision::getDTI() const {
    return cBVHCollision::DTI;
}

cBVHCollision::NodeBinaryBasic::~NodeBinaryBasic() {
    for (u32 i = 0; i < 2; i++) {
        if (!aFlgDelete[i]) {
            if (pChild[i] != nullptr) {
                delete pChild[i];
                pChild[i] = nullptr;
            }
        }
    }
}

MtCollisionUtil::MtVectorU4 cBVHCollision::NodeQuad::isIntersectAABBAll(const MtAABB& aabb) const {
    const MtAABB aabb0 = NodeAABB.getAABB(0);
    const MtAABB aabb1 = NodeAABB.getAABB(1);
    const MtAABB aabb2 = NodeAABB.getAABB(2);
    const MtAABB aabb3 = NodeAABB.getAABB(3);
    MtCollisionUtil::MtVectorU4 ret;
    ret.u4[0] = isRegistAny(0) && MtCollision::intersectFast(aabb, aabb0);
    ret.u4[1] = isRegistAny(1) && MtCollision::intersectFast(aabb, aabb1);
    ret.u4[2] = isRegistAny(2) && MtCollision::intersectFast(aabb, aabb2);
    ret.u4[3] = isRegistAny(3) && MtCollision::intersectFast(aabb, aabb3);
    return ret;
}

MtCollisionUtil::MtVectorU4 cBVHCollision::NodeQuad::isIntersectLSAll(const MtLineSegment& ls) const {
    const MtAABB aabb0 = getChildAABB(0);
    const MtAABB aabb1 = getChildAABB(1);
    const MtAABB aabb2 = getChildAABB(2);
    const MtAABB aabb3 = getChildAABB(3);
    MtCollisionUtil::MtVectorU4 ret;
    ret.u4[0] = isRegistAny(0) && MtCollision::intersect(ls, aabb0);
    ret.u4[1] = isRegistAny(1) && MtCollision::intersect(ls, aabb1);
    ret.u4[2] = isRegistAny(2) && MtCollision::intersect(ls, aabb2);
    ret.u4[3] = isRegistAny(3) && MtCollision::intersect(ls, aabb3);
    return ret;
}

MtCollisionUtil::MtVectorU4 cBVHCollision::NodeQuad::isIntersectRayYAll(const MtRayY& rayY) const {
    const MtAABB aabb0 = getChildAABB(0);
    const MtAABB aabb1 = getChildAABB(1);
    const MtAABB aabb2 = getChildAABB(2);
    const MtAABB aabb3 = getChildAABB(3);
    MtCollisionUtil::MtVectorU4 ret;
    ret.u4[0] = isRegistAny(0) && MtCollision::intersect(rayY, aabb0);
    ret.u4[1] = isRegistAny(1) && MtCollision::intersect(rayY, aabb1);
    ret.u4[2] = isRegistAny(2) && MtCollision::intersect(rayY, aabb2);
    ret.u4[3] = isRegistAny(3) && MtCollision::intersect(rayY, aabb3);
    return ret;
}

MtCollisionUtil::MtVectorU4 cBVHCollision::NodeQuad::isIntersectRayAll(const MtRay& ray) const {
    const MtAABB aabb0 = getChildAABB(0);
    const MtAABB aabb1 = getChildAABB(1);
    const MtAABB aabb2 = getChildAABB(2);
    const MtAABB aabb3 = getChildAABB(3);
    MtCollisionUtil::MtVectorU4 ret;
    ret.u4[0] = isRegistAny(0) && MtCollision::intersect(ray, aabb0);
    ret.u4[1] = isRegistAny(1) && MtCollision::intersect(ray, aabb1);
    ret.u4[2] = isRegistAny(2) && MtCollision::intersect(ray, aabb2);
    ret.u4[3] = isRegistAny(3) && MtCollision::intersect(ray, aabb3);
    return ret;
}

inline cBVHCollision::cWorkBuildOnlineFast::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBVHCollision::cWorkBuildOnlineFast::MyDTI cBVHCollision::cWorkBuildOnlineFast::DTI("cBVHCollision::cWorkBuildOnlineFast", &::MtObject::DTI, 304ul, 0u, 0u);

inline cBVHCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBVHCollision::MyDTI cBVHCollision::DTI("cBVHCollision", &::MtObject::DTI, 128ul, 0u, 0u);

inline cBVHCollision::cWorkBuildOnlineFast::cWorkBuildOnlineFast() {
    mFlgMyLocalAABB = false;
    mFlgUsedBuildOnlineFast = false;
    mNowNodeUseID = 0;
    mNowNodeMax = 0;
    mpLocalAABB = nullptr;
    mpStackOnlineBuildAll = nullptr;
    for (u32 i = 0; i < 19; i++) {
        mpStackOnlineBuild[i] = nullptr;
    }
    for (u32 i = 0; i < 25; i++) {
        mNestIndex[i] = 0;
    }
    mNestNum = 0;
}

