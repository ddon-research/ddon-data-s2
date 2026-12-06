#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cGeneralPointPtr.h"
#include "cJumpParamCtrl.h"
#include "cpLockOn.h"
#include "ctl_storageArray.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cEfcHandle;
class cGeneralPointPtr;
class cJumpParamCtrl;
class cMagicChantParam;
class rEffectProvider;

// Declarations
template <typename ParentClass> class cHmMagicChant;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

template <typename ParentClass>
class cHmMagicChant : public ParentClass
{
public:
    enum CHANT_TYPE
    {
        CHANT_TYPE_BEGIN = 0,
        CHANT_TYPE_MOVE = 1,
        CHANT_TYPE_TURN = 2,
        CHANT_TYPE_WAIT = 3,
    };
    enum CHANT_WALK_TURN_TYPE
    {
        TURN_LEFT = 0,
        TURN_RIGHT = 1,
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
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cHmMagicChant();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void updateEfcHandle();  // vtable slot 12
    bool isNowLockonEnemy();
private:
    bool loadChantParam();
protected:
    cpLockOn::cLockOnTarget* getLockonTarget(f32 range, f32 angle);
    void getLockonAroundTarget(f32 range, MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>* pAdr);
    void changeLockOnTarget();
    void sortLockOnTargetLeft(MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>* pAdr);
    void setMagicMotion(u32 motNo, bool flg);
    void updateCamera();
    void turnPlayerToCamera();
    void turnPlayerToTarget();
    void LoadCustomSkillResouce(u32 actNo);
    MtVector3 getLockOnGroundPos();
    MtVector3 getDefaultGroundPos();
    MtVector3 getDirectionGroundPos();
    void clearLockGUI();
    virtual void magicEnd();  // vtable slot 18
    virtual MtVector3 aimShotCamera();  // vtable slot 19
protected:
    cMagicChantParam* mpMagChanPar;  // offset: 0x48
    bool mIsUseLockon;  // offset: 0x50
    bool mIsLockonTargetNow;  // offset: 0x51
    bool mIsLockonTargetOld;  // offset: 0x52
    bool mIsChangeLockMode;  // offset: 0x53
    bool mIsChangedLockOn;  // offset: 0x54
    bool mIsRightLastDownStickR;  // offset: 0x55
    bool mIsUseTrackingCamera;  // offset: 0x56
    bool mIsDeletePoint;  // offset: 0x57
    bool mIsLand;  // offset: 0x58
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x60
    rEffectProvider* mprEpvCmn;  // offset: 0x68
    rEffectProvider* mprEpvSkill;  // offset: 0x70
    cEfcHandle* mpEfcHandleSkill;  // offset: 0x78
    MtVector3 mIsLockonPos;  // offset: 0x80
    f32 mLastLockDistance;  // offset: 0x90
    cGeneralPointPtr mpLockTarget;  // offset: 0x98
    MtTypedStorageArray<cpLockOn::cLockOnTarget, 16>* mAnyTarget;  // offset: 0xa8
public:
    static MyDTI DTI;
};

// Included after the classes: the generic bodies below need these complete.
#include "cHumanAction.h"
#include "cpEffectProvider.h"
#include "uHuman.h"

template <typename ParentClass>
const MtDTI& cHmMagicChant<ParentClass>::getDTI() const {
    return cHmMagicChant<ParentClass>::DTI;
}

template <typename ParentClass>
void cHmMagicChant<ParentClass>::LoadCustomSkillResouce(u32 actNo) {
    this->::cHumanActBase::getCustomSkillIDAndLevelFromActNo(actNo);
    this->::cHumanActBase::mpHuman->::uHuman::setCstmMotionList(this->::cHumanActBase::mCustomSkillID);
    this->::cHumanActBase::mpHuman->::uHuman::setCstmCollision(this->::cHumanActBase::mCustomSkillID);
    this->::cHumanActBase::mpHuman->::uHuman::setCstmMotionSe(this->::cHumanActBase::mCustomSkillID);
    cpEffectProvider* t0 = this->::cHumanActBase::mpHuman->::uDDOModel::mpEffectProvider;
    if ((this->mprEpvSkill = t0->::cpEffectProvider::getResource(static_cast<cpEffectProvider::EPV_TYPE>(this->::cHumanActBase::mpHuman->::uHuman::getCustomEffectEpvIndex(this->::cHumanActBase::mCustomSkillID)))) != nullptr) {
        return;
    }
    this->mprEpvSkill = this->mprEpvCmn;
}
