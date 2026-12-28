#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIControlMgr;
class rGUI;

// Declarations
class uGUIPopPlayerSearch;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPopPlayerSearch : public uGUIBase
{
public:
    enum TEXTBOX_ID
    {
        TEXTBOX_ID_FIRST_NAME = 0,
        TEXTBOX_ID_LAST_NAME = 1,
        TEXTBOX_NUM = 2,
    };
    enum CONTROL_ID
    {
        CONTROL_ID_ROW = 0,
        CONTROL_ID_TEXTBOX = 1,
        CONTROL_ID_BUTTON = 2,
        CONTROL_NUM = 3,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum ROW_ID
    {
        ROW_ID_TEXTBOX = 0,
        ROW_ID_BUTTON = 1,
        ROW_NUM = 2,
    };
    enum BUTTON_ID
    {
        BUTTON_ID_SEARCH = 0,
        BUTTON_ID_CANCEL = 1,
        BUTTON_NUM = 2,
    };
    enum INPUTEVENT
    {
        INPUTEVENT_MOVE = 66,
        INPUTEVENT_DECIDE = 67,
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
    uGUIPopPlayerSearch();
    virtual ~uGUIPopPlayerSearch();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
private:
    void updateExit();
    void updateInit();
    void updateMain();
    void setupInstances();
    void setupObjects();
    void setupRefrenceUIs();
    void setupControls();
    u32 evCtrlMove(cControl::Message* msg);
    void evMove();
    u32 evCtrlDecide(cControl::Message* msg);
    void evDecide();
    u32 evCtrlCancel(cControl::Message* msg);
    virtual s32 getSMenuCursorY();  // vtable slot 72
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateFocus();
    cCharacterData::stSearchFilterSetting& refSetting();
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    cGUIControlMgr mControlMgr;  // offset: 0x8d0
    nDDOUtility::cArray<uGUIBase::cReferenceUITextBox, 2> mTextBoxs;  // offset: 0xd80
    nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2> mButtons;  // offset: 0x1050
    cCharacterData::stSearchFilterSetting mSettingDummy;  // offset: 0x1370
public:
    static MyDTI DTI;
};

inline void* uGUIPopPlayerSearch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rArchiveListArray.h"
#include "sMenu.h"

inline void uGUIPopPlayerSearch::evDecide() {
    const ROW_ID row_id = static_cast<ROW_ID>(mControlMgr.getCurrentPos(CONTROL_ID_ROW));
    if (row_id == ROW_ID_TEXTBOX) {
        const TEXTBOX_ID textbox_id = static_cast<TEXTBOX_ID>(mControlMgr.getCurrentPos(CONTROL_ID_TEXTBOX));
        uGUIBase::cReferenceUITextBox &textbox = mTextBoxs[textbox_id];
        textbox.wakeupKeyboard(1, textbox.getMessage());
    }
}

inline MtAllocator* uGUIPopPlayerSearch::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPopPlayerSearch::DTI);
}

inline void* uGUIPopPlayerSearch::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIPopPlayerSearch::DTI.::MtDTI::getID());
}

inline cCharacterData::stSearchFilterSetting& uGUIPopPlayerSearch::refSetting() {
    cCharacterData::stSearchFilterSetting* const setting = sMenu::getInstance()->mSearchFilter.getSetting();
    return setting ? *setting : mSettingDummy;
}

inline uGUIPopPlayerSearch::uGUIPopPlayerSearch() : uGUIBase(1, false), mpGUIRes(nullptr) {
    mSettingDummy.setDefaultData();
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIPopPlayerSearch"), 0, false);
}

inline void uGUIPopPlayerSearch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPopPlayerSearch::DTI)->memFree(p_addr);
}
