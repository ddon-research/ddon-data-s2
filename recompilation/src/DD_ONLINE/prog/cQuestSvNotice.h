#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
namespace nUserSession { class CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE; }
namespace nUserSession { class CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE; }
namespace nUserSession { class CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE; }
namespace nUserSession { class CPacket_S2C_FORT_DEFENSE_NOTICE; }
namespace nUserSession { class CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE; }
namespace nUserSession { class CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE; }
namespace nUserSession { class CPacket_S2C_GET_SET_QUEST_LIST_NOTICE; }
namespace nUserSession { class CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE; }
namespace nUserSession { class CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE; }
namespace nUserSession { class CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE; }
namespace nUserSession { class CPacket_S2C_PARTY_CHANGE_LEADER_NTC; }
namespace nUserSession { class CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE; }
namespace nUserSession { class CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE; }
namespace nUserSession { class CPacket_S2C_PLAY_ADD_TIMER_NOTICE; }
namespace nUserSession { class CPacket_S2C_PLAY_END_NOTICE; }
namespace nUserSession { class CPacket_S2C_PLAY_RESTART_TIMER_NOTICE; }
namespace nUserSession { class CPacket_S2C_PLAY_START_TIMER_NOTICE; }
namespace nUserSession { class CPacket_S2C_PLAY_STOP_TIMER_NOTICE; }
namespace nUserSession { class CPacket_S2C_PLAY_TIMEUP_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_CANCEL_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_COMPLETE_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_ENABLE_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_ORDER_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_PHASE_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_PROGRESS_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE; }
namespace nUserSession { class CPacket_S2C_QUEST_TIMER_NOTICE; }
namespace nUserSession { class CPacket_S2C_RAID_BOSS_NOTICE; }
namespace nUserSession { class CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE; }
namespace nUserSession { class CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE; }
namespace nUserSession { class CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE; }
namespace nUserSession { class CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE; }

// Declarations
class cQuestSvNotCycle01Phase;
class cQuestSvNotCycle01SituationLevel;
class cQuestSvNotCycle04Phase;
class cQuestSvNotCycleContentsEnable;
class cQuestSvNotCycleContentsPlayEnd;
class cQuestSvNotDecideDeliveryItem;
class cQuestSvNotEndContentsPlayEnd;
class cQuestSvNotGetMainQuestList;
class cQuestSvNotGetSetQuestList;
class cQuestSvNotGetWorldMangeQuestLit;
class cQuestSvNotJoinLobbyQuestInfo;
class cQuestSvNotLeaderQuestProgress;
class cQuestSvNotPartyChangeLeader;
class cQuestSvNotPartyQuestComplete;
class cQuestSvNotPartyQuestProgress;
class cQuestSvNotPlayAddTimer;
class cQuestSvNotPlayStartTimer;
class cQuestSvNotPlayTimeup;
class cQuestSvNotQuestCancel;
class cQuestSvNotQuestComplete;
class cQuestSvNotQuestEnable;
class cQuestSvNotQuestOrder;
class cQuestSvNotQuestPhase;
class cQuestSvNotQuestProgress;
class cQuestSvNotQuestProgressWorkSave;
class cQuestSvNotQuestTimer;
class cQuestSvNotReleaseSetQuestArea;
class cQuestSvNotRestartTimer;
class cQuestSvNotSendLeaderQuestOrderConditionInfo;
class cQuestSvNotSendLeaderWaitOrderQuestList;
class cQuestSvNotSetQuestUnreleasedArea;
class cQuestSvNotStopTimer;
class cQuestSvNotice;
class cQuestSvNoticeCallback;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cQuestSvNotice : public MtObject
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
    virtual void* getNoticePacket() const = 0;  // vtable slot 6
    cQuestSvNotice();
    virtual ~cQuestSvNotice() {}
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 7
public:
    static MyDTI DTI;
};

class cQuestSvNoticeCallback : public MtObject
{
public:
    class MyDTI;
public:
    using PCallbackFunc = void(MtObject::*)(void*);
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
    const MtDTI& getNoticeClassDTI() const;
    cQuestSvNoticeCallback& setNoticeDTI(const MtDTI& noticeClassDti);
    cQuestSvNoticeCallback& setFromClass(MtObject* pFrom);
    cQuestSvNoticeCallback& setCallbackFunc(PCallbackFunc pCallbackFunc);
protected:
    bool hasFromClass() const;
    bool hasCallbackFunc() const;
public:
    virtual void executeCallbackFunc(void* pPacket);  // vtable slot 6
    cQuestSvNoticeCallback();
    virtual ~cQuestSvNoticeCallback();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    MtDTI mNoticeClassDti;  // offset: 0x8
    MtObject* mpFromClass;  // offset: 0x40
    PCallbackFunc mpCallbackFunc;  // offset: 0x48
public:
    static MyDTI DTI;
};

class cQuestSvNotCycle01Phase : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE* getPacket() const;
    cQuestSvNotCycle01Phase& setPacket(nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE* pPacket);
    cQuestSvNotCycle01Phase();
    virtual ~cQuestSvNotCycle01Phase();
public:
    nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotCycle01SituationLevel : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE* getPacket() const;
    cQuestSvNotCycle01SituationLevel& setPacket(nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE* pPacket);
    cQuestSvNotCycle01SituationLevel();
    virtual ~cQuestSvNotCycle01SituationLevel();
public:
    nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotCycle04Phase : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_RAID_BOSS_NOTICE* getPacket() const;
    cQuestSvNotCycle04Phase& setPacket(nUserSession::CPacket_S2C_RAID_BOSS_NOTICE* pPacket);
    cQuestSvNotCycle04Phase();
    virtual ~cQuestSvNotCycle04Phase();
public:
    nUserSession::CPacket_S2C_RAID_BOSS_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotCycleContentsEnable : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE* getPacket() const;
    cQuestSvNotCycleContentsEnable& setPacket(nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE* pPacket);
    cQuestSvNotCycleContentsEnable();
    virtual ~cQuestSvNotCycleContentsEnable();
public:
    nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotCycleContentsPlayEnd : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE* getPacket() const;
    cQuestSvNotCycleContentsPlayEnd& setPacket(nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE* pPacket);
    cQuestSvNotCycleContentsPlayEnd();
    virtual ~cQuestSvNotCycleContentsPlayEnd();
public:
    nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotDecideDeliveryItem : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE* getPacket() const;
    cQuestSvNotDecideDeliveryItem& setPacket(nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE* pPacket);
    cQuestSvNotDecideDeliveryItem();
    virtual ~cQuestSvNotDecideDeliveryItem();
public:
    nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotEndContentsPlayEnd : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PLAY_END_NOTICE* getPacket() const;
    cQuestSvNotEndContentsPlayEnd& setPacket(nUserSession::CPacket_S2C_PLAY_END_NOTICE* pPacket);
    cQuestSvNotEndContentsPlayEnd();
    virtual ~cQuestSvNotEndContentsPlayEnd();
public:
    nUserSession::CPacket_S2C_PLAY_END_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotGetMainQuestList : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE* getPacket() const;
    cQuestSvNotGetMainQuestList& setPacket(nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE* pPacket);
    cQuestSvNotGetMainQuestList();
    virtual ~cQuestSvNotGetMainQuestList();
public:
    nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotGetSetQuestList : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE* getPacket() const;
    cQuestSvNotGetSetQuestList& setPacket(nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE* pPacket);
    cQuestSvNotGetSetQuestList();
    virtual ~cQuestSvNotGetSetQuestList();
public:
    nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotGetWorldMangeQuestLit : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE* getPacket() const;
    cQuestSvNotGetWorldMangeQuestLit& setPacket(nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE* pPacket);
    cQuestSvNotGetWorldMangeQuestLit();
    virtual ~cQuestSvNotGetWorldMangeQuestLit();
public:
    nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotJoinLobbyQuestInfo : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE* getPacket() const;
    cQuestSvNotJoinLobbyQuestInfo& setPacket(nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE* pPacket);
    cQuestSvNotJoinLobbyQuestInfo();
    virtual ~cQuestSvNotJoinLobbyQuestInfo();
public:
    nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotLeaderQuestProgress : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE* getPacket() const;
    cQuestSvNotLeaderQuestProgress& setPacket(nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE* pPacket);
    cQuestSvNotLeaderQuestProgress();
    virtual ~cQuestSvNotLeaderQuestProgress();
public:
    nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotPartyChangeLeader : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC* getPacket() const;
    cQuestSvNotPartyChangeLeader& setPacket(nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC* pPacket);
    cQuestSvNotPartyChangeLeader();
    virtual ~cQuestSvNotPartyChangeLeader();
public:
    nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotPartyQuestComplete : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE* getPacket() const;
    cQuestSvNotPartyQuestComplete& setPacket(nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE* pPacket);
    cQuestSvNotPartyQuestComplete();
    virtual ~cQuestSvNotPartyQuestComplete();
public:
    nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotPartyQuestProgress : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE* getPacket() const;
    cQuestSvNotPartyQuestProgress& setPacket(nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE* pPacket);
    cQuestSvNotPartyQuestProgress();
    virtual ~cQuestSvNotPartyQuestProgress();
public:
    nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotPlayAddTimer : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE* getPacket() const;
    cQuestSvNotPlayAddTimer& setPacket(nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE* pPacket);
    cQuestSvNotPlayAddTimer();
    virtual ~cQuestSvNotPlayAddTimer();
public:
    nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotPlayStartTimer : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE* getPacket() const;
    cQuestSvNotPlayStartTimer& setPacket(nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE* pPacket);
    cQuestSvNotPlayStartTimer();
    virtual ~cQuestSvNotPlayStartTimer();
public:
    nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotPlayTimeup : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE* getPacket() const;
    cQuestSvNotPlayTimeup& setPacket(nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE* pPacket);
    cQuestSvNotPlayTimeup();
    virtual ~cQuestSvNotPlayTimeup();
public:
    nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestCancel : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE* getPacket() const;
    cQuestSvNotQuestCancel& setPacket(nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE* pPacket);
    cQuestSvNotQuestCancel();
    virtual ~cQuestSvNotQuestCancel();
public:
    nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestComplete : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE* getPacket() const;
    cQuestSvNotQuestComplete& setPacket(nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE* pPacket);
    cQuestSvNotQuestComplete();
    virtual ~cQuestSvNotQuestComplete();
public:
    nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestEnable : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE* getPacket() const;
    cQuestSvNotQuestEnable& setPacket(nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE* pPacket);
    cQuestSvNotQuestEnable();
    virtual ~cQuestSvNotQuestEnable();
public:
    nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestOrder : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE* getPacket() const;
    cQuestSvNotQuestOrder& setPacket(nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE* pPacket);
    cQuestSvNotQuestOrder();
    virtual ~cQuestSvNotQuestOrder();
public:
    nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestPhase : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE* getPacket() const;
    cQuestSvNotQuestPhase& setPacket(nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE* pPacket);
    cQuestSvNotQuestPhase();
    virtual ~cQuestSvNotQuestPhase();
public:
    nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestProgress : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE* getPacket() const;
    cQuestSvNotQuestProgress& setPacket(nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE* pPacket);
    cQuestSvNotQuestProgress();
    virtual ~cQuestSvNotQuestProgress();
public:
    nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestProgressWorkSave : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE* getPacket() const;
    cQuestSvNotQuestProgressWorkSave& setPacket(nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE* pPacket);
    cQuestSvNotQuestProgressWorkSave();
    virtual ~cQuestSvNotQuestProgressWorkSave();
public:
    nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotQuestTimer : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE* getPacket() const;
    cQuestSvNotQuestTimer& setPacket(nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE* pPacket);
    cQuestSvNotQuestTimer();
    virtual ~cQuestSvNotQuestTimer();
public:
    nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotReleaseSetQuestArea : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE* getPacket() const;
    cQuestSvNotReleaseSetQuestArea& setPacket(nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE* pPacket);
    cQuestSvNotReleaseSetQuestArea();
    virtual ~cQuestSvNotReleaseSetQuestArea();
public:
    nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotRestartTimer : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE* getPacket() const;
    cQuestSvNotRestartTimer& setPacket(nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE* pPacket);
    cQuestSvNotRestartTimer();
    virtual ~cQuestSvNotRestartTimer();
public:
    nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotSendLeaderQuestOrderConditionInfo : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE* getPacket() const;
    cQuestSvNotSendLeaderQuestOrderConditionInfo& setPacket(nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE* pPacket);
    cQuestSvNotSendLeaderQuestOrderConditionInfo();
    virtual ~cQuestSvNotSendLeaderQuestOrderConditionInfo();
public:
    nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotSendLeaderWaitOrderQuestList : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE* getPacket() const;
    cQuestSvNotSendLeaderWaitOrderQuestList& setPacket(nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE* pPacket);
    cQuestSvNotSendLeaderWaitOrderQuestList();
    virtual ~cQuestSvNotSendLeaderWaitOrderQuestList();
public:
    nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotSetQuestUnreleasedArea : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE* getPacket() const;
    cQuestSvNotSetQuestUnreleasedArea& setPacket(nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE* pPacket);
    cQuestSvNotSetQuestUnreleasedArea();
    virtual ~cQuestSvNotSetQuestUnreleasedArea();
public:
    nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

class cQuestSvNotStopTimer : public cQuestSvNotice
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
    virtual void* getNoticePacket() const;  // vtable slot 6
    nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE* getPacket() const;
    cQuestSvNotStopTimer& setPacket(nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE* pPacket);
    cQuestSvNotStopTimer();
    virtual ~cQuestSvNotStopTimer();
public:
    nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE* mpPacket;  // offset: 0x8
    static MyDTI DTI;
};

inline void* cQuestSvNotCycle01Phase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotCycle01Phase::cQuestSvNotCycle01Phase() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotCycle01SituationLevel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotCycle01SituationLevel::cQuestSvNotCycle01SituationLevel() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotCycle04Phase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotCycle04Phase::cQuestSvNotCycle04Phase() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotCycleContentsEnable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotCycleContentsEnable::cQuestSvNotCycleContentsEnable() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotCycleContentsPlayEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotCycleContentsPlayEnd::cQuestSvNotCycleContentsPlayEnd() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotDecideDeliveryItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotDecideDeliveryItem::cQuestSvNotDecideDeliveryItem() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotEndContentsPlayEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotEndContentsPlayEnd::cQuestSvNotEndContentsPlayEnd() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotGetMainQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotGetMainQuestList::cQuestSvNotGetMainQuestList() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotGetSetQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotGetSetQuestList::cQuestSvNotGetSetQuestList() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotGetWorldMangeQuestLit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotGetWorldMangeQuestLit::cQuestSvNotGetWorldMangeQuestLit() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotJoinLobbyQuestInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotJoinLobbyQuestInfo::cQuestSvNotJoinLobbyQuestInfo() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotLeaderQuestProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotLeaderQuestProgress::cQuestSvNotLeaderQuestProgress() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotPartyChangeLeader::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotPartyChangeLeader::cQuestSvNotPartyChangeLeader() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotPartyQuestComplete::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotPartyQuestComplete::cQuestSvNotPartyQuestComplete() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotPartyQuestProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotPartyQuestProgress::cQuestSvNotPartyQuestProgress() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotPlayAddTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotPlayAddTimer::cQuestSvNotPlayAddTimer() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotPlayStartTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotPlayStartTimer::cQuestSvNotPlayStartTimer() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotPlayTimeup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotPlayTimeup::cQuestSvNotPlayTimeup() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestCancel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestCancel::cQuestSvNotQuestCancel() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestComplete::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestComplete::cQuestSvNotQuestComplete() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestEnable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestEnable::cQuestSvNotQuestEnable() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestOrder::cQuestSvNotQuestOrder() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestPhase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestPhase::cQuestSvNotQuestPhase() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestProgress::cQuestSvNotQuestProgress() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestProgressWorkSave::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestProgressWorkSave::cQuestSvNotQuestProgressWorkSave() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotQuestTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotQuestTimer::cQuestSvNotQuestTimer() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotReleaseSetQuestArea::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotReleaseSetQuestArea::cQuestSvNotReleaseSetQuestArea() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotRestartTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotRestartTimer::cQuestSvNotRestartTimer() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotSendLeaderQuestOrderConditionInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotSendLeaderQuestOrderConditionInfo::cQuestSvNotSendLeaderQuestOrderConditionInfo() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotSendLeaderWaitOrderQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotSendLeaderWaitOrderQuestList::cQuestSvNotSendLeaderWaitOrderQuestList() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotSetQuestUnreleasedArea::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotSetQuestUnreleasedArea::cQuestSvNotSetQuestUnreleasedArea() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotStopTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotStopTimer::cQuestSvNotStopTimer() {
    this->mpPacket = nullptr;
}

inline void* cQuestSvNotice::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNotice::cQuestSvNotice() {
}

inline void* cQuestSvNoticeCallback::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestSvNoticeCallback::cQuestSvNoticeCallback() {
    this->mpCallbackFunc = static_cast<cQuestSvNoticeCallback::PCallbackFunc>(0);
    this->mpFromClass = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cQuestSvNotCycle01Phase& cQuestSvNotCycle01Phase::setPacket(nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotCycle01SituationLevel& cQuestSvNotCycle01SituationLevel::setPacket(nUserSession::CPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotCycle04Phase& cQuestSvNotCycle04Phase::setPacket(nUserSession::CPacket_S2C_RAID_BOSS_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotCycleContentsEnable& cQuestSvNotCycleContentsEnable::setPacket(nUserSession::CPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotCycleContentsPlayEnd& cQuestSvNotCycleContentsPlayEnd::setPacket(nUserSession::CPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotDecideDeliveryItem& cQuestSvNotDecideDeliveryItem::setPacket(nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotEndContentsPlayEnd& cQuestSvNotEndContentsPlayEnd::setPacket(nUserSession::CPacket_S2C_PLAY_END_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotGetMainQuestList& cQuestSvNotGetMainQuestList::setPacket(nUserSession::CPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotGetSetQuestList& cQuestSvNotGetSetQuestList::setPacket(nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotGetWorldMangeQuestLit& cQuestSvNotGetWorldMangeQuestLit::setPacket(nUserSession::CPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotJoinLobbyQuestInfo& cQuestSvNotJoinLobbyQuestInfo::setPacket(nUserSession::CPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotLeaderQuestProgress& cQuestSvNotLeaderQuestProgress::setPacket(nUserSession::CPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotPartyChangeLeader& cQuestSvNotPartyChangeLeader::setPacket(nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotPartyQuestComplete& cQuestSvNotPartyQuestComplete::setPacket(nUserSession::CPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotPartyQuestProgress& cQuestSvNotPartyQuestProgress::setPacket(nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotPlayAddTimer& cQuestSvNotPlayAddTimer::setPacket(nUserSession::CPacket_S2C_PLAY_ADD_TIMER_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotPlayStartTimer& cQuestSvNotPlayStartTimer::setPacket(nUserSession::CPacket_S2C_PLAY_START_TIMER_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotPlayTimeup& cQuestSvNotPlayTimeup::setPacket(nUserSession::CPacket_S2C_PLAY_TIMEUP_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestCancel& cQuestSvNotQuestCancel::setPacket(nUserSession::CPacket_S2C_QUEST_CANCEL_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestComplete& cQuestSvNotQuestComplete::setPacket(nUserSession::CPacket_S2C_QUEST_COMPLETE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestEnable& cQuestSvNotQuestEnable::setPacket(nUserSession::CPacket_S2C_QUEST_ENABLE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestOrder& cQuestSvNotQuestOrder::setPacket(nUserSession::CPacket_S2C_QUEST_ORDER_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestPhase& cQuestSvNotQuestPhase::setPacket(nUserSession::CPacket_S2C_QUEST_PHASE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestProgress& cQuestSvNotQuestProgress::setPacket(nUserSession::CPacket_S2C_QUEST_PROGRESS_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestProgressWorkSave& cQuestSvNotQuestProgressWorkSave::setPacket(nUserSession::CPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotQuestTimer& cQuestSvNotQuestTimer::setPacket(nUserSession::CPacket_S2C_QUEST_TIMER_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotReleaseSetQuestArea& cQuestSvNotReleaseSetQuestArea::setPacket(nUserSession::CPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotRestartTimer& cQuestSvNotRestartTimer::setPacket(nUserSession::CPacket_S2C_PLAY_RESTART_TIMER_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotSendLeaderQuestOrderConditionInfo& cQuestSvNotSendLeaderQuestOrderConditionInfo::setPacket(nUserSession::CPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotSendLeaderWaitOrderQuestList& cQuestSvNotSendLeaderWaitOrderQuestList::setPacket(nUserSession::CPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotSetQuestUnreleasedArea& cQuestSvNotSetQuestUnreleasedArea::setPacket(nUserSession::CPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline cQuestSvNotStopTimer& cQuestSvNotStopTimer::setPacket(nUserSession::CPacket_S2C_PLAY_STOP_TIMER_NOTICE* pPacket) {
    mpPacket = pPacket;
    return *this;
}

inline bool cQuestSvNoticeCallback::hasCallbackFunc() const {
    return mpCallbackFunc != nullptr;
}

inline bool cQuestSvNoticeCallback::hasFromClass() const {
    return mpFromClass != nullptr;
}

inline void* cQuestSvNotCycle01Phase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycle01Phase::DTI)->memAlloc(sz, align, ::cQuestSvNotCycle01Phase::DTI.::MtDTI::getID());
}

inline void cQuestSvNotCycle01Phase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycle01Phase::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotCycle01SituationLevel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycle01SituationLevel::DTI)->memAlloc(sz, align, ::cQuestSvNotCycle01SituationLevel::DTI.::MtDTI::getID());
}

inline void cQuestSvNotCycle01SituationLevel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycle01SituationLevel::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotCycle04Phase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycle04Phase::DTI)->memAlloc(sz, align, ::cQuestSvNotCycle04Phase::DTI.::MtDTI::getID());
}

inline void cQuestSvNotCycle04Phase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycle04Phase::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotCycleContentsEnable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycleContentsEnable::DTI)->memAlloc(sz, align, ::cQuestSvNotCycleContentsEnable::DTI.::MtDTI::getID());
}

inline void cQuestSvNotCycleContentsEnable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycleContentsEnable::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotCycleContentsPlayEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycleContentsPlayEnd::DTI)->memAlloc(sz, align, ::cQuestSvNotCycleContentsPlayEnd::DTI.::MtDTI::getID());
}

inline void cQuestSvNotCycleContentsPlayEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotCycleContentsPlayEnd::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotDecideDeliveryItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotDecideDeliveryItem::DTI)->memAlloc(sz, align, ::cQuestSvNotDecideDeliveryItem::DTI.::MtDTI::getID());
}

inline void cQuestSvNotDecideDeliveryItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotDecideDeliveryItem::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotEndContentsPlayEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotEndContentsPlayEnd::DTI)->memAlloc(sz, align, ::cQuestSvNotEndContentsPlayEnd::DTI.::MtDTI::getID());
}

inline void cQuestSvNotEndContentsPlayEnd::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotEndContentsPlayEnd::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotGetMainQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotGetMainQuestList::DTI)->memAlloc(sz, align, ::cQuestSvNotGetMainQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvNotGetMainQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotGetMainQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotGetSetQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotGetSetQuestList::DTI)->memAlloc(sz, align, ::cQuestSvNotGetSetQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvNotGetSetQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotGetSetQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotGetWorldMangeQuestLit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotGetWorldMangeQuestLit::DTI)->memAlloc(sz, align, ::cQuestSvNotGetWorldMangeQuestLit::DTI.::MtDTI::getID());
}

inline void cQuestSvNotGetWorldMangeQuestLit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotGetWorldMangeQuestLit::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotJoinLobbyQuestInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotJoinLobbyQuestInfo::DTI)->memAlloc(sz, align, ::cQuestSvNotJoinLobbyQuestInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvNotJoinLobbyQuestInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotJoinLobbyQuestInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotLeaderQuestProgress::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotLeaderQuestProgress::DTI)->memAlloc(sz, align, ::cQuestSvNotLeaderQuestProgress::DTI.::MtDTI::getID());
}

inline void cQuestSvNotLeaderQuestProgress::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotLeaderQuestProgress::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotPartyChangeLeader::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotPartyChangeLeader::DTI)->memAlloc(sz, align, ::cQuestSvNotPartyChangeLeader::DTI.::MtDTI::getID());
}

inline void cQuestSvNotPartyChangeLeader::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotPartyChangeLeader::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotPartyQuestComplete::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotPartyQuestComplete::DTI)->memAlloc(sz, align, ::cQuestSvNotPartyQuestComplete::DTI.::MtDTI::getID());
}

inline void cQuestSvNotPartyQuestComplete::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotPartyQuestComplete::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotPartyQuestProgress::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotPartyQuestProgress::DTI)->memAlloc(sz, align, ::cQuestSvNotPartyQuestProgress::DTI.::MtDTI::getID());
}

inline void cQuestSvNotPartyQuestProgress::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotPartyQuestProgress::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotPlayAddTimer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotPlayAddTimer::DTI)->memAlloc(sz, align, ::cQuestSvNotPlayAddTimer::DTI.::MtDTI::getID());
}

inline void cQuestSvNotPlayAddTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotPlayAddTimer::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotPlayStartTimer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotPlayStartTimer::DTI)->memAlloc(sz, align, ::cQuestSvNotPlayStartTimer::DTI.::MtDTI::getID());
}

inline void cQuestSvNotPlayStartTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotPlayStartTimer::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotPlayTimeup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotPlayTimeup::DTI)->memAlloc(sz, align, ::cQuestSvNotPlayTimeup::DTI.::MtDTI::getID());
}

inline void cQuestSvNotPlayTimeup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotPlayTimeup::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestCancel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestCancel::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestCancel::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestCancel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestCancel::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestComplete::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestComplete::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestComplete::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestComplete::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestComplete::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestEnable::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestEnable::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestEnable::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestEnable::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestEnable::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestOrder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestOrder::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestOrder::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestOrder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestOrder::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestPhase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestPhase::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestPhase::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestPhase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestPhase::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestProgress::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestProgress::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestProgress::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestProgress::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestProgress::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestProgressWorkSave::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestProgressWorkSave::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestProgressWorkSave::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestProgressWorkSave::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestProgressWorkSave::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotQuestTimer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestTimer::DTI)->memAlloc(sz, align, ::cQuestSvNotQuestTimer::DTI.::MtDTI::getID());
}

inline void cQuestSvNotQuestTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotQuestTimer::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotReleaseSetQuestArea::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotReleaseSetQuestArea::DTI)->memAlloc(sz, align, ::cQuestSvNotReleaseSetQuestArea::DTI.::MtDTI::getID());
}

inline void cQuestSvNotReleaseSetQuestArea::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotReleaseSetQuestArea::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotRestartTimer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotRestartTimer::DTI)->memAlloc(sz, align, ::cQuestSvNotRestartTimer::DTI.::MtDTI::getID());
}

inline void cQuestSvNotRestartTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotRestartTimer::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotSendLeaderQuestOrderConditionInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotSendLeaderQuestOrderConditionInfo::DTI)->memAlloc(sz, align, ::cQuestSvNotSendLeaderQuestOrderConditionInfo::DTI.::MtDTI::getID());
}

inline void cQuestSvNotSendLeaderQuestOrderConditionInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotSendLeaderQuestOrderConditionInfo::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotSendLeaderWaitOrderQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotSendLeaderWaitOrderQuestList::DTI)->memAlloc(sz, align, ::cQuestSvNotSendLeaderWaitOrderQuestList::DTI.::MtDTI::getID());
}

inline void cQuestSvNotSendLeaderWaitOrderQuestList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotSendLeaderWaitOrderQuestList::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotSetQuestUnreleasedArea::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotSetQuestUnreleasedArea::DTI)->memAlloc(sz, align, ::cQuestSvNotSetQuestUnreleasedArea::DTI.::MtDTI::getID());
}

inline void cQuestSvNotSetQuestUnreleasedArea::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotSetQuestUnreleasedArea::DTI)->memFree(p_addr);
}

inline void* cQuestSvNotStopTimer::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNotStopTimer::DTI)->memAlloc(sz, align, ::cQuestSvNotStopTimer::DTI.::MtDTI::getID());
}

inline void cQuestSvNotStopTimer::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNotStopTimer::DTI)->memFree(p_addr);
}

inline void* cQuestSvNoticeCallback::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestSvNoticeCallback::DTI)->memAlloc(sz, align, ::cQuestSvNoticeCallback::DTI.::MtDTI::getID());
}

inline void cQuestSvNoticeCallback::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestSvNoticeCallback::DTI)->memFree(p_addr);
}
