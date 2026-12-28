#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "nDDOUtility.h"
#include "nNet.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
class MtObject;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
namespace nNet { struct stClanEmblem; }
class rGUI;
class rSoundRequest;

// Declarations
class uGUIClanCreate;
class uGUIClanEdit;
class uGUIClanEditBase;
class uGUIClanEditCommon;
class uGUIClanEditInputName;
class uGUIClanEditInputNameBase;
class uGUIClanEditInputNickname;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIClanEditBase : public uGUIBase
{
    friend class uGUIClanEditCommon;
public:
    enum BUTTON_INDEX
    {
        BUTTON_DECIDE = 0,
        BUTTON_CANCEL = 1,
        BUTTON_NUM = 2,
    };
    enum INPUTEVENT
    {
        INPUTEVENT_MOVE = 66,
        INPUTEVENT_DECIDE = 67,
    };
public:
    class MyDTI;
    struct DATA;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct DATA
    {
    public:
        cGUIInstAnimation* mpINST_window00;  // offset: 0x0
        cGUIInstAnimation* mpINST_window_frame00;  // offset: 0x8
        cGUIInstNull* mpINST_Null;  // offset: 0x10
        cGUIInstNull* mpINST_Null_all;  // offset: 0x18
        cGUIInstAnimation* mpINST_emblemback;  // offset: 0x20
        cGUIInstAnimation* mpINST_msg_edit00;  // offset: 0x28
        cGUIInstAnimation* mpINST_msg_textbox01;  // offset: 0x30
        cGUIInstAnimation* mpINST_msg_textbox00;  // offset: 0x38
        cGUIInstAnimation* mpINST_fix_check;  // offset: 0x40
        cGUIInstAnimation* mpINST_msg_edit01;  // offset: 0x48
        cGUIInstAnimation* mpINST_msg_edit02;  // offset: 0x50
        cGUIInstAnimation* mpINST_msg_edit03;  // offset: 0x58
        cGUIInstAnimation* mpINST_msg_edit04;  // offset: 0x60
        cGUIInstAnimation* mpINST_msg_textbox02;  // offset: 0x68
        cGUIInstNull* mpINST_Null_emblem;  // offset: 0x70
        cGUIInstAnimation* mpINST_checkbox;  // offset: 0x78
        cGUIInstNull* mpINST_Null_checkbox;  // offset: 0x80
        cGUIInstAnimation* mpINST_msg_check;  // offset: 0x88
        cGUIInstAnimation* mpINST_msg_clanname;  // offset: 0x90
        cGUIInstAnimation* mpINST_msg_edit05;  // offset: 0x98
        cGUIInstAnimation* mpINST_msg_textbox03;  // offset: 0xa0
        cGUIInstAnimation* mpINST_msg_btn04;  // offset: 0xa8
        cGUIInstAnimation* mpINST_msg_btn05;  // offset: 0xb0
        cGUIInstAnimation* mpINST_msg_pop;  // offset: 0xb8
        cGUIObjMessage* mpOBJ_msg_edit00_m_section00;  // offset: 0xc0
        cGUIObjMessage* mpOBJ_msg_edit00_m_section01;  // offset: 0xc8
        cGUIObjMessage* mpOBJ_msg_edit01_m_section00;  // offset: 0xd0
        cGUIObjMessage* mpOBJ_msg_edit02_m_section00;  // offset: 0xd8
        cGUIObjMessage* mpOBJ_msg_edit03_m_section00;  // offset: 0xe0
        cGUIObjMessage* mpOBJ_msg_edit04_m_section00;  // offset: 0xe8
        cGUIObjMessage* mpOBJ_msg_edit05_m_section00;  // offset: 0xf0
        cGUIObjMessage* mpOBJ_msg_check_m_keyword;  // offset: 0xf8
        cGUIObjMessage* mpOBJ_msg_clanname_m_keywordedit;  // offset: 0x100
        cGUIObjMessage* mpOBJ_msg_clanname_m_abbreviate;  // offset: 0x108
        cGUIObjMessage* mpOBJ_msg_pop_m_section00;  // offset: 0x110
        cGUIObjMessage* mpOBJ_msg_pop_m_text;  // offset: 0x118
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
    uGUIClanEditBase();
    virtual ~uGUIClanEditBase();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    rSoundRequest* getSoundRes();
protected:
    virtual void initFlow();  // vtable slot 91
    virtual void setupInstances();  // vtable slot 92
    virtual void setupObjects();  // vtable slot 93
    virtual void setupRefrenceUIs();  // vtable slot 94
    virtual void setupButton();  // vtable slot 95
    virtual void setupControls();  // vtable slot 96
    virtual void setupButtonControl(u32 controlId, u32 parentId, s32 movePos, s32 initPos);  // vtable slot 97
    u32 evCtrlMove(cControl::Message* msg);
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    virtual u32 onEvCtrlMove(cControl::Message* msg);  // vtable slot 98
    virtual u32 onEvCtrlDecide(cControl::Message* msg);  // vtable slot 99
    virtual u32 onEvCtrlCancel(cControl::Message* msg);  // vtable slot 100
    void updateInit();
    void updateWait();
    virtual void onUpdateInit();  // vtable slot 101
    virtual void onUpdateWait();  // vtable slot 102
protected:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rSoundRequest* mpSeRes;  // offset: 0x8d0
    cGUIControlMgr mControlMgr;  // offset: 0x8d8
    nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2> mButtons;  // offset: 0xd88
    DATA mData;  // offset: 0x10a8
public:
    static MyDTI DTI;
};

class uGUIClanEditCommon : public uGUIClanEditBase
{
public:
    enum TEXTBOX_ID
    {
        TEXTBOX_COMMENT = 0,
        TEXTBOX_MESSAGE = 1,
        TEXTBOX_NUM = 2,
    };
    enum POS_V
    {
        POS_V_TOP = 0,
        POS_V_MOTTO = 1,
        POS_V_TIME = 2,
        POS_V_FEATURE = 3,
        POS_V_COMMENT = 4,
        POS_V_MESSAGE = 5,
        POS_V_BUTTON = 6,
        POS_V_NUM = 7,
    };
    enum EDITBUTTON_ID
    {
        EDITBUTTON_NAME = 0,
        EDITBUTTON_NICKNAME = 1,
        EDITBUTTON_MOTTO = 2,
        EDITBUTTON_TIME = 3,
        EDITBUTTON_FEATURE = 4,
        EDITBUTTON_NUM = 5,
    };
    enum POS_TOP
    {
        POS_TOP_EMBLEM = 0,
        POS_TOP_NAME = 1,
        POS_TOP_NICKNAME = 2,
        POS_TOP_NUM = 3,
    };
    enum CONTROL_ID
    {
        CONTROL_POS_V = 0,
        CONTROL_POS_TOP = 1,
        CONTROL_BUTTON = 2,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum CHECKLIST_TIME_PAGE
    {
        CHECKLIST_TIME_PAGE_DAY = 0,
        CHECKLIST_TIME_PAGE_HOUR = 1,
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
    static TEXTBOX_ID getTextBoxId(POS_V posV);
    static EDITBUTTON_ID getEditButtonId(POS_V posV);
    static EDITBUTTON_ID getEditButtonId(POS_TOP posTop);
    uGUIClanEditCommon();
    virtual ~uGUIClanEditCommon();
    virtual s32 getSMenuCursorY();  // vtable slot 72
protected:
    virtual void setupInstances();  // vtable slot 92
    virtual void setupRefrenceUIs();  // vtable slot 94
    virtual void setupEditButtons() = 0;  // vtable slot 103
    virtual void setupTextBoxs() = 0;  // vtable slot 104
    void setupClanEmblem();
    void setupCheckList();
    void setupEditButton(EDITBUTTON_ID editButtonId);
    void setupTextBox(TEXTBOX_ID textBoxId);
    virtual void setupControls();  // vtable slot 96
    void setupControlPosV();
    void setupControlPosTop();
    virtual POS_V getPosV() const = 0;  // vtable slot 105
    virtual s32 getIndexPosV(POS_V) const = 0;  // vtable slot 106
    virtual s32 getItemNumPosV() const = 0;  // vtable slot 107
    virtual POS_TOP getPosTop() const = 0;  // vtable slot 108
    virtual s32 getIntexPosTop(POS_TOP) const = 0;  // vtable slot 109
    virtual s32 getItemNumPosTop() const = 0;  // vtable slot 110
    virtual POS_V getTextBoxPosV(s32) const = 0;  // vtable slot 111
    virtual TEXTBOX_ID getTextBoxIdPosV(s32) const = 0;  // vtable slot 112
    virtual s32 getTextBoxNumPosV() const = 0;  // vtable slot 113
    virtual POS_TOP getEditButtonPosTop(s32) const = 0;  // vtable slot 114
    virtual EDITBUTTON_ID getEditButtonIdPosTop(s32) const = 0;  // vtable slot 115
    virtual s32 getEditButtonNumPosTop() const = 0;  // vtable slot 116
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    virtual u32 onEvCtrlDecide(cControl::Message* msg);  // vtable slot 99
    void evDecide();
    void evCancel();
    void evCheckListDecide();
    void evCheckListCancel();
    void updateFocus();
    void updateDisp();
    virtual void onUpdateInit();  // vtable slot 101
    virtual void onUpdateWait();  // vtable slot 102
    virtual void onDecide();  // vtable slot 117
    virtual void onCancel();  // vtable slot 118
    void applyTextboxMessage();
protected:
    uGUIBase::cReferenceUICloseBtn mCloseButton;  // offset: 0x11c8
    uGUIBase::cReferenceUIClanEmblem mClanEmblem;  // offset: 0x1220
    uGUIBase::cReferenceUICheckListForClan mCheckList;  // offset: 0x1328
    uGUIBase::cClanPolicyMessages mClanPolicyMessages;  // offset: 0x18a8
    nDDOUtility::cArray<uGUIBase::cReferenceUIEditBtn, 5> mEditButtons;  // offset: 0x1900
    nDDOUtility::cArray<uGUIBase::cReferenceUITextBox, 2> mTextBoxs;  // offset: 0x1a90
    nDDOUtility::cArray<MtFloat2, 3> mCheckListPositions;  // offset: 0x1d60
    cGUIInstNull* mpINST_Null_checklist00;  // offset: 0x1d78
    u32 mClanParamDay;  // offset: 0x1d80
    nNet::stClanEmblem mClanEmblemParam;  // offset: 0x1d84
public:
    static MyDTI DTI;
};

class uGUIClanEditInputNameBase : public uGUIClanEditBase
{
public:
    enum CONTROL_ID
    {
        CONTROL_POS_V = 0,
        CONTROL_BUTTON = 1,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum POS_V
    {
        POS_V_TEXTBOX = 0,
        POS_V_BUTTON = 1,
        POS_V_NUM = 2,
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
    uGUIClanEditInputNameBase();
    virtual ~uGUIClanEditInputNameBase();
protected:
    virtual void initFlow();  // vtable slot 91
    virtual void setupRefrenceUIs();  // vtable slot 94
    virtual void setupControls();  // vtable slot 96
    virtual void setupTextBox();  // vtable slot 103
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    virtual u32 onEvCtrlDecide(cControl::Message* msg);  // vtable slot 99
    void evDecide();
    void updateFocus();
    virtual void onUpdateInit();  // vtable slot 101
    virtual void onUpdateWait();  // vtable slot 102
    virtual void onDecide();  // vtable slot 104
    virtual void setMessage() {}  // vtable slot 105
    virtual void setButtonEnable(s32 buttonId) {}  // vtable slot 106
protected:
    uGUIBase::cReferenceUITextBox mTextBox;  // offset: 0x11c8
public:
    static MyDTI DTI;
};

class uGUIClanEditInputNickname : public uGUIClanEditInputNameBase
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
    uGUIClanEditInputNickname();
    virtual ~uGUIClanEditInputNickname();
    virtual s32 getSMenuCursorY();  // vtable slot 72
protected:
    virtual void setupInstances();  // vtable slot 92
    virtual void setupObjects();  // vtable slot 93
    virtual void setupTextBox();  // vtable slot 103
    virtual void onDecide();  // vtable slot 104
    virtual void setMessage();  // vtable slot 105
    virtual void setButtonEnable(s32 buttonId);  // vtable slot 106
public:
    static MyDTI DTI;
};

class uGUIClanCreate : public uGUIClanEditCommon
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
    uGUIClanCreate();
    virtual ~uGUIClanCreate();
protected:
    virtual void initFlow();  // vtable slot 91
    virtual void setupEditButtons();  // vtable slot 103
    virtual void setupTextBoxs();  // vtable slot 104
    virtual uGUIClanEditCommon::POS_V getPosV() const;  // vtable slot 105
    virtual s32 getIndexPosV(uGUIClanEditCommon::POS_V posV) const;  // vtable slot 106
    virtual s32 getItemNumPosV() const;  // vtable slot 107
    virtual uGUIClanEditCommon::POS_TOP getPosTop() const;  // vtable slot 108
    virtual s32 getIntexPosTop(uGUIClanEditCommon::POS_TOP posTop) const;  // vtable slot 109
    virtual s32 getItemNumPosTop() const;  // vtable slot 110
    virtual uGUIClanEditCommon::POS_V getTextBoxPosV(s32 textBoxIndexPosV) const;  // vtable slot 111
    virtual uGUIClanEditCommon::TEXTBOX_ID getTextBoxIdPosV(s32 textBoxIndexPosV) const;  // vtable slot 112
    virtual s32 getTextBoxNumPosV() const;  // vtable slot 113
    virtual uGUIClanEditCommon::POS_TOP getEditButtonPosTop(s32 editButtonIndexPosTop) const;  // vtable slot 114
    virtual uGUIClanEditCommon::EDITBUTTON_ID getEditButtonIdPosTop(s32 editButtonIndexPosTop) const;  // vtable slot 115
    virtual s32 getEditButtonNumPosTop() const;  // vtable slot 116
public:
    static MyDTI DTI;
};

class uGUIClanEdit : public uGUIClanEditCommon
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
    uGUIClanEdit();
    virtual ~uGUIClanEdit();
protected:
    virtual void initFlow();  // vtable slot 91
    virtual void setupEditButtons();  // vtable slot 103
    virtual void setupTextBoxs();  // vtable slot 104
    virtual uGUIClanEditCommon::POS_V getPosV() const;  // vtable slot 105
    virtual s32 getIndexPosV(uGUIClanEditCommon::POS_V posV) const;  // vtable slot 106
    virtual s32 getItemNumPosV() const;  // vtable slot 107
    virtual uGUIClanEditCommon::POS_TOP getPosTop() const;  // vtable slot 108
    virtual s32 getIntexPosTop(uGUIClanEditCommon::POS_TOP posTop) const;  // vtable slot 109
    virtual s32 getItemNumPosTop() const;  // vtable slot 110
    virtual uGUIClanEditCommon::POS_V getTextBoxPosV(s32 textBoxIndexPosV) const;  // vtable slot 111
    virtual uGUIClanEditCommon::TEXTBOX_ID getTextBoxIdPosV(s32 textBoxIndexPosV) const;  // vtable slot 112
    virtual s32 getTextBoxNumPosV() const;  // vtable slot 113
    virtual uGUIClanEditCommon::POS_TOP getEditButtonPosTop(s32 editButtonIndexPosTop) const;  // vtable slot 114
    virtual uGUIClanEditCommon::EDITBUTTON_ID getEditButtonIdPosTop(s32 editButtonIndexPosTop) const;  // vtable slot 115
    virtual s32 getEditButtonNumPosTop() const;  // vtable slot 116
public:
    static MyDTI DTI;
};

class uGUIClanEditInputName : public uGUIClanEditInputNameBase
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
    uGUIClanEditInputName();
    virtual ~uGUIClanEditInputName();
    virtual s32 getSMenuCursorY();  // vtable slot 72
protected:
    virtual void setupInstances();  // vtable slot 92
    virtual void setupObjects();  // vtable slot 93
    virtual void setupTextBox();  // vtable slot 103
    virtual void onDecide();  // vtable slot 104
    virtual void setMessage();  // vtable slot 105
    virtual void setButtonEnable(s32 buttonId);  // vtable slot 106
public:
    static MyDTI DTI;
};

inline void* uGUIClanCreate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanCreate::uGUIClanCreate() {
    this->::uGUIBase::mBasePointerPrio = 9;
    this->::uGUIBase::mPointerPrioRange = 1;
}

inline void* uGUIClanEdit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanEdit::uGUIClanEdit() {
    this->::uGUIBase::mBasePointerPrio = 9;
    this->::uGUIBase::mPointerPrioRange = 1;
}

inline void* uGUIClanEditBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIClanEditCommon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIClanEditInputName::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanEditInputName::~uGUIClanEditInputName() {
}

inline void* uGUIClanEditInputNameBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIClanEditInputNickname::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanEditInputNickname::~uGUIClanEditInputNickname() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rArchiveListArray.h"

#include <string.h>
inline MtAllocator* uGUIClanCreate::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanCreate::DTI);
}

inline void* uGUIClanCreate::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIClanCreate::DTI.::MtDTI::getID());
}

inline MtAllocator* uGUIClanEdit::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanEdit::DTI);
}

inline void* uGUIClanEdit::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIClanEdit::DTI.::MtDTI::getID());
}

inline MtAllocator* uGUIClanEditBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanEditBase::DTI);
}

inline void* uGUIClanEditBase::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIClanEditBase::DTI.getID());
}

inline uGUIClanEditBase::uGUIClanEditBase() : uGUIBase(1u, false) {
    mpGUIRes = nullptr;
    mpSeRes = nullptr;
    memset(&mData, 0, sizeof(mData));
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setArcTag(rArchiveListArray::convTagId("uGUIClanEdit"), 0u, false);
}

inline uGUIClanEditCommon::EDITBUTTON_ID uGUIClanEditCommon::getEditButtonId(uGUIClanEditCommon::POS_V posV) {
    EDITBUTTON_ID editbutton_id = EDITBUTTON_NUM;
    switch (posV) {
    case POS_V_MOTTO:
    case POS_V_TIME:
    case POS_V_FEATURE:
        editbutton_id = static_cast<EDITBUTTON_ID>(posV + 1);
        break;
    }
    return editbutton_id;
}

inline uGUIClanEditCommon::EDITBUTTON_ID uGUIClanEditCommon::getEditButtonId(uGUIClanEditCommon::POS_TOP posTop) {
    EDITBUTTON_ID editbutton_id = EDITBUTTON_NUM;
    switch (posTop) {
    case POS_TOP_NAME:
    case POS_TOP_NICKNAME:
        editbutton_id = static_cast<EDITBUTTON_ID>(posTop - 1);
        break;
    }
    return editbutton_id;
}

inline uGUIClanEditCommon::TEXTBOX_ID uGUIClanEditCommon::getTextBoxId(uGUIClanEditCommon::POS_V posV) {
    TEXTBOX_ID textbox_id = TEXTBOX_NUM;
    switch (posV) {
    case POS_V_COMMENT:
    case POS_V_MESSAGE:
        textbox_id = static_cast<TEXTBOX_ID>(posV - POS_V_COMMENT);
        break;
    }
    return textbox_id;
}

inline void uGUIClanEditCommon::setupClanEmblem() {
    mClanEmblem.setup(this, getInstance(92, false), getInstance(93, false), getInstance(94, false), getInstance(95, false));
}

inline MtAllocator* uGUIClanEditInputName::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanEditInputName::DTI);
}

inline void* uGUIClanEditInputName::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIClanEditInputName::DTI.getID());
}

inline uGUIClanEditInputName::uGUIClanEditInputName() {
    // unproven
}

inline MtAllocator* uGUIClanEditInputNameBase::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanEditInputNameBase::DTI);
}

inline void* uGUIClanEditInputNameBase::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIClanEditInputNameBase::DTI.getID());
}

inline uGUIClanEditInputNameBase::uGUIClanEditInputNameBase() {
    setBasePointerPriority(8u, 1u);
}

inline MtAllocator* uGUIClanEditInputNickname::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanEditInputNickname::DTI);
}

inline void* uGUIClanEditInputNickname::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIClanEditInputNickname::DTI.getID());
}

inline uGUIClanEditInputNickname::uGUIClanEditInputNickname() {
    // unproven
}

inline void uGUIClanCreate::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanCreate::DTI)->memFree(p_addr);
}

inline void uGUIClanEdit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanEdit::DTI)->memFree(p_addr);
}

inline void uGUIClanEditBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanEditBase::DTI)->memFree(p_addr);
}

inline void uGUIClanEditCommon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanEditCommon::DTI)->memFree(p_addr);
}

inline void uGUIClanEditInputName::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanEditInputName::DTI)->memFree(p_addr);
}

inline void uGUIClanEditInputNameBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanEditInputNameBase::DTI)->memFree(p_addr);
}

inline void uGUIClanEditInputNickname::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanEditInputNickname::DTI)->memFree(p_addr);
}
