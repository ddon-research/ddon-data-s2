// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rAIWayPointGraph.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cAI.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rAIWayPointGraph::Node::MyDTI::newInstance() const {
    return new (16u) rAIWayPointGraph::Node;
}

rAIWayPointGraph::Node::~Node() {
    if (mpAttribute != nullptr) {
        getAllocator()->memFree(mpAttribute);
    }
    delete[] mpLink;
    delete[] mpLink_Legacy;
    delete mpGeometry;
}

rAIWayPointGraph::Link::~Link() {
    if (mpAttribute == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rAIWayPointGraph::Link::DTI)->memFree(static_cast<void*>(mpAttribute));
}

MtUI* rAIWayPointGraph::Node::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rAIWayPointGraph::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCost", &mCost, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfAttribute", &mNumberOfAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfLink", &mNumberOfLink, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mpAttribute", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setAttribute), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getNumberOfAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setNumberOfAttribute));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "mpLink", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getLinkSerialize_Legacy), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setLinkSerialize_Legacy), 162u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getNumberOfLink_Legacy), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setNumberOfLink_Legacy));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpLinkPtr", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getLinkSerialize), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setLinkSerialize), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getNumberOfLink), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setNumberOfLink));
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpGeometry", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::getGeometry), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Node::setGeometry), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b946c0 __attribute__((used)) = &rAIWayPointGraph::Node::getAttribute;

static auto ddon_emit_0x01b946e0 __attribute__((used)) = &rAIWayPointGraph::Node::setAttribute;

static auto ddon_emit_0x01b946f0 __attribute__((used)) = &rAIWayPointGraph::Node::getNumberOfAttribute;

void rAIWayPointGraph::Node::setNumberOfAttribute(u32 num) {
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPointGraph::Node::DTI)->memFree(static_cast<void*>(mpAttribute));
        mpAttribute = nullptr;
    }
    if (num != 0) {
        mpAttribute = static_cast<u32*>(MtMemoryAllocator::getAllocator(rAIWayPointGraph::Node::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u));
    }
    mNumberOfAttribute = num;
}

rAIWayPointGraph::Link* rAIWayPointGraph::Node::getLinkSerialize_Legacy(u32 index) {
    if (index < mNumberOfLink_Legacy) {
        return &mpLink_Legacy[index];
    } else {
        return nullptr;
    }
}

void rAIWayPointGraph::Node::setLinkSerialize_Legacy(rAIWayPointGraph::Link* pLink, u32 index) {
    if (index < mNumberOfLink_Legacy) {
        mpLink_Legacy[index] = *pLink;
    }
}

static auto ddon_emit_0x01b947d0 __attribute__((used)) = &rAIWayPointGraph::Node::getNumberOfLink_Legacy;

void rAIWayPointGraph::Node::setNumberOfLink_Legacy(u32 num) {
    if (mpLink_Legacy != nullptr) {
        delete[] mpLink_Legacy;
        mpLink_Legacy = nullptr;
    }
    if (num != 0) {
        mpLink_Legacy = new (16u) rAIWayPointGraph::Link[num];
    }
    mNumberOfLink_Legacy = num;
}

rAIWayPointGraph::Link* rAIWayPointGraph::Node::getLinkSerialize(u32 index) {
    if (index < mNumberOfLink) {
        return &mpLink[index];
    } else {
        return nullptr;
    }
}

void rAIWayPointGraph::Node::setLinkSerialize(rAIWayPointGraph::Link* pLink, u32 index) {
    if (index < mNumberOfLink) {
        mpLink[index] = *pLink;
    }
}

static auto ddon_emit_0x01b94980 __attribute__((used)) = &rAIWayPointGraph::Node::getNumberOfLink;

void rAIWayPointGraph::Node::setNumberOfLink(u32 num) {
    if (mpLink != nullptr) {
        delete[] mpLink;
        mpLink = nullptr;
    }
    if (num != 0) {
        mpLink = new (16u) rAIWayPointGraph::Link[num];
    }
    mNumberOfLink = num;
}

static auto ddon_emit_0x01b94ad0 __attribute__((used)) = &rAIWayPointGraph::Node::getGeometry;

void rAIWayPointGraph::Node::setGeometry(MtGeometry* pGeom) {
    if (mpGeometry != nullptr) {
        delete mpGeometry;
    }
    mpGeometry = pGeom;
}

MtObject* rAIWayPointGraph::Link::MyDTI::newInstance() const {
    return new (16u) rAIWayPointGraph::Link;
}

MtUI* rAIWayPointGraph::Link::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rAIWayPointGraph::Link::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mIndex", &mIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAttribute", &mAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSubIndex", &mSubIndex, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfAttribute", &mNumberOfAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mpAttribute", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Link::getAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Link::setAttribute), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Link::getNumberOfAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::Link::setNumberOfAttribute));
    s << MtProperty(static_cast<MtObject*>(this), "mSize", &mSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
}

static auto ddon_emit_0x01b94b20 __attribute__((used)) = &rAIWayPointGraph::Link::getAttribute;

static auto ddon_emit_0x01b94b40 __attribute__((used)) = &rAIWayPointGraph::Link::setAttribute;

static auto ddon_emit_0x01b94b60 __attribute__((used)) = &rAIWayPointGraph::Link::getNumberOfAttribute;

void rAIWayPointGraph::Link::setNumberOfAttribute(u32 size) {
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPointGraph::Node::DTI)->memFree(mpAttribute);
        mpAttribute = nullptr;
    }
    if (size != 0) {
        mpAttribute = static_cast<u32*>(MtMemoryAllocator::getAllocator(rAIWayPointGraph::Node::DTI)->memAlloc(sizeof(u32) * size, 16u));
        memset(mpAttribute, 0, sizeof(u32) * size);
    }
    mNumberOfAttribute = size;
}

MtObject* rAIWayPointGraph::NodeGraph::MyDTI::newInstance() const {
    return new (16u) rAIWayPointGraph::NodeGraph;
}

rAIWayPointGraph::NodeGraph::~NodeGraph() {
    if (mpNode != nullptr) {
        delete[] mpNode;
    }
    if (mpNode_Legacy != nullptr) {
        delete[] mpNode_Legacy;
    }
    if (mpLowNode != nullptr) {
        for (u32 i = 0; i < mNumberOfLowNode; i++) {
            if (mpLowNode[i] != nullptr) {
                delete mpLowNode[i];
            }
        }
        getAllocator()->memFree(mpLowNode);
    }
}

MtUI* rAIWayPointGraph::NodeGraph::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rAIWayPointGraph::NodeGraph::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfNode", &mNumberOfNode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "Node", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::getNode_Legacy), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::setNode_Legacy), 162u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::getNumberOfNode_Legacy), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::setNumberOfNode_Legacy));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "NodePtr", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::getNode), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::setNode), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::getNumberOfNode), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::setNumberOfNode));
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfLowNode", &mNumberOfLowNode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "LowNode", reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::getLowNode), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::setLowNode), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::getNumberOfLowNode), reinterpret_cast<MT_MFUNC>(&::rAIWayPointGraph::NodeGraph::setNumberOfLowNode));
}

rAIWayPointGraph::Node* rAIWayPointGraph::NodeGraph::getNode_Legacy(u32 index) {
    if (index < mNumberOfNode_Legacy) {
        return &mpNode_Legacy[index];
    } else {
        return nullptr;
    }
}

void rAIWayPointGraph::NodeGraph::setNode_Legacy(rAIWayPointGraph::Node* pNode, u32 index) {
    if (index < mNumberOfNode_Legacy) {
        mpNode_Legacy[index] = *pNode;
    }
}

static auto ddon_emit_0x01b94c10 __attribute__((used)) = &rAIWayPointGraph::NodeGraph::getNumberOfNode_Legacy;

void rAIWayPointGraph::NodeGraph::setNumberOfNode_Legacy(u32 num) {
    if (mpNode_Legacy != nullptr) {
        delete[] mpNode_Legacy;
        mpNode_Legacy = nullptr;
    }
    if (num != 0) {
        mpNode_Legacy = new (16u) rAIWayPointGraph::Node[num];
    }
    mNumberOfNode_Legacy = num;
}

rAIWayPointGraph::Node* rAIWayPointGraph::NodeGraph::getNode(u32 index) {
    if (index < mNumberOfNode) {
        return &mpNode[index];
    } else {
        return nullptr;
    }
}

void rAIWayPointGraph::NodeGraph::setNode(rAIWayPointGraph::Node* pNode, u32 index) {
    if (index < mNumberOfNode) {
        mpNode[index] = *pNode;
    }
}

static auto ddon_emit_0x01b94c20 __attribute__((used)) = &rAIWayPointGraph::NodeGraph::getNumberOfNode;

void rAIWayPointGraph::NodeGraph::setNumberOfNode(u32 num) {
    if (mpNode != nullptr) {
        delete[] mpNode;
        mpNode = nullptr;
    }
    if (num != 0) {
        mpNode = new (16u) rAIWayPointGraph::Node[num];
    }
    mNumberOfNode = num;
}

static auto ddon_emit_0x01b94c30 __attribute__((used)) = &rAIWayPointGraph::NodeGraph::getLowNode;

static auto ddon_emit_0x01b94c50 __attribute__((used)) = &rAIWayPointGraph::NodeGraph::setLowNode;

static auto ddon_emit_0x01b94c70 __attribute__((used)) = &rAIWayPointGraph::NodeGraph::getNumberOfLowNode;

void rAIWayPointGraph::NodeGraph::setNumberOfLowNode(u32 num) {
    if (mpLowNode != nullptr) {
        for (u32 i = 0; i < mNumberOfLowNode; i++) {
            if (mpLowNode[i] != nullptr) {
                delete mpLowNode[i];
            }
        }
        getAllocator()->memFree(mpLowNode);
        mpLowNode = nullptr;
    }
    if (num != 0) {
        mpLowNode = static_cast<rAIWayPointGraph::NodeGraph**>(getAllocator()->memAlloc(sizeof(rAIWayPointGraph::NodeGraph*) * num, 16u));
        for (u32 i = 0; i < num; i++) {
            mpLowNode[i] = nullptr;
        }
    }
    mNumberOfLowNode = num;
}

MtObject* rAIWayPointGraph::MyDTI::newInstance() const {
    return new (16u) rAIWayPointGraph;
}

rAIWayPointGraph::~rAIWayPointGraph() {
    if (mpRootNode != nullptr) {
        delete mpRootNode;
    }
    if (mpTree == nullptr) {
        return;
    }
    delete mpTree;
}

bool rAIWayPointGraph::save(MtStream& out) {
    MtDataWriter w(out, 0x1000, 0x1000);
    w.writeU32(0x594157);
    w.writeU32(0x10);
    saveNodeGraph(w, mpRootNode);
    w.writeU8(mpTree->getNest());
    MtAABB aabb = mpTree->getRegion();
    w.writeF32(aabb.maxpos.x);
    w.writeF32(aabb.maxpos.y);
    w.writeF32(aabb.maxpos.z);
    w.writeF32(aabb.minpos.x);
    w.writeF32(aabb.minpos.y);
    w.writeF32(aabb.minpos.z);
    for (u32 i = 0; i < mpTree->mNumberOfNode; i++) {
        cAITreeBase::Node* pNode = &mpTree->mpNode[i];
        w.writeU32(pNode->getNumberOfObject());
        for (u32 j = 0; j < pNode->getNumberOfObject(); j++) {
            u32 param = pNode->mpObjectList[j].mParam;
            rAIWayPointGraph::Node* ppNode = static_cast<rAIWayPointGraph::Node*>(pNode->getObject(j));
            w.writeU32(ppNode->mID);
            w.writeU32(param);
        }
    }
    return true;
}

__attribute__((weak)) void rAIWayPointGraph::saveNodeGraph(MtDataWriter& w, rAIWayPointGraph::NodeGraph* pNodeGraph) {
    DDON_STUB("rAIWayPointGraph::saveNodeGraph")
    /* stub */
}

__attribute__((weak)) bool rAIWayPointGraph::load(MtStream& in) {
    DDON_STUB("rAIWayPointGraph::load")
    return {};
}

__attribute__((weak)) void rAIWayPointGraph::loadNodeGraph(MtDataReader& r, rAIWayPointGraph::NodeGraph* pNodeGraph) {
    DDON_STUB("rAIWayPointGraph::loadNodeGraph")
    /* stub */
}

MtUI* rAIWayPointGraph::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rAIWayPointGraph::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpRootNode", reinterpret_cast<MtObject* *>(&mpRootNode), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
}

const MtDTI& rAIWayPointGraph::Link::getDTI() const {
    return rAIWayPointGraph::Link::DTI;
}

const MtDTI& rAIWayPointGraph::Node::getDTI() const {
    return rAIWayPointGraph::Node::DTI;
}

const MtDTI& rAIWayPointGraph::NodeGraph::getDTI() const {
    return rAIWayPointGraph::NodeGraph::DTI;
}

const MtDTI& rAIWayPointGraph::getDTI() const {
    return rAIWayPointGraph::DTI;
}

MT_CTSTR rAIWayPointGraph::getExt() const {
    return "gway";
}

inline rAIWayPointGraph::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPointGraph::Node::MyDTI rAIWayPointGraph::Node::DTI("rAIWayPointGraph::Node", &::MtObject::DTI, 96ul, 0u, 0u);

inline rAIWayPointGraph::Link::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPointGraph::Link::MyDTI rAIWayPointGraph::Link::DTI("rAIWayPointGraph::Link", &::MtObject::DTI, 40ul, 0u, 0u);

inline rAIWayPointGraph::NodeGraph::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPointGraph::NodeGraph::MyDTI rAIWayPointGraph::NodeGraph::DTI("rAIWayPointGraph::NodeGraph", &::MtObject::DTI, 88ul, 0u, 0u);

inline rAIWayPointGraph::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPointGraph::MyDTI rAIWayPointGraph::DTI("rAIWayPointGraph", &::cResource::DTI, 144ul, 0u, 0u);

inline void rAIWayPointGraph::Link::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Link::DTI)->memFree(p_addr);
}

inline void* rAIWayPointGraph::Link::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Link::DTI)->memAlloc(sz, align, ::rAIWayPointGraph::Link::DTI.::MtDTI::mID);
}

inline void rAIWayPointGraph::Node::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Node::DTI)->memFree(p_addr);
}

inline void* rAIWayPointGraph::Node::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Node::DTI)->memAlloc(sz, align, ::rAIWayPointGraph::Node::DTI.getID());
}

