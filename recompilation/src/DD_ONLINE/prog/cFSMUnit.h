#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../XFramework/cAIUserProcess.h"
#include "cFSMBase.h"
#include "../../XFramework/uCoord.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cpFsmCtrl;
class uDDOModel;
class uEnemy;
class uHuman;
class uNpc;

// Declarations
class cFSMUnit;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s16 = short;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cFSMUnit : public cFSMBase
{
    friend class cpFsmCtrl;
public:
    enum
    {
        STATE_WAIT = 0,
        STATE_RUN = 1,
    };
    enum
    {
        TARGET_TYPE_PLAYER = 0,
        TARGET_TYPE_NPC = 1,
    };
    enum
    {
        JOINT_NO_EYEBALL_L = 94,
        JOINT_NO_EYEBALL_R = 87,
    };
    enum
    {
        EM_DIE_INIT = 0,
        EM_DIE_WAIT_EFFECT = 1,
        EM_DIE_WAIT_END = 2,
        EM_DIE_END = 3,
    };
    enum
    {
        MOVE_TYPE_WALK = 0,
        MOVE_TYPE_RUN = 1,
        MOVE_TYPE_DASH = 2,
    };
public:
    class MyDTI;
    class uEvHeadTarget;
    class cParamSetMotion;
    class cParamSetAction;
    class cParamSetNeck;
    class cParamSetWait;
    class cParamSetGoto;
    class cParamSetGotoTarget;
    class cParamSetMotionGoto;
    class cParamSetEffect;
    class cParamSetEyeBall;
    class cParamSetEmDie;
    class cParamSetWaypoint;
    class cParamSetChangeThink;
    class cParamSetAdjustScrHit;
    class cParamSetAttendNpc;
    class cParamSetDisableTouchAction;
    class cParamSetDispWeapon;
    class cParamSetShadowCast;
    class cParamSetHaveThing;
    class cParamSetCallSe;
    class cParamSetHakuryuStoneLevel;
    class cParamSetParts;
    class cParamSetVibUnit;
    class cParamSetEmMontage;
    class cParamSetHeadCtrl;
    class cParamSetEyeClose;
    class cParamSetDispMiniMap;
    class cParamSetIK;
    class cParamSetEnemyHP;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class uEvHeadTarget : public uCoord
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
        uEvHeadTarget();
        uEvHeadTarget(u32 type, u32 group, u32 id);
        virtual ~uEvHeadTarget() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual void setup();  // vtable slot 6
        virtual void move();  // vtable slot 9
        virtual void kill();  // vtable slot 16
        const MtVector3& getTargetPos();
        void updateParam();
    public:
        u32 mType;  // offset: 0x110
        u32 mGroup;  // offset: 0x114
        u32 mId;  // offset: 0x118
        MtVector3 mTargetPos;  // offset: 0x120
        MtVector3 mTargetOfsPos;  // offset: 0x130
        s32 mTargetJointId;  // offset: 0x140
        static MyDTI DTI;
    };
public:
    class cParamSetMotion : public cAICopiableParameter
    {
    public:
        enum
        {
            A_NONE = 0,
            A_LOOP_OFF = 1,
            A_SET_END_FRAME = 2,
            A_ALL = -1,
        };
        enum
        {
            MOTION_SE_NONE = -1,
            MOTION_SE_PL_BASE = 0,
            MOTION_SE_PL_VOICE = 1,
            MOTION_SE_PL_SKILL = 2,
            MOTION_SE_PL_JOB = 3,
            MOTION_SE_PL_MAIN_WEP = 4,
            MOTION_SE_PL_FREE_0 = 5,
            MOTION_SE_PL_SUB_WEP = 6,
            MOTION_SE_PL_FREE_1 = 7,
            MOTION_SE_PL_ARMOR = 8,
            MOTION_SE_PL_FREE_2 = 9,
            MOTION_SE_PL_OM = 10,
            MOTION_SE_PL_SPECIAL = 11,
            MOTION_SE_NPC_VOICE = 12,
            MOTION_SE_PL_STAGE = 13,
            MOTION_SE_EM_SHARE = 14,
            MOTION_SE_NUM = 15,
        };
        enum
        {
            BANK_MOT_COMMON = 0,
            BANK_MOT_DAMAGE = 1,
            BANK_MOT_GRIP = 2,
            BANK_MOT_JOB_CM = 3,
            BANK_MOT_JOB_AT = 4,
            BANK_MOT_NPC_SP = 5,
            BANK_MOT_EMO = 6,
            BANK_MOT_CAUGHT = 7,
            BANK_MOT_NPC = 8,
            BANK_MOT_ENEMY = 9,
            BANK_MOT_DEMO = 10,
            BANK_MOT_FACIAL = 11,
            BANK_MOT_FINGER = 12,
            BANK_MOT_EM_NORMAL = 13,
            BANK_MOT_EM_ATTACK = 14,
            BANK_MOT_EM_DAMAGE = 15,
            BANK_MOT_EM_ATTACK_AIR = 16,
            BANK_MOT_EM_EXTRA = 17,
            BANK_MOT_EM_NPC = 18,
            BANK_MOT_NPC_SS = 19,
            BANK_MOT_EVT_NPC_SP = 20,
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
        u32 getMotionNo() const;
        cParamSetMotion();
        virtual ~cParamSetMotion() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mBankNo;  // offset: 0x8
        u32 mMotNo;  // offset: 0xc
        f32 mHokan;  // offset: 0x10
        f32 mStartFrame;  // offset: 0x14
        f32 mEndFrame;  // offset: 0x18
        f32 mMotSpeed;  // offset: 0x1c
        bool mIsLoop;  // offset: 0x20
        bool mIsSetEndFrame;  // offset: 0x21
        bool mIsNullTransFix;  // offset: 0x22
        bool mIsNullTransOff;  // offset: 0x23
        bool mIsNullAngleFix;  // offset: 0x24
        bool mIsSetDir;  // offset: 0x25
        bool mIsDispItem;  // offset: 0x26
        MtVector3 mDir;  // offset: 0x30
        f32 mSpeed;  // offset: 0x40
        bool mIsCallVoice;  // offset: 0x44
        bool mIsUseFingerMotion;  // offset: 0x45
        u32 mFingerMotionNo;  // offset: 0x48
        f32 mFingerHokan;  // offset: 0x4c
        f32 mFingerSpeed;  // offset: 0x50
        bool mIsDisableFall;  // offset: 0x54
        s32 mMotionSeOffBank;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    class cParamSetAction : public cAICopiableParameter
    {
    public:
        enum
        {
            ACTTYPE_DRAWN_SWORD = 0,
            ACTTYPE_PAY_SWORN = 1,
            ACTTYPE_NUM = 2,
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
        u32 getActionNo() const;
        cParamSetAction();
        virtual ~cParamSetAction() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mActionType;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetNeck : public cAICopiableParameter
    {
    public:
        enum
        {
            TARGET_POSITION = 0,
            TARGET_PLAYER = 1,
            TARGET_NPC = 2,
            TARGET_ENEMY = 3,
            TARGET_NUM = 4,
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
        cParamSetNeck();
        virtual ~cParamSetNeck() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        bool mIsSetNeck;  // offset: 0x8
        u32 mTargetType;  // offset: 0xc
        MtVector3 mTargetPos;  // offset: 0x10
        u32 mTargetGroup;  // offset: 0x20
        u32 mTargetSetId;  // offset: 0x24
        s32 mTargetJointId;  // offset: 0x28
        bool mDisableSequence;  // offset: 0x2c
        bool mIsAutoOffCtrl;  // offset: 0x2d
        f32 mSpeedRate;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    class cParamSetWait : public cAICopiableParameter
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
        cParamSetWait();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        bool mIsSetDir;  // offset: 0x8
        MtVector3 mDir;  // offset: 0x10
        f32 mSpeed;  // offset: 0x20
        static MyDTI DTI;
    };
public:
    class cParamSetGoto : public cAICopiableParameter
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
        cParamSetGoto();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        MtVector3 mTargetPos;  // offset: 0x10
        u8 mRunType;  // offset: 0x20
        f32 mStopBorder;  // offset: 0x24
        bool mIsSetDir;  // offset: 0x28
        bool mIsPathFinding;  // offset: 0x29
        MtVector3 mDir;  // offset: 0x30
        f32 mSpeed;  // offset: 0x40
        static MyDTI DTI;
    };
public:
    class cParamSetGotoTarget : public cAICopiableParameter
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
        cParamSetGotoTarget();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u8 mTargetType;  // offset: 0x8
        u8 mRunType;  // offset: 0x9
        s32 mTargetId;  // offset: 0xc
        bool mIsSetBorder;  // offset: 0x10
        bool mIsPathFinding;  // offset: 0x11
        f32 mStopBorder;  // offset: 0x14
        bool mIsUseWarp;  // offset: 0x18
        f32 mWarpDist;  // offset: 0x1c
        bool mEnableNoFall;  // offset: 0x20
        static MyDTI DTI;
    };
public:
    class cParamSetMotionGoto : public cFSMUnit::cParamSetMotion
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
        cParamSetMotionGoto();
        virtual ~cParamSetMotionGoto() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        MtVector3 mTargetPos;  // offset: 0x60
        f32 mStopBorder;  // offset: 0x70
        bool mIsSetVelocity;  // offset: 0x74
        MtVector3 mVelocity;  // offset: 0x80
        MtVector3 mAcceleration;  // offset: 0x90
        f32 mVelocityScalar;  // offset: 0xa0
        f32 mAccelerationScalar;  // offset: 0xa4
        bool mIsHover;  // offset: 0xa8
        bool mIsPosHokan;  // offset: 0xa9
        static MyDTI DTI;
    };
public:
    class cParamSetEffect : public cAICopiableParameter
    {
    public:
        enum
        {
            ACT_PLAY = 0,
            ACT_FINISH = 1,
            ACT_KILL = 2,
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
        cParamSetEffect();
        virtual ~cParamSetEffect() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mEfcId;  // offset: 0x8
        u16 mAct;  // offset: 0xc
        u16 mType;  // offset: 0xe
        u16 mIndex;  // offset: 0x10
        u16 mElement;  // offset: 0x12
        u32 mOmId;  // offset: 0x14
        bool mHaveItem;  // offset: 0x18
        static MyDTI DTI;
    };
public:
    class cParamSetEyeBall : public cAICopiableParameter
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
        cParamSetEyeBall();
        virtual ~cParamSetEyeBall() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        MtVector3 mTargetAngle;  // offset: 0x10
        u32 mHokanFrame;  // offset: 0x20
        u32 mDelayFrame;  // offset: 0x24
        static MyDTI DTI;
    };
public:
    class cParamSetEmDie : public cAICopiableParameter
    {
    public:
        enum
        {
            ACT_UNIT_HIDE = 0,
            ACT_UNIT_KILL = 1,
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
        cParamSetEmDie();
        virtual ~cParamSetEmDie() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mAct;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetWaypoint : public cAICopiableParameter
    {
    public:
        enum
        {
            TYPE_DIRECT = 0,
            TYPE_QUEST = 1,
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
        cParamSetWaypoint();
        virtual ~cParamSetWaypoint();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mType;  // offset: 0x8
        s32 mGotoPointNo;  // offset: 0xc
        static MyDTI DTI;
    };
public:
    class cParamSetChangeThink : public cAICopiableParameter
    {
    public:
        enum
        {
            THINK_NONE = 0,
            THINK_PLAYER = 1,
            THINK_ENEMY = 2,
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
        cParamSetChangeThink();
        virtual ~cParamSetChangeThink();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mThink;  // offset: 0x8
        bool mIsInvincible;  // offset: 0xc
        static MyDTI DTI;
    };
public:
    class cParamSetAdjustScrHit : public cAICopiableParameter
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
        cParamSetAdjustScrHit();
        virtual ~cParamSetAdjustScrHit();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        bool mIsStop;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetAttendNpc : public cAICopiableParameter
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
        cParamSetAttendNpc();
        virtual ~cParamSetAttendNpc();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        bool mIsAttend;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetDisableTouchAction : public cAICopiableParameter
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
        cParamSetDisableTouchAction();
        virtual ~cParamSetDisableTouchAction();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        bool mIsDisableTouch;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetDispWeapon : public cAICopiableParameter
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
        cParamSetDispWeapon();
        virtual ~cParamSetDispWeapon() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        bool mIsDispWepMain;  // offset: 0x8
        bool mIsDispWepSub;  // offset: 0x9
        static MyDTI DTI;
    };
public:
    class cParamSetShadowCast : public cAICopiableParameter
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
        cParamSetShadowCast();
        virtual ~cParamSetShadowCast() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        bool mIsShadowCast;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetHaveThing : public cAICopiableParameter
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
        cParamSetHaveThing();
        virtual ~cParamSetHaveThing();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mHaveThing;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetCallSe : public cAICopiableParameter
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
        cParamSetCallSe();
        virtual ~cParamSetCallSe() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        u32 mSeId;  // offset: 0x8
        s32 mJointNo;  // offset: 0xc
        u32 mDelayFrame;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    class cParamSetHakuryuStoneLevel : public cAICopiableParameter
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
        cParamSetHakuryuStoneLevel();
        virtual ~cParamSetHakuryuStoneLevel() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mStoneLevel;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetParts : public cAICopiableParameter
    {
    public:
        enum
        {
            PARTS_OFF = 0,
            PARTS_ON = 1,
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
        cParamSetParts();
        virtual ~cParamSetParts() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mType;  // offset: 0x8
        u32 mParts;  // offset: 0xc
        static MyDTI DTI;
    };
public:
    class cParamSetVibUnit : public cAICopiableParameter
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
        cParamSetVibUnit();
        virtual ~cParamSetVibUnit() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        u32 mVib;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetEmMontage : public cAICopiableParameter
    {
    public:
        enum
        {
            MONTAGE_OFF = 0,
            MONTAGE_ON = 1,
            MONTAGE_SET = 2,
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
        cParamSetEmMontage();
        virtual ~cParamSetEmMontage() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mType;  // offset: 0x8
        u32 mMontage;  // offset: 0xc
        bool mDisableMotSeq;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    class cParamSetHeadCtrl : public cAICopiableParameter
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
        cParamSetHeadCtrl();
        virtual ~cParamSetHeadCtrl() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        s16 mHeadCtrl;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetEyeClose : public cAICopiableParameter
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
        cParamSetEyeClose();
        virtual ~cParamSetEyeClose() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        bool mEyeClose;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetDispMiniMap : public cAICopiableParameter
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
        cParamSetDispMiniMap();
        virtual ~cParamSetDispMiniMap() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        bool mIsDispMiniMap;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetIK : public cAICopiableParameter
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
        cParamSetIK();
        virtual ~cParamSetIK() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        bool mActive;  // offset: 0x8
        static MyDTI DTI;
    };
public:
    class cParamSetEnemyHP : public cAICopiableParameter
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
        cParamSetEnemyHP();
        virtual ~cParamSetEnemyHP() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        f32 mHPParcentage;  // offset: 0x8
        static MyDTI DTI;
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
    u32 getStatus() const;
protected:
    void setStatus(u32 status);
public:
    virtual void callbackUpdate();  // vtable slot 7
    u32 stateUpdateSetWait(MtObject* pParam, MtObject* pCaller);
    u32 stateSetWait(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetGoto(MtObject* pParam, MtObject* pCaller);
    u32 stateSetGoto(MtObject* pParam, MtObject* pCaller);
    u32 stateExitSetGoto(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetGotoTarget(MtObject* pParam, MtObject* pCaller);
    u32 stateSetGotoTarget(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetMotion(MtObject* pParam, MtObject* pCaller);
    u32 stateSetMotion(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetMotionGoto(MtObject* pParam, MtObject* pCaller);
    u32 stateSetMotionGoto(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetAction(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEffect(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetNeck(MtObject* pParam, MtObject* pCaller);
    u32 stateSetNeck(MtObject* pParam, MtObject* pCaller);
    u32 stateExitSetNeck(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEyeBall(MtObject* pParam, MtObject* pCaller);
    u32 stateSetEyeBall(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEmDie(MtObject* pParam, MtObject* pCaller);
    u32 stateSetEmDie(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetWaypoint(MtObject* pParam, MtObject* pCaller);
    u32 stateSetWaypoint(MtObject* pParam, MtObject* pCaller);
    u32 stateExitSetWaypoint(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateChangeThink(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetAdjScr(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetAttendNpc(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetDisableTouchAction(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetOpenDoor(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetDispWeapon(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetShadowCast(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetHaveThing(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetCallSeUnit(MtObject* pParam, MtObject* pCaller);
    u32 stateSetCallSeUnit(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetHakuryuStoneLevel(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetParts(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetVibUnit(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEmMontage(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetHeadCtrl(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEyeClose(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetDispMiniMap(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetIK(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetGotoInitPos(MtObject* pParam, MtObject* pCaller);
    u32 stateSetGotoInitPos(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEnemyHP(MtObject* pParam, MtObject* pCaller);
    bool isStop();
    bool isStop(const MtVector3& targetPos);
    f32 getStopBorder() const;
    bool isEndSetMotion() const;
    bool isEndSetNeck() const;
    bool isLand() const;
    bool isGoalWaypoint() const;
    u32 getHp() const;
    f32 getHpPercent() const;
    f32 getDistanceToPlayer() const;
    f32 getDistanceToLeader() const;
    bool isUpdateWaypoint() const;
    f32 getDistanceToEnemy() const;
    bool isBattleStartMogock();
    bool isDiedMogock();
    bool isChangeMaster() const;
    void setChangeMaster();
    bool isExistEnemyUnit() const;
    bool isTouchActionFromPlayer() const;
    f32 getDistanceToInitPos() const;
protected:
    void setStopBorder(f32 stopBorder);
    void openDoor();
    bool setWaitInput();
    bool setMoveInput(const MtVector3& targetPos, u8 moveType);
    void followNpcWarp(f32 distance, uNpc* pNpc);
    void implStateUpdateSetMotionHuman(uHuman* pHuman, cParamSetMotion* pParam);
    void implStateUpdateSetActionHuman(uHuman* pHuman, cParamSetAction* pParam);
    void implStateSetNeckNpc(uNpc* pNpc, cParamSetNeck* pParam);
    void implStateUpdateSetMotionEnemy(uEnemy* pEnemy, cParamSetMotion* pParam);
    void implStateUpdateSetActionEnemy(uEnemy* pEnemy, cParamSetAction* pParam);
    void implStateSetNeckEnemy(uEnemy* pEnemy, cParamSetNeck* pParam);
public:
    cFSMUnit();
    virtual void move();  // vtable slot 6
protected:
    virtual void createPropertyFSM(MtPropertyList& s);  // vtable slot 9
public:
    template <typename Tx> Tx* getOwnerUnit() const;
    template <typename Tx> Tx* getComponent(const uDDOModel* pModel) const;
protected:
    u32 mStatus;  // offset: 0xb4
    u32 mStartFrame;  // offset: 0xb8
    u32 mRnoSE;  // offset: 0xbc
    u32 mStartEyeBallFrame;  // offset: 0xc0
    u32 mRnoEye;  // offset: 0xc4
    f32 mCallEffectTimer;  // offset: 0xc8
    MtVector3 mTargetPos;  // offset: 0xd0
    MtVector3 mOldPos;  // offset: 0xe0
    MtVector3 mOldPosPast;  // offset: 0xf0
    MtVector3 mDir;  // offset: 0x100
    MtVector3 mNoMovePos;  // offset: 0x110
    MtVector3 mWarpTargetPos;  // offset: 0x120
    f32 mStopBorder;  // offset: 0x130
    f32 mWaitTimer;  // offset: 0x134
    f32 mNoMoveTimer;  // offset: 0x138
    u32 mTargetUID;  // offset: 0x13c
    bool mIsSetPathFinding;  // offset: 0x140
    bool mIsSetDir;  // offset: 0x141
    bool mIsPosHokan;  // offset: 0x142
    bool mIsForceWarp;  // offset: 0x143
    bool mCanMove;  // offset: 0x144
    bool mIsGotoPlayer;  // offset: 0x145
    bool mIsChangeMaster;  // offset: 0x146
    uEvHeadTarget* mpEvHeadTarget;  // offset: 0x148
public:
    static MyDTI DTI;
};

inline void* cFSMUnit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline f32 cFSMUnit::getStopBorder() const {
    return this->mStopBorder;
}

inline void cFSMUnit::setChangeMaster() {
    this->mIsChangeMaster = true;
}

inline void cFSMUnit::setStopBorder(f32 stopBorder) {
    this->mStopBorder = stopBorder;
}

inline void* cFSMUnit::uEvHeadTarget::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline const MtVector3& cFSMUnit::uEvHeadTarget::getTargetPos() {
    if (this->mType != 0) {
        return this->mTargetPos;
    } else {
        return this->mTargetOfsPos;
    }
}

inline void* cFSMUnit::cParamSetMotion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cFSMUnit::cParamSetAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetAction::cParamSetAction() {
    this->mActionType = 0;
}

inline void* cFSMUnit::cParamSetNeck::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cFSMUnit::cParamSetWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cFSMUnit::cParamSetGoto::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cFSMUnit::cParamSetGotoTarget::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetGotoTarget::cParamSetGotoTarget() {
    this->mTargetType = 0;
    this->mRunType = 0;
    this->mTargetId = -1;
    this->mIsSetBorder = false;
    this->mIsPathFinding = false;
    this->mStopBorder = 100.0f;
    this->mIsUseWarp = false;
    this->mWarpDist = 3500.0f;
    this->mEnableNoFall = false;
}

inline void* cFSMUnit::cParamSetMotionGoto::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cFSMUnit::cParamSetEffect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetEffect::cParamSetEffect() {
    this->mHaveItem = false;
    this->mIndex = 0;
    this->mElement = 0;
    this->mOmId = 0;
    this->mEfcId = 0;
    this->mAct = 0;
    this->mType = 0;
}

inline void* cFSMUnit::cParamSetEyeBall::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cFSMUnit::cParamSetEmDie::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetEmDie::cParamSetEmDie() {
    this->mAct = 0;
}

inline void* cFSMUnit::cParamSetWaypoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetWaypoint::cParamSetWaypoint() {
    this->mType = 0;
    this->mGotoPointNo = -1;
}

inline void* cFSMUnit::cParamSetChangeThink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetChangeThink::cParamSetChangeThink() {
    this->mThink = 0;
    this->mIsInvincible = true;
}

inline void* cFSMUnit::cParamSetAdjustScrHit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetAdjustScrHit::cParamSetAdjustScrHit() {
    this->mIsStop = false;
}

inline void* cFSMUnit::cParamSetAttendNpc::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetAttendNpc::cParamSetAttendNpc() {
    this->mIsAttend = false;
}

inline void* cFSMUnit::cParamSetDisableTouchAction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetDisableTouchAction::cParamSetDisableTouchAction() {
    this->mIsDisableTouch = false;
}

inline void* cFSMUnit::cParamSetDispWeapon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetDispWeapon::cParamSetDispWeapon() {
    this->mIsDispWepMain = true;
    this->mIsDispWepSub = true;
}

inline void* cFSMUnit::cParamSetShadowCast::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetShadowCast::cParamSetShadowCast() {
    this->mIsShadowCast = false;
}

inline void* cFSMUnit::cParamSetHaveThing::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetHaveThing::cParamSetHaveThing() {
    this->mHaveThing = 0;
}

inline void* cFSMUnit::cParamSetCallSe::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetCallSe::cParamSetCallSe() {
    this->mSeId = 0;
    this->mJointNo = -1;
    this->mDelayFrame = 0;
}

inline void* cFSMUnit::cParamSetHakuryuStoneLevel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetHakuryuStoneLevel::cParamSetHakuryuStoneLevel() {
    this->mStoneLevel = 0;
}

inline void* cFSMUnit::cParamSetParts::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetParts::cParamSetParts() {
    this->mType = 0;
    this->mParts = 0;
}

inline void* cFSMUnit::cParamSetVibUnit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetVibUnit::cParamSetVibUnit() {
    this->mVib = 0;
}

inline void* cFSMUnit::cParamSetEmMontage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetEmMontage::cParamSetEmMontage() {
    this->mType = 0;
    this->mMontage = 0;
    this->mDisableMotSeq = true;
}

inline void* cFSMUnit::cParamSetHeadCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetHeadCtrl::cParamSetHeadCtrl() {
    this->mHeadCtrl = 0;
}

inline void* cFSMUnit::cParamSetEyeClose::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetEyeClose::cParamSetEyeClose() {
    this->mEyeClose = true;
}

inline void* cFSMUnit::cParamSetDispMiniMap::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetDispMiniMap::cParamSetDispMiniMap() {
    this->mIsDispMiniMap = true;
}

inline void* cFSMUnit::cParamSetIK::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetIK::cParamSetIK() {
    this->mActive = false;
}

inline void* cFSMUnit::cParamSetEnemyHP::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cFSMUnit::cParamSetEnemyHP::cParamSetEnemyHP() {
    this->mHPParcentage = 1.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpFsmCtrl.h"
#include "cpInput.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uNpc.h"

template <typename Tx>
Tx* cFSMUnit::getOwnerUnit() const {
    if (getOwner() == nullptr) {
        return nullptr;
    }
    return static_cast<Tx*>(static_cast<cpComponent*>(getOwner())->getOwner()->cast(Tx::DTI));
}

template <typename Tx>
Tx* cFSMUnit::getComponent(const uDDOModel* pModel) const {
    if (pModel->getRootComponent() == nullptr) {
        return nullptr;
    }
    return static_cast<Tx*>(pModel->getRootComponent()->find(Tx::DTI, true, true));
}

inline void cFSMUnit::implStateSetNeckEnemy(uEnemy* pEnemy, cFSMUnit::cParamSetNeck* pParam) {
    if (pEnemy == nullptr || pParam == nullptr) {
        return;
    }
    if (mpEvHeadTarget == nullptr) {
        return;
    }
    pEnemy->setFsmTarget(nullptr, mpEvHeadTarget->getTargetPos(), mpEvHeadTarget->mTargetJointId);
}

inline void cFSMUnit::implStateUpdateSetActionEnemy(uEnemy* pEnemy, cFSMUnit::cParamSetAction* pParam) {
    if (pParam == nullptr || pEnemy == nullptr) {
        return;
    }
    cpFsmCtrl* pFsmCtrl = getComponent<cpFsmCtrl>(pEnemy);
    cpActionRequest* pActReqCp = getComponent<cpActionRequest>(pEnemy);
    if (pFsmCtrl == nullptr || pActReqCp == nullptr) {
        return;
    }
    u32 motNo = 0;
    if (pParam->mActionType == cParamSetAction::ACTTYPE_DRAWN_SWORD) {
        motNo = 91;
    }
    pActReqCp->requestArgAction(motNo, 23, 0, 0, 0, 0.0f, 0.0f, 5.0f, 1.0f);
}

inline void cFSMUnit::implStateUpdateSetActionHuman(uHuman* pHuman, cFSMUnit::cParamSetAction* pParam) {
    if (pHuman == nullptr || pParam == nullptr) {
        return;
    }
    switch (pParam->mActionType) {
    case cParamSetAction::ACTTYPE_DRAWN_SWORD:
        pHuman->setDrawingSword(true);
        static_cast<uNpc*>(pHuman)->setGripFinger();
        break;
    case cParamSetAction::ACTTYPE_PAY_SWORN:
        pHuman->setDrawingSword(false);
        break;
    }
}

inline void cFSMUnit::setStatus(u32 status) {
    mStatus = status;
}

inline bool cFSMUnit::setWaitInput() {
    uDDOModel* pModel = getOwnerUnit<uDDOModel>();
    if (pModel == nullptr || !pModel->isEnable()) {
        return false;
    }
    cpInput* pInputCp = pModel->getInputPtr();
    if (pInputCp == nullptr) {
        return false;
    }
    pInputCp->mMoveInfo.type = 0;
    pInputCp->mMoveInfo.speed = 0.0f;
    mCanMove = false;
    return true;
}

inline u32 cFSMUnit::cParamSetMotion::getMotionNo() const {
    static const s32 bank[21] = {0x000, 0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700, 0x800, 0x900, 0xa00, 0xb00, 0xc00, 0x000, 0x100, 0x200, 0x300, 0x400, 0x500, 0xd00, 0x900};
    return bank[mBankNo] + mMotNo;
}

inline cFSMUnit::cParamSetMotionGoto::cParamSetMotionGoto() : mTargetPos(MtVector3::Zero), mStopBorder(50.0f), mIsSetVelocity(false), mVelocity(MtVector3::Zero), mAcceleration(MtVector3::Zero), mVelocityScalar(0.0f), mAccelerationScalar(0.0f), mIsHover(false), mIsPosHokan(true) {
    mBankNo = 5;
}

inline MtAllocator* cFSMUnit::cParamSetMotionGoto::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetMotionGoto::DTI);
}

inline MtAllocator* cFSMUnit::uEvHeadTarget::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MtAllocator* cFSMUnit::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::DTI);
}

inline void cFSMUnit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::uEvHeadTarget::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::uEvHeadTarget::DTI)->memAlloc(sz, align, ::cFSMUnit::uEvHeadTarget::DTI.::MtDTI::getID());
}

inline void cFSMUnit::uEvHeadTarget::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::uEvHeadTarget::DTI)->memFree(p_addr);
}

inline cFSMUnit::uEvHeadTarget::uEvHeadTarget() {
    this->mType = 0;
    this->mGroup = 0;
    this->mId = 0;
    this->mTargetPos.x = ::MtVector3::Zero.x;
    this->mTargetPos.y = ::MtVector3::Zero.y;
    this->mTargetPos.z = ::MtVector3::Zero.z;
    this->mTargetPos.pad_ = 0.0f;
    this->mTargetOfsPos.x = ::MtVector3::Zero.x;
    this->mTargetOfsPos.y = ::MtVector3::Zero.y;
    this->mTargetOfsPos.z = ::MtVector3::Zero.z;
    this->mTargetOfsPos.pad_ = 0.0f;
    this->mTargetJointId = 0;
}

inline void* cFSMUnit::cParamSetMotion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetMotion::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetMotion::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetMotion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetMotion::DTI)->memFree(p_addr);
}

inline cFSMUnit::cParamSetMotion::cParamSetMotion() {
    this->mBankNo = 8;
    this->mMotNo = 0;
    this->mHokan = 5.0f;
    this->mStartFrame = 0.0f;
    this->mEndFrame = 0.0f;
    this->mMotSpeed = 1.0f;
    this->mIsLoop = true;
    this->mIsSetDir = false;
    this->mIsDispItem = false;
    this->mIsSetEndFrame = false;
    this->mIsNullTransFix = false;
    this->mIsNullTransOff = false;
    this->mIsNullAngleFix = false;
    this->mDir.x = ::MtVector3::AxisX.x;
    this->mDir.y = ::MtVector3::AxisX.y;
    this->mDir.z = ::MtVector3::AxisX.z;
    this->mDir.pad_ = 0.0f;
    this->mSpeed = 0.087266475f;
    this->mIsCallVoice = true;
    this->mIsUseFingerMotion = false;
    this->mFingerMotionNo = 0;
    this->mFingerHokan = 5.0f;
    this->mFingerSpeed = 1.0f;
    this->mIsDisableFall = false;
    this->mMotionSeOffBank = -1;
}

inline void* cFSMUnit::cParamSetAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetAction::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetAction::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetAction::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetNeck::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetNeck::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetNeck::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetNeck::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetNeck::DTI)->memFree(p_addr);
}

inline cFSMUnit::cParamSetNeck::cParamSetNeck() {
    this->mIsSetNeck = false;
    this->mTargetType = 0;
    this->mTargetPos.x = ::MtVector3::Zero.x;
    this->mTargetPos.y = ::MtVector3::Zero.y;
    this->mTargetPos.z = ::MtVector3::Zero.z;
    this->mTargetPos.pad_ = 0.0f;
    this->mTargetGroup = 0;
    this->mTargetSetId = 0;
    this->mTargetJointId = -1;
    this->mDisableSequence = false;
    this->mIsAutoOffCtrl = true;
    this->mSpeedRate = 1.0f;
}

inline void* cFSMUnit::cParamSetWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetWait::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetWait::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetWait::DTI)->memFree(p_addr);
}

inline cFSMUnit::cParamSetWait::cParamSetWait() {
    this->mIsSetDir = false;
    this->mDir.x = ::MtVector3::AxisX.x;
    this->mDir.y = ::MtVector3::AxisX.y;
    this->mDir.z = ::MtVector3::AxisX.z;
    this->mDir.pad_ = 0.0f;
    this->mSpeed = 0.087266475f;
}

inline void* cFSMUnit::cParamSetGoto::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetGoto::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetGoto::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetGoto::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetGoto::DTI)->memFree(p_addr);
}

inline cFSMUnit::cParamSetGoto::cParamSetGoto() {
    this->mTargetPos.x = ::MtVector3::Zero.x;
    this->mTargetPos.y = ::MtVector3::Zero.y;
    this->mTargetPos.z = ::MtVector3::Zero.z;
    this->mTargetPos.pad_ = 0.0f;
    this->mRunType = 0;
    this->mStopBorder = 50.0f;
    this->mIsSetDir = false;
    this->mIsPathFinding = false;
    this->mDir.x = ::MtVector3::AxisX.x;
    this->mDir.y = ::MtVector3::AxisX.y;
    this->mDir.z = ::MtVector3::AxisX.z;
    this->mDir.pad_ = 0.0f;
    this->mSpeed = 0.087266475f;
}

inline void* cFSMUnit::cParamSetGotoTarget::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetGotoTarget::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetGotoTarget::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetGotoTarget::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetGotoTarget::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetMotionGoto::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetMotionGoto::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetMotionGoto::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetMotionGoto::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetMotionGoto::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetEffect::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEffect::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetEffect::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetEffect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEffect::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetEyeBall::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEyeBall::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetEyeBall::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetEyeBall::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEyeBall::DTI)->memFree(p_addr);
}

inline cFSMUnit::cParamSetEyeBall::cParamSetEyeBall() {
    this->mTargetAngle.x = ::MtVector3::Zero.x;
    this->mTargetAngle.y = ::MtVector3::Zero.y;
    this->mTargetAngle.z = ::MtVector3::Zero.z;
    this->mTargetAngle.pad_ = 0.0f;
    this->mHokanFrame = 5;
    this->mDelayFrame = 0;
}

inline void* cFSMUnit::cParamSetEmDie::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEmDie::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetEmDie::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetEmDie::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEmDie::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetWaypoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetWaypoint::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetWaypoint::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetWaypoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetWaypoint::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetChangeThink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetChangeThink::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetChangeThink::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetChangeThink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetChangeThink::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetAdjustScrHit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetAdjustScrHit::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetAdjustScrHit::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetAdjustScrHit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetAdjustScrHit::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetAttendNpc::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetAttendNpc::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetAttendNpc::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetAttendNpc::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetAttendNpc::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetDisableTouchAction::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetDisableTouchAction::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetDisableTouchAction::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetDisableTouchAction::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetDisableTouchAction::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetDispWeapon::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetDispWeapon::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetDispWeapon::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetDispWeapon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetDispWeapon::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetShadowCast::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetShadowCast::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetShadowCast::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetShadowCast::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetShadowCast::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetHaveThing::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetHaveThing::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetHaveThing::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetHaveThing::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetHaveThing::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetCallSe::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetCallSe::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetCallSe::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetCallSe::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetCallSe::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetHakuryuStoneLevel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetHakuryuStoneLevel::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetHakuryuStoneLevel::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetHakuryuStoneLevel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetHakuryuStoneLevel::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetParts::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetParts::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetParts::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetParts::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetParts::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetVibUnit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetVibUnit::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetVibUnit::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetVibUnit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetVibUnit::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetEmMontage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEmMontage::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetEmMontage::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetEmMontage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEmMontage::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetHeadCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetHeadCtrl::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetHeadCtrl::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetHeadCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetHeadCtrl::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetEyeClose::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEyeClose::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetEyeClose::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetEyeClose::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEyeClose::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetDispMiniMap::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetDispMiniMap::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetDispMiniMap::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetDispMiniMap::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetDispMiniMap::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetIK::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetIK::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetIK::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetIK::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetIK::DTI)->memFree(p_addr);
}

inline void* cFSMUnit::cParamSetEnemyHP::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEnemyHP::DTI)->memAlloc(sz, align, ::cFSMUnit::cParamSetEnemyHP::DTI.::MtDTI::getID());
}

inline void cFSMUnit::cParamSetEnemyHP::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMUnit::cParamSetEnemyHP::DTI)->memFree(p_addr);
}
