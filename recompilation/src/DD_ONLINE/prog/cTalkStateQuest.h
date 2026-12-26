#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nQuest.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
namespace nQuest { class SCHEDULE_ID; }

// Declarations
class cTalkStateQuest;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cTalkStateQuest : public cTalkState
{
public:
    enum
    {
        R0_TALK_CREATE = 0,
        R0_DISP = 1,
        R0_ORDER_UI = 2,
        R0_NO_ORDER_TALK = 3,
        R0_DELIVER_UI = 4,
        R0_END = 5,
    };
    enum
    {
        R1_NO_ORDER_TALK_CREATE = 0,
        R1_NO_ORDER_TALK_DISP = 1,
        R1_NO_ORDER_TALK_END = 2,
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
    void setScheduleId(nQuest::SCHEDULE_ID scheduleId);
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
protected:
    void routineTalkCreate();
    void routineDisp();
    void routineOrderUI();
    void routineNoOrderTalk();
    void routineDeliverUI();
    void routineEnd();
public:
    cTalkStateQuest();
    cTalkStateQuest(u8 r0, nQuest::SCHEDULE_ID scheduleId);
    virtual ~cTalkStateQuest();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    nQuest::SCHEDULE_ID mScheduleId;  // offset: 0x10
    bool mHasDeliver;  // offset: 0x20
public:
    static MyDTI DTI;
};

inline void* cTalkStateQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cTalkStateQuest::cTalkStateQuest() {
    this->mHasDeliver = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"

inline MtAllocator* cTalkStateQuest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateQuest::DTI);
}

inline void cTalkStateQuest::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateQuest::DTI)->memFree(p_addr);
}

inline void cTalkStateQuest::routineDeliverUI() {
    if (static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::isExecuteDeliveryItem()) {
        return;
    }
    static_cast<sGUIExt*>(::sGUI::mpInstance)->::sGUIExt::deleteDeliveryItem();
    this->::cTalkState::setRno0(static_cast<u8>(0), static_cast<u8>(0));
    this->mHasDeliver = true;
}
