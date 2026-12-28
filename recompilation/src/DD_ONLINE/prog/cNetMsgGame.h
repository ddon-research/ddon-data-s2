#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cNetMsgBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
namespace nNetMsgData { namespace GameBase { struct stMsgGameBaseData; } }
namespace nNetMsgData { namespace GameEasy { struct stMsgGameEasyData; } }
namespace nNetMsgData { namespace GameNormal { struct stMsgGameNormalData; } }
class sGame;

// Declarations
namespace nNetMsg { class cNetMsgGameBase; }
namespace nNetMsg { class cNetMsgGameEasy; }
namespace nNetMsg { class cNetMsgGameNormal; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nNetMsg {
    class cNetMsgGameBase : public nNetMsg::cNetMsgBase
    {
        friend class nNetMsg::cNetMsgGameNormal;
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cNetMsgGameBase();
        virtual ~cNetMsgGameBase();
        virtual bool sendMessage(sGame& rfGame);  // vtable slot 9
        virtual bool receiveMessage(sGame& rfGame);  // vtable slot 10
    private:
        nNetMsgData::GameBase::stMsgGameBaseData* mpMsgGameBaseData;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgGameEasy : public nNetMsg::cNetMsgGameBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cNetMsgGameEasy();
        virtual ~cNetMsgGameEasy() {}
        virtual bool sendMessage(sGame& rfGame);  // vtable slot 9
        virtual bool receiveMessage(sGame& rfGame);  // vtable slot 10
    private:
        nNetMsgData::GameEasy::stMsgGameEasyData* mpMsgGameEasyData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

namespace nNetMsg {
    class cNetMsgGameNormal : public nNetMsg::cNetMsgGameBase
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cNetMsgGameNormal();
        virtual ~cNetMsgGameNormal() {}
        virtual bool sendMessage(sGame& rfGame);  // vtable slot 9
        virtual bool receiveMessage(sGame& rfGame);  // vtable slot 10
    private:
        bool sendMsgGameStage(sGame& rfGame);
        bool sendMsgGameReviveStock(sGame& rfGame);
        bool sendMsgGamePawnMessage(sGame& rGame);
        bool sendMsgGameFlag(sGame& rfGame);
        bool sendMsgGameSetEmDie(sGame& rfGame);
        bool sendMsgGameOpenDoor(sGame& rfGame);
        bool sendMsgGameFreeMarker(sGame& rfGame);
        bool sendMsgGameLostReturnReq(sGame& rfGame);
        bool sendMsgGamePawnOrder(sGame& rGame);
        bool receiveMsgGameStage(sGame& rfGame);
        bool receiveMsgGameReviveStock(sGame& rfGame);
        bool receiveMsgGamePawnMessage(sGame& rGame);
        bool receiveMsgGameFlag(sGame& rfGame);
        bool receiveMsgGameSetEmDie(sGame& rfGame);
        bool receiveMsgGameOpenDoor(sGame& rfGame);
        bool receiveMsgGameFreeMarker(sGame& rfGame);
        bool receiveMsgGameLostReturnReq(sGame& rfGame);
        bool receiveMsgGamePawnOrder(sGame& rGame);
    private:
        nNetMsgData::GameNormal::stMsgGameNormalData* mpMsgGameNormalData;  // offset: 0x70
    public:
        static MyDTI DTI;
    };
}  // namespace nNetMsg

inline void* nNetMsg::cNetMsgGameBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgGameBase::cNetMsgGameBase() {
}

inline void* nNetMsg::cNetMsgGameEasy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgGameEasy::cNetMsgGameEasy() {
}

inline void* nNetMsg::cNetMsgGameNormal::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nNetMsg::cNetMsgGameNormal::cNetMsgGameNormal() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cContextInterface.h"
#include "sAIPawnSys.h"
#include "sAIPawnTalkMgr.h"
#include "sContextManager.h"
#include "sSetManager.h"

inline bool nNetMsg::cNetMsgGameBase::sendMessage(sGame& rfGame) {
    return sendMessageCore();
}

inline nNetMsg::cNetMsgGameBase::~cNetMsgGameBase() {
    // unproven
}

inline bool nNetMsg::cNetMsgGameNormal::receiveMsgGameFlag(sGame& rfGame) {
    bool isHost = false;
    u32 num = mpMsgGameNormalData->mFlagNum;
    if (mpMsgGameNormalData->mpFlagData) {
        for (u32 i = 0; i < num; i++) {
            nLayout::cGameDataCache::setGameData(reinterpret_cast<u32*>(mpMsgGameNormalData->mpFlagData)[i], isHost);
        }
    }
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::receiveMsgGamePawnMessage(sGame& rGame) {
    u32 count = mpMsgGameNormalData->mPawnMsgNum;
    for (u32 i = 0; i < count; i++) {
        if (mpMsgGameNormalData->mpPawnMsg) {
            sAIPawnTalkMgr::getInstance()->receivePawnTalk(mpMsgGameNormalData->mpPawnMsg[i].mMemberIndex, mpMsgGameNormalData->mpPawnMsg[i].mMsgNo);
        }
    }
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::receiveMsgGamePawnOrder(sGame& rGame) {
    if (sAIPawnSys::getInstance()) {
        sAIPawnSys::getInstance()->receivePawnOrder(mpMsgGameNormalData->mPawnOrderMemberIndex, mpMsgGameNormalData->mPawnOrderNo);
    }
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::receiveMsgGameSetEmDie(sGame& rfGame) {
    u32 num = mpMsgGameNormalData->mEmDieNum;
    if (num && mpMsgGameNormalData->mpEmDieData) {
      for (u32 i = 0; i < num; i++) {
        u16 area = mpMsgGameNormalData->mpEmDieData[i].mArea;
        u16 group = mpMsgGameNormalData->mpEmDieData[i].mGroup;
        u16 setNo = mpMsgGameNormalData->mpEmDieData[i].mSetNo;
        u16 emId = mpMsgGameNormalData->mpEmDieData[i].mEmId;
        if (area <= 998 && group <= 511 && setNo <= 31 && emId <= 385) {
            sSetManager::getInstance()->notifyEmKilledRcv(nLayout::stLayoutID(area, group), setNo, emId);
        }
      }
    }
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::sendMsgGameFlag(sGame& rfGame) {
    u32 num = sSetManager::getInstance()->mGameDataCache.getNum();
    push(num);
    for (u32 i = 0; i < num; i++) {
        u32 flag = sSetManager::getInstance()->mGameDataCache.getU32Data(i);
        push(flag);
    }
    sSetManager::getInstance()->mGameDataCache.clear();
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::sendMsgGamePawnMessage(sGame& rGame) {
    if (sAIPawnTalkMgr::getInstance()) {
        push(sAIPawnTalkMgr::getInstance()->mReqNum);
        for (u32 i = 0; i < sAIPawnTalkMgr::getInstance()->mReqNum; i++) {
            push(sAIPawnTalkMgr::getInstance()->mReqPartyIndexStack[i]);
            push(sAIPawnTalkMgr::getInstance()->mReqMsgNoStack[i]);
        }
    }
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::sendMsgGamePawnOrder(sGame& rGame) {
    if (sAIPawnSys::getInstance()) {
        push(sAIPawnSys::getInstance()->mNetMsgPawnPartyIndex);
        push(sAIPawnSys::getInstance()->mNetMsgPawnOrder);
    }
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::sendMsgGameReviveStock(sGame& rfGame) {
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    u8 stock = cContextInterface::getReviveStock(pContext);
    push(stock);
    return true;
}

inline bool nNetMsg::cNetMsgGameNormal::sendMsgGameStage(sGame& rfGame) {
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    s32 stageNo = cContextInterface::getStageNo(pContext, nullptr);
    s32 startPosNo = cContextInterface::getStartPosNo(pContext);
    push(stageNo);
    push(startPosNo);
    cContextInterface::setSetWaitFlag(pContext, true);
    return true;
}

inline void* nNetMsg::cNetMsgGameEasy::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameEasy::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgGameEasy::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgGameEasy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameEasy::DTI)->memFree(p_addr);
}

inline void* nNetMsg::cNetMsgGameNormal::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameNormal::DTI)->memAlloc(sz, align, ::nNetMsg::cNetMsgGameNormal::DTI.::MtDTI::getID());
}

inline void nNetMsg::cNetMsgGameNormal::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetMsg::cNetMsgGameNormal::DTI)->memFree(p_addr);
}
