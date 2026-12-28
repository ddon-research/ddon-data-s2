#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "nEnemyID.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;
class cResPathBase;

// Declarations
class cEmResTable;
class rEmResTable;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cEmResTable : public MtObject
{
    friend class rEmResTable;
public:
    enum ResStatus
    {
        DATA_VERSION = 275,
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
    cEmResTable();
    MT_CTSTR getInvaridID() const;
    nEnemy::ENEMY_ID getEnemyType() const;
    u32 getEnemyID() const;
    u32 getRerleaseVer() const;
    u8 getEnvOclType() const;
    void setEnvOclType(u8);
    u8 getEnvCpeType() const;
    void setEnvCpeType(u8);
    u8 getEnvPrsType() const;
    void setEnvPrsType(u8);
    u8 getEnvThkType() const;
    void setEnvThkType(u8);
    u32 getRefResEmBaseID();
    void setRefResEmBaseID(u32);
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    u32 mDDOVersionInit;  // offset: 0x8
    u32 mDDOVersionOtherFlag;  // offset: 0xc
    u32 mEnemyID;  // offset: 0x10
    u8 mEnvOclType;  // offset: 0x14
    u8 mEnvCpeType;  // offset: 0x15
    u8 mEnvPrsType;  // offset: 0x16
    u8 mEnvThkType;  // offset: 0x17
    u32 mRefResEmBaseID;  // offset: 0x18
    cResPathBase* mRefResPathArray[122];  // offset: 0x20
public:
    static MyDTI DTI;
};

class rEmResTable : public rTbl2<cEmResTable>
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
    virtual bool loadData(MtDataReader& in, cEmResTable* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cEmResTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rEmResTable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cEmResTable::cEmResTable() {
    mEnemyID = 0xFFFFFFFF;
    mDDOVersionInit = 0;
    mDDOVersionOtherFlag = 0;
    mEnvOclType = 0;
    mEnvCpeType = 0;
    mEnvPrsType = 0;
    mEnvThkType = 0;
    mRefResEmBaseID = 0;
    for (u32 i = 0; i < 122; i++) {
        mRefResPathArray[i] = nullptr;
    }
}

inline MtAllocator* cEmResTable::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cEmResTable::DTI);
}

inline void cEmResTable::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmResTable::DTI)->memFree(p_addr);
}

inline void* cEmResTable::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cEmResTable::DTI.::MtDTI::getID());
}

inline void* cEmResTable::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEmResTable::DTI)->memAlloc(sz, align, ::cEmResTable::DTI.::MtDTI::getID());
}

inline void cEmResTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEmResTable::DTI)->memFree(p_addr);
}

inline void* rEmResTable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rEmResTable::DTI)->memAlloc(sz, align, ::rEmResTable::DTI.::MtDTI::getID());
}

inline void rEmResTable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rEmResTable::DTI)->memFree(p_addr);
}
