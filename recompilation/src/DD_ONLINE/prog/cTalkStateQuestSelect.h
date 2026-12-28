#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nQuest.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cQuestTask;
namespace nQuest { class QUEST_ID; }
namespace nQuest { class SCHEDULE_ID; }
namespace nQuest { class cTalkData; }

// Declarations
class cTalkStateQuestSelect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
namespace nQuest { using ScheduleIdArray = MtTypedArray<nQuest::SCHEDULE_ID>; }
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateQuestSelect : public cTalkState
{
public:
    enum
    {
        R0_CREATE = 0,
        R0_DISP = 1,
        R0_END = 2,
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
    nQuest::SCHEDULE_ID getSelectScheduleId() const;
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
protected:
    void routineCreate();
    void routineDisp();
    void routineEnd();
    void addQuestTalk(nQuest::QUEST_TYPE questType, u32 npcId, nQuest::QUEST_ID questId);
    void callbackAddQuestTalk(const cQuestTask* pTask, const nQuest::cTalkData* pTalkData);
public:
    cTalkStateQuestSelect();
    virtual ~cTalkStateQuestSelect();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    nQuest::ScheduleIdArray mTalkScheduleIdList;  // offset: 0x10
    nQuest::SCHEDULE_ID mSelectScheduleId;  // offset: 0x30
public:
    static MyDTI DTI;
};

inline void* cTalkStateQuestSelect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sQuestManagerExt.h"

inline void cTalkStateQuestSelect::addQuestTalk(nQuest::QUEST_TYPE questType, u32 npcId, nQuest::QUEST_ID questId) {
    if (questType == nQuest::QUEST_TYPE_SET && !sQuestManagerExt::getInstance()->isEnableSetQuest()) {
        return;
    }
    sQuestManagerExt::getInstance()->addQuestTalk(questType, npcId, questId, this, static_cast<void(MtObject::*)(const cQuestTask*, const nQuest::cTalkData*)>(&cTalkStateQuestSelect::callbackAddQuestTalk));
}

inline MtAllocator* cTalkStateQuestSelect::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateQuestSelect::DTI);
}

inline void cTalkStateQuestSelect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateQuestSelect::DTI)->memFree(p_addr);
}
