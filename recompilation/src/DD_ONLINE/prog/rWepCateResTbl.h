#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cResPath.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;
class MtString;
class rEffectProvider;
class rSoundRequest;

// Declarations
class cWepCateResTbl;
class rWepCateResTbl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cWepCateResTbl : public MtObject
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
    cWepCateResTbl();
    virtual ~cWepCateResTbl();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    u32 getCategoryId();
    MT_CTSTR getArcTag();
    u64 getEffcResId();
    u64 getSndResId();
public:
    u32 mCategory;  // offset: 0x8
    MtString mComment;  // offset: 0x10
    MtString mArcTag;  // offset: 0x18
    cResPath<rEffectProvider> mpEffRes;  // offset: 0x20
    cResPath<rSoundRequest> mpSndRes;  // offset: 0x28
    static MyDTI DTI;
    static const u32 DATA_VERSION = 1;
};

class rWepCateResTbl : public rTbl2<cWepCateResTbl>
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
    virtual bool loadData(MtDataReader& in, cWepCateResTbl* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cWepCateResTbl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cWepCateResTbl::~cWepCateResTbl() {
}

inline void* rWepCateResTbl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cWepCateResTbl::cWepCateResTbl() {
    mCategory = 0;
    mArcTag = nullptr;
    mComment = nullptr;
}

inline MtAllocator* cWepCateResTbl::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cWepCateResTbl::DTI);
}

inline void cWepCateResTbl::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWepCateResTbl::DTI)->memFree(p_addr);
}

inline void* cWepCateResTbl::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWepCateResTbl::DTI)->memAlloc(sz, align, ::cWepCateResTbl::DTI.::MtDTI::getID());
}

inline void* cWepCateResTbl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWepCateResTbl::DTI)->memAlloc(sz, align, ::cWepCateResTbl::DTI.::MtDTI::getID());
}

inline void cWepCateResTbl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWepCateResTbl::DTI)->memFree(p_addr);
}

inline void* rWepCateResTbl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rWepCateResTbl::DTI)->memAlloc(sz, align, ::rWepCateResTbl::DTI.::MtDTI::getID());
}

inline void rWepCateResTbl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rWepCateResTbl::DTI)->memFree(p_addr);
}
