#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cQuestManagerBase.h"

// Forward declarations
class CDataWorldManageQuestList;
class CDataWorldManageQuestOrderList;
class MtAllocator;
class MtDTI;
class MtObject;
namespace nQuest { class QUEST_ID; }

// Declarations
class cWorldSettingQuestManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using WorldManageQuestListVec = MtTypedArray<CDataWorldManageQuestList>;
using WorldManageQuestOrderListVec = MtTypedArray<CDataWorldManageQuestOrderList>;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cWorldSettingQuestManager : public cQuestManagerBase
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
    virtual u32 getQuestManagerType() const;  // vtable slot 11
    void onQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void onMyQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void offQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void offMyQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void onQuestFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void onMyQuestFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void offQuestFlag(nQuest::QUEST_ID questId, u32 flagNo);
    void offMyQuestFlag(nQuest::QUEST_ID questId, u32 flagNo);
    virtual void getQuestList();  // vtable slot 15
    virtual void registQuestList();  // vtable slot 12
    void registTask(const WorldManageQuestListVec& list);
    void registTask(const WorldManageQuestOrderListVec& list);
protected:
    void callbackGetWorldManageQuestList(void* pPacket);
public:
    cWorldSettingQuestManager();
    virtual ~cWorldSettingQuestManager();
public:
    static MyDTI DTI;
};

inline void* cWorldSettingQuestManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cWorldSettingQuestManager::registTask(const WorldManageQuestListVec& list) {
    const u32 num = list.length();
    for (u32 i = 0; i < num; i++) {
        const CDataWorldManageQuestList* pItem = list[i];
        cQuestTask* pTask = nullptr;
        cQuestManagerBase::registTask(pItem->m_Param, pItem->m_Param.m_QuestProcessStateList, &pTask);
        if (pTask != nullptr) {
            pTask->orderQuest();
            pTask->setTutorialGuide(pItem->m_ucIsTutorialGuide != 0);
        }
    }
}

inline MtAllocator* cWorldSettingQuestManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cWorldSettingQuestManager::DTI);
}

inline void cWorldSettingQuestManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cWorldSettingQuestManager::DTI)->memFree(p_addr);
}
