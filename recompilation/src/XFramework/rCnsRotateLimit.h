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
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class uCnsRotateLimit;

// Declarations
class rCnsRotateLimit;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rCnsRotateLimit : public rConstraint
{
    friend class uCnsRotateLimit;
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
        u8 jointNo;  // offset: 0x0
        u8 order;  // offset: 0x1
        u8 axis;  // offset: 0x2
        u8 reserved;  // offset: 0x3
        MtFloat3 rotMax;  // offset: 0x4
        MtFloat3 rotMin;  // offset: 0x10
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
    rCnsRotateLimit();
    virtual ~rCnsRotateLimit();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
protected:
    Data mData;  // offset: 0x78
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsRotateLimit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsRotateLimit::rCnsRotateLimit() {
    this->::cResource::mAttr = 16;
    this->mData.rotMin.z = 0.0f;
    this->mData.rotMin.x = 0.0f;
    this->mData.rotMin.y = 0.0f;
    this->mData.rotMax.y = 0.0f;
    this->mData.rotMax.z = 0.0f;
    this->mData.jointNo = 0;
    this->mData.order = 0;
    this->mData.axis = 0;
    this->mData.reserved = 0;
    this->mData.rotMax.x = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsRotateLimit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsRotateLimit::DTI)->memAlloc(sz, align, ::rCnsRotateLimit::DTI.::MtDTI::mID);
}

inline void rCnsRotateLimit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsRotateLimit::DTI)->memFree(p_addr);
}
