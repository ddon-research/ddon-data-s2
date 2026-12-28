#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"
#include "../../generated/shared/nEnemy.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cEmActAirSwayedGetup;
class cEmActDown;
class cEmActJumpSwayedGetup;
class rEmDmgTimerTbl;
class uDDOModel;

// Declarations
class cpEmDmgTimer;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpEmDmgTimer : public cpComponent
{
    friend class cEmActAirSwayedGetup;
    friend class cEmActDown;
    friend class cEmActJumpSwayedGetup;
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
    cpEmDmgTimer();
    virtual ~cpEmDmgTimer();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void setResource(rEmDmgTimerTbl* pRes);
    virtual void setup();  // vtable slot 6
    virtual void updatePtr();  // vtable slot 9
    void setDownTimer(nEnemy::DMG_TIMER_TYPE type);
    void setSwayTimer(nEnemy::DMG_TIMER_TYPE type);
    void setDownTimerEx(nEnemy::DMG_TIMER_TYPE type, f32 addTime);
    void setSwayTimerEx(nEnemy::DMG_TIMER_TYPE type, f32 addTime);
    void updateDownTimer();
    void updateSwayTimer();
    bool isEndActiveDownTimer();
    bool isEndActiveSwayTimer();
private:
    f32 setTimer(nEnemy::DMG_TIMER_TYPE type);
public:
    uDDOModel* mpModel;  // offset: 0x50
private:
    rEmDmgTimerTbl* mprEmDmgTimer;  // offset: 0x58
    f32 mDownTimer;  // offset: 0x60
    f32 mSwayTimer;  // offset: 0x64
    nEnemy::DMG_TIMER_TYPE mCurrentType;  // offset: 0x68
public:
    static MyDTI DTI;
private:
    static const s32 DEFAULT_TIME_OTHER_TO_DOWN = 0;
    static const s32 DEFAULT_TIME_BLOW_TO_DOWN = 60;
    static const s32 DEFAULT_TIME_CRUSH_TO_DOWN = 150;
    static const s32 DEFAULT_TIME_TAKE_DOWN = 240;
    static const s32 DEFAULT_TIME_SWAYED = 150;
};

inline void* cpEmDmgTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rEmDmgTimerTbl.h"

inline bool cpEmDmgTimer::isEndActiveDownTimer() {
    return mDownTimer <= 0.0f;
}

inline bool cpEmDmgTimer::isEndActiveSwayTimer() {
    return mSwayTimer <= 0.0f;
}

inline f32 cpEmDmgTimer::setTimer(nEnemy::DMG_TIMER_TYPE type) {
    f32 timer = 0.0f;
    if (mprEmDmgTimer != nullptr) {
        const u32 num = mprEmDmgTimer->getDataNum();
        for (u32 i = 0; i < num; ++i) {
            const cEmDmgTimerTbl* pTbl = mprEmDmgTimer->getData(i);
            if (pTbl != nullptr && pTbl->mType == type) {
                timer = pTbl->mTimer;
                break;
            }
        }
    }
    return timer;
}

inline MtAllocator* cpEmDmgTimer::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpEmDmgTimer::DTI);
}

inline void cpEmDmgTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpEmDmgTimer::DTI)->memFree(p_addr);
}
