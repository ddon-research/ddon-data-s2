#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;

// Declarations
class cLayoutPreset;
class rLayoutPreset;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cLayoutPreset : public MtObject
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
    cLayoutPreset();
    virtual ~cLayoutPreset();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
public:
    MtString mKeyword;  // offset: 0x8
    u32 mCtrlType;  // offset: 0x10
    u32 mID;  // offset: 0x14
    static MyDTI DTI;
    static const u16 DATA_VERSION = 5;
};

class rLayoutPreset : public rTbl2<cLayoutPreset>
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
    virtual bool loadData(MtDataReader& in, cLayoutPreset* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cLayoutPreset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cLayoutPreset::cLayoutPreset() {
    this->mCtrlType = 255;
    this->mID = 0;
}

inline cLayoutPreset::~cLayoutPreset() {
}

inline void* rLayoutPreset::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cLayoutPreset::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLayoutPreset::DTI)->memFree(p_addr);
}

inline void* cLayoutPreset::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLayoutPreset::DTI)->memAlloc(sz, align, ::cLayoutPreset::DTI.::MtDTI::getID());
}

inline void rLayoutPreset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rLayoutPreset::DTI)->memFree(p_addr);
}

inline void* cLayoutPreset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cLayoutPreset::DTI)->memAlloc(sz, align, ::cLayoutPreset::DTI.::MtDTI::getID());
}

inline void cLayoutPreset::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cLayoutPreset::DTI)->memFree(p_addr);
}

inline void* rLayoutPreset::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rLayoutPreset::DTI)->memAlloc(sz, align, ::rLayoutPreset::DTI.::MtDTI::getID());
}
