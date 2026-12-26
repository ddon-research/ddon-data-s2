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
class uConstraint;

// Declarations
class rCnsScaleNormalize;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class rCnsScaleNormalize : public rConstraint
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
    rCnsScaleNormalize();
    virtual ~rCnsScaleNormalize();
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual void copyUnitProperty(uConstraint* pSrcUnit);  // vtable slot 16
protected:
    u32 mJointNo;  // offset: 0x78
public:
    static MyDTI DTI;
    static const u32 DATA_VERSION = 0;
};

inline void* rCnsScaleNormalize::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCnsScaleNormalize::rCnsScaleNormalize() {
    this->::cResource::mAttr = 16;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* rCnsScaleNormalize::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCnsScaleNormalize::DTI)->memAlloc(sz, align, ::rCnsScaleNormalize::DTI.::MtDTI::mID);
}

inline void rCnsScaleNormalize::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCnsScaleNormalize::DTI)->memFree(p_addr);
}
