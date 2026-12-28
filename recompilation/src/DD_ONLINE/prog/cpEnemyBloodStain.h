#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"
#include "../../generated/shared/nEnemy.h"
#include "nRegionStatus.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class rEnemyBloodStain;
class uEnemy;

// Declarations
class cpEnemyBloodStain;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cpEnemyBloodStain : public cpComponent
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
    cpEnemyBloodStain();
    virtual ~cpEnemyBloodStain();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 8
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void update();
    void updateHpRate();
    void updateRegionNo();
    void updateNone();
    virtual void updatePtr();  // vtable slot 9
    void setBloodStainRes(rEnemyBloodStain* pRes);
    void setUpResourceAfter();
protected:
    nEnemy::ENEMY_BLOOD_STAIN_TYPE mBloodStainType;  // offset: 0x50
    nEnemy::ENEMY_BLOOD_STAIN_LV mCurrentLevel;  // offset: 0x54
    f32 mHpRateLv1;  // offset: 0x58
    f32 mHpRateLv2;  // offset: 0x5c
    f32 mHpRateLv3;  // offset: 0x60
    nRegionStatus::P_REGION_TYPE mRegionNoLv1;  // offset: 0x64
    nRegionStatus::P_REGION_TYPE mRegionNoLv2;  // offset: 0x68
    nRegionStatus::P_REGION_TYPE mRegionNoLv3;  // offset: 0x6c
    rEnemyBloodStain* mpBloodStainRes;  // offset: 0x70
    uEnemy* mpEnemy;  // offset: 0x78
public:
    static MyDTI DTI;
};

inline void* cpEnemyBloodStain::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpHpDamageCtrl.h"
#include "uEnemy.h"

inline void cpEnemyBloodStain::updateNone() {
    cpDDMrlMgr* pMrlMgr = mpEnemy->mpDDMrlMgr;
    if (pMrlMgr != nullptr) {
        pMrlMgr->requestBloodStainPhase(0);
    }
}

inline void cpEnemyBloodStain::updateRegionNo() {
    cpDDMrlMgr* pMrlMgr = mpEnemy->mpDDMrlMgr;
    if (pMrlMgr != nullptr) {
        cpHpDamageCtrl* pHpDamgeCtrl = mpEnemy->getHpDamageCtrlPtr();
        switch (mCurrentLevel) {
        case nEnemy::ENEMY_BLOOD_STAIN_LV_0:
            if (pHpDamgeCtrl->isDead(mRegionNoLv1)) {
                mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_1;
            }
            break;
        case nEnemy::ENEMY_BLOOD_STAIN_LV_1:
            if (pHpDamgeCtrl->isDead(mRegionNoLv2)) {
                mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_2;
            }
            break;
        case nEnemy::ENEMY_BLOOD_STAIN_LV_2:
            if (pHpDamgeCtrl->isDead(mRegionNoLv3)) {
                mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_3;
            }
            break;
        default:
            break;
        }
        pMrlMgr->requestBloodStainPhase(mCurrentLevel);
    }
}

inline MtAllocator* cpEnemyBloodStain::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpEnemyBloodStain::DTI);
}

inline void cpEnemyBloodStain::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpEnemyBloodStain::DTI)->memFree(p_addr);
}
