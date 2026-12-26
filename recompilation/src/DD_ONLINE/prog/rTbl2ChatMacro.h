#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtPropertyList;
class MtString;

// Declarations
class cTbl2ChatMacro;
class rTbl2ChatMacro;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cTbl2ChatMacro : public MtObject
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
    cTbl2ChatMacro();
    virtual ~cTbl2ChatMacro();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void copy(cTbl2ChatMacro* pSrc);  // vtable slot 6
public:
    MtString mMacro;  // offset: 0x8
    u32 mCmdId;  // offset: 0x10
    u32 mHelpMsgId;  // offset: 0x14
    static MyDTI DTI;
    static const u16 DATA_VERSION = 256;
};

class rTbl2ChatMacro : public rTbl2<cTbl2ChatMacro>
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
    virtual bool loadData(MtDataReader& in, cTbl2ChatMacro* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cTbl2ChatMacro::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cTbl2ChatMacro::cTbl2ChatMacro() {
    this->mCmdId = 0;
    this->mHelpMsgId = 0;
}

inline void* rTbl2ChatMacro::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cTbl2ChatMacro::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTbl2ChatMacro::DTI)->memFree(p_addr);
}

inline void* cTbl2ChatMacro::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cTbl2ChatMacro::DTI)->memAlloc(sz, align, ::cTbl2ChatMacro::DTI.::MtDTI::getID());
}

inline void rTbl2ChatMacro::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rTbl2ChatMacro::DTI)->memFree(p_addr);
}

inline MtAllocator* cTbl2ChatMacro::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTbl2ChatMacro::DTI);
}

inline void cTbl2ChatMacro::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTbl2ChatMacro::DTI)->memFree(p_addr);
}

inline void* rTbl2ChatMacro::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rTbl2ChatMacro::DTI)->memAlloc(sz, align, ::rTbl2ChatMacro::DTI.::MtDTI::getID());
}
