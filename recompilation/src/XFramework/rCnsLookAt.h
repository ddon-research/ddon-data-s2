#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "rConstraint.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat3;
class MtObject;
class MtPropertyList;
class MtStream;
class uCnsLookAt;

// Declarations
class rCnsLookAt;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rCnsLookAt : public rConstraint
{
    friend class uCnsLookAt;
public:
    class MyDTI;
    struct Data;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Data
    {
    public:
        u8 dir;  // offset: 0x0
        u8 up;  // offset: 0x1
        u8 jointNo;  // offset: 0x2
        u8 targetJointNo;  // offset: 0x3
        MtFloat3 targetPos;  // offset: 0x4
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
    rCnsLookAt();
    virtual ~rCnsLookAt();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
protected:
    Data mData;  // offset: 0x78
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsLookAt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsLookAt::rCnsLookAt() {
    this->::cResource::mAttr = 16;
    this->mData.targetPos.y = 0.0f;
    this->mData.targetPos.z = 0.0f;
    this->mData.dir = 0;
    this->mData.up = 0;
    this->mData.jointNo = 0;
    this->mData.targetJointNo = 0;
    this->mData.targetPos.x = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsLookAt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsLookAt::DTI)->memAlloc(sz, align, ::rCnsLookAt::DTI.::MtDTI::mID);
}

inline void rCnsLookAt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsLookAt::DTI)->memFree(p_addr);
}
