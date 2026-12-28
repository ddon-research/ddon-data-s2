#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "nOcdMsg.h"

// Forward declarations
namespace nNetMsg { class cDecoder; }
namespace nNetMsgData { namespace GameNormal { struct stDoorData; } }
namespace nNetMsgData { namespace GameNormal { struct stFlagData; } }
namespace nNetMsgData { namespace SetNormal { struct stMasterReleaseInfo; } }
namespace nNetMsgData { namespace SetNormal { struct stMasterRequestInfo; } }
namespace nNetwork { class Coder; }
namespace nNetwork { class Decoder; }
namespace nObjCondition { struct stOcdActiveInfo; }
namespace nObjCondition { struct stOcdActiveMsg; }

namespace nNetMsgData {
namespace nCtrl {
    enum NET_MSG_ID
    {
        NET_MSG_ID_NOTHING = 0,
        NET_MSG_ID_ACT_BASE = 1,
        NET_MSG_ID_ACT_NORMAL = 2,
        NET_MSG_ID_ACT_NORMAL_EX = 3,
        NET_MSG_ID_ACT_RESET = 4,
        NET_MSG_ID_ACT_RESET_EX = 5,
        NET_MSG_ID_ACT_ACTION_ONLY = 6,
        NET_MSG_ID_ACT_ACTION_ONLY_EX = 7,
        NET_MSG_ID_ACT_SHL_SHOT = 8,
        NET_MSG_ID_ACT_TARGET = 9,
        NET_MSG_ID_ACT_DIE = 10,
        NET_MSG_ID_ACT_ENEMY_CLIMB = 11,
        NET_MSG_ID_ACT_CLIFF_HANG = 12,
        NET_MSG_ID_ACT_BOW = 13,
        NET_MSG_ID_ACT_REVIVE_CMC = 14,
        NET_MSG_ID_ACT_WAND_MAGIC_SHL_SET = 15,
        NET_MSG_ID_ACT_MAGIC_ITEM = 16,
        NET_MSG_ID_ACT_THROW_ITEM = 17,
        NET_MSG_ID_ACT_LIFT_BIGIN_ITEM = 18,
        NET_MSG_ID_ACT_RESPAWN = 19,
        NET_MSG_ID_ACT_WALL_CLIMB = 20,
        NET_MSG_ID_PERIODIC_TOP = 21,
        NET_MSG_ID_PERIODIC_NORMAL = 21,
        NET_MSG_ID_PERIODIC_ANGLE_Y = 22,
        NET_MSG_ID_PERIODIC_POS = 23,
        NET_MSG_ID_PERIODIC_CONDITION = 24,
        NET_MSG_ID_PERIODIC_TARGET = 25,
        NET_MSG_ID_PERIODIC_NOTHING = 26,
        NET_MSG_ID_PERIODIC_CATCH = 27,
        NET_MSG_ID_PERIODIC_ENEMY_CLIMB = 28,
        NET_MSG_ID_PERIODIC_END = 28,
        NET_MSG_ID_PERIODIC_INTERFACE = 29,
        NET_MSG_ID_PERIODIC_BOTTOM = 30,
        NET_MSG_ID_CATCH_REQUEST = 30,
        NET_MSG_ID_CAUGHT_RESULT = 31,
        NET_MSG_ID_ACT_CAUGHT = 32,
        NET_MSG_ID_OM_PUT = 33,
        NET_MSG_ID_OM_THROW = 34,
        NET_MSG_ID_SHL_DELETE = 35,
        NET_MSG_ID_SHL_SHOT = 36,
        NET_MSG_ID_STICK_SHL = 37,
        NET_MSG_SHL_SLAVE_KILL_SEND = 38,
        NET_MSG_SHL_KILL_SYNC = 39,
        NET_MSG_STATE_LIVE = 40,
        NET_MSG_ID_EM5800 = 41,
        NET_MSG_ID_TARGET = 42,
        NET_MSG_ID_SLAVE_DAMAGE = 43,
        NET_MSG_ID_ACT_RESCUE = 44,
        NET_MSG_ID_ACT_RESCUE_ONLY = 45,
        NET_MSG_ID_ENEMYSTATUS_CTRL = 46,
        NET_MSG_ID_ENEMYWAITTING = 47,
        NET_MSG_ID_ENEMYSTARTWAIT = 48,
        NET_MSG_ID_CORE_POINT = 49,
        NET_MSG_ID_CORE_POINT_SLAVE = 50,
        NET_MSG_ID_OCD_HOLY_ABSORP = 51,
        NET_MSG_ID_ACT_DAMAGE = 52,
        NET_MSG_ID_MASTER_PARAM = 53,
        NET_MSG_ID_CUSTOM_SYNC = 54,
        NET_MSG_ID_SERVER_DAMAGE = 55,
        NET_MSG_ID_ACT_CATCH = 56,
        NET_MSG_ID_CS_CHANGE = 57,
        NET_MSG_ID_SOUL_ABSORP = 58,
        NET_MSG_ID_SHL_REQUEST_FROM_SLAVE = 59,
        NET_MSG_ID_NUM = 60,
        NET_MSG_ID_MAX = 127,
        NET_MSG_ID_ACT_LOBBY_OFF = 128,
        NET_MSG_ID_DEFAULT = 255,
        NET_MSG_ID_PERIODIC_DEFAULT = 255,
    };
}  // namespace nCtrl
}  // namespace nNetMsgData

namespace nNetMsgData {
namespace nGame {
    enum NET_MSG_ID_GAME
    {
        NET_MSG_ID_GAME_NOTHING = 0,
        NET_MSG_ID_GAME_STAGE = 1,
        NET_MSG_ID_GAME_REVIVE_STOCK = 2,
        NET_MSG_ID_GAME_PERIOD = 3,
        NET_MSG_ID_GAME_FLAG = 4,
        NET_MSG_ID_GAME_OM = 5,
        NET_MSG_ID_GAME_PAWN_ENTRY_PARTY = 6,
        NET_MSG_ID_GAME_PAWN_MSG = 7,
        NET_MSG_ID_GAME_ENTRY_PARTY = 8,
        NET_MSG_ID_GAME_DROP_ITEM = 9,
        NET_MSG_ID_GAME_SET_EM_DIE = 10,
        NET_MSG_ID_GAME_OPEN_DOOR = 11,
        NET_MSG_ID_GAME_FREEMARKER = 12,
        NET_MSG_ID_GAME_LOST_RETURN_REQ = 13,
        NET_MSG_ID_GAME_PAWN_ORDER = 14,
        NET_MSG_ID_GAME_NUM = 15,
        NET_MSG_ID_GAME_MAX = 127,
    };
}  // namespace nGame
}  // namespace nNetMsgData

namespace nNetMsgData {
namespace nGame {
    enum NET_MSG_ID_GAME_EASY
    {
        NET_MSG_ID_GAME_EASY_NOTHING = 15,
        NET_MSG_ID_GAME_EASY_WEAPON_LOAD = 16,
        NET_MSG_ID_GAME_EASY_PRT_SET = 17,
        NET_MSG_ID_GAME_EASY_PRT_INFO = 18,
        NET_MSG_ID_GAME_EASY_AREA_RELEASE = 19,
        NET_MSG_ID_GAME_EASY_EVENT = 20,
        NET_MSG_ID_GAME_EASY_NPC_MESSAGE = 21,
        NET_MSG_ID_GAME_EASY_AREA_JUMP_SYNC = 22,
        NET_MSG_ID_GAME_EASY_NUM = 23,
    };
}  // namespace nGame
}  // namespace nNetMsgData

namespace nNetMsgData {
namespace nItemMgr {
    enum NET_MSG_ID_ITEM
    {
        NET_MSG_ID_ITEM_NOTHING = 0,
        NET_MSG_ID_ITEM_NUM = 1,
        NET_MSG_ID_ITEM_MAX = 127,
    };
}  // namespace nItemMgr
}  // namespace nNetMsgData

namespace nNetMsgData {
namespace nSetMgr {
    enum NET_MSG_ID_SET
    {
        NET_MSG_ID_SET_NOTHING = 0,
        NET_MSG_ID_SET_BASE = 1,
        NET_MSG_ID_SET_REQUEST_MASTER = 2,
        NET_MSG_ID_SET_CHANGE_MASTER = 3,
        NET_MSG_ID_SET_RELEASE_MASTER = 4,
        NET_MSG_ID_SET_MASTER_INFO = 5,
        NET_MSG_ID_SET_THROW_MASTER = 6,
        NET_MSG_ID_SET_REQUEST_CREATE_CONTEXT = 7,
        NET_MSG_ID_SET_CREATE_CONTEXT = 8,
        NET_MSG_ID_SET_NUM = 9,
        NET_MSG_ID_SET_MAX = 127,
    };
}  // namespace nSetMgr
}  // namespace nNetMsgData

namespace nNetMsgData {
namespace nTool {
    enum NET_MSG_ID_TOOL
    {
        NET_MSG_ID_TOOL_NOTHING = 0,
        NET_MSG_ID_TOOL_BASE = 1,
        NET_MSG_ID_TOOL_PAWN_SET = 2,
        NET_MSG_ID_TOOL_NUM = 3,
        NET_MSG_ID_TOOL_MAX = 127,
    };
}  // namespace nTool
}  // namespace nNetMsgData

namespace nNetMsgData {
namespace nTool {
    enum NET_MSG_ID_TOOL_EASY
    {
        NET_MSG_ID_TOOL_EASY_NOTHING = 3,
        NET_MSG_ID_TOOL_EASY_DIP = 4,
        NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_START = 5,
        NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_END = 6,
        NET_MSG_ID_TOOL_EASY_DAMAGE_PROFILE_NODE = 7,
        NET_MSG_ID_TOOL_EASY_TEST = 8,
        NET_MSG_ID_TOOL_EASY_NUM = 9,
    };
}  // namespace nTool
}  // namespace nNetMsgData

// Declarations
namespace nNetMsgData { namespace CtrlAction { struct stBowActInfo; } }
namespace nNetMsgData { namespace CtrlAction { struct stCatchInfo; } }
namespace nNetMsgData { namespace CtrlAction { struct stMsgCtrlActionData; } }
namespace nNetMsgData { namespace CtrlAction { struct stShlShot; } }
namespace nNetMsgData { namespace CtrlBase { struct stMsgCtrlBaseData; } }
namespace nNetMsgData { namespace GameBase { struct stMsgGameBaseData; } }
namespace nNetMsgData { namespace GameEasy { struct stMsgGameEasyData; } }
namespace nNetMsgData { namespace GameEasy { struct stPRTData; } }
namespace nNetMsgData { namespace GameNormal { struct stEmDieData; } }
namespace nNetMsgData { namespace GameNormal { struct stFreeMarker; } }
namespace nNetMsgData { namespace GameNormal { struct stMsgGameNormalData; } }
namespace nNetMsgData { namespace GameNormal { struct stPawnMsg; } }
namespace nNetMsgData { namespace SetBase { struct stMsgSetBaseData; } }
namespace nNetMsgData { namespace SetNormal { struct stCreateContext; } }
namespace nNetMsgData { namespace SetNormal { struct stMasterChangeInfo; } }
namespace nNetMsgData { namespace SetNormal { struct stMasterInfo; } }
namespace nNetMsgData { namespace SetNormal { struct stMsgSetNormalData; } }
namespace nNetMsgData { namespace ToolBase { struct stMsgToolBaseData; } }
namespace nNetMsgData { namespace ToolEasy { struct stMsgToolEasyData; } }
namespace nNetMsgData { namespace ToolNormal { struct stMsgToolNormalData; } }
namespace nNetMsgData { struct stNetPos; }
namespace nNetMsgData { struct stVector3; }
namespace nNetMsgData { namespace Base { struct stMsgBaseData; } }
namespace nNetMsgData { namespace Head { struct stMsgHead; } }

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using u64 = __uint64_t;
using HP_DATATYPE = u64;
using f32 = float;
using f64 = double;
using s32 = int;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nNetMsgData {

    enum
    {
        NET_MSG_CHEAT_ERROR = 0,
        NET_MSG_CHEAT_ONE_KILL = 1,
        NET_MSG_CHEAT_BIG_DAMAGE_DEATH = 2,
        NET_MSG_CHEAT_PLAYER_INVISIBLE_HP = 3,
        NET_MSG_CHEAT_HP_ALTER = 4,
        NET_MSG_CHEAT_WARP_PLAYER = 5,
        NET_MSG_CHEAT_POS_ATTRACTED = 6,
        NET_MSG_CHEAT_GOLD_STONE = 7,
        NET_MSG_CHEAT_PLAYER_INVISIBLE_COL = 8,
        NET_MSG_CHEAT_OCD_ALTER = 9,
        NET_MSG_CHEAT_BUY_LOT_LESS_MONEY = 10,
        NET_MSG_CHEAT_INVTYPE_ALTER_PL = 11,
        NET_MSG_CHEAT_INVTYPE_ALTER_EM = 12,
        NET_MSG_CHEAT_INVTYPE_ALTER_GOLD = 13,
        NET_MSG_CHEAT_INVTYPE_ALTER_OTHER = 14,
        NET_MSG_CHEAT_ADD_VELOCITY = 15,
        NET_MSG_CHEAT_MAGIC_BIG_DAMAGE = 16,
        NET_MSG_CHEAT_CHARGE_FAST = 17,
        NET_MSG_CHEAT_DOUBLE_JOIN_MY_PAWN = 97,
        NET_MSG_CHEAT_DOUBLE_JOIN_RENTED_PAWN = 98,
        NET_MSG_CHEAT_CLIENT_TIME_OUT = 99,
    };

    // Forward declarations
    struct stNetPos;
    struct stVector3;

    struct stNetPos
    {
    public:
        f64 x;  // offset: 0x0
        f32 y;  // offset: 0x8
        f64 z;  // offset: 0x10
    };

    struct stVector3
    {
    public:
        f32 x;  // offset: 0x0
        f32 y;  // offset: 0x4
        f32 z;  // offset: 0x8
    };

    void popNetPos(stNetPos& dstPos, nNetMsg::cDecoder& dec);
    void popNormalPos(stVector3& dstPos, nNetMsg::cDecoder& dec);
    void* memAlloc(u32 size, u32 align);
    void memFree(void* pMem);
    u32 createIncludePacketCtrl(u32 msgId);
    bool isIncludePacket(u32 bit, u32 includePacket);
    void decomposeOcdActiveMsg(nObjCondition::stOcdActiveInfo& dstInfo, const nObjCondition::stOcdActiveMsg& srcMsg);
    void pop(void* buff, u32 size, nNetMsg::cDecoder& dec);
    void composeOcdActiveMsg(nObjCondition::stOcdActiveMsg& dstMsg, const nObjCondition::stOcdActiveInfo& srcInfo);
    u8 getOcdMsgBankMask();
    u8 getOcdMsgActiveMask();
    template <typename T> void pop(T& val, nNetMsg::cDecoder& dec);

}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace Head {

        // Forward declarations
        struct stMsgHead;

        struct stMsgHead
        {
        public:
            u8 getMsgGroup() const;
            u8 getMsgId() const;
        public:
            s32 mSessionId;  // offset: 0x0
            u32 mRpcId;  // offset: 0x4
            u32 mMsgIdFull;  // offset: 0x8
            u32 mSearchId;  // offset: 0xc
        };

        void serialize(stMsgHead* pHead, nNetwork::Coder& cod);
        void deserializeCore(stMsgHead* pHead, nNetwork::Decoder& dec);
        stMsgHead* deserialize(nNetwork::Decoder& dec);
        void freeData(stMsgHead* pData);

    }  // namespace Head
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace Base {

        // Forward declarations
        struct stMsgBaseData;

        struct stMsgBaseData
        {
        public:
            u8 mDummy;  // offset: 0x0
        };

        stMsgBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec);
        void freeData(stMsgBaseData* pData);

    }  // namespace Base
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace CtrlAction {
        struct stBowActInfo
        {
        public:
            stBowActInfo();
        public:
            u8 mType;  // offset: 0x0
            u8 mActNo;  // offset: 0x1
            u8 mSkillType;  // offset: 0x2
            u8 mBowNetBit;  // offset: 0x3
            u8 mShlShotNum;  // offset: 0x4
            u8 mArrowNum;  // offset: 0x5
            u32 mTargetUId[4];  // offset: 0x8
            u32 mLockOnId[4];  // offset: 0x18
            bool mIsArrowNum;  // offset: 0x28
            bool mIsShlShotNum;  // offset: 0x29
        };
    }  // namespace CtrlAction
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace CtrlAction {
        struct stCatchInfo
        {
        public:
            stCatchInfo();
        public:
            u8 mCatchType;  // offset: 0x0
            u32 mCatchUid;  // offset: 0x4
            u8 mJointNo;  // offset: 0x8
        };
    }  // namespace CtrlAction
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace CtrlAction {
        struct stMsgCtrlActionData
        {
        public:
            bool mIsEnemy;  // offset: 0x0
            bool mIsCharacter;  // offset: 0x1
            bool mIsHuman;  // offset: 0x2
            bool mIsEnemyLarge;  // offset: 0x3
            nNetMsgData::stNetPos mPos;  // offset: 0x8
            f32 mMoveSpeed;  // offset: 0x20
            f32 mMoveAngle;  // offset: 0x24
            f32 mAngleY;  // offset: 0x28
            u32 mActNo;  // offset: 0x2c
            u8 mActReqPrio;  // offset: 0x30
            u16 mActAtkAdjustUniqueId;  // offset: 0x32
            u32 mActFreeWork;  // offset: 0x34
            HP_DATATYPE mHp;  // offset: 0x38
            u16 mUseRegionBit;  // offset: 0x40
            u64 mRegionRateBit;  // offset: 0x48
            HP_DATATYPE mHpWhite;  // offset: 0x50
            u32 mStamina;  // offset: 0x58
            u16 mCommonWork;  // offset: 0x5c
            u16 mCustomWork;  // offset: 0x5e
            u32 mOcdActiveMsgNum;  // offset: 0x60
            nObjCondition::stOcdActiveInfo mOcdActiveMsgArray[75];  // offset: 0x64
            nNetMsgData::stNetPos mCliffPos;  // offset: 0x190
            nNetMsgData::stVector3 mCliffNormal;  // offset: 0x1a8
            nNetMsgData::stNetPos mCliffStartPos;  // offset: 0x1b8
            nNetMsgData::stNetPos mCliffStartOldPos;  // offset: 0x1d0
            nNetMsgData::stNetPos mWallClimbPos;  // offset: 0x1e8
            nNetMsgData::stVector3 mWallClimbNormal;  // offset: 0x200
            nNetMsgData::stNetPos mWallClimbLandPos;  // offset: 0x210
            u32 mClimbEnemyUId;  // offset: 0x228
            s32 mJointNo;  // offset: 0x22c
            nNetMsgData::stVector3 mJointOffset;  // offset: 0x230
            u16 mNodeIndex;  // offset: 0x23c
            u16 mGeomIndex;  // offset: 0x23e
            u32 mTargetUid;  // offset: 0x240
            nNetMsgData::stNetPos mTargetPos;  // offset: 0x248
            u32 mShlDelFlag;  // offset: 0x260
            u8 mReceiveNum;  // offset: 0x264
            nNetMsgData::CtrlAction::stShlShot* mpShlShot;  // offset: 0x268
            u32 mStateLive;  // offset: 0x270
            nNetMsgData::stNetPos mSafePos;  // offset: 0x278
            u32 mAtkUID;  // offset: 0x290
            u64 mAtkParamUID;  // offset: 0x298
            u64 mdfdNodeUID;  // offset: 0x2a0
            u16 mAtkAdjustUniqueId;  // offset: 0x2a8
            u32 mShlOwnerUID;  // offset: 0x2ac
            u32 mAttackAttr;  // offset: 0x2b0
            nNetMsgData::stVector3 mDamageDir;  // offset: 0x2b4
            u32 mCatchRequestUid;  // offset: 0x2c0
            u8 mCatchRequestType;  // offset: 0x2c4
            u8 mCatchJointNo;  // offset: 0x2c5
            nNetMsgData::stVector3 mCatchHitPos;  // offset: 0x2c8
            nNetMsgData::stNetPos mOmReleasePos;  // offset: 0x2d8
            f32 mOmReleaseAngle;  // offset: 0x2f0
            f32 mOmReleaseQuatW;  // offset: 0x2f4
            f32 mOmReleaseQuatX;  // offset: 0x2f8
            f32 mOmReleaseQuatY;  // offset: 0x2fc
            f32 mOmReleaseQuatZ;  // offset: 0x300
            nNetMsgData::CtrlAction::stCatchInfo mCatchInfo;  // offset: 0x304
            s32 mEncountArea[3];  // offset: 0x310
            u32 mEnemyStatusGroupNoNum;  // offset: 0x31c
            u32 mEnemyStatusGroupNo[16];  // offset: 0x320
            u32 mEnemyStatusSubGroupNo[16];  // offset: 0x360
            u64 mEnemyBitCtrlCollision;  // offset: 0x3a0
            u8 mEnemyCtrlRegionSelectNo;  // offset: 0x3a8
            u64 mEnemyBitCtrlParts;  // offset: 0x3b0
            u64 mEnemyBitCtrlWorkRate;  // offset: 0x3b8
            u64 mEnemyBitCtrlScale;  // offset: 0x3c0
            u64 mEnemyBitCtrlMontage;  // offset: 0x3c8
            u32 mEnemyBitCtrlSyncBit;  // offset: 0x3d0
            u64 mAttackParamUIDForDmVec;  // offset: 0x3d8
            u32 mBowNetUpdateFlag;  // offset: 0x3e0
            nNetMsgData::CtrlAction::stBowActInfo mBowNetDataUp;  // offset: 0x3e4
            nNetMsgData::CtrlAction::stBowActInfo mBowNetDataLow;  // offset: 0x410
            nNetMsgData::CtrlAction::stBowActInfo mBowNetDataPeriod;  // offset: 0x43c
            nNetMsgData::stNetPos mBowNetAimPos;  // offset: 0x468
            u8 mBowArrowType;  // offset: 0x480
            f32 mEnchantRate;  // offset: 0x484
            f32 mAilmentDamage;  // offset: 0x488
            f32 mShakeEndurance;  // offset: 0x48c
            f32 mRageShrinkEndurance;  // offset: 0x490
            u8 mStickCreateControl;  // offset: 0x494
            u32 mStickShlUniqueId;  // offset: 0x498
            u32 mStickUniqueId;  // offset: 0x49c
            u8 mStickJointNo;  // offset: 0x4a0
            u8 mStickShlGroup;  // offset: 0x4a1
            u8 mStickShlIndex;  // offset: 0x4a2
            nNetMsgData::stVector3 mStickJointOffset;  // offset: 0x4a4
            nNetMsgData::stVector3 mStickDirection;  // offset: 0x4b0
            HP_DATATYPE mRegionHp[9];  // offset: 0x4c0
            bool mEnemyWaitting;  // offset: 0x508
            bool mEnemyStartWait;  // offset: 0x509
            u16 mRegionCorePointID;  // offset: 0x50a
            u16 mActiveTimer;  // offset: 0x50c
            u16 mRegionCorePointID_Slave;  // offset: 0x50e
            u16 mActiveTimer_Slave;  // offset: 0x510
            u32 mHolyAbsorpAtkUID;  // offset: 0x514
            u16 mHolyAbsorpHealVal;  // offset: 0x518
            u8 mCustom1[2];  // offset: 0x51a
            u8 mCustom2[2];  // offset: 0x51c
            u8 mCustom3[2];  // offset: 0x51e
            u8 mCustom4[2];  // offset: 0x520
            u8 mCustom1Lv[2];  // offset: 0x522
            u8 mCustom2Lv[2];  // offset: 0x524
            u8 mCustom3Lv[2];  // offset: 0x526
            u8 mCustom4Lv[2];  // offset: 0x528
            u8 mShlKillSync;  // offset: 0x52a
            u8 mCustomSkillGroup;  // offset: 0x52b
            u32 mSoulAbsorpAtkUID;  // offset: 0x52c
            u16 mSoulAbsorpHealVal;  // offset: 0x530
            u32 mShlRequestShlOwnerUID;  // offset: 0x534
            u32 mShlRequestTargetUID;  // offset: 0x538
            u32 mShlRequestShotSys;  // offset: 0x53c
            u8 mShlRequestShotGroup;  // offset: 0x540
            u8 mShlRequestShotIndex;  // offset: 0x541
            u8 mShlRequestLockOnIndex;  // offset: 0x542
        };
    }  // namespace CtrlAction
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace CtrlAction {
        struct stShlShot
        {
        public:
            stShlShot();
        public:
            u8 mIndex;  // offset: 0x0
            u8 mShlGroup;  // offset: 0x1
            u8 mShlIndex;  // offset: 0x2
            u8 mShlLockOnId;  // offset: 0x3
            u32 mShlStatus;  // offset: 0x4
            u32 mUid;  // offset: 0x8
            u32 mId;  // offset: 0xc
            nNetMsgData::stNetPos mPos;  // offset: 0x10
            nNetMsgData::stNetPos mTargetPos;  // offset: 0x28
            nNetMsgData::stVector3 mDir;  // offset: 0x40
        };
    }  // namespace CtrlAction
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace CtrlBase {
        struct stMsgCtrlBaseData
        {
        public:
            u32 mUniqueId;  // offset: 0x0
        };
    }  // namespace CtrlBase
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameBase {
        struct stMsgGameBaseData
        {
        public:
            s32 dummy;  // offset: 0x0
        };
    }  // namespace GameBase
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameEasy {
        struct stMsgGameEasyData
        {
        public:
            u8 mType;  // offset: 0x0
            u32 mPRTNum;  // offset: 0x4
            nNetMsgData::GameEasy::stPRTData* mpPRTData;  // offset: 0x8
            u32 mPRTUniqueId;  // offset: 0x10
            bool mIsFinalAnswer;  // offset: 0x14
            bool mIsCancel;  // offset: 0x15
            bool mIsAdvance;  // offset: 0x16
            bool mIsReady;  // offset: 0x17
            bool mIsReadyOK;  // offset: 0x18
            u32 mAreaReleaseIdNum;  // offset: 0x1c
            u32* mpAreaReleaseId;  // offset: 0x20
            u32 mReadyBit;  // offset: 0x28
            u32 mCancelBit;  // offset: 0x2c
            u32 mFinishBit;  // offset: 0x30
            u32 mEventMsgType;  // offset: 0x34
            u32 mEventQstNo;  // offset: 0x38
            u32 mEventMsgGrpNo;  // offset: 0x3c
        };
    }  // namespace GameEasy
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameEasy {
        struct stPRTData
        {
        public:
            stPRTData();
        public:
            u16 mStageNo;  // offset: 0x0
            u16 mQuestNo;  // offset: 0x2
            u8 mBlockNo;  // offset: 0x4
            u8 mProcessNo;  // offset: 0x5
            u32 mSetMember;  // offset: 0x8
            nNetMsgData::stVector3 mPos;  // offset: 0xc
            f32 mScale;  // offset: 0x18
        };
    }  // namespace GameEasy
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameNormal {
        struct stEmDieData
        {
        public:
            stEmDieData();
        public:
            u16 mArea;  // offset: 0x0
            u16 mGroup;  // offset: 0x2
            u16 mSetNo;  // offset: 0x4
            u16 mCount;  // offset: 0x6
            u16 mEmId;  // offset: 0x8
        };
    }  // namespace GameNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameNormal {
        struct stFreeMarker
        {
        public:
            stFreeMarker();
        public:
            f32 mPosXFreeMarker;  // offset: 0x0
            f32 mPosYFreeMarker;  // offset: 0x4
            f32 mPosZFreeMarker;  // offset: 0x8
            s32 mStageNoFreeMarker;  // offset: 0xc
            s32 mGroupNoFreeMarker;  // offset: 0x10
            u8 mUpdateIndex;  // offset: 0x14
        };
    }  // namespace GameNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameNormal {
        struct stMsgGameNormalData
        {
        public:
            s32 mStageNo;  // offset: 0x0
            s32 mStartPosNo;  // offset: 0x4
            u8 mReviveStock;  // offset: 0x8
            s32 mFlagNum;  // offset: 0xc
            nNetMsgData::GameNormal::stFlagData* mpFlagData;  // offset: 0x10
            u32 mPawnMsgNum;  // offset: 0x18
            nNetMsgData::GameNormal::stPawnMsg* mpPawnMsg;  // offset: 0x20
            u32 mEmDieNum;  // offset: 0x28
            nNetMsgData::GameNormal::stEmDieData* mpEmDieData;  // offset: 0x30
            u32 mDoorNum;  // offset: 0x38
            nNetMsgData::GameNormal::stDoorData* mpDoorData;  // offset: 0x40
            u32 mFreeMarkerNum;  // offset: 0x48
            nNetMsgData::GameNormal::stFreeMarker* mpFreeMarker;  // offset: 0x50
            u32 mPawnOrderMemberIndex;  // offset: 0x58
            u32 mPawnOrderNo;  // offset: 0x5c
        };
    }  // namespace GameNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace GameNormal {
        struct stPawnMsg
        {
        public:
            stPawnMsg();
        public:
            u32 mMemberIndex;  // offset: 0x0
            u32 mMsgNo;  // offset: 0x4
        };
    }  // namespace GameNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace SetBase {
        struct stMsgSetBaseData
        {
        public:
            s32 dummy;  // offset: 0x0
        };
    }  // namespace SetBase
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace SetNormal {
        struct stCreateContext
        {
        public:
            u32 mId;  // offset: 0x0
            u32 mUniqueId;  // offset: 0x4
            s32 mStageNo;  // offset: 0x8
            s32 mEncountArea;  // offset: 0xc
            bool mAdditionalData;  // offset: 0x10
            s32 mMasterIndex;  // offset: 0x14
            nNetMsgData::stNetPos mPos;  // offset: 0x18
            f32 mMoveSpeed;  // offset: 0x30
            f32 mMoveAngle;  // offset: 0x34
            f32 mAngleY;  // offset: 0x38
            u32 mActNo;  // offset: 0x3c
            u8 mActReqPrio;  // offset: 0x40
            u16 mActAtkAdjustUniqueId;  // offset: 0x42
            u32 mActFreeWork;  // offset: 0x44
            HP_DATATYPE mHp[10];  // offset: 0x48
            u16 mUseRegionBit;  // offset: 0x98
            HP_DATATYPE mHpWhite;  // offset: 0xa0
            u16 mCommonWork;  // offset: 0xa8
            u16 mCustomWork;  // offset: 0xaa
            u32 mOcdActiveMsgNum;  // offset: 0xac
            nObjCondition::stOcdActiveInfo mOcdActiveMsgArray[75];  // offset: 0xb0
            nNetMsgData::stNetPos mCliffPos;  // offset: 0x1e0
            nNetMsgData::stVector3 mCliffNormal;  // offset: 0x1f8
            nNetMsgData::stNetPos mCliffStartPos;  // offset: 0x208
            nNetMsgData::stNetPos mCliffStartOldPos;  // offset: 0x220
            nNetMsgData::stNetPos mWallClimbPos;  // offset: 0x238
            nNetMsgData::stVector3 mWallClimbNormal;  // offset: 0x250
            nNetMsgData::stNetPos mWallClimbLandPos;  // offset: 0x260
            u32 mClimbEnemyUId;  // offset: 0x278
            s32 mJointNo;  // offset: 0x27c
            nNetMsgData::stVector3 mJointOffset;  // offset: 0x280
            u16 mNodeIndex;  // offset: 0x28c
            u16 mGeomIndex;  // offset: 0x28e
            u32 mTargetUid;  // offset: 0x290
            nNetMsgData::stNetPos mTargetPos;  // offset: 0x298
            u32 mStateLive;  // offset: 0x2b0
            s32 mEncountAreaBuff[3];  // offset: 0x2b4
            u32 mEnemyStatusGroupNoNum;  // offset: 0x2c0
            u32 mEnemyStatusGroupNo[16];  // offset: 0x2c4
            u32 mEnemyStatusSubGroupNo[16];  // offset: 0x304
            u64 mEnemyBitCtrlCollision;  // offset: 0x348
            u8 mEnemyCtrlRegionSelectNo;  // offset: 0x350
            u64 mEnemyBitCtrlParts;  // offset: 0x358
            u64 mEnemyBitCtrlWorkRate;  // offset: 0x360
            u64 mEnemyBitCtrlScale;  // offset: 0x368
            u64 mEnemyBitCtrlMontage;  // offset: 0x370
            u32 mEnemyBitCtrlSyncBit;  // offset: 0x378
            u64 mAttackParamUIDForDmVec;  // offset: 0x380
            f32 mEnchantRate;  // offset: 0x388
            f32 mAilmentDamage;  // offset: 0x38c
            f32 mShakeEndurance;  // offset: 0x390
            f32 mRageShrinkEndurance;  // offset: 0x394
            bool mEnemyWaitting;  // offset: 0x398
            bool mEnemyStartWait;  // offset: 0x399
            u16 mRegionCorePointID;  // offset: 0x39a
            u16 mActiveTimer;  // offset: 0x39c
            u8 mCatchType;  // offset: 0x39e
            u8 mCatchJointNo;  // offset: 0x39f
            u32 mCatchTargetUID;  // offset: 0x3a0
        };
    }  // namespace SetNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace SetNormal {
        struct stMasterChangeInfo
        {
        public:
            stMasterChangeInfo();
        public:
            u32 mUniqueId;  // offset: 0x0
            s32 mMasterIndex;  // offset: 0x4
        };
    }  // namespace SetNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace SetNormal {
        struct stMasterInfo
        {
        public:
            stMasterInfo();
        public:
            u32 mUniqueId;  // offset: 0x0
            s32 mMasterIndex;  // offset: 0x4
        };
    }  // namespace SetNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace SetNormal {
        struct stMsgSetNormalData
        {
        public:
            s32 mRequestNum;  // offset: 0x0
            nNetMsgData::SetNormal::stMasterRequestInfo* mpRequestInfo;  // offset: 0x8
            s32 mChangeNum;  // offset: 0x10
            nNetMsgData::SetNormal::stMasterChangeInfo* mpChangeInfo;  // offset: 0x18
            s32 mReleaseNum;  // offset: 0x20
            nNetMsgData::SetNormal::stMasterReleaseInfo* mpReleaseInfo;  // offset: 0x28
            s32 mInfoNum;  // offset: 0x30
            nNetMsgData::SetNormal::stMasterInfo* mpInfo;  // offset: 0x38
            bool mTerminateFlag;  // offset: 0x40
            u32 mThrowUniqueId;  // offset: 0x44
            s32 mThrowIndex;  // offset: 0x48
            s32 mRequestCreateContextInfoNum;  // offset: 0x4c
            nNetMsgData::SetNormal::stCreateContext* mpRequestCreateContextInfo;  // offset: 0x50
            nNetMsgData::SetNormal::stCreateContext mCreateContextInfo;  // offset: 0x58
        };
    }  // namespace SetNormal
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace ToolBase {
        struct stMsgToolBaseData
        {
        public:
            s32 dummy;  // offset: 0x0
        };
    }  // namespace ToolBase
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace ToolEasy {
        struct stMsgToolEasyData
        {
        public:
            u8 mDipData[448];  // offset: 0x0
            u32 mDpsHandle;  // offset: 0x1c0
            u32 mProfileTargetID;  // offset: 0x1c4
            u32 mProfileAttckerID[8];  // offset: 0x1c8
            u32 mProfileTargetUID;  // offset: 0x1e8
            u32 mProfileAttackerUID;  // offset: 0x1ec
            u8 mProfileUnitState;  // offset: 0x1f0
            u8 mProfileRegionNo_HP;  // offset: 0x1f1
            u8 mProfileRegionNo_SH;  // offset: 0x1f2
            HP_DATATYPE mProfileDamage;  // offset: 0x1f8
            f32 mProfileShrink;  // offset: 0x200
            f32 mProfileBlow;  // offset: 0x204
            f32 mProfileShake;  // offset: 0x208
            f32 mProfileDown;  // offset: 0x20c
            bool mProfileIsShrink;  // offset: 0x210
            bool mProfileIsBlow;  // offset: 0x211
            bool mProfileIsShake;  // offset: 0x212
            bool mProfileIsDown;  // offset: 0x213
            bool mProfileIsToMain;  // offset: 0x214
        };
    }  // namespace ToolEasy
}  // namespace nNetMsgData

namespace nNetMsgData {
    namespace ToolNormal {
        struct stMsgToolNormalData
        {
        public:
            s32 dummy;  // offset: 0x0
        };
    }  // namespace ToolNormal
}  // namespace nNetMsgData

inline nNetMsgData::CtrlAction::stBowActInfo::stBowActInfo() {
}

inline nNetMsgData::CtrlAction::stCatchInfo::stCatchInfo() {
}

inline nNetMsgData::GameEasy::stPRTData::stPRTData() {
}

inline nNetMsgData::GameNormal::stEmDieData::stEmDieData() {
}

inline nNetMsgData::GameNormal::stFreeMarker::stFreeMarker() {
}

inline nNetMsgData::GameNormal::stPawnMsg::stPawnMsg() {
}

inline nNetMsgData::SetNormal::stMasterChangeInfo::stMasterChangeInfo() {
}

inline nNetMsgData::SetNormal::stMasterInfo::stMasterInfo() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtMemory.h"
#include "cNetMsgBase.h"

template <typename T>
void nNetMsgData::pop(T& val, nNetMsg::cDecoder& dec) {
    dec >> val;
}

inline void* nNetMsgData::memAlloc(u32 size, u32 align) {
    return MtMemory::getAllocator(7)->memAlloc(size, align);
}

inline void nNetMsgData::memFree(void* pMem) {
    MtMemory::getAllocator(MtAllocator::TYPE_SHARED)->memFree(pMem);
}

inline void nNetMsgData::pop(void* buff, u32 size, nNetMsg::cDecoder& dec) {
    dec.read(buff, size);
}

inline nNetMsgData::CtrlAction::stShlShot::stShlShot() : mIndex(0), mShlGroup(0), mShlIndex(0), mShlLockOnId(0), mShlStatus(0), mUid(0), mId(0) {
    mPos.x = 0; mPos.y = 0; mPos.z = 0; mTargetPos.x = 0; mTargetPos.y = 0; mTargetPos.z = 0; mDir.x = 0; mDir.y = 0; mDir.z = 0;
}
