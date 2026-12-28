// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAISvPathManager.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionLinerTree.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cAI.h"
#include "cAIService.h"
#include "cAISvPathFinding.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cAISvPathManager::MyDTI::newInstance() const {
    return new (16u) cAISvPathManager;
}

MtObject* cAISvPathManager::PartsInfo::MyDTI::newInstance() const {
    return new (16u) cAISvPathManager::PartsInfo;
}

MtObject* cAISvPathManager::ServiceInfo::MyDTI::newInstance() const {
    return new (16u) cAISvPathManager::ServiceInfo;
}

MtObject* cAISvNavPathManager::MyDTI::newInstance() const {
    return new (16u) cAISvNavPathManager;
}

cAISvPathManager::PartsInfo::~PartsInfo() {
    for (u32 i = 0; i < mNumberOfNode; i++) {
        mpNode[i].remove();
    }
    if (mpNode != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(mpNode);
    }
    if (mpConnectNode != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(mpConnectNode);
    }
    if (mpGraph != nullptr) {
        delete mpGraph;
    }
}

void cAISvPathManager::PartsInfo::Node::remove() {
    if (mpNodeAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(mpNodeAttribute);
    }
    if (mpParentToChild != nullptr) {
        delete[] mpParentToChild;
    }
    if (mpChildToParent != nullptr) {
        delete[] mpChildToParent;
    }
    if (mpLink != nullptr) {
        for (u32 i = 0; i < mNumberOfLink; i++) {
            mpLink[i].remove();
        }
        MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(mpLink);
    }
}

void cAISvPathManager::PartsInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mKill", &mKill, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMovement", &mMovement, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMove", &mMove, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mServiceID", &mServiceID, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMatrixID", &mMatrixID, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfNode", &mNumberOfNode, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfConnect", &mNumberOfConnect, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB", &mAABB, 1u, 0u);
}

MtUI* cAISvPathManager::PartsInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cAISvPathManager::PartsInfo::update(cAISvPathManager* pPath) {
    if (!mMove) {
        if ((mpUnit->getPos() - mOldPos).lengthSq() > 0.001f || (mpUnit->getAngle() - mOldAngle).lengthSq() > 0.001f) {
            for (u32 j = 0; j < mNumberOfConnect; j++) {
                cAIGraph::Node* pTarget = mpNode[mpConnectNode[j]].mpChildToParent->mpCurrent;
                cAIGraph::Node* pNode = mpNode[mpConnectNode[j]].mpParentToChild->mpCurrent;
                if (pTarget) {
                    mpGraph->remove(pTarget, mpNode[mpConnectNode[j]].mpParentToChild);
                }
                if (pNode) {
                    mpGraph->remove(pNode, mpNode[mpConnectNode[j]].mpChildToParent);
                }
            }
            mMove = true;
        }
    } else {
        if ((mpUnit->getPos() - mOldPos).lengthSq() < 0.001f || (mpUnit->getAngle() - mOldAngle).lengthSq() < 0.001f) {
            for (u32 j = 0; j < mNumberOfConnect; j++) {
                cAIGraph::Node* pNode = mpGraph->getNode(mpConnectNode[j]);
                cAISvPathFinding::Node* pNavNode = static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent);
                MtVector3 pos = pNavNode->mPos + pNavNode->mDir * pNavNode->mLength;
                MtMatrix mat = mpUnit->getWorldNullMatrix();
                pos = pos.transformCoord(mat);
                cAIGraph::Node* pTarget = pPath->getNodeCore(pos, 1);
                if (!pTarget) {
                    mpNode[mpConnectNode[j]].mpParentToChild->mpCurrent = nullptr;
                    mpNode[mpConnectNode[j]].mpParentToChild->mCost = 0.0f;
                    mpNode[mpConnectNode[j]].mpChildToParent->mpCurrent = nullptr;
                    mpNode[mpConnectNode[j]].mpChildToParent->mCost = 0.0f;
                } else {
                    f32 cost = (pNavNode->mPos - static_cast<cAISvPathFinding::Node*>(pTarget->mpCurrent)->mPos).length();
                    mpNode[mpConnectNode[j]].mpParentToChild->mpCurrent = pNode;
                    mpNode[mpConnectNode[j]].mpParentToChild->mCost = cost;
                    mpNode[mpConnectNode[j]].mpChildToParent->mpCurrent = pTarget;
                    mpNode[mpConnectNode[j]].mpChildToParent->mCost = cost;
                    mpGraph->insert(pTarget, mpNode[mpConnectNode[j]].mpParentToChild);
                    mpGraph->insert(pNode, mpNode[mpConnectNode[j]].mpChildToParent);
                }
            }
            mMove = false;
        }
    }
    mOldPos = mpUnit->getPos();
    mOldAngle = mpUnit->getAngle();
}

cAIGraph::Node* cAISvPathManager::getNodeCore(const MtVector3& pos, u32 param) {
    cAIGraph::Node* pNode = nullptr;
    Work work;
    work.param = param;
    MtAABB aabb(pos - 0.1f, pos + 0.1f);
    if (mLinerTree.traverse(aabb, mColFunc, reinterpret_cast<uintptr>(&work)) == 1) {
        f32 length = 3.40282347e+38f;
        for (u32 i = 0; i < work.result.length(); i++) {
            cAIGraph::Node* pN = static_cast<cAIGraph::Node*>(work.result[i]);
            u32 partsID = pN->mpParent->mData;
            PartsInfo* pInfo = static_cast<PartsInfo*>(mParts.mpArray[partsID]);
            MtMatrix mat = pInfo->mpUnit->getWorldNullMatrix();
            MtVector3 p = getNodePos(pN);
            f32 l = (p.transformCoord(mat) - pos).lengthSq();
            if (length > l) {
                length = l;
                pNode = pN;
            }
        }
        work.result.clear(true);
    }
    return pNode;
}

void cAISvPathManager::PartsInfo::compellingUpdate(cAISvPathManager* pPath) {
    for (u32 j = 0; j < mNumberOfConnect; j++) {
        cAIGraph::Node* pTarget = mpNode[mpConnectNode[j]].mpChildToParent->mpCurrent;
        cAIGraph::Node* pNode = mpNode[mpConnectNode[j]].mpParentToChild->mpCurrent;
        if (pTarget) {
            mpGraph->remove(pTarget, mpNode[mpConnectNode[j]].mpParentToChild);
        }
        if (pNode) {
            mpGraph->remove(pNode, mpNode[mpConnectNode[j]].mpChildToParent);
        }
    }
    for (u32 j = 0; j < mNumberOfConnect; j++) {
        cAIGraph::Node* pNode = mpGraph->getNode(mpConnectNode[j]);
        cAISvPathFinding::Node* pNavNode = static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent);
        MtVector3 pos = pNavNode->mPos + pNavNode->mDir * pNavNode->mLength;
        MtMatrix mat = mpUnit->getWorldNullMatrix();
        pos = pos.transformCoord(mat);
        cAIGraph::Node* pTarget = pPath->getNodeCore(pos, 1);
        if (!pTarget) {
            mpNode[mpConnectNode[j]].mpParentToChild->mpCurrent = nullptr;
            mpNode[mpConnectNode[j]].mpParentToChild->mCost = 0.0f;
            mpNode[mpConnectNode[j]].mpChildToParent->mpCurrent = nullptr;
            mpNode[mpConnectNode[j]].mpChildToParent->mCost = 0.0f;
        } else {
            f32 cost = (pNavNode->mPos - static_cast<cAISvPathFinding::Node*>(pTarget->mpCurrent)->mPos).length();
            mpNode[mpConnectNode[j]].mpParentToChild->mpCurrent = pNode;
            mpNode[mpConnectNode[j]].mpParentToChild->mCost = cost;
            mpNode[mpConnectNode[j]].mpChildToParent->mpCurrent = pTarget;
            mpNode[mpConnectNode[j]].mpChildToParent->mCost = cost;
            mpGraph->insert(pTarget, mpNode[mpConnectNode[j]].mpParentToChild);
            mpGraph->insert(pNode, mpNode[mpConnectNode[j]].mpChildToParent);
        }
    }
    mOldPos = mpUnit->getPos();
    mOldAngle = mpUnit->getAngle();
}

void cAISvPathManager::PartsInfo::removeLinkAll() {
    if (mNumberOfConnect != 0) {
        Node* v0_0 = mpNode;
        u32* v0_1 = mpConnectNode;
        for (unsigned int i0_2 = 0;;) {
            u32 t0 = v0_1[i0_2];
            cAIGraph::Link* t1 = v0_0[t0].mpParentToChild;
            cAIGraph::Link* t2 = v0_0[t0].mpChildToParent;
            cAIGraph::Node* pTarget = t2->mpCurrent;
            cAIGraph::Node* pNode = t1->mpCurrent;
            if (pTarget != nullptr) {
                cAIGraph* t3 = mpGraph;
                t3->remove(pTarget, t1);
            }
            if (pNode != nullptr) {
                cAIGraph* t5 = mpGraph;
                Node* t6 = mpNode;
                u32* t7 = mpConnectNode;
                u32 t8 = t7[i0_2];
                cAIGraph::Link* t9 = t6[t8].mpChildToParent;
                t5->remove(pNode, t9);
            }
            Node* t11 = mpNode;
            u32* t12 = mpConnectNode;
            u32 t13 = t12[i0_2];
            cAIGraph::Link* t14 = t11[t13].mpChildToParent;
            t14->mpCurrent = nullptr;
            t14->mCost = 0.0f;
            cAIGraph::Link* t15 = t11[t13].mpParentToChild;
            t15->mpCurrent = nullptr;
            t15->mCost = 0.0f;
            if ((i0_2 + 1u) < mNumberOfConnect) {
                v0_0 = t11;
                v0_1 = t12;
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
}

void cAISvPathManager::ServiceInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpPath", reinterpret_cast<MtObject* *>(&mpPath), 0u, 0u);
}

bool cAISvPathManager::ServiceInfo::GraphFunc(MtObject* adr1, u32& num, u32& index, f32& cost, u32& param) {
    cAISvPathFinding::Node* node1 = static_cast<cAISvPathFinding::Node*>(adr1);
    if ((num) < node1->mNumberOfLink) {
        cost = node1->mpLink[num].mCost;
        param = 0;
        index = static_cast<u32>(node1->mpLink[num].mNodeIndex);
        num = (num) + 1u;
        return true;
    } else {
        return false;
    }
}

u32 cAISvPathManager::checkCollisionFunc(const MtAABB& TraverseAABB, void* pParam, uintptr param) {
    PartsInfo* pParts = static_cast<PartsInfo*>(pParam);
    Work* pWork = reinterpret_cast<Work*>(param);
    if (pWork->param & 1) {
        MtVector3 pos = (TraverseAABB.minpos + TraverseAABB.maxpos) * 0.5f;
        mpService[pParts->mServiceID].mpPath->mMatrixIndex = pParts->mMatrixID;
        cAIGraph::Node* pNode = mpService[pParts->mServiceID].mpPath->getNode(false, pos, (pWork->param & 2) != 0);
        if (pNode) {
            pNode = pParts->mpGraph->getNode(pNode->mID);
            if (pNode) {
                pWork->result.add(pNode);
                return 1;
            }
        }
    } else if (pWork->param & 4) {
        pWork->result.add(pParts);
        return 1;
    }
    return 0;
}

cAISvPathManager::~cAISvPathManager() {
    delete[] mpService;
    mLinerTree.resetDataAll();
    mParts.deleteAll(true);
}

cAISvPathManager::ServiceInfo::~ServiceInfo() {
    if (mpPath == nullptr) {
        return;
    }
    delete mpPath;
}

void cAISvPathManager::reset() {
}

void cAISvPathManager::move() {
    autoUpdate();
}

__attribute__((weak)) void cAISvPathManager::autoUpdate() {
    DDON_STUB("cAISvPathManager::autoUpdate")
    /* stub */
}

void cAISvPathManager::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
}

MtUI* cAISvPathManager::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

cAIGraph::Node* cAISvPathManager::getNode(const MtVector3& pos, bool f) {
    return getNodeCore(pos, static_cast<u32>((f * 2) + 1));
}

__attribute__((weak)) bool cAISvPathManager::manualUpdate() {
    DDON_STUB("cAISvPathManager::manualUpdate")
    return {};
}

cAISvNavPathManager::~cAISvNavPathManager() {
}

bool cAISvNavPathManager::intersectNode(cAIGraph::Node* pNode, const MtSphere& s, cAISvPathFinding* pPath) {
    cAISvNavPathFinding* pNav = static_cast<cAISvNavPathFinding*>(pPath);
    MtTriangle tri = pNav->getTriangle(pNode, false);
    return MtCollision::intersect(tri, s);
}

bool cAISvNavPathManager::intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, cAISvPathFinding* pPath) {
    cAISvNavPathFinding* pNav = static_cast<cAISvNavPathFinding*>(pPath);
    MtTriangle tri = pNav->getTriangle(pNode, false);
    return MtCollision::intersect(tri, c);
}

bool cAISvNavPathManager::intersectNode(cAIGraph::Node* pNode, const MtAABB& a, cAISvPathFinding* pPath) {
    cAISvNavPathFinding* pNav = static_cast<cAISvNavPathFinding*>(pPath);
    MtTriangle tri = pNav->getTriangle(pNode, false);
    return MtCollision::intersect(tri, a);
}

bool cAISvNavPathManager::intersectNode(cAIGraph::Node* pNode, const MtOBB& o, cAISvPathFinding* pPath) {
    cAISvNavPathFinding* pNav = static_cast<cAISvNavPathFinding*>(pPath);
    MtTriangle tri = pNav->getTriangle(pNode, false);
    return MtCollision::intersect(tri, o);
}

const MtDTI& cAISvPathManager::ServiceInfo::getDTI() const {
    return cAISvPathManager::ServiceInfo::DTI;
}

const MtDTI& cAISvPathManager::PartsInfo::getDTI() const {
    return cAISvPathManager::PartsInfo::DTI;
}

const MtDTI& cAISvPathManager::getDTI() const {
    return cAISvPathManager::DTI;
}

MtVector3 cAISvPathManager::getNodePos(cAIGraph::Node* pNode) {
    return MtVector3::Zero;
}

bool cAISvPathManager::intersectNode(cAIGraph::Node* pNode, const MtSphere& s, cAISvPathFinding* pPath) {
    return false;
}

bool cAISvPathManager::intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, cAISvPathFinding* pPath) {
    return false;
}

bool cAISvPathManager::intersectNode(cAIGraph::Node* pNode, const MtAABB& a, cAISvPathFinding* pPath) {
    return false;
}

bool cAISvPathManager::intersectNode(cAIGraph::Node* pNode, const MtOBB& o, cAISvPathFinding* pPath) {
    return false;
}

const MtDTI& cAISvNavPathManager::getDTI() const {
    return cAISvNavPathManager::DTI;
}

MtVector3 cAISvNavPathManager::getNodePos(cAIGraph::Node* pNode) {
    return pNode != nullptr ? static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent)->mPos : MtVector3::Zero;
}

inline cAISvPathManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathManager::MyDTI cAISvPathManager::DTI("cAISvPathManager", &::cAIService::DTI, 352ul, 0u, 0u);

inline cAISvPathManager::PartsInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathManager::PartsInfo::MyDTI cAISvPathManager::PartsInfo::DTI("cAISvPathManager::PartsInfo", &::MtObject::DTI, 160ul, 0u, 0u);

inline cAISvPathManager::ServiceInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathManager::ServiceInfo::MyDTI cAISvPathManager::ServiceInfo::DTI("cAISvPathManager::ServiceInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cAISvNavPathManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvNavPathManager::MyDTI cAISvNavPathManager::DTI("cAISvNavPathManager", &::cAISvPathManager::DTI, 352ul, 0u, 0u);

inline cAISvNavPathManager::cAISvNavPathManager() {
    // unproven
}

inline void* cAISvNavPathManager::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAISvNavPathManager::DTI.::MtDTI::getID());
}

inline cAISvPathManager::cAISvPathManager() {
    mNumberOfNode = 0;
    mNumberOfService = 0;
    mpService = nullptr;
    mListEnable = false;
    mAutoDelete = false;
    mManualUpdate = false;
    mBeUpdate = false;
    mType = UNIT_NAME;
    mColFunc.pOwnerObj = this;
    mColFunc.pFunc = static_cast<MtCollisionUtil::MtLinerTree::COLLISION_CHECK_FUNC>(&cAISvPathManager::checkCollisionFunc);
    mLinerTree.clear();
    mParts.setAutoDelete(true);
}

inline void* cAISvPathManager::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAISvPathManager::DTI.::MtDTI::getID());
}

inline cAISvPathManager::PartsInfo::PartsInfo() {
    mMovement = false;
    mMove = true;
    mKill = false;
    mNumberOfNode = 0;
    mpNode = nullptr;
    mpUnit = nullptr;
    mpGraph = nullptr;
    mAABB = MtAABB::Empty;
    mNumberOfConnect = 0;
    mpConnectNode = nullptr;
}

inline void* cAISvPathManager::PartsInfo::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAISvPathManager::PartsInfo::DTI.::MtDTI::getID());
}

inline void cAISvPathManager::ServiceInfo::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvPathManager::ServiceInfo::DTI)->memFree(p_addr);
}

