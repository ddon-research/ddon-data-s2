#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cBlowShrinkInfo.h"
#include "uEm2LegL.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cBlowShrinkInfo;
class cHitInfoAfter;

// Declarations
class uEm015010;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uEm015010 : public uEm2LegL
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
    uEm015010();
    virtual ~uEm015010() {}
    virtual void setup();  // vtable slot 6
    virtual void before();  // vtable slot 196
    virtual void callbackDamageAfter_apply(cHitInfoAfter* pHitInfo);  // vtable slot 95
    void checkYoroyoroDamage(cHitInfoAfter* pHitInfo);
    void applyYoroyoroDamage(cHitInfoAfter* pHitInfo);
    bool callbackYoroyoro(cHitInfoAfter* pHitInfo);
    void resetYoroyoro();
    void initYoroyoro();
    void setIsCalcYoroyoro(bool flg);
    virtual void makeBlowShrinkDefenceInfo(cHitInfoAfter* pHitInfo);  // vtable slot 154
    bool isYoroyoro() const;
protected:
    cBlowShrinkInfo mYoroyoroInfo;  // offset: 0x5cb8
    bool mCalcYoroyoro;  // offset: 0x5cf0
public:
    static MyDTI DTI;
};

inline void* uEm015010::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uEm015010::uEm015010() {
    this->mCalcYoroyoro = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uEm015010::setIsCalcYoroyoro(bool flg) {
    mCalcYoroyoro = flg;
}

inline void* uEm015010::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uEm015010::DTI)->memAlloc(sz, align, ::uEm015010::DTI.::MtDTI::getID());
}

inline void uEm015010::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uEm015010::DTI)->memFree(p_addr);
}
