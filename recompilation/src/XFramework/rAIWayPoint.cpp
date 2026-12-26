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

const MtDTI& rAIWayPoint::getDTI() const {
    return rAIWayPoint::DTI;
}

__attribute__((noinline)) rAIWayPoint::~rAIWayPoint() {
    DDON_STUB("rAIWayPoint::~rAIWayPoint")
    /* stub */
}

MT_CTSTR rAIWayPoint::getExt() const {
    return "way";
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

MtObject* rAIWayPoint::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint;
}

const MtDTI& rAIWayPoint::Node::getDTI() const {
    return rAIWayPoint::Node::DTI;
}

__attribute__((noinline)) rAIWayPoint::Node::~Node() {
    DDON_STUB("rAIWayPoint::Node::~Node")
    /* stub */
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

static auto ddon_emit_0x01b944d0 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfAttribute;

static auto ddon_emit_0x01b94530 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfLink;

static auto ddon_emit_0x01b94500 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfLink_Legacy;

static auto ddon_emit_0x01b944b0 __attribute__((used)) = &rAIWayPoint::Node::getAttribute;

rAIWayPoint::Link* rAIWayPoint::Node::getLink(u32 index) {
    if (index < mNumberOfLink) {
        return &mpLink[index];
    } else {
        return nullptr;
    }
}

rAIWayPoint::Link* rAIWayPoint::Node::getLink_Legacy(u32 index) {
    if (index < mNumberOfLink_Legacy) {
        return &mpLink_Legacy[index];
    } else {
        return nullptr;
    }
}

void rAIWayPoint::Node::setNumberOfAttribute(u32 num) {
    // Approximate from the ELF
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memFree(static_cast<void*>(mpAttribute));
        mpAttribute = nullptr;
    }
    if (num != 0) {
        void* t0 = MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u);
        mpAttribute = static_cast<u32*>(t0);
        memset(t0, 0, static_cast<size_t>(num) * 4);
        mNumberOfAttribute = static_cast<unsigned short>(num);
    } else {
        mNumberOfAttribute = static_cast<unsigned short>(num);
    }
}

__attribute__((weak)) void rAIWayPoint::Node::setNumberOfLink(u32 num) {
    DDON_STUB("rAIWayPoint::Node::setNumberOfLink")
    /* stub */
}

__attribute__((weak)) void rAIWayPoint::Node::setNumberOfLink_Legacy(u32 num) {
    DDON_STUB("rAIWayPoint::Node::setNumberOfLink_Legacy")
    /* stub */
}

void rAIWayPoint::Node::setAttribute(u32 attr, u32 index) {
    if (index < mNumberOfAttribute) {
        mpAttribute[index] = attr;
    }
}

void rAIWayPoint::Node::setLink(rAIWayPoint::Link* link, u32 index) {
    // Approximate from the ELF
    if (index < mNumberOfLink) {
        Link* t0 = mpLink;
        t0[index].mID = link->mID;
        u8 t1 = link->mNumberOfAttribute;
        if (t0[index].mpAttribute != nullptr) {
            MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memFree(static_cast<void*>(t0[index].mpAttribute));
            t0[index].mpAttribute = nullptr;
        }
        if (t1 != 0) {
            void* t2 = MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memAlloc(static_cast<size_t>(static_cast<long>(t1) * 4), 16u);
            t0[index].mpAttribute = static_cast<u32*>(t2);
            memset(t2, 0, static_cast<size_t>(static_cast<long>(t1) * 4));
        }
        t0[index].mNumberOfAttribute = t1;
        u8 v0_1 = link->mNumberOfAttribute;
        Link* v0_0 = mpLink;
        if (v0_1 != 0) {
            u8 v0_2 = v0_0[index].mNumberOfAttribute;
            for (u32 i = 0;;) {
                if (i < v0_2) {
                    v0_0[index].mpAttribute[i] = link->mpAttribute[i];
                }
                if ((i + 1u) < v0_1) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
        v0_0[index].mCost = link->mCost;
    }
}

void rAIWayPoint::Node::setLink_Legacy(rAIWayPoint::Link* link, u32 index) {
    // Approximate from the ELF
    if (index < mNumberOfLink_Legacy) {
        Link* t0 = mpLink_Legacy;
        t0[index].mID = link->mID;
        u8 t1 = link->mNumberOfAttribute;
        if (t0[index].mpAttribute != nullptr) {
            MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memFree(static_cast<void*>(t0[index].mpAttribute));
            t0[index].mpAttribute = nullptr;
        }
        if (t1 != 0) {
            void* t2 = MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memAlloc(static_cast<size_t>(static_cast<long>(t1) * 4), 16u);
            t0[index].mpAttribute = static_cast<u32*>(t2);
            memset(t2, 0, static_cast<size_t>(static_cast<long>(t1) * 4));
        }
        t0[index].mNumberOfAttribute = t1;
        u8 v0_1 = link->mNumberOfAttribute;
        Link* v0_0 = mpLink_Legacy;
        if (v0_1 != 0) {
            u8 v0_2 = v0_0[index].mNumberOfAttribute;
            for (u32 i = 0;;) {
                if (i < v0_2) {
                    v0_0[index].mpAttribute[i] = link->mpAttribute[i];
                }
                if ((i + 1u) < v0_1) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
        v0_0[index].mCost = link->mCost;
    }
}

void rAIWayPoint::Node::setGeometry(MtGeometry* pGeom) {
    if (mpGeometry != nullptr) {
        delete mpGeometry;
    }
    mpGeometry = pGeom;
}

static auto ddon_emit_0x01b94570 __attribute__((used)) = &rAIWayPoint::Node::getGeometry;

static auto ddon_emit_0x01b94560 __attribute__((used)) = &rAIWayPoint::Node::getNumberOfExpData;

void rAIWayPoint::Node::setNumberOfExpData(u32 num) {
    // Approximate from the ELF
    if (mpExpData != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memFree(static_cast<void*>(mpExpData));
        mpExpData = nullptr;
    }
    if (num != 0) {
        void* t0 = MtMemoryAllocator::getAllocator(rAIWayPoint::Node::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u);
        mpExpData = static_cast<u32*>(t0);
        memset(t0, 0, static_cast<size_t>(num) * 4);
        mNumberOfExpData = static_cast<unsigned char>(num);
    } else {
        mNumberOfExpData = static_cast<unsigned char>(num);
    }
}

static auto ddon_emit_0x01b94540 __attribute__((used)) = &rAIWayPoint::Node::getExpData;

void rAIWayPoint::Node::setExpData(u32 data, u32 index) {
    if (index < mNumberOfExpData) {
        mpExpData[index] = data;
    }
}

MtObject* rAIWayPoint::Node::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint::Node;
}

const MtDTI& rAIWayPoint::Link::getDTI() const {
    return rAIWayPoint::Link::DTI;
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

static auto ddon_emit_0x01b94490 __attribute__((used)) = &rAIWayPoint::Link::getNumberOfAttribute;

static auto ddon_emit_0x01b94450 __attribute__((used)) = &rAIWayPoint::Link::getAttribute;

void rAIWayPoint::Link::setNumberOfAttribute(u32 num) {
    // Approximate from the ELF
    if (mpAttribute != nullptr) {
        MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memFree(static_cast<void*>(mpAttribute));
        mpAttribute = nullptr;
    }
    if (num != 0) {
        void* t0 = MtMemoryAllocator::getAllocator(rAIWayPoint::Link::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u);
        mpAttribute = static_cast<u32*>(t0);
        memset(t0, 0, static_cast<size_t>(num) * 4);
        mNumberOfAttribute = static_cast<unsigned char>(num);
    } else {
        mNumberOfAttribute = static_cast<unsigned char>(num);
    }
}

static auto ddon_emit_0x01b94470 __attribute__((used)) = &rAIWayPoint::Link::setAttribute;

MtObject* rAIWayPoint::Link::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint::Link;
}

const MtDTI& rAIWayPoint::Group::getDTI() const {
    return rAIWayPoint::Group::DTI;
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

void rAIWayPoint::Group::setNumberOfNode(u32 num) {
    // Approximate from the ELF
    if (!mNoMemFree) {
        if (mpNodeIndex != nullptr) {
            MtMemoryAllocator::getAllocator(rAIWayPoint::Group::DTI)->memFree(static_cast<void*>(mpNodeIndex));
            mpNodeIndex = nullptr;
        }
        if (num != 0) {
            void* t0 = MtMemoryAllocator::getAllocator(rAIWayPoint::Group::DTI)->memAlloc(static_cast<size_t>(num) * 4, 16u);
            mpNodeIndex = static_cast<u32*>(t0);
            memset(t0, 0, static_cast<size_t>(num) * 4);
            mNumberOfNode = num;
        } else {
            mNumberOfNode = num;
        }
    } else {
        mNumberOfNode = num;
    }
}

u32 rAIWayPoint::Group::getNumberOfNode() {
    return mNumberOfNode;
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

u32 rAIWayPoint::Group::getGroupElement(u32 index) {
    if (mpNodeIndex != nullptr) {
        if (index < mNumberOfNode) {
            return mpNodeIndex[index];
        }
    }
    return 0;
}

MtObject* rAIWayPoint::Group::MyDTI::newInstance() const {
    return new (16u) rAIWayPoint::Group;
}

inline rAIWayPoint::Link::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::Link::MyDTI rAIWayPoint::Link::DTI("rAIWayPoint::Link", &::MtObject::DTI, 32ul, 0u, 0u);

inline rAIWayPoint::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::Node::MyDTI rAIWayPoint::Node::DTI("rAIWayPoint::Node", &::MtObject::DTI, 96ul, 0u, 0u);

inline rAIWayPoint::Group::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::Group::MyDTI rAIWayPoint::Group::DTI("rAIWayPoint::Group", &::MtObject::DTI, 24ul, 0u, 0u);

inline rAIWayPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIWayPoint::MyDTI rAIWayPoint::DTI("rAIWayPoint", &::cResource::DTI, 240ul, 0u, 0u);

