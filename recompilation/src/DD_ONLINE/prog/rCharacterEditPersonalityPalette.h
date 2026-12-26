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
class cCharacterEditPersonalityPalette;
class rCharacterEditPersonalityPalette;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cCharacterEditPersonalityPalette : public cCharacterEditPaletteBase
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
    cCharacterEditPersonalityPalette();
    virtual ~cCharacterEditPersonalityPalette() {}
public:
    u32 mUID;  // offset: 0x14
    static MyDTI DTI;
};

class rCharacterEditPersonalityPalette : public rTbl2<cCharacterEditPersonalityPalette>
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
    rCharacterEditPersonalityPalette();
    virtual ~rCharacterEditPersonalityPalette();
    virtual bool loadData(MtDataReader& r, cCharacterEditPersonalityPalette* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
public:
    static MyDTI DTI;
};

inline void* cCharacterEditPersonalityPalette::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCharacterEditPersonalityPalette::cCharacterEditPersonalityPalette() {
    this->mUID = 9999;
}

inline void* rCharacterEditPersonalityPalette::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rCharacterEditPersonalityPalette::rCharacterEditPersonalityPalette() {
}

inline rCharacterEditPersonalityPalette::~rCharacterEditPersonalityPalette() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cCharacterEditPersonalityPalette::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCharacterEditPersonalityPalette::DTI)->memFree(p_addr);
}

inline void* cCharacterEditPersonalityPalette::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCharacterEditPersonalityPalette::DTI)->memAlloc(sz, align, ::cCharacterEditPersonalityPalette::DTI.::MtDTI::getID());
}

inline void* cCharacterEditPersonalityPalette::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCharacterEditPersonalityPalette::DTI)->memAlloc(sz, align, ::cCharacterEditPersonalityPalette::DTI.::MtDTI::getID());
}

inline void cCharacterEditPersonalityPalette::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCharacterEditPersonalityPalette::DTI)->memFree(p_addr);
}

inline void* rCharacterEditPersonalityPalette::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rCharacterEditPersonalityPalette::DTI)->memAlloc(sz, align, ::rCharacterEditPersonalityPalette::DTI.::MtDTI::getID());
}

inline void rCharacterEditPersonalityPalette::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rCharacterEditPersonalityPalette::DTI)->memFree(p_addr);
}
