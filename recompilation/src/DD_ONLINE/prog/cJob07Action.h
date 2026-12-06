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
class cJob07Custom10WindmillSword;
class cJob07CustomBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob07CustomBase : public cHumanCustomBase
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
    cJob07CustomBase();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mJustAction;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob07Custom10WindmillSword : public cJob07CustomBase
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
    f32 mMotSpeed;  // offset: 0x44
    f32 mLoopMax;  // offset: 0x48
    u32 mLoopCnt;  // offset: 0x4c
    f32 mStartFrame;  // offset: 0x50
    f32 mSecondFrame;  // offset: 0x54
    f32 mCheckFrame;  // offset: 0x58
    bool mIsRendaSuccess;  // offset: 0x5c
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x60
public:
    static MyDTI DTI;
};

inline void* cJob07Custom10WindmillSword::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cJob07Custom10WindmillSword::getLoopMax() const {
    return static_cast<unsigned int>(static_cast<long>(this->mLoopMax));
}

inline u32 cJob07Custom10WindmillSword::getLoopCnt() const {
    return this->mLoopCnt;
}

inline void* cJob07CustomBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJob07Custom10WindmillSword::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom10WindmillSword::DTI)->memFree(p_addr);
}

inline void cJob07CustomBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07CustomBase::DTI)->memFree(p_addr);
}
