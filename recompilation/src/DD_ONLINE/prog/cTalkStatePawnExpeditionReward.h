#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"
#include "sNetworkExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cTalkMsgData;
class uGUIPawnExpeditionResult;

// Declarations
class cTalkStatePawnExpeditionReward;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStatePawnExpeditionReward : public cTalkState
{
public:
    enum
    {
        R0_CREATE = 0,
        R0_CHECK = 1,
        R0_REQ_RESULT = 2,
        R0_WAIT_RESULT = 3,
        R0_TALK_RESULT = 4,
        R0_TALK_SPOT = 5,
        R0_DISP_SPOT = 6,
        R0_REQ_REWARD = 7,
        R0_WAIT_REWARD = 8,
        R0_TALK_REWARD = 9,
        R0_TALK_NOSPACE = 10,
        R0_END = 11,
        R0_ERROR = 12,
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
    virtual void updateUnitPtr();  // vtable slot 10
protected:
    void routineCreate();
    void routineCheck();
    void routineReqResult();
    void routineWaitResult();
    void routineTalkResult();
    void routineTalkSpot();
    void routineDispSpot();
    void routineReqReward();
    void routineWaitReward();
    void routineTalkReward();
    void routineTalkNoSpace();
    void routineEnd();
    void routineError();
private:
    void reqSallyResult();
    sNetworkExt::NET_STAT checkSallyResult();
    void reqSetReward();
    sNetworkExt::NET_STAT checkSetReward();
    bool isSetReawrd() const;
    bool isSpaceItemBag() const;
    bool hasHotSpot() const;
    bool isOldHotSpot() const;
    bool createWindowText(u32 groupType);
    bool isDispGUI() const;
    bool isSallySuccess();
    u32 getSalliedSpotId();
    MT_CTSTR getSalliedSpotName();
    MT_CTSTR getTargetEnemyName();
    u32 getTargetEnemyLevel();
    u32 getTargetEnemyNum();
    void showGoldenSalliedMsg();
    void showHotSpotItemMsg();
public:
    cTalkStatePawnExpeditionReward();
    virtual ~cTalkStatePawnExpeditionReward();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    cTalkMsgData* mpMsgData;  // offset: 0x10
    uGUIPawnExpeditionResult* mpGUIPawnExpeditionResult;  // offset: 0x18
public:
    static MyDTI DTI;
    static const u32 ITEM_BAG_SPACE = 6;
};

inline void* cTalkStatePawnExpeditionReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "../../XFramework/sNetwork.h"

inline MtAllocator* cTalkStatePawnExpeditionReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStatePawnExpeditionReward::DTI);
}

inline void cTalkStatePawnExpeditionReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStatePawnExpeditionReward::DTI)->memFree(p_addr);
}

inline void cTalkStatePawnExpeditionReward::routineReqResult() {
    static_cast<sNetworkExt*>(::sNetwork::mpInstance)->mpGameServer->::cNetGameServer::getPawnExpeditionGetSallyReward();
}
