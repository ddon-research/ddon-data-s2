#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "Protocol/PacketData/Pawn.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "nDDOUtility.h"
#include "nNet.h"
#include "uGUIBase.h"

// Forward declarations
class CDataPawnFeedback;
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjTexture;
namespace nNet { struct stFeedbackData; }
class rGUI;

// Declarations
class uGUIPawnReviewEdit;

// Type aliases from DWARF
using CPawnFeedback = CDataPawnFeedback;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPawnReviewEdit : public uGUIBase
{
public:
    enum CONTROL_ID
    {
        CONTROL_V = 0,
        CONTROL_STAR = 1,
        CONTROL_BUTTON = 2,
        CONTROL_NUM = 3,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum POS_V
    {
        POS_V_STAR = 0,
        POS_V_COMMENT_START = 1,
        POS_V_COMMENT_END = 5,
        POS_V_BUTTON = 6,
        POS_V_NUM = 7,
    };
    enum MOUSE_COLLISION_ID
    {
        MOUSE_COLLISION_ARROW_L = 7,
        MOUSE_COLLISION_ARROW_R = 8,
    };
    enum BUTTON_ID
    {
        BUTTON_DECIDE = 0,
        BUTTON_CANCEL = 1,
        BUTTON_NUM = 2,
    };
    enum INPUTEVENT
    {
        INPUTEVENT_MOVE = 66,
        INPUTEVENT_PUSH_ARROW_L = 67,
        INPUTEVENT_PUSH_ARROW_R = 68,
        INPUTEVENT_DECIDE = 69,
    };
public:
    class MyDTI;
    class RadioButton;
    struct DATA;
public:
    using RadioButtons = nDDOUtility::cArray<uGUIPawnReviewEdit::RadioButton, 5>;
    using Buttons = nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class RadioButton : public uGUIBase::cReferenceUIRadioButton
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
        RadioButton();
        virtual ~RadioButton() {}
        void setup(uGUIBase* base, u32 instRadioButtonId, u32 instMessageId);
        void setMessage(MT_CTSTR msg);
    private:
        cGUIInstAnimation* mpINST_msg_list;  // offset: 0xf0
        cGUIObjMessage* mpOBJ_msg_list_m_list;  // offset: 0xf8
    public:
        static MyDTI DTI;
    };
public:
    struct DATA
    {
    public:
        cGUIInstNull* mpINST_Null;  // offset: 0x0
        cGUIInstNull* mpINST_Null_all;  // offset: 0x8
        cGUIInstNull* mpINST_Null_edit;  // offset: 0x10
        cGUIObjMessage* mpOBJ_msg_header_m_header;  // offset: 0x18
        cGUIInstAnimation* mpINST_fix_starvote;  // offset: 0x20
        cGUIObjTexture* mpOBJ_fix_starvote_f_arrow_l;  // offset: 0x28
        cGUIObjTexture* mpOBJ_fix_starvote_f_arrow_r;  // offset: 0x30
        cGUIObjTexture* mpOBJ_fix_starvote_center_center;  // offset: 0x38
        cGUIObjPolygon* mpOBJ_fix_starvote_mouseover00;  // offset: 0x40
        cGUIObjPolygon* mpOBJ_fix_starvote_mouseover01;  // offset: 0x48
        cGUIObjNull* mpOBJ_fix_starvote_Null_pointer;  // offset: 0x50
        cGUIObjNull* mpOBJ_fix_starvote_Null_move_l;  // offset: 0x58
        cGUIObjNull* mpOBJ_fix_starvote_Null_move_r;  // offset: 0x60
        cGUIInstAnimation* mpINST_fix_star03;  // offset: 0x68
        nDDOUtility::cArray<cGUIObjTexture*, 5> mpOBJ_fix_star_f_stars;  // offset: 0x70
        nDDOUtility::cArray<cGUIObjPolygon*, 5> mpOBJ_fix_star_mouseovers;  // offset: 0x98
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
    uGUIPawnReviewEdit();
    virtual ~uGUIPawnReviewEdit();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual s32 getSMenuCursorY();  // vtable slot 72
    void setPawnFeedback(nNet::FEEDBACK_TYPE feedbackType, const nNet::stFeedbackData& feedbackData);
    const CPawnFeedback& refPawnFeedback() const;
private:
    void updateInit();
    void updateWait();
    void updateExit();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void setupControls();
    void updateFocus();
    u32 evCtrlMoveFocus(cControl::Message* msg);
    void evMoveFocus();
    u32 evCtrlPushAllowL(cControl::Message* msg);
    void evPushAllowL();
    u32 evCtrlPushAllowR(cControl::Message* msg);
    void evPushAllowR();
    u32 evCtrlDecide(cControl::Message* msg);
    void evDecide();
    u32 evCtrlCancel(cControl::Message* msg);
    void starSelectorUpdate();
    void starSelectorSetStarNum(u32 starNum, bool isForce);
    void radioButtonSelect(u32 index);
private:
    CPawnFeedback mPawnFeedback;  // offset: 0x8c8
    rGUI* mpGUIRes;  // offset: 0x8d8
    cGUIControlMgr mControlMgr;  // offset: 0x8e0
    RadioButtons mRadioButtons;  // offset: 0xd90
    Buttons mButtons;  // offset: 0x1290
    bool mIsStarSelecterFocus;  // offset: 0x15b0
    bool mIsPushedArrowL;  // offset: 0x15b1
    bool mIsPushedArrowR;  // offset: 0x15b2
    DATA mData;  // offset: 0x15b8
public:
    static MyDTI DTI;
};

inline void* uGUIPawnReviewEdit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIPawnReviewEdit::evPushAllowR() {
    this->mIsPushedArrowR = true;
}

inline void* uGUIPawnReviewEdit::RadioButton::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIPawnReviewEdit::radioButtonSelect(u32 index) {
    for (u32 i = 0; i < mRadioButtons.size(); i++) {
        const bool is_select = i == index;
        mRadioButtons[i].setSelect(0, is_select);
    }
}

inline const CPawnFeedback& uGUIPawnReviewEdit::refPawnFeedback() const {
    // unproven
    return mPawnFeedback;
}

inline uGUIPawnReviewEdit::RadioButton::RadioButton() : mpINST_msg_list(nullptr), mpOBJ_msg_list_m_list(nullptr) {
}

inline MtAllocator* uGUIPawnReviewEdit::RadioButton::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnReviewEdit::RadioButton::DTI);
}

inline void* uGUIPawnReviewEdit::RadioButton::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIPawnReviewEdit::RadioButton::DTI.::MtDTI::getID());
}

inline void uGUIPawnReviewEdit::RadioButton::setMessage(MT_CTSTR msg) {
    if (mpOBJ_msg_list_m_list != nullptr) {
        setObjectMessage(mpOBJ_msg_list_m_list, msg, 0, false);
    } else {
        uGUIBase::cReferenceUIRadioButton::setMessage(0, msg);
    }
}

inline void uGUIPawnReviewEdit::RadioButton::setup(uGUIBase* base, u32 instRadioButtonId, u32 instMessageId) {
    if (base == nullptr) {
        return;
    }
    cGUIInstAnimation* inst_radio_button;
    base->getCastInstance(inst_radio_button, instRadioButtonId);
    if (inst_radio_button == nullptr) {
        return;
    }
    uGUIBase::cReferenceUIRadioButton::setup(base, inst_radio_button, 1, 0, MtVector2::Zero);
    cGUIInstAnimation* inst_message;
    base->getCastInstance(inst_message, instMessageId);
    if (inst_message == nullptr) {
        return;
    }
    mpINST_msg_list = inst_message;
    base->getCastObject(mpOBJ_msg_list_m_list, inst_message, 2);
}

inline void* uGUIPawnReviewEdit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnReviewEdit::DTI)->memAlloc(sz, align, ::uGUIPawnReviewEdit::DTI.::MtDTI::getID());
}

inline void uGUIPawnReviewEdit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnReviewEdit::DTI)->memFree(p_addr);
}

inline void uGUIPawnReviewEdit::RadioButton::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnReviewEdit::RadioButton::DTI)->memFree(p_addr);
}
