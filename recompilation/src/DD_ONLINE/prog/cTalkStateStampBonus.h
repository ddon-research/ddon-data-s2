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

// Declarations
class cTalkStateStampBonus;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateStampBonus : public cTalkState
{
public:
    enum
    {
        R0_ADD = 0,
        R0_CHECK = 1,
        R0_WAIT = 2,
        R0_GET_LIST = 3,
        R0_SEQ_MESSAGE = 4,
        R0_CUM_MESSAGE = 5,
        R0_ERROR = 6,
        R0_MESSAGE = 7,
        R0_WAIT_SEQ_GUI_END = 8,
        R0_WAIT_CUM_GUI_END = 9,
        R0_END = 10,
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
    void routineAdd();
    void routineCheck();
    void routineWait();
    void routineGetList();
    void routineSeqMessage();
    void routineCumMessage();
    void routineError();
    void routineMessage();
    void routineWaitSeqGUIEnd();
    void routineWaitCumGUIEnd();
    void routineEnd();
public:
    cTalkStateStampBonus();
    virtual ~cTalkStateStampBonus();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cTalkStateStampBonus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"

inline MtAllocator* cTalkStateStampBonus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateStampBonus::DTI);
}

inline void cTalkStateStampBonus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateStampBonus::DTI)->memFree(p_addr);
}

inline void cTalkStateStampBonus::routineAdd() {
    static_cast<sNetworkExt*>(::sNetwork::mpInstance)->mpGameServer->::cNetGameServer::addStampBonusTotalNum();
}
