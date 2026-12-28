#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpJobBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cHitInfo;
class cHitInfoAfter;
class cJob01Custom11;
class cJob01Custom14;
class uHuman;

// Declarations
class cpJob01;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cpJob01 : public cpJobBase
{
    friend class cJob01Custom11;
    friend class cJob01Custom14;
    friend class uHuman;
public:
    enum GUARD_COLL_INDEX
    {
        GUARD_COLL_NORMAL = 8,
    };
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
    cpJob01();
    virtual ~cpJob01();
    virtual void setup();  // vtable slot 6
    virtual void update();  // vtable slot 16
    virtual void setupJobData();  // vtable slot 21
    virtual void callbackHitLand();  // vtable slot 31
    virtual void callbackGuard(cHitInfo* pHitInfo);  // vtable slot 26
    virtual void callbackGuard_calc(cHitInfo* pHitInfo);  // vtable slot 28
    virtual void callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo);  // vtable slot 24
    virtual void callbackReplaceHitInfo_Def(cHitInfo* pHitInfo);  // vtable slot 25
    virtual void callbackAttack(cHitInfo* pHitInfo);  // vtable slot 30
    virtual void callbackCatch(cHitInfo* pHitInfo);  // vtable slot 48
    virtual void checkReplaceInfo(cHitInfoAfter& HitInfo);  // vtable slot 58
    bool checkCndEnableDelayCombo() const;
    void setGuardModeNoCancelTimer(f32 time);
    bool isGuardModeCancelEnable() const;
    bool isSuccessCounter() const;
    void clearSuccessCounter();
    void setCounterWait(bool flag);
    bool isCanCustom13();
    bool isGuardMode() const;
protected:
    void updateGuardInfo();
    bool cheakSequence(uHuman& human, u32 bit, u32 seqPage, u32& work);
    bool isJustGuard() const;
    void replaceHitInfo_CUSTOM_08(cHitInfo* pHitInfo);
protected:
    bool mIsGuardMode;  // offset: 0x58
    f32 mJustGuardTimer;  // offset: 0x5c
    f32 mGuardModeNoCancelTimer;  // offset: 0x60
    bool mIsCaounterWait;  // offset: 0x64
    bool mIsSuccessCounter;  // offset: 0x65
public:
    static MyDTI DTI;
};

inline void* cpJob01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpJob01::cpJob01() {
    this->mIsGuardMode = false;
    this->mIsCaounterWait = false;
    this->mIsSuccessCounter = false;
    this->mJustGuardTimer = 0.0f;
    this->mGuardModeNoCancelTimer = 0.0f;
}

inline cpJob01::~cpJob01() {
}

inline void cpJob01::setGuardModeNoCancelTimer(f32 time) {
    this->mGuardModeNoCancelTimer = time;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uHuman.h"

inline bool cpJob01::cheakSequence(uHuman& human, u32 bit, u32 seqPage, u32& work) {
    u32 seq = human.mMotion[0].getSequence(seqPage);
    return (seq & (1 << bit)) != 0;
}

inline bool cpJob01::isGuardMode() const {
    return mIsGuardMode;
}

inline bool cpJob01::isSuccessCounter() const {
    return mIsSuccessCounter;
}

inline void cpJob01::setCounterWait(bool flag) {
    mIsCaounterWait = flag;
}

inline MtAllocator* cpJob01::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpJob01::DTI);
}

inline void cpJob01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpJob01::DTI)->memFree(p_addr);
}
