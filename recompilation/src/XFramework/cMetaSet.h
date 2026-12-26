#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtString.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class cResource;

// Declarations
class cMetaSetPropertyData;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cMetaSetPropertyData : public MtObject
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
    cMetaSetPropertyData();
    cMetaSetPropertyData(MtProperty* pp);
    cMetaSetPropertyData(cMetaSetPropertyData* pd);
    cMetaSetPropertyData(MT_CTSTR name, MtProperty::TYPE type, u32 count, void* pdata, u32 data_size);
    virtual ~cMetaSetPropertyData();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    MtProperty getProperty();
    MT_CTSTR getName() const;
    MtProperty::TYPE getType() const;
    void copyProperty(MtProperty* pp);
    void pasteProperty(MtProperty* pp) const;
    void setReferenceObject(MtObject* pobj);
    MtObject* getReferenceObject() const;
    void syncReferenceObject();
    void writebackReferenceObject();
    u32 getCount() const;
    void setObjectPool(MtArray* ppool);
    u32 getDataSize() const;
    const void* getData() const;
    static bool isValid(const MtProperty& prop);
private:
    void setup(MtProperty* pp);
    MT_CTSTR getString() const;
    MT_CTSTR getStringA(u32 index) const;
    void setString(const MtString& str);
    void setStringA(const MtString& str, u32 index);
    MtObject* getClass();
    MtObject* getClassA(u32 index);
    s32 getClassAS32(u32 index) const;
    void setClass(MtObject* pobj);
    void setClassA(MtObject* pobj, u32 index);
    void setClassAS32(s32 id, u32 index);
    cResource* getResource();
    cResource* getResourceA(u32 index);
    void setResource(cResource* pres);
    void setResourceA(cResource* pres, u32 index);
    void setCount(u32 c);
    void copyClassProperty(MtProperty* pp);
    void pasteClassProperty(MtProperty* pp) const;
    void copyCustomProperty(MtProperty* pp);
    void pasteCustomProperty(MtProperty* pp) const;
    template <typename T> T get() const;
    template <typename T> T getA(u32 index) const;
    template <typename T> void setNumeric(T v);
    template <typename T> void set(const T& v);
    template <typename T> void setNumericA(T v, u32 index);
    template <typename T> void setA(const T& v, u32 index);
    template <typename T> MtProperty makePropertyNumeric(MtProperty::TYPE type);
    template <typename T> MtProperty makeProperty(MtProperty::TYPE type);
private:
    MtString mName;  // offset: 0x8
    u32 mType;  // offset: 0x10
    u32 mCount;  // offset: 0x14
    void* mpData;  // offset: 0x18
    u32 mDataSize;  // offset: 0x20
    MtObject* mpObject;  // offset: 0x28
    MtArray* mpObjectPool;  // offset: 0x30
public:
    static MyDTI DTI;
};

inline void* cMetaSetPropertyData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cMetaSetPropertyData::cMetaSetPropertyData() {
    this->mDataSize = 0;
    this->mpData = nullptr;
    this->mType = 0;
    this->mCount = 0;
    this->mpObjectPool = nullptr;
    this->mpObject = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* cMetaSetPropertyData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cMetaSetPropertyData::DTI)->memAlloc(sz, align, ::cMetaSetPropertyData::DTI.::MtDTI::mID);
}

inline void cMetaSetPropertyData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cMetaSetPropertyData::DTI)->memFree(p_addr);
}
