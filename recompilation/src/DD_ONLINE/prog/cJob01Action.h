#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cHumanAction.h"
#include "cpInput.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class cJob01Custom05;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob01Custom05 : public cHumanCustomBase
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
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x48
    u32 mLoopMax;  // offset: 0x50
    u32 mLoopCnt;  // offset: 0x54
    f32 mStartFrame;  // offset: 0x58
    f32 mSecondFrame;  // offset: 0x5c
    f32 mCheckFrame;  // offset: 0x60
    f32 mMotSpeed;  // offset: 0x64
    s32 mMotionNo;  // offset: 0x68
    bool mIsRendaSuccess;  // offset: 0x6c
public:
    static MyDTI DTI;
};

inline void* cJob01Custom05::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cJob01Custom05::getLoopMax() const {
    return this->mLoopMax;
}

inline u32 cJob01Custom05::getLoopCnt() const {
    return this->mLoopCnt;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* cJob01Custom05::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob01Custom05::DTI)->memAlloc(sz, align, ::cJob01Custom05::DTI.::MtDTI::getID());
}

inline void cJob01Custom05::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob01Custom05::DTI)->memFree(p_addr);
}
