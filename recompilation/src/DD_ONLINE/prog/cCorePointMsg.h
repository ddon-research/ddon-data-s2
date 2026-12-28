#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class cContextInstChar;
class cCorePointInfo;

// Declarations
class cCorePointMsg;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s16 = short;
using size_t = _Sizet;
using time_t = long int;
using t64 = time_t;
using u16 = unsigned short;
using u32 = unsigned int;

class cCorePointMsg : public MtObject
{
    friend class cContextInstChar;
    friend class cCorePointInfo;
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
    cCorePointMsg();
    void copy(const cCorePointMsg& msg);
    void setRegionCorePointID(u16 ID);
    u16 getRegionCorePointID() const;
    void setActiveTimer(u16 time);
    u16 getActiveTimer() const;
    void setCreatedTime(t64 time);
    t64 getCreatedTime() const;
    bool isSended() const;
    void notifySended();
    void requestErace();
    bool isEraceRequest() const;
    void setStandby(bool);
    bool isStandby() const;
private:
    s16 mRegionCorePointID;  // offset: 0x8
    s16 mActiveTimer;  // offset: 0xa
    t64 mCreatedTime;  // offset: 0x10
    bool mNetFlag;  // offset: 0x18
    bool mIsErase;  // offset: 0x19
public:
    static MyDTI DTI;
};

inline void* cCorePointMsg::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCorePointMsg::cCorePointMsg() {
    this->mRegionCorePointID = -1;
    this->mActiveTimer = -1;
    this->mCreatedTime = 0;
    this->mNetFlag = false;
    this->mIsErase = false;
}

inline t64 cCorePointMsg::getCreatedTime() const {
    return this->mCreatedTime;
}

inline bool cCorePointMsg::isSended() const {
    return this->mNetFlag;
}

inline void cCorePointMsg::notifySended() {
    this->mNetFlag = true;
}

inline void cCorePointMsg::requestErace() {
    this->mIsErase = true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtMemoryAllocator.h"

inline u16 cCorePointMsg::getActiveTimer() const {
    // unproven
    return static_cast<u16>(mActiveTimer);
}

inline u16 cCorePointMsg::getRegionCorePointID() const {
    // unproven
    return static_cast<u16>(mRegionCorePointID);
}

inline bool cCorePointMsg::isEraceRequest() const {
    return mIsErase;
}

inline void cCorePointMsg::setActiveTimer(u16 time) {
    // unproven
    mActiveTimer = time;
}

inline void cCorePointMsg::setCreatedTime(t64 time) {
    // unproven
    mCreatedTime = time;
}

inline void cCorePointMsg::setRegionCorePointID(u16 ID) {
    // unproven
    mRegionCorePointID = ID;
}

inline MtAllocator* cCorePointMsg::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCorePointMsg::DTI);
}
