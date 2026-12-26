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

const MtDTI& cAISvNavPathManager::getDTI() const {
    return cAISvNavPathManager::DTI;
}

__attribute__((weak)) MtVector3 cAISvNavPathManager::getNodePos(cAIGraph::Node* pNode) {
    DDON_STUB("cAISvNavPathManager::getNodePos")
    __builtin_unreachable();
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

__attribute__((weak)) MtObject* cAISvNavPathManager::MyDTI::newInstance() const {
    DDON_STUB("cAISvNavPathManager::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAISvPathManager::getDTI() const {
    return cAISvPathManager::DTI;
}

cAISvPathManager::~cAISvPathManager() {
    delete[] mpService;
    mLinerTree.resetDataAll();
    mParts.deleteAll(true);
}

void cAISvPathManager::reset() {
}

void cAISvPathManager::move() {
    autoUpdate();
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

__attribute__((weak)) cAIGraph::Node* cAISvPathManager::getNodeCore(const MtVector3& pos, u32 param) {
    DDON_STUB("cAISvPathManager::getNodeCore")
    return nullptr;
}

MtVector3 cAISvPathManager::getNodePos(cAIGraph::Node* pNode) {
    return MtVector3::Zero;
}

__attribute__((weak)) void cAISvPathManager::autoUpdate() {
    DDON_STUB("cAISvPathManager::autoUpdate")
    /* stub */
}

__attribute__((weak)) bool cAISvPathManager::manualUpdate() {
    DDON_STUB("cAISvPathManager::manualUpdate")
    return {};
}

__attribute__((weak)) u32 cAISvPathManager::checkCollisionFunc(const MtAABB& TraverseAABB, void* pParam, uintptr param) {
    DDON_STUB("cAISvPathManager::checkCollisionFunc")
    return {};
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

__attribute__((weak)) MtObject* cAISvPathManager::MyDTI::newInstance() const {
    DDON_STUB("cAISvPathManager::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAISvPathManager::ServiceInfo::getDTI() const {
    return cAISvPathManager::ServiceInfo::DTI;
}

cAISvPathManager::ServiceInfo::~ServiceInfo() {
    if (mpPath == nullptr) {
        return;
    }
    delete mpPath;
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

MtObject* cAISvPathManager::ServiceInfo::MyDTI::newInstance() const {
    return new (16u) cAISvPathManager::ServiceInfo;
}

const MtDTI& cAISvPathManager::PartsInfo::getDTI() const {
    return cAISvPathManager::PartsInfo::DTI;
}

__attribute__((noinline)) cAISvPathManager::PartsInfo::~PartsInfo() {
    DDON_STUB("cAISvPathManager::PartsInfo::~PartsInfo")
    /* stub */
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

__attribute__((weak)) void cAISvPathManager::PartsInfo::update(cAISvPathManager* pPath) {
    DDON_STUB("cAISvPathManager::PartsInfo::update")
    /* stub */
}

__attribute__((weak)) void cAISvPathManager::PartsInfo::compellingUpdate(cAISvPathManager* pPath) {
    DDON_STUB("cAISvPathManager::PartsInfo::compellingUpdate")
    /* stub */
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

__attribute__((weak)) MtObject* cAISvPathManager::PartsInfo::MyDTI::newInstance() const {
    DDON_STUB("cAISvPathManager::PartsInfo::MyDTI::newInstance")
    return nullptr;
}

void cAISvPathManager::PartsInfo::Node::remove() {
    // Approximate from the ELF
    if (mpNodeAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(static_cast<void*>(mpNodeAttribute));
    }
    cAIGraph::Link* t1 = mpParentToChild;
    if (t1 != nullptr) {
        MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memFree(static_cast<void*>(t1));
    }
    cAIGraph::Link* t3 = mpChildToParent;
    if (t3 != nullptr) {
        MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memFree(static_cast<void*>(t3));
    }
    if (mpLink == nullptr) {
        return;
    } else {
        if (mNumberOfLink != 0) {
            u8 v0_0 = mNumberOfLink;
            Link* v0_1 = mpLink;
            for (unsigned int i0_3 = 0;;) {
                if (v0_1[i0_3].mpLinkAttribute != nullptr) {
                    MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(static_cast<void*>(v0_1[i0_3].mpLinkAttribute));
                    if ((i0_3 + 1u) >= mNumberOfLink) {
                        break;
                    }
                    v0_0 = mNumberOfLink;
                } else {
                    if ((i0_3 + 1u) >= v0_0) {
                        break;
                    }
                }
                v0_1 = mpLink;
                i0_3 += 1u;
            }
        }
    }
    MtMemoryAllocator::getAllocator(cAISvPathManager::DTI)->memFree(static_cast<void*>(mpLink));
}

cAISvNavPathManager::~cAISvNavPathManager() {
}

inline cAISvPathManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathManager::MyDTI cAISvPathManager::DTI("cAISvPathManager", &::cAIService::DTI, 352ul, 0u, 0u);

inline cAISvPathManager::PartsInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathManager::PartsInfo::MyDTI cAISvPathManager::PartsInfo::DTI("cAISvPathManager::PartsInfo", &::MtObject::DTI, 160ul, 0u, 0u);

inline cAISvPathManager::ServiceInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathManager::ServiceInfo::MyDTI cAISvPathManager::ServiceInfo::DTI("cAISvPathManager::ServiceInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cAISvNavPathManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvNavPathManager::MyDTI cAISvNavPathManager::DTI("cAISvNavPathManager", &::cAISvPathManager::DTI, 352ul, 0u, 0u);

inline void cAISvPathManager::ServiceInfo::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvPathManager::ServiceInfo::DTI)->memFree(p_addr);
}

