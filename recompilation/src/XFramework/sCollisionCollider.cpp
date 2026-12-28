// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <string.h>
#include "sCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* sCollision::ActiveNodeInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::ActiveNodeInfo;
}

sCollision::ActiveNodeInfo::~ActiveNodeInfo() {
}

MtObject* sCollision::ColliderActiveNodeInfo::MyDTI::newInstance() const {
    return new (16) sCollision::ColliderActiveNodeInfo;
}

sCollision::ColliderActiveNodeInfo::~ColliderActiveNodeInfo() {
}

MtObject* sCollision::ColliderPassiveNodeInfo::MyDTI::newInstance() const {
    return new (16u) sCollision::ColliderPassiveNodeInfo;
}

sCollision::ColliderPassiveNodeInfo::~ColliderPassiveNodeInfo() {
}

MtObject* sCollision::NodeList::MyDTI::newInstance() const {
    return new (16u) sCollision::NodeList;
}

__attribute__((noinline)) sCollision::NodeList::~NodeList() {
    DDON_STUB("sCollision::NodeList::~NodeList")
    /* stub */
}

void sCollision::NodeList::entryNode(sCollision::Node* pRegistNode) {
    u32 ThreadID = sMain::getInstance()->getJobThreadIndex();
    if (ThreadID == 0xffffffff) {
        ThreadID = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadID != 0xffffffff) {
            ThreadID += 6;
        } else {
            ThreadID = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadID = ThreadID != 0xffffffff ? ThreadID + 12 : 18;
        }
    }
    mNodePtrArray[ThreadID].add(pRegistNode);
    pRegistNode->initialize();
}

void sCollision::NodeList::enumContact(sCollision::Node* pRegistNode, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, sCollision::OBJ_FILTER_FUNC_NODE pNodeFilteringCallback, sCollision::OBJ_FILTER_FUNC_GEOMETRY pGeometryFilteringCallback, u32 UserParam, u32 ContactType) {
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            if (ThreadIndex != 0xffffffff) {
                ThreadIndex += 12;
            } else {
                ThreadIndex = 18;
            }
        }
    }
    const u32 ThreadID = ThreadIndex;
    sCollision::ActiveNodeInfo* pNewActiveNodeInfo;
    u32 length = mActiveNodeNoUseArray[ThreadID].length();
    if (length != 0) {
        pNewActiveNodeInfo = static_cast<sCollision::ActiveNodeInfo*>(mActiveNodeNoUseArray[ThreadID][length - 1]);
        mActiveNodeNoUseArray[ThreadID].erase(length - 1);
    } else {
        pNewActiveNodeInfo = new (16u) sCollision::ActiveNodeInfo;
    }
    if (pNewActiveNodeInfo == nullptr) {
        return;
    }
    mActiveNodeArray[ThreadID].add(pNewActiveNodeInfo);
    pNewActiveNodeInfo->mpActiveNode = pRegistNode;
    pNewActiveNodeInfo->mpCallbackOwner = pCallbackOwner;
    pNewActiveNodeInfo->mpCallbackFunc = pContactCallback;
    pNewActiveNodeInfo->mpNodeFilteringCallback = pNodeFilteringCallback;
    pNewActiveNodeInfo->mpGeometryFilteringCallback = pGeometryFilteringCallback;
    pNewActiveNodeInfo->mCallbackParam = UserParam;
    pNewActiveNodeInfo->mContactFunctionType = ContactType;
    pRegistNode->initialize();
    pRegistNode->initialize();
}

void sCollision::NodeList::setupForSingleThread() {
    for (u32 i = 0; i < 19; i++) {
        setupRegistNodeJob(i);
    }
    setupRegistDataNumTotal(0);
    setupNodeGroup(0);
    setupContinuousDataAll(0);
    for (u32 i = 0; i < 19; i++) {
        setRegistActiveNodeInfoJob(i);
    }
}

void sCollision::NodeList::setupRegistNodeJob(u32 ThreadID) {
    const u32 NodeNum = mNodePtrArray[ThreadID].size();
    for (u32 i = 0; i < NodeNum; i++) {
        sCollision::Node* pNodeNow = getPassiveNode(ThreadID, i);
        if (pNodeNow == nullptr) {
            continue;
        }
        pNodeNow->setup();
        pNodeNow->updateBoundingAABB();
    }
}

void sCollision::NodeList::setupRegistDataNumTotal(u32 DummyU32) {
    mTotalNodeNum = 0;
    mTotalRequestNum = 0;
    for (u32 i = 0; i < 19; i++) {
        mTotalNodeNum += mNodePtrArray[i].length();
        mTotalRequestNum += mActiveNodeArray[i].length();
    }
}

void sCollision::NodeList::setupNodeGroup(u32 DummyU32) {
    clearCollisionNodeGroupForPassive();
    nCollision::cCollisionNodeGroup* pNowCollisionNodeGroup = nullptr;
    for (u32 i = 0; i < 19; i++) {
        const u32 NodeNum = mNodePtrArray[i].size();
        for (u32 j = 0; j < NodeNum; j++) {
            sCollision::Node* pNodeNow = getPassiveNode(i, j);
            if (pNodeNow == nullptr) {
                continue;
            }
            if (pNowCollisionNodeGroup == nullptr) {
                pNowCollisionNodeGroup = createNewCollisionNodeGroupForPassive();
            }
            if (!pNowCollisionNodeGroup->registNode(*pNodeNow)) {
                pNowCollisionNodeGroup = createNewCollisionNodeGroupForPassive();
                pNowCollisionNodeGroup->registNode(*pNodeNow);
            }
        }
    }
    if (mFlgEnablePassiveNodeBVH || mFlgForceUpdatePassiveNodeBVH) {
        const u32 GroupNum = mNodeGroupArray.size();
        for (u32 i = 0; i < GroupNum; i++) {
            pNowCollisionNodeGroup = static_cast<nCollision::cCollisionNodeGroup*>(mNodeGroupArray[i]);
            const MtAABB& NodeGroupAABB = pNowCollisionNodeGroup->getBoundingAABB();
            cDynamicBVHCollision::Node* pBvhNode = mPassiveNodeBVH.insertLeaf(NodeGroupAABB, pNowCollisionNodeGroup);
            pNowCollisionNodeGroup->registDynamicBVHNode(pBvhNode);
        }
    }
}

void sCollision::NodeList::setupContinuousDataAll(u32 DummyU32) {
    setupContinuousData_Remove();
    setupContinuousData_Initialize();
    setupContinuousData_Update();
    setupContinuousData_Add();
}

void sCollision::NodeList::setRegistActiveNodeInfoJob(u32 ThreadID) {
    u32 RequestNum = mActiveNodeArray[ThreadID].size();
    for (u32 i = 0; i < RequestNum; i++) {
        sCollision::ActiveNodeInfo* pRequest = getActiveNodeInfo(ThreadID, i);
        if (pRequest == nullptr) {
            continue;
        }
        const bool FlgUpdateAABB = pRequest->getNode()->isSetupMove(false);
        pRequest->getNode()->setup();
        if (FlgUpdateAABB) {
            pRequest->getNode()->updateBoundingAABB();
        }
    }
}

nCollision::cCollisionNodeGroup* sCollision::NodeList::createNewCollisionNodeGroupForPassive() {
    const u32 NoUseBufferNum = mNodeGroupNoUseArray.length();
    nCollision::cCollisionNodeGroup* pNewNodeGroup;
    if (NoUseBufferNum != 0) {
        pNewNodeGroup = static_cast<nCollision::cCollisionNodeGroup*>(mNodeGroupNoUseArray[NoUseBufferNum - 1]);
        pNewNodeGroup->clearGroup();
        mNodeGroupNoUseArray.erase(NoUseBufferNum - 1);
    } else {
        pNewNodeGroup = new (16u) nCollision::cCollisionNodeGroup;
    }
    mNodeGroupArray.add(pNewNodeGroup);
    return pNewNodeGroup;
}

void sCollision::NodeList::setupContinuousData_Remove() {
    u32 i;
    u32 j;
    u32 k;
    for (i = 0; i < 19; i++) {
        const u32 PassiveRemoveNum = mReserveUnRegistArrayPassive[i].length();
        for (j = 0; j < PassiveRemoveNum; j++) {
            ColliderPassiveNodeInfo* pRemovePassiveInfo = mReserveUnRegistArrayPassive[i].at(j);
            cDynamicBVHCollision::Node* pRemoveDBVTNode = pRemovePassiveInfo->mpDBVTNode;
            if (pRemoveDBVTNode != nullptr) {
                mContinuousPassiveNodeBVH.removeLeaf(pRemoveDBVTNode);
            }
            const u32 BeforeLength = mContinuousPassiveNodeArray.length();
            mContinuousPassiveNodeArray.erase(pRemovePassiveInfo);
            if (BeforeLength == mContinuousPassiveNodeArray.length()) {
                for (k = 0; k < 19; k++) {
                    const u32 BeforeLength = mReserveRegistArrayPassive[k].length();
                    mReserveRegistArrayPassive[k].setAutoDelete(false);
                    mReserveRegistArrayPassive[k].erase(pRemovePassiveInfo);
                    mReserveRegistArrayPassive[k].setAutoDelete(true);
                    if (BeforeLength != mReserveRegistArrayPassive[k].length()) {
                        break;
                    }
                }
            }
        }
        mReserveUnRegistArrayPassive[i].deleteAll(false);
        const u32 ActiveRemoveNum = mReserveUnRegistArrayActive[i].length();
        for (j = 0; j < ActiveRemoveNum; j++) {
            ColliderActiveNodeInfo* pRemoveActiveInfo = mReserveUnRegistArrayActive[i].at(j);
            const u32 BeforeLength = mContinuousActiveNodeArray.length();
            mContinuousActiveNodeArray.erase(pRemoveActiveInfo);
            if (BeforeLength == mContinuousActiveNodeArray.length()) {
                for (k = 0; k < 19; k++) {
                    const u32 BeforeLength = mReserveRegistArrayActive[k].length();
                    mReserveRegistArrayActive[k].setAutoDelete(false);
                    mReserveRegistArrayActive[k].erase(pRemoveActiveInfo);
                    mReserveRegistArrayActive[k].setAutoDelete(true);
                    if (BeforeLength != mReserveRegistArrayActive[k].length()) {
                        break;
                    }
                }
            }
        }
        mReserveUnRegistArrayActive[i].deleteAll(false);
    }
}

void sCollision::NodeList::setupContinuousData_Update() {
    const u32 NowContinuousPassiveNodeNum = mContinuousPassiveNodeArray.size();
    const u32 NowContinuousActiveNodeNum = mContinuousActiveNodeArray.size();
    for (u32 i = 0; i < NowContinuousPassiveNodeNum; i++) {
        ColliderPassiveNodeInfo* pNowPassiveInfo = static_cast<ColliderPassiveNodeInfo*>(mContinuousPassiveNodeArray[i]);
        Node* pNowNode = pNowPassiveInfo->getNode();
        pNowNode->setup();
        if (pNowPassiveInfo->isFrameUpdate()) {
            cDynamicBVHCollision::Node* pNowDBVTNode = pNowPassiveInfo->getDBVTNode();
            pNowNode->updateBoundingAABB();
            const MtAABB& NowNodeAABB = pNowNode->getBoundingAABB();
            if (pNowDBVTNode == nullptr) {
                if (mFlgEnablePassiveNodeBVH) {
                    pNowPassiveInfo->setDBVTNode(mContinuousPassiveNodeBVH.insertLeaf(NowNodeAABB, pNowNode));
                }
            } else {
                if (mFlgEnablePassiveNodeBVH) {
                    mContinuousPassiveNodeBVH.updateLeaf(NowNodeAABB, pNowDBVTNode, cDynamicBVHCollision::UPDATE_LV2);
                }
            }
        }
    }
    for (u32 i = 0; i < NowContinuousActiveNodeNum; i++) {
        ColliderActiveNodeInfo* pNowActiveInfo = static_cast<ColliderActiveNodeInfo*>(mContinuousActiveNodeArray[i]);
        Node* pNowNode = pNowActiveInfo->getNode();
        if (!pNowActiveInfo->isFrameUpdate()) {
            if (pNowNode->isSetupMove(false)) {
                pNowNode->setup();
            }
        } else {
            if (pNowNode->isSetupMove(false)) {
                pNowNode->setup();
                pNowNode->updateBoundingAABB();
            }
        }
    }
}

void sCollision::NodeList::setupContinuousData_Add() {
    for (u32 i = 0; i < 19; i++) {
        const u32 AddPassiveNum = mReserveRegistArrayPassive[i].size();
        for (u32 j = 0; j < AddPassiveNum; j++) {
            sCollision::ColliderPassiveNodeInfo* pAddPassivetInfo = mReserveRegistArrayPassive[i].at(j);
            sCollision::Node* pAddNode = pAddPassivetInfo->getNode();
            pAddNode->setup();
            pAddNode->updateBoundingAABB();
            if (mFlgEnablePassiveNodeBVH) {
                const MtAABB& AddNodeAABB = pAddNode->getBoundingAABB();
                cDynamicBVHCollision::Node* pAddDBVTNode = mContinuousPassiveNodeBVH.insertLeaf(AddNodeAABB, pAddNode);
                pAddPassivetInfo->setDBVTNode(pAddDBVTNode);
            }
        }
        mContinuousPassiveNodeArray.add(mReserveRegistArrayPassive[i]);
        mReserveRegistArrayPassive[i].clear(false);
        const u32 AddActiveNum = mReserveRegistArrayActive[i].size();
        for (u32 j = 0; j < AddActiveNum; j++) {
            sCollision::ColliderActiveNodeInfo* pAddActivetInfo = mReserveRegistArrayActive[i].at(j);
            sCollision::Node* pAddNode = pAddActivetInfo->getNode();
            const bool FlgUpdateAABB = pAddNode->isSetupMove(false);
            pAddNode->setup();
            if (FlgUpdateAABB) {
                pAddNode->updateBoundingAABB();
            }
        }
        mContinuousActiveNodeArray.add(mReserveRegistArrayActive[i]);
        mReserveRegistArrayActive[i].clear(false);
    }
}

void sCollision::NodeList::executeContact(bool FlgMultiThread) {
    if (FlgMultiThread) {
        for (u32 i = 0; i < 19; i++) {
            const u32 RequestNum = mActiveNodeArray[i].length();
            for (u32 j = 0; j < RequestNum; j++) {
                sCollision::ActiveNodeInfo* pRequest = getActiveNodeInfo(i, j);
                if (pRequest != nullptr) {
                    sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64>(&sCollision::NodeList::executeTargetActiveNodeContact), reinterpret_cast<uintptr>(pRequest));
                }
            }
        }
        const u32 ContinuousActiveNum = mContinuousActiveNodeArray.length();
        for (u32 i = 0; i < ContinuousActiveNum; i++) {
            sCollision::ColliderActiveNodeInfo* pRequest = static_cast<sCollision::ColliderActiveNodeInfo*>(mContinuousActiveNodeArray[i]);
            if (pRequest != nullptr) {
                sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64>(&sCollision::NodeList::executeTargetActiveNodeContact), reinterpret_cast<uintptr>(pRequest));
            }
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMICPTR);
    } else {
        for (u32 i = 0; i < 19; i++) {
            const u32 RequestNum = mActiveNodeArray[i].length();
            for (u32 j = 0; j < RequestNum; j++) {
                sCollision::ActiveNodeInfo* pRequest = getActiveNodeInfo(i, j);
                if (pRequest != nullptr) {
                    executeTargetActiveNodeContact(reinterpret_cast<uintptr>(pRequest));
                }
            }
        }
        const u32 ContinuousActiveNum = mContinuousActiveNodeArray.length();
        for (u32 i = 0; i < ContinuousActiveNum; i++) {
            sCollision::ColliderActiveNodeInfo* pRequest = static_cast<sCollision::ColliderActiveNodeInfo*>(mContinuousActiveNodeArray[i]);
            if (pRequest != nullptr) {
                executeTargetActiveNodeContact(reinterpret_cast<uintptr>(pRequest));
            }
        }
    }
}

void sCollision::NodeList::executeTargetActiveNodeContact(uintptr TargetActiveNodePtrData) {
    u32 t0 = sMain::getInstance()->getJobThreadIndex();
    if (t0 == 0xffffffff) {
        t0 = sMain::getInstance()->getDelayJobThreadIndex();
        if (t0 != 0xffffffff) {
            t0 += 6;
        } else {
            t0 = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            t0 = t0 != 0xffffffff ? t0 + 12 : 18;
        }
    }
    const u32 ThreadID = t0;
    ActiveNodeInfo& TargetActiveNodeInfo = *reinterpret_cast<ActiveNodeInfo*>(TargetActiveNodePtrData);
    Node* pActiveNode = TargetActiveNodeInfo.getNode();
    if (pActiveNode->getGeometryNum() == 0) {
        return;
    }
    const MtAABB& RequestNodeAABB = pActiveNode->getBoundingAABB();
    u32 FlgCallbackRun = 0;
    if (mFlgEnablePassiveNodeBVH) {
        MtGeomAABB TraverseAABB(RequestNodeAABB);
        FlgCallbackRun |= mPassiveNodeBVH.traverse(TraverseAABB, this, static_cast<cDynamicBVHCollision::TRAVERSE_CALLBACK>(&NodeList::executeTargetRequestNodeContact_BvhCallback), &TargetActiveNodeInfo, false, ThreadID);
        FlgCallbackRun |= mContinuousPassiveNodeBVH.traverse(TraverseAABB, this, static_cast<cDynamicBVHCollision::TRAVERSE_CALLBACK>(&NodeList::executeTargetRequestNodeContact_ContiuousBvhCallback), &TargetActiveNodeInfo, false, ThreadID);
    } else {
        const u32 GroupNum = mNodeGroupArray.length();
        for (u32 i = 0; i < GroupNum; i++) {
            nCollision::cCollisionNodeGroup* pNodeGroup = static_cast<nCollision::cCollisionNodeGroup*>(mNodeGroupArray[i]);
            const MtAABB& GroupAABB = pNodeGroup->getBoundingAABB();
            const bool FlgHit = MtCollision::intersect(GroupAABB, RequestNodeAABB);
            if (!FlgHit) {
                continue;
            }
            const u32 NodeNum = pNodeGroup->getNodeNum();
            for (u32 j = 0; j < NodeNum; j++) {
                Node& NowNode = static_cast<Node&>(pNodeGroup->getNode(j));
                const u32 FlgCallbackRunNow = executeTargetActiveNodeContactCore(TargetActiveNodeInfo, NowNode, 0);
                if (FlgCallbackRunNow) {
                    TargetActiveNodeInfo.startCallback(PHASE_ENUM_END, &NowNode, nullptr, nullptr, 0, 0, false);
                }
                FlgCallbackRun |= FlgCallbackRunNow;
            }
        }
        const u32 ContinuousNodeNum = mContinuousPassiveNodeArray.length();
        for (u32 i = 0; i < ContinuousNodeNum; i++) {
            ColliderPassiveNodeInfo& PassiveInfo = *static_cast<ColliderPassiveNodeInfo*>(mContinuousPassiveNodeArray[i]);
            Node* pNowNode = PassiveInfo.mpNode;
            if (pNowNode == nullptr) {
                continue;
            }
            const u32 FlgCallbackRunNow = executeTargetActiveNodeContactCore(TargetActiveNodeInfo, *pNowNode, 0);
            if (FlgCallbackRunNow) {
                TargetActiveNodeInfo.startCallback(PHASE_ENUM_END, pNowNode, nullptr, nullptr, 0, 0, false);
            }
            FlgCallbackRun |= FlgCallbackRunNow;
        }
    }
    if (FlgCallbackRun) {
        TargetActiveNodeInfo.startCallback(PHASE_END, nullptr, nullptr, nullptr, 0, 0, false);
    }
}

void sCollision::NodeList::executeContactEnd(bool FlgMultiThread) {
    if (FlgMultiThread) {
        for (u32 i = 0; i < 19; i++) {
            const u32 RequestNum = mActiveNodeArray[i].size();
            for (u32 j = 0; j < RequestNum; j++) {
                sCollision::ActiveNodeInfo* pRequest = getActiveNodeInfo(i, j);
                if (pRequest != nullptr) {
                    sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64>(&sCollision::NodeList::executeTargetRequestNodeContactEnd), reinterpret_cast<uintptr>(pRequest));
                }
            }
        }
        const u32 ContinuousActiveNum = mContinuousActiveNodeArray.size();
        for (u32 i = 0; i < ContinuousActiveNum; i++) {
            sCollision::ColliderActiveNodeInfo* pRequest = static_cast<sCollision::ColliderActiveNodeInfo*>(mContinuousActiveNodeArray[i]);
            if (pRequest != nullptr) {
                sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64>(&sCollision::NodeList::executeTargetRequestNodeContactEnd), reinterpret_cast<uintptr>(pRequest));
            }
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMICPTR);
    } else {
        for (u32 i = 0; i < 19; i++) {
            const u32 RequestNum = mActiveNodeArray[i].size();
            for (u32 j = 0; j < RequestNum; j++) {
                sCollision::ActiveNodeInfo* pRequest = getActiveNodeInfo(i, j);
                if (pRequest != nullptr) {
                    pRequest->startCallback(sCollision::PHASE_MOVE, nullptr, nullptr, nullptr, 0, 0, false);
                }
            }
        }
        const u32 ContinuousActiveNum = mContinuousActiveNodeArray.size();
        for (u32 i = 0; i < ContinuousActiveNum; i++) {
            sCollision::ColliderActiveNodeInfo* pRequest = static_cast<sCollision::ColliderActiveNodeInfo*>(mContinuousActiveNodeArray[i]);
            if (pRequest != nullptr) {
                pRequest->startCallback(sCollision::PHASE_MOVE, nullptr, nullptr, nullptr, 0, 0, false);
            }
        }
    }
}

void sCollision::NodeList::executeTargetRequestNodeContactEnd(uintptr TargetActiveNodePtrData) {
    ActiveNodeInfo& TargetActiveNodeInfo = *reinterpret_cast<ActiveNodeInfo*>(TargetActiveNodePtrData);
    if (TargetActiveNodeInfo.mpCallbackOwner == nullptr) {
        return;
    }
    if (TargetActiveNodeInfo.mpCallbackFunc == static_cast<sCollision::OBJ_FUNC>(0)) {
        return;
    }
    (TargetActiveNodeInfo.mpCallbackOwner->*TargetActiveNodeInfo.mpCallbackFunc)(sCollision::PHASE_MOVE, TargetActiveNodeInfo.mpActiveNode, static_cast<sCollision::Node*>(nullptr), static_cast<MtContact*>(nullptr), TargetActiveNodeInfo.mCallbackParam, static_cast<sCollision::TriangleInfo*>(nullptr), 0u, 0u, false);
}

bool sCollision::NodeList::setNodeListBufSize(u32 entrySize, u32 requestSize) {
    for (u32 i = 0; i < 19; i++) {
        mNodePtrArray[i].reserve(entrySize);
        mActiveNodeArray[i].reserve(requestSize);
    }
    return true;
}

void sCollision::NodeList::removeWorkBuffer() {
    u32 i = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mActiveNodeNoUseArray[i].mLength != 0) {
            v1_0 = mActiveNodeNoUseArray[i].mLength;
            i1_7 = 0;
            for (;;) {
                if (mActiveNodeNoUseArray[i].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mActiveNodeNoUseArray[i].mpArray[i1_7];
                    v2_0 = mActiveNodeNoUseArray[i].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mActiveNodeNoUseArray[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mActiveNodeNoUseArray[i].mpArray));
        }
        mActiveNodeNoUseArray[i].mpArray = nullptr;
        mActiveNodeNoUseArray[i].mBufsiz = 0;
        mActiveNodeNoUseArray[i].mLength = 0;
        if ((i + 1u) != 19) {
            i = i + 1u;
        } else {
            break;
        }
    }
    if (mNodeGroupArray.mLength != 0) {
        u32 v6_0 = mNodeGroupArray.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mNodeGroupArray.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mNodeGroupArray.mpArray[i6_3];
                v7_0 = mNodeGroupArray.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodeGroupArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeGroupArray.mpArray));
    }
    mNodeGroupArray.mpArray = nullptr;
    mNodeGroupArray.mBufsiz = 0;
    mNodeGroupArray.mLength = 0;
    if (mNodeGroupNoUseArray.mLength != 0) {
        u32 v9_0 = mNodeGroupNoUseArray.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mNodeGroupNoUseArray.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mNodeGroupNoUseArray.mpArray[i9_3];
                v10_0 = mNodeGroupNoUseArray.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodeGroupNoUseArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeGroupNoUseArray.mpArray));
    }
    mNodeGroupNoUseArray.mpArray = nullptr;
    mNodeGroupNoUseArray.mBufsiz = 0;
    mNodeGroupNoUseArray.mLength = 0;
    mPassiveNodeBVH.removeWorkBuffer();
    mContinuousPassiveNodeBVH.removeWorkBuffer();
}

u32 sCollision::NodeList::executeTargetRequestNodeContact_BvhCallback(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    sCollision::ActiveNodeInfo& TargetActiveNodeInfo = *static_cast<sCollision::ActiveNodeInfo*>(pUserPtr);
    nCollision::cCollisionNodeGroup* pNodeGroup = static_cast<nCollision::cCollisionNodeGroup*>(pLeaf);
    u32 FlgCallbackRun = 0;
    const u32 NodeNum = pNodeGroup->getNodeNum();
    for (u32 j = 0; j < NodeNum; j++) {
        sCollision::Node& NowNode = static_cast<sCollision::Node&>(pNodeGroup->getNode(j));
        FlgCallbackRun |= executeTargetActiveNodeContactCore(TargetActiveNodeInfo, NowNode, 0);
    }
    return FlgCallbackRun;
}

u32 sCollision::NodeList::executeTargetRequestNodeContact_ContiuousBvhCallback(MtGeometry& TraverseConvex, MtObject* pLeaf, void* pUserPtr) {
    sCollision::ActiveNodeInfo& TargetActiveNodeInfo = *static_cast<sCollision::ActiveNodeInfo*>(pUserPtr);
    sCollision::Node& TargetPassiveNode = *static_cast<sCollision::Node*>(pLeaf);
    return executeTargetActiveNodeContactCore(TargetActiveNodeInfo, TargetPassiveNode, 0);
}

void sCollision::NodeList::hitCheckCallback(nCollision::cCollisionNode& ActiveNode, nCollision::cCollisionNode& PassiveNode, u32 HitActiveNodeGeometryIndex, u32 HitPassiveNodeGeometryIndex, MtContact& Contact, void* pSendParam) {
    MtCollisionUtil::MtDataPtr32& SendParam = *static_cast<MtCollisionUtil::MtDataPtr32*>(pSendParam);
    sCollision::ActiveNodeInfo& req = *static_cast<sCollision::ActiveNodeInfo*>(SendParam.ptr);
    sCollision::Node& ActiveNodeN = static_cast<sCollision::Node&>(ActiveNode);
    sCollision::Node& PassiveNodeN = static_cast<sCollision::Node&>(PassiveNode);
    Contact.distance = -Contact.distance;
    req.startCallback(sCollision::PHASE_ENUM, &PassiveNodeN, &Contact, nullptr, HitActiveNodeGeometryIndex, HitPassiveNodeGeometryIndex, false);
    PassiveNodeN.startCallback(sCollision::PHASE_ENUM_INVERSE, &ActiveNodeN, req.mCallbackParam, &Contact, nullptr, HitPassiveNodeGeometryIndex, HitActiveNodeGeometryIndex, false);
}

bool sCollision::NodeList::filteringCheckCallbackNode(nCollision::cCollisionNode& ActiveNode, nCollision::cCollisionNode& PassiveNode, void* pUserPtr) {
    MtCollisionUtil::MtDataPtr32& SendParam = *static_cast<MtCollisionUtil::MtDataPtr32*>(pUserPtr);
    ActiveNodeInfo& req = *static_cast<ActiveNodeInfo*>(SendParam.ptr);
    Node& PassiveNodeN = static_cast<Node&>(PassiveNode);
    return req.isTargetNodeByCallbackFunc(PassiveNodeN);
}

bool sCollision::NodeList::filteringCheckCallbackGeometry(nCollision::cCollisionNode& ActiveNode, nCollision::cCollisionNode& PassiveNode, u32 HitActiveNodeGeometryIndex, u32 HitPassiveNodeGeometryIndex, void* pUserPtr) {
    MtCollisionUtil::MtDataPtr32& SendParam = *static_cast<MtCollisionUtil::MtDataPtr32*>(pUserPtr);
    ActiveNodeInfo& req = *static_cast<ActiveNodeInfo*>(SendParam.ptr);
    Node& PassiveNodeN = static_cast<Node&>(PassiveNode);
    return req.isTargetGeometryByCallbackFunc(PassiveNodeN, HitActiveNodeGeometryIndex, HitPassiveNodeGeometryIndex);
}

MtObject* sCollision::Collider::cNodeListArray::MyDTI::newInstance() const {
    return new (16) sCollision::Collider::cNodeListArray;
}

sCollision::Collider::cNodeListArray::~cNodeListArray() {
}

MtObject* sCollision::Collider::MyDTI::newInstance() const {
    return new (16u) sCollision::Collider;
}

sCollision::Collider::Collider() {
    mNodeListArray.setAutoDelete(true);
    mRunCountInOneFrame = 0;
    mRunCountInOneFrameMax = 2;
    mReserveBufferNumPassiveNode = 0;
    mReserveBufferNumActiveNode = 0;
    mFlgUnregistResourceAllMode = false;
}

sCollision::Collider::~Collider() {
}

void sCollision::Collider::initialize(u32 NodeListNum) {
    if (mNodeListArray.mLength != 0) {
        u32 v0_0 = mNodeListArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNodeListArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNodeListArray.mpArray[i0_3];
                v1_0 = mNodeListArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNodeListArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNodeListArray.mpArray));
    }
    mNodeListArray.mpArray = nullptr;
    mNodeListArray.mBufsiz = 0;
    mNodeListArray.mLength = 0;
    initializeNodeListNum(static_cast<s32>(NodeListNum));
    mFlgMultiThread[0] = (sMain::mpInstance)->mJobThreadNum != 1;
    mFlgMultiThread[1] = mFlgMultiThread[0];
    mFlgMultiThread[2] = false;
}

void sCollision::Collider::initializeNodeListNum(s32 NewNodeListNum) {
    mNodeListArray.deleteAll(true);
    for (s32 i = 0; i < NewNodeListNum; i++) {
        // workaround
        sCollision::Collider::cNodeListArray* pNewListArray = new (MtMemoryAllocator::getAllocator(sCollision::Collider::cNodeListArray::DTI)->memAlloc(sizeof(sCollision::Collider::cNodeListArray), 16u, sCollision::Collider::cNodeListArray::DTI.getID())) sCollision::Collider::cNodeListArray;
        mNodeListArray.add(pNewListArray);
    }
    allocateNodeListInArray(mRunCountInOneFrameMax);
}

void sCollision::Collider::allocateNodeListInArray(s32 NextArrayNum) {
    const s32 NowNodeListNum = static_cast<s32>(mNodeListArray.length());
    mRunCountInOneFrameMax = NextArrayNum;
    for (s32 i = 0; i < NowNodeListNum; i++) {
        MtArray& NowNodeListArray = *static_cast<cNodeListArray*>(mNodeListArray[i]);
        const s32 DiffNum = mRunCountInOneFrameMax - static_cast<s32>(NowNodeListArray.length());
        if (DiffNum == 0) {
            continue;
        }
        if (DiffNum > 0) {
            for (s32 j = 0; j < DiffNum; j++) {
                sCollision::NodeList* pNewList = new (16u) sCollision::NodeList;
                pNewList->mNodeListIndex = NowNodeListArray.length();
                pNewList->setNodeListBufSize(mReserveBufferNumPassiveNode, mReserveBufferNumActiveNode);
                NowNodeListArray.add(pNewList);
            }
        } else {
            const s32 DiffNumA = DiffNum < 0 ? -DiffNum : DiffNum;
            for (s32 j = 0; j < DiffNumA; j++) {
                const s32 NowLength = static_cast<s32>(NowNodeListArray.length());
                if (NowLength == 0) {
                    break;
                }
                NowNodeListArray.erase(NowLength - 1);
            }
        }
    }
}

void sCollision::Collider::setNodeListBufSize(u32 TargetTypeBits, u32 EntrySize, u32 RequestSize) {
    const u32 ListNum = getNodeListNum();
    for (u32 i = 0; i < ListNum; i++) {
        if (!isTargetTypeNodeList(TargetTypeBits, i)) {
            continue;
        }
        const u32 ListInListNum = getNodeListInArrayLength(i);
        for (u32 j = 0; j < ListInListNum; j++) {
            sCollision::NodeList* pNowNodeList = getNodeList(i, j);
            if (pNowNodeList == nullptr) {
                continue;
            }
            pNowNodeList->setNodeListBufSize(EntrySize, RequestSize);
        }
    }
}

void sCollision::Collider::removeWorkBuffer() {
    const u32 ListNum = getNodeListNum();
    for (u32 i = 0; i < ListNum; i++) {
        const u32 ListInListNum = getNodeListInArrayLength(i);
        for (u32 j = 0; j < ListInListNum; j++) {
            sCollision::NodeList* pNowNodeList = getNodeList(i, j);
            if (pNowNodeList == nullptr) {
                continue;
            }
            pNowNodeList->removeWorkBuffer();
        }
    }
}

void sCollision::Collider::entryNode(sCollision::Node* pRegistNode, u32 TargetNodeListType) {
    if (mFlgUnregistResourceAllMode) {
        return;
    }
    const u32 ListNum = getNodeListNum();
    for (u32 i = 0; i < ListNum; i++) {
        if (!isTargetTypeNodeList(TargetNodeListType, i)) {
            continue;
        }
        sCollision::NodeList* pNowNodeList = getNodeListNow(i);
        if (pNowNodeList == nullptr) {
            allocateNodeListInArray(mRunCountInOneFrameMax);
            pNowNodeList = getNodeListNow(i);
            if (pNowNodeList == nullptr) {
                continue;
            }
        }
        pNowNodeList->entryNode(pRegistNode);
    }
}

void sCollision::Collider::enumContact(sCollision::Node* pRegistActiveNode, u32 TargetNodeListType, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, u32 UserParam, u32 ContactType) {
    enumContact(pRegistActiveNode, TargetNodeListType, pCallbackOwner, pContactCallback, nullptr, nullptr, UserParam, ContactType);
}

void sCollision::Collider::enumContact(sCollision::Node* pRegistActiveNode, u32 TargetNodeListType, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, sCollision::OBJ_FILTER_FUNC_NODE pNodeFilteringCallback, sCollision::OBJ_FILTER_FUNC_GEOMETRY pGeometryFilteringCallback, u32 UserParam, u32 ContactType) {
    if (mFlgUnregistResourceAllMode) {
        return;
    }
    const u32 ListNum = getNodeListNum();
    for (u32 i = 0; i < ListNum; i++) {
        if (!isTargetTypeNodeList(TargetNodeListType, i)) {
            continue;
        }
        sCollision::NodeList* pNowNodeList = getNodeListNow(i);
        if (pNowNodeList == nullptr) {
            allocateNodeListInArray(mRunCountInOneFrameMax);
            pNowNodeList = getNodeListNow(i);
            if (pNowNodeList == nullptr) {
                continue;
            }
        }
        pNowNodeList->enumContact(pRegistActiveNode, pCallbackOwner, pContactCallback, pNodeFilteringCallback, pGeometryFilteringCallback, UserParam, ContactType);
    }
}

void sCollision::Collider::enumContactDirect(sCollision::Node& HitCheckNode, u32 TargetNodeListType, s32 TargetColliderPhaseIndex, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, u32 UserParam, u32 ContactType) {
    enumContactDirect(HitCheckNode, TargetNodeListType, TargetColliderPhaseIndex, pCallbackOwner, pContactCallback, nullptr, nullptr, UserParam, ContactType);
}

void sCollision::Collider::enumContactDirect(sCollision::Node& HitCheckNode, u32 TargetNodeListType, s32 TargetColliderPhaseIndex, MtObject* pCallbackOwner, sCollision::OBJ_FUNC pContactCallback, sCollision::OBJ_FILTER_FUNC_NODE pNodeFilteringCallback, sCollision::OBJ_FILTER_FUNC_GEOMETRY pGeometryFilteringCallback, u32 UserParam, u32 ContactType) {
    if (mFlgUnregistResourceAllMode) {
        return;
    }
    if (mRunCountInOneFrame <= TargetColliderPhaseIndex) {
        return;
    }
    const u32 ListNum = mNodeListArray.length();
    for (u32 i = 0; i < ListNum; i++) {
        if (!isTargetTypeNodeList(TargetNodeListType, i)) {
            continue;
        }
        sCollision::NodeList* pNowNodeList = getNodeList(i, TargetColliderPhaseIndex);
        if (pNowNodeList == nullptr) {
            continue;
        }
        sCollision::ActiveNodeInfo info;
        info.mpActiveNode = &HitCheckNode;
        info.mpCallbackOwner = pCallbackOwner;
        info.mpCallbackFunc = pContactCallback;
        info.mpNodeFilteringCallback = pNodeFilteringCallback;
        info.mpGeometryFilteringCallback = pGeometryFilteringCallback;
        info.mCallbackParam = UserParam;
        info.mContactFunctionType = ContactType;
        HitCheckNode.initialize();
        HitCheckNode.setup();
        HitCheckNode.updateBoundingAABB();
        pNowNodeList->executeTargetActiveNodeContact(reinterpret_cast<uintptr>(&info));
    }
}

void sCollision::Collider::setup() {
    mRunCountInOneFrameMax = mRunCountInOneFrame < mRunCountInOneFrameMax ? mRunCountInOneFrameMax : mRunCountInOneFrame;
    mRunCountInOneFrame = 0;
    const u32 ListNum = mNodeListArray.length();
    for (u32 i = 0; i < ListNum; i++) {
        const u32 ListInListNum = getNodeListInArrayLength(i);
        for (u32 j = 0; j < ListInListNum; j++) {
            sCollision::NodeList* pNowNodeList = getNodeList(i, j);
            if (pNowNodeList != nullptr) {
                pNowNodeList->setup();
            }
        }
    }
}

void sCollision::Collider::move() {
    movePhase1_runSetupObjectCollisionSystem();
    movePhase2_runContactJob();
    movePhase3_runContactEnd();
    mRunCountInOneFrame++;
}

void sCollision::Collider::movePhase1_runSetupObjectCollisionSystem() {
    const u32 ListNum = getNodeListNum();
    if (isMultiThread(0)) {
        for (u32 i = 0; i < ListNum; i++) {
            sCollision::NodeList* pNowList = getNodeListNow(i);
            if (pNowList->isActive()) {
                pNowList->addJobSetupRegistNodeJob();
            }
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC32);
        for (u32 i = 0; i < ListNum; i++) {
            sCollision::NodeList* pNowList = getNodeListNow(i);
            if (pNowList->isActive()) {
                pNowList->addJobSetupNodeGroup();
                pNowList->addJobSetupRegistDataNumTotal();
            }
        }
        for (u32 i = 0; i < ListNum; i++) {
            sCollision::NodeList* pNowList = getNodeListNow(i);
            if (pNowList->isActive()) {
                pNowList->addJobSetupRegistActiveNodeInfoJob();
            }
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC32);
    } else {
        for (u32 i = 0; i < ListNum; i++) {
            sCollision::NodeList* pNowList = getNodeListNow(i);
            if (pNowList->isActive()) {
                pNowList->setupForSingleThread();
            }
        }
    }
}

void sCollision::Collider::sync() {
    const u32 ListNum = mNodeListArray.mLength;
    if (ListNum != 0) {
        u32 i = 0;
        unsigned int i1_0;
        MtObject* v1_3;
        MtObject* v2_0;
        for (;;) {
            if (i < ListNum) {
                if (mNodeListArray.mpArray[i] != nullptr) {
                    unsigned int v1_2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mNodeListArray.mpArray[i]) + 8);
                    if (v1_2 != 0) {
                        i1_0 = 0;
                        v1_3 = mNodeListArray.mpArray[i];
                        for (;;) {
                            if (v1_3 == nullptr) {
                                v2_0 = nullptr;
                            } else {
                                cNodeListArray* pNowNodeListArray = static_cast<cNodeListArray*>(v1_3);
                                if (i1_0 < pNowNodeListArray->mLength) {
                                    if (pNowNodeListArray->mpArray[i1_0] != nullptr) {
                                        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(pNowNodeListArray->mpArray[i1_0]) + 17) = 0;
                                    }
                                }
                                v2_0 = v1_3;
                            }
                            if (v1_2 != (i1_0 + 1u)) {
                                i1_0 = i1_0 + 1u;
                                v1_3 = v2_0;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            if (ListNum != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    mFlgUnregistResourceAllMode = false;
}

void sCollision::Collider::draw() {
}

const MtDTI& sCollision::ActiveNodeInfo::getDTI() const {
    return sCollision::ActiveNodeInfo::DTI;
}

const MtDTI& sCollision::ColliderActiveNodeInfo::getDTI() const {
    return sCollision::ColliderActiveNodeInfo::DTI;
}

const MtDTI& sCollision::ColliderPassiveNodeInfo::getDTI() const {
    return sCollision::ColliderPassiveNodeInfo::DTI;
}

const MtDTI& sCollision::NodeList::getDTI() const {
    return sCollision::NodeList::DTI;
}

const MtDTI& sCollision::Collider::cNodeListArray::getDTI() const {
    return sCollision::Collider::cNodeListArray::DTI;
}

const MtDTI& sCollision::Collider::getDTI() const {
    return sCollision::Collider::DTI;
}

inline sCollision::ActiveNodeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ActiveNodeInfo::MyDTI sCollision::ActiveNodeInfo::DTI("sCollision::ActiveNodeInfo", &::MtObject::DTI, 80ul, 0u, 0u);

inline sCollision::ColliderActiveNodeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ColliderActiveNodeInfo::MyDTI sCollision::ColliderActiveNodeInfo::DTI("sCollision::ColliderActiveNodeInfo", &::sCollision::ActiveNodeInfo::DTI, 96ul, 0u, 0u);

inline sCollision::ColliderPassiveNodeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::ColliderPassiveNodeInfo::MyDTI sCollision::ColliderPassiveNodeInfo::DTI("sCollision::ColliderPassiveNodeInfo", &::MtObject::DTI, 40ul, 0u, 0u);

inline sCollision::NodeList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::NodeList::MyDTI sCollision::NodeList::DTI("sCollision::NodeList", &::MtObject::DTI, 4640ul, 0u, 0u);

inline sCollision::Collider::cNodeListArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Collider::cNodeListArray::MyDTI sCollision::Collider::cNodeListArray::DTI("sCollision::Collider::cNodeListArray", &::MtArray::DTI, 32ul, 0u, 0u);

inline sCollision::Collider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::Collider::MyDTI sCollision::Collider::DTI("sCollision::Collider", &::MtObject::DTI, 64ul, 0u, 0u);

inline sCollision::COLLIDER_CONTACT_TYPE sCollision::ActiveNodeInfo::getContactType() const {
    // unproven
    return static_cast<sCollision::COLLIDER_CONTACT_TYPE>(mContactFunctionType);
}

inline void sCollision::ActiveNodeInfo::startCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pNode, MtContact* pContact, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (mpCallbackOwner == nullptr || mpCallbackFunc == nullptr) {
        return;
    }
    (mpCallbackOwner->*mpCallbackFunc)(mode, mpActiveNode, pNode, pContact, mCallbackParam, pTriInfo, HitGeomThisID, HitGeomID, Hited);
}

inline sCollision::NodeList* sCollision::Collider::getNodeList(u32 TargetNodeListIndex, u32 TargetNodeListInArrayIndex) {
    cNodeListArray* pNowNodeListArray = nullptr;
    if (TargetNodeListIndex < this->mNodeListArray.length()) {
        pNowNodeListArray = static_cast<sCollision::Collider::cNodeListArray*>(this->mNodeListArray[TargetNodeListIndex]);
    }
    if (pNowNodeListArray == nullptr) {
        return nullptr;
    }
    return pNowNodeListArray->getNodeList(TargetNodeListInArrayIndex);
}

inline u32 sCollision::Collider::getNodeListInArrayLength(u32 TargetNodeListIndex) {
    cNodeListArray* pNowNodeListArray = nullptr;
    if (TargetNodeListIndex < this->mNodeListArray.length()) {
        pNowNodeListArray = static_cast<sCollision::Collider::cNodeListArray*>(this->mNodeListArray[TargetNodeListIndex]);
    }
    if (pNowNodeListArray == nullptr) {
        return 0;
    }
    return pNowNodeListArray->length();
}

inline sCollision::NodeList* sCollision::Collider::getNodeListNow(u32 TargetNodeListIndex) {
    return this->getNodeList(TargetNodeListIndex, this->mRunCountInOneFrame);
}

inline u32 sCollision::Collider::getNodeListNum() {
    return this->mNodeListArray.length();
}

inline bool sCollision::Collider::isMultiThread(u32 idx) {
    // unproven
    return mFlgMultiThread[idx];
}

inline bool sCollision::Collider::isTargetTypeNodeList(u32 TargetType, u32 TargetListIndex) {
    return (TargetType & (1u << TargetListIndex)) != 0;
}

inline void sCollision::Collider::movePhase2_runContactJob() {
    const u32 ListNum = getNodeListNum();
    const bool FlgMultiThread = isMultiThread(MULTITHREAD_STAGE_CONTACT);
    mRunningTypeID = 1;
    for (u32 i = 0; i < ListNum; i++) {
        sCollision::NodeList* pNowList = getNodeListNow(i);
        if (pNowList != nullptr && pNowList->isActive()) {
            pNowList->executeContact(FlgMultiThread);
        }
        mRunningTypeID <<= 1;
    }
}

inline void sCollision::Collider::movePhase3_runContactEnd() {
    const u32 ListNum = getNodeListNum();
    const bool FlgMultiThread = isMultiThread(MULTITHREAD_STAGE_CONTACT_END);
    mRunningTypeID = 1;
    for (u32 i = 0; i < ListNum; i++) {
        sCollision::NodeList* pNowList = getNodeListNow(i);
        if (pNowList != nullptr && pNowList->isActive() && pNowList->isEnableActiveNodeInfo()) {
            pNowList->executeContactEnd(FlgMultiThread);
        }
        mRunningTypeID <<= 1;
    }
}

inline sCollision::Collider::cNodeListArray::cNodeListArray() {
    this->setAutoDelete(true);
}

inline sCollision::NodeList* sCollision::Collider::cNodeListArray::getNodeList(u32 index) {
    if (index < this->mLength) {
        return static_cast<sCollision::NodeList*>(this->mpArray[index]);
    }
    return nullptr;
}

inline void* sCollision::Collider::cNodeListArray::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::Collider::cNodeListArray::DTI)->memAlloc(sz, align, ::sCollision::Collider::cNodeListArray::DTI.::MtDTI::getID());
}

inline sCollision::ColliderActiveNodeInfo::ColliderActiveNodeInfo() {
    mNodeListIndex = 0xffffffff;
    mFlgFrameUpdate = true;
}

inline bool sCollision::ColliderActiveNodeInfo::isFrameUpdate() const {
    return mFlgFrameUpdate;
}

inline void* sCollision::ColliderActiveNodeInfo::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::sCollision::ColliderActiveNodeInfo::DTI)->memAlloc(sz, align, ::sCollision::ColliderActiveNodeInfo::DTI.::MtDTI::getID());
}

inline cDynamicBVHCollision::Node* sCollision::ColliderPassiveNodeInfo::getDBVTNode() const {
    return mpDBVTNode;
}

inline bool sCollision::ColliderPassiveNodeInfo::isFrameUpdate() const {
    return mFlgFrameUpdate;
}

inline void sCollision::ColliderPassiveNodeInfo::setDBVTNode(cDynamicBVHCollision::Node* pNode) {
    mpDBVTNode = pNode;
}

inline void sCollision::NodeList::addJobSetupNodeGroup() {
    sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&sCollision::NodeList::setupNodeGroup), 0);
    sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&sCollision::NodeList::setupContinuousDataAll), 0);
}

inline void sCollision::NodeList::addJobSetupRegistActiveNodeInfoJob() {
    for (u32 i = 0; i < 19; i++) {
        sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&sCollision::NodeList::setRegistActiveNodeInfoJob), i);
    }
}

inline void sCollision::NodeList::addJobSetupRegistDataNumTotal() {
    sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&sCollision::NodeList::setupRegistDataNumTotal), 0);
}

inline void sCollision::NodeList::addJobSetupRegistNodeJob() {
    for (u32 i = 0; i < 19; i++) {
        sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&sCollision::NodeList::setupRegistNodeJob), i);
    }
}

inline void sCollision::NodeList::clearCollisionNodeGroupForPassive() {
    mNodeGroupNoUseArray.add(mNodeGroupArray);
    mNodeGroupArray.clear(false);
    mPassiveNodeBVH.unregistAll();
}

inline bool sCollision::NodeList::executeTargetActiveNodeContactCore(sCollision::ActiveNodeInfo& ActiveNodeInfo, sCollision::Node& TargetNode, u32 ThreadID) {
    if (TargetNode.getGeometryNum() == 0 || !TargetNode.isActive()) {
        return false;
    }
    sCollision::Node* pActiveNode = ActiveNodeInfo.getNode();
    if (pActiveNode == &TargetNode) {
        return false;
    }
    MtCollisionUtil::MtDataPtr32 SendParam;
    SendParam.ptr = &ActiveNodeInfo;
    SendParam.param = ThreadID;
    return pActiveNode->hitCheck(TargetNode, static_cast<nCollision::COLLISION_TYPE>(ActiveNodeInfo.getContactType()), this,
        static_cast<nCollision::OBJ_HIT_FUNC>(&sCollision::NodeList::hitCheckCallback),
        ActiveNodeInfo.isRegistFilteringFuncNode() ? static_cast<nCollision::OBJ_HIT_FUNC_FILTERING_NODE>(&sCollision::NodeList::filteringCheckCallbackNode) : nullptr,
        ActiveNodeInfo.isRegistFilteringFuncGeometry() ? static_cast<nCollision::OBJ_HIT_FUNC_FILTERING_GEOMETRY>(&sCollision::NodeList::filteringCheckCallbackGeometry) : nullptr,
        &SendParam).DetailHitCheckHitNum != 0;
}

inline sCollision::ActiveNodeInfo* sCollision::NodeList::getActiveNodeInfo(u32 ThreadID, u32 RequestIndex) {
    if (ThreadID >= 19 || RequestIndex >= mActiveNodeArray[ThreadID].size()) {
        return nullptr;
    }
    return static_cast<sCollision::ActiveNodeInfo*>(mActiveNodeArray[ThreadID][RequestIndex]);
}

inline sCollision::Node* sCollision::NodeList::getPassiveNode(u32 ThreadID, u32 NodeIndex) {
    if (ThreadID >= 19 || NodeIndex >= mNodePtrArray[ThreadID].size()) {
        return nullptr;
    }
    return static_cast<sCollision::Node*>(mNodePtrArray[ThreadID][NodeIndex]);
}

inline bool sCollision::NodeList::isActive() {
    // unproven
    return mFlgActive;
}

inline void sCollision::NodeList::setup() {
    for (u32 i = 0; i < 19; i++) {
        mNodePtrArray[i].clear(false);
        mActiveNodeNoUseArray[i].add(mActiveNodeArray[i]);
        mActiveNodeArray[i].clear(false);
    }
}

inline void sCollision::NodeList::setupContinuousData_Initialize() {
    const u32 NowContinuousActiveNodeNum = mContinuousActiveNodeArray.size();
    const u32 NowContinuousPassiveNodeNum = mContinuousPassiveNodeArray.size();
    for (u32 i = 0; i < NowContinuousPassiveNodeNum; i++) {
        ColliderPassiveNodeInfo* pNowPassiveInfo = static_cast<ColliderPassiveNodeInfo*>(mContinuousPassiveNodeArray[i]);
        if (pNowPassiveInfo->isFrameUpdate()) {
            pNowPassiveInfo->getNode()->initialize();
        }
    }
    for (u32 i = 0; i < NowContinuousActiveNodeNum; i++) {
        ColliderActiveNodeInfo* pNowActiveInfo = static_cast<ColliderActiveNodeInfo*>(mContinuousActiveNodeArray[i]);
        if (pNowActiveInfo->isFrameUpdate()) {
            Node* pNowNode = pNowActiveInfo->getNode();
            if (!pNowNode->isSetupMove(false)) {
                pNowNode->initialize();
            }
        }
    }
}

inline void sCollision::Sbc::setDBVTNode(cDynamicBVHCollision::Node* pNewNode, u32 DBvtType) {
    mpDBVTNode = pNewNode;
    mDBVTType = DBvtType;
}

inline void sCollision::Sbc::Parts::initialize(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = sCollision::Sbc::DBVT_TYPE_NONE;
    mFlgActive = true;
    mpOwnerSbc = pSbc;
    mPartsIndex = PartsIndex;
}

inline void sCollision::Sbc::Parts::setDBVTNode(cDynamicBVHCollision::Node* pNewNode, u32 DBvtType) {
    mpDBVTNode = pNewNode;
    mDBVTType = DBvtType;
}

inline uScrollCollisionGeometry* sCollision::SbcObject::getNode(u32 ArrayIndex) {
    if (mRegisterArray.at(ArrayIndex) == nullptr) {
        return nullptr;
    }
    return mRegisterArray.at(ArrayIndex)->getRegisterGeometryUnit();
}

inline cDynamicBVHCollision::Node* sCollision::SbcObject::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

inline uScrollCollisionGeometry* sCollision::SbcObject::cRegisterInfo::getRegisterGeometryUnit() const {
    return mpRegistGeometry;
}

inline cDynamicBVHCollision::Node* sCollision::cSbcSkinMesh::cRegisterInfo::getDBVTNode() {
    return mpDBVTNode;
}

template MtTypedArray<sCollision::ColliderPassiveNodeInfo>::~MtTypedArray();

template MtTypedArray<sCollision::ColliderActiveNodeInfo>::~MtTypedArray();

