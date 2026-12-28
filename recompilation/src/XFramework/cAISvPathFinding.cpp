// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAISvPathFinding.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cAI.h"
#include "cAIService.h"
#include "cAISvDynamicPathFinding.h"
#include "cResource.h"
#include "rAIPathBase.h"
#include "rAIWayPoint.h"
#include "rNavigationMesh.h"
#include "sAI.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cAISvPathFinding::MyDTI::newInstance() const {
    return nullptr;
}

cAISvPathFinding::cAISvPathFinding() {
    mpNode = nullptr;
    mpLink = nullptr;
    mpAttribute = nullptr;
    mpLinkAttribute = nullptr;
    mpGraph = nullptr;
    mMovement = false;
    mEnableReferenceCounter = false;
    mNumberOfMatrix = 0;
    mpMatrix = nullptr;
    mMatrixIndex = 0;
    cAISvDynamicPathFinding* pDPath = static_cast<cAISvDynamicPathFinding*>(sAI::getInstance()->getService(cAISvDynamicPathFinding::DTI, nullptr));
    if (pDPath == nullptr) {
        pDPath = new (16u) cAISvDynamicPathFinding;
        sAI::getInstance()->addService(pDPath, "DynamicPathFinding");
    }
    mExclusionIndex = 0;
    mExclusionAttr = 0;
    mpExpData = nullptr;
    mEnableWorldOffset = false;
    mWorldOffset = MtVector3::Zero;
}

cAISvPathFinding::~cAISvPathFinding() {
    if (mpGraph != nullptr) {
        delete mpGraph;
        mpGraph = nullptr;
    }
    delete[] mpNode;
    if (mpLink != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLink);
    }
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpAttribute);
    }
    if (mpLinkAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLinkAttribute);
    }
    if (mpMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpMatrix);
    }
    delete mpTree;
    if (mpExpData != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpExpData);
    }
    reset();
}

void cAISvPathFinding::reset() {
}

void cAISvPathFinding::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGraph", reinterpret_cast<MtObject* *>(&mpGraph), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableWorldOffset", &mEnableWorldOffset, 0u, 0u);
}

MtUI* cAISvPathFinding::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

void cAISvPathFinding::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute) {
    MtVector3 addOffset = offset;
    if (absolute != MtVector3::Zero) {
        addOffset = absolute - mWorldOffset;
    }
    mWorldOffset += addOffset;
}

void cAISvPathFinding::addMatrix(const MtMatrix& mat) {
    u32 n = mNumberOfMatrix + 1;
    MtMatrix* pMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(sizeof(MtMatrix) * n, 16u));
    for (u32 i = 0; i < n; i++) {
        pMatrix[i] = MtMatrix::Identity;
    }
    for (u32 i = 0; i < mNumberOfMatrix; i++) {
        pMatrix[i] = mpMatrix[i];
    }
    pMatrix[mNumberOfMatrix++] = mat;
    if (mpMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpMatrix);
    }
    mpMatrix = pMatrix;
}

void cAISvPathFinding::removeMatrix(u32 index) {
    if (mNumberOfMatrix == 0) {
        return;
    }
    u32 n = mNumberOfMatrix - 1;
    MtMatrix* pMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(sizeof(MtMatrix) * n, 16u));
    for (u32 i = 0; i < n; i++) {
        pMatrix[i] = MtMatrix::Identity;
    }
    n = 0;
    for (u32 i = 0; i < mNumberOfMatrix; i++) {
        if (i != index) {
            pMatrix[n] = mpMatrix[n];
            n++;
        }
    }
    if (mpMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpMatrix);
    }
    mpMatrix = pMatrix;
    mNumberOfMatrix = n;
}

__attribute__((weak)) void cAISvPathFinding::setLinkEx(const MtOBB& obb, bool f) {
    DDON_STUB("cAISvPathFinding::setLinkEx")
    /* stub */
}

bool cAISvPathFinding::GraphFunc(MtObject* adr1, u32& num, u32& index, f32& cost, u32& param) {
    Node* node1 = static_cast<Node*>(adr1);
    if ((num) < node1->mNumberOfLink) {
        cost = node1->mpLink[num].mCost;
        index = static_cast<u32>(node1->mpLink[num].mNodeIndex);
        num = (num) + 1u;
        return true;
    } else {
        return false;
    }
}

void cAISvPathFinding::setHashNode(u32 size) {
    if (mpNode != nullptr) {
        delete[] mpNode;
        mpNode = nullptr;
    }
    if (size != 0) {
        mpNode = new (16u) Node[size];
    }
}

MtObject* cAISvPathFinding::Node::MyDTI::newInstance() const {
    return new (16u) cAISvPathFinding::Node;
}

cAISvPathFinding::Node::Node() {
    mNodeIndex = 0;
    mNumberOfAttr = 0;
    mNumberOfLink = 0;
    mpLink = nullptr;
    mpNodeAttr = nullptr;
    mPos.x = MtVector3::Zero.x;
    mPos.y = MtVector3::Zero.y;
    mPos.z = MtVector3::Zero.z;
    mPos.pad_ = 0.0f;
    mpGeometry = nullptr;
    mConnect = false;
    mDir.x = MtVector3::Zero.x;
    mDir.y = MtVector3::Zero.y;
    mDir.z = MtVector3::Zero.z;
    mDir.pad_ = 0.0f;
    mLength = 0.0f;
    mNumberOfExpData = 0;
    mpExpData = nullptr;
}

cAISvPathFinding::Node::~Node() {
    if (mpGeometry == nullptr) {
        return;
    }
    delete mpGeometry;
}

void cAISvPathFinding::Node::removeData() {
    if (mpNodeAttr != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpNodeAttr);
        mpNodeAttr = nullptr;
    }
    if (mpLink != nullptr) {
        for (u32 i = 0; i < mNumberOfLink; i++) {
            if (mpLink[i].mpAttr != nullptr) {
                MtMemoryAllocator::getAllocator(DTI)->memFree(mpLink[i].mpAttr);
                mpLink[i].mpAttr = nullptr;
            }
        }
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLink);
        mpLink = nullptr;
    }
    if (mpGeometry != nullptr) {
        delete mpGeometry;
        mpGeometry = nullptr;
    }
}

MtObject* cAISvNavPathFinding::NavArea::MyDTI::newInstance() const {
    return new (16u) cAISvNavPathFinding::NavArea;
}

cAISvNavPathFinding::NavArea::~NavArea() {
    if (mpLink != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memFree(static_cast<void*>(mpLink));
    }
    if (mpChild == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cAISvPathFinding::DTI)->memFree(static_cast<void*>(mpChild));
}

MtObject* cAISvNavPathFinding::MyDTI::newInstance() const {
    return new (16u) cAISvNavPathFinding;
}

MtObject* cAISvNavPathFinding::navCell::MyDTI::newInstance() const {
    return new (16u) cAISvNavPathFinding::navCell;
}

cAISvNavPathFinding::~cAISvNavPathFinding() {
    delete[] mpArea;
    if (mpVertex != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpVertex);
    }
    delete[] mpNavCell;
    if (mpVertexIndex != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpVertexIndex);
    }
    if (mpPortal != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpPortal);
    }
    if (mpNearWall != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpNearWall);
    }
    if (mpWallDistance != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpWallDistance);
    }
}

void cAISvNavPathFinding::reset() {
}

void cAISvNavPathFinding::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGraph", reinterpret_cast<MtObject* *>(&mpGraph), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableWorldOffset", &mEnableWorldOffset, 0u, 0u);
}

MtUI* cAISvNavPathFinding::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

__attribute__((weak)) void cAISvNavPathFinding::setNavigationMesh(rNavigationMesh* _pNavigationMesh) {
    DDON_STUB("cAISvNavPathFinding::setNavigationMesh")
    /* stub */
}

void cAISvNavPathFinding::setNumberOfVertex(u32 num) {
    if (mpVertex != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvNavPathFinding::DTI)->memFree(static_cast<void*>(mpVertex));
    }
    if (mpNearWall != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvNavPathFinding::DTI)->memFree(static_cast<void*>(mpNearWall));
    }
    if (mpWallDistance != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvNavPathFinding::DTI)->memFree(static_cast<void*>(mpWallDistance));
    }
    if (num != 0) {
        mpVertex = static_cast<MtVector3*>(MtMemoryAllocator::getAllocator(cAISvNavPathFinding::DTI)->memAlloc(static_cast<size_t>(num) * 16, 16u));
        mpNearWall = static_cast<bool*>(MtMemoryAllocator::getAllocator(cAISvNavPathFinding::DTI)->memAlloc(num, 16u));
        mpWallDistance = static_cast<u16*>(MtMemoryAllocator::getAllocator(cAISvNavPathFinding::DTI)->memAlloc(static_cast<size_t>(num) * 2, 16u));
    }
    mNumberOfVertex = static_cast<unsigned short>(num);
}

void cAISvNavPathFinding::setNavCell(rNavigationMesh::nodeData* pNode, u32 index, u32& vn, u32& pn) {
    if (index < mNumberOfCell) {
        mpNavCell[index].mIndex = pNode->getIndex();
        mpNavCell[index].mNumberOfIndex = pNode->getNodeOfPolygon();
        mpNavCell[index].mpVertexIndex = &mpVertexIndex[vn];
        for (u32 i = 0; i < mpNavCell[index].mNumberOfIndex; i++) {
            mpNavCell[index].mpVertexIndex[i] = pNode->getNodeArea(i);
        }
        mpNavCell[index].mpPortal = &mpPortal[pn];
        for (u32 i = 0; i < pNode->getNumberOfLink(); i++) {
            mpNavCell[index].mpPortal[i] = pNode->getPortal(i);
        }
        vn += pNode->getNodeOfPolygon();
        pn += pNode->getNumberOfLink();
    }
}

void cAISvNavPathFinding::setTree(cAIQuadTree* pTree) {
    if (mpTree) {
        delete mpTree;
    }
    mpTree = new (16u) cAIQuadTree;
    mpTree->createNode(pTree->getRegion(), pTree->getNest(), pTree->getNumberOfNode(), true);
    for (u32 i = 0; i < pTree->mNumberOfNode; i++) {
        cAITreeBase::Node* pNode = &mpTree->mpNode[i];
        cAITreeBase::Node* ppNode = &pTree->mpNode[i];
        u32 num = ppNode->mNumberOfObject;
        if (num) {
            pNode->mNumberOfObject = num;
            pNode->mpObjectList = new cAITreeBase::Node::ObjectList[num];
        }
        for (u32 j = 0; j < num; j++) {
            u32 param = ppNode->mpObjectList[j].mParam;
            rNavigationMesh::nodeData* n = static_cast<rNavigationMesh::nodeData*>(ppNode->mpObjectList[j].mpObj);
            if (j < pNode->mNumberOfObject) {
                pNode->mpObjectList[j].mpObj = &mpNavCell[n->getIndex()];
                pNode->mpObjectList[j].mParam = param;
            }
        }
    }
}

void cAISvNavPathFinding::setHashArea(u32 size) {
    if (mpArea != nullptr) {
        delete[] mpArea;
        mpArea = nullptr;
    }
    if (size != 0) {
        mpArea = new (16u) NavArea[size];
    }
}

void cAISvNavPathFinding::removeNavigationMesh() {
    if (mpGraph != nullptr) {
        delete mpGraph;
        mpGraph = nullptr;
    }
    if (mpVertex != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpVertex);
    }
    delete[] mpNavCell;
    delete[] mpArea;
    if (mpNearWall != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpNearWall);
    }
    if (mpWallDistance != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpWallDistance);
    }
    delete mpTree;
    delete[] mpNode;
    if (mpLink != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLink);
    }
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpAttribute);
    }
    if (mpLinkAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLinkAttribute);
    }
    if (mpVertexIndex != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpVertexIndex);
    }
    if (mpPortal != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpPortal);
    }
    mpVertex = nullptr;
    mpNavCell = nullptr;
    mpNearWall = nullptr;
    mpWallDistance = nullptr;
    mMeshEnable = false;
    mpArea = nullptr;
    mpVertexIndex = nullptr;
    mpPortal = nullptr;
    mpTree = nullptr;
    mpNode = nullptr;
    mpLink = nullptr;
    mpAttribute = nullptr;
    mpLinkAttribute = nullptr;
}

bool cAISvNavPathFinding::getJointEdge(u32 node0, u32 node1, MtLineSegment& line) {
    cAISvPathFinding::Node* pNode0 = static_cast<cAISvPathFinding::Node*>(mpGraph->getNode(node0)->mpCurrent);
    cAISvPathFinding::Node* pNode1 = static_cast<cAISvPathFinding::Node*>(mpGraph->getNode(node1)->mpCurrent);
    navCell* pCell = getNavCell(node0);
    s32 portal = -1;
    for (u32 i = 0; i < pNode0->mNumberOfLink; i++) {
        if (pNode1->mNodeIndex == pNode0->mpLink[i].mNodeIndex) {
            portal = pCell->mpPortal[i];
            break;
        }
    }
    if (portal < 0) {
        return false;
    }
    s32 index1 = portal;
    s32 index2 = (portal + 1 != pCell->mNumberOfIndex) ? portal + 1 : 0;
    MtVector3 p0 = getVertex(pCell->mpVertexIndex[index1]);
    MtVector3 p1 = getVertex(pCell->mpVertexIndex[index2]);
    line = MtLineSegment(p0, p1);
    return true;
}

cAIGraph::Node* cAISvNavPathFinding::getNodeCore(bool useWorldOffset, const MtVector3& pos, bool f, f32 low, f32 high, u32 attr, u32 index, u32 boolean, u32 exception) {
    cAIGraph::Node* node = nullptr;
    f32 d = (high > 3.40282347e+38f - low) ? low : low + high;
    MtVector3 p(pos.x, pos.y + high, pos.z);
    if (useWorldOffset && mEnableWorldOffset) {
        p -= mWorldOffset;
    }
    if (mMovement) {
        p = p.transformCoord(mpMatrix[mMatrixIndex].inverseFast());
    }
    u32 n = mpTree->getNest() - 1;
    cAITreeBase::Node* pNode = mpTree->getNode(p, n);
    if (pNode != nullptr) {
        for (u32 j = 0; j < pNode->mNumberOfObject; j++) {
            navCell* ppNode = static_cast<navCell*>(pNode->mpObjectList[j].mpObj);
            cAIGraph::Node* current = mpGraph->getNode(ppNode->mIndex);
            if (mExclusionAttr != 0 && current != nullptr) {
                cAISvPathFinding::Node* cNode = static_cast<cAISvPathFinding::Node*>(current->mpCurrent);
                if (cNode->mNumberOfAttr > mExclusionIndex) {
                    if ((cNode->mpNodeAttr[mExclusionIndex] & mExclusionAttr) != 0) {
                        continue;
                    }
                }
            }
            if (attr != 0 && current != nullptr) {
                cAISvPathFinding::Node* cNode = static_cast<cAISvPathFinding::Node*>(current->mpCurrent);
                if (cNode->mNumberOfAttr > index) {
                    u32 comp = cNode->mpNodeAttr[index];
                    u32 exp = 0xFFFFFFFF;
                    if (exception != 0) {
                        exp = comp & exception;
                    }
                    if (exp != 0) {
                        switch (boolean) {
                            case 3:
                                if (comp == attr) {
                                    continue;
                                }
                                break;
                            case 2:
                                if ((comp & attr) != 0) {
                                    continue;
                                }
                                break;
                            case 1:
                                if ((comp & attr) == 0) {
                                    continue;
                                }
                                break;
                            case 0:
                                if (comp != attr) {
                                    continue;
                                }
                                break;
                        }
                    }
                }
            }
            if (intersection(ppNode, p, &d)) {
                node = mpGraph->getNode(ppNode->mIndex);
            }
        }
        if (node == nullptr && f) {
            node = getAroundNode(p, attr, index, boolean);
        }
    }
    return node;
}

bool cAISvNavPathFinding::intersection(cAISvNavPathFinding::navCell* node, const MtVector3& pos, f32* d) {
    if (node->mNumberOfIndex < 2) {
        return false;
    }
    MtVector3 v0 = mpVertex[node->mpVertexIndex[0]];
    MtVector3 v1 = mpVertex[node->mpVertexIndex[1]];
    MtVector3 v2 = mpVertex[node->mpVertexIndex[2]];
    MtTriangle tri(v0, v1, v2);
    MtRay ray(pos, MtVector3(0.0f, -1.0f, 0.0f));
    f32 pRay_t = 0.0f;
    if (MtCollision::find(ray, tri, &pRay_t, nullptr, nullptr)) {
        if (*d > pRay_t) {
            *d = pRay_t;
            return true;
        }
    }
    return false;
}

cAIGraph::Node* cAISvNavPathFinding::getAroundNode(const MtVector3& pos, u32 attr, u32 index, u32 boolean) {
    u32 div = mpTree->getAxisPartition();
    MtAABB aabb = mpTree->getRegion();
    MtVector3 xz = (aabb.maxpos - aabb.minpos) * (1.0f / div);
    MtVector3 p = MtVector3::Zero;
    cAIGraph::Node* node = nullptr;
    f32 d = mAroundLimitSq;
    bool hit = false;
    MtVector3 revPos = pos;
    if (!MtCollision::intersect(aabb, revPos)) {
        revPos = revPos.minimize(aabb.maxpos);
        revPos = revPos.maximize(aabb.minpos);
    }
    s32 x = 1;
    s32 z = 1;
    while (!hit) {
        for (s32 i = -x; i <= x; i++) {
            for (s32 j = -z; j <= z; j++) {
                if (abs(i) != x && abs(j) != z && x != 1) {
                    continue;
                }
                p = revPos;
                p.x += xz.x * i;
                p.z += xz.z * j;
                u32 n = mpTree->getNest() - 1;
                cAITreeBase::Node* pNode = mpTree->getNode(p, n);
                if (pNode == nullptr) {
                    continue;
                }
                for (u32 k = 0; k < pNode->getNumberOfObject(); k++) {
                    navCell* ppNode = static_cast<navCell*>(pNode->getObject(k));
                    if (ppNode == nullptr) {
                        continue;
                    }
                    cAIGraph::Node* current = mpGraph->getNode(ppNode->mIndex);
                    if (mExclusionAttr != 0 && current != nullptr) {
                        cAISvPathFinding::Node* cNode = static_cast<cAISvPathFinding::Node*>(current->mpCurrent);
                        if (cNode->mNumberOfAttr > mExclusionIndex) {
                            if (cNode->mpNodeAttr[mExclusionIndex] & mExclusionAttr) {
                                continue;
                            }
                        }
                    }
                    if (attr != 0 && current != nullptr) {
                        cAISvPathFinding::Node* cNode = static_cast<cAISvPathFinding::Node*>(current->mpCurrent);
                        if (cNode->mNumberOfAttr > index) {
                            switch (boolean) {
                            case NOT:
                                if (cNode->mpNodeAttr[index] == attr) {
                                    continue;
                                }
                                break;
                            case XOR:
                                if (cNode->mpNodeAttr[index] & attr) {
                                    continue;
                                }
                                break;
                            case OR:
                                if (!(cNode->mpNodeAttr[index] & attr)) {
                                    continue;
                                }
                                break;
                            case AND:
                                if (cNode->mpNodeAttr[index] != attr) {
                                    continue;
                                }
                                break;
                            }
                        }
                    }
                    for (u32 l = 0; l < 3; l++) {
                        u32 index0 = l;
                        u32 index1 = (l >= 2) ? 0 : l + 1;
                        MtLineSegment line(mpVertex[ppNode->mpVertexIndex[index0]], mpVertex[ppNode->mpVertexIndex[index1]]);
                        if (line.p0.y > pos.y + mAroundOffset && line.p1.y > pos.y + mAroundOffset) {
                            continue;
                        }
                        MtVector3 tmp_pos = line.p0 - line.p1;
                        if (tmp_pos.length() < 1.1920929e-07f) {
                            continue;
                        }
                        f32 t = 0.0f;
                        MtCollision::sqrDistance(line, pos, &t);
                        MtVector3 v = line.getPos(t);
                        f32 distance = (pos - v).lengthSq();
                        if (distance < d) {
                            d = distance;
                            node = mpGraph->getNode(ppNode->mIndex);
                            hit = true;
                        }
                        if (distance > mAroundLimitSq) {
                            hit = true;
                        }
                    }
                }
            }
        }
        x++;
        z++;
        if (x * 2 + 1 >= static_cast<s32>(div)) {
            break;
        }
    }
    return node;
}

cAIGraph::Node* cAISvNavPathFinding::getNode(bool useWorldOffset, const MtVector3& pos, f32 low, f32 high, bool f) {
    return getNodeCore(useWorldOffset, pos, f, low, high, 0u, 0u, 0u, 0u);
}

void cAISvNavPathFinding::getNodeToAABB(MtArray& a, const MtAABB& aabb, bool useWorldOffset) {
    a.setAutoDelete(false);
    u32 div = mpTree->getAxisPartition();
    MtAABB region = mpTree->getRegion();
    MtVector3 xz = (region.maxpos - region.minpos) * (1.0f / div);
    u32 n = mpTree->getNest() - 1;
    bool* nodeFlag = static_cast<bool*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(mNumberOfCell, 16u));
    memset(nodeFlag, 0, mNumberOfCell);
    MtAABB lAABB = aabb;
    if (useWorldOffset && mEnableWorldOffset) {
        lAABB -= mWorldOffset;
    }
    f32 MaxX = lAABB.maxpos.x + xz.x;
    f32 MaxZ = lAABB.maxpos.z + xz.z;
    f32 MinX = lAABB.minpos.x;
    while (MaxX > MinX) {
        f32 MinZ = lAABB.minpos.z;
        while (MaxZ > MinZ) {
            MtVector3 p = lAABB.minpos;
            p.x = MinX;
            p.z = MinZ;
            cAITreeBase::Node* pNode = mpTree->getNode(p, n);
            if (pNode != nullptr) {
                for (u32 i = 0; i < pNode->getNumberOfObject(); i++) {
                    navCell* ppNode = static_cast<navCell*>(pNode->getObject(i));
                    if (ppNode == nullptr) {
                        continue;
                    }
                    if (ppNode->mNumberOfIndex < 2) {
                        continue;
                    }
                    if (nodeFlag[ppNode->mIndex]) {
                        continue;
                    }
                    cAIGraph::Node* graphNode = getNodeToIndex(ppNode->mIndex);
                    a.add(graphNode);
                    nodeFlag[ppNode->mIndex] = true;
                }
            }
            MinZ += xz.z;
        }
        MinX += xz.x;
    }
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(nodeFlag);
}

MtTriangle cAISvNavPathFinding::getTriangle(cAIGraph::Node* pNode, bool useWorldOffset) {
    if (useWorldOffset) {
        if (mEnableWorldOffset) {
            return MtTriangle(MtVector3(mpVertex[*mpNavCell[pNode->mID].mpVertexIndex].x + mWorldOffset.x, mpVertex[*mpNavCell[pNode->mID].mpVertexIndex].y + mWorldOffset.y, mpVertex[*mpNavCell[pNode->mID].mpVertexIndex].z + mWorldOffset.z), MtVector3(mpVertex[mpNavCell[pNode->mID].mpVertexIndex[1]].x + mWorldOffset.x, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[1]].y + mWorldOffset.y, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[1]].z + mWorldOffset.z), MtVector3(mpVertex[mpNavCell[pNode->mID].mpVertexIndex[2]].x + mWorldOffset.x, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[2]].y + mWorldOffset.y, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[2]].z + mWorldOffset.z));
        }
    }
    return MtTriangle(MtVector3(mpVertex[*mpNavCell[pNode->mID].mpVertexIndex].x, mpVertex[*mpNavCell[pNode->mID].mpVertexIndex].y, mpVertex[*mpNavCell[pNode->mID].mpVertexIndex].z), MtVector3(mpVertex[mpNavCell[pNode->mID].mpVertexIndex[1]].x, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[1]].y, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[1]].z), MtVector3(mpVertex[mpNavCell[pNode->mID].mpVertexIndex[2]].x, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[2]].y, mpVertex[mpNavCell[pNode->mID].mpVertexIndex[2]].z));
}

bool cAISvNavPathFinding::intersectNode(cAIGraph::Node* pNode, const MtSphere& s, bool useWorldOffset) {
    const navCell* t1 = &mpNavCell[pNode->mID];
    MtVector3 t2 = mpVertex[t1->mpVertexIndex[0]];
    MtVector3 t3 = mpVertex[t1->mpVertexIndex[1]];
    MtVector3 t4 = mpVertex[t1->mpVertexIndex[2]];
    if (useWorldOffset && mEnableWorldOffset) {
        t2 = t2 + mWorldOffset;
        t3 = t3 + mWorldOffset;
        t4 = t4 + mWorldOffset;
    }
    MtTriangle tri(t2, t3, t4);
    return MtCollision::intersect(tri, s);
}

bool cAISvNavPathFinding::intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, bool useWorldOffset) {
    const navCell* t1 = &mpNavCell[pNode->mID];
    MtVector3 t2 = mpVertex[t1->mpVertexIndex[0]];
    MtVector3 t3 = mpVertex[t1->mpVertexIndex[1]];
    MtVector3 t4 = mpVertex[t1->mpVertexIndex[2]];
        if (useWorldOffset && mEnableWorldOffset) {
            t2 = t2 + mWorldOffset;
            t3 = t3 + mWorldOffset;
            t4 = t4 + mWorldOffset;
        }
    MtTriangle tri(t2, t3, t4);
    return MtCollision::intersect(tri, c);
}

bool cAISvNavPathFinding::intersectNode(cAIGraph::Node* pNode, const MtAABB& a, bool useWorldOffset) {
    const navCell* t1 = &mpNavCell[pNode->mID];
    MtVector3 t2 = mpVertex[t1->mpVertexIndex[0]];
    MtVector3 t3 = mpVertex[t1->mpVertexIndex[1]];
    MtVector3 t4 = mpVertex[t1->mpVertexIndex[2]];
    if (useWorldOffset && mEnableWorldOffset) {
        t2 = t2 + mWorldOffset;
        t3 = t3 + mWorldOffset;
        t4 = t4 + mWorldOffset;
    }
    MtTriangle tri(t2, t3, t4);
    return MtCollision::intersect(tri, a);
}

bool cAISvNavPathFinding::intersectNode(cAIGraph::Node* pNode, const MtOBB& o, bool useWorldOffset) {
    const navCell* t1 = &mpNavCell[pNode->mID];
    MtVector3 t2 = mpVertex[t1->mpVertexIndex[0]];
    MtVector3 t3 = mpVertex[t1->mpVertexIndex[1]];
    MtVector3 t4 = mpVertex[t1->mpVertexIndex[2]];
        if (useWorldOffset && mEnableWorldOffset) {
            t2 = t2 + mWorldOffset;
            t3 = t3 + mWorldOffset;
            t4 = t4 + mWorldOffset;
        }
    MtTriangle tri(t2, t3, t4);
    return MtCollision::intersect(tri, o);
}

bool cAISvNavPathFinding::AreaFunc(MtObject* adr1, u32& num, u32& index, f32& cost, u32& param, bool f) {
    NavArea* area1 = static_cast<NavArea*>(adr1);
    if (f) {
        if (area1->mNumberOfLink > num) {
            index = area1->mpLink[num].mNodeIndex;
            cost = area1->mpLink[num].mCost;
            param = 0;
            num++;
            return true;
        }
    } else {
        if (area1->mNumberOfChild > num) {
            index = area1->mpChild[num].mNodeIndex;
            cost = area1->mpChild[num].mCost;
            param = 0;
            num++;
            return true;
        }
    }
    return false;
}

MtObject* cAISvWayPathFinding::MyDTI::newInstance() const {
    return new (16u) cAISvWayPathFinding;
}

void cAISvWayPathFinding::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(cAISvWayPathFinding::DTI)->memFree(p_addr);
}

cAISvWayPathFinding::~cAISvWayPathFinding() {
}

void cAISvWayPathFinding::reset() {
}

void cAISvWayPathFinding::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGraph", reinterpret_cast<MtObject* *>(&mpGraph), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableWorldOffset", &mEnableWorldOffset, 0u, 0u);
}

MtUI* cAISvWayPathFinding::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

__attribute__((weak)) void cAISvWayPathFinding::setWayPoint(rAIWayPoint* _pWayPoint) {
    DDON_STUB("cAISvWayPathFinding::setWayPoint")
    /* stub */
}

void cAISvWayPathFinding::setTree(cAIQuadTree* pTree) {
    if (mpTree) {
        delete mpTree;
    }
    mpTree = new (16u) cAIQuadTree;
    mpTree->createNode(pTree->getRegion(), pTree->getNest(), pTree->mNumberOfNode, true);
    for (u32 i = 0; i < pTree->mNumberOfNode; i++) {
        cAITreeBase::Node* pNode = &mpTree->mpNode[i];
        cAITreeBase::Node* ppNode = &pTree->mpNode[i];
        u32 num = ppNode->mNumberOfObject;
        if (num) {
            pNode->mNumberOfObject = num;
            pNode->mpObjectList = new cAITreeBase::Node::ObjectList[num];
        }
        for (u32 j = 0; j < num; j++) {
            u32 param = ppNode->mpObjectList[j].mParam;
            rAIWayPoint::Node* n = static_cast<rAIWayPoint::Node*>(ppNode->mpObjectList[j].mpObj);
            if (j < pNode->mNumberOfObject) {
                pNode->mpObjectList[j].mpObj = &mpNode[n->mID];
                pNode->mpObjectList[j].mParam = param;
            }
        }
    }
}

void cAISvWayPathFinding::removeWayPoint() {
    if (mpTree != nullptr) {
        delete mpTree;
        mpTree = nullptr;
    }
    if (mpGraph != nullptr) {
        delete mpGraph;
        mpGraph = nullptr;
    }
    delete[] mpNode;
    if (mpLink != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLink);
    }
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpAttribute);
    }
    if (mpExpData != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpExpData);
    }
    if (mpLinkAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLinkAttribute);
    }
    mpNode = nullptr;
    mpLink = nullptr;
    mpAttribute = nullptr;
    mpLinkAttribute = nullptr;
    mpExpData = nullptr;
    mPointEnable = false;
}

void cAISvWayPathFinding::getNodeToAABB(MtArray& a, const MtAABB& aabb, bool useWorldOffset) {
    a.setAutoDelete(false);
    u32 div = mpTree->getAxisPartition();
    MtAABB region = mpTree->getRegion();
    MtVector3 xz = (region.maxpos - region.minpos) * (1.0f / div);
    u32 n = mpTree->getNest() - 1;
    bool* nodeFlag = static_cast<bool*>(MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memAlloc(getNumberOfNode(), 16u));
    memset(nodeFlag, 0, getNumberOfNode());
    MtAABB lAABB = aabb;
    if (useWorldOffset && mEnableWorldOffset) {
        lAABB -= mWorldOffset;
    }
    f32 MaxX = lAABB.maxpos.x + xz.x;
    f32 MaxZ = lAABB.maxpos.z + xz.z;
    f32 MinX = lAABB.minpos.x;
    while (MaxX > MinX) {
        f32 MinZ = lAABB.minpos.z;
        while (MaxZ > MinZ) {
            MtVector3 p = lAABB.minpos;
            p.x = MinX;
            p.z = MinZ;
            cAITreeBase::Node* pNode = mpTree->getNode(p, n);
            if (pNode != nullptr) {
                for (u32 i = 0; i < pNode->getNumberOfObject(); i++) {
                    cAISvPathFinding::Node* ppNode = static_cast<cAISvPathFinding::Node*>(pNode->getObject(i));
                    if (ppNode == nullptr) {
                        continue;
                    }
                    if (nodeFlag[ppNode->mNodeIndex]) {
                        continue;
                    }
                    cAIGraph::Node* graphNode = getNodeToIndex(ppNode->mNodeIndex);
                    a.add(graphNode);
                    nodeFlag[ppNode->mNodeIndex] = true;
                }
            }
            MinZ += xz.z;
        }
        MinX += xz.x;
    }
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(nodeFlag);
}

__attribute__((weak)) cAIGraph::Node* cAISvWayPathFinding::getNodeCore(bool useWorldOffset, const MtVector3& pos, bool f, f32 low, f32 high, u32 attr, u32 index, u32 boolean, u32 exception) {
    DDON_STUB("cAISvWayPathFinding::getNodeCore")
    return nullptr;
}

bool cAISvWayPathFinding::intersectNode(cAIGraph::Node* pNode, const MtSphere& s, bool useWorldOffset) {
    return MtCollision::intersect(s, getNodePos(pNode, useWorldOffset));
}

bool cAISvWayPathFinding::intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, bool useWorldOffset) {
    return MtCollision::intersect(c, getNodePos(pNode, useWorldOffset));
}

bool cAISvWayPathFinding::intersectNode(cAIGraph::Node* pNode, const MtAABB& a, bool useWorldOffset) {
    return MtCollision::intersect(getNodePos(pNode, useWorldOffset), a);
}

bool cAISvWayPathFinding::intersectNode(cAIGraph::Node* pNode, const MtOBB& o, bool useWorldOffset) {
    return MtCollision::intersect(o, getNodePos(pNode, useWorldOffset));
}

MtObject* cAISvWayPointGraph::LowNode::MyDTI::newInstance() const {
    return new (16u) cAISvWayPointGraph::LowNode;
}

cAISvWayPointGraph::LowNode::~LowNode() {
    if (mpLink != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLink);
    }
}

MtObject* cAISvWayPointGraph::MyDTI::newInstance() const {
    return new (16u) cAISvWayPointGraph;
}

cAISvWayPointGraph::~cAISvWayPointGraph() {
    if (mpLow != nullptr) {
        delete[] mpLow;
    }
    if (mpIndexTable != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpIndexTable);
    }
    if (mpLowAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLowAttribute);
    }
    if (mpLowLinkAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpLowLinkAttribute);
    }
}

void cAISvWayPointGraph::reset() {
}

void cAISvWayPointGraph::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGraph", reinterpret_cast<MtObject* *>(&mpGraph), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableWorldOffset", &mEnableWorldOffset, 0u, 0u);
}

MtUI* cAISvWayPointGraph::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

cAIGraph::Node* cAISvWayPointGraph::getHighGraph(const MtVector3& pos, bool useWorldOffset) {
    return getNodeCore(useWorldOffset, pos, true, 3.4028235e38f, 3.4028235e38f, 0u, 0u, 1u, 0u);
}

cAIGraph::Node* cAISvWayPointGraph::getLowGraph(u32 lIndex, u32 index) {
    if (static_cast<int>(lIndex) > -1) {
        if (mpGraph != nullptr) {
            if ((index + mpIndexTable[static_cast<int>(lIndex)]) < mpGraph->mNumberOfArea) {
                return &mpGraph->mpArea[index + mpIndexTable[static_cast<int>(lIndex)]];
            }
        }
    }
    return nullptr;
}

__attribute__((weak)) cAIGraph::Node* cAISvWayPointGraph::getLowGraph(bool useWorldOffset, cAIGraph::Node* pHigh, const MtVector3& pos, s32* lIndex) {
    DDON_STUB("cAISvWayPointGraph::getLowGraph")
    return nullptr;
}

void cAISvWayPointGraph::getLowNodeArea(u32 index, u32& s, u32& e) {
    s = mpIndexTable[index];
    if ((index + 1u) < mNumberOfGraph) {
        e = mpIndexTable[index + 1u];
    } else {
        if (mpGraph != nullptr) {
            e = mpGraph->mNumberOfArea;
        } else {
            e = 0;
        }
    }
}

__attribute__((weak)) cAIGraph::Node* cAISvWayPointGraph::getNodeCore(bool useWorldOffset, const MtVector3& pos, bool f, f32 low, f32 high, u32 attr, u32 index, u32 boolean, u32 exception) {
    DDON_STUB("cAISvWayPointGraph::getNodeCore")
    return nullptr;
}

__attribute__((weak)) void cAISvWayPointGraph::getNodeToAABB(MtArray& a, const MtAABB& aabb, bool useWorldOffset) {
    DDON_STUB("cAISvWayPointGraph::getNodeToAABB")
    /* stub */
}

bool cAISvWayPointGraph::AreaFunc(MtObject* adr1, u32& num, u32& index, f32& cost, u32& param, bool f) {
    if (f) {
        LowNode* low = static_cast<LowNode*>(adr1);
        if ((num) < low->mNumberOfLink) {
            index = static_cast<u32>(low->mpLink[num].mNodeIndex);
            cost = low->mpLink[num].mCost;
            param = 0;
            num = (num) + 1u;
            return true;
        }
    }
    return false;
}

bool cAISvWayPointGraph::intersectNode(cAIGraph::Node* pNode, const MtSphere& s, bool useWorldOffset) {
    return MtCollision::intersect(s, getNodePos(pNode, useWorldOffset));
}

bool cAISvWayPointGraph::intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, bool useWorldOffset) {
    return MtCollision::intersect(c, getNodePos(pNode, useWorldOffset));
}

bool cAISvWayPointGraph::intersectNode(cAIGraph::Node* pNode, const MtAABB& a, bool useWorldOffset) {
    return MtCollision::intersect(getNodePos(pNode, useWorldOffset), a);
}

bool cAISvWayPointGraph::intersectNode(cAIGraph::Node* pNode, const MtOBB& o, bool useWorldOffset) {
    return MtCollision::intersect(o, getNodePos(pNode, useWorldOffset));
}

cAISvPathFinding::Link* cAISvWayPointGraph::getHighToLowLink(cAISvPathFinding::Node* pNode) {
    if (pNode != nullptr) {
        const MtDTI& t0 = pNode->getDTI();
        if (t0.mID == cAISvWayPointGraph::LowNode::DTI.mID) {
            LowNode* pLow = static_cast<LowNode*>(pNode);
            return &mpLink[pLow->mParentLink];
        }
    }
    return nullptr;
}

const MtDTI& cAISvPathFinding::getDTI() const {
    return cAISvPathFinding::DTI;
}

bool cAISvPathFinding::AreaFunc(MtObject* adr1, u32& num, u32& index, f32& cost, u32& param, bool f) {
    return true;
}

cAIGraph::Node* cAISvPathFinding::getNodeCore(bool useWorldOffset, const MtVector3& pos, bool f, f32 low, f32 high, u32 attr, u32 index, u32 boolean, u32 exception) {
    return nullptr;
}

bool cAISvPathFinding::intersectNode(cAIGraph::Node* pNode, const MtSphere& s, bool useWorldOffset) {
    return true;
}

bool cAISvPathFinding::intersectNode(cAIGraph::Node* pNode, const MtCapsule& c, bool useWorldOffset) {
    return true;
}

bool cAISvPathFinding::intersectNode(cAIGraph::Node* pNode, const MtAABB& a, bool useWorldOffset) {
    return true;
}

bool cAISvPathFinding::intersectNode(cAIGraph::Node* pNode, const MtOBB& o, bool useWorldOffset) {
    return true;
}

const MtDTI& cAISvNavPathFinding::getDTI() const {
    return cAISvNavPathFinding::DTI;
}

const MtDTI& cAISvPathFinding::Node::getDTI() const {
    return cAISvPathFinding::Node::DTI;
}

const MtDTI& cAISvNavPathFinding::NavArea::getDTI() const {
    return cAISvNavPathFinding::NavArea::DTI;
}

const MtDTI& cAISvWayPathFinding::getDTI() const {
    return cAISvWayPathFinding::DTI;
}

const MtDTI& cAISvWayPointGraph::LowNode::getDTI() const {
    return cAISvWayPointGraph::LowNode::DTI;
}

const MtDTI& cAISvWayPointGraph::getDTI() const {
    return cAISvWayPointGraph::DTI;
}

const MtDTI& cAISvNavPathFinding::navCell::getDTI() const {
    return cAISvNavPathFinding::navCell::DTI;
}

inline cAISvPathFinding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathFinding::MyDTI cAISvPathFinding::DTI("cAISvPathFinding", &::cAIService::DTI, 160ul, 0u, 1u);

inline cAISvPathFinding::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvPathFinding::Node::MyDTI cAISvPathFinding::Node::DTI("cAISvPathFinding::Node", &::MtObject::DTI, 96ul, 0u, 0u);

inline cAISvNavPathFinding::NavArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvNavPathFinding::NavArea::MyDTI cAISvNavPathFinding::NavArea::DTI("cAISvNavPathFinding::NavArea", &::MtObject::DTI, 48ul, 0u, 0u);

inline cAISvNavPathFinding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvNavPathFinding::MyDTI cAISvNavPathFinding::DTI("cAISvNavPathFinding", &::cAISvPathFinding::DTI, 240ul, 0u, 0u);

inline cAISvNavPathFinding::navCell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvNavPathFinding::navCell::MyDTI cAISvNavPathFinding::navCell::DTI("cAISvNavPathFinding::navCell", &::MtObject::DTI, 32ul, 0u, 0u);

inline cAISvWayPathFinding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvWayPathFinding::MyDTI cAISvWayPathFinding::DTI("cAISvWayPathFinding", &::cAISvPathFinding::DTI, 176ul, 0u, 0u);

inline cAISvWayPointGraph::LowNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvWayPointGraph::LowNode::MyDTI cAISvWayPointGraph::LowNode::DTI("cAISvWayPointGraph::LowNode", &::cAISvPathFinding::Node::DTI, 112ul, 0u, 0u);

inline cAISvWayPointGraph::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvWayPointGraph::MyDTI cAISvWayPointGraph::DTI("cAISvWayPointGraph", &::cAISvPathFinding::DTI, 224ul, 0u, 0u);

inline void cAISvNavPathFinding::NavArea::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvNavPathFinding::NavArea::DTI)->memFree(p_addr);
}

inline void* cAISvNavPathFinding::NavArea::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvNavPathFinding::NavArea::DTI)->memAlloc(sz, align, ::cAISvNavPathFinding::NavArea::DTI.getID());
}

inline void cAISvNavPathFinding::navCell::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvNavPathFinding::navCell::DTI)->memFree(p_addr);
}

inline MtVector3 cAISvPathFinding::getNodePos(cAIGraph::Node* pNode, bool useWorldOffset) {
    if (pNode != nullptr) {
        if (pNode->mpCurrent != nullptr) {
            MtVector3 pos = static_cast<cAISvPathFinding::Node*>(pNode->mpCurrent)->mPos;
            if (useWorldOffset && mEnableWorldOffset) {
                pos += mWorldOffset;
            }
            return pos;
        }
    }
    return MtVector3::Zero;
}

inline void cAISvPathFinding::Node::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvPathFinding::Node::DTI)->memFree(p_addr);
}

inline void* cAISvPathFinding::Node::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvPathFinding::Node::DTI)->memAlloc(sz, align, ::cAISvPathFinding::Node::DTI.::MtDTI::getID());
}

inline cAISvWayPointGraph::LowNode::LowNode() {
    mParentLink = 0;
    mGraphIndex = 0;
}

inline void cAISvWayPointGraph::LowNode::operator delete[](void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void* cAISvWayPointGraph::LowNode::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::cAISvWayPointGraph::LowNode::DTI.::MtDTI::getID());
}

