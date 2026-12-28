#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "cGUIPageList.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObject;
class rGUI;

// Declarations
class uGUIEmblemEdit;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIEmblemEdit : public uGUIBase
{
public:
    enum MODE
    {
        MODE_INVALID = 0,
        MODE_MENU = 1,
        MODE_PARTS = 2,
    };
    enum CONTROL_ID
    {
        CONTROL_POS_V = 0,
        CONTROL_PARTS = 1,
        CONTROL_BUTTON = 2,
        CONTROL_TAB = 3,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum POS_V
    {
        POS_V_PARTS = 0,
        POS_V_BUTTON = 1,
        POS_V_NUM = 2,
    };
    enum PARTS_TYPE
    {
        PARTS_TYPE_TEXTURE_MARK = 0,
        PARTS_TYPE_TEXTURE_BASE = 1,
        PARTS_TYPE_COLOR_MAIN = 2,
        PARTS_TYPE_COLOR_SUB = 3,
        PARTS_TYPE_NUM = 4,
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
        INPUTEVENT_DECIDE = 67,
        INPUTEVENT_TAB_MOVE = 68,
        INPUTEVENT_PARTS_MOVE = 69,
        INPUTEVENT_PARTS_DECIDE = 70,
        INPUTEVENT_PARTS_CANCEL = 71,
    };
public:
    class MyDTI;
    class cGUIPageListPartsType;
    class cTexture;
    class cColor;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cGUIPageListPartsType : public cGUIPageList
    {
    public:
        class MyDTI;
        struct PartsParam;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct PartsParam
        {
        public:
            cGUIInstAnimation* mpINST_msg_menu;  // offset: 0x0
            cGUIObjPolygon* mpOBJ_msg_menu00_mouseover01;  // offset: 0x8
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
        cGUIPageListPartsType();
        virtual ~cGUIPageListPartsType() {}
        void setupParam(uGUIEmblemEdit* owner);
        virtual s32 getItemNum() const;  // vtable slot 7
        virtual s32 getPageItemNum() const;  // vtable slot 8
        virtual void getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const;  // vtable slot 10
    protected:
        virtual void callbackShowItem(s32 dispItemIndex, s32 itemIndex);  // vtable slot 20
        virtual void callbackHideItem(s32 dispItemIndex);  // vtable slot 21
    protected:
        nDDOUtility::cArray<PartsParam, 4> mPartsParams;  // offset: 0x48
    public:
        static MyDTI DTI;
    };
public:
    class cTexture : public MtObject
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
        cTexture();
        virtual ~cTexture();
    public:
        uGUIBase::cDupliInstNull mInst;  // offset: 0x8
        uGUIBase::cReferenceUIClanEmblem mEmblem;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    class cColor : public MtObject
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
        cColor();
        virtual ~cColor() {}
    public:
        uGUIBase::cDupliInstNull mInst;  // offset: 0x8
        cGUIInstAnimation* mpINST_fix_color;  // offset: 0x30
        cGUIObjPolygon* mpOBJ_fix_color_f_color;  // offset: 0x38
        MtColor mColor;  // offset: 0x40
        static MyDTI DTI;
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
    uGUIEmblemEdit();
    virtual ~uGUIEmblemEdit();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual s32 getSMenuCursorY();  // vtable slot 72
private:
    void initFlow();
    void setupInstances();
    void setupObjects();
    void setupRefrenceUIs();
    void setupControls();
    void resetMatrixControl(s32 partsType, s32 itemNum, s32 columnNum, s32 cursorPos);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    u32 evCtrlMove(cControl::Message* msg);
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlTabMove(cControl::Message* msg);
    u32 evCtrlPartsMove(cControl::Message* msg);
    u32 evCtrlPartsDecide(cControl::Message* msg);
    u32 evCtrlPartsCancel(cControl::Message* msg);
    void evMove();
    void evDecide();
    void evTabMove();
    void evPartsMove();
    void evPartsDecide();
    void evPartsCancel();
    void updateInit();
    void updateWait();
    void updateExit();
    void updateFocus();
    void updateEmblemLoader(f32 deltaTime);
    void initParts(s32 partsType);
    void updateParts(s32 partsType);
    void updatePartsCursor();
    void setMode(MODE mode);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    MODE mMode;  // offset: 0x8d0
    cGUIControlMgr mControlMgr;  // offset: 0x8d8
    uGUIBase::cMatrix* mpMatrixCtrl;  // offset: 0xd88
    uGUIBase::cReferenceUICloseBtn mCloseButton;  // offset: 0xd90
    uGUIBase::cReferenceUIBtnGuide mButtonGuide;  // offset: 0xde8
    uGUIBase::cReferenceUITab mTab;  // offset: 0xe80
    uGUIBase::cReferenceUIVlCursor mCursor;  // offset: 0xf30
    uGUIBase::cReferenceUIClanEmblem mEmblem;  // offset: 0xfe0
    nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2> mButtons;  // offset: 0x10e8
    cGUIInstAnimation* mpINST_cursor_list;  // offset: 0x1408
    cGUIObjNull* mpOBJ_cursor_list_Null_pointer;  // offset: 0x1410
    cGUIInstAnimation* mpINST_editbase;  // offset: 0x1418
    nDDOUtility::cArray<cGUIObjPolygon*, 9> mpOBJ_base_edit_mouseovers;  // offset: 0x1420
    nDDOUtility::cArray<cGUIObjPolygon*, 16> mpOBJ_base_color_mouseovers;  // offset: 0x1468
    cGUIPageListPartsType mPageListPartsType;  // offset: 0x14e8
    nDDOUtility::cArray<cTexture, 9> mTextures;  // offset: 0x1570
    nDDOUtility::cArray<cColor, 16> mColors;  // offset: 0x2068
public:
    static MyDTI DTI;
    static const s32 PARTS_TEXTURE_COLUMN = 3;
    static const s32 PARTS_TEXTURE_ROW = 3;
    static const s32 PARTS_TEXTURE_NUM = 9;
    static const s32 PARTS_COLOR_COLUMN = 4;
    static const s32 PARTS_COLOR_ROW = 4;
    static const s32 PARTS_COLOR_NUM = 16;
    static const u32 TAB_NUM_MAX = 8;
};

inline void* uGUIEmblemEdit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIEmblemEdit::cGUIPageListPartsType::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIEmblemEdit::cTexture::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIEmblemEdit::cTexture::cTexture() {
}

inline void* uGUIEmblemEdit::cColor::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cGUIInstance.h"

inline void uGUIEmblemEdit::setMode(uGUIEmblemEdit::MODE mode) {
    if (mMode == mode) {
        return;
    }
    const bool is_mode_menu = mode == MODE_MENU;
    if (is_mode_menu) {
        for (u32 i = CONTROL_POS_V; i < CONTROL_TAB; i++) {
            mControlMgr.enablePadControl(i);
        }
    } else {
        for (u32 i = CONTROL_POS_V; i < CONTROL_TAB; i++) {
            mControlMgr.disablePadControl(i);
        }
    }
    if (is_mode_menu) {
        mTab.setCtrlable(false);
        mControlMgr.disablePadControl(CONTROL_TAB);
        if (mpMatrixCtrl != nullptr) {
            mpMatrixCtrl->setCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    } else {
        mTab.setCtrlable(true);
        mControlMgr.enablePadControl(CONTROL_TAB);
        if (mpMatrixCtrl != nullptr) {
            mpMatrixCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mMode = mode;
}

inline uGUIEmblemEdit::cColor::cColor() : mpINST_fix_color(nullptr), mpOBJ_fix_color_f_color(nullptr), mColor(MtColor::White) {
}

inline MtAllocator* uGUIEmblemEdit::cColor::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::cColor::DTI);
}

inline void* uGUIEmblemEdit::cColor::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIEmblemEdit::cColor::DTI.::MtDTI::getID());
}

inline uGUIEmblemEdit::cGUIPageListPartsType::cGUIPageListPartsType() {
    PartsParam parts_param_init = {};
    mPartsParams.fill(parts_param_init);
}

inline MtAllocator* uGUIEmblemEdit::cGUIPageListPartsType::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::cGUIPageListPartsType::DTI);
}

inline void* uGUIEmblemEdit::cGUIPageListPartsType::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIEmblemEdit::cGUIPageListPartsType::DTI.::MtDTI::getID());
}

inline void* uGUIEmblemEdit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::DTI)->memAlloc(sz, align, ::uGUIEmblemEdit::DTI.::MtDTI::getID());
}

inline void uGUIEmblemEdit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::DTI)->memFree(p_addr);
}

inline void uGUIEmblemEdit::setupInstances() {
    this->mpINST_cursor_list = static_cast<cGUIInstAnimation*>(this->getInstance(149u, false));
    this->mpINST_editbase = static_cast<cGUIInstAnimation*>(this->getInstance(127u, false));
}

inline void uGUIEmblemEdit::evDecide() {
    if (this->mMode == static_cast<uGUIEmblemEdit::MODE>(2)) {
        return;
    }
    this->mControlMgr.::cGUIControlMgr::disablePadControl(0u);
    this->mControlMgr.::cGUIControlMgr::disablePadControl(1u);
    this->mControlMgr.::cGUIControlMgr::disablePadControl(2u);
    this->mTab.::uGUIBase::cReferenceUITab::setCtrlable(true);
    this->mControlMgr.::cGUIControlMgr::enablePadControl(3u);
    if (this->mpMatrixCtrl != nullptr) {
        this->mpMatrixCtrl->::cControl::mCtrlF = this->mpMatrixCtrl->::cControl::mCtrlF & 0xFFFFFFF7u;
    }
    this->mMode = static_cast<uGUIEmblemEdit::MODE>(2);
}

inline void uGUIEmblemEdit::cGUIPageListPartsType::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::cGUIPageListPartsType::DTI)->memFree(p_addr);
}

inline void* uGUIEmblemEdit::cTexture::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::cTexture::DTI)->memAlloc(sz, align, ::uGUIEmblemEdit::cTexture::DTI.::MtDTI::getID());
}

inline void uGUIEmblemEdit::cTexture::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::cTexture::DTI)->memFree(p_addr);
}

inline void uGUIEmblemEdit::cColor::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIEmblemEdit::cColor::DTI)->memFree(p_addr);
}
