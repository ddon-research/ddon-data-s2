#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "rTable.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtObject;
class MtPropertyList;
class MtStream;

// Declarations
class cRegionStatusCtrlTable;
class rRegionStatusCtrlTable;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cRegionStatusCtrlTable : public MtObject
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
    cRegionStatusCtrlTable();
    virtual ~cRegionStatusCtrlTable() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool isRegionStatusActive(u32 no) const;
    void setRegionStatusActive(bool active, u32 no);
    u32 getRegionStatusNum();
    void setRegionStatusNum(u32);
public:
    s32 mRegionStatusKeyNo;  // offset: 0x8
    u32 mRegionStatusActive[16];  // offset: 0xc
    static MyDTI DTI;
    static const u16 DATA_VERSION = 256;
};

class rRegionStatusCtrlTable : public rTable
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
    rRegionStatusCtrlTable();
    virtual const MtDTI& getDataDTI();  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u16 getDataVersion();  // vtable slot 18
    virtual bool load(MtStream& in);  // vtable slot 11
    bool loadData(MtDataReader& in);
    virtual bool save(MtStream& out);  // vtable slot 12
    bool saveData(MtDataWriter& out);
    bool loadData(MtDataReader& in, cRegionStatusCtrlTable* pData);
    bool saveData(MtDataWriter& out, cRegionStatusCtrlTable* pData);
    cRegionStatusCtrlTable* getData(u32);
    void setData(MtObject*, u32);
public:
    static MyDTI DTI;
};

inline void* cRegionStatusCtrlTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cRegionStatusCtrlTable::getRegionStatusNum() {
    return 128;
}

inline void* rRegionStatusCtrlTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"

#include <string.h>
inline cRegionStatusCtrlTable::cRegionStatusCtrlTable() {
    memset(mRegionStatusActive, 0, sizeof(mRegionStatusActive));
    mRegionStatusKeyNo = -1;
}

inline MtAllocator* cRegionStatusCtrlTable::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline bool rRegionStatusCtrlTable::loadData(MtDataReader& in, cRegionStatusCtrlTable* pData) {
    nDDOIO::readData(in, pData->mRegionStatusKeyNo);
    for (u32 i = 0; i < 16; i++) {
        nDDOIO::readData(in, pData->mRegionStatusActive[i]);
    }
    return true;
}

inline bool rRegionStatusCtrlTable::saveData(MtDataWriter& out) {
    out.writeU32(mMagic);
    out.writeU16(cRegionStatusCtrlTable::DATA_VERSION);
    out.writeU16(0);
    out.writeU32(mArray.length());
    for (u32 i = 0; i < mArray.length(); i++) {
        cRegionStatusCtrlTable* pData = static_cast<cRegionStatusCtrlTable*>(mArray[i]);
        if (pData != nullptr) {
            saveData(out, pData);
        }
    }
    return true;
}

inline bool rRegionStatusCtrlTable::saveData(MtDataWriter& out, cRegionStatusCtrlTable* pData) {
    nDDOIO::writeData(out, pData->mRegionStatusKeyNo);
    for (u32 i = 0; i < 16; i++) {
        nDDOIO::writeData(out, pData->mRegionStatusActive[i]);
    }
    return true;
}

inline void* cRegionStatusCtrlTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cRegionStatusCtrlTable::DTI)->memAlloc(sz, align, ::cRegionStatusCtrlTable::DTI.::MtDTI::getID());
}

inline void cRegionStatusCtrlTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cRegionStatusCtrlTable::DTI)->memFree(p_addr);
}

inline void* rRegionStatusCtrlTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rRegionStatusCtrlTable::DTI)->memAlloc(sz, align, ::rRegionStatusCtrlTable::DTI.::MtDTI::getID());
}

inline void rRegionStatusCtrlTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rRegionStatusCtrlTable::DTI)->memFree(p_addr);
}

inline rRegionStatusCtrlTable::rRegionStatusCtrlTable() {
    this->::cResource::setAttribute(16u);
}
