#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtGeometry;
class MtOBB;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtStream;
class MtString;
class MtUI;
class MtVector3;
class cAIQuadTree;

// Declarations
class rAIWayPointGraph;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rAIWayPointGraph : public cResource
{
public:
    class MyDTI;
    struct HEADER;
    class NodeGraph;
    class Node;
    class Link;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct HEADER
    {
    public:
        u32 magic;  // offset: 0x0
        u32 version;  // offset: 0x4
    };
public:
    class NodeGraph : public MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        NodeGraph();
        virtual ~NodeGraph();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        u32 getNumberOfNode();
        void setNumberOfNode(u32 num);
        rAIWayPointGraph::Node* getNode(u32 index);
        void setNode(rAIWayPointGraph::Node* pNode, u32 index);
        u32 getNumberOfNode_Legacy();
        void setNumberOfNode_Legacy(u32 num);
        rAIWayPointGraph::Node* getNode_Legacy(u32 index);
        void setNode_Legacy(rAIWayPointGraph::Node* pNode, u32 index);
        u32 getNumberOfTotalLink();
        u32 getNumberOfTotalAttr();
        u32 getNumberOfTotalLinkAttr();
        u32 getNumberOfTotalLowNode();
        u32 getNumberOfTotalLowLink();
        u32 getNumberOfTotalLowAttribute();
        u32 getNumberOfTotalLowLinkAttribute();
        u32 getNumberOfLowGraph();
        void setNumberOfLowGraph(u32);
        u32 getNumberOfLowNode();
        void setNumberOfLowNode(u32 num);
        rAIWayPointGraph::NodeGraph* getLowNode(u32 index);
        void setLowNode(rAIWayPointGraph::NodeGraph* pLowNode, u32 index);
    public:
        u32 mNumberOfNode;  // offset: 0x8
        rAIWayPointGraph::Node* mpNode;  // offset: 0x10
        u32 mNumberOfNode_Legacy;  // offset: 0x18
        rAIWayPointGraph::Node* mpNode_Legacy;  // offset: 0x20
        u32 mNumberOfTotalLink;  // offset: 0x28
        u32 mNumberOfTotalAttribute;  // offset: 0x2c
        u32 mNumberOfTotalLowNode;  // offset: 0x30
        u32 mNumberOfTotalLowAttribute;  // offset: 0x34
        u32 mNumberOfTotalLowLink;  // offset: 0x38
        u32 mNumberOfTotalLinkAttribute;  // offset: 0x3c
        u32 mNumberOfTotalLowLinkAttribute;  // offset: 0x40
        u32 mNumberOfLowNode;  // offset: 0x44
        u32 mNumberOfLowGraph;  // offset: 0x48
        rAIWayPointGraph::NodeGraph* * mpLowNode;  // offset: 0x50
        static MyDTI DTI;
    };
public:
    class Node : public MtObject
    {
    public:
        enum GEOMETRY_TYPE
        {
            TYPE_NONE = 0,
            TYPE_SPHERE = 1,
            TYPE_OBB = 2,
        };
    public:
        class MyDTI;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Node();
        virtual ~Node();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        u32 getID();
        MtVector3 getPos();
        MtVector3* getPosAddr();
        u32 getNumberOfLink();
        u32 getLink(u32 index);
        u32 getNumberOfAttribute();
        u32 getAttribute(u32 index);
        u32* getAttributeAddr(u32);
        u32 getNumberOfLinkAttribute(u32 index);
        u32 getLinkAttributeOld(u32 index);
        u32 getLinkAttribute(u32 index, u32 lindex);
        f32 getLinkSize(u32 index);
        f32 getLinkHeight(u32 index);
        f32 getCost();
        void setID(u32 id);
        void setPos(const MtVector3& pos);
        void setNumberOfLink(u32 num);
        void setLink(u32 id, u32 index);
        void setNumberOfAttribute(u32 num);
        void setAttribute(u32 attr, u32 index);
        void setNumberOfLinkAttribute(u32 num, u32 index);
        void setLinkAttribute(u32 attr, u32 index, u32 lindex);
        void setLinkSize(f32 size, u32 index);
        void setLinkHeight(f32 height, u32 index);
        void setCost(f32 cost);
        u32 getSubNode(u32 index);
        void setSubNode(u32 id, u32 index);
        void setGeometryType(u8 type);
        u8 getGeometryType();
        void setGeometry(MtGeometry* pGeom);
        MtGeometry* getGeometry();
        MtSphere getGeomSphere();
        MtOBB getGeomOBB();
        void setLinkSerialize(rAIWayPointGraph::Link* pLink, u32 index);
        rAIWayPointGraph::Link* getLinkSerialize(u32 index);
        void setLinkSerialize_Legacy(rAIWayPointGraph::Link* pLink, u32 index);
        rAIWayPointGraph::Link* getLinkSerialize_Legacy(u32 index);
        u32 getNumberOfLink_Legacy();
        void setNumberOfLink_Legacy(u32 num);
        u32 getLink_Legacy(u32 index);
        u32 getNumberOfLinkAttribute_Legacy(u32 index);
        u32 getLinkAttributeOld_Legacy(u32 index);
        u32 getLinkAttribute_Legacy(u32 index, u32 lindex);
        f32 getLinkSize_Legacy(u32 index);
        f32 getLinkHeight_Legacy(u32 index);
        u32 getSubNode_Legacy(u32 index);
    public:
        u32 mID;  // offset: 0x8
        MtVector3 mPos;  // offset: 0x10
        f32 mCost;  // offset: 0x20
        u32 mNumberOfAttribute;  // offset: 0x24
        u32 mNumberOfLink;  // offset: 0x28
        u32* mpAttribute;  // offset: 0x30
        rAIWayPointGraph::Link* mpLink;  // offset: 0x38
        u8 mType;  // offset: 0x40
        MtGeometry* mpGeometry;  // offset: 0x48
        u32 mNumberOfLink_Legacy;  // offset: 0x50
        rAIWayPointGraph::Link* mpLink_Legacy;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    class Link : public MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        static MtDTI* getMyDTIPtr();
        static void usage();
        virtual const MtDTI& getDTI() const;  // vtable slot 5
        static MtAllocator* getAllocator();
        static void setAllocator(u32);
        static void* operator new(size_t sz, u32 align);
        static void* operator new[](size_t sz, u32 align);
        static void* operator new(size_t sz, void* p_addr);
        static void* operator new[](size_t sz, void* p_addr);
        static void operator delete(void* p_addr);
        static void operator delete[](void* p_addr);
        static void operator delete(void* p_addr, u32 align);
        static void operator delete[](void* p_addr, u32 align);
        Link();
        virtual ~Link();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        u32 getIndex();
        void setIndex(u32 index);
        u32 getAttributeOld();
        u32 getAttribute(u32 index);
        void setAttribute(u32 attr, u32 index);
        u32 getNumberOfAttribute();
        void setNumberOfAttribute(u32 size);
        u32 getSubNodeIndex();
        void setSubNodeIndex(u32 index);
        void setSize(f32 size);
        f32 getSize();
        void setHeight(f32 h);
        f32 getHeight();
    public:
        u16 mIndex;  // offset: 0x8
        u16 mSubIndex;  // offset: 0xa
        u32 mAttribute;  // offset: 0xc
        u32* mpAttribute;  // offset: 0x10
        u8 mNumberOfAttribute;  // offset: 0x18
        f32 mSize;  // offset: 0x1c
        f32 mHeight;  // offset: 0x20
        static MyDTI DTI;
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    rAIWayPointGraph();
    virtual ~rAIWayPointGraph();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    NodeGraph* getNodeGraph();
    MT_CTSTR getName();
protected:
    void saveNodeGraph(MtDataWriter& w, NodeGraph* pNodeGraph);
    void loadNodeGraph(MtDataReader& r, NodeGraph* pNodeGraph);
    void createQuadTree();
public:
    HEADER mCoreHeader;  // offset: 0x70
    cAIQuadTree* mpTree;  // offset: 0x78
protected:
    MtString mName;  // offset: 0x80
    NodeGraph* mpRootNode;  // offset: 0x88
public:
    static MyDTI DTI;
    static const u32 MAX_NEST = 5;
    static const u32 DATA_VERSION = 16;
};

inline void* rAIWayPointGraph::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIWayPointGraph::rAIWayPointGraph() {
    this->::cResource::mAttr = 22;
    this->mpTree = nullptr;
    this->mpRootNode = nullptr;
}

inline void* rAIWayPointGraph::NodeGraph::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIWayPointGraph::NodeGraph::NodeGraph() {
    this->mNumberOfNode = 0;
    this->mpNode = nullptr;
    this->mpLowNode = nullptr;
    this->mNumberOfNode_Legacy = 0;
    this->mNumberOfTotalLowLinkAttribute = 0;
    this->mNumberOfLowNode = 0;
    this->mNumberOfTotalLowLink = 0;
    this->mNumberOfTotalLinkAttribute = 0;
    this->mNumberOfTotalLowNode = 0;
    this->mNumberOfTotalLowAttribute = 0;
    this->mNumberOfTotalLink = 0;
    this->mNumberOfTotalAttribute = 0;
    this->mpNode_Legacy = nullptr;
}

inline u32 rAIWayPointGraph::NodeGraph::getNumberOfNode() {
    return this->mNumberOfNode;
}

inline u32 rAIWayPointGraph::NodeGraph::getNumberOfNode_Legacy() {
    return this->mNumberOfNode_Legacy;
}

inline u32 rAIWayPointGraph::NodeGraph::getNumberOfLowNode() {
    return this->mNumberOfLowNode;
}

inline rAIWayPointGraph::NodeGraph* rAIWayPointGraph::NodeGraph::getLowNode(u32 index) {
    if (index < this->mNumberOfLowNode) {
        if (this->mpLowNode != nullptr) {
            return this->mpLowNode[index];
        }
    }
    return nullptr;
}

inline void rAIWayPointGraph::NodeGraph::setLowNode(rAIWayPointGraph::NodeGraph* pLowNode, u32 index) {
    if (index < this->mNumberOfLowNode) {
        if (this->mpLowNode != nullptr) {
            this->mpLowNode[index] = pLowNode;
        }
    }
}

inline void* rAIWayPointGraph::Node::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rAIWayPointGraph::Node::getNumberOfLink() {
    return this->mNumberOfLink;
}

inline u32 rAIWayPointGraph::Node::getNumberOfAttribute() {
    return this->mNumberOfAttribute;
}

inline u32 rAIWayPointGraph::Node::getAttribute(u32 index) {
    if (index < this->mNumberOfAttribute) {
        return this->mpAttribute[index];
    } else {
        return 0;
    }
}

inline void rAIWayPointGraph::Node::setAttribute(u32 attr, u32 index) {
    if (index < this->mNumberOfAttribute) {
        this->mpAttribute[index] = attr;
    }
}

inline MtGeometry* rAIWayPointGraph::Node::getGeometry() {
    return this->mpGeometry;
}

inline u32 rAIWayPointGraph::Node::getNumberOfLink_Legacy() {
    return this->mNumberOfLink_Legacy;
}

inline void* rAIWayPointGraph::Link::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIWayPointGraph::Link::Link() {
    this->mSize = 0.0f;
    this->mHeight = 0.0f;
    this->mNumberOfAttribute = 0;
    this->mpAttribute = nullptr;
    this->mIndex = 0;
    this->mSubIndex = 0;
    this->mAttribute = 0;
}

inline u32 rAIWayPointGraph::Link::getAttribute(u32 index) {
    if (index < this->mNumberOfAttribute) {
        return this->mpAttribute[index];
    } else {
        return 0;
    }
}

inline void rAIWayPointGraph::Link::setAttribute(u32 attr, u32 index) {
    if (index < this->mNumberOfAttribute) {
        this->mpAttribute[index] = attr;
    }
}

inline u32 rAIWayPointGraph::Link::getNumberOfAttribute() {
    return this->mNumberOfAttribute;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void rAIWayPointGraph::Link::setSize(f32 size) {
    // unproven
    mSize = size;
}

inline MtAllocator* rAIWayPointGraph::Node::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MtAllocator* rAIWayPointGraph::NodeGraph::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* rAIWayPointGraph::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::DTI)->memAlloc(sz, align, ::rAIWayPointGraph::DTI.::MtDTI::mID);
}

inline void rAIWayPointGraph::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::DTI)->memFree(p_addr);
}

inline void* rAIWayPointGraph::NodeGraph::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::NodeGraph::DTI)->memAlloc(sz, align, ::rAIWayPointGraph::NodeGraph::DTI.::MtDTI::mID);
}

inline void rAIWayPointGraph::NodeGraph::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::NodeGraph::DTI)->memFree(p_addr);
}

inline void* rAIWayPointGraph::Node::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Node::DTI)->memAlloc(sz, align, ::rAIWayPointGraph::Node::DTI.::MtDTI::mID);
}

inline void rAIWayPointGraph::Node::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Node::DTI)->memFree(p_addr);
}

inline rAIWayPointGraph::Node::Node() {
    this->mPos.pad_ = 0.0f;
    this->mID = 0;
    this->mPos.x = ::MtVector3::Zero.x;
    this->mPos.y = ::MtVector3::Zero.y;
    this->mPos.z = ::MtVector3::Zero.z;
    this->mpGeometry = nullptr;
    this->mNumberOfLink_Legacy = 0;
    this->mpLink_Legacy = nullptr;
    this->mNumberOfAttribute = 0;
    this->mNumberOfLink = 0;
    this->mPos.pad_ = 0.0f;
    this->mCost = 0.0f;
    this->mType = 0;
    this->mpLink = nullptr;
    this->mpAttribute = nullptr;
}

inline void* rAIWayPointGraph::Link::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Link::DTI)->memAlloc(sz, align, ::rAIWayPointGraph::Link::DTI.::MtDTI::mID);
}

inline void rAIWayPointGraph::Link::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPointGraph::Link::DTI)->memFree(p_addr);
}
