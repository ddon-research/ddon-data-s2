#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cEfcHandle.h"
#include "cpStatusChange.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nStatusEnemy.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cEfcHandle;
class rSoundRequest;

// Declarations
class cpStatusChangeEx;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpStatusChangeEx : public cpStatusChange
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
    cpStatusChangeEx();
    virtual ~cpStatusChangeEx();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 8
    virtual void updateEfcHandle();  // vtable slot 10
    virtual void callbackChangeStatusEx(nStatusEnemy::CHECK_STATUS_TYPE_EX checkType, nStatusEnemy::STATUS_CHANGE_REASON reason, u32 param0, u32 param1, f32 param2, f32 param3);  // vtable slot 15
    virtual void updateChangeStatus();  // vtable slot 16
private:
    void callbackSetup();
    void callbackRegionBreak(nRegionStatus::P_REGION_TYPE regionNo, nStatusEnemy::STATUS_CHANGE_REASON reason);
    void callbackRegionRegenerate(nRegionStatus::P_REGION_TYPE regionNo, nStatusEnemy::STATUS_CHANGE_REASON reason);
    void callbackDead();
    void callbackMoveFreezeOn();
    void callbackMoveFreezeOff();
    void callbackUnitKill();
    void updateRegionStatus();
    void updateWorkRate();
    void changeRegionMotageBit(nRegionStatus::P_REGION_TYPE regionNo, bool isBreak);
    void changeCollisionLayer(nRegionStatus::P_REGION_TYPE regionNo, bool isBreak);
    void callEnemyLoopSe(nStatusEnemy::STATUS_SOUND_REQUEST_LOOP_INDEX index);
    void killEnemyLoopSe(nStatusEnemy::STATUS_SOUND_REQUEST_LOOP_INDEX index);
    rSoundRequest* getSoundResource() const;
    s32 getRegionJoint(nRegionStatus::P_REGION_TYPE regionNo) const;
private:
    bool mIsLoopSeCalled[362];  // offset: 0x1599
    MtTypedArray<cEfcHandle> mEfcHandleAlwaysArray;  // offset: 0x1708
public:
    static MyDTI DTI;
};

inline void* cpStatusChangeEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpStatusChangeEx::~cpStatusChangeEx() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cEmWorkRateCtrl.h"
#include "cpRegionStatusCtrl.h"
#include "uEnemy.h"

inline MtAllocator* cpStatusChangeEx::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpStatusChangeEx::DTI);
}

inline void cpStatusChangeEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpStatusChangeEx::DTI)->memFree(p_addr);
}

inline void cpStatusChangeEx::updateRegionStatus() {
    if (this->::cpStatusChange::mpEnemy->::uDDOModel::mGuardComponent.mpRegionStatusCtrl == nullptr) {
        return;
    }
    this->::cpStatusChange::mpEnemy->::uDDOModel::mGuardComponent.mpRegionStatusCtrl->::cpRegionStatusCtrl::updateRegionStatus();
}

inline void cpStatusChangeEx::updateWorkRate() {
    this->::cpStatusChange::mEmWorkRateCtrl.::cEmWorkRateCtrl::updateEmWorkRate();
}
