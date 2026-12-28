#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtString.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtDataWriter;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtString;
class MtUI;

// Declarations
class rMetaSet;
class rMetaSetXml;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class rMetaSet : public cResource
{
public:
    class MyDTI;
    struct NativeObjectData;
    struct NativePropertyData;
    struct Header;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct NativeObjectData
    {
    public:
        union
        {
        public:
            u32 mAutoCreation;  // offset: 0x0
            u32 mClassName;  // offset: 0x0
        };  // offset: 0x0
        u32 mID;  // offset: 0x4
        u32 mGroup;  // offset: 0x8
        u32 mDTI;  // offset: 0xc
        u32 mMoveLine;  // offset: 0x10
        u32 mPropertyNum;  // offset: 0x14
        u32 mInnerClassNum;  // offset: 0x18
    };
public:
    struct NativePropertyData
    {
    public:
        u32 mNameHashCode;  // offset: 0x0
        u32 mType;  // offset: 0x4
        u32 mCount;  // offset: 0x8
        u32 mDataSize;  // offset: 0xc
    };
public:
    struct Header
    {
    public:
        s32 mMagic;  // offset: 0x0
        s32 mVersion;  // offset: 0x4
        u32 mObjectNum;  // offset: 0x8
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
    rMetaSet();
    virtual ~rMetaSet();
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    u32 getObjectNum() const;
    virtual void createAllObject(MtArray* ppool);  // vtable slot 16
    virtual MtObject* createObjectByID(u32 id, bool add_sunit);  // vtable slot 17
    virtual void createObjectByGroup(MtArray* parray, u32 group, bool add_sunit);  // vtable slot 18
private:
    MtObject* createObject(NativeObjectData* pod);
    void initObject(MtObject* pobj, NativeObjectData* pod, MtArray* ppool);
    void initProperty(MtPropertyList* plist, NativePropertyData* ppd, MtArray* ppool);
private:
    void* mpRawData;  // offset: 0x70
    u32 mObjectNum;  // offset: 0x78
    u32 mDataSize;  // offset: 0x7c
public:
    static MyDTI DTI;
protected:
    static const s32 NativeFileMagic = 542397261;
    static const s32 NativeFileVersion = 0;
};

class rMetaSetXml : public rMetaSet
{
public:
    class MyDTI;
    class ObjectData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ObjectData : public MtObject
    {
        friend class rMetaSetXml;
    public:
        class MyDTI;
        struct PropertyID;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct PropertyID : public MtObject
        {
        public:
            PropertyID();
            PropertyID(rMetaSetXml::ObjectData* pobj, MtProperty::TYPE type, MT_CTSTR name);
            virtual ~PropertyID();
            static void* operator new(size_t s);
            static void* operator new[](size_t);
            static void operator delete(void* pObj);
            static void operator delete[](void*);
        public:
            rMetaSetXml::ObjectData* mpObjectData;  // offset: 0x8
            MtProperty::TYPE mType;  // offset: 0x10
            MtString mName;  // offset: 0x18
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
        ObjectData();
        ObjectData(MtObject* pobj, u32 management_no);
        ObjectData(rMetaSetXml::ObjectData* pcd);
        virtual ~ObjectData();
        void initPropertyID();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        u32 getManagementNo() const;
        bool getAutoCreation() const;
        u32 getID() const;
        u32 getGroup() const;
        const MtDTI* getObjectDTI() const;
        u32 getMoveLine() const;
        MT_CTSTR getComment() const;
        MtArray* getInnerClass();
        MtArray* getPropertyID();
        MT_CTSTR getClassName() const;
        MtObject* getObject() const;
        void setManagementNo(u32 no);
        void setID(u32 id);
        void setGroup(u32 group);
        void setMoveLine(u32 line);
        void setObject(MtObject* pobj);
        void syncObject();
        void writebackObject();
        void setObjectPool(MtArray* ppool);
        MtArray& getInitPropertyList();
        void addInitProperty(MtProperty* pp);
        void removeInitProperty(u32 remove_index);
        void clearInitPropertyList();
        bool findInitProperty(const MtProperty& prop);
        void apply(MtObject* pobj);
        void createObjectProperty(MtPropertyList& all);
    private:
        void init();
        void copyInitPropertyList(rMetaSetXml::ObjectData* pcd);
        MT_CTSTR getDTIName() const;
        void setDTIName(const MtString&);
    private:
        u32 mManagementNo;  // offset: 0x8
        bool mAutoCreation;  // offset: 0xc
        u32 mID;  // offset: 0x10
        u32 mGroup;  // offset: 0x14
        u32 mDTI;  // offset: 0x18
        u32 mMoveLine;  // offset: 0x1c
        MtArray mInitPropertyList;  // offset: 0x20
        MtString mComment;  // offset: 0x40
        MtObject* mpObject;  // offset: 0x48
        MtArray* mpObjectPool;  // offset: 0x50
        MtArray mInnerClass;  // offset: 0x58
        MtString mClassName;  // offset: 0x78
        u32 mClassIndex;  // offset: 0x80
        MtArray mPropertyID;  // offset: 0x88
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
    rMetaSetXml();
    virtual ~rMetaSetXml();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual bool convert(MtStream& out);  // vtable slot 13
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual void createAllObject(MtArray* ppool);  // vtable slot 16
    virtual MtObject* createObjectByID(u32 id, bool add_sunit);  // vtable slot 17
    virtual void createObjectByGroup(MtArray* parray, u32 group, bool add_sunit);  // vtable slot 18
    MtArray* getObjectArray();
    MtArray* getObjectList();
    ObjectData* addObjectData(MtObject* pobj);
    void removeObjectData(u32 management_no);
    void clearObjectData();
    ObjectData* findObjectData(u32 management_no) const;
    ObjectData* findObjectDataByID(u32 id) const;
    void setObjectPool(MtArray* ppool);
private:
    void convertObject(MtDataWriter& w, ObjectData* pobj, bool root_class);
private:
    u32 mObjectDataCount;  // offset: 0x80
    MtArray mObjectArray;  // offset: 0x88
    MtArray mObjectList;  // offset: 0xa8
    MtArray* mpObjectPool;  // offset: 0xc8
public:
    static MyDTI DTI;
};

inline void* rMetaSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rMetaSet::rMetaSet() {
    this->::cResource::mAttr = 18;
    this->mObjectNum = 0;
    this->mDataSize = 0;
    this->mpRawData = nullptr;
}

inline void* rMetaSetXml::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rMetaSetXml::ObjectData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rMetaSetXml::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rMetaSetXml::DTI);
}

inline MtArray* rMetaSetXml::getObjectArray() {
    return &mObjectArray;
}

inline MtAllocator* rMetaSetXml::ObjectData::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rMetaSetXml::ObjectData::DTI);
}

inline bool rMetaSetXml::ObjectData::getAutoCreation() const {
    return mAutoCreation;
}

inline u32 rMetaSetXml::ObjectData::getManagementNo() const {
    return mManagementNo;
}

inline rMetaSetXml::ObjectData::PropertyID::PropertyID(rMetaSetXml::ObjectData* pobj, MtProperty::TYPE type, MT_CTSTR name) : mpObjectData(pobj), mType(type), mName(name) {
    // unproven
}

inline void* rMetaSetXml::ObjectData::PropertyID::operator new(size_t s) {
    // unproven
    return MtMemory::mpAllocatorType[12]->memAlloc(s, 16);
}

inline void* rMetaSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rMetaSet::DTI)->memAlloc(sz, align, ::rMetaSet::DTI.::MtDTI::mID);
}

inline void rMetaSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMetaSet::DTI)->memFree(p_addr);
}

inline void rMetaSetXml::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMetaSetXml::DTI)->memFree(p_addr);
}

inline void rMetaSetXml::ObjectData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rMetaSetXml::ObjectData::DTI)->memFree(p_addr);
}

inline void rMetaSetXml::ObjectData::PropertyID::operator delete(void* pObj) {
    ::MtMemory::mpAllocatorType[12]->memFree(pObj);
}
