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
class cJumpParam;
class rJumpParamTbl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cJumpParam : public MtObject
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
    cJumpParam();
    virtual ~cJumpParam();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool loadData(MtDataReader& in);
    bool saveData(MtDataWriter& out);
public:
    f32 mSpeedY;  // offset: 0x8
    f32 mSpeedZ;  // offset: 0xc
    f32 mGravity;  // offset: 0x10
    f32 mDampingZ;  // offset: 0x14
    f32 mAddMoveSpeedXZ;  // offset: 0x18
    bool mIsAwakening;  // offset: 0x1c
    f32 mAwakeJumpAdd;  // offset: 0x20
    MtString mComment;  // offset: 0x28
    static MyDTI DTI;
    static const u16 DATA_VERSION = 3;
};

class rJumpParamTbl : public rTbl2<cJumpParam>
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
    virtual bool loadData(MtDataReader& in, cJumpParam* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cJumpParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJumpParam::~cJumpParam() {
}

inline void* rJumpParamTbl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJumpParam::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJumpParam::DTI)->memFree(p_addr);
}

inline void* cJumpParam::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJumpParam::DTI)->memAlloc(sz, align, ::cJumpParam::DTI.::MtDTI::getID());
}

inline void rJumpParamTbl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rJumpParamTbl::DTI)->memFree(p_addr);
}

inline void* cJumpParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJumpParam::DTI)->memAlloc(sz, align, ::cJumpParam::DTI.::MtDTI::getID());
}

inline void cJumpParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJumpParam::DTI)->memFree(p_addr);
}

inline void* rJumpParamTbl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rJumpParamTbl::DTI)->memAlloc(sz, align, ::rJumpParamTbl::DTI.::MtDTI::getID());
}
