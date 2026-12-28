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
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtString;

// Declarations
class cTutorialTarget;
class rTutorialTargetList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTutorialTarget : public MtObject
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
    cTutorialTarget();
    virtual ~cTutorialTarget();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    MtString mComment;  // offset: 0x8
    MtString mDefine;  // offset: 0x10
    static MyDTI DTI;
};

class rTutorialTargetList : public rTbl2<cTutorialTarget>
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
    rTutorialTargetList();
    virtual ~rTutorialTargetList();
    virtual bool loadData(MtDataReader& r, cTutorialTarget* pData);  // vtable slot 16
    virtual bool saveData(MtDataWriter& w, cTutorialTarget* pData);  // vtable slot 22
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
private:
    static const u32 DATA_VERSION;
};

inline void* cTutorialTarget::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cTutorialTarget::~cTutorialTarget() {
}

inline void* rTutorialTargetList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rTutorialTargetList::rTutorialTargetList() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cTutorialTarget::cTutorialTarget() {
    mDefine = "TUTO_TARGET_XXXX";
}

inline MtAllocator* cTutorialTarget::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTutorialTarget::DTI);
}

inline void cTutorialTarget::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTutorialTarget::DTI)->memFree(p_addr);
}

inline void* cTutorialTarget::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cTutorialTarget::DTI.::MtDTI::getID());
}

inline void* cTutorialTarget::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cTutorialTarget::DTI)->memAlloc(sz, align, ::cTutorialTarget::DTI.::MtDTI::getID());
}

inline void cTutorialTarget::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTutorialTarget::DTI)->memFree(p_addr);
}

inline void* rTutorialTargetList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rTutorialTargetList::DTI)->memAlloc(sz, align, ::rTutorialTargetList::DTI.::MtDTI::getID());
}

inline void rTutorialTargetList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rTutorialTargetList::DTI)->memFree(p_addr);
}
