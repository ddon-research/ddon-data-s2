#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtGeometry;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtString;
class MtUI;

// Declarations
class rAIPathBase;
class rAIPathBaseXml;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rAIPathBase : public cResource
{
public:
    class MyDTI;
    class HierarchyArea;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class HierarchyArea : public MtObject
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
        HierarchyArea();
        virtual ~HierarchyArea();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void setName(MT_CTSTR str);
        MT_CTSTR getName();
        u32 getNameLength();
        void setNumberOfGeometry(u32 n);
        u32 getNumberOfGeometry();
        void setGeometry(MtGeometry* geom, u32 index);
        MtGeometry* getGeometry(u32 index);
        void setElement(u32 min, u32 max);
        u32 getFirst();
        u32 getLast();
        void setID(u32 id);
        u32 getID();
        void setAttribute(u32 attr);
        u32 getAttribute();
        void setParent(u32 id);
        u32 getParent();
        void addChild(u32 id);
        void setChild(u32 id, u32 index);
        s32 getChild(u32 id);
        void setNumberOfChild(u32 size);
        u32 getNumberOfChild();
        void removeChild(u32 id);
        void removeChild();
        void addLink(u32 id);
        void setLink(u32 id, u32 index);
        s32 getLink(u32 id);
        void setNumberOfLink(u32 size);
        u32 getNumberOfLink();
        void removeLink(u32 id);
        void removeLink();
        rAIPathBase::HierarchyArea* copy();
        void setNumberOfChildResize(u32 size);
    protected:
        MtString mName;  // offset: 0x8

        friend class rAIPathBase;
        u8 mNumberOfGeometry;  // offset: 0x10
        MtGeometry* * mpGeometryList;  // offset: 0x18
        u16 mID;  // offset: 0x20
        u16 mFirstIndex;  // offset: 0x22
        u16 mLastIndex;  // offset: 0x24
        u32 mAttribute;  // offset: 0x28
        s16 mParentID;  // offset: 0x2c
        u8* mpChild;  // offset: 0x30
        u8 mNumberOfChild;  // offset: 0x38
        u8* mpLink;  // offset: 0x40
        u8 mNumberOfLink;  // offset: 0x48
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
    rAIPathBase();
    virtual ~rAIPathBase();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void save(MtDataWriter* w);
    void load(MtDataReader* r);
    void setNumberOfArea(u32 size);
    u32 getNumberOfArea();
    void addArea(HierarchyArea* area);
    void setArea(HierarchyArea* area, u32 index);
    HierarchyArea* getArea(u32 index);
    HierarchyArea* getRootArea();
    void removeArea(u32 id);
    void removeArea();
    u32 getNumberOfAreaChild();
    u32 getNumberOfAreaLink();
    void setNumberOfAreaResize(u32 size);
protected:
    HierarchyArea* * mpHierarchyArea;  // offset: 0x70
    u16 mNumberOfArea;  // offset: 0x78
    u16 mNumberOfTotalAreaChild;  // offset: 0x7a
    u16 mNumberOfTotalAreaLink;  // offset: 0x7c
public:
    static MyDTI DTI;
};

class rAIPathBaseXml : public rAIPathBase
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
    rAIPathBaseXml();
    virtual ~rAIPathBaseXml();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool load(MtStream& in);  // vtable slot 11
public:
    static MyDTI DTI;
};

inline void* rAIPathBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rAIPathBase::getNumberOfArea() {
    return this->mNumberOfArea;
}

inline void* rAIPathBase::HierarchyArea::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 rAIPathBase::HierarchyArea::getNumberOfGeometry() {
    return this->mNumberOfGeometry;
}

inline void rAIPathBase::HierarchyArea::setGeometry(MtGeometry* geom, u32 index) {
    if (index < this->mNumberOfGeometry) {
        this->mpGeometryList[index] = geom;
    }
}

inline MtGeometry* rAIPathBase::HierarchyArea::getGeometry(u32 index) {
    if (index < this->mNumberOfGeometry) {
        return this->mpGeometryList[index];
    } else {
        return nullptr;
    }
}

inline u32 rAIPathBase::HierarchyArea::getNumberOfChild() {
    return this->mNumberOfChild;
}

inline u32 rAIPathBase::HierarchyArea::getNumberOfLink() {
    return this->mNumberOfLink;
}

inline void* rAIPathBaseXml::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rAIPathBase::HierarchyArea::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIPathBase::HierarchyArea::DTI);
}

inline MtAllocator* rAIPathBaseXml::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rAIPathBaseXml::DTI);
}

inline rAIPathBaseXml::rAIPathBaseXml() {
    setAttribute(ATTR_INTERMEDIATE);
}

inline void* rAIPathBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIPathBase::DTI)->memAlloc(sz, align, ::rAIPathBase::DTI.::MtDTI::mID);
}

inline void rAIPathBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIPathBase::DTI)->memFree(p_addr);
}

inline void rAIPathBase::HierarchyArea::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIPathBase::HierarchyArea::DTI)->memFree(p_addr);
}

inline void rAIPathBaseXml::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIPathBaseXml::DTI)->memFree(p_addr);
}
