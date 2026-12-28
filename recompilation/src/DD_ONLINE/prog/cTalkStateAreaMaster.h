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
class cTalkStateAreaMaster;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateAreaMaster : public cTalkState
{
public:
    enum
    {
        R0_START = 0,
        R0_FIRST_TALK_INIT = 1,
        R0_FIRST_TALK_DISP = 2,
        R0_FIRST_TALK_END = 3,
        R0_UI_INIT = 4,
        R0_UI_MAIN = 5,
        R0_END = 6,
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
    void routineStart();
    void routineFirstTalkInit();
    void routineFirstTalkDisp();
    void routineFirstTalkEnd();
    void routineUIInit();
    void routineUIMain();
    void routineEnd();
public:
    cTalkStateAreaMaster();
    virtual ~cTalkStateAreaMaster();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

inline void* cTalkStateAreaMaster::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cMenuBase.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "sTalkManager.h"

inline void cTalkStateAreaMaster::routineEnd() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteShopTitle();
    talkEnd();
}

inline void cTalkStateAreaMaster::routineFirstTalkDisp() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isNpcWindowEnd()) {
        setRno0(R0_FIRST_TALK_END, 0);
    }
}

inline void cTalkStateAreaMaster::routineFirstTalkEnd() {
    sGame::getInstance()->getAreaMasterInfo()->onAreaMasterTalked(sGame::getInstance()->getArea(nullptr));
    setRno0(R0_UI_INIT, 0);
}

inline void cTalkStateAreaMaster::routineStart() {
    if (!sGame::getInstance()->getAreaMasterInfo()->isAreaMasterTalked(sGame::getInstance()->getArea(nullptr))) {
        setRno0(R0_FIRST_TALK_INIT, 0);
    } else {
        setRno0(R0_UI_INIT, 0);
    }
}

inline MtAllocator* cTalkStateAreaMaster::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateAreaMaster::DTI);
}

inline void cTalkStateAreaMaster::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateAreaMaster::DTI)->memFree(p_addr);
}

inline void cTalkStateAreaMaster::routineUIMain() {
    if (((::sMenu::mpInstance)->mMenuAreaMaster.::cMenuAreaMaster::moveAreaMaster() & -2) == 2) {
        this->::cTalkState::setRno0(static_cast<u8>(6), static_cast<u8>(0));
    }
    if ((::sMenu::mpInstance)->mMenuAreaMasterRankUp.mRequestMessage > -1) {
        (::sTalkManager::mpInstance)->::sTalkManager::requestMessageFromGroupSerial(static_cast<u32>((::sMenu::mpInstance)->mMenuAreaMasterRankUp.mRequestMessage));
        (::sMenu::mpInstance)->mMenuAreaMasterRankUp.mRequestMessage = -1;
    } else {
        if ((::sMenu::mpInstance)->mMenuAreaMaster.mSuppliesTalkMsgNo > -1) {
            (::sTalkManager::mpInstance)->::sTalkManager::requestMessageFromGroupType(static_cast<u32>((::sMenu::mpInstance)->mMenuAreaMaster.mSuppliesTalkMsgNo));
            (::sMenu::mpInstance)->mMenuAreaMaster.mSuppliesTalkMsgNo = -1;
        }
    }
}
