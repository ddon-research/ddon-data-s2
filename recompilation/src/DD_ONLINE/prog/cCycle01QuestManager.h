#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cCycleQuestManagerBase.h"
#include "nQuest.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
namespace nQuest { class SCHEDULE_ID; }

// Declarations
class cCycle01QuestManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cCycle01QuestManager : public cCycleQuestManagerBase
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
    virtual u32 getMainStageNo(nQuest::SCHEDULE_ID cycleContentsScheduleId) const;  // vtable slot 23
    void setWarLevel(u32 warLevel);
    u32 getWarLevel() const;
    virtual u32 getQuestManagerType() const;  // vtable slot 11
    virtual nQuest::CYCLE_CONTENTS_CATEGORY getCycleContentsCategory() const;  // vtable slot 29
    virtual u32 getStartDemoStageNo() const;  // vtable slot 27
    virtual u32 getStartDemoNo() const;  // vtable slot 28
    void callbackPhase(void* pPacket);
protected:
    virtual void mainMove();  // vtable slot 19
    virtual void getOrderList() {}  // vtable slot 31
public:
    cCycle01QuestManager();
    virtual ~cCycle01QuestManager();
protected:
    u32 mWarLevel;  // offset: 0xe8
    f32 mAttendHPRateOld;  // offset: 0xec
public:
    static MyDTI DTI;
};

inline void* cCycle01QuestManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cCycle01QuestManager::setWarLevel(u32 warLevel) {
    mWarLevel = warLevel;
}

inline MtAllocator* cCycle01QuestManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCycle01QuestManager::DTI);
}

inline void cCycle01QuestManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCycle01QuestManager::DTI)->memFree(p_addr);
}
