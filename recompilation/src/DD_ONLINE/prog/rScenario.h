#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"

// Forward declarations
class AreaHitShape;
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class cScenarioArg;
class cScenarioParam;

// Declarations
class cScenarioData;
class rScenario;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cScenarioData : public MtObject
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
    cScenarioData();
    virtual ~cScenarioData();
    void release();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cScenarioParam* getParam();
    AreaHitShape* getShape();
    cScenarioArg* getArg();
public:
    cScenarioParam* mpParam;  // offset: 0x8
    AreaHitShape* mpShape;  // offset: 0x10
    cScenarioArg* mpArg;  // offset: 0x18
    s32 mIndex;  // offset: 0x20
    static MyDTI DTI;
};

class rScenario : public cResource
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
    rScenario();
    virtual ~rScenario();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MT_CTSTR getName() const;  // vtable slot 16
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
public:
    MtArray mArray;  // offset: 0x70
    static MyDTI DTI;
    static MT_CTSTR mSubExt[4];
};

inline void* cScenarioData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cScenarioData::cScenarioData() {
    this->mpArg = nullptr;
    this->mpShape = nullptr;
    this->mpParam = nullptr;
    this->mIndex = -1;
}

inline AreaHitShape* cScenarioData::getShape() {
    return this->mpShape;
}

inline cScenarioArg* cScenarioData::getArg() {
    return this->mpArg;
}

inline void* rScenario::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cScenarioParam* cScenarioData::getParam() {
    return this->mpParam;
}

inline void* cScenarioData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cScenarioData::DTI)->memAlloc(sz, align, ::cScenarioData::DTI.::MtDTI::getID());
}

inline void cScenarioData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cScenarioData::DTI)->memFree(p_addr);
}

inline void* rScenario::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rScenario::DTI)->memAlloc(sz, align, ::rScenario::DTI.::MtDTI::getID());
}

inline void rScenario::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rScenario::DTI)->memFree(p_addr);
}

inline rScenario::rScenario() {
    this->::cResource::setAttribute(18u);
}
