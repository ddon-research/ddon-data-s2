#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtVector3;

// Declarations
class cParabolicMoveCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cParabolicMoveCtrl : public MtObject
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
    cParabolicMoveCtrl();
    void initParabolicParam(const MtVector3& startPos, const MtVector3& targetPos, f32 heightPlus, f32 gravity);
    void updateParabolic(MtVector3& newPos, const MtVector3& oldPos, f32 deltaTime);
    bool isError() const;
    bool isEnd() const;
private:
    bool mIsEnd;  // offset: 0x8
    f32 mSpeedY;  // offset: 0xc
    MtVector3 mSpeedXZ;  // offset: 0x10
    f32 mGravity;  // offset: 0x20
    f32 mTimer;  // offset: 0x24
    bool mIsError;  // offset: 0x28
    MtVector3 mPos;  // offset: 0x30
public:
    static MyDTI DTI;
};

inline void* cParabolicMoveCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cParabolicMoveCtrl::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cParabolicMoveCtrl::DTI);
}

inline bool cParabolicMoveCtrl::isEnd() const {
    return mIsEnd;
}

inline void* cParabolicMoveCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cParabolicMoveCtrl::DTI)->memAlloc(sz, align, ::cParabolicMoveCtrl::DTI.::MtDTI::getID());
}

inline void cParabolicMoveCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParabolicMoveCtrl::DTI)->memFree(p_addr);
}
