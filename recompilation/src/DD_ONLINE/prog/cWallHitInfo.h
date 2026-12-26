#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class cpWallExitCtrl;

// Declarations
class cWallHitInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cWallHitInfo : public MtObject
{
    friend class cpWallExitCtrl;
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
    cWallHitInfo();
    virtual ~cWallHitInfo();
    void setResult(u32 result);
    u32 getResult() const;
    void setScrAdjustAttribute(u32 filter);
    u32 getScrAdjustAttribute() const;
private:
    u32 mResult;  // offset: 0x8
    u32 mScrAdjustAttribute;  // offset: 0xc
public:
    static MyDTI DTI;
};

inline void* cWallHitInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cWallHitInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cWallHitInfo::DTI)->memAlloc(sz, align, ::cWallHitInfo::DTI.::MtDTI::getID());
}

inline void cWallHitInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWallHitInfo::DTI)->memFree(p_addr);
}
