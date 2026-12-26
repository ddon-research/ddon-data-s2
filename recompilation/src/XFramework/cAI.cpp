// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <xtgmath.h>
#include "cAI.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../MT/MtTime.h"
#include "cAIObject.h"
#include "cAITask.h"

inline cAITreeBase::Node::Node() {
    mpObjectList = nullptr;
    mNumberOfObject = 0;
}

inline void* cAITreeBase::Node::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void cAITreeBase::Node::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(DTI)->memFree(p_addr);
}

inline void cAIQuadTree::deleteTempRegion() {
    if (mpTempRegion) {
        MtMemoryAllocator::getAllocator(cAIQuadTree::DTI)->memFree(mpTempRegion);
        mpTempRegion = nullptr;
    }
}

inline void cAITreeBase::Node::ObjectList::operator delete[](void* padr) {
    MtMemoryAllocator::getAllocator(cAITreeBase::DTI)->memFree(padr);
}

inline void cAITreeBase::Node::removeAll() {
    if (mpObjectList) {
        for (u32 t1 = 0; t1 < mNumberOfObject; ++t1) {
            mpObjectList[t1].mpObj = nullptr;
        }
        delete[] mpObjectList;
        mNumberOfObject = 0;
    }
}
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAIAStar::getDTI() const {
    return cAIAStar::DTI;
}

cAIAStar::cAIAStar() {
    mpResult = nullptr;
    mNumberOfAStar = 0;
    mpHeuristicFunction = nullptr;
    mpHOwner = nullptr;
    mpLinkFunction = nullptr;
    mpLOwner = nullptr;
    mpCostFunction = nullptr;
    mpCOwner = nullptr;
    mpLSOwner = nullptr;
    mpSizeFunction = nullptr;
    mSecurityCost = 200.0f;
    mIndex = 0;
    mpStateFlag = nullptr;
    mpHashTable = nullptr;
}

cAIAStar::~cAIAStar() {
    delete[] mpResult;
    if (mpHashTable != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpHashTable);
        mpHashTable = nullptr;
    }
    if (mpStateFlag != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpStateFlag);
    }
}

void cAIAStar::createProperty(MtPropertyList& s) {
    this->cAITask::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSecurityCost", &mSecurityCost, 0u, 0u);
}

MtUI* cAIAStar::createUI(MtProperty& prop) {
    return this->cAITask::createUI(prop);
}

void cAIAStar::createJobList(cAITaskJobPrimList& list) {
    list.add(new (16u) cAITaskJobPrim(0u, 0u, this, static_cast<cAITaskJobPrim::JOB_FUNC>(&cAIAStar::searchJob)));
}

MtObject* cAIAStar::getResult(u32 index, bool f) {
    if (index < mNumberOfAStar) {
        if (mpResult[index].mpNode != nullptr) {
            if (f) {
                return mpResult[index].mpNode->mpCurrent;
            } else {
                return mpResult[index].mpNode;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cAIAStar::AStarResult* cAIAStar::getResult_Address() {
    return mpResult;
}

__attribute__((weak)) bool cAIAStar::areaInitialize(cAIGraph::Node* startNode, cAIGraph::Node* endNode, cAIGraph::Area* root) {
    DDON_STUB("cAIAStar::areaInitialize")
    return {};
}

__attribute__((weak)) bool cAIAStar::nodeInitialize(cAIGraph::Node* startNode, cAIGraph::Node* endNode, u32 state, bool callback) {
    DDON_STUB("cAIAStar::nodeInitialize")
    return {};
}

__attribute__((weak)) u32 cAIAStar::search() {
    DDON_STUB("cAIAStar::search")
    return {};
}

void cAIAStar::searchJob() {
    u32 state = search();
    if (state != 16) {
        if (state == 2) {
            doneTask();
        }
    } else {
        doneTask();
    }
}

bool cAIAStar::AreaDecision(cAIGraph::Node* startNode, cAIGraph::Node* endNode) {
    cAIGraph::Area* pArea = mpRoot;
    cAIGraph::Area* startArea = nullptr;
    cAIGraph::Area* endArea = nullptr;
    while (pArea != nullptr) {
        bool share = false;
        startArea = nullptr;
        endArea = nullptr;
        for (cAIGraph::Link* pChild = pArea->mpChild; pChild != nullptr; pChild = pChild->mpNext) {
            bool start = false;
            bool end = false;
            if ((mpAOwner->*mpAreaFunction)(startNode->mpCurrent, endNode->mpCurrent, start, end, pChild->mpCurrent->mpCurrent)) {
                pArea = static_cast<cAIGraph::Area*>(pChild->mpCurrent);
                share = true;
                break;
            }
            if (start) {
                startArea = static_cast<cAIGraph::Area*>(pChild->mpCurrent);
            }
            if (end) {
                endArea = static_cast<cAIGraph::Area*>(pChild->mpCurrent);
            }
        }
        if (!share) {
            break;
        }
    }
    if ((startArea == nullptr || endArea == nullptr) && pArea != nullptr) {
        startArea = pArea;
        endArea = pArea;
    }
    mCost = 0.0f;
    mpENode = startArea;
    mpHashTable[endArea->mID].mpAStar = endArea;
    mOpenList.add(&mpHashTable[endArea->mID]);
    mpStateFlag[endArea->mID] = STATE_OPEN;
    return true;
}

MtObject* cAIAStar::MyDTI::newInstance() const {
    return new (16u) cAIAStar;
}

cAIAStar::AStarResult::~AStarResult() {
}

cAIAStar::OpenList::~OpenList() {
    if (mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memFree(static_cast<void*>(mpArray));
    }
    mBufsiz = 0;
    mLength = 0;
    mpArray = nullptr;
}

const MtDTI& cAIGraph::getDTI() const {
    return cAIGraph::DTI;
}

void* cAIGraph::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memAlloc(sz, align, cAIGraph::DTI.mID);
}

cAIGraph::cAIGraph() {
    mDeleteNode = false;
    mDeleteArea = false;
    mNumberOfArea = 0;
    mNumberOfAreaChild = 0;
    mNumberOfAreaLink = 0;
    mAddID = 0;
    mNumberOfNode = 0;
    mNumberOfLink = 0;
    mpNode = nullptr;
    mpAreaLink = nullptr;
    mpAreaChild = nullptr;
    mpArea = nullptr;
    mpLink = nullptr;
}

__attribute__((noinline)) cAIGraph::~cAIGraph() {
    DDON_STUB("cAIGraph::~cAIGraph")
    /* stub */
}

void cAIGraph::createProperty(MtPropertyList& s) {
    this->cAITask::createProperty(s);
}

__attribute__((weak)) void cAIGraph::createGraph(cAIGraph::NODE_LINK_FUNC func, MtObject* obj) {
    DDON_STUB("cAIGraph::createGraph")
    /* stub */
}

__attribute__((weak)) void cAIGraph::createGraph(cAIGraph::NODE_LINK_FUNC func, cAIGraph::NODE_AREA_FUNC afunc, MtObject* obj, MtObject* aobj) {
    DDON_STUB("cAIGraph::createGraph")
    /* stub */
}

void cAIGraph::setSize(u32 num) {
    delete[] mpNode;
    if (num != 0) {
        mpNode = new (16u) Node[num];
    }
    mNumberOfNode = num;
}

void cAIGraph::setData(MtObject* obj, u32 index) {
    // Approximate from the ELF
    if (mDeleteNode) {
        if (mpNode[index].mpCurrent != nullptr) {
            delete mpNode[index].mpCurrent;
            Node* t0 = mpNode;
            t0[index].mpCurrent = obj;
            t0[index].mID = static_cast<unsigned short>(index);
            t0[index].mpParent = this;
        } else {
            Node* t0 = mpNode;
            t0[index].mpCurrent = obj;
            t0[index].mID = static_cast<unsigned short>(index);
            t0[index].mpParent = this;
        }
    } else {
        Node* t0 = mpNode;
        t0[index].mpCurrent = obj;
        t0[index].mID = static_cast<unsigned short>(index);
        t0[index].mpParent = this;
    }
}

void cAIGraph::setLinkSize(u32 num) {
    if (mpLink != nullptr) {
        delete[] mpLink;
    }
    if (num != 0) {
        mpLink = new Link[num];
    }
    mNumberOfLink = num;
}

void cAIGraph::setAreaSize(u32 num) {
    delete[] mpArea;
    if (num != 0) {
        mpArea = new (16u) Area[num];
    }
    mNumberOfArea = num;
}

void cAIGraph::setAreaData(MtObject* obj, u32 index) {
    // Approximate from the ELF
    if (mDeleteArea) {
        if (mpArea[index].mpCurrent != nullptr) {
            delete mpArea[index].mpCurrent;
            Area* t0 = mpArea;
            t0[index].mpCurrent = obj;
            t0[index].mID = static_cast<unsigned short>(index);
            t0[index].mpParent = this;
        } else {
            Area* t0 = mpArea;
            t0[index].mpCurrent = obj;
            t0[index].mID = static_cast<unsigned short>(index);
            t0[index].mpParent = this;
        }
    } else {
        Area* t0 = mpArea;
        t0[index].mpCurrent = obj;
        t0[index].mID = static_cast<unsigned short>(index);
        t0[index].mpParent = this;
    }
}

void cAIGraph::setAreaChildSize(u32 size) {
    if (mpAreaChild != nullptr) {
        delete[] mpAreaChild;
    }
    if (size != 0) {
        mpAreaChild = new Link[size];
    }
    mNumberOfAreaChild = size;
}

void cAIGraph::setAreaLinkSize(u32 size) {
    cAIGraph::Link* t0 = mpAreaLink;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memFree(t0);
    }
    if (size != 0) {
        const size_t t4 = static_cast<size_t>(size) * sizeof(cAIGraph::Link);
        cAIGraph::Link* t1 = static_cast<cAIGraph::Link*>(MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memAlloc(t4, 16));
        cAIGraph::Link* t2 = t1 + size;
        cAIGraph::Link* t3 = t1;
        do {
            t3->mpCurrent = nullptr;
            t3->mCost = 0.0f;
            t3->mpNext = nullptr;
            t3->mData = 0;
            t3->mEnable = true;
            t3->mReferenceCounter = 0;
            t3++;
        } while (t3 != t2);
        mpAreaLink = t1;
    }
    mNumberOfAreaLink = static_cast<u16>(size);
}

void cAIGraph::insert(cAIGraph::Node* pNode, cAIGraph::Link* addLink) {
    Link* v0_0;
    if (pNode->mpLink == nullptr) {
        pNode->mpLink = addLink;
        pNode->mNumberOfLink = static_cast<unsigned char>(pNode->mNumberOfLink + 1);
        return;
    } else {
        v0_0 = pNode->mpLink;
    }
    for (;;) {
        if (v0_0->mpNext != nullptr) {
            v0_0 = v0_0->mpNext;
        } else {
            break;
        }
    }
    v0_0->mpNext = addLink;
    pNode->mNumberOfLink = static_cast<unsigned char>(pNode->mNumberOfLink + 1);
}

void cAIGraph::remove(cAIGraph::Node* pNode, cAIGraph::Link* removeLink) {
    if (removeLink != pNode->mpLink) {
        Link* v0_1 = pNode->mpLink;
        for (;;) {
            if (v0_1 == nullptr) {
                return;
            } else {
                if (removeLink != v0_1->mpNext) {
                    v0_1 = v0_1->mpNext;
                } else {
                    break;
                }
            }
        }
        v0_1->mpNext = removeLink->mpNext;
    } else {
        pNode->mpLink = removeLink->mpNext;
    }
    removeLink->mpNext = nullptr;
    pNode->mNumberOfLink = static_cast<unsigned char>(pNode->mNumberOfLink + 255);
}

MtObject* cAIGraph::MyDTI::newInstance() const {
    return new (16u) cAIGraph;
}

const MtDTI& cAIGraph::Node::getDTI() const {
    return cAIGraph::Node::DTI;
}

cAIGraph::Node::~Node() {
    if (!mAutoDeleteLink) {
        return;
    }
    if (mpLink == nullptr) {
        return;
    }
    Link* e = mpLink;
    do {
        mpLink = e->mpNext;
        e->mpNext = nullptr;
        e->mpCurrent = nullptr;
        MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memFree(static_cast<void*>(e));
        e = mpLink;
    } while (e != nullptr);
}

void cAIGraph::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfLink", &mNumberOfLink, 1u, 0u);
}

MtObject* cAIGraph::Node::MyDTI::newInstance() const {
    return new (16u) cAIGraph::Node;
}

const MtDTI& cAIGraph::Area::getDTI() const {
    return cAIGraph::Area::DTI;
}

cAIGraph::Area::~Area() {
    if (mAutoDeleteChild) {
        Link* t1 = mpChild;
        if (t1 != nullptr) {
            MtMemoryAllocator::getAllocator(cAIGraph::DTI)->memFree(t1);
        }
    }
}

MtObject* cAIGraph::Area::MyDTI::newInstance() const {
    return new (16) cAIGraph::Area;
}

const MtDTI& cAIPacket::getDTI() const {
    return cAIPacket::DTI;
}

void cAIPacket::createProperty(MtPropertyList& s) {
    s << MtProperty(this, "mName", &mName, 0, 0);
    s << mProp;
    s << MtProperty(this, "mpNextPacket", reinterpret_cast<MtObject**>(&mpNextPacket), MtProperty::ATTR_NOSERIALIZE, 0);
    s << MtProperty(this, "mpPrevPacket", reinterpret_cast<MtObject**>(&mpPrevPacket), MtProperty::ATTR_NOSERIALIZE, 0);
}

MtObject* cAIPacket::MyDTI::newInstance() const {
    return new (16u) cAIPacket;
}

const MtDTI& cAIPacketList::getDTI() const {
    return cAIPacketList::DTI;
}

void cAIPacketList::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfPacket", &mNumberOfPacket, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpList", reinterpret_cast<MtObject* *>(&mpList[0]), 32u, 32u);
}

MtObject* cAIPacketList::MyDTI::newInstance() const {
    return new (16u) cAIPacketList;
}

const MtDTI& cAIPacketQueue::getDTI() const {
    return cAIPacketQueue::DTI;
}

cAIPacketQueue::~cAIPacketQueue() {
    if (mpTop != nullptr) {
        for (cAIPacket* v0_5 = mpTop;;) {
            cAIPacket* v1_3 = v0_5->mpNextPacket;
            if (mAutoDelete) {
                delete v0_5;
            } else {
                v0_5->mpPrevPacket = nullptr;
                v0_5->mpNextPacket = nullptr;
            }
            if (v1_3 != nullptr) {
                v0_5 = v1_3;
            } else {
                break;
            }
        }
    }
    mpBottom = nullptr;
    mpTop = nullptr;
}

MtObject* cAIPacketQueue::MyDTI::newInstance() const {
    return new (16u) cAIPacketQueue;
}

const MtDTI& cAIQuadTree::getDTI() const {
    return cAIQuadTree::DTI;
}

void* cAIQuadTree::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAIQuadTree::DTI)->memAlloc(sz, align, cAIQuadTree::DTI.mID);
}

cAIQuadTree::cAIQuadTree() {
    mNest = 0;
    mNumberOfNode = 0;
    mAxisPartition = 0;
    mpNode = nullptr;
    mDelete = true;
    mPos.x = MtVector3::Zero.x;
    mPos.y = MtVector3::Zero.y;
    mPos.z = MtVector3::Zero.z;
    mPos.pad_ = 0.0f;
    mXZ.x = MtVector3::Zero.x;
    mXZ.y = MtVector3::Zero.y;
    mXZ.z = MtVector3::Zero.z;
    mXZ.pad_ = 0.0f;
    mMultiple = false;
    mpTempRegion = nullptr;
}

cAIQuadTree::~cAIQuadTree() {
    deleteTempRegion();
}

__attribute__((weak)) void cAIQuadTree::createNode(const MtAABB& aabb, u32 nest, bool multiple) {
    DDON_STUB("cAIQuadTree::createNode")
    /* stub */
}

void cAIQuadTree::createNode(const MtAABB& aabb, u32 nest, u32 num, bool multiple) {
    mpNode = new (16) Node[num];
    mNumberOfNode = num;
    mNest = static_cast<u8>(nest);
    mAxisPartition = 1;
    for (u32 i = 0; i < nest - 1; ++i) {
        mAxisPartition *= 2;
    }
    mPos = aabb.minpos;
    mXZ = aabb.maxpos - aabb.minpos;
    mMultiple = multiple;
}

cAITreeBase::Node* cAIQuadTree::getNode(const MtVector3& pos, u32 nest) {
    if (mNest <= nest) {
        return nullptr;
    }
    u32 m = convertMortonToPos2D(pos);
    u32 add = 1;
    for (u32 i = 0; i < nest; i++) {
        add *= 4;
    }
    add = (add - 1) / 3;
    m >>= (mNest - 1 - nest) * 2;
    m += add;
    if (mNumberOfNode <= m) {
        return nullptr;
    }
    return &mpNode[m];
}

MtAABB cAIQuadTree::getRegion() {
    MtAABB aabb;
    aabb.minpos = mPos;
    aabb.maxpos = mPos + mXZ;
    return aabb;
}

MtObject* cAIQuadTree::MyDTI::newInstance() const {
    return new (16u) cAIQuadTree;
}

const MtDTI& cAITreeBase::getDTI() const {
    return cAITreeBase::DTI;
}

cAITreeBase::~cAITreeBase() {
    if (mpNode) delete[] mpNode;
}

MtObject* cAITreeBase::MyDTI::newInstance() const {
    return new (16u) cAITreeBase;
}

const MtDTI& cAITreeBase::Node::getDTI() const {
    return cAITreeBase::Node::DTI;
}

cAITreeBase::Node::~Node() {
    removeAll();
}

MtObject* cAITreeBase::Node::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cAITreeBase::Node::DTI)->memAlloc(sizeof(cAITreeBase::Node), 16u, cAITreeBase::Node::DTI.getID())) cAITreeBase::Node;
}

inline cAIPacket::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPacket::MyDTI cAIPacket::DTI("cAIPacket", &::cAIObject::DTI, 144ul, 0u, 0u);

inline cAIPacketList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPacketList::MyDTI cAIPacketList::DTI("cAIPacketList", &::cAIObject::DTI, 272ul, 0u, 0u);

inline cAIPacketQueue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIPacketQueue::MyDTI cAIPacketQueue::DTI("cAIPacketQueue", &::cAIObject::DTI, 32ul, 0u, 0u);

inline cAIGraph::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIGraph::MyDTI cAIGraph::DTI("cAIGraph", &::cAITask::DTI, 208ul, 0u, 0u);

inline cAIGraph::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIGraph::Node::MyDTI cAIGraph::Node::DTI("cAIGraph::Node", &::MtObject::DTI, 40ul, 0u, 0u);

inline cAIGraph::Area::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIGraph::Area::MyDTI cAIGraph::Area::DTI("cAIGraph::Area", &::cAIGraph::Node::DTI, 56ul, 0u, 0u);

inline cAIAStar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIAStar::MyDTI cAIAStar::DTI("cAIAStar", &::cAIGraph::DTI, 464ul, 0u, 0u);

inline cAITreeBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITreeBase::MyDTI cAITreeBase::DTI("cAITreeBase", &::cAITask::DTI, 160ul, 0u, 0u);

inline cAITreeBase::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITreeBase::Node::MyDTI cAITreeBase::Node::DTI("cAITreeBase::Node", &::MtObject::DTI, 24ul, 0u, 0u);

inline cAIQuadTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIQuadTree::MyDTI cAIQuadTree::DTI("cAIQuadTree", &::cAITreeBase::DTI, 208ul, 0u, 0u);

inline cAIGraph::Area::Area() {
    mpChild = nullptr;
    mNumberOfChild = 0;
    mAutoDeleteChild = false;
}

inline void cAIGraph::Area::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAIGraph::Area::DTI)->memFree(p_addr);
}

inline void* cAIGraph::Area::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAIGraph::Area::DTI)->memAlloc(sz, align, ::cAIGraph::Area::DTI.::MtDTI::getID());
}

inline void* cAIGraph::Area::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAIGraph::Area::DTI)->memAlloc(sz, align, ::cAIGraph::Area::DTI.getID());
}

inline void cAIGraph::Node::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAIGraph::Node::DTI)->memFree(p_addr);
}

inline void* cAIGraph::Node::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAIGraph::Node::DTI)->memAlloc(sz, align, ::cAIGraph::Node::DTI.getID());
}

inline u32 cAIQuadTree::convertMortonToPos2D(const MtVector3& pos) {
    f32 x = pos.x - mPos.x;
    f32 z = pos.z - mPos.z;
    f32 rate = 1.0f / mAxisPartition;
    f32 w = rate * mXZ.x;
    f32 h = rate * mXZ.z;
    x = x < mXZ.x ? x : mXZ.x;
    z = z < mXZ.z ? z : mXZ.z;
    x = x > 0.0f ? x : 0.0f;
    z = z > 0.0f ? z : 0.0f;
    u32 px = (u32)(x / w);
    u32 pz = (u32)(z / h);
    if (px >= mAxisPartition) {
        px--;
    }
    if (pz >= mAxisPartition) {
        pz--;
    }
    px = (px | (px << 8)) & 0x00ff00ff;
    px = (px | (px << 4)) & 0x0f0f0f0f;
    px = (px | (px << 2)) & 0x33333333;
    px = (px | (px << 1)) & 0x55555555;
    pz = (pz | (pz << 8)) & 0x00ff00ff;
    pz = (pz | (pz << 4)) & 0x0f0f0f0f;
    pz = (pz | (pz << 2)) & 0x33333333;
    pz = (pz | (pz << 1)) & 0x55555555;
    return px | (pz << 1);
}

