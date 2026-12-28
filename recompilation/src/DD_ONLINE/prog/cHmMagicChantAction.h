#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cGeneralPointPtr.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "cpInput.h"
#include "cpLockOn.h"
#include "cpShlShotCtrl.h"
#include "ctl_storageArray.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cEfcHandle;
class cGeneralPointPtr;
class cHumanActBase;
class cHumanCustomBase;
class cJumpParamCtrl;
class cMagicChantParam;
class cpJob06;
namespace nHumanBow { struct stNetData; }
class rEffectProvider;

// Declarations
class cHmFreeMagic;
class cHmMagicChantCustomBegin;
class cHmMagicChantCustomNextChant;
class cHmMagicChantCustomPreShot;
class cHmMagicChantCustomShot;
class cHmMagicChantNormalBegin;
class cHmMagicChantNormalPreShot;
class cHmMagicChantNormalShot;
class cHmMagicChantWalk;
template <typename ParentClass> class cHmMagicChant;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cHmMagicChantBase = cHmMagicChant<cHumanActBase>;
using cHmMagicChantCustomBase = cHmMagicChant<cHumanCustomBase>;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

template <>
class cHmMagicChant<cHumanActBase> : public cHumanActBase
{
    friend class cpJob06;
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

template <>
class cHmMagicChant<cHumanCustomBase> : public cHumanCustomBase
{
    friend class cpJob06;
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

class cHmFreeMagic : public cHmMagicChantCustomBase
{
public:
    enum TOP_ACT_NO
    {
        TOP_MAGIC_ACT_WAIT = 0,
        TOP_MAGIC_ACT_PRE_SHOT = 1,
        TOP_MAGIC_ACT_SHOT = 2,
        TOP_MAGIC_ACT_NUM = 3,
    };
    enum MGC_TURN_TYPE
    {
        MGC_TURN_LEFT = 0,
        MGC_TURN_RIGHT = 1,
    };
    enum SHL_SET_ROUTINE
    {
        SHL_SET_NOW = 0,
        SHL_SET_END = 1,
    };
    enum
    {
        BOT_MAGIC_ACT_FIRST = 0,
        BOT_MAGIC_ACT_WAIT = 1,
        BOT_MAGIC_ACT_WALK = 2,
        BOT_MAGIC_ACT_TURN = 3,
    };
    enum
    {
        TOP_CHECK_WAIT = 0,
        TOP_CHECK_PRE_SHOT = 1,
        TOP_CHECK_SHOT = 2,
        TOP_CHECK_NUM = 3,
    };
public:
    template <typename ACT_TYPE> struct stMgcCheckTbl;
    class MyDTI;
    struct stMgcActTbl;
public:
    using ActFunc = void(cHmFreeMagic::*)();
    using stTopCheckTbl = cHmFreeMagic::stMgcCheckTbl<cHmFreeMagic::TOP_ACT_NO>;
    using CheckFunc = bool(cHmFreeMagic::*)();
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stMgcActTbl
    {
    public:
        cHmFreeMagic::ActFunc pInitFunc;  // offset: 0x0
        cHmFreeMagic::ActFunc pMoveFunc;  // offset: 0x10
        cHmFreeMagic::ActFunc pFinalFunc;  // offset: 0x20
        u32 checkActBit;  // offset: 0x30
        u32 cancelActBit;  // offset: 0x34
        u32 netOpFlag;  // offset: 0x38
    };
public:
    template <typename ACT_TYPE>
    struct stMgcCheckTbl
    {
    public:
        ACT_TYPE actNo;  // offset: 0x0
        cHmFreeMagic::CheckFunc pCheckFunc;  // offset: 0x8
        u32 cancelSeq;  // offset: 0x18
        bool isCheckSlave;  // offset: 0x1c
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
    virtual void magicCameraSelect();  // vtable slot 20
    virtual bool magicMoveCheck();  // vtable slot 21
    virtual bool magicTurnCheck();  // vtable slot 22
    void checkTopAct();
    void moveTopAct();
    virtual void selectTarget();  // vtable slot 23
    void setTopAction(TOP_ACT_NO actNo);
    nHumanBow::stNetData getNetDataUp() const;
    void shlSetMove();
    void shlSetEnd();
    void setShl();
    void shlSetReq();
    void setTopRoutine(TOP_ACT_NO routine, u32 routine2);
    void clearReserve();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
protected:
    virtual void initTop_Wait();  // vtable slot 24
    virtual void initTop_PreShot();  // vtable slot 25
    virtual void initTop_Shot();  // vtable slot 26
    virtual void moveTop_Wait();  // vtable slot 27
    virtual void moveTop_PreShot();  // vtable slot 28
    virtual void moveTop_Shot();  // vtable slot 29
    virtual void finalTop_Wait();  // vtable slot 30
    virtual void finalTop_PreShot();  // vtable slot 31
    virtual bool checkTop_Wait();  // vtable slot 32
    virtual bool checkTop_Shot();  // vtable slot 33
    virtual bool checkTop_PreShot();  // vtable slot 34
public:
    virtual void paramInit() {}  // vtable slot 35
private:
    MtVector3 mAimPos;  // offset: 0xb0
    MtVector3 mOldCameraVec;  // offset: 0xc0
    bool mIsMove;  // offset: 0xd0
    bool mIsFirstRecv;  // offset: 0xd1
    bool mIsTopUpdate;  // offset: 0xd2
    bool mIsTopActReq;  // offset: 0xd3
    bool mIsTopActEnd;  // offset: 0xd4
    bool mIsCustomBegin;  // offset: 0xd5
    bool mIsShotRsv;  // offset: 0xd6
    bool mIsStartTopRot;  // offset: 0xd7
    bool mIsLockShot;  // offset: 0xd8
    f32 mCustomBeginTime;  // offset: 0xdc
    f32 mMoveRadian;  // offset: 0xe0
    u32 mBotMot;  // offset: 0xe4
    u32 mBotAct;  // offset: 0xe8
    TOP_ACT_NO mTopActReqNo;  // offset: 0xec
    MGC_TURN_TYPE mTurnType;  // offset: 0xf0
    f32 mOldAngle;  // offset: 0xf4
    u32 mTopRoutine;  // offset: 0xf8
    u32 mTopRoutine2;  // offset: 0xfc
    f32 mStartTopRotFrame;  // offset: 0x100
    f32 mTurnNow;  // offset: 0x104
    MtVector3 mTurnResult;  // offset: 0x110
    f32 mShlSetFrame;  // offset: 0x120
    u32 mShlSetLv;  // offset: 0x124
    SHL_SET_ROUTINE mShlSetRoutine;  // offset: 0x128
protected:
    u32 mShlSetNum;  // offset: 0x12c
    u32 mShotNum;  // offset: 0x130
    TOP_ACT_NO mTopActNo;  // offset: 0x134
    TOP_ACT_NO mTopActNoOld;  // offset: 0x138
    f32 mShotTimer;  // offset: 0x13c
public:
    u32 mLockCameraNo;  // offset: 0x140
    u32 mNonLockCameraNo;  // offset: 0x144
    u32 mLockFollowCameraNo;  // offset: 0x148
    u32 mWaitTopMot;  // offset: 0x14c
    u32 mShotTopMot;  // offset: 0x150
    u32 mWaitBotMot;  // offset: 0x154
    u32 mWalkF_BotMot;  // offset: 0x158
    u32 mWalkB_BotMot;  // offset: 0x15c
    u32 mWalkL_BotMot;  // offset: 0x160
    u32 mWalkR_BotMot;  // offset: 0x164
    u32 mTurnL_BotMot;  // offset: 0x168
    u32 mTurnR_BotMot;  // offset: 0x16c
    u32 mShotBotMot;  // offset: 0x170
    f32 mMoveSpd;  // offset: 0x174
    f32 mShotInterval;  // offset: 0x178
    u32 mShotShlGroup;  // offset: 0x17c
    u32 mShotShlIndex;  // offset: 0x180
    static MyDTI DTI;
protected:
    static stMgcActTbl mTopActTbl[3];
    static stTopCheckTbl mTopCheckTbl[3];
};

class cHmMagicChantCustomBegin : public cHmMagicChantCustomBase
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
private:
    cpInput::unBtnInfo mBtnInfo;  // offset: 0xb0
    f32 mActionTimer;  // offset: 0xb8
    f32 mCameraTimer;  // offset: 0xbc
public:
    static MyDTI DTI;
};

class cHmMagicChantCustomNextChant : public cHmMagicChantCustomBase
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
private:
    bool mActEndTimer;  // offset: 0xb0
    f32 mActionTimer;  // offset: 0xb4
    bool mIsChant2Effect;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class cHmMagicChantCustomPreShot : public cHmMagicChantCustomBase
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
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
protected:
    f32 mShotTimer;  // offset: 0xb0
    MtVector3 mSetEffPos;  // offset: 0xc0
    bool mIsUseLastLockpos;  // offset: 0xd0
public:
    static MyDTI DTI;
};

class cHmMagicChantCustomShot : public cHmMagicChantCustomBase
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
protected:
    virtual void MotInit();  // vtable slot 20
    virtual void ShlInit();  // vtable slot 21
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {}  // vtable slot 22
protected:
    f32 mTimer;  // offset: 0xb0
    u32 mShotMot;  // offset: 0xb4
public:
    static MyDTI DTI;
};

class cHmMagicChantNormalBegin : public cHmMagicChantBase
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
private:
    cpInput::unBtnInfo mBtnInfo;  // offset: 0xb0
    f32 mCameraTimer;  // offset: 0xb8
public:
    static MyDTI DTI;
};

class cHmMagicChantNormalPreShot : public cHmMagicChantBase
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
protected:
    bool mIsUseLastLockpos;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cHmMagicChantNormalShot : public cHmMagicChantBase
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
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    virtual void ShlInit();  // vtable slot 20
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info) {}  // vtable slot 21
private:
    f32 timer;  // offset: 0xb0
    bool mChangeGravityFlg;  // offset: 0xb4
    bool mMotionNext;  // offset: 0xb5
public:
    static MyDTI DTI;
};

class cHmMagicChantWalk : public cHmMagicChantCustomBase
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
private:
    void moveTop();
    void moveBot();
    void turnTurn();
    bool checkChantAction();
    bool checkChantTurn();
    void setMotion(u32 type, u32 motNo, bool forcible, u32 attr, f32 hokan, f32 frame, f32 speed);
private:
    u32 mCustomSkillAct;  // offset: 0xb0
    cpInput::unBtnInfo mBtnInfo;  // offset: 0xb8
    u32 mTopAct;  // offset: 0xc0
    u32 mBotAct;  // offset: 0xc4
    u32 mTurnType;  // offset: 0xc8
    f32 mOldAngle;  // offset: 0xcc
    f32 mBeforeAct;  // offset: 0xd0
    bool mIsMove;  // offset: 0xd4
public:
    static MyDTI DTI;
};

inline void* cHmFreeMagic::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cHmFreeMagic::shlSetEnd() {
    this->mShlSetRoutine = static_cast<cHmFreeMagic::SHL_SET_ROUTINE>(1);
}

inline void cHmFreeMagic::shlSetReq() {
    this->mShlSetRoutine = static_cast<cHmFreeMagic::SHL_SET_ROUTINE>(0);
    this->mShlSetFrame = 100.0f;
    this->mShlSetNum = 0;
}

inline void* cHmMagicChantCustomBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantCustomNextChant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantCustomPreShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantCustomShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantNormalBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantNormalPreShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantNormalShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHmMagicChantWalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cHmMagicChant<cHumanActBase>::cHmMagicChant() : mprEpvCmn(nullptr), mprEpvSkill(nullptr), mpEfcHandleSkill(nullptr) {
}

inline cHmMagicChant<cHumanCustomBase>::cHmMagicChant() : mprEpvCmn(nullptr), mprEpvSkill(nullptr), mpEfcHandleSkill(nullptr) {
}

inline void cHmMagicChant<cHumanCustomBase>::setMagicMotion(u32 motNo, bool flg) {
    if (mpMagChanPar != nullptr) {
        f32 fr = 0.0f;
        motNo += nHuman::MOT_JOB_CMN_DRAWN_SWORD;
        if (mpHuman->getJob() == nHuman::JOB_ID_06) {
            u32 actNo = mpHuman->getActMgrPtr()->getActionNoOld();
            if (actNo == nHuman::ACT_JOB_06_BACKSTEP_NEXT) {
                fr = 25.0f;
            }
        }
        mpModel->setDDOMotion(motNo, flg, 0, 10.0f, fr, 1.0f);
    }
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpLockOnTargetManager.h"
#include "rMagicChantParam.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sLockOnManager.h"
#include "uCameraGame.h"

inline nHumanBow::stNetData cHmFreeMagic::getNetDataUp() const {
    nHumanBow::stNetData d;
    d.setType(nHumanBow::stNetData::TYPE_UP);
    d.setActNo(mTopActNo);
    d.mIsShlShotNum = true;
    d.setAimPosUse(true);
    return d;
}

inline void cHmFreeMagic::setTopAction(cHmFreeMagic::TOP_ACT_NO actNo) {
    if (mTopActTbl[mTopActNo].pFinalFunc) {
        (this->*mTopActTbl[mTopActNo].pFinalFunc)();
    }
    mTopActNoOld = mTopActNo;
    mTopActNo = actNo;
    mIsTopUpdate = true;
    mIsTopActEnd = false;
}

inline void cHmFreeMagic::shlSetMove() {
    if (mShlSetRoutine == SHL_SET_NOW) {
        if (mShlSetNum >= mShotNum) {
            shlSetEnd();
            return;
        }
        mpHuman->getObjCollisionPtr()->makeSharedUID();
        while (mShlSetFrame >= mShotInterval) {
            setShl();
            mShlSetFrame = 0.0f;
            mShlSetNum++;
            if (mShlSetNum >= mShotNum) {
                shlSetEnd();
                break;
            }
        }
        mShlSetFrame += mpHuman->getDeltaTime();
    }
}

inline void* cHmFreeMagic::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmFreeMagic::DTI)->memAlloc(sz, align, ::cHmFreeMagic::DTI.::MtDTI::getID());
}

inline void cHmFreeMagic::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmFreeMagic::DTI)->memFree(p_addr);
}

inline void* cHmMagicChant<cHumanActBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChant<cHumanActBase>::DTI)->memAlloc(sz, align, ::cHmMagicChant<cHumanActBase>::DTI.::MtDTI::getID());
}

inline void cHmMagicChant<cHumanActBase>::setMagicMotion(u32 motNo, bool flg) {
    if (mpMagChanPar != nullptr) {
        motNo += mpMagChanPar->mEndMotion;
        f32 fr = 0.0f;
        if (mpHuman->getJob() == nHuman::JOB_ID_06) {
            u32 actNo = mpHuman->getActMgrPtr()->getActionNoOld();
            if (actNo == 0x2011) {
                fr = 25.0f;
            }
        }
        mpModel->setDDOMotion(motNo, flg, 0, 10.0f, fr, 1.0f);
    }
}

inline void* cHmMagicChant<cHumanCustomBase>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChant<cHumanCustomBase>::DTI)->memAlloc(sz, align, ::cHmMagicChant<cHumanCustomBase>::DTI.::MtDTI::getID());
}

inline void cHmMagicChant<cHumanCustomBase>::getLockonAroundTarget(f32 range, MtTypedStorageArray<cpLockOn::cLockOnTarget, 32>* pAdr) {
    uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getPlayerCamera();
    MtVector3 cameraVec = (pCamera->getTargetPos() - pCamera->getCameraPos()).normalize();
    sLockOnManager::getInstance()->getMagicTarget(mpHuman, cameraVec, pCamera->getCameraPos(), range, 0.0f, nullptr, pAdr, 0);
}

inline void cHmMagicChant<cHumanCustomBase>::clearLockGUI() {
    if (mpHuman->getLockOnTargetMgrPtr() != nullptr) {
        mpHuman->getLockOnTargetMgrPtr()->endAll();
        if (mpHuman->isMyPlayer()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->clearAllAimTargetMarkers();
        }
    }
}

inline void* cHmMagicChantCustomBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomBegin::DTI)->memAlloc(sz, align, ::cHmMagicChantCustomBegin::DTI.::MtDTI::getID());
}

inline void cHmMagicChantCustomBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomBegin::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantCustomNextChant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomNextChant::DTI)->memAlloc(sz, align, ::cHmMagicChantCustomNextChant::DTI.::MtDTI::getID());
}

inline void cHmMagicChantCustomNextChant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomNextChant::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantCustomPreShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomPreShot::DTI)->memAlloc(sz, align, ::cHmMagicChantCustomPreShot::DTI.::MtDTI::getID());
}

inline void cHmMagicChantCustomPreShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomPreShot::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantCustomShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomShot::DTI)->memAlloc(sz, align, ::cHmMagicChantCustomShot::DTI.::MtDTI::getID());
}

inline void cHmMagicChantCustomShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantCustomShot::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantNormalBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantNormalBegin::DTI)->memAlloc(sz, align, ::cHmMagicChantNormalBegin::DTI.::MtDTI::getID());
}

inline void cHmMagicChantNormalBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantNormalBegin::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantNormalPreShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantNormalPreShot::DTI)->memAlloc(sz, align, ::cHmMagicChantNormalPreShot::DTI.::MtDTI::getID());
}

inline void cHmMagicChantNormalPreShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantNormalPreShot::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantNormalShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantNormalShot::DTI)->memAlloc(sz, align, ::cHmMagicChantNormalShot::DTI.::MtDTI::getID());
}

inline void cHmMagicChantNormalShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantNormalShot::DTI)->memFree(p_addr);
}

inline void* cHmMagicChantWalk::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHmMagicChantWalk::DTI)->memAlloc(sz, align, ::cHmMagicChantWalk::DTI.::MtDTI::getID());
}

inline void cHmMagicChantWalk::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHmMagicChantWalk::DTI)->memFree(p_addr);
}
