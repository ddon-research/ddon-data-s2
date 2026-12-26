#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtNetCore.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtObject.h"
#include "cSystem.h"
#include "nNetworkCallback.h"
#include "nNetworkQueue.h"
#include "nNetworkService.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtNetContext;
class MtNetCore;
struct MtNetError;
class MtNetFriendList;
struct MtNetSessionInfo;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class aTitle;
class cActiveQuestManager;
class cContextInterface;
class cMainQuestManager;
class cMenuApproveInvitedClan;
class cMenuBlackList;
class cMenuClanApplyList;
class cMenuClanInviteList;
class cMenuClanInvitedList;
class cMenuClanJoinReqList;
class cMenuClanScoutEntryList;
class cMenuEntryBoardItemList;
class cMenuInviteEntryBoardItem;
class cMenuLostPawnList;
class cMenuLostPawnRevive;
class cMenuMail;
class cMenuMyPawnList;
class cMenuPawnReqList;
class cMenuPawnSearch;
class cMenuReadyCheck;
class cMenuSearchFilter;
class cMenuServerList;
class cNetGameServer;
class cPRTManager;
class cQuestSvRequest;
class cQuestTask;
class cSeedGameSvConnection;
class cTalkStateBeautyParlor;
class cTalkStateClanBaseRelease;
class cTalkStateEndQuest;
class cTalkStateGrandMission;
class cTalkStateInn;
class cTalkStateJobMaster;
class cTalkStateOrbPlPowerUp;
class cTalkStateOrbPlPowerUp2;
class cTalkStatePartnerPawn;
class cTalkStatePawnExpeditionReward;
class cTalkStatePawnExpeditionSally;
class cTalkStateRecoverWeak;
class cTalkStateRevivalRecover;
class cTalkStateStampBonus;
class cpOmText;
namespace nNetwork { class BlockPool; }
namespace nNetwork { class Connect; }
namespace nNetwork { class Context; }
namespace nNetwork { class Session; }
namespace nNetwork { class SessionDatabase; }
namespace nNetwork { class SessionDriver; }
namespace nNetwork { class Storage; }
namespace nNetwork { class Transport; }
namespace nNetwork { class VoiceChat; }
namespace nNetwork { namespace nAchievement { class Object; } }
namespace nNetwork { namespace nRanking { class Object; } }
namespace nNetwork { namespace nSharedMemory2 { class Object; } }
namespace nSessionManager { class MyListener; }
namespace nSessionManager { class cNetSessionManager; }
class sAreaExt;
class sBazaarManager;
class sClanKyoten;
class sCraftManager;
class sGame;
class sItemManager;
class sNetworkExt;
class sNpcManager;
class sQuestManagerExt;
class sReward;
class sSetManager;
class uGUIAnnounce;
class uGUIAreaMaster;
class uGUIArisenCard;
class uGUIArisenCardPop;
class uGUIBoxGachaInfo;
class uGUIClanList;
class uGUIClanShop;
class uGUIClanStatus;
class uGUICraft;
class uGUIGPShop;
class uGUIItemAppraise;
class uGUINewspaper;
class uGUIPopBuffBonus;
class uGUIRankingBoard;
class uGUIRimWarp;
class uGUIShop;
class uGUIWarehouseSelect;

// Declarations
class sNetwork;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class sNetwork : public cSystem
{
    friend class aTitle;
    friend class cActiveQuestManager;
    friend class cContextInterface;
    friend class cMainQuestManager;
    friend class cMenuApproveInvitedClan;
    friend class cMenuBlackList;
    friend class cMenuClanApplyList;
    friend class cMenuClanInviteList;
    friend class cMenuClanInvitedList;
    friend class cMenuClanJoinReqList;
    friend class cMenuClanScoutEntryList;
    friend class cMenuEntryBoardItemList;
    friend class cMenuInviteEntryBoardItem;
    friend class cMenuLostPawnList;
    friend class cMenuLostPawnRevive;
    friend class cMenuMail;
    friend class cMenuMyPawnList;
    friend class cMenuPawnReqList;
    friend class cMenuPawnSearch;
    friend class cMenuReadyCheck;
    friend class cMenuSearchFilter;
    friend class cMenuServerList;
    friend class cNetGameServer;
    friend class cPRTManager;
    friend class cQuestSvRequest;
    friend class cQuestTask;
    friend class cSeedGameSvConnection;
    friend class cTalkStateBeautyParlor;
    friend class cTalkStateClanBaseRelease;
    friend class cTalkStateEndQuest;
    friend class cTalkStateGrandMission;
    friend class cTalkStateInn;
    friend class cTalkStateJobMaster;
    friend class cTalkStateOrbPlPowerUp;
    friend class cTalkStateOrbPlPowerUp2;
    friend class cTalkStatePartnerPawn;
    friend class cTalkStatePawnExpeditionReward;
    friend class cTalkStatePawnExpeditionSally;
    friend class cTalkStateRecoverWeak;
    friend class cTalkStateRevivalRecover;
    friend class cTalkStateStampBonus;
    friend class cpOmText;
    friend class nNetwork::Connect;
    friend class nNetwork::Context;
    friend class nNetwork::Session;
    friend class nNetwork::SessionDriver;
    friend class nNetwork::VoiceChat;
    friend class nNetwork::nRanking::Object;
    friend class nSessionManager::MyListener;
    friend class nSessionManager::cNetSessionManager;
    friend class sAreaExt;
    friend class sBazaarManager;
    friend class sClanKyoten;
    friend class sCraftManager;
    friend class sGame;
    friend class sItemManager;
    friend class sNetworkExt;
    friend class sNpcManager;
    friend class sQuestManagerExt;
    friend class sReward;
    friend class sSetManager;
    friend class uGUIAnnounce;
    friend class uGUIAreaMaster;
    friend class uGUIArisenCard;
    friend class uGUIArisenCardPop;
    friend class uGUIBoxGachaInfo;
    friend class uGUIClanList;
    friend class uGUIClanShop;
    friend class uGUIClanStatus;
    friend class uGUICraft;
    friend class uGUIGPShop;
    friend class uGUIItemAppraise;
    friend class uGUINewspaper;
    friend class uGUIPopBuffBonus;
    friend class uGUIRankingBoard;
    friend class uGUIRimWarp;
    friend class uGUIShop;
    friend class uGUIWarehouseSelect;
public:
    enum
    {
        SERVICE_STATE_NULL = 0,
        SERVICE_STATE_BOOTUP = 1,
        SERVICE_STATE_NONE = 2,
        SERVICE_STATE_USER = 3,
        SERVICE_STATE_AUTH = 4,
        SERVICE_STATE_SHUTDOWN = 5,
        SERVICE_STATE_ERROR = 6,
        SERVICE_STATE_FATAL = 7,
        SERVICE_STATE_NUM = 8,
    };
    enum
    {
        INVITE_NOT_ACCEPT = 0,
        INVITE_IN_PROGRESS = 1,
        INVITE_SUCCESS = 2,
        INVITE_FAILURE = 3,
    };
    enum
    {
        CALLBACK_MESSAGE = 0,
        CALLBACK_CORE = 1,
        CALLBACK_CONNECT = 2,
        CALLBACK_SESSION = 3,
        CALLBACK_VOICE = 4,
        CALLBACK_SHM_STAR = 5,
        CALLBACK_SHM_MESH = 6,
        CALLBACK_USER = 7,
    };
public:
    class MyDTI;
public:
    using RECEIVE_CALLBACK = void(MtObject::*)(s32, const void*, u32);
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
    sNetwork(MtNetCore::InitParam* param);
    virtual ~sNetwork();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void createMenu(MtPropertyList&) {}  // vtable slot 8
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    static sNetwork* getInstance();
    void dbgGetSummary(MtString& sum, u32 option) const;
    void dbgSetShowSummary(bool f);
    bool dbgGetShowSummary() const;
    void setUnresponsiveLimit(u32);
    u32 getUnresponsiveLimit() const;
    void setService(s32);
    s32 getService() const;
    void setServiceOption(s32);
    s32 getServiceOption() const;
    u32 getServiceUserIndex() const;
    s32 getServiceState() const;
    void getServiceError(MtNetError* err) const;
    bool isServiceStart() const;
    bool isMultiContext() const;
    s32 getServiceOption(u32 user_index, s32 service) const;
    s32 getServiceState(u32 user_index, s32 service) const;
    void getServiceError(u32 user_index, MtNetError* err, s32 service) const;
    bool isServiceStart(u32 user_index, s32 service) const;
    bool isFatal() const;
    void getFatal(MtNetError* err) const;
    void suspend();
    void resume();
    bool isReadyForSuspend();
    bool isSuspend() const;
    void procError(const MtNetError* err);
    void bootupContext(u32 user_index, s32 sign_in_level, s32 service, s32 option);
    void shutdownContext(u32 user_index, s32 service);
    void shutdownContextAll(s32 service);
    MtNetContext* getContext();
    const MtNetContext* getContext() const;
    MtNetFriendList* getFriendList();
    bool isFriendListChange() const;
    MtNetContext* getContext(u32 user_index, s32 service);
    const MtNetContext* getContext(u32 user_index, s32 service) const;
    MtNetFriendList* getFriendList(u32 user_index, s32 service);
    bool isFriendListChange(u32 user_index, s32 service) const;
    s32 getSignInLevel(u32 user_index, s32 service) const;
    bool isSignInChange(u32 user_index, s32 service) const;
    bool isContextBoot() const;
    void shutdownContext();
    bool isInviteAccept(u32) const;
    s32 getInviteState(u32 user_index) const;
    void getInviteError(u32 user_index, MtNetError& err) const;
    void getInviteSessionInfo(u32 user_index, MtNetSessionInfo& info) const;
    void clearInvitation(u32 user_index);
    nNetwork::BlockPool& getTransportPool();
    const nNetwork::BlockPool& getTransportPool() const;
    virtual void bootupSession();  // vtable slot 10
    virtual void shutdownSession();  // vtable slot 11
    nNetwork::Session* getSession();
    const nNetwork::Session* getSession() const;
    nNetwork::Transport* getTransport();
    const nNetwork::Transport* getTransport() const;
    const nNetwork::SessionDatabase* getSessionDatabase() const;
    bool isMuteListChange() const;
    void notifyMuteListChange();
    bool isSessionBoot() const;
    void setReceiveCallback(u32 callback_index, MtObject* pobj, RECEIVE_CALLBACK callback);
    void clearReceiveCallback(u32 callback_index);
    bool isMultiSession() const;
    void bootupSessionEx(u32 session_num, const MtDTI& dti);
    nNetwork::Session* getSession(u32 session_index);
    nNetwork::Session* getSessionEx(u32 user_index, const MtDTI& dti);
    const nNetwork::Session* getSessionEx(u32 user_index, const MtDTI& dti) const;
    nNetwork::Session* getSessionEx(u32 user_index, s32 service);
    const nNetwork::Session* getSessionEx(u32 user_index, s32 service) const;
    void bootupSession(u32);
    void bootupSession(const MtDTI&);
    virtual void bootupRanking();  // vtable slot 12
    virtual void shutdownRanking();  // vtable slot 13
    bool isRankingBoot() const;
    nNetwork::nRanking::Object* getRanking();
    virtual void bootupAchievement();  // vtable slot 14
    void shutdownAchievement();
    bool isAchievementBoot() const;
    nNetwork::nAchievement::Object* getAchievement();
    virtual void bootupStorage();  // vtable slot 15
    virtual void shutdownStorage();  // vtable slot 16
    bool isStorageBoot() const;
    nNetwork::Storage* getStorage();
    virtual void bootupVoiceChat();  // vtable slot 17
    virtual void shutdownVoiceChat();  // vtable slot 18
    nNetwork::VoiceChat* getVoiceChat();
    bool isVoiceChatBoot() const;
    virtual void bootupSharedMemory(s32 type);  // vtable slot 19
    virtual void shutdownSharedMemory(s32 type);  // vtable slot 20
    nNetwork::nSharedMemory2::Object* getSharedMemory(s32 type);
    bool isSharedMemory(s32 type) const;
protected:
    virtual void onServiceStateChange(u32 user_index, s32 state, const MtNetError* err);  // vtable slot 21
    virtual void handleErrorMessage(const MtNetError& err);  // vtable slot 22
private:
    s32 getLogLevel() const;
    void setLogLevel(s32 level);
    void forceSingleService(s32 service, s32 option);
    u32 getServiceIndex() const;
    s32 getServiceIndex(u32 user_index, s32 service) const;
    s32 getSessionIndex(u32 user_index, s32 service) const;
    s32 getSessionIndex(u32 user_index, const MtDTI& dti) const;
    void notifyServiceStateChange(u32 user_index, s32 state, const MtNetError* err);
private:
    MtNetError mFatal;  // offset: 0x14
    MtNetCore* mpCore;  // offset: 0x20
    nNetwork::Context mContext[4];  // offset: 0x28
    nNetwork::Session* mpSession[4];  // offset: 0xa08
    nNetwork::nRanking::Object* mpRanking;  // offset: 0xa28
    nNetwork::VoiceChat* mpVoiceChat;  // offset: 0xa30
    nNetwork::nSharedMemory2::Object* mpSharedMemory[2];  // offset: 0xa38
    nNetwork::nAchievement::Object* mpAchievement;  // offset: 0xa48
    nNetwork::Storage* mpStorage;  // offset: 0xa50
    nNetwork::BlockPool mTransportPool;  // offset: 0xa58
    nNetwork::Receiver<MtObject> mCallbackEntry[16];  // offset: 0xaa0
    u32 mUnresponsiveLimit;  // offset: 0xd20
    MtNetTime::Total mLogTimer;  // offset: 0xd28
    bool mMuteListChange;  // offset: 0xd30
    bool mSuspend;  // offset: 0xd31
public:
    static MyDTI DTI;
    static const u32 MAX_NUM_CONTEXT = 4;
    static const u32 MAX_NUM_SESSION = 4;
    static const u32 MAX_NUM_CALLBACK = 16;
    static const u32 TRANSPORT_BUFFER_SIZE = 256;
    static const u32 MASK_PARAM = 65535;
    static const u32 UNRELIABLE_MIN = 0;
    static const u32 UNRELIABLE_MAX = 15;
    static const u32 UNRELIABLE = 4;
    static const u32 RELIABLE = 16;
    static const u32 ROUTE = 32;
    static const u32 VOICE = 64;
    static const u32 RPC = 128;
    static const u32 TAG = 256;
    static const u32 OFS_PROTOCOL = 16;
    static const u32 PROTOCOL_INDEX_0 = 0;
    static const u32 PROTOCOL_INDEX_1 = 65536;
    static const u32 PROTOCOL_INDEX_2 = 131072;
    static const u32 PROTOCOL_INDEX_3 = 196608;
    static const u32 PROTOCOL_COMMON = 0;
    static const u32 PROTOCOL_SYSTEM = 196608;
    static const u32 PROTOCOL_COMMON_UNREL = 4;
    static const u32 PROTOCOL_COMMON_RELIABLE = 16;
    static const u32 SUMMARY_SYSTEM = 1;
    static const u32 SUMMARY_ERROR = 2;
    static const u32 SUMMARY_TRAFFIC = 4;
    static const u32 SUMMARY_VOICE_CHAT = 8;
    static const u32 SUMMARY_TAG_CHECKER = 16;
    static const u32 SUMMARY_DEFAULT = 5;
    static const u32 SUMMARY_ALL = 31;
private:
    static sNetwork* mpInstance;
};

inline void* sNetwork::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sNetwork* sNetwork::getInstance() {
    return ::sNetwork::mpInstance;
}

inline nNetwork::Session* sNetwork::getSession() {
    return this->mpSession[0];
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline nNetwork::Session* sNetwork::getSession(u32 session_index) {
    // unproven
    return mpSession[session_index];
}

inline bool sNetwork::isFatal() const {
    return mpCore == nullptr || mpCore->isFatal();
}

inline void* sNetwork::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sNetwork::DTI)->memAlloc(sz, align, ::sNetwork::DTI.::MtDTI::mID);
}

inline void sNetwork::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sNetwork::DTI)->memFree(p_addr);
}
