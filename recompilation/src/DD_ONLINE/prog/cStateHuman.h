#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cGeneralPointPtr.h"
#include "cState.h"
#include "cpLockOn.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nHuman.h"
#include "sEffectExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cGeneralPoint;
class cGeneralPointPtr;
class cHumanCustomDodgeBeforeBase;
class cJob01AttackL_Charge_Begin;
class cJob02Custom01;
class cJob02Custom01_attack01;
class cJob05ProvokeLoop00;
class cJob05ProvokeLoopAir;
class cJob05ProvokeStart;
class cpChargeCtrl;
class cpJob07;
class cpKeyCommand;
class cpSlave;
namespace nKeyCommand { struct stKeyCommand; }
class rEffectProvider;
class uDDOModel;
class uHuman;
class uOmModel;

// Declarations
class cStateActBringOM;
class cStateActCatapult;
class cStateActCliff;
class cStateActClimbLadder;
class cStateActDead;
class cStateActDodgeAction;
class cStateActEnemyClimb;
class cStateActJob01AttackL;
class cStateActJob04CircleShift;
class cStateActJob05CS08;
class cStateActJob05CS12;
class cStateActJob07AttackL;
class cStateActJob07Custom11;
class cStateActJob07Endure;
class cStateActPutLever;
class cStateActSittingChair;
class cStateActStaminaOut;
class cStateBow;
class cStateChantBase;
class cStateHumanBase;
class cStateJob01Guard;
class cStateJob02Wire;
class cStateJob02_CS01;
class cStateJob04ChantCircle;
class cStateJob05ElementChange;
class cStateJob05ElementChangeA;
class cStateJob05ElementChangeB;
class cStateJob05Guard;
class cStateJob05GuardImpact;
class cStateJob05Provoke;
class cStateJob09ElementChange;
class cStateJob09GoldBody;
class cStateJob10LimitBreak;
class cStateMagicChant;
class cStateMagicShot;
class cStateSlipSlope;
class cStateWallClimb;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class cStateActJob05CS08 : public cStateActCatch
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
    cStateActJob05CS08();
    virtual ~cStateActJob05CS08() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    uHuman* mpHuman;  // offset: 0x30
    static MyDTI DTI;
};

class cStateHumanBase : public cStateAction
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
    cStateHumanBase();
    virtual ~cStateHumanBase() {}
    virtual void init();  // vtable slot 6
public:
    uHuman* mpHuman;  // offset: 0x30
    static MyDTI DTI;
};

class cStateJob01Guard : public cStateHumanBase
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
    cStateJob01Guard();
    virtual ~cStateJob01Guard() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void delegateGuard(uDDOModel* pTarget);
    bool isJustGuard();
private:
    cpLockOn::cLockOnTarget* mpLock;  // offset: 0x38
    uDDOModel* mpTarget;  // offset: 0x40
    f32 mJustTimer;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cStateJob02Wire : public cStateHumanBase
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
    cStateJob02Wire();
    virtual ~cStateJob02Wire() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    void adjustBottom();
private:
    bool mIsAdjustButtom;  // offset: 0x38
    MtVector3 mUpperDir;  // offset: 0x40
    f32 mUpperRate;  // offset: 0x50
    cpKeyCommand* mpKeyCommand;  // offset: 0x58
public:
    static MyDTI DTI;
};

class cStateJob02_CS01 : public cStateHumanBase
{
    friend class cJob02Custom01;
    friend class cJob02Custom01_attack01;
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
    cStateJob02_CS01();
    virtual ~cStateJob02_CS01() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    bool getRightFlag() const;
    void switch_LR();
    s32 getLoopNum() const;
    s32 getLoopNumMax() const;
    void decLoopNum();
    void setLoopNum(s32 loopNum);
    u32 getAttackTargetUID();
    void setAttackTargetUID(u32);
private:
    s32 mLoopNum;  // offset: 0x38
    s32 mLoopNumMax;  // offset: 0x3c
    bool mIsRight;  // offset: 0x40
    u32 mAttackTargetUID_CS01;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cStateJob05ElementChange : public cStateHumanBase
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
    cStateJob05ElementChange();
    virtual ~cStateJob05ElementChange() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
protected:
    u32 mElementChangeMode;  // offset: 0x38
    u32 mStep;  // offset: 0x3c
    u32 mStep2;  // offset: 0x40
    f32 mTime;  // offset: 0x44
    bool mIsCancel;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cStateJob05ElementChangeA : public cStateJob05ElementChange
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
    cStateJob05ElementChangeA();
    virtual ~cStateJob05ElementChangeA() {}
public:
    static MyDTI DTI;
};

class cStateJob05ElementChangeB : public cStateJob05ElementChange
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
    cStateJob05ElementChangeB();
    virtual ~cStateJob05ElementChangeB() {}
public:
    static MyDTI DTI;
};

class cStateJob05Guard : public cStateHumanBase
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
    cStateJob05Guard();
    virtual ~cStateJob05Guard() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void delegateGuard(uDDOModel* pTarget);
private:
    cpLockOn::cLockOnTarget* mpLock;  // offset: 0x38
    uDDOModel* mpTarget;  // offset: 0x40
    cpSlave* mpSlave;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cStateJob05GuardImpact : public cStateHumanBase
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
    cStateJob05GuardImpact();
    virtual ~cStateJob05GuardImpact() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    bool mBtnReleased;  // offset: 0x38
    u32 mRno;  // offset: 0x3c
    u32 mRnoSe;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cStateJob05Provoke : public cStateHumanBase
{
    friend class cJob05ProvokeLoop00;
    friend class cJob05ProvokeLoopAir;
    friend class cJob05ProvokeStart;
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
    cStateJob05Provoke();
    virtual ~cStateJob05Provoke() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void setHateUpEnable(bool flag);
    bool isHateUpEnable() const;
private:
    f32 mTimer;  // offset: 0x38
    bool mIsHateUpEnable;  // offset: 0x3c
    nHuman::HM_SKILL_LV mSkillLv;  // offset: 0x40
    f32 mAddHate;  // offset: 0x44
    f32 mSubHate;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cStateJob09ElementChange : public cStateHumanBase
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
    cStateJob09ElementChange();
    virtual ~cStateJob09ElementChange() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
protected:
    u32 mStep;  // offset: 0x38
    u32 mStep2;  // offset: 0x3c
public:
    static MyDTI DTI;
};

class cStateJob09GoldBody : public cStateHumanBase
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
    cStateJob09GoldBody();
    virtual ~cStateJob09GoldBody() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
protected:
    u32 mStep;  // offset: 0x38
    bool mCancleReservationAir;  // offset: 0x3c
public:
    static MyDTI DTI;
};

class cStateJob10LimitBreak : public cStateHumanBase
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
    cStateJob10LimitBreak();
    virtual ~cStateJob10LimitBreak() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateMagicChant : public cStateHumanBase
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
    cStateMagicChant();
    virtual ~cStateMagicChant() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void setSynchronizeEffect(u64 syncFlag, sEffectExt::EFC_END_TYPE endType, rEffectProvider* pEPV, s32 IndexNo, s32 ElementNo, s32 JointNo, const MtVector3& offset);
    u32 getChantAct();
    void endChantCommand();
private:
    void MagicCommandProc();
    void job04Init();
    void job05Init();
    void job06Init();
    void moveSub();
    void setMagicSeType(u32 type);
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    bool mIsOnce;  // offset: 0x40
    bool mIsCustomSkill;  // offset: 0x41
    bool mChantLv;  // offset: 0x42
    bool mIsChantComplete;  // offset: 0x43
    bool mIsChantEnd;  // offset: 0x44
    u32 mOldSuccessNum;  // offset: 0x48
    u32 mChantActNo;  // offset: 0x4c
    f32 mCommandBeginCont;  // offset: 0x50
    bool mIsCallChant2Se;  // offset: 0x54
    u32 mStartSeNo;  // offset: 0x58
    u32 mStartAfterSeNo;  // offset: 0x5c
    u32 mCompLv1SeNo;  // offset: 0x60
    u32 mCompLv2SeNo;  // offset: 0x64
    u32 mChant2SeNo;  // offset: 0x68
    f32 mChant2SeFrame;  // offset: 0x6c
    s32 mIndexEf;  // offset: 0x70
    u32 mChantStartNo;  // offset: 0x74
    u32 mChantFinishNo;  // offset: 0x78
    bool mIsChantFinishEff;  // offset: 0x7c
    bool mIsUseChantCommand;  // offset: 0x7d
    bool mIsIsChant2;  // offset: 0x7e
    f32 mNeedChantTime;  // offset: 0x80
    f32 mNeedChant2Time;  // offset: 0x84
    f32 mChant2Timer;  // offset: 0x88
    bool mIsChant2End;  // offset: 0x8c
    f32 mChantTimer;  // offset: 0x90
public:
    static MyDTI DTI;
private:
    static const u64 CHANT_ALL = 1970324836974592;
};

class cStateMagicShot : public cStateHumanBase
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
    cStateMagicShot();
    virtual ~cStateMagicShot() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    bool mIsCanMoveCamera;  // offset: 0x38
public:
    static MyDTI DTI;
};

class cStateSlipSlope : public cStateHumanBase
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
    cStateSlipSlope();
    virtual ~cStateSlipSlope() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateWallClimb : public cStateHumanBase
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
    cStateWallClimb();
    virtual ~cStateWallClimb() {}
    virtual void init();  // vtable slot 6
    virtual void final();  // vtable slot 8
    void updateIK();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cStateActBringOM : public cStateHumanBase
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
    cStateActBringOM();
    virtual ~cStateActBringOM() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    void checkNeedReleseOm();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
    uOmModel* mpOmModel;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cStateActCatapult : public cStateHumanBase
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
    cStateActCatapult();
    virtual ~cStateActCatapult() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cStateActCliff : public cStateHumanBase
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
    cStateActCliff();
    virtual ~cStateActCliff() {}
    virtual void init();  // vtable slot 6
    virtual void final();  // vtable slot 8
    void updateIK();
    void calcIKPos();
    bool checkIkEnable(bool isRight);
public:
    MtVector3 mIKPos[2];  // offset: 0x40
    static MyDTI DTI;
};

class cStateActClimbLadder : public cStateHumanBase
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
    cStateActClimbLadder();
    virtual ~cStateActClimbLadder() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cStateActDead : public cStateHumanBase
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
    cStateActDead();
    virtual ~cStateActDead() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    u32 mActDeadRno;  // offset: 0x38
public:
    static MyDTI DTI;
};

class cStateActDodgeAction : public cStateHumanBase
{
    friend class cHumanCustomDodgeBeforeBase;
    friend class cpJob07;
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
    cStateActDodgeAction();
    virtual ~cStateActDodgeAction();
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void resetInfo();
    void setDodgeLockOnTarget(cGeneralPoint* ptr);
    MtVector3 getDodgeLockOnTargetPos();
    void setDodgeTargetUID(u32 id);
    u32 getDodgeTargetUID();
    void noticeDodgeSuccess();
    bool isDodgeSuccess();
private:
    cGeneralPointPtr mDodgeLockOnTarget;  // offset: 0x38
    u32 mDodgeTargetUID;  // offset: 0x48
    bool mIsDodgeSuccess;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cStateActEnemyClimb : public cStateHumanBase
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
    cStateActEnemyClimb();
    virtual ~cStateActEnemyClimb() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void updateIK();
private:
    void checkShakeDamage();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
    f32 mJoltTimer;  // offset: 0x60
    f32 mAttackTimer;  // offset: 0x64
    MtVector3 mOldPos;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cStateActJob01AttackL : public cStateHumanBase
{
    friend class cJob01AttackL_Charge_Begin;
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
    cStateActJob01AttackL();
    virtual ~cStateActJob01AttackL() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void setKeyCommand();
    bool getIsChangeCommand();
    void stopEffect();
private:
    bool mIsEffectActive;  // offset: 0x38
    cpKeyCommand* mpKeyCommand;  // offset: 0x40
    bool mIsChangeCommand;  // offset: 0x48
    bool mIsLv2;  // offset: 0x49
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cStateActJob04CircleShift : public cStateHumanBase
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
    cStateActJob04CircleShift();
    virtual ~cStateActJob04CircleShift() {}
    virtual void init();  // vtable slot 6
    void shiftSetup();
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void endShift();
private:
    bool mIsChangedKey;  // offset: 0x38
    bool mIsRecoverCircle;  // offset: 0x39
    bool mIsCalledSe;  // offset: 0x3a
public:
    static MyDTI DTI;
};

class cStateActJob05CS12 : public cStateHumanBase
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
    cStateActJob05CS12();
    virtual ~cStateActJob05CS12() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateActJob07AttackL : public cStateHumanBase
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
    cStateActJob07AttackL();
    virtual ~cStateActJob07AttackL() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void chargeInit(f32 time, bool flg);
    void effectInit(u64 no, u32 index, const MtVector3& pos);
    bool getIsChangeCommand();
    void stopEffect();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    bool mIsChangeCommand;  // offset: 0x40
    bool mIsEffectActive;  // offset: 0x41
    bool mIsChargeActive;  // offset: 0x42
    bool mIsLv2;  // offset: 0x43
    f32 mTimer;  // offset: 0x44
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cStateActJob07Custom11 : public cStateHumanBase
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
    cStateActJob07Custom11();
    virtual ~cStateActJob07Custom11() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void chargeInit();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
    cpChargeCtrl* mpCharge;  // offset: 0x60
    bool mIsCharged;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cStateActJob07Endure : public cStateHumanBase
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
    cStateActJob07Endure();
    virtual ~cStateActJob07Endure() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateActPutLever : public cStateHumanBase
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
    cStateActPutLever();
    virtual ~cStateActPutLever() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void setKeyCommad();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
    uOmModel* mpOmModel;  // offset: 0x60
    bool mIsItemMode;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cStateActSittingChair : public cStateHumanBase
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
    cStateActSittingChair();
    virtual ~cStateActSittingChair() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void setKeyCommad();
private:
    void invEtherHuman();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
    uOmModel* mpOmModel;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cStateActStaminaOut : public cStateHumanBase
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
    cStateActStaminaOut();
    virtual ~cStateActStaminaOut() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
    void resetKeyCommand();
private:
    cpKeyCommand* mpKeyCommand;  // offset: 0x38
    nDDOUtility::cArray<nKeyCommand::stKeyCommand*, 4> mCommandTblList;  // offset: 0x40
public:
    static MyDTI DTI;
};

class cStateBow : public cStateHumanBase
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
    cStateBow();
    virtual ~cStateBow() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
public:
    static MyDTI DTI;
};

class cStateChantBase : public cStateHumanBase
{
    friend class cStateJob04ChantCircle;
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
    cStateChantBase();
    virtual ~cStateChantBase() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
protected:
    bool mIsOnce;  // offset: 0x38
    bool mIsChantComplete;  // offset: 0x39
public:
    static MyDTI DTI;
};

class cStateJob04ChantCircle : public cStateChantBase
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
    cStateJob04ChantCircle();
    virtual ~cStateJob04ChantCircle() {}
    virtual void init();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void final();  // vtable slot 8
private:
    bool mIsOnce;  // offset: 0x3a
    bool mIsChantComplete;  // offset: 0x3b
    s32 mIndexEf;  // offset: 0x3c
public:
    static MyDTI DTI;
};

inline void* cStateActBringOM::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActBringOM::cStateActBringOM() : mCommandTblList() {
    this->mpOmModel = nullptr;
    this->::cStateAction::mDefaultEndAction = 90;
    this->::cStateAction::mDefaultLandAction = 96;
    this->::cStateAction::mDefaultFallAction = 97;
}

inline void* cStateActCatapult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActCatapult::cStateActCatapult() : mCommandTblList() {
    this->mpKeyCommand = nullptr;
}

inline void* cStateActCliff::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActCliff::cStateActCliff() {
}

inline void* cStateActClimbLadder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActClimbLadder::cStateActClimbLadder() : mCommandTblList() {
}

inline void* cStateActDead::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActDead::cStateActDead() {
}

inline void* cStateActDodgeAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActDodgeAction::~cStateActDodgeAction() {
}

inline void cStateActDodgeAction::setDodgeLockOnTarget(cGeneralPoint* ptr) {
    if (this->mDodgeLockOnTarget.mRefIdx > -1) {
        this->mDodgeLockOnTarget.mpPtr = ptr;
    }
}

inline u32 cStateActDodgeAction::getDodgeTargetUID() {
    return this->mDodgeTargetUID;
}

inline bool cStateActDodgeAction::isDodgeSuccess() {
    return this->mIsDodgeSuccess;
}

inline void* cStateActEnemyClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActEnemyClimb::cStateActEnemyClimb() {
    this->::cStateAction::mDefaultEndAction = 38;
}

inline void* cStateActJob01AttackL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob01AttackL::cStateActJob01AttackL() : mCommandTblList() {
}

inline void* cStateActJob04CircleShift::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob04CircleShift::cStateActJob04CircleShift() {
    this->mIsChangedKey = false;
    this->mIsRecoverCircle = false;
    this->mIsCalledSe = false;
}

inline void* cStateActJob05CS08::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob05CS08::cStateActJob05CS08() {
    this->::cStateAction::mDefaultEndAction = 4124;
    this->::cStateAction::mDefaultLandAction = 14;
    this->::cStateAction::mDefaultFallAction = 25;
}

inline void* cStateActJob05CS12::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob05CS12::cStateActJob05CS12() {
    this->::cStateAction::mDefaultEndAction = 4146;
    this->::cStateAction::mDefaultLandAction = 14;
    this->::cStateAction::mDefaultFallAction = 25;
}

inline void* cStateActJob07AttackL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob07AttackL::cStateActJob07AttackL() : mCommandTblList() {
}

inline void* cStateActJob07Custom11::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob07Custom11::cStateActJob07Custom11() : mCommandTblList() {
    this->mpKeyCommand = nullptr;
}

inline void* cStateActJob07Endure::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActJob07Endure::cStateActJob07Endure() {
}

inline void* cStateActPutLever::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActPutLever::cStateActPutLever() : mCommandTblList() {
    this->mpOmModel = nullptr;
}

inline void* cStateActSittingChair::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActSittingChair::cStateActSittingChair() : mCommandTblList() {
    this->mpOmModel = nullptr;
    this->::cStateAction::mDefaultEndAction = 220;
}

inline void* cStateActStaminaOut::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateActStaminaOut::cStateActStaminaOut() : mCommandTblList() {
}

inline void* cStateBow::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateBow::cStateBow() {
}

inline void* cStateChantBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateChantBase::cStateChantBase() {
}

inline void* cStateHumanBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateHumanBase::cStateHumanBase() {
    this->::cStateAction::mDefaultEndAction = 0;
    this->::cStateAction::mDefaultLandAction = 14;
    this->::cStateAction::mDefaultFallAction = 25;
}

inline void* cStateJob01Guard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob01Guard::cStateJob01Guard() {
    this->mJustTimer = 0.0f;
    this->mpTarget = nullptr;
    this->mpLock = nullptr;
}

inline void* cStateJob02Wire::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob02Wire::cStateJob02Wire() {
    this->mpKeyCommand = nullptr;
    this->::cStateAction::mDefaultEndAction = 0;
    this->::cStateAction::mDefaultLandAction = 14;
    this->::cStateAction::mDefaultFallAction = 25;
}

inline void* cStateJob02_CS01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob02_CS01::cStateJob02_CS01() {
    this->mLoopNum = 0;
    this->mLoopNumMax = 0;
    this->mIsRight = false;
    this->mAttackTargetUID_CS01 = 0;
}

inline void* cStateJob04ChantCircle::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob04ChantCircle::cStateJob04ChantCircle() {
}

inline void* cStateJob05ElementChange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob05ElementChange::cStateJob05ElementChange() {
    this->mElementChangeMode = 0;
    this->::cStateAction::mDefaultEndAction = 8220;
    this->::cStateAction::mDefaultLandAction = 8224;
}

inline void* cStateJob05ElementChangeA::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob05ElementChangeA::cStateJob05ElementChangeA() {
    this->::cStateAction::mDefaultEndAction = 8220;
    this->::cStateAction::mDefaultLandAction = 8224;
    this->::cStateJob05ElementChange::mElementChangeMode = 0;
}

inline void* cStateJob05ElementChangeB::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob05ElementChangeB::cStateJob05ElementChangeB() {
    this->::cStateAction::mDefaultEndAction = 8222;
    this->::cStateAction::mDefaultLandAction = 8225;
    this->::cStateJob05ElementChange::mElementChangeMode = 1;
}

inline void* cStateJob05Guard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob05Guard::cStateJob05Guard() {
    this->mpSlave = nullptr;
    this->mpTarget = nullptr;
    this->mpLock = nullptr;
}

inline void* cStateJob05GuardImpact::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob05GuardImpact::cStateJob05GuardImpact() {
    this->mBtnReleased = false;
    this->mRno = 0;
    this->mRnoSe = 0;
}

inline void* cStateJob05Provoke::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob05Provoke::cStateJob05Provoke() {
    this->::cStateAction::mDefaultEndAction = 8196;
    this->::cStateAction::mDefaultLandAction = 8200;
}

inline void* cStateJob09ElementChange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob09ElementChange::cStateJob09ElementChange() {
    this->::cStateAction::mDefaultEndAction = 4110;
}

inline void* cStateJob09GoldBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob09GoldBody::cStateJob09GoldBody() {
    this->::cStateAction::mDefaultEndAction = 4110;
    this->mCancleReservationAir = false;
    this->mStep = 0;
}

inline void* cStateJob10LimitBreak::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateJob10LimitBreak::cStateJob10LimitBreak() {
}

inline void* cStateMagicChant::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateMagicChant::cStateMagicChant() {
}

inline u32 cStateMagicChant::getChantAct() {
    return this->mChantActNo;
}

inline void* cStateMagicShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateMagicShot::cStateMagicShot() {
}

inline void* cStateSlipSlope::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateSlipSlope::cStateSlipSlope() {
    this->::cStateAction::mDefaultEndAction = 192;
}

inline void* cStateWallClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cStateWallClimb::cStateWallClimb() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpChantCommand.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"

inline bool cStateActCliff::checkIkEnable(bool isRight) {
    MtVector3 pos;
    MtVector3 ikPos;
    if (isRight) {
        pos = mpHuman->getJointFromNo(8)->getWorldPos();
        ikPos = mIKPos[0];
    } else {
        pos = mpHuman->getJointFromNo(12)->getWorldPos();
        ikPos = mIKPos[1];
    }
    MtVector3 dir = mpHuman->mQuat.getDirection();
    dir.y = 0.0f;
    if (dir.lengthSq() <= 0.001f) {
        return false;
    }
    dir = dir.normalizeFast();
    MtVector3 vec = pos - ikPos;
    vec.y = 0.0f;
    if (vec.lengthSq() <= 0.001f) {
        return true;
    }
    if (vec.innerProduct(dir) <= 0.0f) {
        return false;
    }
    return true;
}

inline cStateActDodgeAction::cStateActDodgeAction() {
    // unproven
}

inline void cStateActDodgeAction::noticeDodgeSuccess() {
    mIsDodgeSuccess = true;
}

inline void* cStateActDodgeAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActDodgeAction::DTI)->memAlloc(sz, align, ::cStateActDodgeAction::DTI.::MtDTI::getID());
}

inline void cStateActSittingChair::invEtherHuman() {
    if (mpHuman != nullptr && mpHuman->getCtrl() != nullptr) {
        if (!mpHuman->getCtrl()->isDispEnable() || mpHuman->getCtrl()->mIsFadeOut) {
            return;
        }
    }
    if (!mpHuman->isMaster()) {
        uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        if (pPlayer != nullptr) {
            if ((pPlayer->getWorldPos() - mpHuman->getWorldPos()).length() < 50.0f) {
                mpHuman->startChangeTrp(0.0f, 15.0f);
            } else {
                mpHuman->startChangeTrp(1.0f, 15.0f);
            }
        }
    }
}

inline void cStateJob02_CS01::decLoopNum() {
    // unproven
    mLoopNum--;
}

inline s32 cStateJob02_CS01::getLoopNum() const {
    return mLoopNum;
}

inline bool cStateJob02_CS01::getRightFlag() const {
    return mIsRight;
}

inline void cStateJob02_CS01::switch_LR() {
    // unproven
    mIsRight = !mIsRight;
}

inline bool cStateJob05Provoke::isHateUpEnable() const {
    return mIsHateUpEnable;
}

inline void* cStateActBringOM::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActBringOM::DTI)->memAlloc(sz, align, ::cStateActBringOM::DTI.::MtDTI::getID());
}

inline void cStateActBringOM::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActBringOM::DTI)->memFree(p_addr);
}

inline void* cStateActCatapult::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActCatapult::DTI)->memAlloc(sz, align, ::cStateActCatapult::DTI.::MtDTI::getID());
}

inline void cStateActCatapult::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActCatapult::DTI)->memFree(p_addr);
}

inline void* cStateActCliff::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActCliff::DTI)->memAlloc(sz, align, ::cStateActCliff::DTI.::MtDTI::getID());
}

inline void cStateActCliff::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActCliff::DTI)->memFree(p_addr);
}

inline void* cStateActClimbLadder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActClimbLadder::DTI)->memAlloc(sz, align, ::cStateActClimbLadder::DTI.::MtDTI::getID());
}

inline void cStateActClimbLadder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActClimbLadder::DTI)->memFree(p_addr);
}

inline void* cStateActDead::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActDead::DTI)->memAlloc(sz, align, ::cStateActDead::DTI.::MtDTI::getID());
}

inline void cStateActDead::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActDead::DTI)->memFree(p_addr);
}

inline void cStateActDodgeAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActDodgeAction::DTI)->memFree(p_addr);
}

inline void* cStateActEnemyClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActEnemyClimb::DTI)->memAlloc(sz, align, ::cStateActEnemyClimb::DTI.::MtDTI::getID());
}

inline void cStateActEnemyClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActEnemyClimb::DTI)->memFree(p_addr);
}

inline void* cStateActJob01AttackL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob01AttackL::DTI)->memAlloc(sz, align, ::cStateActJob01AttackL::DTI.::MtDTI::getID());
}

inline void cStateActJob01AttackL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob01AttackL::DTI)->memFree(p_addr);
}

inline void* cStateActJob04CircleShift::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob04CircleShift::DTI)->memAlloc(sz, align, ::cStateActJob04CircleShift::DTI.::MtDTI::getID());
}

inline void cStateActJob04CircleShift::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob04CircleShift::DTI)->memFree(p_addr);
}

inline void* cStateActJob05CS08::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob05CS08::DTI)->memAlloc(sz, align, ::cStateActJob05CS08::DTI.::MtDTI::getID());
}

inline void cStateActJob05CS08::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob05CS08::DTI)->memFree(p_addr);
}

inline void* cStateActJob05CS12::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob05CS12::DTI)->memAlloc(sz, align, ::cStateActJob05CS12::DTI.::MtDTI::getID());
}

inline void cStateActJob05CS12::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob05CS12::DTI)->memFree(p_addr);
}

inline void* cStateActJob07AttackL::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob07AttackL::DTI)->memAlloc(sz, align, ::cStateActJob07AttackL::DTI.::MtDTI::getID());
}

inline void cStateActJob07AttackL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob07AttackL::DTI)->memFree(p_addr);
}

inline void* cStateActJob07Custom11::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob07Custom11::DTI)->memAlloc(sz, align, ::cStateActJob07Custom11::DTI.::MtDTI::getID());
}

inline void cStateActJob07Custom11::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob07Custom11::DTI)->memFree(p_addr);
}

inline void* cStateActJob07Endure::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActJob07Endure::DTI)->memAlloc(sz, align, ::cStateActJob07Endure::DTI.::MtDTI::getID());
}

inline void cStateActJob07Endure::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActJob07Endure::DTI)->memFree(p_addr);
}

inline void* cStateActPutLever::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActPutLever::DTI)->memAlloc(sz, align, ::cStateActPutLever::DTI.::MtDTI::getID());
}

inline void cStateActPutLever::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActPutLever::DTI)->memFree(p_addr);
}

inline void* cStateActSittingChair::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActSittingChair::DTI)->memAlloc(sz, align, ::cStateActSittingChair::DTI.::MtDTI::getID());
}

inline void cStateActSittingChair::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActSittingChair::DTI)->memFree(p_addr);
}

inline void* cStateActStaminaOut::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateActStaminaOut::DTI)->memAlloc(sz, align, ::cStateActStaminaOut::DTI.::MtDTI::getID());
}

inline void cStateActStaminaOut::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateActStaminaOut::DTI)->memFree(p_addr);
}

inline void* cStateBow::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateBow::DTI)->memAlloc(sz, align, ::cStateBow::DTI.::MtDTI::getID());
}

inline void cStateBow::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateBow::DTI)->memFree(p_addr);
}

inline void* cStateChantBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateChantBase::DTI)->memAlloc(sz, align, ::cStateChantBase::DTI.::MtDTI::getID());
}

inline void cStateChantBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateChantBase::DTI)->memFree(p_addr);
}

inline void* cStateHumanBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateHumanBase::DTI)->memAlloc(sz, align, ::cStateHumanBase::DTI.::MtDTI::getID());
}

inline void cStateHumanBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateHumanBase::DTI)->memFree(p_addr);
}

inline void* cStateJob01Guard::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob01Guard::DTI)->memAlloc(sz, align, ::cStateJob01Guard::DTI.::MtDTI::getID());
}

inline void cStateJob01Guard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob01Guard::DTI)->memFree(p_addr);
}

inline void* cStateJob02Wire::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob02Wire::DTI)->memAlloc(sz, align, ::cStateJob02Wire::DTI.::MtDTI::getID());
}

inline void cStateJob02Wire::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob02Wire::DTI)->memFree(p_addr);
}

inline void* cStateJob02_CS01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob02_CS01::DTI)->memAlloc(sz, align, ::cStateJob02_CS01::DTI.::MtDTI::getID());
}

inline void cStateJob02_CS01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob02_CS01::DTI)->memFree(p_addr);
}

inline void* cStateJob04ChantCircle::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob04ChantCircle::DTI)->memAlloc(sz, align, ::cStateJob04ChantCircle::DTI.::MtDTI::getID());
}

inline void cStateJob04ChantCircle::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob04ChantCircle::DTI)->memFree(p_addr);
}

inline void* cStateJob05ElementChange::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob05ElementChange::DTI)->memAlloc(sz, align, ::cStateJob05ElementChange::DTI.::MtDTI::getID());
}

inline void cStateJob05ElementChange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob05ElementChange::DTI)->memFree(p_addr);
}

inline void* cStateJob05ElementChangeA::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob05ElementChangeA::DTI)->memAlloc(sz, align, ::cStateJob05ElementChangeA::DTI.::MtDTI::getID());
}

inline void cStateJob05ElementChangeA::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob05ElementChangeA::DTI)->memFree(p_addr);
}

inline void* cStateJob05ElementChangeB::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob05ElementChangeB::DTI)->memAlloc(sz, align, ::cStateJob05ElementChangeB::DTI.::MtDTI::getID());
}

inline void cStateJob05ElementChangeB::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob05ElementChangeB::DTI)->memFree(p_addr);
}

inline void* cStateJob05Guard::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob05Guard::DTI)->memAlloc(sz, align, ::cStateJob05Guard::DTI.::MtDTI::getID());
}

inline void cStateJob05Guard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob05Guard::DTI)->memFree(p_addr);
}

inline void* cStateJob05GuardImpact::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob05GuardImpact::DTI)->memAlloc(sz, align, ::cStateJob05GuardImpact::DTI.::MtDTI::getID());
}

inline void cStateJob05GuardImpact::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob05GuardImpact::DTI)->memFree(p_addr);
}

inline void* cStateJob05Provoke::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob05Provoke::DTI)->memAlloc(sz, align, ::cStateJob05Provoke::DTI.::MtDTI::getID());
}

inline void cStateJob05Provoke::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob05Provoke::DTI)->memFree(p_addr);
}

inline void* cStateJob09ElementChange::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob09ElementChange::DTI)->memAlloc(sz, align, ::cStateJob09ElementChange::DTI.::MtDTI::getID());
}

inline void cStateJob09ElementChange::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob09ElementChange::DTI)->memFree(p_addr);
}

inline void* cStateJob09GoldBody::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob09GoldBody::DTI)->memAlloc(sz, align, ::cStateJob09GoldBody::DTI.::MtDTI::getID());
}

inline void cStateJob09GoldBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob09GoldBody::DTI)->memFree(p_addr);
}

inline void* cStateJob10LimitBreak::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateJob10LimitBreak::DTI)->memAlloc(sz, align, ::cStateJob10LimitBreak::DTI.::MtDTI::getID());
}

inline void cStateJob10LimitBreak::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateJob10LimitBreak::DTI)->memFree(p_addr);
}

inline void* cStateMagicChant::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateMagicChant::DTI)->memAlloc(sz, align, ::cStateMagicChant::DTI.::MtDTI::getID());
}

inline void cStateMagicChant::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateMagicChant::DTI)->memFree(p_addr);
}

inline void cStateMagicChant::MagicCommandProc() {
    if (!this->::cStateHumanBase::mpHuman->::uDDOModel::isMaster()) {
        return;
    }
    if (this->::cStateHumanBase::mpHuman->mpChantCommand == nullptr) {
        return;
    }
    if (!this->::cStateHumanBase::mpHuman->mpChantCommand->mIsBeginCommand) {
        return;
    }
    if (this->::cStateHumanBase::mpHuman->mpChantCommand->mChantSuccessCnt_Gi != this->mOldSuccessNum) {
        this->::cStateHumanBase::mpHuman->::uDDOModel::requestOutline(12u);
    }
    this->mOldSuccessNum = this->::cStateHumanBase::mpHuman->mpChantCommand->mChantSuccessCnt_Gi;
}

inline void* cStateMagicShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateMagicShot::DTI)->memAlloc(sz, align, ::cStateMagicShot::DTI.::MtDTI::getID());
}

inline void cStateMagicShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateMagicShot::DTI)->memFree(p_addr);
}

inline void* cStateSlipSlope::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateSlipSlope::DTI)->memAlloc(sz, align, ::cStateSlipSlope::DTI.::MtDTI::getID());
}

inline void cStateSlipSlope::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateSlipSlope::DTI)->memFree(p_addr);
}

inline void* cStateWallClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cStateWallClimb::DTI)->memAlloc(sz, align, ::cStateWallClimb::DTI.::MtDTI::getID());
}

inline void cStateWallClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cStateWallClimb::DTI)->memFree(p_addr);
}
