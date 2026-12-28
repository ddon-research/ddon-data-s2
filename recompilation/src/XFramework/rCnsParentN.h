#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "rConstraint.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;
class uCnsParentN;

// Declarations
class rCnsParentN;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class rCnsParentN : public rConstraint
{
    friend class uCnsParentN;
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
        u32 jointNum;  // offset: 0x0
        u32 attr;  // offset: 0x4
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
    rCnsParentN();
    virtual ~rCnsParentN();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void clear();  // vtable slot 15
protected:
    Data mData;  // offset: 0x78
    u8* mpJointNo;  // offset: 0x80
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsParentN::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsParentN::rCnsParentN() : mData() {
    this->::cResource::mAttr = 16;
    this->mpJointNo = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rCnsParentN::getAllocator() {
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* rCnsParentN::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsParentN::DTI)->memAlloc(sz, align, ::rCnsParentN::DTI.::MtDTI::mID);
}

inline void rCnsParentN::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsParentN::DTI)->memFree(p_addr);
}
