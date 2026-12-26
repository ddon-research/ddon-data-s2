#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cCharacterEditPaletteBase.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;

// Declarations
class cCharacterEditTalkLvPalette;
class rCharacterEditTalkLvPalette;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cCharacterEditTalkLvPalette : public cCharacterEditPaletteBase
{
public:
    enum
    {
        DATA_VERSION = 34,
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
    cCharacterEditTalkLvPalette();
    virtual ~cCharacterEditTalkLvPalette() {}
public:
    u32 mUID;  // offset: 0x14
    static MyDTI DTI;
};

class rCharacterEditTalkLvPalette : public rTbl2<cCharacterEditTalkLvPalette>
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
    rCharacterEditTalkLvPalette();
    virtual ~rCharacterEditTalkLvPalette();
    virtual bool loadData(MtDataReader& r, cCharacterEditTalkLvPalette* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
public:
    static MyDTI DTI;
};

inline void* cCharacterEditTalkLvPalette::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCharacterEditTalkLvPalette::cCharacterEditTalkLvPalette() {
    this->mUID = 9999;
}

inline void* rCharacterEditTalkLvPalette::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCharacterEditTalkLvPalette::rCharacterEditTalkLvPalette() {
}

inline rCharacterEditTalkLvPalette::~rCharacterEditTalkLvPalette() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cCharacterEditTalkLvPalette::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCharacterEditTalkLvPalette::DTI)->memFree(p_addr);
}

inline void* cCharacterEditTalkLvPalette::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCharacterEditTalkLvPalette::DTI)->memAlloc(sz, align, ::cCharacterEditTalkLvPalette::DTI.::MtDTI::getID());
}

inline void* cCharacterEditTalkLvPalette::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCharacterEditTalkLvPalette::DTI)->memAlloc(sz, align, ::cCharacterEditTalkLvPalette::DTI.::MtDTI::getID());
}

inline void cCharacterEditTalkLvPalette::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCharacterEditTalkLvPalette::DTI)->memFree(p_addr);
}

inline void* rCharacterEditTalkLvPalette::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCharacterEditTalkLvPalette::DTI)->memAlloc(sz, align, ::rCharacterEditTalkLvPalette::DTI.::MtDTI::getID());
}

inline void rCharacterEditTalkLvPalette::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCharacterEditTalkLvPalette::DTI)->memFree(p_addr);
}
