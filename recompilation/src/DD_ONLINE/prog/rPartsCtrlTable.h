#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;

// Declarations
class cPartsCtrlTable;
class rPartsCtrlTable;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cPartsCtrlTable : public MtObject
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
    cPartsCtrlTable();
    virtual ~cPartsCtrlTable() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool isPartsDisp(u32 no) const;
    void setPartsDisp(bool disp, u32 no);
    u32 getPartsNum();
    void setPartsNum(u32);
public:
    s32 mPartsKeyNo;  // offset: 0x8
    u32 mPartsDisp[16];  // offset: 0xc
    static MyDTI DTI;
    static const u16 DATA_VERSION = 256;
};

class rPartsCtrlTable : public rTbl2<cPartsCtrlTable>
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
    virtual bool loadData(MtDataReader& in, cPartsCtrlTable* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cPartsCtrlTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cPartsCtrlTable::cPartsCtrlTable() {
    this->mPartsDisp[14] = 0;
    this->mPartsDisp[15] = 0;
    this->mPartsDisp[12] = 0;
    this->mPartsDisp[13] = 0;
    this->mPartsDisp[10] = 0;
    this->mPartsDisp[11] = 0;
    this->mPartsDisp[8] = 0;
    this->mPartsDisp[9] = 0;
    this->mPartsDisp[6] = 0;
    this->mPartsDisp[7] = 0;
    this->mPartsDisp[4] = 0;
    this->mPartsDisp[5] = 0;
    this->mPartsDisp[2] = 0;
    this->mPartsDisp[3] = 0;
    this->mPartsDisp[0] = 0;
    this->mPartsDisp[1] = 0;
    this->mPartsKeyNo = -1;
}

inline u32 cPartsCtrlTable::getPartsNum() {
    return 128;
}

inline void* rPartsCtrlTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

__attribute__((used)) inline bool cPartsCtrlTable::isPartsDisp(u32 no) const {
    return (mPartsDisp[no / 32] & (1U << (no % 32))) != 0;
}

inline void cPartsCtrlTable::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cPartsCtrlTable::DTI)->memFree(p_addr);
}

inline void* cPartsCtrlTable::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cPartsCtrlTable::DTI)->memAlloc(sz, align, ::cPartsCtrlTable::DTI.::MtDTI::getID());
}

inline void* cPartsCtrlTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cPartsCtrlTable::DTI)->memAlloc(sz, align, ::cPartsCtrlTable::DTI.::MtDTI::getID());
}

inline void cPartsCtrlTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cPartsCtrlTable::DTI)->memFree(p_addr);
}

inline void* rPartsCtrlTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rPartsCtrlTable::DTI)->memAlloc(sz, align, ::rPartsCtrlTable::DTI.::MtDTI::getID());
}

inline void rPartsCtrlTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rPartsCtrlTable::DTI)->memFree(p_addr);
}
