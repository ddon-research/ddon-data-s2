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
class cTalkMsgData;
class rGUIMessage;
class rPawnQuestTalk;

// Declarations
class cTalkStatePawnQuest;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStatePawnQuest : public cTalkState
{
public:
    enum
    {
        R0_SELECT_INIT = 0,
        R0_SELECT = 1,
        R0_ORDER_UI = 2,
        R0_ORDER = 3,
        R0_NO_ORDER = 4,
        R0_TALK_INIT = 5,
        R0_TALK = 6,
        R0_DELIVER_UI = 7,
        R0_DELIVER = 8,
        R0_NO_DELIVER = 9,
    };
    enum
    {
        SELECT_GO = 0,
        SELECT_ORDER = 1,
        SELECT_NO = 2,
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
    void routineSelectInit();
    void routineSelect();
    void routineOrderUI();
    void routineOrder();
    void routineNoOrder();
    void routineTalkInit();
    void routineTalk();
    void routineDeliverUI();
    void routineDeliver();
    void routineNoDeliver();
    void requestOrderQuest();
    void dispOrderUI();
    void setTalkMsg(u32 msgType);
    void setNpcWindow(cTalkMsgData* pMsgData);
    bool getTalkData(u32 msgType, u32& groupSerial, u32& resType) const;
public:
    cTalkStatePawnQuest();
    virtual ~cTalkStatePawnQuest();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    rGUIMessage* mpMessage;  // offset: 0x10
    rPawnQuestTalk* mpPawnQuestTalk;  // offset: 0x18
    bool mHasDeliver;  // offset: 0x20
public:
    static MyDTI DTI;
};

inline void* cTalkStatePawnQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cTalkStatePawnQuest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStatePawnQuest::DTI);
}

inline void cTalkStatePawnQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStatePawnQuest::DTI)->memFree(p_addr);
}
