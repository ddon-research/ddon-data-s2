#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class uGUISystemMsg;

// Declarations
class cTalkStateAcceptReward;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateAcceptReward : public cTalkState
{
public:
    enum
    {
        R0_CHECK = 0,
        R0_ACCEPT = 1,
        R0_MESSAGE_SUCCESS = 2,
        R0_GET_RESULT = 3,
        R0_WAIT_RESULT = 4,
        R0_MESSAGE = 5,
        R0_EXIT = 6,
        R0_ERROR = 7,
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
protected:
    void routineCheck();
    void routineAccept();
    void routineMessageSuccess();
    void routineGetResult();
    void routineWaitResult();
    void routineMessage();
    void routineExit();
    void routineError();
private:
    bool createMessage();
    bool isAcceptAbility();
public:
    cTalkStateAcceptReward();
    virtual ~cTalkStateAcceptReward();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    uGUISystemMsg* mpGUISystemMsg;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cTalkStateAcceptReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "sGUIExt.h"
#include "sNetworkExt.h"
#include "sTalkManager.h"
#include "uGUISystemMsg.h"

inline bool cTalkStateAcceptReward::isAcceptAbility() {
    nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetCycleContentsRewardPacket();
    if (pPacket != nullptr) {
        s32 rewardNum = pPacket->CycleContentsRewardList().length();
        for (s32 i = 0; i < rewardNum; i++) {
            if (pPacket->CycleContentsRewardList().at(i)->m_RewardAbilityList.length() > 0) {
                return true;
            }
        }
    }
    return false;
}

inline void cTalkStateAcceptReward::routineCheck() {
    setRno0(R0_EXIT, 0);
}

inline void cTalkStateAcceptReward::routineError() {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
        setRno0(R0_EXIT, 0);
    }
}

inline void cTalkStateAcceptReward::routineExit() {
    talkEnd();
}

inline void cTalkStateAcceptReward::routineGetResult() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        if (createMessage()) {
            setRno0(R0_WAIT_RESULT, 0);
        } else {
            setRno0(R0_EXIT, 0);
        }
    }
}

inline void cTalkStateAcceptReward::routineMessage() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        setRno0(R0_EXIT, 0);
    }
}

inline void cTalkStateAcceptReward::routineMessageSuccess() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        if (isAcceptAbility()) {
            sTalkManager::getInstance()->requestMessageFromGroupType(48);
        }
        setRno0(R0_GET_RESULT, 0);
    }
}

inline void cTalkStateAcceptReward::routineWaitResult() {
    if (mpGUISystemMsg->getResult() == uGUIBase::RESULT_EXIT) {
        if (mpGUISystemMsg != nullptr) {
            mpGUISystemMsg->kill();
            mpGUISystemMsg = nullptr;
        }
        setRno0(R0_EXIT, 0);
    }
}

inline MtAllocator* cTalkStateAcceptReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateAcceptReward::DTI);
}

inline void cTalkStateAcceptReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateAcceptReward::DTI)->memFree(p_addr);
}
