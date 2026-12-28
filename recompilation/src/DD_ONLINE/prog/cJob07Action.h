#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cHumanAction.h"
#include "cHumanActionClimb.h"
#include "cJumpParamCtrl.h"
#include "cpInput.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cJumpParamCtrl;

// Declarations
class cJob07AttackAirL00;
class cJob07AttackAirL01;
class cJob07AttackAirS00;
class cJob07AttackL_Charge;
class cJob07AttackL_Release;
class cJob07AttackS;
class cJob07ClimbEnemyAttack;
class cJob07ClimbEnemyAttackEnd;
class cJob07ClimbEnemyAttackStart;
class cJob07Custom01UpthrustChop;
class cJob07Custom02ShaftImpetus;
class cJob07Custom03MajinStab;
class cJob07Custom03MajinStabEnd;
class cJob07Custom04;
class cJob07Custom04Pursuit;
class cJob07Custom05ColossalHelix;
class cJob07Custom06MajinBreakCharge;
class cJob07Custom06MajinBreakRelease;
class cJob07Custom07DivineCounter00;
class cJob07Custom07DivineCounter01;
class cJob07Custom08AirStrike;
class cJob07Custom09AttitudeOfFury;
class cJob07Custom10WindmillSword;
class cJob07Custom10WindmillSwordFinish;
class cJob07Custom11PurificationBringerBegin;
class cJob07Custom11PurificationBringerFinish;
class cJob07Custom11PurificationBringerLoop;
class cJob07Custom12CaelumMitte;
class cJob07Custom12CaelumMitteJump;
class cJob07Custom12CaelumMitteLand;
class cJob07Custom13;
class cJob07Custom13End;
class cJob07Custom14;
class cJob07Custom14Air;
class cJob07Custom14End;
class cJob07Custom14Land;
class cJob07Custom14Release;
class cJob07CustomBase;
class cJob07Endure;
class cJob07NormalBase;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cJob07ClimbEnemyAttack : public cHumanActEnemyClimbBase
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
    s32 mSeqCount;  // offset: 0xc0
    bool mIsNext;  // offset: 0xc4
    bool mIsHitBraid;  // offset: 0xc5
    bool mIsHitFollow;  // offset: 0xc6
    bool mIsHitBraidEnd;  // offset: 0xc7
    bool mIsHitFollowEnd;  // offset: 0xc8
public:
    static MyDTI DTI;
};

class cJob07ClimbEnemyAttackEnd : public cHumanActEnemyClimbBase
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

class cJob07ClimbEnemyAttackStart : public cHumanActEnemyClimbBase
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
    bool mIsCharged;  // offset: 0xc0
    bool mIsOnce;  // offset: 0xc1
public:
    static MyDTI DTI;
};

class cJob07Custom04 : public cHumanCustomDodgeBeforeBase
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
public:
    static MyDTI DTI;
};

class cJob07Custom04Pursuit : public cHumanCustomDodgeAfterBase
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
public:
    static MyDTI DTI;
};

class cJob07Custom13 : public cHumanActEnemyClimbBase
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
    bool mIsLoop;  // offset: 0xc0
    bool mIsRight;  // offset: 0xc1
    bool mIsPlayEffect;  // offset: 0xc2
    f32 mCount;  // offset: 0xc4
    f32 mMotSpeed;  // offset: 0xc8
    cpInput::unBtnInfo mBtnInfo;  // offset: 0xd0
public:
    static MyDTI DTI;
};

class cJob07Custom13End : public cHumanActEnemyClimbBase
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

class cJob07CustomBase : public cHumanCustomBase
{
    friend class cJob07Custom01UpthrustChop;
    friend class cJob07Custom02ShaftImpetus;
    friend class cJob07Custom03MajinStab;
    friend class cJob07Custom03MajinStabEnd;
    friend class cJob07Custom05ColossalHelix;
    friend class cJob07Custom06MajinBreakCharge;
    friend class cJob07Custom06MajinBreakRelease;
    friend class cJob07Custom07DivineCounter00;
    friend class cJob07Custom07DivineCounter01;
    friend class cJob07Custom08AirStrike;
    friend class cJob07Custom09AttitudeOfFury;
    friend class cJob07Custom10WindmillSwordFinish;
    friend class cJob07Custom11PurificationBringerBegin;
    friend class cJob07Custom11PurificationBringerFinish;
    friend class cJob07Custom11PurificationBringerLoop;
    friend class cJob07Custom12CaelumMitte;
    friend class cJob07Custom12CaelumMitteJump;
    friend class cJob07Custom12CaelumMitteLand;
    friend class cJob07Custom14;
    friend class cJob07Custom14Air;
    friend class cJob07Custom14End;
    friend class cJob07Custom14Land;
    friend class cJob07Custom14Release;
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
    cJob07CustomBase();
    virtual void preInit();  // vtable slot 6
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
private:
    bool mJustAction;  // offset: 0x41
public:
    static MyDTI DTI;
};

class cJob07Endure : public cHumanActBase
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

class cJob07NormalBase : public cHumanActBase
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
public:
    static MyDTI DTI;
};

class cJob07AttackAirL00 : public cJob07NormalBase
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
private:
    bool mIsFall;  // offset: 0x50
    bool mIsOnJumpParam;  // offset: 0x51
public:
    static MyDTI DTI;
};

class cJob07AttackAirL01 : public cJob07NormalBase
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
    u32 getCollisionIndex(u8 heightLevel);
private:
    u8 mOldHeightPower;  // offset: 0x41
    u8 mNowHeightPower;  // offset: 0x42
    u32 mSettingCollisionIndex;  // offset: 0x44
    bool mIsHitOn;  // offset: 0x48
    bool mHitCount;  // offset: 0x49
public:
    static MyDTI DTI;
};

class cJob07AttackAirS00 : public cJob07NormalBase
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
    bool mIsOnJumpParam;  // offset: 0x50
    bool mIsCanLand;  // offset: 0x51
public:
    static MyDTI DTI;
};

class cJob07AttackL_Charge : public cJob07NormalBase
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

class cJob07AttackL_Release : public cJob07NormalBase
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
    bool mIsHitBraid;  // offset: 0x41
    bool mIsHitBraidFollow;  // offset: 0x42
    bool mIsHitWind;  // offset: 0x43
    bool mHitCountWind;  // offset: 0x44
    bool mHitCountBraid;  // offset: 0x45
    bool mHitCountBraidFollow;  // offset: 0x46
public:
    static MyDTI DTI;
};

class cJob07AttackS : public cJob07NormalBase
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

class cJob07Custom01UpthrustChop : public cJob07CustomBase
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

class cJob07Custom02ShaftImpetus : public cJob07CustomBase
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
    bool mIsMoving;  // offset: 0x42
public:
    static MyDTI DTI;
};

class cJob07Custom03MajinStab : public cJob07CustomBase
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
    bool checkRunDistance();
private:
    f32 mNowAngle;  // offset: 0x44
    f32 mRunDistance;  // offset: 0x48
    f32 maxRad;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cJob07Custom03MajinStabEnd : public cJob07CustomBase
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

class cJob07Custom05ColossalHelix : public cJob07CustomBase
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

class cJob07Custom06MajinBreakCharge : public cJob07CustomBase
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
    s32 mChargeEfCount;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob07Custom06MajinBreakRelease : public cJob07CustomBase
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
    bool mIsNext;  // offset: 0x42
    bool mIsHitBraid;  // offset: 0x43
    bool mIsHitFollow;  // offset: 0x44
    bool mIsHitBraidEnd;  // offset: 0x45
    bool mIsHitFollowEnd;  // offset: 0x46
public:
    static MyDTI DTI;
};

class cJob07Custom07DivineCounter00 : public cJob07CustomBase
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
    f32 mWaitTime;  // offset: 0x44
    f32 mNowTime;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob07Custom07DivineCounter01 : public cJob07CustomBase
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

class cJob07Custom08AirStrike : public cJob07CustomBase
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

class cJob07Custom09AttitudeOfFury : public cJob07CustomBase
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
    bool mIsJumpInit;  // offset: 0x50
public:
    static MyDTI DTI;
};

class cJob07Custom10WindmillSword : public cJob07CustomBase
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
    u32 getLoopMax() const;
    u32 getLoopCnt() const;
private:
    f32 mMotSpeed;  // offset: 0x44
    f32 mLoopMax;  // offset: 0x48
    u32 mLoopCnt;  // offset: 0x4c
    f32 mStartFrame;  // offset: 0x50
    f32 mSecondFrame;  // offset: 0x54
    f32 mCheckFrame;  // offset: 0x58
    bool mIsRendaSuccess;  // offset: 0x5c
    cpInput::unBtnInfo mBtnInfo;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cJob07Custom10WindmillSwordFinish : public cJob07CustomBase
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

class cJob07Custom11PurificationBringerBegin : public cJob07CustomBase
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

class cJob07Custom11PurificationBringerFinish : public cJob07CustomBase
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

class cJob07Custom11PurificationBringerLoop : public cJob07CustomBase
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
    cJob07Custom11PurificationBringerLoop();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsMove;  // offset: 0x42
    bool mIsCharge;  // offset: 0x43
public:
    static MyDTI DTI;
};

class cJob07Custom12CaelumMitte : public cJob07CustomBase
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
    cJob07Custom12CaelumMitte();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
public:
    static MyDTI DTI;
};

class cJob07Custom12CaelumMitteJump : public cJob07CustomBase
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
    cJob07Custom12CaelumMitteJump();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cJob07Custom12CaelumMitteLand : public cJob07CustomBase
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
    cJob07Custom12CaelumMitteLand();
    virtual void init();  // vtable slot 7
    virtual void move();  // vtable slot 8
    virtual void final();  // vtable slot 9
private:
    bool mIsHitMain;  // offset: 0x42
    bool mIsHitMainEnd;  // offset: 0x43
    u32 mHeightLevel;  // offset: 0x44
    s32 mMainIndex;  // offset: 0x48
    s32 mFollowIndex;  // offset: 0x4c
public:
    static MyDTI DTI;
};

class cJob07Custom14 : public cJob07CustomBase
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
    s32 mChargeEfCount;  // offset: 0x44
public:
    static MyDTI DTI;
};

class cJob07Custom14Air : public cJob07CustomBase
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
public:
    static MyDTI DTI;
};

class cJob07Custom14End : public cJob07CustomBase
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

class cJob07Custom14Land : public cJob07CustomBase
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

class cJob07Custom14Release : public cJob07CustomBase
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

inline void* cJob07AttackAirL00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07AttackAirL01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07AttackAirS00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07AttackL_Charge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07AttackL_Release::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07AttackS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07ClimbEnemyAttack::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07ClimbEnemyAttackEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07ClimbEnemyAttackStart::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom01UpthrustChop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom02ShaftImpetus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom03MajinStab::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom03MajinStabEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom04::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom04Pursuit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom05ColossalHelix::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom06MajinBreakCharge::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom06MajinBreakRelease::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom07DivineCounter00::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom07DivineCounter01::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom08AirStrike::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom09AttitudeOfFury::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom10WindmillSword::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cJob07Custom10WindmillSword::getLoopMax() const {
    return static_cast<unsigned int>(static_cast<long>(this->mLoopMax));
}

inline u32 cJob07Custom10WindmillSword::getLoopCnt() const {
    return this->mLoopCnt;
}

inline void* cJob07Custom10WindmillSwordFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom11PurificationBringerBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom11PurificationBringerFinish::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom11PurificationBringerLoop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom12CaelumMitte::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom12CaelumMitteJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom12CaelumMitteLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom13::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom13End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom14::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom14Air::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom14End::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom14Land::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Custom14Release::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07CustomBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07Endure::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cJob07NormalBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpAltitudeFallCtrl.h"

inline u32 cJob07AttackAirL01::getCollisionIndex(u8 heightLevel) {
    switch (heightLevel) {
    case cpAltitudeFallCtrl::HEIGHT_LEVEL_1:
        return 32;
    case cpAltitudeFallCtrl::HEIGHT_LEVEL_2:
        return 33;
    case cpAltitudeFallCtrl::HEIGHT_LEVEL_3:
        return 34;
    }
    return 0;
}

inline bool cJob07Custom03MajinStab::checkRunDistance() {
    mRunDistance += mpHuman->mMoveVelocity.length() * mpHuman->getDeltaTime();
    f32 endDistance;
    if (mSkillLv >= nHuman::HM_SKILL_LV_06) {
        endDistance = mpHuman->getJobAdjustParam(22);
    } else {
        endDistance = mpHuman->getJobAdjustParam(21);
    }
    return mRunDistance >= endDistance;
}

inline void* cJob07Custom10WindmillSword::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom10WindmillSword::DTI)->memAlloc(sz, align, ::cJob07Custom10WindmillSword::DTI.::MtDTI::getID());
}

inline cJob07Custom11PurificationBringerLoop::cJob07Custom11PurificationBringerLoop() {
    mIsMove = false;
    mIsCharge = false;
}

inline MtAllocator* cJob07Custom11PurificationBringerLoop::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom11PurificationBringerLoop::DTI);
}

inline void* cJob07Custom11PurificationBringerLoop::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob07Custom11PurificationBringerLoop::DTI.::MtDTI::getID());
}

inline cJob07Custom12CaelumMitte::cJob07Custom12CaelumMitte() {
    // unproven
}

inline MtAllocator* cJob07Custom12CaelumMitte::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom12CaelumMitte::DTI);
}

inline void* cJob07Custom12CaelumMitte::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob07Custom12CaelumMitte::DTI.::MtDTI::getID());
}

inline cJob07Custom12CaelumMitteJump::cJob07Custom12CaelumMitteJump() {
    // unproven
}

inline MtAllocator* cJob07Custom12CaelumMitteJump::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom12CaelumMitteJump::DTI);
}

inline void* cJob07Custom12CaelumMitteJump::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob07Custom12CaelumMitteJump::DTI.::MtDTI::getID());
}

inline cJob07Custom12CaelumMitteLand::cJob07Custom12CaelumMitteLand() {
    mIsHitMain = false;
    mIsHitMainEnd = false;
    mHeightLevel = 0;
    mMainIndex = 0;
    mFollowIndex = 0;
}

inline MtAllocator* cJob07Custom12CaelumMitteLand::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom12CaelumMitteLand::DTI);
}

inline void* cJob07Custom12CaelumMitteLand::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cJob07Custom12CaelumMitteLand::DTI.::MtDTI::getID());
}

inline cJob07CustomBase::cJob07CustomBase() : mJustAction(false) {
}

inline void* cJob07CustomBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07CustomBase::DTI)->memAlloc(sz, align, ::cJob07CustomBase::DTI.::MtDTI::getID());
}

inline void* cJob07AttackAirL00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07AttackAirL00::DTI)->memAlloc(sz, align, ::cJob07AttackAirL00::DTI.::MtDTI::getID());
}

inline void cJob07AttackAirL00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07AttackAirL00::DTI)->memFree(p_addr);
}

inline void* cJob07AttackAirL01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07AttackAirL01::DTI)->memAlloc(sz, align, ::cJob07AttackAirL01::DTI.::MtDTI::getID());
}

inline void cJob07AttackAirL01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07AttackAirL01::DTI)->memFree(p_addr);
}

inline void* cJob07AttackAirS00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07AttackAirS00::DTI)->memAlloc(sz, align, ::cJob07AttackAirS00::DTI.::MtDTI::getID());
}

inline void cJob07AttackAirS00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07AttackAirS00::DTI)->memFree(p_addr);
}

inline void* cJob07AttackL_Charge::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07AttackL_Charge::DTI)->memAlloc(sz, align, ::cJob07AttackL_Charge::DTI.::MtDTI::getID());
}

inline void cJob07AttackL_Charge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07AttackL_Charge::DTI)->memFree(p_addr);
}

inline void* cJob07AttackL_Release::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07AttackL_Release::DTI)->memAlloc(sz, align, ::cJob07AttackL_Release::DTI.::MtDTI::getID());
}

inline void cJob07AttackL_Release::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07AttackL_Release::DTI)->memFree(p_addr);
}

inline void* cJob07AttackS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07AttackS::DTI)->memAlloc(sz, align, ::cJob07AttackS::DTI.::MtDTI::getID());
}

inline void cJob07AttackS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07AttackS::DTI)->memFree(p_addr);
}

inline void* cJob07ClimbEnemyAttack::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07ClimbEnemyAttack::DTI)->memAlloc(sz, align, ::cJob07ClimbEnemyAttack::DTI.::MtDTI::getID());
}

inline void cJob07ClimbEnemyAttack::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07ClimbEnemyAttack::DTI)->memFree(p_addr);
}

inline void* cJob07ClimbEnemyAttackEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07ClimbEnemyAttackEnd::DTI)->memAlloc(sz, align, ::cJob07ClimbEnemyAttackEnd::DTI.::MtDTI::getID());
}

inline void cJob07ClimbEnemyAttackEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07ClimbEnemyAttackEnd::DTI)->memFree(p_addr);
}

inline void* cJob07ClimbEnemyAttackStart::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07ClimbEnemyAttackStart::DTI)->memAlloc(sz, align, ::cJob07ClimbEnemyAttackStart::DTI.::MtDTI::getID());
}

inline void cJob07ClimbEnemyAttackStart::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07ClimbEnemyAttackStart::DTI)->memFree(p_addr);
}

inline void* cJob07Custom01UpthrustChop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom01UpthrustChop::DTI)->memAlloc(sz, align, ::cJob07Custom01UpthrustChop::DTI.::MtDTI::getID());
}

inline void cJob07Custom01UpthrustChop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom01UpthrustChop::DTI)->memFree(p_addr);
}

inline void* cJob07Custom02ShaftImpetus::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom02ShaftImpetus::DTI)->memAlloc(sz, align, ::cJob07Custom02ShaftImpetus::DTI.::MtDTI::getID());
}

inline void cJob07Custom02ShaftImpetus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom02ShaftImpetus::DTI)->memFree(p_addr);
}

inline void* cJob07Custom03MajinStab::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom03MajinStab::DTI)->memAlloc(sz, align, ::cJob07Custom03MajinStab::DTI.::MtDTI::getID());
}

inline void cJob07Custom03MajinStab::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom03MajinStab::DTI)->memFree(p_addr);
}

inline void* cJob07Custom03MajinStabEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom03MajinStabEnd::DTI)->memAlloc(sz, align, ::cJob07Custom03MajinStabEnd::DTI.::MtDTI::getID());
}

inline void cJob07Custom03MajinStabEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom03MajinStabEnd::DTI)->memFree(p_addr);
}

inline void* cJob07Custom04::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom04::DTI)->memAlloc(sz, align, ::cJob07Custom04::DTI.::MtDTI::getID());
}

inline void cJob07Custom04::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom04::DTI)->memFree(p_addr);
}

inline void* cJob07Custom04Pursuit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom04Pursuit::DTI)->memAlloc(sz, align, ::cJob07Custom04Pursuit::DTI.::MtDTI::getID());
}

inline void cJob07Custom04Pursuit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom04Pursuit::DTI)->memFree(p_addr);
}

inline void* cJob07Custom05ColossalHelix::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom05ColossalHelix::DTI)->memAlloc(sz, align, ::cJob07Custom05ColossalHelix::DTI.::MtDTI::getID());
}

inline void cJob07Custom05ColossalHelix::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom05ColossalHelix::DTI)->memFree(p_addr);
}

inline void* cJob07Custom06MajinBreakCharge::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom06MajinBreakCharge::DTI)->memAlloc(sz, align, ::cJob07Custom06MajinBreakCharge::DTI.::MtDTI::getID());
}

inline void cJob07Custom06MajinBreakCharge::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom06MajinBreakCharge::DTI)->memFree(p_addr);
}

inline void* cJob07Custom06MajinBreakRelease::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom06MajinBreakRelease::DTI)->memAlloc(sz, align, ::cJob07Custom06MajinBreakRelease::DTI.::MtDTI::getID());
}

inline void cJob07Custom06MajinBreakRelease::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom06MajinBreakRelease::DTI)->memFree(p_addr);
}

inline void* cJob07Custom07DivineCounter00::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom07DivineCounter00::DTI)->memAlloc(sz, align, ::cJob07Custom07DivineCounter00::DTI.::MtDTI::getID());
}

inline void cJob07Custom07DivineCounter00::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom07DivineCounter00::DTI)->memFree(p_addr);
}

inline void* cJob07Custom07DivineCounter01::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom07DivineCounter01::DTI)->memAlloc(sz, align, ::cJob07Custom07DivineCounter01::DTI.::MtDTI::getID());
}

inline void cJob07Custom07DivineCounter01::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom07DivineCounter01::DTI)->memFree(p_addr);
}

inline void* cJob07Custom08AirStrike::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom08AirStrike::DTI)->memAlloc(sz, align, ::cJob07Custom08AirStrike::DTI.::MtDTI::getID());
}

inline void cJob07Custom08AirStrike::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom08AirStrike::DTI)->memFree(p_addr);
}

inline void* cJob07Custom09AttitudeOfFury::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom09AttitudeOfFury::DTI)->memAlloc(sz, align, ::cJob07Custom09AttitudeOfFury::DTI.::MtDTI::getID());
}

inline void cJob07Custom09AttitudeOfFury::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom09AttitudeOfFury::DTI)->memFree(p_addr);
}

inline void cJob07Custom10WindmillSword::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom10WindmillSword::DTI)->memFree(p_addr);
}

inline void* cJob07Custom10WindmillSwordFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom10WindmillSwordFinish::DTI)->memAlloc(sz, align, ::cJob07Custom10WindmillSwordFinish::DTI.::MtDTI::getID());
}

inline void cJob07Custom10WindmillSwordFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom10WindmillSwordFinish::DTI)->memFree(p_addr);
}

inline void* cJob07Custom11PurificationBringerBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom11PurificationBringerBegin::DTI)->memAlloc(sz, align, ::cJob07Custom11PurificationBringerBegin::DTI.::MtDTI::getID());
}

inline void cJob07Custom11PurificationBringerBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom11PurificationBringerBegin::DTI)->memFree(p_addr);
}

inline void* cJob07Custom11PurificationBringerFinish::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom11PurificationBringerFinish::DTI)->memAlloc(sz, align, ::cJob07Custom11PurificationBringerFinish::DTI.::MtDTI::getID());
}

inline void cJob07Custom11PurificationBringerFinish::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom11PurificationBringerFinish::DTI)->memFree(p_addr);
}

inline void cJob07Custom11PurificationBringerLoop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom11PurificationBringerLoop::DTI)->memFree(p_addr);
}

inline void cJob07Custom12CaelumMitte::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom12CaelumMitte::DTI)->memFree(p_addr);
}

inline void cJob07Custom12CaelumMitteJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom12CaelumMitteJump::DTI)->memFree(p_addr);
}

inline void cJob07Custom12CaelumMitteLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom12CaelumMitteLand::DTI)->memFree(p_addr);
}

inline void* cJob07Custom13::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom13::DTI)->memAlloc(sz, align, ::cJob07Custom13::DTI.::MtDTI::getID());
}

inline void cJob07Custom13::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom13::DTI)->memFree(p_addr);
}

inline void* cJob07Custom13End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom13End::DTI)->memAlloc(sz, align, ::cJob07Custom13End::DTI.::MtDTI::getID());
}

inline void cJob07Custom13End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom13End::DTI)->memFree(p_addr);
}

inline void* cJob07Custom14::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom14::DTI)->memAlloc(sz, align, ::cJob07Custom14::DTI.::MtDTI::getID());
}

inline void cJob07Custom14::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom14::DTI)->memFree(p_addr);
}

inline void* cJob07Custom14Air::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom14Air::DTI)->memAlloc(sz, align, ::cJob07Custom14Air::DTI.::MtDTI::getID());
}

inline void cJob07Custom14Air::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom14Air::DTI)->memFree(p_addr);
}

inline void* cJob07Custom14End::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom14End::DTI)->memAlloc(sz, align, ::cJob07Custom14End::DTI.::MtDTI::getID());
}

inline void cJob07Custom14End::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom14End::DTI)->memFree(p_addr);
}

inline void* cJob07Custom14Land::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom14Land::DTI)->memAlloc(sz, align, ::cJob07Custom14Land::DTI.::MtDTI::getID());
}

inline void cJob07Custom14Land::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom14Land::DTI)->memFree(p_addr);
}

inline void* cJob07Custom14Release::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Custom14Release::DTI)->memAlloc(sz, align, ::cJob07Custom14Release::DTI.::MtDTI::getID());
}

inline void cJob07Custom14Release::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Custom14Release::DTI)->memFree(p_addr);
}

inline void cJob07CustomBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07CustomBase::DTI)->memFree(p_addr);
}

inline void* cJob07Endure::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07Endure::DTI)->memAlloc(sz, align, ::cJob07Endure::DTI.::MtDTI::getID());
}

inline void cJob07Endure::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07Endure::DTI)->memFree(p_addr);
}

inline void* cJob07NormalBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cJob07NormalBase::DTI)->memAlloc(sz, align, ::cJob07NormalBase::DTI.::MtDTI::getID());
}

inline void cJob07NormalBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cJob07NormalBase::DTI)->memFree(p_addr);
}
