#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObjTexture;
class rGUI;

// Declarations
class uGUIMailCreate;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIMailCreate : public uGUIsMenuBase
{
public:
    enum
    {
        PROC_MAIN = 0,
        PROC_TO_LIST = 1,
        PROC_ERASE = 2,
    };
    enum MAIL_CREATE_DEF
    {
        MAIL_CREATE_GMD_IDX_0 = 0,
    };
    enum V_CURSOR
    {
        V_CURSOR_TO = 0,
        V_CURSOR_CONTENT = 1,
        V_CURSOR_BTN = 2,
        V_CURSOR_MAX = 3,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_ADJUST_CURSOR = 67,
        INPUTEVENT_ADJUST_BTN = 68,
        INPUTEVENT_ADJUST_CURSOR_TO_LIST = 69,
        INPUTEVENT_START = 70,
        INPUTEVENT_CLICK_MAIN = 71,
        INPUTEVENT_CLICK_ERASE = 72,
    };
public:
    class MyDTI;
    struct stGUIMailCreateInst;
    struct stGUIMailCreateObj;
    struct stListInstData;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stGUIMailCreateInst
    {
    public:
        cGUIInstNull* Null;  // offset: 0x0
        cGUIInstNull* Null_all;  // offset: 0x8
        cGUIInstNull* null_adrsList;  // offset: 0x10
        cGUIInstAnimation* msg_mail;  // offset: 0x18
        cGUIInstAnimation* msg_list;  // offset: 0x20
        cGUIInstAnimation* msg_btn;  // offset: 0x28
        cGUIInstAnimation* fix_jobicon;  // offset: 0x30
        cGUIInstAnimation* msg_address;  // offset: 0x38
        cGUIInstAnimation* msg_textbox;  // offset: 0x40
        cGUIInstAnimation* msg_btn00;  // offset: 0x48
        cGUIInstAnimation* msg_footer;  // offset: 0x50
        cGUIInstAnimation* null_list;  // offset: 0x58
        cGUIInstAnimation* null_cursor;  // offset: 0x60
        cGUIInstAnimation* mainActiveBar;  // offset: 0x68
        cGUIInstAnimation* addressActiveBar;  // offset: 0x70
    };
public:
    struct stGUIMailCreateObj
    {
    public:
        cGUIObjMessage* msg_address;  // offset: 0x0
        cGUIObjTexture* fix_jobicon;  // offset: 0x8
        cGUIObjMessage* msg_footer_head;  // offset: 0x10
        cGUIObjMessage* msg_footer_num;  // offset: 0x18
        cGUIObjMessage* msg_footer_foot;  // offset: 0x20
    };
public:
    struct stListInstData
    {
    public:
        using cStr = uGUIBase::cExGUIMessageObj<64>;
    public:
        uGUIBase::cDupliInstNull mInst;  // offset: 0x0
        cGUIObjMessage* mpObj_index;  // offset: 0x28
        cGUIObjMessage* mpObj_name;  // offset: 0x30
        cGUIObjPolygon* mpObj_mouseover;  // offset: 0x38
        cStr mName;  // offset: 0x40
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
    uGUIMailCreate();
    virtual ~uGUIMailCreate();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void setFocusForActiveBar(bool IsActive);  // vtable slot 82
    bool isInputMailContent();
    MT_CTSTR getMailContent();
protected:
    virtual s32 getSMenuCursorY();  // vtable slot 72
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void initMailCreate();
    void initMailToList();
    virtual void updateInit();  // vtable slot 93
    void updateWait();
    void updateExit();
    void updateDisp();
    void updateAddressList();
    void setAddressList();
    void evDecide();
    void evCancel();
    void evStart();
    void evAdjCursor();
    void evAdjCursorToList();
    void evAdjBtn();
    u32 evCtrlClick(cControl::Message* msg);
    u32 evCtrlClickToList(cControl::Message* msg);
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlEnd(cControl::Message* msg);
    u32 evCtrlStart(cControl::Message* msg);
    u32 evCtrlAdjCursor(cControl::Message* msg);
    u32 evCtrlAdjBtn(cControl::Message*);
    u32 evCtrlAdjCursorToList(cControl::Message* msg);
    u32 evCtrlClickWindow(cControl::Message* msg);
private:
    u32 mProc;  // offset: 0x958
    rGUI* mpGUIRes;  // offset: 0x960
    cControl* mpCtrl;  // offset: 0x968
    uGUIBase::cVerticalList* mpVCtrl;  // offset: 0x970
    uGUIBase::cVerticalList* mpAddressCtrl;  // offset: 0x978
    uGUIBase::cReferenceUIBtnGuide mBtnGuide;  // offset: 0x980
    uGUIBase::cReferenceUIBtnGuide mBtnGuideAddressList;  // offset: 0xa18
    uGUIBase::cReferenceUICloseBtn mCloseBtn;  // offset: 0xab0
    uGUIBase::cReferenceUIButton mBtnSend;  // offset: 0xb08
    uGUIBase::cReferenceUITextBox mTextBox;  // offset: 0xc98
    uGUIBase::cReferenceUIIconButton mIconBtn;  // offset: 0xe00
    uGUIBase::cReferenceUIVlCursor mCursor;  // offset: 0xe80
    stGUIMailCreateInst mInst;  // offset: 0xf30
    stGUIMailCreateObj mObj;  // offset: 0xfa8
    nDDOUtility::cArray<stListInstData, 10> mListData;  // offset: 0xfd0
public:
    static MyDTI DTI;
private:
    static const u32 DISP_LIST_NUM = 10;
};

inline void* uGUIMailCreate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIMailCreate::evCancel() {
    this->::uGUIBase::mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMailCreate::updateExit);
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIMailCreate::updateDisp() {
    if (mInst.Null != nullptr) {
        mInst.Null->getDTI();
    }
}

inline void* uGUIMailCreate::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIMailCreate::DTI)->memAlloc(sz, align, ::uGUIMailCreate::DTI.::MtDTI::getID());
}

inline void uGUIMailCreate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMailCreate::DTI)->memFree(p_addr);
}
