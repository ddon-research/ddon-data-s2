#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cHumanAction.h"
#include "cJumpParamCtrl.h"
#include "cOcdBadStatusHuman.h"
#include "uHuman.h"

// Forward declarations
class MtAllocator;
class MtCapsule;
class MtDTI;
class MtMatrix;
class MtObject;
class MtQuaternion;
class MtVector3;
class cHitGeom;
class cJumpParamCtrl;
namespace nOcdHumanUtil { class cLeverGachaChecker; }
class uDDOModel;
class uHuman;

// Declarations
class cHumanActCliffClimb;
class cHumanActCliffHang;
class cHumanActEnemyClimb;
class cHumanActEnemyClimbBase;
class cHumanActEnemyClimbBegin;
class cHumanActEnemyClimbEnd;
class cHumanActEnemyClimbEndure;
class cHumanActEnemyClimbEndureEnd;
class cHumanActEnemyClimbJolt;
class cHumanActEnemyClimbJoltEnd;
class cHumanActEnemyClimbLargeJolt;
class cHumanActEnemyClimbShakeDamageL;
class cHumanActEnemyClimbShakeDamageLEnd;
class cHumanActEnemyClimbShakeDamageS;
class cHumanActEnemyClimbShrink;
class cHumanActEnemyClimbStep;
class cHumanActWallClimb;
class cHumanActWallClimbBase;
class cHumanActWallClimbBegin;
class cHumanActWallClimbBeginTop;
class cHumanActWallClimbDetach;
class cHumanActWallClimbFastMove;
class cHumanActWallClimbJump;
class cHumanActWallClimbLand;
class cHumanActWallClimbShrink;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cHumanActCliffClimb : public cHumanActBase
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
private:
    MtVector3 mStartPos;  // offset: 0x50
    MtVector3 mEndPos;  // offset: 0x60
    bool mIsRotate;  // offset: 0x70
    bool mIsShortClimb;  // offset: 0x71
    bool mIsClimbIKOff;  // offset: 0x72
    f32 mClimbMoveFrame;  // offset: 0x74
    f32 mStartFrame;  // offset: 0x78
    MtVector3 mIKPos[2];  // offset: 0x80
public:
    static MyDTI DTI;
};

class cHumanActCliffHang : public cHumanActBase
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
private:
    void moveCliffCheck();
    bool calcCliffQuat(const MtVector3& checkEndPos, bool isWallCheck);
    bool calcPivotPos(const MtVector3& checkStartPos, const MtVector3& dir, MtVector3& result, bool isSideMove);
    void checkSideWall();
    void moveTurn90();
private:
    f32 mTurnFrame;  // offset: 0x44
    f32 mLarpSpeed;  // offset: 0x48
    f32 mCliffTime;  // offset: 0x4c
    bool mIsMove;  // offset: 0x50
    bool mIsMoveStop;  // offset: 0x51
    bool mIsRightMove;  // offset: 0x52
    bool mIsTurn90;  // offset: 0x53
    bool mIsClimbNone;  // offset: 0x54
    bool mIsCalledWaterSe;  // offset: 0x55
    MtQuaternion mCliffQuat;  // offset: 0x60
    MtVector3 mTurn90EndPos;  // offset: 0x70
    f32 mAkusokuRate;  // offset: 0x80
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbBase : public cHumanActBase
{
    friend class cHumanActEnemyClimb;
    friend class cHumanActEnemyClimbEnd;
    friend class cHumanActEnemyClimbEndure;
    friend class cHumanActEnemyClimbEndureEnd;
    friend class cHumanActEnemyClimbJolt;
    friend class cHumanActEnemyClimbJoltEnd;
    friend class cHumanActEnemyClimbLargeJolt;
    friend class cHumanActEnemyClimbShakeDamageL;
    friend class cHumanActEnemyClimbShakeDamageLEnd;
    friend class cHumanActEnemyClimbShakeDamageS;
    friend class cHumanActEnemyClimbStep;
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
    cHumanActEnemyClimbBase();
    virtual void init();  // vtable slot 7
    virtual void final();  // vtable slot 9
    virtual bool checkEscape();  // vtable slot 18
    bool findClimbCapsule(uDDOModel* pDDOModel, uHuman::cEnemyClimbInfo* climbInfo, const MtVector3& pos);
    bool findClimbCapsule2(uDDOModel* pObjModel, uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman, MtVector3& ret_pos, MtQuaternion& ret_quat, MtVector3& ret_push_pos);
    bool findClimbCapsuleError();
    void calcCapsuleHitPos(const MtCapsule& cap, const MtVector3& pos, MtVector3& hit_pos, MtVector3& normal);
    void initFollowCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman);
    void updateFollowCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman);
    void followCapsule(uHuman::cEnemyClimbInfo* climbInfo, uHuman* pHuman);
    void storeClimbInfo(uHuman::cEnemyClimbInfo* pClimbInfo, const cHitGeom* pGeom, uDDOModel* pDDOModel);
    void keepHeadUp(f32 rotSpeed);
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 13
protected:
    void updateInterpolatePos(MtVector3& pos, f32 deltaTime);
    void setInterpolatePos(const MtVector3& nowpos, const MtVector3& targetpos, const MtVector3& targetoffset, f32 interpolateTime);
    bool isInterpolateActive() const;
    void updateClimbInterpolatePos(uHuman& human);
    void setInterpolatePos4AtkAct(uHuman& human, f32 length);
    void debugDispTargetPos(uHuman& human);
protected:
    MtVector3 mBeginPivotOffset;  // offset: 0x50
    MtVector3 mClimbPivotOffset;  // offset: 0x60
private:
    f32 mNotFoundNodeTime;  // offset: 0x70
    bool mIsInterpolateActive;  // offset: 0x74
    MtVector3 mInterpolateVec;  // offset: 0x80
    f32 mInterpolateTimer;  // offset: 0x90
    f32 mTimer;  // offset: 0x94
    MtVector3 mMoveTargetPos;  // offset: 0xa0
    MtVector3 mMoveTargetOffset;  // offset: 0xb0
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbBegin : public cHumanActEnemyClimbBase
{
public:
    enum
    {
        CLIMB_START_LAND = 0,
        CLIMB_START_FINISH_WAIT = 1,
        CLIMB_START_AIR = 2,
        CLIMB_START_FINISH_AIR = 3,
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
protected:
    MtQuaternion mTgtQuat;  // offset: 0xc0
    MtQuaternion mOrgQuat;  // offset: 0xd0
    MtVector3 mTgtPos;  // offset: 0xe0
    MtVector3 mOrgPos;  // offset: 0xf0
    MtVector3 mPos;  // offset: 0x100
    MtQuaternion mQuat;  // offset: 0x110
    MtVector3 mOrgChainRootPos;  // offset: 0x120
    MtVector3 mOrgHeadPos;  // offset: 0x130
    bool mIsLand;  // offset: 0x140
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbEnd : public cHumanActEnemyClimbBase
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
    cJumpParamCtrl mJumpParamCtrl;  // offset: 0xc0
    s32 mMotNo;  // offset: 0xc8
    u32 mJumpParamIndex;  // offset: 0xcc
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbEndure : public cHumanActEnemyClimbBase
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
    u32 getAdjustParamIndex();
protected:
    f32 mCancelTime;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbEndureEnd : public cHumanActEnemyClimbBase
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

class cHumanActEnemyClimbJolt : public cHumanActEnemyClimbBase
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
    bool mIsSmallJolt;  // offset: 0xc1
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbJoltEnd : public cHumanActEnemyClimbBase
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

class cHumanActEnemyClimbLargeJolt : public cHumanActEnemyClimbBase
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
    u32 mOldMotNo;  // offset: 0xc4
    u32 mSameMotCount;  // offset: 0xc8
    u32 mSeqCountNum;  // offset: 0xcc
    u32 mSeqCount;  // offset: 0xd0
    u32 mActType;  // offset: 0xd4
    f32 mCancelTime;  // offset: 0xd8
public:
    static MyDTI DTI;
private:
    static const u32 RENDA_NUM = 3;
};

class cHumanActEnemyClimbShakeDamageL : public cHumanActEnemyClimbBase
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
    void callLeverGacha();
private:
    nOcdHumanUtil::cLeverGachaChecker mLeverGachaChecker;  // offset: 0xc0
public:
    static MyDTI DTI;
};

class cHumanActEnemyClimbShakeDamageLEnd : public cHumanActEnemyClimbBase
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

class cHumanActEnemyClimbShakeDamageS : public cHumanActEnemyClimbBase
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

class cHumanActEnemyClimbShrink : public cHumanActEnemyClimbBase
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

class cHumanActEnemyClimbStep : public cHumanActEnemyClimbBase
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
    MtVector3 mMoveWVec;  // offset: 0xc0
    MtVector3 mMoveLVec;  // offset: 0xd0
    u32 mPhase;  // offset: 0xe0
public:
    static MyDTI DTI;
};

class cHumanActWallClimbBase : public cHumanActBase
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
    bool findClimbWall(s32 jntNo);
    void calcClimbQuat();
    void checkSideWall();
    bool checkMoveUp();
    bool checkMoveDown();
    bool checkCliffWall();
    void moveTurn90();
    void checkSafePos();
    void adjustWall();
public:
    static void calcSetSafePos(uHuman* pHm);
    bool checkClimbWallError();
protected:
    bool mIsUpRayHit;  // offset: 0x41
    bool mIsUpRayHitCeiling;  // offset: 0x42
    bool mIsDownRayHit;  // offset: 0x43
    bool mIsMoveStopUpDown;  // offset: 0x44
    bool mIsMoveStopSide;  // offset: 0x45
    bool mIsTurn90;  // offset: 0x46
    bool mIsFastMove;  // offset: 0x47
    bool mIsUpMoveWallFind;  // offset: 0x48
    s32 mUpDown;  // offset: 0x4c
    s32 mRightLeft;  // offset: 0x50
    MtVector3 mSafePos;  // offset: 0x60
    MtVector3 mFindWallNormal;  // offset: 0x70
    MtVector3 mDownHitAdjustPos;  // offset: 0x80
    MtVector3 mUpHitAdjustPos;  // offset: 0x90
    MtVector3 mCliffCheckStartPos;  // offset: 0xa0
    MtVector3 mTurn90EndPos;  // offset: 0xb0
    MtVector3 mPivotPos;  // offset: 0xc0
    MtQuaternion mClimbQuat;  // offset: 0xd0
public:
    static MyDTI DTI;
};

class cHumanActWallClimbBegin : public cHumanActBase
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
private:
    MtVector3 mStartPos;  // offset: 0x50
    MtVector3 mClimbPos;  // offset: 0x60
public:
    static MyDTI DTI;
};

class cHumanActWallClimbBeginTop : public cHumanActBase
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
    bool checkClimbWallError();
private:
    MtVector3 mStartPos;  // offset: 0x50
    MtVector3 mClimbPos;  // offset: 0x60
    MtVector3 mWalkStartPos;  // offset: 0x70
    MtVector3 mWalkEndPos;  // offset: 0x80
    f32 mHokanStartFrame;  // offset: 0x90
    f32 mHokanEndFrame;  // offset: 0x94
    f32 mHokanFrame;  // offset: 0x98
    bool mIsFind;  // offset: 0x9c
public:
    static MyDTI DTI;
};

class cHumanActWallClimbDetach : public cHumanActBase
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

class cHumanActWallClimbFastMove : public cHumanActWallClimbBase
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
    f32 mSpeed;  // offset: 0xe0
    bool mIsSlant;  // offset: 0xe4
    static MyDTI DTI;
};

class cHumanActWallClimbJump : public cHumanActBase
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

class cHumanActWallClimbLand : public cHumanActBase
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
private:
    MtVector3 mStartPos;  // offset: 0x50
    MtVector3 mLandPos;  // offset: 0x60
    bool mIsMoveEnd;  // offset: 0x70
public:
    static MyDTI DTI;
};

class cHumanActWallClimbShrink : public cHumanActWallClimbBase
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
    f32 mSpeed;  // offset: 0xe0
    bool mIsSlant;  // offset: 0xe4
    static MyDTI DTI;
};

class cHumanActEnemyClimb : public cHumanActEnemyClimbBase
{
public:
    enum
    {
        CLIMB_WAIT = 0,
        CLIMB_UP = 1,
        CLIMB_DOWN = 2,
        CLIMB_RIGHT = 3,
        CLIMB_LEFT = 4,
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
    virtual void moveAfter();  // vtable slot 10
    void moveClimb();
    virtual bool checkEscape();  // vtable slot 18
    void moveClimbNormal();
    void moveClimbVert();
    bool isHeadUp();
    void moveBeforSlave();
    bool isVertical();
private:
    s32 mPhaseClimbVert;  // offset: 0xc0
    s32 mIsEnd;  // offset: 0xc4
    s32 mUpDown;  // offset: 0xc8
    s32 mRightLeft;  // offset: 0xcc
    MtMatrix mCnvMat;  // offset: 0xd0
    bool mIsVertical;  // offset: 0x110
    f32 mCapMissingTimer;  // offset: 0x114
    bool mUpdateFollowCapsule;  // offset: 0x118
    bool mKeepDir;  // offset: 0x119
    MtVector3 mMoveDir;  // offset: 0x120
public:
    static MyDTI DTI;
};

class cHumanActWallClimb : public cHumanActWallClimbBase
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
    void moveClimbVert();
private:
    bool mIsMove;  // offset: 0xe0
    bool mIsEndClimb;  // offset: 0xe1
public:
    static MyDTI DTI;
};

inline void* cHumanActCliffClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActCliffHang::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbEndure::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbEndureEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbJolt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbJoltEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbLargeJolt::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbShakeDamageL::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbShakeDamageLEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbShakeDamageS::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbShrink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActEnemyClimbStep::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimb::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbBegin::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbBeginTop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbDetach::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbFastMove::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbJump::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbLand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cHumanActWallClimbShrink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cHumanActCliffClimb::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCliffClimb::DTI);
}

inline void* cHumanActCliffClimb::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cHumanActCliffClimb::DTI.::MtDTI::getID());
}

inline bool cHumanActEnemyClimb::isVertical() {
    return mIsVertical;
}

inline void* cHumanActEnemyClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimb::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimb::DTI.getID());
}

inline MtAllocator* cHumanActEnemyClimbBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbBase::DTI);
}

inline void* cHumanActEnemyClimbBase::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cHumanActEnemyClimbBase::DTI.getID());
}

inline void cHumanActEnemyClimbBase::setInterpolatePos(const MtVector3& nowpos, const MtVector3& targetpos, const MtVector3& targetoffset, f32 interpolateTime) {
    mIsInterpolateActive = true;
    mInterpolateTimer = interpolateTime;
    mTimer = interpolateTime;
    mInterpolateVec = targetpos - nowpos;
    mMoveTargetPos = targetpos;
    mMoveTargetOffset = targetoffset;
}

inline MtAllocator* cHumanActEnemyClimbShakeDamageL::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShakeDamageL::DTI);
}

inline void* cHumanActEnemyClimbShakeDamageL::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cHumanActEnemyClimbShakeDamageL::DTI.::MtDTI::getID());
}

inline void cHumanActCliffClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCliffClimb::DTI)->memFree(p_addr);
}

inline void* cHumanActCliffHang::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActCliffHang::DTI)->memAlloc(sz, align, ::cHumanActCliffHang::DTI.::MtDTI::getID());
}

inline void cHumanActCliffHang::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActCliffHang::DTI)->memFree(p_addr);
}

inline void cHumanActEnemyClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimb::DTI)->memFree(p_addr);
}

inline void cHumanActEnemyClimbBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbBase::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbBegin::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbBegin::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbBegin::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbEnd::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbEndure::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbEndure::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbEndure::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbEndure::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbEndure::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbEndureEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbEndureEnd::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbEndureEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbEndureEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbEndureEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbJolt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbJolt::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbJolt::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbJolt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbJolt::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbJoltEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbJoltEnd::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbJoltEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbJoltEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbJoltEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbLargeJolt::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbLargeJolt::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbLargeJolt::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbLargeJolt::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbLargeJolt::DTI)->memFree(p_addr);
}

inline void cHumanActEnemyClimbShakeDamageL::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShakeDamageL::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbShakeDamageLEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShakeDamageLEnd::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbShakeDamageLEnd::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbShakeDamageLEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShakeDamageLEnd::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbShakeDamageS::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShakeDamageS::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbShakeDamageS::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbShakeDamageS::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShakeDamageS::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbShrink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShrink::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbShrink::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbShrink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbShrink::DTI)->memFree(p_addr);
}

inline void* cHumanActEnemyClimbStep::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbStep::DTI)->memAlloc(sz, align, ::cHumanActEnemyClimbStep::DTI.::MtDTI::getID());
}

inline void cHumanActEnemyClimbStep::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActEnemyClimbStep::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimb::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimb::DTI)->memAlloc(sz, align, ::cHumanActWallClimb::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimb::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimb::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbBase::DTI)->memAlloc(sz, align, ::cHumanActWallClimbBase::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbBase::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbBegin::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbBegin::DTI)->memAlloc(sz, align, ::cHumanActWallClimbBegin::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbBegin::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbBegin::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbBeginTop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbBeginTop::DTI)->memAlloc(sz, align, ::cHumanActWallClimbBeginTop::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbBeginTop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbBeginTop::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbDetach::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbDetach::DTI)->memAlloc(sz, align, ::cHumanActWallClimbDetach::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbDetach::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbDetach::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbFastMove::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbFastMove::DTI)->memAlloc(sz, align, ::cHumanActWallClimbFastMove::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbFastMove::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbFastMove::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbJump::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbJump::DTI)->memAlloc(sz, align, ::cHumanActWallClimbJump::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbJump::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbJump::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbLand::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbLand::DTI)->memAlloc(sz, align, ::cHumanActWallClimbLand::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbLand::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbLand::DTI)->memFree(p_addr);
}

inline void* cHumanActWallClimbShrink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbShrink::DTI)->memAlloc(sz, align, ::cHumanActWallClimbShrink::DTI.::MtDTI::getID());
}

inline void cHumanActWallClimbShrink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cHumanActWallClimbShrink::DTI)->memFree(p_addr);
}
