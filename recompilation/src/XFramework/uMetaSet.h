#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class rMetaSet;

// Declarations
class uMetaSet;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uMetaSet : public cUnit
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
    public:
        enum TYPE
        {
            TYPE_UNIT = 0,
            TYPE_OTHER = 1,
        };
    public:
        ObjectData(MtObject* pobj);
        virtual ~ObjectData();
        static void* operator new(size_t s);
        static void* operator new[](size_t);
        static void operator delete(void* pObj);
        static void operator delete[](void*);
    public:
        MtObject* mpObject;  // offset: 0x8
        u32 mObjectType;  // offset: 0x10
        u32 mManagementNo;  // offset: 0x14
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
    uMetaSet();
    virtual ~uMetaSet();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    MtObject* createObjectByID(u32 id, bool add_sunit);
    void createObjectByGroup(MtArray* parray, u32 group, bool add_sunit);
    void applyProperty(MtObject* pobj, u32 id);
private:
    void createAllObject();
    void deleteAllObject();
    u32 addObject(const MtDTI* pdti);
    u32 addObject(MtObject* pobj, u32 management_no);
    void removeObject(u32 management_no);
    void setResource(rMetaSet* pres);
    rMetaSet* getResource();
    void update();
    bool removeExtraObject();
    bool addMissingObject();
    static bool sortFunc(const MtObject* pa, const MtObject* pb, u32);
    void applyResource();
    void deleteNoUnitObject();
    void updateObjectPool();
private:
    rMetaSet* mpResource;  // offset: 0x48
    MtArray mObjectArray;  // offset: 0x50
    MtArray mObjectPool;  // offset: 0x70
public:
    static MyDTI DTI;
};

inline void* uMetaSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uMetaSet::uMetaSet() {
    this->::cUnit::mDrawMode = 1;
    this->mpResource = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uMetaSet::ObjectData::operator new(size_t s) {
    // unproven
    return ::MtMemory::mpAllocatorType[12]->memAlloc(s, 16);
}

inline void* uMetaSet::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uMetaSet::DTI)->memAlloc(sz, align, ::uMetaSet::DTI.::MtDTI::mID);
}

inline void uMetaSet::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMetaSet::DTI)->memFree(p_addr);
}

inline void uMetaSet::ObjectData::operator delete(void* pObj) {
    ::MtMemory::mpAllocatorType[12]->memFree(pObj);
}
