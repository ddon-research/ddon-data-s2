#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHmMagicChantAction.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cpShlShotCtrl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cHumanCustomBase;
class cJumpParamCtrl;

// Declarations
class cJob06AnchorDischarge;
class cJob06AnchorDischargeEnd;
class cJob06AnchorDischargeStart;
class cJob06AnchorFailed;
class cJob06BackStep;
class cJob06BlackHizePreShot;
class cJob06BlackHizeShot;
class cJob06BlackZoneShot;
class cJob06BlizzardArrowBegin;
class cJob06BlizzardArrowNextBegin;
class cJob06BlizzardArrowShot;
class cJob06ChantClimbEnemyAttack;
class cJob06ClimbEnemyAttack;
class cJob06ClimbEnemyAttackCancel;
class cJob06FireBreath;
class cJob06FireBreathLv2;
class cJob06Floating;
class cJob06FrameWall;
class cJob06IceSpearBegin;
class cJob06IceSpearChargeShotSpear;
class cJob06IceSpearMode;
class cJob06IceSpearShot;
class cJob06IceSpearShotEnd;
class cJob06IceSpearShotSpearPre;
class cJob06LightningAnchorShot;
class cJob06MeteorFallBegin;
class cJob06MeteorFallNextBegin;
class cJob06MeteorFallPreShot;
class cJob06MeteorFallShot;
class cJob06PreClimbEnemyAttack;
class cJob06ProminentSphereBegin;
class cJob06ProminentSphereControlSphere;
class cJob06ProminentSphereNextChant;
class cJob06ProminentSpherePreShot;
class cJob06ProminentSphereShot;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cHmMagicChantCustomBase = cHmMagicChant<cHumanCustomBase>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob06AnchorDischarge : public cHumanCustomBase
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
    cJob06AnchorDischarge();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsPutCol;  // offset: 0x41
    u32 mDrawMode;  // offset: 0x44
    bool mWallFail;  // offset: 0x48
    bool mIsPutBombCol;  // offset: 0x49
    f32 mLightBombTimer;  // offset: 0x4c
    f32 mLightBombTimerMax;  // offset: 0x50
    f32 mLightBombDispCount;  // offset: 0x54
    f32 mLightBombDispCountMax;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cJob06AnchorDischargeEnd : public cHumanCustomBase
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
    cJob06AnchorDischargeEnd();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob06AnchorDischargeStart : public cHumanCustomBase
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
    cJob06AnchorDischargeStart();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob06AnchorFailed : public cHumanCustomBase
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
    cJob06AnchorFailed();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob06BackStep : public cHumanActBase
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
    f32 mSpeed;  // offset: 0x44
    MtVector3 mMoveVector;  // offset: 0x50
    bool mIsNextChant;  // offset: 0x60
    u32 mBeforeAction;  // offset: 0x64
    f32 mAbilityRate;  // offset: 0x68
    u32 mMarker;  // offset: 0x6c
public:
    static MyDTI DTI;
};

class cJob06BlackHizePreShot : public cHmMagicChantCustomPreShot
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
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cJob06BlackHizeShot : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
public:
    static MyDTI DTI;
};

class cJob06BlackZoneShot : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
public:
    static MyDTI DTI;
};

class cJob06BlizzardArrowBegin : public cHmMagicChantCustomBegin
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
public:
    static MyDTI DTI;
};

class cJob06BlizzardArrowNextBegin : public cHmMagicChantCustomNextChant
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
public:
    static MyDTI DTI;
};

class cJob06BlizzardArrowShot : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
public:
    static MyDTI DTI;
};

class cJob06ChantClimbEnemyAttack : public cHumanActEnemyClimbBase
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
    s32 mSeqCnt;  // offset: 0xc0
    bool misCircle;  // offset: 0xc4
    bool IsCharge;  // offset: 0xc5
public:
    static MyDTI DTI;
};

class cJob06ClimbEnemyAttack : public cHumanActEnemyClimbBase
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
public:
    static MyDTI DTI;
};

class cJob06ClimbEnemyAttackCancel : public cHumanActEnemyClimbBase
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
public:
    static MyDTI DTI;
};

class cJob06FireBreath : public cHmMagicChantCustomShot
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
public:
    static MyDTI DTI;
};

class cJob06FireBreathLv2 : public cHmMagicChantCustomShot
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
public:
    static MyDTI DTI;
};

class cJob06Floating : public cHumanActBase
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
    f32 mMaxFloatingTime;  // offset: 0x50
    f32 mNowFloatingTime;  // offset: 0x54
    f32 mMovement;  // offset: 0x58
    f32 mStaminaVal;  // offset: 0x5c
    bool mMoveType;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cJob06FrameWall : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
public:
    static MyDTI DTI;
};

class cJob06IceSpearBegin : public cHmMagicChantCustomBegin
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
public:
    static MyDTI DTI;
};

class cJob06IceSpearChargeShotSpear : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cJob06IceSpearMode : public cHmFreeMagic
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
    virtual void paramInit();  // vtable slot 35
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
    virtual void initTop_Wait();  // vtable slot 24
    virtual void moveTop_Wait();  // vtable slot 27
    virtual void finalTop_Wait();  // vtable slot 30
    virtual void initTop_Shot();  // vtable slot 26
    virtual bool checkTop_PreShot();  // vtable slot 34
    virtual void moveTop_Shot();  // vtable slot 29
public:
    bool mIsCalledSe;  // offset: 0x184
    bool mIsCanShot;  // offset: 0x185
    bool mIsBeginCharge;  // offset: 0x186
    bool mIsCancelYoyaku;  // offset: 0x187
    bool mIsEndReady;  // offset: 0x188
    bool mIsStopReady;  // offset: 0x189
    bool mIsKeySetting;  // offset: 0x18a
    f32 mShotSeTimer;  // offset: 0x18c
    u32 mShotSeCallCount;  // offset: 0x190
    static MyDTI DTI;
};

class cJob06IceSpearShot : public cHmMagicChantCustomShot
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
public:
    static MyDTI DTI;
};

class cJob06IceSpearShotEnd : public cHumanCustomBase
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
public:
    static MyDTI DTI;
};

class cJob06IceSpearShotSpearPre : public cHmMagicChantCustomPreShot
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
    cJob06IceSpearShotSpearPre();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob06LightningAnchorShot : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
public:
    static MyDTI DTI;
};

class cJob06MeteorFallBegin : public cHmMagicChantCustomBegin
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
private:
    f32 mSeTimer;  // offset: 0xc0
    s32 mCount;  // offset: 0xc4
public:
    static MyDTI DTI;
};

class cJob06MeteorFallNextBegin : public cHmMagicChantCustomNextChant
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
private:
    f32 mSeTimer;  // offset: 0xbc
    s32 mCount;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob06MeteorFallPreShot : public cHmMagicChantCustomPreShot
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
    virtual void move();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cJob06MeteorFallShot : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
    virtual void init();  // vtable slot 7
public:
    static MyDTI DTI;
};

class cJob06PreClimbEnemyAttack : public cHumanActEnemyClimbBase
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
    s32 mSeqCnt;  // offset: 0xc0
    bool misCircle;  // offset: 0xc4
public:
    static MyDTI DTI;
};

class cJob06ProminentSphereBegin : public cHmMagicChantCustomBegin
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
public:
    static MyDTI DTI;
};

class cJob06ProminentSphereControlSphere : public cHmMagicChantCustomBase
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
    cJob06ProminentSphereControlSphere();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void moveAfter();  // vtable slot 10
    virtual void final();  // vtable slot 9
    void controlSphere();
    void setTimer(s32 time);
private:
    s32 mNowTimer;  // offset: 0xb0
    s32 mMaxTimer;  // offset: 0xb4
    s32 mAddSize;  // offset: 0xb8
    s32 mMinSize;  // offset: 0xbc
    s32 mMaxSize;  // offset: 0xc0
    f32 mNowFov;  // offset: 0xc4
    f32 mTargetFov;  // offset: 0xc8
    f32 lmitShotTime;  // offset: 0xcc
    f32 mSphereControlTimer;  // offset: 0xd0
    MtVector3 mEffectSpotPos;  // offset: 0xe0
public:
    static MyDTI DTI;
    static const s32 INIT_SIZE = 40;
};

class cJob06ProminentSphereNextChant : public cHmMagicChantCustomNextChant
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
    cJob06ProminentSphereNextChant();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsChant2Effect;  // offset: 0xb9
    bool mActEndTimer;  // offset: 0xba
    f32 mActionTimer;  // offset: 0xbc
    MtVector3 mEffectSpotPos;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cJob06ProminentSpherePreShot : public cHmMagicChantCustomPreShot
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
    cJob06ProminentSpherePreShot();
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
private:
    bool mIsGoshot;  // offset: 0xd1
    f32 mEndCount;  // offset: 0xd4
public:
    static MyDTI DTI;
};

class cJob06ProminentSphereShot : public cHmMagicChantCustomShot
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
    virtual void ShlInitSub(cpShlShotCtrl::cShlShotReqInfo* info);  // vtable slot 22
public:
    static MyDTI DTI;
};

inline void* cJob06AnchorDischarge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06AnchorDischargeEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob06AnchorDischargeEnd::cJob06AnchorDischargeEnd() {
}

inline void* cJob06AnchorDischargeStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob06AnchorDischargeStart::cJob06AnchorDischargeStart() {
}

inline void* cJob06AnchorFailed::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob06AnchorFailed::cJob06AnchorFailed() {
}

inline void* cJob06BackStep::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06BlackHizePreShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06BlackHizeShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06BlackZoneShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06BlizzardArrowBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06BlizzardArrowNextBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06BlizzardArrowShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ChantClimbEnemyAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ClimbEnemyAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ClimbEnemyAttackCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06FireBreath::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06FireBreathLv2::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06Floating::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06FrameWall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06IceSpearBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06IceSpearChargeShotSpear::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06IceSpearMode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06IceSpearShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06IceSpearShotEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06IceSpearShotSpearPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06LightningAnchorShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06MeteorFallBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06MeteorFallNextBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06MeteorFallPreShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06MeteorFallShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06PreClimbEnemyAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ProminentSphereBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ProminentSphereControlSphere::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ProminentSphereNextChant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ProminentSpherePreShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob06ProminentSphereShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cJob06AnchorDischarge::cJob06AnchorDischarge() {
    mIsPutCol = false;
    mWallFail = false;
    mDrawMode = 0;
    mIsPutBombCol = false;
    mLightBombTimer = 0.0f;
    mLightBombTimerMax = 0.0f;
    mLightBombDispCount = 0.0f;
    mLightBombDispCountMax = 0.0f;
}

inline MtAllocator* cJob06AnchorDischarge::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob06AnchorDischarge::DTI);
}

inline void* cJob06AnchorDischarge::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob06AnchorDischarge::DTI.::MtDTI::getID());
}

inline cJob06IceSpearShotSpearPre::cJob06IceSpearShotSpearPre() {
    // unproven
}

inline MtAllocator* cJob06IceSpearShotSpearPre::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob06IceSpearShotSpearPre::DTI);
}

inline void* cJob06IceSpearShotSpearPre::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob06IceSpearShotSpearPre::DTI.::MtDTI::getID());
}

inline cJob06ProminentSphereControlSphere::cJob06ProminentSphereControlSphere() {
    mNowTimer = 0;
    mMaxTimer = 0;
    mAddSize = 0;
    mMinSize = 0;
    mMaxSize = 0;
    mNowFov = 0.0f;
    mTargetFov = 0.0f;
    lmitShotTime = 0.0f;
    mSphereControlTimer = 0.0f;
    mEffectSpotPos = MtVector3::Zero;
}

inline MtAllocator* cJob06ProminentSphereControlSphere::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereControlSphere::DTI);
}

inline void* cJob06ProminentSphereControlSphere::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob06ProminentSphereControlSphere::DTI.::MtDTI::getID());
}

inline void cJob06ProminentSphereControlSphere::setTimer(s32 time) {
    mMaxTimer = time;
}

inline cJob06ProminentSphereNextChant::cJob06ProminentSphereNextChant() {
    mIsChant2Effect = false;
    mActEndTimer = false;
    mActionTimer = 0.0f;
    mEffectSpotPos = MtVector3::Zero;
}

inline MtAllocator* cJob06ProminentSphereNextChant::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereNextChant::DTI);
}

inline void* cJob06ProminentSphereNextChant::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob06ProminentSphereNextChant::DTI.::MtDTI::getID());
}

inline cJob06ProminentSpherePreShot::cJob06ProminentSpherePreShot() {
    mIsGoshot = false;
    mEndCount = 0.0f;
}

inline MtAllocator* cJob06ProminentSpherePreShot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob06ProminentSpherePreShot::DTI);
}

inline void* cJob06ProminentSpherePreShot::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob06ProminentSpherePreShot::DTI.::MtDTI::getID());
}

inline void cJob06AnchorDischarge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06AnchorDischarge::DTI)->memFree(p_addr);
}

inline void* cJob06AnchorDischargeEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06AnchorDischargeEnd::DTI)->memAlloc(sz, align, ::cJob06AnchorDischargeEnd::DTI.::MtDTI::getID());
}

inline void cJob06AnchorDischargeEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06AnchorDischargeEnd::DTI)->memFree(p_addr);
}

inline void* cJob06AnchorDischargeStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06AnchorDischargeStart::DTI)->memAlloc(sz, align, ::cJob06AnchorDischargeStart::DTI.::MtDTI::getID());
}

inline void cJob06AnchorDischargeStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06AnchorDischargeStart::DTI)->memFree(p_addr);
}

inline void* cJob06AnchorFailed::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06AnchorFailed::DTI)->memAlloc(sz, align, ::cJob06AnchorFailed::DTI.::MtDTI::getID());
}

inline void cJob06AnchorFailed::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06AnchorFailed::DTI)->memFree(p_addr);
}

inline void* cJob06BackStep::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BackStep::DTI)->memAlloc(sz, align, ::cJob06BackStep::DTI.::MtDTI::getID());
}

inline void cJob06BackStep::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BackStep::DTI)->memFree(p_addr);
}

inline void* cJob06BlackHizePreShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BlackHizePreShot::DTI)->memAlloc(sz, align, ::cJob06BlackHizePreShot::DTI.::MtDTI::getID());
}

inline void cJob06BlackHizePreShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BlackHizePreShot::DTI)->memFree(p_addr);
}

inline void* cJob06BlackHizeShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BlackHizeShot::DTI)->memAlloc(sz, align, ::cJob06BlackHizeShot::DTI.::MtDTI::getID());
}

inline void cJob06BlackHizeShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BlackHizeShot::DTI)->memFree(p_addr);
}

inline void* cJob06BlackZoneShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BlackZoneShot::DTI)->memAlloc(sz, align, ::cJob06BlackZoneShot::DTI.::MtDTI::getID());
}

inline void cJob06BlackZoneShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BlackZoneShot::DTI)->memFree(p_addr);
}

inline void* cJob06BlizzardArrowBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BlizzardArrowBegin::DTI)->memAlloc(sz, align, ::cJob06BlizzardArrowBegin::DTI.::MtDTI::getID());
}

inline void cJob06BlizzardArrowBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BlizzardArrowBegin::DTI)->memFree(p_addr);
}

inline void* cJob06BlizzardArrowNextBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BlizzardArrowNextBegin::DTI)->memAlloc(sz, align, ::cJob06BlizzardArrowNextBegin::DTI.::MtDTI::getID());
}

inline void cJob06BlizzardArrowNextBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BlizzardArrowNextBegin::DTI)->memFree(p_addr);
}

inline void* cJob06BlizzardArrowShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06BlizzardArrowShot::DTI)->memAlloc(sz, align, ::cJob06BlizzardArrowShot::DTI.::MtDTI::getID());
}

inline void cJob06BlizzardArrowShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06BlizzardArrowShot::DTI)->memFree(p_addr);
}

inline void* cJob06ChantClimbEnemyAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06ChantClimbEnemyAttack::DTI)->memAlloc(sz, align, ::cJob06ChantClimbEnemyAttack::DTI.::MtDTI::getID());
}

inline void cJob06ChantClimbEnemyAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ChantClimbEnemyAttack::DTI)->memFree(p_addr);
}

inline void* cJob06ClimbEnemyAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06ClimbEnemyAttack::DTI)->memAlloc(sz, align, ::cJob06ClimbEnemyAttack::DTI.::MtDTI::getID());
}

inline void cJob06ClimbEnemyAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ClimbEnemyAttack::DTI)->memFree(p_addr);
}

inline void* cJob06ClimbEnemyAttackCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06ClimbEnemyAttackCancel::DTI)->memAlloc(sz, align, ::cJob06ClimbEnemyAttackCancel::DTI.::MtDTI::getID());
}

inline void cJob06ClimbEnemyAttackCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ClimbEnemyAttackCancel::DTI)->memFree(p_addr);
}

inline void* cJob06FireBreath::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06FireBreath::DTI)->memAlloc(sz, align, ::cJob06FireBreath::DTI.::MtDTI::getID());
}

inline void cJob06FireBreath::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06FireBreath::DTI)->memFree(p_addr);
}

inline void* cJob06FireBreathLv2::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06FireBreathLv2::DTI)->memAlloc(sz, align, ::cJob06FireBreathLv2::DTI.::MtDTI::getID());
}

inline void cJob06FireBreathLv2::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06FireBreathLv2::DTI)->memFree(p_addr);
}

inline void* cJob06Floating::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06Floating::DTI)->memAlloc(sz, align, ::cJob06Floating::DTI.::MtDTI::getID());
}

inline void cJob06Floating::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06Floating::DTI)->memFree(p_addr);
}

inline void* cJob06FrameWall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06FrameWall::DTI)->memAlloc(sz, align, ::cJob06FrameWall::DTI.::MtDTI::getID());
}

inline void cJob06FrameWall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06FrameWall::DTI)->memFree(p_addr);
}

inline void* cJob06IceSpearBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06IceSpearBegin::DTI)->memAlloc(sz, align, ::cJob06IceSpearBegin::DTI.::MtDTI::getID());
}

inline void cJob06IceSpearBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06IceSpearBegin::DTI)->memFree(p_addr);
}

inline void* cJob06IceSpearChargeShotSpear::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06IceSpearChargeShotSpear::DTI)->memAlloc(sz, align, ::cJob06IceSpearChargeShotSpear::DTI.::MtDTI::getID());
}

inline void cJob06IceSpearChargeShotSpear::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06IceSpearChargeShotSpear::DTI)->memFree(p_addr);
}

inline void* cJob06IceSpearMode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06IceSpearMode::DTI)->memAlloc(sz, align, ::cJob06IceSpearMode::DTI.::MtDTI::getID());
}

inline void cJob06IceSpearMode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06IceSpearMode::DTI)->memFree(p_addr);
}

inline void* cJob06IceSpearShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06IceSpearShot::DTI)->memAlloc(sz, align, ::cJob06IceSpearShot::DTI.::MtDTI::getID());
}

inline void cJob06IceSpearShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06IceSpearShot::DTI)->memFree(p_addr);
}

inline void* cJob06IceSpearShotEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06IceSpearShotEnd::DTI)->memAlloc(sz, align, ::cJob06IceSpearShotEnd::DTI.::MtDTI::getID());
}

inline void cJob06IceSpearShotEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06IceSpearShotEnd::DTI)->memFree(p_addr);
}

inline void cJob06IceSpearShotSpearPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06IceSpearShotSpearPre::DTI)->memFree(p_addr);
}

inline void* cJob06LightningAnchorShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06LightningAnchorShot::DTI)->memAlloc(sz, align, ::cJob06LightningAnchorShot::DTI.::MtDTI::getID());
}

inline void cJob06LightningAnchorShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06LightningAnchorShot::DTI)->memFree(p_addr);
}

inline void* cJob06MeteorFallBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallBegin::DTI)->memAlloc(sz, align, ::cJob06MeteorFallBegin::DTI.::MtDTI::getID());
}

inline void cJob06MeteorFallBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallBegin::DTI)->memFree(p_addr);
}

inline void* cJob06MeteorFallNextBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallNextBegin::DTI)->memAlloc(sz, align, ::cJob06MeteorFallNextBegin::DTI.::MtDTI::getID());
}

inline void cJob06MeteorFallNextBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallNextBegin::DTI)->memFree(p_addr);
}

inline void* cJob06MeteorFallPreShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallPreShot::DTI)->memAlloc(sz, align, ::cJob06MeteorFallPreShot::DTI.::MtDTI::getID());
}

inline void cJob06MeteorFallPreShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallPreShot::DTI)->memFree(p_addr);
}

inline void* cJob06MeteorFallShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallShot::DTI)->memAlloc(sz, align, ::cJob06MeteorFallShot::DTI.::MtDTI::getID());
}

inline void cJob06MeteorFallShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06MeteorFallShot::DTI)->memFree(p_addr);
}

inline void* cJob06PreClimbEnemyAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06PreClimbEnemyAttack::DTI)->memAlloc(sz, align, ::cJob06PreClimbEnemyAttack::DTI.::MtDTI::getID());
}

inline void cJob06PreClimbEnemyAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06PreClimbEnemyAttack::DTI)->memFree(p_addr);
}

inline void* cJob06ProminentSphereBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereBegin::DTI)->memAlloc(sz, align, ::cJob06ProminentSphereBegin::DTI.::MtDTI::getID());
}

inline void cJob06ProminentSphereBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereBegin::DTI)->memFree(p_addr);
}

inline void cJob06ProminentSphereControlSphere::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereControlSphere::DTI)->memFree(p_addr);
}

inline void cJob06ProminentSphereNextChant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereNextChant::DTI)->memFree(p_addr);
}

inline void cJob06ProminentSpherePreShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ProminentSpherePreShot::DTI)->memFree(p_addr);
}

inline void* cJob06ProminentSphereShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereShot::DTI)->memAlloc(sz, align, ::cJob06ProminentSphereShot::DTI.::MtDTI::getID());
}

inline void cJob06ProminentSphereShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob06ProminentSphereShot::DTI)->memFree(p_addr);
}
