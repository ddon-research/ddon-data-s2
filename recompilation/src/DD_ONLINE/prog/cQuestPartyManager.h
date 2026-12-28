#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cQuestFunctionManagerBAse.h"
#include "nQuest.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
namespace nQuest { class QUEST_ID; }
namespace nQuest { class SCHEDULE_ID; }

// Declarations
class cQuestPartyManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cQuestPartyManager : public cQuestFunctionManagerBase
{
public:
    class MyDTI;
    class cLeaderScheduleInfo;
public:
    using LeaderScheduleInfoArray = MtTypedArray<cQuestPartyManager::cLeaderScheduleInfo>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cLeaderScheduleInfo : public nQuest::cScheduleInfo
    {
        friend class cQuestPartyManager;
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
        bool hasOrdered() const;
        void order();
        cLeaderScheduleInfo();
        cLeaderScheduleInfo(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    protected:
        bool mHasOrdered;  // offset: 0x28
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
    void move();
    void callbackEntryParty();
    void callbackLeaveParty();
protected:
    void requestGetLeaderQuestInfo();
    void setHelperState();
    void resetHelperState();
    void cancelWaitOrderQuest();
    void callbackGetPartyQuestProgressInfo(u32 errorCode);
    void callbackPartyQuestProgress(void* pPacket);
    void callbackPartyQuestComplete(void* pPacket);
    void callbackPartyChangeLeader(void* pPacket);
public:
    u32 getLeaderQuestNum() const;
    bool hasLeaderQuestInfo() const;
    bool leaderHasOrderedQuest(nQuest::QUEST_ID questId) const;
    bool leaderHasOrderedQuest(nQuest::SCHEDULE_ID scheduleId) const;
    void removeLeaderOrderedQuest(nQuest::SCHEDULE_ID scheduleId);
    void addLeaderOrderedQuest(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, bool hasOrdered);
    nQuest::QUEST_ID getQuestId(nQuest::SCHEDULE_ID scheduleId);
    nQuest::SCHEDULE_ID getLeaderQuestScheduleId(u32 Idx);
    u32 getLeaderQuestArrayNum() const;
protected:
    bool existsLeadersQuestSchedule(nQuest::SCHEDULE_ID scheduleId);
    cLeaderScheduleInfo* getLeadersQuestSchedule(nQuest::SCHEDULE_ID scheduleId);
    cLeaderScheduleInfo* getLeadersQuestSchedule(nQuest::SCHEDULE_ID scheduleId) const;
public:
    cQuestPartyManager();
    virtual ~cQuestPartyManager();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    LeaderScheduleInfoArray mLeaderQuestArray;  // offset: 0x8
    bool mIsReqGetPartyQuestInfo;  // offset: 0x28
    bool mHasLeaderQuestInfo;  // offset: 0x29
public:
    static MyDTI DTI;
};

inline void* cQuestPartyManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cQuestPartyManager::cLeaderScheduleInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cQuestPartyManager::cLeaderScheduleInfo::cLeaderScheduleInfo() {
    this->mHasOrdered = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline u32 cQuestPartyManager::getLeaderQuestArrayNum() const {
    return mLeaderQuestArray.length();
}

inline cQuestPartyManager::cLeaderScheduleInfo* cQuestPartyManager::getLeadersQuestSchedule(nQuest::SCHEDULE_ID scheduleId) {
    const u32 questNum = mLeaderQuestArray.length();
    for (u32 i = 0; i < questNum; i++) {
        cLeaderScheduleInfo* pInfo = mLeaderQuestArray[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getScheduleId() != scheduleId) {
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

inline cQuestPartyManager::cLeaderScheduleInfo::cLeaderScheduleInfo(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId) : nQuest::cScheduleInfo(questId, scheduleId), mHasOrdered(false) {
}

inline MtAllocator* cQuestPartyManager::cLeaderScheduleInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void cQuestPartyManager::cLeaderScheduleInfo::order() {
    mHasOrdered = true;
}

inline MtAllocator* cQuestPartyManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cQuestPartyManager::DTI);
}

inline void cQuestPartyManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestPartyManager::DTI)->memFree(p_addr);
}

inline void* cQuestPartyManager::cLeaderScheduleInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cQuestPartyManager::cLeaderScheduleInfo::DTI)->memAlloc(sz, align, ::cQuestPartyManager::cLeaderScheduleInfo::DTI.::MtDTI::getID());
}

inline void cQuestPartyManager::cLeaderScheduleInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cQuestPartyManager::cLeaderScheduleInfo::DTI)->memFree(p_addr);
}
