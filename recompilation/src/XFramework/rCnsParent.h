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
class uCnsParent;

// Declarations
class rCnsParent;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class rCnsParent : public rConstraint
{
    friend class uCnsParent;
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
        u16 attr;  // offset: 0x0
        u8 jointNo;  // offset: 0x2
        u8 parentNo;  // offset: 0x3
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
    rCnsParent();
    virtual ~rCnsParent();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
protected:
    Data mData;  // offset: 0x78
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsParent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsParent::rCnsParent() {
    this->::cResource::mAttr = 16;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsParent::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsParent::DTI)->memAlloc(sz, align, ::rCnsParent::DTI.::MtDTI::mID);
}

inline void rCnsParent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsParent::DTI)->memFree(p_addr);
}
