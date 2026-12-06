#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cHumanAction.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cJob02AttackL;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob02AttackL : public cHumanActBase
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    u32 getLoopMax() const;
    u32 getLoopCnt() const;
private:
    u32 mLoopMax;  // offset: 0x44
    u32 mLoopCount;  // offset: 0x48
    u32 mLoopType;  // offset: 0x4c
    f32 mMotSpeed;  // offset: 0x50
    bool mIsSpeedUp;  // offset: 0x54
    bool mIsGrowUp;  // offset: 0x55
    s32 mSeqCnt;  // offset: 0x58
public:
    static MyDTI DTI;
};

inline void* cJob02AttackL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cJob02AttackL::getLoopMax() const {
    return this->mLoopMax;
}

inline u32 cJob02AttackL::getLoopCnt() const {
    return this->mLoopCount;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cJob02AttackL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob02AttackL::DTI)->memAlloc(sz, align, ::cJob02AttackL::DTI.::MtDTI::getID());
}

inline void cJob02AttackL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob02AttackL::DTI)->memFree(p_addr);
}
