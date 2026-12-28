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
class cDamageMsg;
class cHitInfoAfter;
class cpJob06;
class uHuman;
class uShlBase;

// Declarations
class cHitInfoAfterLocal;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cHitInfoAfterLocal : public MtObject
{
    friend class cDamageMsg;
    friend class cHitInfoAfter;
    friend class cpJob06;
    friend class uHuman;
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
    cHitInfoAfterLocal();
    void copy(const cHitInfoAfterLocal param);
    void clear();
    const MtVector3& getHitPos() const;
    void setHitPos(const MtVector3& NewValue);
    void setShlAtkPtr(uShlBase* pShlPtr);
    uShlBase* getShlAtkPtr() const;
    void setForceStop(f32 time, u8 flag);
    f32 getHitStopTime() const;
    u8 getHitStopFlag() const;
    bool isForceHitStop() const;
private:
    void setHitStopTime(f32 time);
    void setHitStopFlag(u8 flag);
    void setIsForceHitStop(bool isForce);
    const MtVector3& getHitPosPrivate() const;
    void setHitPosPrivate(const MtVector3& NewValue);
private:
    MtVector3 mHitPos;  // offset: 0x10
    uShlBase* mpShlAtkPtr;  // offset: 0x20
    f32 mHitStopTime;  // offset: 0x28
    u8 mHitStopFlag;  // offset: 0x2c
    bool mIsForceHitStop;  // offset: 0x2d
public:
    static MyDTI DTI;
};

inline void* cHitInfoAfterLocal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cHitInfoAfterLocal::isForceHitStop() const {
    return this->mIsForceHitStop;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cHitInfoAfterLocal::clear() {
    // unproven
    setHitPos(MtVector3::Zero);
    setShlAtkPtr(nullptr);
    setHitStopTime(0.0f);
    setHitStopFlag(0);
    setIsForceHitStop(false);
}

inline void cHitInfoAfterLocal::copy(const cHitInfoAfterLocal param) {
    setHitPos(param.mHitPos);
    setShlAtkPtr(param.mpShlAtkPtr);
    setHitStopTime(param.mHitStopTime);
    setHitStopFlag(param.mHitStopFlag);
    setIsForceHitStop(param.mIsForceHitStop);
}

inline const MtVector3& cHitInfoAfterLocal::getHitPos() const {
    return mHitPos;
}

inline uShlBase* cHitInfoAfterLocal::getShlAtkPtr() const {
    return mpShlAtkPtr;
}

inline void cHitInfoAfterLocal::setHitPos(const MtVector3& NewValue) {
    setHitPosPrivate(NewValue);
}

inline void cHitInfoAfterLocal::setHitPosPrivate(const MtVector3& NewValue) {
    mHitPos = NewValue;
}

inline void cHitInfoAfterLocal::setHitStopFlag(u8 flag) {
    mHitStopFlag = flag;
}

inline void cHitInfoAfterLocal::setHitStopTime(f32 time) {
    mHitStopTime = time;
}

inline void cHitInfoAfterLocal::setIsForceHitStop(bool isForce) {
    mIsForceHitStop = isForce;
}

inline void cHitInfoAfterLocal::setShlAtkPtr(uShlBase* pShlPtr) {
    mpShlAtkPtr = pShlPtr;
}

inline MtAllocator* cHitInfoAfterLocal::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHitInfoAfterLocal::DTI);
}

inline void* cHitInfoAfterLocal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHitInfoAfterLocal::DTI)->memAlloc(sz, align, ::cHitInfoAfterLocal::DTI.::MtDTI::getID());
}

inline cHitInfoAfterLocal::cHitInfoAfterLocal() {
    this->mHitPos.x = ::MtVector3::Zero.x;
    this->mHitPos.y = ::MtVector3::Zero.y;
    this->mHitPos.z = ::MtVector3::Zero.z;
    this->mHitStopFlag = 0;
    this->mIsForceHitStop = false;
    this->mHitPos.pad_ = 0.0f;
    this->mpShlAtkPtr = nullptr;
    this->mHitStopTime = 0.0f;
}
