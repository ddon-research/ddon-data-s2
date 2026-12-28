#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cSystem.h"
#include "nStage.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cCamExParam;
class cContextInstHm;
class cEfcHandle;
class cEventParam;
class cFSMEvent;
class cFSMOrder;
class cFSMUnit;
class cQuestTask;
class cpTransparencyCtrl;
namespace nStage { struct stEventParam; }
class rCameraParamList;
class rEffectProvider;
class rEventParam;
class rSoundRequest;
class rSoundStreamRequest;
class rVibration;
class sQuestManagerExt;
class uControl;
class uCoord;
class uDDOModel;
class uGUIEventSkip;
class uGUISystemMsg;
class uHuman;
class uMovie;
class uScheduler;

// Declarations
class sEventManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class sEventManager : public cSystem
{
    friend class cFSMEvent;
    friend class cFSMOrder;
    friend class cFSMUnit;
    friend class cQuestTask;
    friend class cpTransparencyCtrl;
    friend class sQuestManagerExt;
public:
    enum SYNC_FLAG
    {
        SYNC_FLAG_READY = 0,
        SYNC_FLAG_CANCEL = 1,
        SYNC_FLAG_FINISH = 2,
    };
    enum
    {
        R0_IDLE = 0,
        R0_INIT = 1,
        R0_SYNC = 2,
        R0_PLAY = 3,
        R0_CANCEL = 4,
        R0_FINAL = 5,
        R0_INIT_FSM = 6,
        R0_PLAY_FSM = 7,
        R0_JUMP = 8,
        R0_WAIT_JUMP_STAGE = 9,
    };
    enum
    {
        RNOSKIP_EXEC = 0,
        RNOSKIP_DIALOG = 1,
        RNOSKIP_PMSKIP = 2,
        RNOSKIP_SKIP = 3,
    };
    enum
    {
        SDL_FSM_SUB_NUM = 3,
        EFC_FSM_NUM = 2,
        FSM_EFC_TYPE_COMMON = 0,
        FSM_EFC_TYPE_EVENT = 1,
        FSM_EFC_TYPE_OM = 2,
        FSM_EFC_TYPE_EVENT2 = 3,
    };
public:
    class MyDTI;
    struct EvtEPV;
    struct EvtEPVOM;
    class cNpcId;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct EvtEPV
    {
    public:
        u32 mEfcId;  // offset: 0x0
        cEfcHandle* mpEfcHandle;  // offset: 0x8
        uDDOModel* mpEfcParent;  // offset: 0x10
    };
public:
    struct EvtEPVOM
    {
    public:
        u32 mOmId;  // offset: 0x0
        rEffectProvider* mprEfcPvd;  // offset: 0x8
    };
public:
    class cNpcId : public MtObject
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
        cNpcId();
        virtual ~cNpcId() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        u32 mNpcId;  // offset: 0x8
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
    sEventManager();
    virtual ~sEventManager();
    virtual void move();  // vtable slot 7
    virtual void reset();  // vtable slot 6
    void clear();
    static sEventManager* getInstance();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void loadCmnResource();
    void releaseCmnResource();
    s32 getEventID(s32 stage, s32 no);
    void reqPlay(s32 no);
    void getEventStage(s32 eventID, s32& stage, s32& no);
    u32 getEventFrame();
    bool isPlaying();
    void setPause(bool f);
    void setFinal();
    void setCancel();
    bool movieSync();
    void updateMovieStream();
    bool loadResource();
    bool loadResourceFSM();
    f32 getFrame();
    bool reserveEvent(s32 stageNo, s32 evNo, s32 startStage, s32 startPosNo);
    void reserveEventExec();
    bool requestEvent(s32 stageNo, s32 evNo, s32 startStage, s32 startPosNo);
    bool requestEventJumpStage(s32 stageNo, s32 evNo, s32 jumpStartPosNo);
    bool finishEvent();
    bool isPlayingNow();
    bool isRequestEvent();
    bool isReserveEvent();
    void setEventPlay(bool f = false);
    bool isEventPlay();
    nStage::stEventParam& getReqEventParam();
    cEventParam* getExecEventParam();
    cEventParam* getEventParam(s32 event_id);
    void setSyncEvent(SYNC_FLAG type, u32 index, bool isSend);
    bool isSyncEvent(SYNC_FLAG type, u32 index);
    bool isSyncEventAll(SYNC_FLAG type);
    void clearSyncEvent(SYNC_FLAG type, u32 index, bool isSend);
    void setSyncReadyEvent();
    bool isSyncReadyEventAll();
    void setSyncFinishEvent();
    bool isSyncFinishEventAll();
    void clearSyncFinishEvent();
    bool isReadyBit(u32 index) const;
    bool isCancelBit(u32 index) const;
    bool isFinishBit(u32 index) const;
    void onReadyBit(u32 index);
    void onCancelBit(u32 index);
    void onFinishBit(u32 index);
    void offReadyBit(u32 index);
    void offCancelBit(u32 index);
    void offFinishBit(u32 index);
    void setTagIdHaveOM(uControl* pCtrl, const u32 npcId);
    void setContinuation(bool flag);
    bool isContinuation();
    void addFsmNpcId(u32 npcId);
    void clearFsmNpcList();
    const MtTypedArray<cNpcId>& getFsmNpcIdList() const;
    void updateCasting();
private:
    void move_r0_idle();
    void move_r0_init();
    void move_r0_sync();
    void move_r0_play();
    void move_r0_cancel();
    void move_r0_final();
    void move_r0_init_fsm();
    void move_r0_fsm();
    void move_r0_jump();
    void move_r0_wait_jump_stage();
    bool checkCancelButton();
    bool checkSkipButton();
public:
    rSoundStreamRequest* getFsmBgmStqr();
    void setEfcHandle(u32 id, cEfcHandle* pHandle, uDDOModel* pModel);
    s32 getEfcHandleIndex(u32 id);
    void resetEfcHandle(s32 index);
    cEfcHandle* getEfcHandle(s32 index);
    rEffectProvider* getEfcOm(u32 id);
    void resetEfcOm();
    void setEventSoundRequest(u32 eventId);
    void releaseEventSoundRequest();
    void callEventSe(u32 se, uCoord* pModel, s32 jointNo);
    void callEventSe(u32 se, MtVector3& pos);
    void reqEventVib(u32 vib);
    u32 getRnoSkip();
    void setAdjustTarget(uHuman* target);
    uHuman* getAdjustTarget();
    void onContentInterrupt();
    void clearContentInterrupt();
    bool isContentInterrupt();
    void callStartSubSdl(u32 sdl, bool isLoop);
    void killSubSdl(u32 sdl);
    rEffectProvider* getEfcPvdEx(u32 index);
    u32 getEfcPvdIndex(u32 type);
    void setEventEpvEx();
    void releaseEventEpvEx();
    void setEventCamera(u32 eventId);
    void releaseEventCamera();
    void requestEventCamera(u32 no, const uDDOModel* pObj);
    const cCamExParam* getEventCameraParam(u32 no) const;
    f32 getOMAQCScale(s32 EventId);
    void setOmAQCScaleForFSMEvent(s32 EventId);
    void resetOmAQCScaleForFSMEvent();
public:
    u32 mCastNum;  // offset: 0x14
    u32 mCastTbl[16];  // offset: 0x18
    const cContextInstHm* mpContext[8];  // offset: 0x58
private:
    union
    {
    public:
        u32 mRno;  // offset: 0x0
        struct
        {
        public:
            u32 mRno0 : 8;  // offset: 0x0
            u32 mRno1 : 8;  // offset: 0x0
            u32 mRno2 : 8;  // offset: 0x0
            u32 mRno3 : 8;  // offset: 0x0
        };  // offset: 0x0
    };  // offset: 0x98
public:
    bool mEventPlay;  // offset: 0x9c
    s32 mEndFrame;  // offset: 0xa0
    u32 mOldFrame;  // offset: 0xa4
    s32 mEventNo;  // offset: 0xa8
    uScheduler* mpScheduler;  // offset: 0xb0
    uScheduler* mpSchdlLight;  // offset: 0xb8
    uScheduler* mpSchdlFSM;  // offset: 0xc0
    uScheduler* mpSchdlFSMSub[3];  // offset: 0xc8
    rSoundStreamRequest* mpFsmBgmStqr;  // offset: 0xe0
    uMovie* mpuMovie;  // offset: 0xe8
    f32 mMovieRate;  // offset: 0xf0
    u32 mMovieTime;  // offset: 0xf4
    rEventParam* mprEventParam;  // offset: 0xf8
    cEventParam* mpParam;  // offset: 0x100
    cEventParam* mpOldParam;  // offset: 0x108
    s32 mReqEventNo;  // offset: 0x110
    nStage::stEventParam mReqEventParam;  // offset: 0x114
    s32 mLastPlayEventNo;  // offset: 0x120
    u32 mMovieState;  // offset: 0x124
    u32 mReadyBit;  // offset: 0x128
    u32 mCancelBit;  // offset: 0x12c
    u32 mFinishBit;  // offset: 0x130
    bool mIsSendBit;  // offset: 0x134
    bool mIsContinuation;  // offset: 0x135
    bool mIsContentsInterrupt;  // offset: 0x136
    f32 mMovieSyncTimer;  // offset: 0x138
    f32 mEventStreamReadyTimer;  // offset: 0x13c
    EvtEPV mEvtEPV[32];  // offset: 0x140
    EvtEPVOM mEvtEPVOM[16];  // offset: 0x440
    rEffectProvider* mprEfcPvdEx[2];  // offset: 0x540
    rSoundRequest* mprSndReq;  // offset: 0x550
    rVibration* mprVib;  // offset: 0x558
    uGUIEventSkip* mpGUIEventSkip;  // offset: 0x560
    uGUISystemMsg* mpGUIDialog;  // offset: 0x568
    uHuman* mpAdjustTarget;  // offset: 0x570
    rCameraParamList* mprCamPrm;  // offset: 0x578
    nStage::stEventParam mReserveEventParam;  // offset: 0x580
    MtTypedArray<cNpcId> mFsmNpcList;  // offset: 0x590
private:
    static sEventManager* mpInstance;
public:
    static MyDTI DTI;
    static const u32 CastMax = 16;
};

inline void* sEventManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sEventManager* sEventManager::getInstance() {
    return ::sEventManager::mpInstance;
}

inline void sEventManager::setEventPlay(bool f) {
    this->mEventPlay = false;
}

inline cEventParam* sEventManager::getExecEventParam() {
    return this->mpParam;
}

inline rSoundStreamRequest* sEventManager::getFsmBgmStqr() {
    return this->mpFsmBgmStqr;
}

inline u32 sEventManager::getRnoSkip() {
    return this->mRno2;
}

inline void sEventManager::setAdjustTarget(uHuman* target) {
    this->mpAdjustTarget = target;
}

inline uHuman* sEventManager::getAdjustTarget() {
    return this->mpAdjustTarget;
}

inline void sEventManager::onContentInterrupt() {
    this->mIsContentsInterrupt = true;
}

inline void sEventManager::clearContentInterrupt() {
    this->mIsContentsInterrupt = false;
}

inline void* sEventManager::cNpcId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sEventManager::cNpcId::cNpcId() {
    this->mNpcId = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "rEventParam.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uMovie.h"

inline void sEventManager::clearFsmNpcList() {
    mFsmNpcList.deleteAll(true);
}

inline rEffectProvider* sEventManager::getEfcPvdEx(u32 index) {
    return mprEfcPvdEx[index];
}

inline bool sEventManager::isCancelBit(u32 index) const {
    return (mCancelBit & (1U << index)) != 0;
}

inline bool sEventManager::isEventPlay() {
    return mEventPlay;
}

inline bool sEventManager::isFinishBit(u32 index) const {
    return (mFinishBit & (1U << index)) != 0;
}

inline bool sEventManager::isPlaying() {
    return mprEventParam != nullptr && mRno0 != 0;
}

inline bool sEventManager::isPlayingNow() {
    return mRno0 == R0_PLAY || mRno0 == R0_PLAY_FSM;
}

inline bool sEventManager::isReadyBit(u32 index) const {
    return (mReadyBit & (1U << index)) != 0;
}

inline bool sEventManager::isRequestEvent() {
    return mReqEventNo >= 0;
}

inline bool sEventManager::isReserveEvent() {
    return mReserveEventParam.mEventId >= 0;
}

inline bool sEventManager::isSyncEvent(sEventManager::SYNC_FLAG type, u32 index) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return true;
    }
    bool ret = true;
    switch (type) {
    case SYNC_FLAG_READY:
        ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->isNotifySync(mReadyBit, index);
        break;
    case SYNC_FLAG_CANCEL:
        ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->isNotifySync(mCancelBit, index);
        break;
    case SYNC_FLAG_FINISH:
        ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->isNotifySync(mFinishBit, index);
        break;
    default:
        return false;
    }
    return ret;
}

inline bool sEventManager::movieSync() {
    if (mpScheduler == nullptr || !mpScheduler->isEnable()) {
        mpScheduler = nullptr;
        return true;
    }
    s32 index = mpScheduler->getUnitIndex(uMovie::DTI, "Movie");
    if (index >= 0) {
        uMovie* pMovie = static_cast<uMovie*>(mpScheduler->getUnit(index));
        if (pMovie != nullptr) {
            if (!pMovie->isPlayable()) {
                return false;
            }
            mpuMovie = pMovie;
        }
    }
    return true;
}

inline void sEventManager::resetEfcOm() {
    for (s32 i = 0; i < 16; i++) {
        mEvtEPVOM[i].mOmId = 0;
        mEvtEPVOM[i].mprEfcPvd = nullptr;
    }
}

inline void sEventManager::setContinuation(bool flag) {
    mIsContinuation = flag;
}

inline void sEventManager::setSyncEvent(sEventManager::SYNC_FLAG type, u32 index, bool isSend) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return;
    }
    switch (type) {
    case SYNC_FLAG_READY:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mReadyBit, index);
        break;
    case SYNC_FLAG_CANCEL:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mCancelBit, index);
        break;
    case SYNC_FLAG_FINISH:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->setNotifySync(mFinishBit, index);
        break;
    }
    if (mpParam != nullptr && (mpParam->mFlag & cEventParam::FLAG_NO_PARTY) != 0) {
        return;
    }
    if (isSend && static_cast<u32>(sGame::getInstance()->getSelfMemberIndex()) == index) {
        mIsSendBit = true;
    }
}

inline void sEventManager::setSyncFinishEvent() {
    setSyncEvent(SYNC_FLAG_FINISH, sGame::getInstance()->getSelfMemberIndex(), true);
}

inline MtAllocator* sEventManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sEventManager::DTI);
}

inline void sEventManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sEventManager::DTI)->memFree(p_addr);
}

inline MtAllocator* sEventManager::cNpcId::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::sEventManager::cNpcId::DTI);
}
