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
#include "cpInput.h"
#include "cpShlShotCtrl.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cHumanCustomBase;
class cJumpParamCtrl;

// Declarations
class cJob04AttackAirLEnd;
class cJob04AttackAirS;
class cJob04AttackLEnd;
class cJob04AttackS;
class cJob04BulastOption;
class cJob04BulastOptionPre;
class cJob04CircleShift;
class cJob04CircleShiftBegin;
class cJob04CircleShiftEnd;
class cJob04Custom03Shot;
class cJob04Custom04Shot;
class cJob04Custom10Shot;
class cJob04CustomCircleShot;
class cJob04Floating;
class cJob04HolyWind;
class cJob04NormalCircleShot;
class cJob04PreAttackAirS;
class cJob04PreAttackS;
class cJob04PreClimbEnemyAttack;
class cJob04ShortChargeEnd;
class cJob04ShortChargeShot;
class cJob04SoulImpact;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cHmMagicChantCustomBase = cHmMagicChant<cHumanCustomBase>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cJob04AttackAirLEnd : public cHumanActBase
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
    f32 mTimer;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob04AttackAirS : public cHumanActBase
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
    cJob04AttackAirS();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    u32 mTargetId;  // offset: 0x44
    s32 mLockOnIndex;  // offset: 0x48
    MtVector3 mTargetPos;  // offset: 0x50
    s32 mSeqCnt;  // offset: 0x60
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x68
public:
    static MyDTI DTI;
};

class cJob04AttackLEnd : public cHumanActBase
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
    u32 mPhase;  // offset: 0x44
    static MyDTI DTI;
};

class cJob04AttackS : public cHumanActBase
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
    cJob04AttackS();
    virtual void init();  // vtable slot 7
    virtual void preInit();  // vtable slot 6
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsShot;  // offset: 0x41
    u32 mTargetId;  // offset: 0x44
    s32 mLockOnIndex;  // offset: 0x48
    MtVector3 mTargetPos;  // offset: 0x50
    MtVector3 mShotVec;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cJob04BulastOptionPre : public cHmMagicChantCustomPreShot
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

class cJob04CircleShift : public cHumanActBase
{
public:
    enum CIRCLE_SHIFT_MOVE_TYPE
    {
        CIRCLE_SHIFT_MOVE_TYPE_BEGIN = 0,
        CIRCLE_SHIFT_MOVE_TYPE_MOVE = 1,
        CIRCLE_SHIFT_MOVE_TYPE_TURN = 2,
        CIRCLE_SHIFT_MOVE_TYPE_WAIT = 3,
    };
    enum CIRCLE_SHIFT_TURN_TYPE
    {
        CIRCLE_SHIFT_TURN_LEFT = 0,
        CIRCLE_SHIFT_TURN_RIGHT = 1,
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
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    void moveTop();
    void moveBot();
    void turnTurn();
    bool checkChantAction();
    bool checkChantTurn();
private:
    u32 mCustomSkillAct;  // offset: 0x44
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x48
    u32 mTopAct;  // offset: 0x50
    u32 mBotAct;  // offset: 0x54
    u32 mTurnType;  // offset: 0x58
    f32 mOldAngle;  // offset: 0x5c
    f32 mBeforeAct;  // offset: 0x60
    bool mIsMove;  // offset: 0x64
public:
    static MyDTI DTI;
};

class cJob04CircleShiftBegin : public cHumanActBase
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

class cJob04CircleShiftEnd : public cHumanActBase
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
    cJob04CircleShiftEnd();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mIsEndShift;  // offset: 0x41
    u32 mUsingShlCount;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob04Custom03Shot : public cHmMagicChantCustomShot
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
    virtual void magicEnd();  // vtable slot 18
public:
    static MyDTI DTI;
};

class cJob04Custom04Shot : public cHmMagicChantCustomShot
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
    virtual void magicEnd();  // vtable slot 18
public:
    static MyDTI DTI;
};

class cJob04Custom10Shot : public cHmMagicChantCustomShot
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
    virtual void magicEnd();  // vtable slot 18
public:
    static MyDTI DTI;
};

class cJob04CustomCircleShot : public cHmMagicChantCustomShot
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

class cJob04Floating : public cHumanActBase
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

class cJob04HolyWind : public cHmMagicChantCustomShot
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

class cJob04NormalCircleShot : public cHmMagicChantNormalShot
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

class cJob04PreAttackAirS : public cHumanActBase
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
    s32 mSeqCnt;  // offset: 0x44
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob04PreAttackS : public cHumanActBase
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
    s32 mSeqCnt;  // offset: 0x44
    s32 mChargeCount;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob04PreClimbEnemyAttack : public cHumanActEnemyClimbBase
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

class cJob04ShortChargeEnd : public cHumanCustomBase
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

class cJob04ShortChargeShot : public cHmMagicChantCustomBase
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
    cJob04ShortChargeShot();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    f32 mStaminaCount;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cJob04SoulImpact : public cHumanActDead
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

class cJob04BulastOption : public cJob04CustomCircleShot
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
    virtual void MotInit();  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cJob04AttackAirLEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04AttackAirS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04AttackLEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04BulastOption::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04BulastOptionPre::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04CircleShift::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04CircleShiftBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04CircleShiftEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cJob04CircleShiftEnd::cJob04CircleShiftEnd() {
    this->mIsEndShift = false;
    this->mUsingShlCount = 0;
}

inline void* cJob04Custom03Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04Custom04Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04Custom10Shot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04CustomCircleShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04Floating::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04HolyWind::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04NormalCircleShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04PreAttackAirS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04PreAttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04PreClimbEnemyAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04ShortChargeEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04ShortChargeShot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob04SoulImpact::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cJob04CircleShift::moveBot() {
    mpHuman->setDDOMotion(MOT_BASE, mBotAct, false, 1, 15.0f, 0.0f, 1.0f);
}

inline void cJob04CircleShift::moveTop() {
    mpHuman->setDDOMotion(MOT_BLEND1, mTopAct, false, 0, 15.0f, 0.0f, 1.0f);
}

inline cJob04ShortChargeShot::cJob04ShortChargeShot() {
    mStaminaCount = 0.0f;
}

inline MtAllocator* cJob04ShortChargeShot::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob04ShortChargeShot::DTI);
}

inline void* cJob04ShortChargeShot::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob04ShortChargeShot::DTI.::MtDTI::getID());
}

inline void* cJob04AttackAirLEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04AttackAirLEnd::DTI)->memAlloc(sz, align, ::cJob04AttackAirLEnd::DTI.::MtDTI::getID());
}

inline void cJob04AttackAirLEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04AttackAirLEnd::DTI)->memFree(p_addr);
}

inline void* cJob04AttackAirS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04AttackAirS::DTI)->memAlloc(sz, align, ::cJob04AttackAirS::DTI.::MtDTI::getID());
}

inline void cJob04AttackAirS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04AttackAirS::DTI)->memFree(p_addr);
}

inline cJob04AttackAirS::cJob04AttackAirS() {
    this->mTargetId = 0;
    this->mLockOnIndex = 0;
    this->mTargetPos = ::MtVector3::Zero;
}

inline void* cJob04AttackLEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04AttackLEnd::DTI)->memAlloc(sz, align, ::cJob04AttackLEnd::DTI.::MtDTI::getID());
}

inline void cJob04AttackLEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04AttackLEnd::DTI)->memFree(p_addr);
}

inline void* cJob04AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04AttackS::DTI)->memAlloc(sz, align, ::cJob04AttackS::DTI.::MtDTI::getID());
}

inline void cJob04AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04AttackS::DTI)->memFree(p_addr);
}

inline cJob04AttackS::cJob04AttackS() {
    this->mTargetId = 0;
    this->mLockOnIndex = 0;
    this->mTargetPos = ::MtVector3::Zero;
    this->mShotVec = ::MtVector3::Zero;
    this->mIsShot = false;
}

inline void* cJob04BulastOption::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04BulastOption::DTI)->memAlloc(sz, align, ::cJob04BulastOption::DTI.::MtDTI::getID());
}

inline void cJob04BulastOption::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04BulastOption::DTI)->memFree(p_addr);
}

inline void* cJob04BulastOptionPre::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04BulastOptionPre::DTI)->memAlloc(sz, align, ::cJob04BulastOptionPre::DTI.::MtDTI::getID());
}

inline void cJob04BulastOptionPre::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04BulastOptionPre::DTI)->memFree(p_addr);
}

inline void* cJob04CircleShift::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04CircleShift::DTI)->memAlloc(sz, align, ::cJob04CircleShift::DTI.::MtDTI::getID());
}

inline void cJob04CircleShift::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04CircleShift::DTI)->memFree(p_addr);
}

inline void* cJob04CircleShiftBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04CircleShiftBegin::DTI)->memAlloc(sz, align, ::cJob04CircleShiftBegin::DTI.::MtDTI::getID());
}

inline void cJob04CircleShiftBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04CircleShiftBegin::DTI)->memFree(p_addr);
}

inline void* cJob04CircleShiftEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04CircleShiftEnd::DTI)->memAlloc(sz, align, ::cJob04CircleShiftEnd::DTI.::MtDTI::getID());
}

inline void cJob04CircleShiftEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04CircleShiftEnd::DTI)->memFree(p_addr);
}

inline void* cJob04Custom03Shot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04Custom03Shot::DTI)->memAlloc(sz, align, ::cJob04Custom03Shot::DTI.::MtDTI::getID());
}

inline void cJob04Custom03Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04Custom03Shot::DTI)->memFree(p_addr);
}

inline void* cJob04Custom04Shot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04Custom04Shot::DTI)->memAlloc(sz, align, ::cJob04Custom04Shot::DTI.::MtDTI::getID());
}

inline void cJob04Custom04Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04Custom04Shot::DTI)->memFree(p_addr);
}

inline void* cJob04Custom10Shot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04Custom10Shot::DTI)->memAlloc(sz, align, ::cJob04Custom10Shot::DTI.::MtDTI::getID());
}

inline void cJob04Custom10Shot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04Custom10Shot::DTI)->memFree(p_addr);
}

inline void* cJob04CustomCircleShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04CustomCircleShot::DTI)->memAlloc(sz, align, ::cJob04CustomCircleShot::DTI.::MtDTI::getID());
}

inline void cJob04CustomCircleShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04CustomCircleShot::DTI)->memFree(p_addr);
}

inline void* cJob04Floating::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04Floating::DTI)->memAlloc(sz, align, ::cJob04Floating::DTI.::MtDTI::getID());
}

inline void cJob04Floating::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04Floating::DTI)->memFree(p_addr);
}

inline void* cJob04HolyWind::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04HolyWind::DTI)->memAlloc(sz, align, ::cJob04HolyWind::DTI.::MtDTI::getID());
}

inline void cJob04HolyWind::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04HolyWind::DTI)->memFree(p_addr);
}

inline void* cJob04NormalCircleShot::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04NormalCircleShot::DTI)->memAlloc(sz, align, ::cJob04NormalCircleShot::DTI.::MtDTI::getID());
}

inline void cJob04NormalCircleShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04NormalCircleShot::DTI)->memFree(p_addr);
}

inline void* cJob04PreAttackAirS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04PreAttackAirS::DTI)->memAlloc(sz, align, ::cJob04PreAttackAirS::DTI.::MtDTI::getID());
}

inline void cJob04PreAttackAirS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04PreAttackAirS::DTI)->memFree(p_addr);
}

inline void* cJob04PreAttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04PreAttackS::DTI)->memAlloc(sz, align, ::cJob04PreAttackS::DTI.::MtDTI::getID());
}

inline void cJob04PreAttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04PreAttackS::DTI)->memFree(p_addr);
}

inline void* cJob04PreClimbEnemyAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04PreClimbEnemyAttack::DTI)->memAlloc(sz, align, ::cJob04PreClimbEnemyAttack::DTI.::MtDTI::getID());
}

inline void cJob04PreClimbEnemyAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04PreClimbEnemyAttack::DTI)->memFree(p_addr);
}

inline void* cJob04ShortChargeEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04ShortChargeEnd::DTI)->memAlloc(sz, align, ::cJob04ShortChargeEnd::DTI.::MtDTI::getID());
}

inline void cJob04ShortChargeEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04ShortChargeEnd::DTI)->memFree(p_addr);
}

inline void cJob04ShortChargeShot::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04ShortChargeShot::DTI)->memFree(p_addr);
}

inline void* cJob04SoulImpact::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob04SoulImpact::DTI)->memAlloc(sz, align, ::cJob04SoulImpact::DTI.::MtDTI::getID());
}

inline void cJob04SoulImpact::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob04SoulImpact::DTI)->memFree(p_addr);
}
