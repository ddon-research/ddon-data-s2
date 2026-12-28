#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cpComponent.h"
#include "nDDOUtility.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cpActionManager;
class cpActionRequest;
class cpWaypoint;
class rEmoteGroup;
class rMyRoomActParam;
class rPartnerPawnTalk;
class rPartnerReactParam;
class rWeaponResTable;

// Declarations
class cpPartnerPawn;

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

class cpPartnerPawn : public cpComponent
{
public:
    enum
    {
        R0_INIT = 0,
        R0_MOVE = 1,
        R0_NPC_MOTION = 2,
        R0_WARP_IN = 3,
        R0_TALK = 4,
        R0_REWARD = 5,
        R0_REACTION = 6,
        R0_FREE_WILL = 7,
        R0_WAIT = 8,
        R0_WAIT_TUTORIAL = 9,
        R1_MOVE_INIT = 0,
        R1_MOVE_TURN_BEFORE_MOVE = 1,
        R1_MOVE_WAYPOINT = 2,
        R1_MOVE_MOVE = 3,
        R1_MOVE_REACTION_TURN = 4,
        R1_MOVE_REACTION = 5,
        R1_MOVE_WAIT = 6,
        R1_NPC_MOTION_INIT = 0,
        R1_NPC_MOTION_WAIT = 1,
        R1_WARP_IN_INIT = 0,
        R1_WARP_IN_EFFECT = 1,
        R1_WARP_IN_WAIT = 2,
        R1_TALK_INIT = 0,
        R1_TALK_CANCEL_WAIT = 1,
        R1_TALK_TURN = 2,
        R1_TALK_MOTION = 3,
        R1_TALK_WAIT = 4,
        R1_REWARD_INIT = 0,
        R1_REWARD_MOTION = 1,
        R1_REWARD_MOTION_WAIT = 2,
        R1_REWARD_WAIT = 3,
        R1_REWARD_TALK = 4,
        R1_REWARD_TALK_WAIT = 5,
        R1_REWARD_REACTION = 6,
        R1_REWARD_REACTION_WAIT = 7,
        R1_REACTION_INIT = 0,
        R1_REACTION_WAIT = 1,
        R1_REACTION_TURN = 2,
        R1_REACTION_MOTION = 3,
        R1_REACTION_WAIT_LEAVE = 4,
        R1_FREE_WILL_INIT = 0,
        R1_FREE_WILL_MOTION = 1,
        R1_WAIT_INIT = 0,
        R1_WAIT_WAIT = 1,
        R1_WAIT_MOVE = 2,
        R1_WAIT_TUTORIAL_INIT = 0,
        R1_WAIT_TUTORIAL_WAIT = 1,
        MOT_WAIT = 0,
        MOT_TALK = 1,
        MOT_CHANGE = 3,
        MOT_RECEIVE_TALK = 4,
        MOT_RECEIVE_EDIT = 5,
        MOT_GREETING = 6,
        MOT_RECEIVE_ABILITY = 7,
        MOT_BATH = 12,
        MOT_WARP_IN = 18,
        MOT_FOOTWORK = 19,
        FLAG_EMOTION = 4096,
        MASK_ACT_NO = 4095,
        EMO_GREETING = 0,
        EMO_GOODBYE = 3,
        EMO_WELCOME = 4,
        EMO_NOD = 5,
        EMO_HEADSHAKE = 6,
        EMO_AFFIRM = 7,
        EMO_DENY = 8,
        EMO_REJOICE = 9,
        EMO_ANGER = 10,
        EMO_CRY = 11,
        EMO_SHY = 13,
        EMO_SURPRISE = 14,
        EMO_DISAPPOINT = 15,
        EMO_THINK = 16,
        EMO_CHAGRIN = 17,
        EMO_PANIC = 18,
        EMO_SULK = 19,
        EMO_WAVE_HAND = 20,
        EMO_PRAISE = 22,
        EMO_CADGE = 27,
        EMO_KISS = 29,
        EMO_OVERLOOK = 31,
        EMO_YELL = 34,
        EMO_ROAR = 35,
        EMO_KACHIDOKI = 36,
        EMO_STRETCH = 37,
        EMO_SIT = 38,
        EMO_DANCE_00 = 39,
        EMO_DANCE_01 = 40,
        EMO_HIGH_TENSION = 41,
        EMO_COSTUME_BOAST1 = 42,
        EMO_COSTUME_BOAST2 = 43,
        EMO_SEDUCE1 = 44,
        EMO_SEDUCE2 = 45,
        EMO_PROUDLY1 = 46,
        EMO_PROUDLY2 = 47,
        EMO_FLATTER1 = 48,
        EMO_FLATTER2 = 49,
        EMO_UNIQUE = 50,
        EMO_ORIGINALITY1 = 51,
        EMO_EVIL_BULL = 52,
        EMO_BODY_BOAST1 = 53,
        EMO_BODY_BOAST2 = 54,
        EMO_DROP = 55,
        EMO_GREETING2 = 56,
        EMO_CONVERSE = 60,
        EMO_EXULT = 62,
        EMO_PRAY = 63,
        EMO_SNOOZE = 64,
        EMO_ORIGINALITY2 = 65,
        EMO_RANGER1 = 66,
        EMO_RANGER2 = 67,
        EMO_RANGER3 = 68,
        EMO_RANGER4 = 69,
        MES_COM_WAREHOUSE = 50,
        MES_COM_WAREHOUSE2 = 51,
        MES_COM_CHAIR = 52,
        MES_COM_CHAIR2 = 53,
        MES_COM_BED = 54,
        MES_COM_BED2 = 55,
        MES_COM_LAYOUT_FUNITURE = 56,
        MES_COM_LAYOUT_FUNITURE2 = 57,
        MES_COM_READ_BOOK = 60,
        MES_COM_GOTO_VERANDA = 61,
        MES_COM_COOKING = 62,
        MES_COM_CHANGE_EQUIP = 63,
        MES_COM_CHANGE_EQUIP2 = 64,
        MES_COM_TALK = 67,
        MES_COM_TALK2 = 68,
        MES_COM_TALK3 = 69,
        MES_COM_TALK4 = 70,
        MES_COM_TALK5 = 71,
        MES_COM_EVA_CRAFT = 72,
        MES_COM_EVA_COMBAT = 73,
        MES_COM_EVA_EQUIP = 74,
        MES_COM_GREETING_REWARD_ABILITY = 75,
        MES_COM_GREETING_REWARD_COMMUNITY = 76,
        MES_COM_GREETING_REWARD_EDIT = 77,
        MES_COM_GREETING_CRAFT_FURNITURE = 78,
        MES_COM_GREETING_WAIT_MYROOM = 79,
        MES_COM_GREETING_WAIT_MYROOM2 = 80,
        MES_COM_GREETING_WAIT_MYROOM3 = 81,
        MES_COM_GREETING_IN_PARTY = 82,
        MES_COM_GREETING_IN_PARTY2 = 83,
        VOICE_NOTHING = 0,
        VOICE_WAREHOUSE = 1,
        VOICE_CHAIR = 2,
        VOICE_BED = 3,
        VOICE_CHANGE_EQUIP = 4,
        VOICE_LAYOUT_FUNITURE = 5,
        VOICE_MY_ROOM_ACT = 6,
        CHG_ACT_NOTHING = 0,
        CHG_ACT_START = 1,
        CHG_ACT_MOTION = 2,
        CHG_ACT_FINISH = 3,
        PARTS_START = 0,
        PARTS_CLOTH = 100,
        PARTS_END = 251,
        PARTS_NUM = 252,
        EQUIP_BATHROBE = 0,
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
    cpPartnerPawn();
    virtual ~cpPartnerPawn();
    virtual void move();  // vtable slot 7
    void receiveReward();
    void receivePresent();
    void reqTalkVoice();
    void reqPawnVoice(u32 mes, bool isForce);
    u16 getGreetingMessage();
    u16 getTalkMessage();
private:
    void moveInit();
    void moveMove();
    void moveNpcMotion();
    void moveWarpIn();
    void moveTalk();
    void moveReward();
    void moveReaction();
    void moveFreeWill();
    void moveWait();
    void moveWaitTutorial();
    void setRno0(u32 r0);
    void setRno(u32 r0, u32 r1);
    bool lookPlayer(bool isForce);
    void selectAction();
    void selectActionSub(bool isFirst);
    void setNextMotion();
    void setMyRoomActParam(u32 act, bool isFirst);
    s16 getMyRoomActMessage(u16 act);
    bool isNotAvoidAction(u16 act);
    bool checkActionCancel(u16 act, f32 addDis);
    bool isSelectAction(u16 act, bool isFirst);
    bool checkReactionPl();
    bool checkReactionEmo();
    bool checkReaction();
    bool checkReactionStayAway();
    void checkTalk();
    void checkTouch();
    bool isMotionFinish();
    void stopWaypoint();
    s16 getPlLinkActNo();
    void reqRewardVoice();
    void reqGreetingVoice();
    void checkRequestVoice();
    void setMyRoomAction(u32 act);
    bool checkMotionCancel();
    void changeEquip(s32 index);
    void updateChangeEquip();
    void checkOmTouch();
    void setMotionSeVoice(bool flag);
    bool isClearTutorialQuest();
    MtVector3 getChangeEquipPos();
    f32 getChangeEquipAngleY();
    u32 getChangeEquipWaypoint();
private:
    rMyRoomActParam* mprMyRoomActParam;  // offset: 0x50
    rPartnerReactParam* mprPartnerReactParam;  // offset: 0x58
    rPartnerPawnTalk* mprPartnerPawnTalk;  // offset: 0x60
    rEmoteGroup* mprEmoteGroup;  // offset: 0x68
    cpWaypoint* mpWaypoint;  // offset: 0x70
    cpActionRequest* mpActionRequest;  // offset: 0x78
    cpActionManager* mpActionManager;  // offset: 0x80
    rWeaponResTable* mpWepResTable;  // offset: 0x88
    MtVector3 mTargetPos;  // offset: 0x90
    f32 mTargetDir;  // offset: 0xa0
    u32 mTargetWaypoint;  // offset: 0xa4
    u32 mRno0;  // offset: 0xa8
    u32 mRno1;  // offset: 0xac
    u16 mChgAct;  // offset: 0xb0
    u16 mNpcMotNo;  // offset: 0xb2
    u16 mStartIdx;  // offset: 0xb4
    u16 mHokan;  // offset: 0xb6
    u32 mRno0Bak;  // offset: 0xb8
    u32 mRno1Bak;  // offset: 0xbc
    bool mIsGreeting;  // offset: 0xc0
    u32 mNowAct;  // offset: 0xc4
    u32 mActNum;  // offset: 0xc8
    s32 mReactNo;  // offset: 0xcc
    u32 mPlActNoBak;  // offset: 0xd0
    bool mIsCheckOK;  // offset: 0xd4
    bool mIsCancelReq;  // offset: 0xd5
    bool mIsCancel;  // offset: 0xd6
    bool mIsFinishWaypoint;  // offset: 0xd7
    bool mIsActionCancel;  // offset: 0xd8
    bool mIsReceiveReward;  // offset: 0xd9
    bool mIsReceivePresent;  // offset: 0xda
    bool mIsVoiceEva;  // offset: 0xdb
    bool mIsCostume;  // offset: 0xdc
    bool mIsChange;  // offset: 0xdd
    bool mIsCallVoice;  // offset: 0xde
    bool mIsPlayEmotion;  // offset: 0xdf
    bool mIsStayAway;  // offset: 0xe0
    f32 mTimer;  // offset: 0xe4
    f32 mFreeWillTimer;  // offset: 0xe8
    u32 mRewardType;  // offset: 0xec
    u32 mRewardNo;  // offset: 0xf0
    bool mIsAvailableEdit;  // offset: 0xf4
    u32 mOldReqVoice;  // offset: 0xf8
    s16 mLinkActNo;  // offset: 0xfc
    nDDOUtility::cBitSet<252> mPartsDisp;  // offset: 0x100
public:
    static MyDTI DTI;
};

inline void* cpPartnerPawn::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtRandom.h"
#include "aStage.h"
#include "cHumanAction.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpInput.h"
#include "cpMotionSe.h"
#include "cpWaypoint.h"
#include "rMyRoomActParam.h"
#include "../../XFramework/sArea.h"
#include "sMyRoom.h"
#include "sQuestManagerExt.h"
#include "uNpc.h"
#include "uStageMyRoom.h"

inline void cpPartnerPawn::changeEquip(s32 index) {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
        if (pNpc != nullptr) {
            sMyRoom::getInstance()->setPawnWear(index);
            s32 wear = sMyRoom::getInstance()->getPawnWear();
            mIsCostume = wear >= 0;
            sNpcManager::getInstance()->reqChangeEquipMyRoom(pNpc, wear + 1);
        }
    }
}

inline s16 cpPartnerPawn::getMyRoomActMessage(u16 act) {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
        if (pNpc != nullptr && mprMyRoomActParam != nullptr) {
            u32 dataNum = mprMyRoomActParam->getDataNum();
            if (act < dataNum) {
                cMyRoomActParam* pParam = mprMyRoomActParam->getData(act);
                if (pParam != nullptr) {
                    return pParam->getMessage();
                }
            }
        }
    }
    return -1;
}

inline bool cpPartnerPawn::isClearTutorialQuest() {
    return sQuestManagerExt::getInstance()->isClearedTutorialQuest(nQuest::QUEST_ID(60200000));
}

inline bool cpPartnerPawn::isMotionFinish() {
    MtObject* pOwner = getOwner();
    if (pOwner == nullptr) {
        return false;
    }
    uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
    if (pNpc == nullptr) {
        return false;
    }
    if (pNpc->getActMgrPtr()->getActionNo() == 0) {
        return true;
    }
    if (pNpc->getMotionNo(0) == 2048) {
        return true;
    }
    return false;
}

inline void cpPartnerPawn::reqGreetingVoice() {
    uStageMyRoom* pStage = nullptr;
    if (sArea::getInstance()->getArea(2) != nullptr) {
        pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageMyRoom();
    }
    if (pStage == nullptr) {
        return;
    }
    u32 voiceNo;
    if (pStage->isCraftFurniture()) {
        voiceNo = MES_COM_GREETING_CRAFT_FURNITURE;
    } else if (pStage->isPawnInParty()) {
        voiceNo = MES_COM_GREETING_IN_PARTY + MtRandom::instance.randomU32() % 2;
    } else if (pStage->isWarpIn()) {
        voiceNo = MES_COM_GREETING_IN_PARTY2;
    } else {
        voiceNo = MES_COM_GREETING_WAIT_MYROOM + MtRandom::instance.randomU32() % 2;
    }
    reqPawnVoice(voiceNo, false);
}

inline void cpPartnerPawn::setMotionSeVoice(bool flag) {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
        if (pNpc != nullptr) {
            cpMotionSe* pMotionSe = static_cast<cpMotionSe*>(pNpc->getRootComponent()->find(cpMotionSe::DTI, true, true));
            if (pMotionSe != nullptr) {
                pMotionSe->setMotionSeCallFlag(1, flag);
            }
        }
    }
}

inline void cpPartnerPawn::setMyRoomActParam(u32 act, bool isFirst) {
    if (mprMyRoomActParam == nullptr) {
        return;
    }
    u32 dataNum = mprMyRoomActParam->getDataNum();
    if (act >= dataNum) {
        return;
    }
    cMyRoomActParam* pParam = mprMyRoomActParam->getData(act);
    if (pParam == nullptr) {
        return;
    }
    mTargetPos = pParam->mPos;
    mTargetWaypoint = pParam->mWaypoint;
    mTargetDir = pParam->mAngleY;
    mNpcMotNo = pParam->mNpcMotNo;
    mStartIdx = 0;
    mHokan = 0;
}

inline void cpPartnerPawn::setMyRoomAction(u32 act) {
    u32 no = act & 0xfff;
    if (act & 0x1000) {
        mpActionRequest->requestArgAction(nHuman::ACT_SET_NPC_MOT_MY_ROOM, no, 0, 0, 1, 0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        mpActionRequest->requestArgAction(nHuman::ACT_SET_NPC_MOT_MY_ROOM, no, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

inline void cpPartnerPawn::setNextMotion() {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
        if (pNpc != nullptr) {
            if (mpActionManager != nullptr) {
                if (mpActionManager->getActionNo() == nHuman::ACT_SET_NPC_MOT_MY_ROOM) {
                    cHumanActSetNpcMotMyRoom* pAction = static_cast<cHumanActSetNpcMotMyRoom*>(mpActionManager->getAction());
                    if (pAction != nullptr) {
                        pAction->setNextMotion();
                    }
                }
            }
        }
    }
}

inline void cpPartnerPawn::setRno(u32 r0, u32 r1) {
    mRno0Bak = r0;
    mRno1Bak = r1;
    mRno0 = r0;
    mRno1 = r1;
}

inline void cpPartnerPawn::setRno0(u32 r0) {
    setRno(r0, 0);
}

inline void cpPartnerPawn::stopWaypoint() {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        uNpc* pNpc = static_cast<uNpc*>(pOwner->cast(uNpc::DTI));
        if (pNpc != nullptr) {
            cpInput* pInput = pNpc->getInputPtr();
            if (pInput != nullptr) {
                pInput->mMoveInfo.type = 0;
                pInput->mMoveInfo.speed = 0.0f;
                if (mpWaypoint != nullptr) {
                    mpWaypoint->setActive(false);
                }
            }
        }
    }
}

inline MtAllocator* cpPartnerPawn::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpPartnerPawn::DTI);
}

inline void cpPartnerPawn::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpPartnerPawn::DTI)->memFree(p_addr);
}
