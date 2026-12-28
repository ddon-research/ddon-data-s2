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
class cTalkStateCraft;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateCraft : public cTalkState
{
public:
    enum
    {
        R0_CHECK = 0,
        R0_CREATE = 1,
        R0_DISP = 2,
        R0_DISABLE_CREATE = 3,
        R0_DISABLE_DISP = 4,
        R0_END = 5,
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
    void routineCheck();
    void routineCreate();
    void routineDisp();
    void routineDisableCreate();
    void routineDisableDisp();
    void routineEnd();
public:
    cTalkStateCraft();
    virtual ~cTalkStateCraft();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cTalkStateCraft::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"

inline void cTalkStateCraft::routineCheck() {
    if (sQuestManagerExt::getInstance()->isClearedMainQuest(nQuest::QUEST_ID(26))) {
        setRno0(R0_CREATE, 0);
    } else {
        setRno0(R0_DISABLE_CREATE, 0);
    }
}

inline void cTalkStateCraft::routineCreate() {
    static_cast<sGUIExt*>(sGUI::getInstance())->finishNpcWindow();
    sMenu::getInstance()->getMenuCraftMenu()->initCraftMenu();
    setRno0(R0_DISP, 0);
}

inline void cTalkStateCraft::routineDisableCreate() {
    sTalkManager::getInstance()->requestMessageFromGroupType(59);
    setRno0(R0_DISABLE_DISP, 0);
}

inline void cTalkStateCraft::routineDisableDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        setRno0(R0_END, 0);
    }
}

inline void cTalkStateCraft::routineDisp() {
    switch (sMenu::getInstance()->getMenuCraftMenu()->moveCraftMenu()) {
    case nMenu::MENU_RET_CANCEL:
    case nMenu::MENU_RET_EXIT:
        setRno0(R0_END, 0);
        break;
    default:
        break;
    }
}

inline void cTalkStateCraft::routineEnd() {
    talkEnd();
}

inline MtAllocator* cTalkStateCraft::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateCraft::DTI);
}

inline void cTalkStateCraft::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateCraft::DTI)->memFree(p_addr);
}
