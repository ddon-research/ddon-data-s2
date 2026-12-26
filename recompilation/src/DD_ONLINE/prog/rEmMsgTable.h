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
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;

// Declarations
class cEmMsgTable;
class rEmMsgTable;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cEmMsgTable : public MtObject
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
    cEmMsgTable();
    virtual ~cEmMsgTable() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
public:
    u32 mEnemyID;  // offset: 0x8
    u32 mMessageId;  // offset: 0xc
    static MyDTI DTI;
    static const u16 DATA_VERSION = 0;
};

class rEmMsgTable : public rTable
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
    rEmMsgTable();
    virtual const MtDTI& getDataDTI();  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u16 getDataVersion();  // vtable slot 18
    virtual bool load(MtStream& in);  // vtable slot 11
    bool loadData(MtDataReader& in);
    virtual bool save(MtStream& out);  // vtable slot 12
    bool saveData(MtDataWriter& out);
    bool loadData(MtDataReader& in, cEmMsgTable* pData);
    bool saveData(MtDataWriter& out, cEmMsgTable* pData);
    cEmMsgTable* getData(u32);
    void setData(MtObject*, u32);
public:
    static MyDTI DTI;
};

inline void* cEmMsgTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEmMsgTable::cEmMsgTable() {
    this->mEnemyID = 0;
    this->mMessageId = 0;
}

inline void* rEmMsgTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"

inline MtAllocator* cEmMsgTable::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline bool rEmMsgTable::loadData(MtDataReader& in, cEmMsgTable* pData) {
    nDDOIO::readData(in, pData->mEnemyID);
    nDDOIO::readData(in, pData->mMessageId);
    return true;
}

inline void* cEmMsgTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmMsgTable::DTI)->memAlloc(sz, align, ::cEmMsgTable::DTI.::MtDTI::getID());
}

inline void cEmMsgTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmMsgTable::DTI)->memFree(p_addr);
}

inline void* rEmMsgTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEmMsgTable::DTI)->memAlloc(sz, align, ::rEmMsgTable::DTI.::MtDTI::getID());
}

inline void rEmMsgTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEmMsgTable::DTI)->memFree(p_addr);
}

inline rEmMsgTable::rEmMsgTable() {
    this->::cResource::setAttribute(16u);
}
