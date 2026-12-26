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
class cGUIContentsExecutor;

// Declarations
class cTalkStateEndQuest;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateEndQuest : public cTalkState
{
public:
    enum
    {
        R0_INIT = 0,
        R0_GET_INFO = 1,
        R0_GET_INFO_WAIT = 2,
        R0_LOAD_WAIT = 3,
        R0_CREATE = 4,
        R0_DISP = 5,
        R0_WAIT_ENTRY = 6,
        R0_SYNCHRO_LEADER = 7,
        R0_SYNCHRO_LEADER_WAIT = 8,
        R0_SYNCHRO = 9,
        R0_CANCEL = 10,
        R0_WAIT_CANCEL = 11,
        R0_ERROR = 12,
        R0_END = 13,
        R0_DISABLE_INIT = 14,
        R0_DISABLE_WAIT = 15,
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
    void routineInit();
    void routineGetInfo();
    void routineGetInfoWait();
    void routineLoadWait();
    void routineCreate();
    void routineDisp();
    void routineWaitEntry();
    void routineSynchroLeader();
    void routineSynchroLeaderWait();
    void routineSynchro();
    void routineCancel();
    void routineWaitCancel();
    void routineError();
    void routineEnd();
    void routineDisableInit();
    void routineDisableWait();
public:
    cTalkStateEndQuest();
    virtual ~cTalkStateEndQuest();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    cGUIContentsExecutor* mpGUIContentsExecutor;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* cTalkStateEndQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStateEndQuest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateEndQuest::DTI);
}

inline void cTalkStateEndQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateEndQuest::DTI)->memFree(p_addr);
}
