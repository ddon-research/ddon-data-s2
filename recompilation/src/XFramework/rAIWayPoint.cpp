// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rAIWayPoint.h"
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

MtObject* rAIWayPoint::Link::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint::Link;
}

rAIWayPoint::Link::~Link() {
    if (mNoMemFree) {
        return;
    }
    if (mpAttribute == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memFree(static_cast<void*>(mpAttribute));
}

void rAIWayPoint::Link::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfAttribute", &mNumberOfAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mpAttribute", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Link::getAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Link::setAttribute), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Link::getNumberOfAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Link::setNumberOfAttribute));
    s << MtProperty(static_cast<MtObject*>(this), "mCost", &mCost, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSize", &mSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
}

static auto ddon_emit_0x01b94450 __attribute__((used)) = &rAIWayPoint::Link::getAttribute;

static auto ddon_emit_0x01b94470 __attribute__((used)) = &rAIWayPoint::Link::setAttribute;

static auto ddon_emit_0x01b94490 __attribute__((used)) = &rAIWayPoint::Link::getNumberOfAttribute;

void rAIWayPoint::Link::setNumberOfAttribute(u32 num) {
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memFree(mpAttribute);
        mpAttribute = nullptr;
    }
    if (num != 0) {
        mpAttribute = static_cast<u32*>(MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memAlloc(sizeof(u32) * num, 16u));
        memset(mpAttribute, 0, sizeof(u32) * num);
    }
    mNumberOfAttribute = num;
}

MtObject* rAIWayPoint::Node::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint::Node;
}

rAIWayPoint::Node::~Node() {
    delete[] mpLink;
    delete[] mpLink_Legacy;
    delete mpGeometry;
    if (!mNoMemFree) {
        if (mpAttribute != nullptr) {
            getAllocator()->memFree(mpAttribute);
        }
        if (mpExpData != nullptr) {
            getAllocator()->memFree(mpExpData);
        }
    }
}

MtUI* rAIWayPoint::Node::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rAIWayPoint::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfAttribute", &mNumberOfAttribute, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfLink", &mNumberOfLink, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfExpData", &mNumberOfExpData, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mpAttribute", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setAttribute), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getNumberOfAttribute), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setNumberOfAttribute));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "mpLink", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getLink_Legacy), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setLink_Legacy), 162u, reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getNumberOfLink_Legacy), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setNumberOfLink_Legacy));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpLinkPtr", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getLink), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setLink), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getNumberOfLink), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setNumberOfLink));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mpExpData", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getExpData), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setExpData), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getNumberOfExpData), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setNumberOfExpData));
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpGeometry", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::getGeometry), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Node::setGeometry), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b944b0 __attribute__((used)) = &rAIWayPoint::Node::getAttribute;

void rAIWayPoint::Node::setAttribute(u32 attr, u32 index) {
    if (index < mNumberOfAttribute) {
        mpAttribute[index] = attr;
    }
}

static auto ddon_emit_0x01b944d0 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfAttribute;

void rAIWayPoint::Node::setNumberOfAttribute(u32 num) {
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memFree(mpAttribute);
        mpAttribute = nullptr;
    }
    if (num != 0) {
        mpAttribute = static_cast<u32*>(MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memAlloc(sizeof(u32) * num, 16u));
        memset(mpAttribute, 0, sizeof(u32) * num);
    }
    mNumberOfAttribute = num;
}

rAIWayPoint::Link* rAIWayPoint::Node::getLink_Legacy(u32 index) {
    if (index < mNumberOfLink_Legacy) {
        return &mpLink_Legacy[index];
    } else {
        return nullptr;
    }
}

void rAIWayPoint::Node::setLink_Legacy(rAIWayPoint::Link* link, u32 index) {
    if (index < mNumberOfLink_Legacy) {
        mpLink_Legacy[index].setID(link->getID());
        mpLink_Legacy[index].setNumberOfAttribute(link->getNumberOfAttribute());
        for (u32 i = 0; i < link->getNumberOfAttribute(); i++) {
            mpLink_Legacy[index].setAttribute(link->getAttribute(i), i);
        }
        mpLink_Legacy[index].setCost(link->getCost());
    }
}

static auto ddon_emit_0x01b94500 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfLink_Legacy;

void rAIWayPoint::Node::setNumberOfLink_Legacy(u32 num) {
    if (mpLink_Legacy != nullptr) {
        delete[] mpLink_Legacy;
        mpLink_Legacy = nullptr;
    }
    if (num != 0) {
        mpLink_Legacy = new (16u) rAIWayPoint::Link[num];
    }
    mNumberOfLink_Legacy = num;
}

rAIWayPoint::Link* rAIWayPoint::Node::getLink(u32 index) {
    if (index < mNumberOfLink) {
        return &mpLink[index];
    } else {
        return nullptr;
    }
}

void rAIWayPoint::Node::setLink(rAIWayPoint::Link* link, u32 index) {
    if (index < mNumberOfLink) {
        mpLink[index].setID(link->getID());
        mpLink[index].setNumberOfAttribute(link->getNumberOfAttribute());
        for (u32 i = 0; i < link->getNumberOfAttribute(); i++) {
            mpLink[index].setAttribute(link->getAttribute(i), i);
        }
        mpLink[index].setCost(link->getCost());
    }
}

static auto ddon_emit_0x01b94530 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfLink;

void rAIWayPoint::Node::setNumberOfLink(u32 num) {
    if (mpLink != nullptr) {
        delete[] mpLink;
        mpLink = nullptr;
    }
    if (num != 0) {
        mpLink = new (16u) rAIWayPoint::Link[num];
    }
    mNumberOfLink = num;
}

static auto ddon_emit_0x01b94540 __attribute__((used)) = &rAIWayPoint::Node::getExpData;

void rAIWayPoint::Node::setExpData(u32 data, u32 index) {
    if (index < mNumberOfExpData) {
        mpExpData[index] = data;
    }
}

static auto ddon_emit_0x01b94560 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfExpData;

void rAIWayPoint::Node::setNumberOfExpData(u32 num) {
    if (mpExpData != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memFree(mpExpData);
        mpExpData = nullptr;
    }
    if (num != 0) {
        mpExpData = static_cast<u32*>(MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memAlloc(sizeof(u32) * num, 16u));
        memset(mpExpData, 0, sizeof(u32) * num);
    }
    mNumberOfExpData = num;
}

static auto ddon_emit_0x01b94570 __attribute__((used)) = &rAIWayPoint::Node::getGeometry;

void rAIWayPoint::Node::setGeometry(MtGeometry* pGeom) {
    if (mpGeometry != nullptr) {
        delete mpGeometry;
    }
    mpGeometry = pGeom;
}

MtObject* rAIWayPoint::Group::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint::Group;
}

rAIWayPoint::Group::~Group() {
    if (mNoMemFree) {
        return;
    }
    if (mpNodeIndex == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rAIWayPoint::Group::DTI)->memFree(static_cast<void*>(mpNodeIndex));
}

MtUI* rAIWayPoint::Group::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rAIWayPoint::Group::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfNode", &mNumberOfNode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mpNodeIndex", reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Group::getGroupElement), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Group::setGroupElement), 160u, reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Group::getNumberOfNode), reinterpret_cast<MT_MFUNC>(&::rAIWayPoint::Group::setNumberOfNode));
}

u32 rAIWayPoint::Group::getGroupElement(u32 index) {
    if (mpNodeIndex != nullptr) {
        if (index < mNumberOfNode) {
            return mpNodeIndex[index];
        }
    }
    return 0;
}

void rAIWayPoint::Group::setGroupElement(u32 element, u32 index) {
    if (mpNodeIndex == nullptr) {
        return;
    }
    if (mNumberOfNode == 0) {
        return;
    }
    if (index < mNumberOfNode) {
        mpNodeIndex[index] = element;
    }
}

u32 rAIWayPoint::Group::getNumberOfNode() {
    return mNumberOfNode;
}

void rAIWayPoint::Group::setNumberOfNode(u32 num) {
    if (!mNoMemFree) {
        if (mpNodeIndex != nullptr) {
            MtMemoryAllocator::getAllocator(rAIWayPoint::Group::DTI)->memFree(mpNodeIndex);
            mpNodeIndex = nullptr;
        }
        if (num != 0) {
            mpNodeIndex = static_cast<u32*>(MtMemoryAllocator::getAllocator(rAIWayPoint::Group::DTI)->memAlloc(sizeof(u32) * num, 16u));
            memset(mpNodeIndex, 0, sizeof(u32) * num);
        }
    }
    mNumberOfNode = num;
}

MtObject* rAIWayPoint::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint;
}

__attribute__((noinline)) rAIWayPoint::~rAIWayPoint() {
    DDON_STUB("rAIWayPoint::~rAIWayPoint")
    /* stub */
}

__attribute__((weak)) bool rAIWayPoint::save(MtStream& out) {
    DDON_STUB("rAIWayPoint::save")
    return {};
}

__attribute__((weak)) bool rAIWayPoint::load(MtStream& in) {
    DDON_STUB("rAIWayPoint::load")
    return {};
}

MtUI* rAIWayPoint::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rAIWayPoint::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mCoreHeader.magic", &mCoreHeader.magic, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCoreHeader.version", &mCoreHeader.version, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCoreHeader.expansion", &mCoreHeader.expansion, 0u, 0u);
}

const MtDTI& rAIWayPoint::Link::getDTI() const {
    return rAIWayPoint::Link::DTI;
}

const MtDTI& rAIWayPoint::Node::getDTI() const {
    return rAIWayPoint::Node::DTI;
}

const MtDTI& rAIWayPoint::Group::getDTI() const {
    return rAIWayPoint::Group::DTI;
}

const MtDTI& rAIWayPoint::getDTI() const {
    return rAIWayPoint::DTI;
}

MT_CTSTR rAIWayPoint::getExt() const {
    return "way";
}

inline rAIWayPoint::Link::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::Link::MyDTI rAIWayPoint::Link::DTI("rAIWayPoint::Link", &::MtObject::DTI, 32ul, 0u, 0u);

inline rAIWayPoint::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::Node::MyDTI rAIWayPoint::Node::DTI("rAIWayPoint::Node", &::MtObject::DTI, 96ul, 0u, 0u);

inline rAIWayPoint::Group::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::Group::MyDTI rAIWayPoint::Group::DTI("rAIWayPoint::Group", &::MtObject::DTI, 24ul, 0u, 0u);

inline rAIWayPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::MyDTI rAIWayPoint::DTI("rAIWayPoint", &::cResource::DTI, 240ul, 0u, 0u);

inline void rAIWayPoint::Group::operator delete[](void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(rAIWayPoint::Group::DTI)->memFree(p_addr);
}

inline void rAIWayPoint::Link::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Link::DTI)->memFree(p_addr);
}

inline void* rAIWayPoint::Link::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Link::DTI)->memAlloc(sz, align, ::rAIWayPoint::Link::DTI.::MtDTI::mID);
}

inline void rAIWayPoint::Node::operator delete[](void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memFree(p_addr);
}

