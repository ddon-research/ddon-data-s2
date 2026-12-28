#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cQuestManagerBase.h"
#include "cQuestSyncDataManager.h"

// Forward declarations
class CDataMainQuestList;
class CDataMainQuestOrderList;
class MtAllocator;
class MtDTI;
class MtObject;
class cQuestSyncDataManager;
class cQuestTask;
namespace nQuest { class SCHEDULE_ID; }
class sQuestManagerExt;

// Declarations
class cMainQuestManager;

// Type aliases from DWARF
using CMainQuestList = CDataMainQuestList;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MainQuestListVec = MtTypedArray<CDataMainQuestList>;
using MainQuestOrderListVec = MtTypedArray<CDataMainQuestOrderList>;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cMainQuestManager : public cQuestManagerBase
{
    friend class sQuestManagerExt;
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
    virtual u32 getQuestManagerType() const;  // vtable slot 11
    virtual void move();  // vtable slot 14
    virtual void getQuestList();  // vtable slot 15
    virtual void registQuestList();  // vtable slot 12
    virtual void callbackClear(nQuest::SCHEDULE_ID scheduleId, bool isParty);  // vtable slot 16
    void registTask(const MainQuestListVec& list);
    void registTask(const MainQuestOrderListVec& list);
    void registHelperTask(const CMainQuestList& param, cQuestTask* * ppTask);
    void callbackChangeLeader();
    void setLeaderQuest();
    void onSyncFlag();
    void offSyncFlag();
    bool isSyncFlagMySelf();
    bool isSyncFlag();
    void setSyncData(u32 ScheduleId, u32 ProcessNo, u32 BlockNo, u32 FlagNo);
    void resetSyncData(bool IsLeaveParty);
    bool checkSyncData(u32 ScheduleId, u32 ProcessNo, u32 BlockNo);
    cMainQuestManager();
    virtual ~cMainQuestManager();
protected:
    cQuestSyncDataManager mSyncDataMgr;  // offset: 0x30
public:
    static MyDTI DTI;
};

inline void* cMainQuestManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cMainQuestManager::~cMainQuestManager() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool cMainQuestManager::checkSyncData(u32 ScheduleId, u32 ProcessNo, u32 BlockNo) {
    return mSyncDataMgr.checkSyncData(ScheduleId, ProcessNo, BlockNo);
}

inline bool cMainQuestManager::isSyncFlag() {
    return mSyncDataMgr.isSuccessSync();
}

inline bool cMainQuestManager::isSyncFlagMySelf() {
    return mSyncDataMgr.checkFlagMyself();
}

inline void cMainQuestManager::onSyncFlag() {
    mSyncDataMgr.onFlagMySelf();
}

inline void cMainQuestManager::resetSyncData(bool IsLeaveParty) {
    mSyncDataMgr.reset();
    mSyncDataMgr.clear(IsLeaveParty);
}

inline MtAllocator* cMainQuestManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cMainQuestManager::DTI);
}

inline void cMainQuestManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cMainQuestManager::DTI)->memFree(p_addr);
}
