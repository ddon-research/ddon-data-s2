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
class MtAABB;
class MtAllocator;
class MtArray;
class MtDTI;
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
class cAISvWayPathFinding;

// Declarations
class rAIWayPoint;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rAIWayPoint : public cResource
{
public:
    enum EXPANSION_DATA
    {
        EXPANSION_NONE = 0,
        EXPANSION_LINK = 1,
        EXPANSION_GEOMETRY = 2,
        EXPANSION_CONNECT = 3,
    };
public:
    class MyDTI;
    struct HEADER;
    class Node;
    class Link;
    class Group;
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
        u32 expansion;  // offset: 0x8
        u32 attributeBuffer;  // offset: 0xc
        u32 groupBuffer;  // offset: 0x10
    };
public:
    class Node : public MtObject
    {
        friend class cAISvWayPathFinding;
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
        u32 getNumberOfAttribute();
        u32 getNumberOfLink();
        u32 getNumberOfLink_Legacy();
        u32 getAttribute(u32 index);
        u32* getAttributeAddr(u32);
        rAIWayPoint::Link* getLink(u32 index);
        rAIWayPoint::Link* getLink_Legacy(u32 index);
        void setID(u32);
        void setPos(const MtVector3&);
        void setNumberOfAttribute(u32 num);
        void setNumberOfLink(u32 num);
        void setNumberOfLink_Legacy(u32 num);
        void setAttribute(u32 attr, u32 index);
        void setLink(rAIWayPoint::Link* link, u32 index);
        void setLink_Legacy(rAIWayPoint::Link* link, u32 index);
        void setGeometryType(u8 type);
        u8 getGeometryType();
        void setGeometry(MtGeometry* pGeom);
        MtGeometry* getGeometry();
        MtSphere getGeomSphere();
        MtOBB getGeomOBB();
        u32 getNumberOfExpData();
        void setNumberOfExpData(u32 num);
        u32 getExpData(u32 index);
        void setExpData(u32 data, u32 index);
    protected:
        bool mNoMemFree;  // offset: 0x8
        u16 mID;  // offset: 0xa
        u16 mNumberOfAttribute;  // offset: 0xc
        u16 mNumberOfLink;  // offset: 0xe
        u8 mType;  // offset: 0x10
        u8 mNumberOfExpData;  // offset: 0x11
        MtGeometry* mpGeometry;  // offset: 0x18
        u32* mpExpData;  // offset: 0x20
        u32* mpAttribute;  // offset: 0x28
        rAIWayPoint::Link* mpLink;  // offset: 0x30
        MtVector3 mPos;  // offset: 0x40
        u16 mNumberOfLink_Legacy;  // offset: 0x50
        rAIWayPoint::Link* mpLink_Legacy;  // offset: 0x58
    public:
        static MyDTI DTI;
    };
public:
    class Link : public MtObject
    {
        friend class rAIWayPoint;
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
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        u32 getID();
        u32 getNumberOfAttribute();
        u32 getAttribute(u32 index);
        u32* getAttributeAddr(u32);
        f32 getCost();
        f32 getSize();
        f32 getHeight();
        void setID(u32 id);
        void setNumberOfAttribute(u32 num);
        void setAttribute(u32 attr, u32 index);
        void setCost(f32 cost);
        void setSize(f32);
        void setHeight(f32);
    protected:
        bool mNoMemFree;  // offset: 0x8
        u8 mNumberOfAttribute;  // offset: 0x9
        u16 mID;  // offset: 0xa
        f32 mCost;  // offset: 0xc
        f32 mSize;  // offset: 0x10
        f32 mHeight;  // offset: 0x14
        u32* mpAttribute;  // offset: 0x18
    public:
        static MyDTI DTI;
    };
public:
    class Group : public MtObject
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
        Group();
        virtual ~Group();
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        void setMemFree(bool f);
        void setNumberOfNode(u32 num);
        u32 getNumberOfNode();
        void setGroupElement(u32 element, u32 index);
        void setGroupElementBuffer(u32* pElement);
        u32 getGroupElement(u32 index);
    protected:
        bool mNoMemFree;  // offset: 0x8
        u32 mNumberOfNode;  // offset: 0xc
        u32* mpNodeIndex;  // offset: 0x10
    public:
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
    rAIWayPoint();
    virtual ~rAIWayPoint();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    Node* getNode(u32 index);
    Node* getNodeToPos(const MtVector3& pos);
    u32 getNumberOfNode();
    u32 getNumberOfTotalLink();
    u32 getNumberOfTotalAttr();
    u32 getNumberOfTotalLinkAttr();
    u32 getNumberOfTotalExpData();
    MT_CTSTR getName();
    Group* getGroup(u32);
    u32 getNumberOfGroup();
    s32 searchGroup(u32 nodeIndex);
    void searchGroup(u32 nodeIndex, MtArray& result);
    s32 searchGroup(Node* pNode);
    void searchGroup(Node* pNode, MtArray& result);
    Group* getGroup_Legacy(u32);
    u32 getNumberOfGroup_Legacy();
protected:
    void createQuadTree(const MtAABB& aabb);
public:
    HEADER mCoreHeader;  // offset: 0x70
    cAIQuadTree* mpTree;  // offset: 0x88
protected:
    MtString mName;  // offset: 0x90
    u32 mNumberOfNode;  // offset: 0x98
    Node* * mpNode;  // offset: 0xa0
    u32* mpAttributeBuffer;  // offset: 0xa8
    Node* mpNodeBuffer;  // offset: 0xb0
    u32 mNumberOfTotalAttribute;  // offset: 0xb8
    u32 mNumberOfTotalLink;  // offset: 0xbc
    u32 mNumberOfTotalLinkAttribute;  // offset: 0xc0
    u32 mNumberOfTotalExpData;  // offset: 0xc4
    u32 mNumberOfGroup;  // offset: 0xc8
    Group* mpGroupElement;  // offset: 0xd0
    u32* mpGroupBuffer;  // offset: 0xd8
    u32 mNumberOfGroup_Legacy;  // offset: 0xe0
    Group* mpGroupElement_Legacy;  // offset: 0xe8
public:
    static MyDTI DTI;
    static const u32 MAX_NEST = 5;
    static const u32 DATA_VERSION = 37;
};

inline void* rAIWayPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIWayPoint::rAIWayPoint() {
    this->::cResource::mAttr = 22;
    this->mCoreHeader.magic = 0x594157;
    this->mCoreHeader.version = 37;
    this->mCoreHeader.expansion = 0;
    this->mpTree = nullptr;
    this->mNumberOfNode = 0;
    this->mpGroupElement_Legacy = nullptr;
    this->mNumberOfGroup = 0;
    this->mNumberOfTotalLinkAttribute = 0;
    this->mNumberOfTotalExpData = 0;
    this->mNumberOfTotalAttribute = 0;
    this->mNumberOfTotalLink = 0;
    this->mpNodeBuffer = nullptr;
    this->mpAttributeBuffer = nullptr;
    this->mpNode = nullptr;
    this->mNumberOfGroup_Legacy = 0;
    this->mpGroupBuffer = nullptr;
    this->mpGroupElement = nullptr;
}

inline void* rAIWayPoint::Node::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rAIWayPoint::Node::getNumberOfAttribute() {
    return this->mNumberOfAttribute;
}

inline u32 rAIWayPoint::Node::getNumberOfLink() {
    return this->mNumberOfLink;
}

inline u32 rAIWayPoint::Node::getNumberOfLink_Legacy() {
    return this->mNumberOfLink_Legacy;
}

inline u32 rAIWayPoint::Node::getAttribute(u32 index) {
    if (index < this->mNumberOfAttribute) {
        return this->mpAttribute[index];
    } else {
        return 0;
    }
}

inline MtGeometry* rAIWayPoint::Node::getGeometry() {
    return this->mpGeometry;
}

inline u32 rAIWayPoint::Node::getNumberOfExpData() {
    return this->mNumberOfExpData;
}

inline u32 rAIWayPoint::Node::getExpData(u32 index) {
    if (index < this->mNumberOfExpData) {
        return this->mpExpData[index];
    } else {
        return 0;
    }
}

inline void* rAIWayPoint::Link::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIWayPoint::Link::Link() {
    this->mpAttribute = nullptr;
    this->mSize = 0.0f;
    this->mHeight = 0.0f;
    this->mNoMemFree = false;
    this->mNumberOfAttribute = 0;
    this->mID = 0;
    this->mCost = 0.0f;
}

inline u32 rAIWayPoint::Link::getNumberOfAttribute() {
    return this->mNumberOfAttribute;
}

inline u32 rAIWayPoint::Link::getAttribute(u32 index) {
    if (index < this->mNumberOfAttribute) {
        return this->mpAttribute[index];
    } else {
        return 0;
    }
}

inline void rAIWayPoint::Link::setAttribute(u32 attr, u32 index) {
    if (index < this->mNumberOfAttribute) {
        this->mpAttribute[index] = attr;
    }
}

inline void* rAIWayPoint::Group::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIWayPoint::Group::Group() {
    this->mNumberOfNode = 0;
    this->mpNodeIndex = nullptr;
    this->mNoMemFree = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline f32 rAIWayPoint::Link::getCost() {
    // unproven
    return mCost;
}

inline u32 rAIWayPoint::Link::getID() {
    // unproven
    return mID;
}

inline void rAIWayPoint::Link::setCost(f32 cost) {
    // unproven
    mCost = cost;
}

inline void rAIWayPoint::Link::setID(u32 id) {
    // unproven
    mID = id;
}

inline MtAllocator* rAIWayPoint::Node::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* rAIWayPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPoint::DTI)->memAlloc(sz, align, ::rAIWayPoint::DTI.::MtDTI::mID);
}

inline void rAIWayPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPoint::DTI)->memFree(p_addr);
}

inline void* rAIWayPoint::Node::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Node::DTI)->memAlloc(sz, align, ::rAIWayPoint::Node::DTI.::MtDTI::mID);
}

inline void rAIWayPoint::Node::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Node::DTI)->memFree(p_addr);
}

inline rAIWayPoint::Node::Node() {
    this->mpGeometry = nullptr;
    this->mType = 0;
    this->mNumberOfLink = 0;
    this->mID = 0;
    this->mNumberOfAttribute = 0;
    this->mpLink = nullptr;
    this->mpAttribute = nullptr;
    this->mPos.x = ::MtVector3::Zero.x;
    this->mPos.y = ::MtVector3::Zero.y;
    this->mPos.z = ::MtVector3::Zero.z;
    this->mPos.pad_ = 0.0f;
    this->mNumberOfExpData = 0;
    this->mpExpData = nullptr;
    this->mNumberOfLink_Legacy = 0;
    this->mpLink_Legacy = nullptr;
    this->mNoMemFree = false;
}

inline void* rAIWayPoint::Link::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Link::DTI)->memAlloc(sz, align, ::rAIWayPoint::Link::DTI.::MtDTI::mID);
}

inline void rAIWayPoint::Link::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Link::DTI)->memFree(p_addr);
}

inline void* rAIWayPoint::Group::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Group::DTI)->memAlloc(sz, align, ::rAIWayPoint::Group::DTI.::MtDTI::mID);
}

inline void rAIWayPoint::Group::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIWayPoint::Group::DTI)->memFree(p_addr);
}
