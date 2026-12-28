#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cCharParamEnemy;
namespace cEnemyThinkName { class cEnemyThink; }
class uDDOModel;

// Declarations
class cpFlightCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpFlightCtrl : public cpComponent
{
    friend class cEnemyThinkName::cEnemyThink;
public:
    enum HOVERING_BASE_MODE
    {
        HOVERING_TARGET_BASE_MODE = 0,
        HOVERING_GROUND_BASE_MODE = 1,
    };
public:
    class MyDTI;
    class cSpeedCtrl;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSpeedCtrl : public MtObject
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
        cSpeedCtrl();
        virtual ~cSpeedCtrl();
        void reset();
        void set(f32 speed, f32 rate, f32 max, f32 min);
        void move();
        f32 getSpeed();
        f32 getRate();
        f32 getMax();
        f32 getMin();
    private:
        f32 mSpeed;  // offset: 0x8
        f32 mRate;  // offset: 0xc
        f32 mMax;  // offset: 0x10
        f32 mMin;  // offset: 0x14
    public:
        static MyDTI DTI;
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
    cpFlightCtrl();
    virtual ~cpFlightCtrl();
    virtual void setup();  // vtable slot 6
    void update();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void setCharParamEnemyFly(cCharParamEnemy* pParam);
    void setParamFlight(f32 speed, f32 rate, f32 max, f32 min);
    void setParamAltitude(f32 speed, f32 rate, f32 max, f32 min);
    void setParamCircle(f32 speed, f32 rate, f32 max, f32 min);
    bool checkAltitudeHoveringLevel(s32 level);
    void resetHoveringLevel();
    void setHoveringLevel(s32 level);
    void addHoveringLevel();
    void subHoveringLevel();
    void upHoveringLevel(s32 level);
    void downHoveringLevel(s32 level);
    void setHoveringTargetBaseMode();
    void setHoveringGroundBaseMode(f32 height);
private:
    void controlFlight();
    void controlAltitude();
    void controlCircle();
    void contextInstanceCustomWork();
public:
    uDDOModel* mpModel;  // offset: 0x50
private:
    f32 mGroundHeight;  // offset: 0x58
    s32 mHoveringLevel;  // offset: 0x5c
    s32 mHoveringLevelMax;  // offset: 0x60
    f32 mHoveringLevelRange;  // offset: 0x64
    u32 mHoveringBaseMode;  // offset: 0x68
    f32 mHoveringBaseHeight;  // offset: 0x6c
    f32 mTargetHeight;  // offset: 0x70
    bool mEnableFlight;  // offset: 0x74
    bool mEnableAltitude;  // offset: 0x75
    bool mEnableCircle;  // offset: 0x76
    f32 mBaseHoverSpeed;  // offset: 0x78
    f32 mBaseHoverAltitude[4];  // offset: 0x7c
    f32 mBaseFlySpeed;  // offset: 0x8c
    f32 mBaseFlyAltitude;  // offset: 0x90
    cSpeedCtrl mFlight;  // offset: 0x98
    cSpeedCtrl mAltitude;  // offset: 0xb0
    cSpeedCtrl mCircle;  // offset: 0xc8
public:
    static MyDTI DTI;
};

inline void* cpFlightCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpFlightCtrl::resetHoveringLevel() {
    this->mHoveringLevel = 0;
    if (this->mHoveringLevelMax <= 0) {
        this->mHoveringLevel = this->mHoveringLevelMax - 1;
    }
}

inline void cpFlightCtrl::setHoveringTargetBaseMode() {
    this->mHoveringBaseMode = 0;
}

inline void* cpFlightCtrl::cSpeedCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpFlightCtrl::cSpeedCtrl::cSpeedCtrl() {
    this->mMax = 0.0f;
    this->mMin = 0.0f;
    this->mSpeed = 0.0f;
    this->mRate = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uDDOModel.h"

#include <math.h>
inline bool cpFlightCtrl::checkAltitudeHoveringLevel(s32 level) {
    bool result = false;
    f32 targetAltitude;
    if (level < 0) {
        level = 0;
    }
    if (level >= mHoveringLevelMax) {
        level = mHoveringLevelMax - 1;
    }
    uDDOModel* pTgt = mpModel->getTarget();
    if (pTgt != nullptr && pTgt->isEnable()) {
        targetAltitude = pTgt->mWmat.m[3].y + mBaseHoverAltitude[level];
    } else {
        targetAltitude = mpModel->getTargetPos().y + mBaseHoverAltitude[level];
    }
    f32 range = targetAltitude - mpModel->mWmat.m[3].y;
    if (fabsf(range) < 50.0f) {
        result = true;
    }
    return result;
}

inline void cpFlightCtrl::controlCircle() {
    mCircle.move();
}

inline void cpFlightCtrl::controlFlight() {
    mFlight.move();
}

inline f32 cpFlightCtrl::cSpeedCtrl::getSpeed() {
    // unproven
    return mSpeed;
}

inline void cpFlightCtrl::cSpeedCtrl::move() {
    mSpeed += mRate;
    if (fabsf(mSpeed) < mMin) {
        if (mRate >= 0.0f) {
            mSpeed = mMin;
        } else {
            mSpeed = -mMin;
        }
    }
    if (fabsf(mSpeed) > mMax) {
        if (mRate >= 0.0f) {
            mSpeed = mMax;
        } else {
            mSpeed = -mMax;
        }
    }
}

inline void cpFlightCtrl::cSpeedCtrl::reset() {
    mMax = 0.0f;
    mMin = 0.0f;
    mSpeed = 0.0f;
    mRate = 0.0f;
}

inline void cpFlightCtrl::cSpeedCtrl::set(f32 speed, f32 rate, f32 max, f32 min) {
    mRate = rate;
    mMax = max;
    mMin = min;
}

inline MtAllocator* cpFlightCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpFlightCtrl::DTI);
}

inline void cpFlightCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpFlightCtrl::DTI)->memFree(p_addr);
}

inline void* cpFlightCtrl::cSpeedCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpFlightCtrl::cSpeedCtrl::DTI)->memAlloc(sz, align, ::cpFlightCtrl::cSpeedCtrl::DTI.::MtDTI::getID());
}

inline void cpFlightCtrl::cSpeedCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpFlightCtrl::cSpeedCtrl::DTI)->memFree(p_addr);
}
