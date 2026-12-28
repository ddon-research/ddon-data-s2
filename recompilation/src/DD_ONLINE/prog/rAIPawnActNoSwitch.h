#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "nDDOUtility.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;

// Declarations
class cAIPawnActNoSwitch;
class rAIPawnActNoSwitch;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cPwActSwTypeFlag = nDDOUtility::cBitSet<6>;
using size_t = _Sizet;
using u32 = unsigned int;

class cAIPawnActNoSwitch : public MtObject
{
public:
    enum
    {
        DATA_VERSION = 5,
    };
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
    cAIPawnActNoSwitch();
    virtual ~cAIPawnActNoSwitch();
public:
    u32 mEmActNo;  // offset: 0x8
    u32 mPwActNo;  // offset: 0xc
    cPwActSwTypeFlag mTypeFlag;  // offset: 0x10
    static MyDTI DTI;
};

class rAIPawnActNoSwitch : public rTbl2<cAIPawnActNoSwitch>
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
    rAIPawnActNoSwitch();
    virtual ~rAIPawnActNoSwitch();
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
    virtual bool loadData(MtDataReader& r, cAIPawnActNoSwitch* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    const cAIPawnActNoSwitch* searchAIPawnActNoSwitch(u32 thkActNo) const;
public:
    static MyDTI DTI;
};

inline void* cAIPawnActNoSwitch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cAIPawnActNoSwitch::cAIPawnActNoSwitch() : mEmActNo(0), mPwActNo(0) {
}

inline void* rAIPawnActNoSwitch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIPawnActNoSwitch::rAIPawnActNoSwitch() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cAIPawnActNoSwitch::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void cAIPawnActNoSwitch::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIPawnActNoSwitch::DTI)->memFree(p_addr);
}

inline void* cAIPawnActNoSwitch::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIPawnActNoSwitch::DTI)->memAlloc(sz, align, ::cAIPawnActNoSwitch::DTI.::MtDTI::getID());
}

inline void* cAIPawnActNoSwitch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIPawnActNoSwitch::DTI)->memAlloc(sz, align, ::cAIPawnActNoSwitch::DTI.::MtDTI::getID());
}

inline void cAIPawnActNoSwitch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIPawnActNoSwitch::DTI)->memFree(p_addr);
}

inline void* rAIPawnActNoSwitch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIPawnActNoSwitch::DTI)->memAlloc(sz, align, ::rAIPawnActNoSwitch::DTI.::MtDTI::getID());
}

inline void rAIPawnActNoSwitch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIPawnActNoSwitch::DTI)->memFree(p_addr);
}
