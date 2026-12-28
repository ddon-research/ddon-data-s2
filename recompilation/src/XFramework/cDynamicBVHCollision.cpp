// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cDynamicBVHCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

u32 cDynamicBVHCollision::mTraverseStackNest[19];

cDynamicBVHCollision::cNodeStackArray* cDynamicBVHCollision::mpTraverseStackArrayRoot;

cDynamicBVHCollision::cNodeStackArray* cDynamicBVHCollision::mpTraverseStackArray[3][19];

MtObject* cDynamicBVHCollision::Node::MyDTI::newInstance() const {
    cDynamicBVHCollision::Node* t1 = static_cast<cDynamicBVHCollision::Node*>(
        MtMemoryAllocator::getAllocator(cDynamicBVHCollision::Node::DTI)->memAlloc(sizeof(cDynamicBVHCollision::Node), 16u, cDynamicBVHCollision::Node::DTI.getID())
    );
    // workaround
    new (static_cast<void*>(t1)) cDynamicBVHCollision::Node(*t1);
    t1->mAABB = MtAABB::Empty;
    t1->mpChild[1] = nullptr;
    t1->mpChild[0] = nullptr;
    t1->mpParent = nullptr;
    return t1;
}

cDynamicBVHCollision::Node::~Node() {
    if (mpChild[0] != nullptr && mpChild[1] != nullptr) {
        delete mpChild[0];
        delete mpChild[1];
    }
}

void cDynamicBVHCollision::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpChild", reinterpret_cast<MtObject* *>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 16))), 32u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB", &mAABB, 0u, 0u);
}

MtObject* cDynamicBVHCollision::MyDTI::newInstance() const {
    return new (16u) cDynamicBVHCollision;
}

void* cDynamicBVHCollision::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cDynamicBVHCollision::DTI)->memAlloc(sz, align, cDynamicBVHCollision::DTI.mID);
}

cDynamicBVHCollision::cDynamicBVHCollision() {
    mpRoot = nullptr;
    mUpdateBackNum = -1;
    mLeafNum = 0;
    mpReservedNodeArray = nullptr;
    mppReservedNodeNoUseArray = nullptr;
    mReservedNodeNoUseNum = 0;
    mReservedNodeNoUseMax = 0;
    mIsEnableSplitAndStock = false;
}

cDynamicBVHCollision::~cDynamicBVHCollision() {
    deleteTreeAll();
    mNoUseNodeArray.setAutoDelete(true);
    if (mpReservedNodeArray != nullptr) {
        delete[] mpReservedNodeArray;
    }
    if (mppReservedNodeNoUseArray != nullptr) {
        memFree(mppReservedNodeNoUseArray);
    }
}

MtUI* cDynamicBVHCollision::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cDynamicBVHCollision::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpRoot", reinterpret_cast<MtObject* *>(&mpRoot), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLeafNum", &mLeafNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateBackNum", &mUpdateBackNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNoUseNodeArray", static_cast<MtObject*>(&mNoUseNodeArray), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReservedNodeNoUseNum", &mReservedNodeNoUseNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReservedNodeNoUseMax", &mReservedNodeNoUseMax, 3u, 0u);
}

cDynamicBVHCollision::Node* cDynamicBVHCollision::insertLeaf(const MtAABB& aabb, MtObject* pLeafObject) {
    Node* pInsertLeafNode = createNewNodeForLeaf(aabb, pLeafObject);
    insertLeaf(mpRoot, pInsertLeafNode);
    return pInsertLeafNode;
}

void cDynamicBVHCollision::insertLeaf(cDynamicBVHCollision::Node* pStartNode, cDynamicBVHCollision::Node* pInsertLeafNode) {
    mLeafNum++;
    if (mpRoot == nullptr) {
        mpRoot = pInsertLeafNode;
        pInsertLeafNode->mpParent = nullptr;
        return;
    }
    Node* pSearch = pStartNode;
    u32 NextChildIndex = 0;
    while (!pSearch->isLeaf()) {
        const f32 dist0 = getManhattanDistance(pInsertLeafNode->mAABB, pSearch->mpChild[0]->mAABB);
        const f32 dist1 = getManhattanDistance(pInsertLeafNode->mAABB, pSearch->mpChild[1]->mAABB);
        NextChildIndex = (dist0 <= dist1) ? 0 : 1;
        pSearch = pSearch->mpChild[NextChildIndex];
    }
    Node* pSearchNodeParent = pSearch->mpParent;
    Node* pNewNode = createNewNodeForNode(pSearchNodeParent, pSearch, pInsertLeafNode);
    pSearch->mpParent = pNewNode;
    pInsertLeafNode->mpParent = pNewNode;
    if (pSearchNodeParent == nullptr) {
        mpRoot = pNewNode;
    } else {
        pSearchNodeParent->mpChild[NextChildIndex] = pNewNode;
        Node* pNowNode = pNewNode;
        while ((pNowNode = pNowNode->mpParent) != nullptr) {
            const MtAABB ParentAABB = pNowNode->getAABB();
            const MtAABB MergeAABB = MtAABB::getMergeAABB(pNowNode->mpChild[0]->getAABB(), pNowNode->mpChild[1]->getAABB());
            if (ParentAABB == MergeAABB) {
                break;
            }
            pNowNode->registAABB(MergeAABB);
        }
    }
}

__attribute__((weak)) void cDynamicBVHCollision::updateLeaf(const MtAABB& aabb, cDynamicBVHCollision::Node* pNode, cDynamicBVHCollision::UPDATE_LEVEL UpdateLV) {
    DDON_STUB("cDynamicBVHCollision::updateLeaf")
    /* stub */
}

void cDynamicBVHCollision::removeLeaf(cDynamicBVHCollision::Node* pRemoveNode, bool FlgSplitStock) {
    mLeafNum--;
    if (pRemoveNode == nullptr || mpRoot == nullptr) {
        return;
    }
    if (mpRoot == pRemoveNode) {
        if (FlgSplitStock) {
            splitAndStockNode(pRemoveNode);
        }
        mpRoot = nullptr;
        return;
    }
    Node* pNodeParent = pRemoveNode->mpParent;
    Node* pNodeParent2 = pNodeParent->mpParent;
    Node* pNodeSibling = pNodeParent->mpChild[pNodeParent->mpChild[0] == pRemoveNode];
    if (pNodeParent2 == nullptr) {
        mpRoot = pNodeSibling;
        pNodeSibling->mpParent = nullptr;
        splitAndStockNode(pNodeParent);
        if (FlgSplitStock) {
            splitAndStockNode(pRemoveNode);
        }
        return;
    }
    pNodeParent2->mpChild[pNodeParent2->mpChild[0] != pNodeParent] = pNodeSibling;
    pNodeSibling->mpParent = pNodeParent2;
    splitAndStockNode(pNodeParent);
    while (pNodeParent2 != nullptr) {
        const Node* pChild0 = pNodeParent2->mpChild[0];
        const Node* pChild1 = pNodeParent2->mpChild[1];
        MtAABB MergeAABB;
        MergeAABB.minpos.x = pChild0->mAABB.minpos.x < pChild1->mAABB.minpos.x ? pChild0->mAABB.minpos.x : pChild1->mAABB.minpos.x;
        MergeAABB.minpos.y = pChild0->mAABB.minpos.y < pChild1->mAABB.minpos.y ? pChild0->mAABB.minpos.y : pChild1->mAABB.minpos.y;
        MergeAABB.minpos.z = pChild0->mAABB.minpos.z < pChild1->mAABB.minpos.z ? pChild0->mAABB.minpos.z : pChild1->mAABB.minpos.z;
        MergeAABB.maxpos.x = pChild0->mAABB.maxpos.x > pChild1->mAABB.maxpos.x ? pChild0->mAABB.maxpos.x : pChild1->mAABB.maxpos.x;
        MergeAABB.maxpos.y = pChild0->mAABB.maxpos.y > pChild1->mAABB.maxpos.y ? pChild0->mAABB.maxpos.y : pChild1->mAABB.maxpos.y;
        MergeAABB.maxpos.z = pChild0->mAABB.maxpos.z > pChild1->mAABB.maxpos.z ? pChild0->mAABB.maxpos.z : pChild1->mAABB.maxpos.z;
        if (pNodeParent2->mAABB.minpos == MergeAABB.minpos && pNodeParent2->mAABB.maxpos == MergeAABB.maxpos) {
            break;
        }
        pNodeParent2->mAABB = MergeAABB;
        pNodeParent2 = pNodeParent2->mpParent;
    }
    if (FlgSplitStock) {
        splitAndStockNode(pRemoveNode);
    }
}

void cDynamicBVHCollision::removeLeaf(cDynamicBVHCollision::Node* pRemoveNode) {
    removeLeaf(pRemoveNode, true);
}

void cDynamicBVHCollision::removeAll() {
    if (mReservedNodeNoUseNum == mReservedNodeNoUseMax) {
        if (mpRoot != nullptr) {
            delete mpRoot;
            mpRoot = nullptr;
        }
    } else {
        if (mpRoot != nullptr) {
            deleteTreeAllCore(mpRoot);
            mpRoot = nullptr;
        }
    }
    if (mNoUseNodeArray.mLength != 0) {
        u32 v0_0 = mNoUseNodeArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNoUseNodeArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNoUseNodeArray.mpArray[i0_3];
                v1_0 = mNoUseNodeArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNoUseNodeArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoUseNodeArray.mpArray));
    }
    mNoUseNodeArray.mpArray = nullptr;
    mNoUseNodeArray.mBufsiz = 0;
    mNoUseNodeArray.mLength = 0;
    mLeafNum = 0;
}

void cDynamicBVHCollision::removeWorkBuffer() {
    if (mNoUseNodeArray.mLength != 0) {
        u32 v0_0 = mNoUseNodeArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNoUseNodeArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNoUseNodeArray.mpArray[i0_3];
                v1_0 = mNoUseNodeArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNoUseNodeArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoUseNodeArray.mpArray));
    }
    mNoUseNodeArray.mpArray = nullptr;
    mNoUseNodeArray.mBufsiz = 0;
    mNoUseNodeArray.mLength = 0;
}

bool cDynamicBVHCollision::reserveNode(u32 ReserveNum) {
    if (mReservedNodeNoUseNum != mReservedNodeNoUseMax) {
        return false;
    }
    if (mppReservedNodeNoUseArray == nullptr) {
        memFree(mppReservedNodeNoUseArray);
    }
    mReservedNodeNoUseNum = ReserveNum;
    mReservedNodeNoUseMax = ReserveNum;
    if (ReserveNum == 0) {
        mpReservedNodeArray = nullptr;
        mppReservedNodeNoUseArray = nullptr;
        return true;
    }
    // workaround
    u64* pNodeBuffer = static_cast<u64*>(Node::operator new[](sizeof(Node) * ReserveNum + 16, 16u));
    pNodeBuffer[1] = ReserveNum;
    Node* pNodeArray = reinterpret_cast<Node*>(pNodeBuffer + 2);
    Node* pNodeEnd = pNodeArray + ReserveNum;
    Node* pNode = pNodeArray;
    do {
        new (static_cast<void*>(pNode)) Node(MtAABB::Empty, nullptr);
        pNode++;
    } while (pNode != pNodeEnd);
    mpReservedNodeArray = pNodeArray;
    mppReservedNodeNoUseArray = static_cast<Node**>(memAlloc(sizeof(Node*) * ReserveNum));
    for (u32 i = 0; i < ReserveNum; i++) {
        mppReservedNodeNoUseArray[i] = &mpReservedNodeArray[i];
    }
    return true;
}

void cDynamicBVHCollision::unregistAll() {
    unregistAllCore(mpRoot);
    mpRoot = nullptr;
}

void cDynamicBVHCollision::unregistAllCore(cDynamicBVHCollision::Node* pNowNode) {
    if (pNowNode == nullptr) {
        return;
    }
    if (pNowNode->mpChild[1] != nullptr) {
        unregistAllCore(reinterpret_cast<Node*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pNowNode) + 16)));
        unregistAllCore(pNowNode->mpChild[1]);
    }
    splitAndStockNode(pNowNode);
}

u32 cDynamicBVHCollision::getInsertLeafNum() const {
    return mLeafNum;
}

u32 cDynamicBVHCollision::traverseByRecursive(MtGeometry& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK pCallbackFunc, void* pUserPtr, bool FlgOneHitEnd) {
    if (FlgOneHitEnd) {
        switch (TraverseGeometry.getType()) {
        case MtGeometry::TYPE_AABB:
        {
            MtGeomAABB& aabbOrg = static_cast<MtGeomAABB&>(TraverseGeometry);
            return traverseByRecursiveCore<MtAABB, MtGeometry::TYPE_AABB, true>(mpRoot, TraverseGeometry, aabbOrg.mAABB, pCallbackOwner, pCallbackFunc, pUserPtr);
        }
        case MtGeometry::TYPE_OBB:
            return traverseByRecursiveCore<MtOBB, MtGeometry::TYPE_OBB, true>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtOBB*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_SPHERE:
            return traverseByRecursiveCore<MtSphere, MtGeometry::TYPE_SPHERE, true>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtSphere*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_CAPSULE:
            return traverseByRecursiveCore<MtCapsule, MtGeometry::TYPE_CAPSULE, true>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtCapsule*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_LINE_SEGMENT:
            return traverseByRecursiveCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, true>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtLineSegment*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_RAY:
            return traverseByRecursiveCore<MtRay, MtGeometry::TYPE_RAY, true>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtRay*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_RAY_Y:
            return traverseByRecursiveCore<MtRayY, MtGeometry::TYPE_RAY_Y, true>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtRayY*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        default:
            break;
        }
    } else {
        switch (TraverseGeometry.getType()) {
        case MtGeometry::TYPE_AABB:
        {
            MtGeomAABB& aabbOrg = static_cast<MtGeomAABB&>(TraverseGeometry);
            return traverseByRecursiveCore<MtAABB, MtGeometry::TYPE_AABB, false>(mpRoot, TraverseGeometry, aabbOrg.mAABB, pCallbackOwner, pCallbackFunc, pUserPtr);
        }
        case MtGeometry::TYPE_OBB:
            return traverseByRecursiveCore<MtOBB, MtGeometry::TYPE_OBB, false>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtOBB*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_SPHERE:
            return traverseByRecursiveCore<MtSphere, MtGeometry::TYPE_SPHERE, false>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtSphere*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_CAPSULE:
            return traverseByRecursiveCore<MtCapsule, MtGeometry::TYPE_CAPSULE, false>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtCapsule*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_LINE_SEGMENT:
            return traverseByRecursiveCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, false>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtLineSegment*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_RAY:
            return traverseByRecursiveCore<MtRay, MtGeometry::TYPE_RAY, false>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtRay*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        case MtGeometry::TYPE_RAY_Y:
            return traverseByRecursiveCore<MtRayY, MtGeometry::TYPE_RAY_Y, false>(mpRoot, TraverseGeometry, *reinterpret_cast<const MtRayY*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr);
        default:
            break;
        }
    }
    return 0;
}

u32 cDynamicBVHCollision::traverseByRecursiveConst(const MtGeometry& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST pCallbackFunc, const void* pUserPtr, bool FlgOneHitEnd) {
    if (FlgOneHitEnd) {
        switch (TraverseGeometry.getType()) {
            case MtGeometry::TYPE_AABB:
                return traverseByRecursiveConstCore<MtAABB, MtGeometry::TYPE_AABB, true>(mpRoot, TraverseGeometry, static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB, pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_OBB:
                return traverseByRecursiveConstCore<MtOBB, MtGeometry::TYPE_OBB, true>(mpRoot, TraverseGeometry, reinterpret_cast<const MtOBB&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_SPHERE:
                return traverseByRecursiveConstCore<MtSphere, MtGeometry::TYPE_SPHERE, true>(mpRoot, TraverseGeometry, reinterpret_cast<const MtSphere&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_CAPSULE:
                return traverseByRecursiveConstCore<MtCapsule, MtGeometry::TYPE_CAPSULE, true>(mpRoot, TraverseGeometry, reinterpret_cast<const MtCapsule&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_LINE_SEGMENT:
                return traverseByRecursiveConstCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, true>(mpRoot, TraverseGeometry, reinterpret_cast<const MtLineSegment&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_RAY:
                return traverseByRecursiveConstCore<MtRay, MtGeometry::TYPE_RAY, true>(mpRoot, TraverseGeometry, reinterpret_cast<const MtRay&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            default:
                break;
        }
    } else {
        switch (TraverseGeometry.getType()) {
            case MtGeometry::TYPE_AABB:
                return traverseByRecursiveConstCore<MtAABB, MtGeometry::TYPE_AABB, false>(mpRoot, TraverseGeometry, static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB, pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_OBB:
                return traverseByRecursiveConstCore<MtOBB, MtGeometry::TYPE_OBB, false>(mpRoot, TraverseGeometry, reinterpret_cast<const MtOBB&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_SPHERE:
                return traverseByRecursiveConstCore<MtSphere, MtGeometry::TYPE_SPHERE, false>(mpRoot, TraverseGeometry, reinterpret_cast<const MtSphere&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_CAPSULE:
                return traverseByRecursiveConstCore<MtCapsule, MtGeometry::TYPE_CAPSULE, false>(mpRoot, TraverseGeometry, reinterpret_cast<const MtCapsule&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_LINE_SEGMENT:
                return traverseByRecursiveConstCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, false>(mpRoot, TraverseGeometry, reinterpret_cast<const MtLineSegment&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            case MtGeometry::TYPE_RAY:
                return traverseByRecursiveConstCore<MtRay, MtGeometry::TYPE_RAY, false>(mpRoot, TraverseGeometry, reinterpret_cast<const MtRay&>(static_cast<const MtGeomAABB&>(TraverseGeometry).mAABB), pCallbackOwner, pCallbackFunc, pUserPtr);
            default:
                break;
        }
    }
    return 0;
}

u32 cDynamicBVHCollision::traverse(MtGeometry& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK pCallbackFunc, void* pUserPtr, bool FlgOneHitEnd, u32 ThreadIndex) {
    if (FlgOneHitEnd) {
        switch (TraverseGeometry.getType()) {
        case MtGeometry::TYPE_AABB:
            return traverseCore<MtAABB, MtGeometry::TYPE_AABB, true>(TraverseGeometry, static_cast<MtGeomAABB&>(TraverseGeometry).mAABB, pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_OBB:
            return traverseCore<MtOBB, MtGeometry::TYPE_OBB, true>(TraverseGeometry, *reinterpret_cast<const MtOBB*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_SPHERE:
            return traverseCore<MtSphere, MtGeometry::TYPE_SPHERE, true>(TraverseGeometry, *reinterpret_cast<const MtSphere*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_CAPSULE:
            return traverseCore<MtCapsule, MtGeometry::TYPE_CAPSULE, true>(TraverseGeometry, *reinterpret_cast<const MtCapsule*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_LINE_SEGMENT:
            return traverseCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, true>(TraverseGeometry, *reinterpret_cast<const MtLineSegment*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY:
            return traverseCore<MtRay, MtGeometry::TYPE_RAY, true>(TraverseGeometry, *reinterpret_cast<const MtRay*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY_Y:
            return traverseCore<MtRayY, MtGeometry::TYPE_RAY_Y, true>(TraverseGeometry, *reinterpret_cast<const MtRayY*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        default:
            break;
        }
    } else {
        switch (TraverseGeometry.getType()) {
        case MtGeometry::TYPE_AABB:
            return traverseCore<MtAABB, MtGeometry::TYPE_AABB, false>(TraverseGeometry, static_cast<MtGeomAABB&>(TraverseGeometry).mAABB, pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_OBB:
            return traverseCore<MtOBB, MtGeometry::TYPE_OBB, false>(TraverseGeometry, *reinterpret_cast<const MtOBB*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_SPHERE:
            return traverseCore<MtSphere, MtGeometry::TYPE_SPHERE, false>(TraverseGeometry, *reinterpret_cast<const MtSphere*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_CAPSULE:
            return traverseCore<MtCapsule, MtGeometry::TYPE_CAPSULE, false>(TraverseGeometry, *reinterpret_cast<const MtCapsule*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_LINE_SEGMENT:
            return traverseCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, false>(TraverseGeometry, *reinterpret_cast<const MtLineSegment*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY:
            return traverseCore<MtRay, MtGeometry::TYPE_RAY, false>(TraverseGeometry, *reinterpret_cast<const MtRay*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY_Y:
            return traverseCore<MtRayY, MtGeometry::TYPE_RAY_Y, false>(TraverseGeometry, *reinterpret_cast<const MtRayY*>(&TraverseGeometry + 1), pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        default:
            break;
        }
    }
    return 0;
}

u32 cDynamicBVHCollision::traverseConst(const MtGeometry& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST pCallbackFunc, const void* pUserPtr, bool FlgOneHitEnd, u32 ThreadIndex) {
    if (FlgOneHitEnd) {
        switch (TraverseGeometry.getType()) {
        case MtGeometry::TYPE_AABB:
            return traverseConstCore<MtAABB, MtGeometry::TYPE_AABB, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtAABB*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_OBB:
            return traverseConstCore<MtOBB, MtGeometry::TYPE_OBB, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtOBB*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_SPHERE:
            return traverseConstCore<MtSphere, MtGeometry::TYPE_SPHERE, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtSphere*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_CAPSULE:
            return traverseConstCore<MtCapsule, MtGeometry::TYPE_CAPSULE, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtCapsule*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_LINE_SEGMENT:
            return traverseConstCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtLineSegment*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY:
            return traverseConstCore<MtRay, MtGeometry::TYPE_RAY, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtRay*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY_Y:
            return traverseConstCore<MtRayY, MtGeometry::TYPE_RAY_Y, true>(
                TraverseGeometry,
                *reinterpret_cast<const MtRayY*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        default:
            break;
        }
    } else {
        switch (TraverseGeometry.getType()) {
        case MtGeometry::TYPE_AABB:
            return traverseConstCore<MtAABB, MtGeometry::TYPE_AABB, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtAABB*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_OBB:
            return traverseConstCore<MtOBB, MtGeometry::TYPE_OBB, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtOBB*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_SPHERE:
            return traverseConstCore<MtSphere, MtGeometry::TYPE_SPHERE, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtSphere*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_CAPSULE:
            return traverseConstCore<MtCapsule, MtGeometry::TYPE_CAPSULE, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtCapsule*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_LINE_SEGMENT:
            return traverseConstCore<MtLineSegment, MtGeometry::TYPE_LINE_SEGMENT, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtLineSegment*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY:
            return traverseConstCore<MtRay, MtGeometry::TYPE_RAY, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtRay*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        case MtGeometry::TYPE_RAY_Y:
            return traverseConstCore<MtRayY, MtGeometry::TYPE_RAY_Y, false>(
                TraverseGeometry,
                *reinterpret_cast<const MtRayY*>(&TraverseGeometry + 1),
                pCallbackOwner, pCallbackFunc, pUserPtr, ThreadIndex);
        default:
            break;
        }
    }
    return 0;
}

void cDynamicBVHCollision::applyWorldOffset(const MtVector3& offset) {
    applyWorldOffsetCore(offset, mpRoot);
}

void cDynamicBVHCollision::applyWorldOffsetCore(const MtVector3& offset, cDynamicBVHCollision::Node* pNowNode) {
    for (Node* v0_3 = pNowNode;;) {
        if (v0_3 == nullptr) {
            break;
        } else {
            v0_3->mAABB.minpos.x = offset.x + v0_3->mAABB.minpos.x;
            v0_3->mAABB.minpos.y = offset.y + v0_3->mAABB.minpos.y;
            v0_3->mAABB.minpos.z = offset.z + v0_3->mAABB.minpos.z;
            v0_3->mAABB.maxpos.x = offset.x + v0_3->mAABB.maxpos.x;
            v0_3->mAABB.maxpos.y = offset.y + v0_3->mAABB.maxpos.y;
            v0_3->mAABB.maxpos.z = offset.z + v0_3->mAABB.maxpos.z;
            if (v0_3->mpChild[1] == nullptr) {
                break;
            } else {
                applyWorldOffsetCore(offset, reinterpret_cast<Node*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_3) + 16)));
                v0_3 = v0_3->mpChild[1];
            }
        }
    }
}

bool cDynamicBVHCollision::isEnableRoot() const {
    return mpRoot != nullptr;
}

void cDynamicBVHCollision::splitAndStockNode(cDynamicBVHCollision::Node* pNode) {
    if (pNode == nullptr) {
        return;
    }
    pNode->mpChild[1] = nullptr;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pNode) + 16) = 0;
    pNode->mpParent = nullptr;
    if (mReservedNodeNoUseMax != 0) {
        if (pNode >= mpReservedNodeArray) {
            if ((&mpReservedNodeArray[mReservedNodeNoUseMax - 1u]) < pNode) {
                if (mIsEnableSplitAndStock) {
                    u32 t0 = mNoUseNodeArray.mLength;
                    u32 t1 = mNoUseNodeArray.mBufsiz;
                    if (t0 < t1) {
                        mNoUseNodeArray.mLength = t0 + 1u;
                        mNoUseNodeArray.mpArray[t0] = static_cast<MtObject*>(pNode);
                    } else {
                        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                        memcpy(t2, static_cast<const void*>(mNoUseNodeArray.mpArray), static_cast<size_t>(mNoUseNodeArray.mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoUseNodeArray.mpArray));
                        mNoUseNodeArray.mpArray = static_cast<MtObject* *>(t2);
                        mNoUseNodeArray.mBufsiz = t1 + 32u;
                        u32 t3 = mNoUseNodeArray.mLength;
                        mNoUseNodeArray.mLength = t3 + 1u;
                        mNoUseNodeArray.mpArray[t3] = static_cast<MtObject*>(pNode);
                    }
                } else {
                    delete pNode;
                }
            } else {
                mppReservedNodeNoUseArray[mReservedNodeNoUseNum] = pNode;
                mReservedNodeNoUseNum = mReservedNodeNoUseNum + 1u;
            }
        } else {
            if (mIsEnableSplitAndStock) {
                u32 t0 = mNoUseNodeArray.mLength;
                u32 t1 = mNoUseNodeArray.mBufsiz;
                if (t0 < t1) {
                    mNoUseNodeArray.mLength = t0 + 1u;
                    mNoUseNodeArray.mpArray[t0] = static_cast<MtObject*>(pNode);
                } else {
                    void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                    memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                    memcpy(t2, static_cast<const void*>(mNoUseNodeArray.mpArray), static_cast<size_t>(mNoUseNodeArray.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoUseNodeArray.mpArray));
                    mNoUseNodeArray.mpArray = static_cast<MtObject* *>(t2);
                    mNoUseNodeArray.mBufsiz = t1 + 32u;
                    u32 t3 = mNoUseNodeArray.mLength;
                    mNoUseNodeArray.mLength = t3 + 1u;
                    mNoUseNodeArray.mpArray[t3] = static_cast<MtObject*>(pNode);
                }
            } else {
                delete pNode;
            }
        }
    } else {
        if (mIsEnableSplitAndStock) {
            u32 t0 = mNoUseNodeArray.mLength;
            u32 t1 = mNoUseNodeArray.mBufsiz;
            if (t0 < t1) {
                mNoUseNodeArray.mLength = t0 + 1u;
                mNoUseNodeArray.mpArray[t0] = static_cast<MtObject*>(pNode);
            } else {
                void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
                memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
                memcpy(t2, static_cast<const void*>(mNoUseNodeArray.mpArray), static_cast<size_t>(mNoUseNodeArray.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoUseNodeArray.mpArray));
                mNoUseNodeArray.mpArray = static_cast<MtObject* *>(t2);
                mNoUseNodeArray.mBufsiz = t1 + 32u;
                u32 t3 = mNoUseNodeArray.mLength;
                mNoUseNodeArray.mLength = t3 + 1u;
                mNoUseNodeArray.mpArray[t3] = static_cast<MtObject*>(pNode);
            }
        } else {
            delete pNode;
        }
    }
}

cDynamicBVHCollision::Node* cDynamicBVHCollision::createNewNodeForNode() {
    Node* pNode;
    const u32 NoUseAvailNum = mNoUseNodeArray.length();
    if (mReservedNodeNoUseNum != 0) {
        mReservedNodeNoUseNum--;
        pNode = mppReservedNodeNoUseArray[mReservedNodeNoUseNum];
    } else if (NoUseAvailNum != 0) {
        pNode = static_cast<Node*>(mNoUseNodeArray[NoUseAvailNum - 1]);
        mNoUseNodeArray.erase(NoUseAvailNum - 1);
    } else {
        pNode = new (16u) Node(MtAABB::Empty, nullptr);
    }
    return pNode;
}

void cDynamicBVHCollision::deleteTreeAllCore(cDynamicBVHCollision::Node* pNowNode) {
    if (pNowNode != nullptr) {
        const bool FlgLeaf = pNowNode->isLeaf();
        Node* pChild[2] = {pNowNode->mpChild[0], pNowNode->mpChild[1]};
        pNowNode->mpParent = nullptr;
        pNowNode->mpChild[0] = nullptr;
        pNowNode->mpChild[1] = nullptr;
        if (!isReservedNode(pNowNode)) {
            delete pNowNode;
        }
        if (!FlgLeaf) {
            deleteTreeAllCore(pChild[0]);
            deleteTreeAllCore(pChild[1]);
        }
    }
}

void cDynamicBVHCollision::initializeDBVTSystemBuffer() {
    if (mpTraverseStackArrayRoot == nullptr) {
        memset(mTraverseStackNest, 0, sizeof(mTraverseStackNest));
        mpTraverseStackArrayRoot = new cNodeStackArray[57];
        u32 NowIndex = 0;
        for (u32 i = 0; i < 3; i++) {
            for (u32 j = 0; j < 19; j++) {
                mpTraverseStackArray[i][j] = &mpTraverseStackArrayRoot[NowIndex];
                NowIndex++;
            }
        }
    }
}

void cDynamicBVHCollision::releaseDBVTSystemBuffer() {
    if (mpTraverseStackArrayRoot != nullptr) {
        size_t* t1 = reinterpret_cast<size_t*>(mpTraverseStackArrayRoot) - 1;
        cNodeStackArray* t9 = mpTraverseStackArrayRoot;
        cNodeStackArray* t7 = t9 + *t1;
        while (t7 != t9) {
            --t7;
            t7->cNodeStackArray::~MtArrayTemplate();
        }
        MtMemory::getAllocator(4)->memFree(t1);
        mpTraverseStackArrayRoot = nullptr;
    }
    memset(mpTraverseStackArray, 0, sizeof(mpTraverseStackArray));
}

void cDynamicBVHCollision::releaseDBVTSystemWorkBuffer() {
    if (mpTraverseStackArrayRoot != nullptr) {
        for (u32 i = 0; i < MAX_TRAVERSE_NEST; i++) {
            for (u32 j = 0; j < 19; j++) {
                mpTraverseStackArray[i][j]->deleteAll();
            }
        }
    }
}

const MtDTI& cDynamicBVHCollision::Node::getDTI() const {
    return cDynamicBVHCollision::Node::DTI;
}

const MtDTI& cDynamicBVHCollision::getDTI() const {
    return cDynamicBVHCollision::DTI;
}

inline cDynamicBVHCollision::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDynamicBVHCollision::Node::MyDTI cDynamicBVHCollision::Node::DTI("cDynamicBVHCollision::Node", &::nCollision::cAllocaterIntermediate::DTI, 64ul, 0u, 0u);

inline cDynamicBVHCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDynamicBVHCollision::MyDTI cDynamicBVHCollision::DTI("cDynamicBVHCollision", &::MtObject::DTI, 112ul, 0u, 0u);

inline cDynamicBVHCollision::Node* cDynamicBVHCollision::createNewNodeForLeaf(const MtAABB& aabb, MtObject* pLeaf) {
    Node* pNode = createNewNodeForNode();
    if (pNode == nullptr) {
        return nullptr;
    }
    pNode->initialize(aabb, pLeaf);
    return pNode;
}

inline cDynamicBVHCollision::Node* cDynamicBVHCollision::createNewNodeForNode(cDynamicBVHCollision::Node* pParent, cDynamicBVHCollision::Node* pChild0, cDynamicBVHCollision::Node* pChild1) {
    // unproven
    Node* pNode = createNewNodeForNode();
    if (pNode == nullptr) {
        return nullptr;
    }
    pNode->initialize(pParent, pChild0, pChild1);
    return pNode;
}

inline void cDynamicBVHCollision::deleteTreeAll() {
    if (mReservedNodeNoUseNum == mReservedNodeNoUseMax) {
        if (mpRoot != nullptr) {
            delete mpRoot;
            mpRoot = nullptr;
        }
    } else {
        if (mpRoot != nullptr) {
            deleteTreeAllCore(mpRoot);
            mpRoot = nullptr;
        }
    }
}

inline bool cDynamicBVHCollision::isReservedNode(cDynamicBVHCollision::Node* pNowNode) {
    // unproven
    return mReservedNodeNoUseMax != 0 && pNowNode >= mpReservedNodeArray && pNowNode <= &mpReservedNodeArray[mReservedNodeNoUseMax - 1];
}

inline cDynamicBVHCollision::Node::Node(const MtAABB& aabb, MtObject* pLeaf) {
    mAABB = aabb;
    mpChild[1] = nullptr;
    mpLeaf = pLeaf;
    mpParent = nullptr;
}

inline void cDynamicBVHCollision::Node::initialize(const MtAABB& aabb, MtObject* pLeaf) {
    // unproven
    registAABB(aabb);
    mpParent = nullptr;
    mpLeaf = pLeaf;
    mpChild[1] = nullptr;
}

inline void cDynamicBVHCollision::Node::initialize(cDynamicBVHCollision::Node* pParent, cDynamicBVHCollision::Node* pChild0, cDynamicBVHCollision::Node* pChild1) {
    // unproven
    registAABB(MtAABB::getMergeAABB(pChild0->getAABB(), pChild1->getAABB()));
    mpParent = pParent;
    mpChild[0] = pChild0;
    mpChild[1] = pChild1;
}

inline void cDynamicBVHCollision::Node::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cDynamicBVHCollision::Node::DTI)->memFree(p_addr);
}

inline void* cDynamicBVHCollision::Node::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cDynamicBVHCollision::Node::DTI)->memAlloc(sz, align, ::cDynamicBVHCollision::Node::DTI.::MtDTI::mID);
}

inline void* cDynamicBVHCollision::Node::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cDynamicBVHCollision::Node::DTI)->memAlloc(sz, align, ::cDynamicBVHCollision::Node::DTI.::MtDTI::mID);
}

inline void cDynamicBVHCollision::Node::registAABB(const MtAABB& aabb) {
    // unproven
    mAABB = aabb;
}

template void MtCollisionUtil::MtArrayTemplate<cDynamicBVHCollision::Node*, false, 2>::clear();

template MtCollisionUtil::MtArrayTemplate<cDynamicBVHCollision::Node*, false, 2>::~MtArrayTemplate();

template <typename type, unsigned int _GeometryType, bool _FlgOneHitEnd>
u32 cDynamicBVHCollision::traverseByRecursiveCore(cDynamicBVHCollision::Node* pNowNode, MtGeometry& TraverseGeometryOrg, const type& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK pCalbackFunc, void* pUserPtr) {
    if (pNowNode == nullptr) {
        return 0;
    }
    const u32 GeometryType = _GeometryType;
    if (GeometryType == MtGeometry::TYPE_AABB) {
        if (!isIntersectXZ(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, pNowNode->getAABB())) {
            return 0;
        }
    } else {
        if (!MtCollision::intersect(TraverseGeometry, pNowNode->getAABB())) {
            return 0;
        }
    }
    if (pNowNode->isLeaf()) {
        return (pCallbackOwner->*pCalbackFunc)(TraverseGeometryOrg, pNowNode->mpLeaf, pUserPtr);
    }
    const bool FlgOneHitEnd = _FlgOneHitEnd;
    const u32 ret0 = traverseByRecursiveCore<type, _GeometryType, _FlgOneHitEnd>(pNowNode->mpChild[0], TraverseGeometryOrg, TraverseGeometry, pCallbackOwner, pCalbackFunc, pUserPtr);
    if (FlgOneHitEnd && ret0 != 0) {
        return ret0;
    }
    const u32 ret1 = traverseByRecursiveCore<type, _GeometryType, _FlgOneHitEnd>(pNowNode->mpChild[1], TraverseGeometryOrg, TraverseGeometry, pCallbackOwner, pCalbackFunc, pUserPtr);
    return ret0 | ret1;
}

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtAABB, 7, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtOBB, 8, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtSphere, 5, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtCapsule, 6, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtLineSegment, 2, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtRay, 3, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtRayY, 21, true>(cDynamicBVHCollision::Node*, MtGeometry&, const MtRayY&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtAABB, 7, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtOBB, 8, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtSphere, 5, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtCapsule, 6, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtLineSegment, 2, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtRay, 3, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveCore<MtRayY, 21, false>(cDynamicBVHCollision::Node*, MtGeometry&, const MtRayY&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*);

template <typename type, unsigned int _GeometryType, bool _FlgOneHitEnd>
u32 cDynamicBVHCollision::traverseByRecursiveConstCore(cDynamicBVHCollision::Node* pNowNode, const MtGeometry& TraverseGeometryOrg, const type& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST pCalbackFunc, const void* pUserPtr) {
    if (pNowNode == nullptr) {
        return 0;
    }
    const u32 GeometryType = _GeometryType;
    if (GeometryType == MtGeometry::TYPE_AABB) {
        if (!isIntersectXZ(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, pNowNode->getAABB())) {
            return 0;
        }
    } else {
        if (!MtCollision::intersect(TraverseGeometry, pNowNode->getAABB())) {
            return 0;
        }
    }
    if (pNowNode->isLeaf()) {
        return (pCallbackOwner->*pCalbackFunc)(TraverseGeometryOrg, pNowNode->mpLeaf, pUserPtr);
    }
    const bool FlgOneHitEnd = _FlgOneHitEnd;
    const u32 ret0 = traverseByRecursiveConstCore<type, _GeometryType, _FlgOneHitEnd>(pNowNode->mpChild[0], TraverseGeometryOrg, TraverseGeometry, pCallbackOwner, pCalbackFunc, pUserPtr);
    if (FlgOneHitEnd && ret0 != 0) {
        return ret0;
    }
    const u32 ret1 = traverseByRecursiveConstCore<type, _GeometryType, _FlgOneHitEnd>(pNowNode->mpChild[1], TraverseGeometryOrg, TraverseGeometry, pCallbackOwner, pCalbackFunc, pUserPtr);
    return ret0 | ret1;
}

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtAABB, 7, true>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtOBB, 8, true>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtSphere, 5, true>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtCapsule, 6, true>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtLineSegment, 2, true>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtRay, 3, true>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtAABB, 7, false>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtOBB, 8, false>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtSphere, 5, false>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtCapsule, 6, false>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtLineSegment, 2, false>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template unsigned int cDynamicBVHCollision::traverseByRecursiveConstCore<MtRay, 3, false>(cDynamicBVHCollision::Node*, const MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*);

template <typename type, unsigned int _GeometryType, bool _FlgOneHitEnd>
u32 cDynamicBVHCollision::traverseCore(MtGeometry& TraverseGeometryOrg, const type& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK pCallbackFunc, void* pUserPtr, u32 ThreadIndex) {
    if (mpRoot == nullptr) {
        return 0;
    }
    const bool FlgOneHitEnd = _FlgOneHitEnd;
    const u32 GeometryType = _GeometryType;
    if (GeometryType == MtGeometry::TYPE_AABB) {
        if (!isIntersectXZ(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, mpRoot->getAABB())) {
            return 0;
        }
    } else {
        if (!MtCollision::intersect(TraverseGeometry, mpRoot->getAABB())) {
            return 0;
        }
    }
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getJobThreadIndex();
        if (ThreadIndex == 0xffffffff) {
            ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
            if (ThreadIndex != 0xffffffff) {
                ThreadIndex += 6;
            } else {
                ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
                ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
            }
        }
        if (ThreadIndex == 0xffffffff) {
            return traverseByRecursive(TraverseGeometryOrg, pCallbackOwner, pCallbackFunc, pUserPtr, FlgOneHitEnd);
        }
    }
    const u32 NowNestIndex = mTraverseStackNest[ThreadIndex];
    cNodeStackArray& NowStack = *mpTraverseStackArray[NowNestIndex][ThreadIndex];
    u32 ret = 0;
    mTraverseStackNest[ThreadIndex]++;
    NowStack.setLength(0);
    NowStack.add(mpRoot);
    do {
        const u32 StartStackNum = NowStack.length();
        Node* pNowNode = NowStack[StartStackNum - 1];
        NowStack.setLength(StartStackNum - 1);
        if (pNowNode->isLeaf()) {
            const u32 retNow = (pCallbackOwner->*pCallbackFunc)(TraverseGeometryOrg, pNowNode->mpLeaf, pUserPtr);
            ret |= retNow;
            if (FlgOneHitEnd && retNow != 0) {
                break;
            }
        } else if (GeometryType == MtGeometry::TYPE_AABB) {
            if (MtCollision::intersect(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, pNowNode->mpChild[0]->getAABB())) {
                NowStack.add(pNowNode->mpChild[0]);
            }
            if (MtCollision::intersect(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, pNowNode->mpChild[1]->getAABB())) {
                NowStack.add(pNowNode->mpChild[1]);
            }
        } else {
            if (MtCollision::intersect(TraverseGeometry, pNowNode->mpChild[0]->getAABB())) {
                NowStack.add(pNowNode->mpChild[0]);
            }
            if (MtCollision::intersect(TraverseGeometry, pNowNode->mpChild[1]->getAABB())) {
                NowStack.add(pNowNode->mpChild[1]);
            }
        }
    } while (NowStack.length() != 0);
    NowStack.setLength(0);
    mTraverseStackNest[ThreadIndex]--;
    return ret;
}

template unsigned int cDynamicBVHCollision::traverseCore<MtAABB, 7, true>(MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtOBB, 8, true>(MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtSphere, 5, true>(MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtCapsule, 6, true>(MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtLineSegment, 2, true>(MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtRay, 3, true>(MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtRayY, 21, true>(MtGeometry&, const MtRayY&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtAABB, 7, false>(MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtOBB, 8, false>(MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtSphere, 5, false>(MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtCapsule, 6, false>(MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtLineSegment, 2, false>(MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtRay, 3, false>(MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseCore<MtRayY, 21, false>(MtGeometry&, const MtRayY&, MtObject*, unsigned int(MtObject::*)(MtGeometry&, MtObject*, void*), void*, unsigned int);

template <typename type, unsigned int _GeometryType, bool _FlgOneHitEnd>
u32 cDynamicBVHCollision::traverseConstCore(const MtGeometry& TraverseGeometryOrg, const type& TraverseGeometry, MtObject* pCallbackOwner, cDynamicBVHCollision::TRAVERSE_CALLBACK_CONST pCallbackFunc, const void* pUserPtr, u32 ThreadIndex) {
    if (mpRoot == nullptr) {
        return 0;
    }
    const bool FlgOneHitEnd = _FlgOneHitEnd;
    const u32 GeometryType = _GeometryType;
    if (GeometryType == MtGeometry::TYPE_AABB) {
        if (!isIntersectXZ(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, mpRoot->getAABB())) {
            return 0;
        }
    } else {
        if (!MtCollision::intersect(TraverseGeometry, mpRoot->getAABB())) {
            return 0;
        }
    }
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getJobThreadIndex();
        if (ThreadIndex == 0xffffffff) {
            ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
            if (ThreadIndex != 0xffffffff) {
                ThreadIndex += 6;
            } else {
                ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
                ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
            }
        }
        if (ThreadIndex >= 6) {
            return traverseByRecursiveConst(TraverseGeometryOrg, pCallbackOwner, pCallbackFunc, pUserPtr, FlgOneHitEnd);
        }
    }
    const u32 NowNestIndex = mTraverseStackNest[ThreadIndex];
    cNodeStackArray& NowStack = *mpTraverseStackArray[NowNestIndex][ThreadIndex];
    u32 ret = 0;
    mTraverseStackNest[ThreadIndex]++;
    NowStack.setLength(0);
    NowStack.add(mpRoot);
    do {
        const u32 StartStackNum = NowStack.length();
        Node* pNowNode = NowStack[StartStackNum - 1];
        NowStack.setLength(StartStackNum - 1);
        if (pNowNode->isLeaf()) {
            const u32 retNow = (pCallbackOwner->*pCallbackFunc)(TraverseGeometryOrg, pNowNode->mpLeaf, pUserPtr);
            ret |= retNow;
            if (FlgOneHitEnd && retNow != 0) {
                break;
            }
        } else if (GeometryType == MtGeometry::TYPE_AABB) {
            if (MtCollision::intersect(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, pNowNode->mpChild[0]->getAABB())) {
                NowStack.add(pNowNode->mpChild[0]);
            }
            if (MtCollision::intersect(static_cast<const MtGeomAABB&>(TraverseGeometryOrg).mAABB, pNowNode->mpChild[1]->getAABB())) {
                NowStack.add(pNowNode->mpChild[1]);
            }
        } else {
            if (MtCollision::intersect(TraverseGeometry, pNowNode->mpChild[0]->getAABB())) {
                NowStack.add(pNowNode->mpChild[0]);
            }
            if (MtCollision::intersect(TraverseGeometry, pNowNode->mpChild[1]->getAABB())) {
                NowStack.add(pNowNode->mpChild[1]);
            }
        }
    } while (NowStack.length() != 0);
    NowStack.setLength(0);
    mTraverseStackNest[ThreadIndex]--;
    return ret;
}

template unsigned int cDynamicBVHCollision::traverseConstCore<MtAABB, 7, true>(const MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtOBB, 8, true>(const MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtSphere, 5, true>(const MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtCapsule, 6, true>(const MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtLineSegment, 2, true>(const MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtRay, 3, true>(const MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtRayY, 21, true>(const MtGeometry&, const MtRayY&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtAABB, 7, false>(const MtGeometry&, const MtAABB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtOBB, 8, false>(const MtGeometry&, const MtOBB&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtSphere, 5, false>(const MtGeometry&, const MtSphere&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtCapsule, 6, false>(const MtGeometry&, const MtCapsule&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtLineSegment, 2, false>(const MtGeometry&, const MtLineSegment&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtRay, 3, false>(const MtGeometry&, const MtRay&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

template unsigned int cDynamicBVHCollision::traverseConstCore<MtRayY, 21, false>(const MtGeometry&, const MtRayY&, MtObject*, unsigned int(MtObject::*)(const MtGeometry&, MtObject*, const void*), const void*, unsigned int);

