#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cSystem.h"
#include "nQuest.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class cQuestTask;
class cTalkMsgData;
class cTalkState;
class cTalkStateAchievement;
class cTalkStateAppraise;
class cTalkStateAreaMaster;
class cTalkStateBeautyParlor;
class cTalkStateClanBaseManage;
class cTalkStateCreateMyPawn;
class cTalkStateGreeting;
class cTalkStateHistory;
class cTalkStateJobMaster;
class cTalkStateNewspaper;
class cTalkStateOrbPlPowerUp;
class cTalkStateOrbPlPowerUp2;
class cTalkStatePPShop;
class cTalkStatePartnerPawn;
class cTalkStatePartyMake;
class cTalkStatePawnExpeditionReward;
class cTalkStatePawnExpeditionSally;
class cTalkStatePawnQuest;
class cTalkStatePawnRevive;
class cTalkStateRevivalRecover;
class cTalkStateShop;
class cTalkStateSkillShop;
class cTalkStateStampBonus;
class cpOmHakuryuu;
class cpPartnerPawn;
class cpTalk;
class cpTalkPartnerPawn;
class cpTalkPawn;
namespace nCharacterData { struct stCharacterName; }
namespace nQuest { class QUEST_ID; }
namespace nQuest { class SCHEDULE_ID; }
namespace nTalk { class cSelectData; }
namespace nTalk { class cSelectMember; }
class rGUIMessage;
class sControlManager;
class uControl;
class uDDOModel;
class uGUIBase;
class uNpc;

// Declarations
class sTalkManager;

// Type aliases from DWARF
using u32 = unsigned int;
using ARC_TAGID = u32;
using CHAR_NAME = nCharacterData::stCharacterName;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
namespace nTalk { using SelectDataArray = MtTypedArray<nTalk::cSelectData>; }
namespace nTalk { using SelectMemberArray = MtTypedArray<nTalk::cSelectMember>; }
using s32 = int;
using size_t = _Sizet;
using u8 = unsigned char;

class sTalkManager : public cSystem
{
    friend class cQuestTask;
    friend class cTalkStateAchievement;
    friend class cTalkStateAppraise;
    friend class cTalkStateAreaMaster;
    friend class cTalkStateBeautyParlor;
    friend class cTalkStateClanBaseManage;
    friend class cTalkStateCreateMyPawn;
    friend class cTalkStateGreeting;
    friend class cTalkStateHistory;
    friend class cTalkStateJobMaster;
    friend class cTalkStateNewspaper;
    friend class cTalkStateOrbPlPowerUp;
    friend class cTalkStateOrbPlPowerUp2;
    friend class cTalkStatePPShop;
    friend class cTalkStatePartnerPawn;
    friend class cTalkStatePartyMake;
    friend class cTalkStatePawnExpeditionReward;
    friend class cTalkStatePawnExpeditionSally;
    friend class cTalkStatePawnQuest;
    friend class cTalkStatePawnRevive;
    friend class cTalkStateRevivalRecover;
    friend class cTalkStateShop;
    friend class cTalkStateSkillShop;
    friend class cTalkStateStampBonus;
    friend class cpOmHakuryuu;
    friend class cpPartnerPawn;
    friend class cpTalk;
    friend class cpTalkPartnerPawn;
    friend class cpTalkPawn;
    friend class sControlManager;
public:
    enum
    {
        R0_TALK_WAIT = 0,
        R0_TALK_START = 1,
        R0_TALK_NOW = 2,
        R0_TALK_END = 3,
        R0_TALK_EXIT = 4,
    };
    enum
    {
        TALK_TYPE_NPC = 0,
        TALK_TYPE_FSM_EVENT = 1,
    };
    enum
    {
        STATUS_WAIT = 0,
        STATUS_TALK_NOW = 1,
        STATUS_EXIT = 2,
    };
    enum
    {
        R0_FSM_TELL_WAIT = 0,
        R0_FSM_TELL_INIT = 1,
        R0_FSM_TELL_MOVE = 2,
        R0_FSM_TELL_END = 3,
    };
    enum
    {
        R0_EVENT_MSG_NO = 0,
        R0_CREATE_WINDOW = 1,
        R0_DISP_MSG = 2,
        R0_DISP_MSG_WAIT = 3,
        R0_DISP_END = 4,
    };
public:
    class MyDTI;
    class cTellQueueNode;
public:
    using TellQueue = MtTypedArray<sTalkManager::cTellQueueNode>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cTellQueueNode : public MtObject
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
        u32 getMsgType() const;
        nQuest::QUEST_ID getQuestId() const;
        u32 getGroupSerialNo() const;
        f32 getDispTime() const;
        f32 getWaitTime() const;
        cTellQueueNode();
        cTellQueueNode(u32 msgType, u32 questId, u32 groupSerialNo, f32 dispTime, f32 waitTime);
        virtual ~cTellQueueNode();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    protected:
        nQuest::QUEST_ID mQuestId;  // offset: 0x8
        u32 mMsgType;  // offset: 0x18
        u32 mGroupSerialNo;  // offset: 0x1c
        f32 mDispTime;  // offset: 0x20
        f32 mWaitTime;  // offset: 0x24
    public:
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
    void setNpcWindowText(cTalkMsgData& MsgData);
    MT_CTSTR getTalkItemName(u32 Type);
protected:
    void notifyTalkStart(uDDOModel* pUnit);
    void setTalkTarget(uDDOModel* pUnit);
    void updateDispPage();
    void resetDispPage();
public:
    uGUIBase* createGUISingleton(const MtDTI* pDTI);
    uGUIBase* setGUISingleton(uGUIBase* pGUI);
    void deleteGUISingleton();
    bool isMoveGUISingleton();
    bool isMoveGUISingleton(uGUIBase* pGUI);
    bool isEndGUISingleton();
    void notifyUpdatesQuestPurpose(nQuest::SCHEDULE_ID scheduleId);
    void notifyChangeLeader();
    uNpc* getNpcUnit() const;
    uControl* getNpcCtrl() const;
    s32 getNpcId() const;
    uDDOModel* getTalkTarget() const;
    cpTalk* getTalkComponent() const;
    u32 getNpcSex() const;
    u32 getStatus() const;
    bool isWait() const;
    bool isTalkNow() const;
    bool isTalkExited() const;
    bool isQuestTalkExited(nQuest::SCHEDULE_ID scheduleId) const;
    bool isFuncTalkNow(u32 funcId) const;
    u8 getRno() const;
    u8 getInnRno0() const;
    void setScheduleId(nQuest::SCHEDULE_ID scheduleId);
protected:
    void setRno(u8 r0);
public:
    void forceInterrupt();
    void killAllNpcMessage();
    void callFSMEventMsg(u32 MsgType, u32 QstNo, u32 GrpNo, f32 DispTime, f32 WaitTime, bool IsUseSerial, bool isHideMessage);
    void callQuestEventMsg(u32 msgType, u32 questId, u32 grSerialNo, f32 dispTime, f32 waitTime);
    void stopQuestEventMsg();
    bool isEndFSMEventMsg() const;
    bool isNormalTalk() const;
    void setSendEventMsg(bool flag);
    u32 getEventMsgType() const;
    nQuest::QUEST_ID getEventQstNo() const;
    u32 getEventMsgGrpNo() const;
    void requestPawnTalk(uDDOModel* pUnit);
    bool isPawnTalk(uDDOModel* pUnit);
    nQuest::QUEST_ID getTargetQuestId();
    bool isChangeClanManager();
    void setChangeClanManager(bool IsChange);
protected:
    void moveFSMEventMsg();
    void moveFSMEventMsg_CreateWindow();
    void moveFSMEventMsg_DispMsg();
    void moveFSMEventMsg_DispMsgWait();
    void moveFSMEventMsg_DispEnd();
    void moveQuestEventMsg();
    void moveNormalMsg();
    bool isNormalMsgInterrupt();
    void moveTalkSTart();
    void moveTalkNow();
    void moveTalkEnd();
    void moveTalkExit();
    void requestVoice(cTalkMsgData& MsgData);
public:
    void requestMessageFromGroupSerial(u32 group_serial);
    void requestMessageFromGroupType(u32 group_type);
    void stopVoice();
    void loadCommonResource();
    void releaseCommonResource();
    void releaseTalkState();
private:
    void updateUnitPtr();
public:
    bool isEndTellMsg() const;
    void moveTellMsg();
    void moveTellMsg_Wait();
    void moveTellMsg_Init();
    void moveTellMsg_Move();
    void moveTellMsg_End();
    const nTalk::cSelectData* getSelectData(s32 index) const;
    const nTalk::cSelectMember* getSelectMember(s32 index) const;
    u32 getSelectMemberNum() const;
    MT_CTSTR getFuncName(MT_CTSTR indexName) const;
    void addSelectData(u32 type, u32 param0, u32 param1);
    void addSelectMember(u32 slot, CHAR_NAME name, u32 pawnId);
    void clearSelectData();
    void clearSelectMember();
    ARC_TAGID createPawnTalkArcTag(u32 type, u32 personality);
    static sTalkManager* getInstance();
    sTalkManager();
    virtual ~sTalkManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 7
    void finalGame();
protected:
    nTalk::SelectDataArray mSelectData;  // offset: 0x18
    nTalk::SelectMemberArray mSelectMember;  // offset: 0x38
    TellQueue mTellQueue;  // offset: 0x58
    cTalkState* mpTalkState;  // offset: 0x78
    uDDOModel* mpTalkTarget;  // offset: 0x80
    uGUIBase* mpGUISingletonMenu;  // offset: 0x88
    rGUIMessage* mpFuncSelectItemName;  // offset: 0x90
    rGUIMessage* mpTalkSelectItemName;  // offset: 0x98
    nQuest::QUEST_ID mEventQstNo;  // offset: 0xa0
    nQuest::SCHEDULE_ID mSelectQuestScheduleId;  // offset: 0xb0
    f32 mTellMsgTimer;  // offset: 0xc0
    u32 mTalkType;  // offset: 0xc4
    s32 mDispPageIdx;  // offset: 0xc8
    u32 mVoiceStreamHandle;  // offset: 0xcc
    f32 mCheckCylinderHeight;  // offset: 0xd0
    f32 mCheckCylinderRadius;  // offset: 0xd4
    u32 mEventMsgType;  // offset: 0xd8
    u32 mEventMsgGrpNo;  // offset: 0xdc
    f32 mEventMsgDispTime;  // offset: 0xe0
    f32 mEventMsgWaitTime;  // offset: 0xe4
    f32 mEventMsgTimer;  // offset: 0xe8
    u8 mRno0;  // offset: 0xec
    u8 mTellRno;  // offset: 0xed
    bool mEventUseSerial;  // offset: 0xee
    bool mIsHideMessage;  // offset: 0xef
    bool mIsEndEventMsg;  // offset: 0xf0
    bool mSendEventMsg;  // offset: 0xf1
    bool mIsChangeClanManager;  // offset: 0xf2
public:
    static MyDTI DTI;
private:
    static sTalkManager* mpInstance;
};

inline void* sTalkManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void sTalkManager::setTalkTarget(uDDOModel* pUnit) {
    this->mpTalkTarget = pUnit;
}

inline u8 sTalkManager::getRno() const {
    return this->mRno0;
}

inline u32 sTalkManager::getEventMsgType() const {
    return this->mEventMsgType;
}

inline u32 sTalkManager::getEventMsgGrpNo() const {
    return this->mEventMsgGrpNo;
}

inline bool sTalkManager::isChangeClanManager() {
    return this->mIsChangeClanManager;
}

inline void sTalkManager::moveFSMEventMsg_DispEnd() {
    this->mTalkType = 0;
    this->mRno0 = 0;
}

inline sTalkManager* sTalkManager::getInstance() {
    return ::sTalkManager::mpInstance;
}

inline void* sTalkManager::cTellQueueNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sTalkManager::cTellQueueNode::cTellQueueNode() {
    this->mDispTime = 0.0f;
    this->mWaitTime = 0.0f;
    this->mMsgType = 0;
    this->mGroupSerialNo = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "aStage.h"
#include "cTalkState.h"
#include "cTalkStateStartFlow.h"
#include "cpTalk.h"
#include "../../XFramework/sArea.h"
#include "sFlag.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "uPlayer.h"

inline nQuest::QUEST_ID sTalkManager::getEventQstNo() const {
    return mEventQstNo;
}

inline bool sTalkManager::isNormalMsgInterrupt() {
    if (!isTalkNow()) {
        return false;
    }
    if (mpTalkTarget == nullptr) {
        return true;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return false;
    }
    MtVector3 targetPos(mpTalkTarget->mPos);
    MtVector3 playerPos(pPl->mPos);
    f32 distance = targetPos.y - playerPos.y;
    f32 chkDist = mCheckCylinderHeight;
    if (distance * distance > chkDist * chkDist) {
        return true;
    }
    targetPos.y = 0.0f;
    playerPos.y = 0.0f;
    distance = (targetPos - playerPos).lengthSq();
    chkDist = mCheckCylinderRadius;
    if (getNpcId() == 1) {
        chkDist = 2000.0f;
    }
    if (distance > chkDist * chkDist) {
        return true;
    }
    return false;
}

inline void sTalkManager::moveTalkEnd() {
    setRno(R0_TALK_EXIT);
    cpTalk* pTalkCp = getTalkComponent();
    if (pTalkCp == nullptr) {
        return;
    }
    if (pTalkCp->isDisableCancel()) {
        return;
    }
    pTalkCp->setDefMot();
}

inline void sTalkManager::moveTalkNow() {
    if (mpTalkState == nullptr) {
        return;
    }
    mpTalkState->update();
    updateDispPage();
    cTalkState* pNextState = nTalk::getNextState(mpTalkState);
    if (pNextState == mpTalkState) {
        return;
    }
    mpTalkState->finalize();
    if (mpTalkState != nullptr) {
        delete mpTalkState;
        mpTalkState = nullptr;
    }
    mpTalkState = pNextState;
    if (mpTalkState != nullptr) {
        mpTalkState->initialize();
    } else {
        setRno(R0_TALK_END);
    }
}

inline void sTalkManager::moveTalkSTart() {
    aStage* pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2));
    if (pStage->isLobby() || pStage->isSafeArea()) {
        sFlag::getInstance()->setFlagOn_SystemFix(14);
    }
    mpTalkState = new (16) cTalkStateStartFlow;
    if (mpTalkState == nullptr) {
        setRno(R0_TALK_END);
        return;
    }
    mpTalkState->initialize();
    setRno(R0_TALK_NOW);
}

inline void sTalkManager::resetDispPage() {
    mDispPageIdx = -1;
}

inline void sTalkManager::setRno(u8 r0) {
    // unproven
    mRno0 = r0;
}

inline sTalkManager::cTellQueueNode::cTellQueueNode(u32 msgType, u32 questId, u32 groupSerialNo, f32 dispTime, f32 waitTime) : mQuestId(questId), mMsgType(msgType), mGroupSerialNo(groupSerialNo), mDispTime(dispTime), mWaitTime(waitTime) {
}

inline f32 sTalkManager::cTellQueueNode::getDispTime() const {
    return mDispTime;
}

inline u32 sTalkManager::cTellQueueNode::getGroupSerialNo() const {
    return mGroupSerialNo;
}

inline u32 sTalkManager::cTellQueueNode::getMsgType() const {
    return mMsgType;
}

inline nQuest::QUEST_ID sTalkManager::cTellQueueNode::getQuestId() const {
    return mQuestId;
}

inline f32 sTalkManager::cTellQueueNode::getWaitTime() const {
    return mWaitTime;
}

inline MtAllocator* sTalkManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sTalkManager::DTI);
}

inline void sTalkManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sTalkManager::DTI)->memFree(p_addr);
}

inline void* sTalkManager::cTellQueueNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sTalkManager::cTellQueueNode::DTI)->memAlloc(sz, align, ::sTalkManager::cTellQueueNode::DTI.::MtDTI::getID());
}

inline void sTalkManager::cTellQueueNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sTalkManager::cTellQueueNode::DTI)->memFree(p_addr);
}
