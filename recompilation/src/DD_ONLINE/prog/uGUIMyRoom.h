#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtStlAllocator.h"
#include "../../MT/MtStlCustom.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;
class cControl;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
namespace nGUIBaseExt { struct ResInfo; }
namespace nGUIMyRoom { class cListInputEventHandler; }
namespace nGUIMyRoom { class cListItems; }
namespace nGUIMyRoom { class cPopupListInputEventHandler; }
namespace nGUIMyRoom { class cPopupListItems; }

// Declarations
class uGUIMyRoom;
class uGUIMyRoomBase;
class uGUIMyRoomPopup;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using time_t = long int;
using t64 = time_t;
using u32 = unsigned int;

class uGUIMyRoomBase : public uGUIBaseExtWindow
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
protected:
    uGUIMyRoomBase();
    virtual ~uGUIMyRoomBase();
    virtual MT_CTSTR getLoadArcTagName(u32 arcIndex) const;  // vtable slot 91
    virtual const nGUIBaseExt::ResInfo* getGuiResInfo() const;  // vtable slot 93
    virtual t64 getGuiResUpdateTime() const;  // vtable slot 94
    virtual const nGUIBaseExt::ResInfo* getGmdResInfo(u32 gmdResIndex) const;  // vtable slot 95
    virtual u32 getGmdResNum() const;  // vtable slot 96
    virtual void setupAfterLoad();  // vtable slot 100
protected:
    cGUIInstNull* mpINST_Null_main;  // offset: 0x900
    cGUIInstNull* mpINST_Null_pop;  // offset: 0x908
    cGUIControlMgr mControlMgr;  // offset: 0x910
public:
    static MyDTI DTI;
};

class uGUIMyRoomPopup : public uGUIMyRoomBase
{
public:
    enum CONTROL_ID
    {
        CONTROL_ID_BASE = 0,
        CONTROL_ID_LAYOUT = 1,
        CONTROL_ID_LIST = 2,
        CONTROL_ID_BUTTON = 3,
    };
    enum LAYOUT_ID
    {
        LAYOUT_ID_LIST = 0,
        LAYOUT_ID_BUTTON = 1,
        LAYOUT_NUM = 2,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum BUTTON_ID
    {
        BUTTON_ID_DECIDE = 0,
        BUTTON_ID_CANCEL = 1,
        BUTTON_NUM = 2,
    };
    enum INPUTEVENT
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_MOVE_LAYOUT = 68,
        INPUTEVENT_MOVE_BUTTON = 69,
        INPUTEVENT_SELECT_LIST_TOP = 70,
        INPUTEVENT_SELECT_LIST_BOTTOM = 71,
    };
public:
    class MyDTI;
    class cTitle;
    class cButtons;
    class cList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cTitle
    {
        friend class uGUIMyRoomPopup;
    public:
        cTitle();
        void setup(uGUIMyRoomPopup& owner);
        void set(MT_CTSTR title);
    private:
        cGUIObjMessage* mpOBJ_msg_poptitile_m_poptitle;  // offset: 0x0
    };
public:
    class cButtons
    {
    public:
        cButtons();
        void setup(uGUIMyRoomPopup& owner);
        void addMouseTouchList(u32 buttonId, cControl* control);
        void setFocus(u32 buttonId, bool isFocus);
    private:
        nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2> mButtons;  // offset: 0x0
    };
public:
    class cList
    {
        friend class uGUIMyRoomPopup;
    public:
        class cInfo;
        class cItem;
    public:
        using Items = nDDOUtility::cArray<uGUIMyRoomPopup::cList::cItem, 8>;
    public:
        class cInfo : public uGUIBase::cScrollListInfoBase
        {
            friend class uGUIMyRoomPopup;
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
            cInfo();
            virtual ~cInfo();
            virtual void addMouseTouchList(cControl* control, s32 pos);  // vtable slot 6
            void moveInput();
            bool moveEvent(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
            bool onDecide(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
            MT_CTSTR getString() const;
            void setString(MT_CTSTR str);
            u32 getListSize() const;
            void setListSize(u32 listSize);
            MT_CTSTR getListString(u32 listIndex) const;
            void setListString(u32 listIndex, MT_CTSTR str);
            u32 getListIndex() const;
            void setListIndex(u32 listIndex);
            uGUIMyRoomPopup::cList::cItem* getItem();
        private:
            MtString mString;  // offset: 0x28
            MtStlVector<MtString, MtStlAllocator<MtString> > mList;  // offset: 0x30
            u32 mListIndex;  // offset: 0x50
        public:
            static MyDTI DTI;
        };
    public:
        class cItem : public uGUIBase::cScrollListItemBase
        {
            friend class uGUIMyRoomPopup;
        public:
            enum MODE
            {
                MODE_CHECKBOX = 0,
                MODE_PULLDOWN = 1,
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
            cItem();
            virtual ~cItem();
            void setup(uGUIMyRoomPopup& owner, cGUIInstNull* inst_null_list03);
            void addMouseTouchList(cControl* control, s32 pos);
            void moveInput();
            bool moveEvent(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, uGUIMyRoomPopup::cList::cInfo& info, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
            bool onDecide(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, uGUIMyRoomPopup::cList::cInfo& info, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
            void setFocus(bool isFocus);
            void show(uGUIMyRoomPopup::cList::cInfo& info);
            void hide();
        private:
            void setNullPriority(u32 priority);
        private:
            MODE mMode;  // offset: 0x58
            u32 mDefaultNullPriority;  // offset: 0x5c
            cGUIInstNull* mpINST_Null_list03;  // offset: 0x60
            cGUIInstAnimation* mpInstRootCheckbox;  // offset: 0x68
            cGUIInstAnimation* mpInstRootPulldown;  // offset: 0x70
            cGUIObjMessage* mpOBJ_msg_popcheck_m_popcheck;  // offset: 0x78
            cGUIObjMessage* mpOBJ_msg_poppulldown_m_poppulldowm;  // offset: 0x80
            uGUIBase::cReferenceUICheckbox mCheckbox;  // offset: 0x88
            uGUIBase::cReferenceUIPullDown mPulldown;  // offset: 0xe0
            f32 mDefaultItemSpacing;  // offset: 0x6f0
        public:
            static MyDTI DTI;
        private:
            static const u32 PULLDOWN_VISIBLE_SIZE = 5;
            static const u32 PULLDOWN_WAKEUP_PRIORITY_PLUS = 1;
        };
    public:
        cList();
        void setup(uGUIMyRoomPopup& owner);
        bool moveInput();
        void moveEvent(uGUIMyRoomPopup& owner, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
        void onDecide(uGUIMyRoomPopup& owner, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
        void update(f32 deltaTime);
        void setItems(const nGUIMyRoom::cPopupListItems& listItems, MT_CTSTR removeString, cGUIControlMgr& controlMgr, u32 controlId, u32 parentId, s32 movePos);
        u32 getItemNum() const;
        u32 getItemIndex() const;
        void setItemIndex(u32 itemIndex, bool isImmediate);
        u32 getItemListIndex(u32 itemIndex) const;
        void setFocus(bool isFocus);
        void showItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
        void hideItem(uGUIBase::cScrollListItemBase* pItemBase);
    private:
        void resetList();
        void resetDisp();
        cInfo* getCurrentInfo();
    private:
        f32 mMaskHeight;  // offset: 0x0
        f32 mItemSpacing;  // offset: 0x4
        cInfo* mActiveInfo;  // offset: 0x8
        uGUIBase::cScrollList mScrollList;  // offset: 0x10
        Items mItems;  // offset: 0x2c0
        static const s32 DISP_ITEM_NUM_MAX = 6;
        static const s32 ITEM_NUM_MAX = 8;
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
    uGUIMyRoomPopup();
    virtual ~uGUIMyRoomPopup();
    void setTitle(MT_CTSTR title);
    void setListItems(const nGUIMyRoom::cPopupListItems& listItems);
    void setInputEventHandler(nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler);
protected:
    virtual void setupAfterLoad();  // vtable slot 100
    virtual void onMoveInput();  // vtable slot 104
    virtual void onMoveEvent();  // vtable slot 105
    virtual void onShow();  // vtable slot 106
    virtual void onHide();  // vtable slot 107
    virtual void onUpdateShow();  // vtable slot 110
private:
    void setupRefrences();
    void setupControls();
    u32 evCtrlDecide(cControl::Message* msg);
    void evDecide();
    u32 evCtrlCancel(cControl::Message* msg);
    void evCancel();
    u32 evCtrlMoveLayout(cControl::Message* msg);
    void evMoveLayout();
    u32 evCtrlMoveButton(cControl::Message* msg);
    void evMoveButton();
    u32 evCtrlButtonMouseDecide(cControl::Message* msg);
    void evSelectListTop();
    void evSelectListBottom();
    void evMoveCursor();
    bool evCtrlScrollList(cControl::Message* msg);
    void updateFocus();
    void showListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
private:
    nGUIMyRoom::cPopupListInputEventHandler* mPopupListInputEventHandler;  // offset: 0xdc0
    u32 mFocusUpdateDelayFrame;  // offset: 0xdc8
    cTitle mTitle;  // offset: 0xdd0
    cButtons mButtons;  // offset: 0xdd8
    cList mList;  // offset: 0x1100
public:
    static MyDTI DTI;
};

class uGUIMyRoom : public uGUIMyRoomBase
{
public:
    enum CONTROL_ID
    {
        CONTROL_ID_BASE = 0,
        CONTROL_ID_LIST = 1,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum INPUTEVENT
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
    };
public:
    class MyDTI;
    class cTitle;
    class cPartnerPawnInfo;
    class cList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cTitle
    {
    public:
        cTitle();
        void setup(uGUIMyRoom& owner);
    private:
        cGUIObjMessage* mpOBJ_msg_title_m_title00;  // offset: 0x0
        cGUIObjMessage* mpOBJ_msg_title_m_title01;  // offset: 0x8
    };
public:
    class cPartnerPawnInfo
    {
    public:
        cPartnerPawnInfo();
        void setup(uGUIMyRoom& owner);
        void setName(MT_CTSTR name);
        void setJob(u32 jobId);
        void setJobLevel(u32 jobLevel);
        void setCraftLevel(u32 craftLevel);
    private:
        cGUIObjMessage* mpOBJ_window_m_membername;  // offset: 0x0
        cGUIObjMessage* mpOBJ_window_m_lvnum00;  // offset: 0x8
        cGUIObjMessage* mpOBJ_window_m_lvnum01;  // offset: 0x10
        uGUIBase::cReferenceUIIconJob mIconJob;  // offset: 0x18
        uGUIBase::cReferenceUIIconCraftLv mIconCraftLv;  // offset: 0x70
    };
public:
    class cList
    {
        friend class uGUIMyRoom;
    public:
        class cItem;
        class cInfo;
    public:
        using Items = nDDOUtility::cArray<uGUIMyRoom::cList::cItem, 9>;
    public:
        class cItem : public uGUIBase::cScrollListItemBase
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
            cItem();
            virtual ~cItem() {}
            void setup(uGUIMyRoom& owner, cGUIInstNull* inst_null_list01);
            void show(uGUIMyRoom::cList::cInfo& info);
            void hide();
        private:
            cGUIInstNull* mpINST_Null_list01;  // offset: 0x58
            cGUIObjMessage* mpOBJ_msg_list_m_list;  // offset: 0x60
        public:
            static MyDTI DTI;
        };
    public:
        class cInfo : public uGUIBase::cScrollListInfoBase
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
            cInfo();
            virtual ~cInfo();
            MT_CTSTR getString() const;
            void setString(MT_CTSTR str);
        private:
            MtString mString;  // offset: 0x28
        public:
            static MyDTI DTI;
        };
    public:
        cList();
        void setup(uGUIMyRoom& owner);
        void moveEvent();
        void update(f32 deltaTime);
        void setItems(const nGUIMyRoom::cListItems& listItems, cGUIControlMgr& controlMgr, u32 controlId, u32 categoryId);
        u32 getItemIndex() const;
        bool isItemDisable(u32 itemIndex) const;
        void showItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
        void hideItem(uGUIBase::cScrollListItemBase* pItemBase);
    private:
        void reset();
    private:
        f32 mMaskHeight;  // offset: 0x0
        f32 mItemSpacing;  // offset: 0x4
        uGUIBase::cScrollList mScrollList;  // offset: 0x10
        Items mItems;  // offset: 0x2c0
        static const s32 DISP_ITEM_NUM_MAX = 7;
        static const s32 ITEM_NUM_MAX = 9;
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
    uGUIMyRoom();
    virtual ~uGUIMyRoom();
    void setPawnInfo(MT_CTSTR name, u32 jobId, u32 jobLevel, u32 craftLevel);
    void setListItems(const nGUIMyRoom::cListItems& listItems);
    void setInputEventHandler(nGUIMyRoom::cListInputEventHandler* listInputEventHandler);
    u32 getItemIndex() const;
protected:
    virtual void setupAfterLoad();  // vtable slot 100
    virtual void onMoveInput();  // vtable slot 104
    virtual void onMoveEvent();  // vtable slot 105
    virtual void onShow();  // vtable slot 106
    virtual void onHide();  // vtable slot 107
    virtual void onUpdateShow();  // vtable slot 110
private:
    void setupRefrences();
    void setupControls();
    u32 evCtrlDecide(cControl::Message* msg);
    void evDecide();
    u32 evCtrlCancel(cControl::Message* msg);
    void evCancel();
    void evMoveCursor();
    bool evCtrlScrollList(cControl::Message* msg);
    void showListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
private:
    nGUIMyRoom::cListInputEventHandler* mListInputEventHandler;  // offset: 0xdc0
    uGUIBase::cReferenceUICloseBtn mCloseButton;  // offset: 0xdc8
    uGUIBase::cReferenceUIBtnGuide mButtonGuide;  // offset: 0xe20
    cTitle mTitle;  // offset: 0xeb8
    cPartnerPawnInfo mPartnerPawnInfo;  // offset: 0xec8
    cList mList;  // offset: 0xf90
public:
    static MyDTI DTI;
};

inline void* uGUIMyRoom::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIMyRoom::cList::cItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIMyRoom::cList::cItem::cItem() {
    this->mpOBJ_msg_list_m_list = nullptr;
    this->mpINST_Null_list01 = nullptr;
}

inline void* uGUIMyRoom::cList::cInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIMyRoom::cList::cInfo::cInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
}

inline uGUIMyRoom::cList::cInfo::~cInfo() {
}

inline void* uGUIMyRoomBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIMyRoomPopup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIMyRoomPopup::cTitle::cTitle() {
    this->mpOBJ_msg_poptitile_m_poptitle = nullptr;
}

inline void* uGUIMyRoomPopup::cList::cInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIMyRoomPopup::cList::cInfo::~cInfo() {
}

inline u32 uGUIMyRoomPopup::cList::cInfo::getListIndex() const {
    return this->mListIndex;
}

inline void* uGUIMyRoomPopup::cList::cItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIMyRoomPopup::cList::cItem::cItem() : mpOBJ_msg_poppulldown_m_poppulldowm(static_cast<cGUIObjMessage*>(nullptr)), mpOBJ_msg_popcheck_m_popcheck(static_cast<cGUIObjMessage*>(nullptr)), mpInstRootPulldown(static_cast<cGUIInstAnimation*>(nullptr)), mpInstRootCheckbox(static_cast<cGUIInstAnimation*>(nullptr)), mpINST_Null_list03(static_cast<cGUIInstNull*>(nullptr)), mMode(static_cast<uGUIMyRoomPopup::cList::cItem::MODE>(0)), mDefaultNullPriority(0u) {
    this->mDefaultItemSpacing = 0.0f;
}

inline uGUIMyRoomPopup::cList::cItem::~cItem() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "nGUIMyRoom.h"

inline void uGUIMyRoom::evCancel() {
    if (mListInputEventHandler != nullptr) {
        mListInputEventHandler->onListInputEventCancel(*this);
    }
}

inline void uGUIMyRoom::evDecide() {
    const u32 item_index = mList.getItemIndex();
    if (!mList.isItemDisable(item_index)) {
        if (mListInputEventHandler != nullptr) {
            mListInputEventHandler->onListInputEventDecide(*this, item_index);
        }
    } else {
        const MT_CTSTR no_furniture_message = getGMDMsg(5, 0);
        if (no_furniture_message != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(no_furniture_message, 1, nullptr, nullptr, 0, 0, true);
        }
    }
}

inline void uGUIMyRoom::evMoveCursor() {
    if (mListInputEventHandler != nullptr) {
        const u32 item_index = mControlMgr.getCurrentPos(CONTROL_ID_LIST);
        mListInputEventHandler->onListInputEventSelect(*this, item_index);
    }
}

inline void uGUIMyRoom::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_HLIST, 0, 0, 1, 0);
    mControlMgr.setEvent(0, &uGUIMyRoom::evCtrlDecide, nGUIExt::TRG_DECIDE, this);
    mControlMgr.setEvent(0, &uGUIMyRoom::evCtrlCancel, nGUIExt::TRG_CANCEL, this);
}

inline u32 uGUIMyRoom::cList::getItemIndex() const {
    return mScrollList.getCurrentPos();
}

inline bool uGUIMyRoom::cList::isItemDisable(u32 itemIndex) const {
    bool is_item_disable = false;
    const u32 info_index = itemIndex;
    const cInfo* const info = static_cast<cInfo*>(const_cast<uGUIBase::cScrollList&>(mScrollList).getInfo(info_index));
    if (info != nullptr) {
        is_item_disable = info->mIsDisable;
    }
    return is_item_disable;
}

inline void uGUIMyRoom::cList::moveEvent() {
    mScrollList.moveEvent();
}

inline void uGUIMyRoom::cList::reset() {
    mScrollList.setupList(mMaskHeight, mMaskHeight, 0.0f, mMaskHeight, 0, 0.0f, true);
}

inline void uGUIMyRoom::cList::showItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    cItem* const item = static_cast<cItem*>(pItemBase);
    cInfo* const info = static_cast<cInfo*>(pInfoBase);
    if (item != nullptr && info != nullptr) {
        item->show(*info);
    }
}

inline MtAllocator* uGUIMyRoom::cList::cInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::cList::cInfo::DTI);
}

inline MT_CTSTR uGUIMyRoom::cList::cInfo::getString() const {
    return mString;
}

inline void uGUIMyRoom::cList::cInfo::setString(MT_CTSTR str) {
    mString = str;
}

inline void uGUIMyRoom::cList::cItem::hide() {
    if (mpINST_Null_list01 != nullptr) {
        mpINST_Null_list01->setVisible(false);
    }
}

inline void uGUIMyRoom::cList::cItem::show(uGUIMyRoom::cList::cInfo& info) {
    const MT_CTSTR str = info.getString();
    cGUIUtility::setMessage(mpOBJ_msg_list_m_list, str);
    cGUIUtility::setPosY(mpINST_Null_list01, info.mTopPos);
    cGUIUtility::setVisible(mpINST_Null_list01, true);
}

inline uGUIMyRoom::cPartnerPawnInfo::cPartnerPawnInfo() : mpOBJ_window_m_membername(nullptr), mpOBJ_window_m_lvnum00(nullptr), mpOBJ_window_m_lvnum01(nullptr) {
}

inline void uGUIMyRoom::cTitle::setup(uGUIMyRoom& owner) {
    owner.setObjectMessageFromId(16, 2, owner.getGMDMsg(0, 0), 0, false);
    owner.setObjectMessageFromId(16, 12, owner.getGMDMsg(1, 0), 0, false);
}

inline void* uGUIMyRoomBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoomBase::DTI)->memAlloc(sz, align, ::uGUIMyRoomBase::DTI.::MtDTI::getID());
}

inline uGUIMyRoomBase::uGUIMyRoomBase() : uGUIBaseExtWindow(1u, false), mpINST_Null_main(nullptr), mpINST_Null_pop(nullptr) {
    setEndType(ENDTYPE_KILL);
}

inline void uGUIMyRoomPopup::evCancel() {
    if (mPopupListInputEventHandler != nullptr) {
        mPopupListInputEventHandler->onPopupListInputEventCancel(*this);
    }
}

inline void uGUIMyRoomPopup::evMoveCursor() {
    if (mPopupListInputEventHandler != nullptr) {
        const u32 item_index = mControlMgr.getCurrentPos(CONTROL_ID_LIST);
        const u32 item_list_index = mList.getItemListIndex(item_index);
        mPopupListInputEventHandler->onPopupListInputEventSelect(*this, item_index, item_list_index);
    }
}

inline void uGUIMyRoomPopup::evSelectListBottom() {
    u32 last_item_index = 0;
    const u32 item_num = mList.getItemNum();
    if (item_num > 0) {
        last_item_index = item_num - 1;
    }
    mList.setItemIndex(last_item_index, true);
    evMoveCursor();
}

inline void uGUIMyRoomPopup::evSelectListTop() {
    mList.setItemIndex(0, true);
    evMoveCursor();
}

inline void uGUIMyRoomPopup::cButtons::addMouseTouchList(u32 buttonId, cControl* control) {
    mButtons[buttonId].addMouseTouchList(control, buttonId, LAYOUT_ID_BUTTON, true);
}

inline uGUIMyRoomPopup::cButtons::cButtons() {
    // unproven
}

inline void uGUIMyRoomPopup::cButtons::setFocus(u32 buttonId, bool isFocus) {
    if (buttonId >= BUTTON_NUM) {
        return;
    }
    uGUIBase::cReferenceUIButton& button = mButtons[buttonId];
    button.setFocus(isFocus);
}

inline void uGUIMyRoomPopup::cButtons::setup(uGUIMyRoomPopup& owner) {
    struct ButtonParam {
        u32 mInstId;
        MT_CTSTR mString;
    };
    const ButtonParam button_params[] = {
        {0x170u, owner.getGMDMsg(4u, 0u)},
        {0x16fu, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u)},
    };
    for (u32 i = 0; i < 2; i++) {
        const ButtonParam& button_param = button_params[i];
        cGUIInstAnimation* inst_msg_btn;
        inst_msg_btn = static_cast<cGUIInstAnimation*>(owner.getInstance(button_param.mInstId, false));
        if (inst_msg_btn != nullptr) {
            uGUIBase::cReferenceUIButton& button = mButtons[i];
            button.setup(&owner, inst_msg_btn, button_param.mString, -1.0f);
        }
    }
}

inline uGUIMyRoomPopup::cList::cList() : mMaskHeight(0.0f), mItemSpacing(0.0f), mActiveInfo(nullptr) {
}

inline uGUIMyRoomPopup::cList::cInfo* uGUIMyRoomPopup::cList::getCurrentInfo() {
    const s32 t0 = mScrollList.getCurrentPos();
    return static_cast<cInfo*>(mScrollList.getInfo(t0));
}

inline u32 uGUIMyRoomPopup::cList::getItemIndex() const {
    return mScrollList.getCurrentPos();
}

inline u32 uGUIMyRoomPopup::cList::getItemListIndex(u32 itemIndex) const {
    u32 item_list_index = 0;
    const cInfo* const info = static_cast<const cInfo*>(const_cast<uGUIBase::cScrollList&>(mScrollList).getInfo(itemIndex));
    if (info != nullptr) {
        item_list_index = info->getListIndex();
    }
    return item_list_index;
}

inline u32 uGUIMyRoomPopup::cList::getItemNum() const {
    return mScrollList.length();
}

inline void uGUIMyRoomPopup::cList::moveEvent(uGUIMyRoomPopup& owner, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    cInfo* const active_item = mActiveInfo;
    if (active_item != nullptr) {
        if (!active_item->moveEvent(owner, *this, popupListInputEventHandler)) {
            mActiveInfo = nullptr;
        }
    }
    mScrollList.moveEvent();
}

inline void uGUIMyRoomPopup::cList::onDecide(uGUIMyRoomPopup& owner, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    cInfo* t0 = getCurrentInfo();
    if (t0 != nullptr) {
        if (t0->onDecide(owner, *this, popupListInputEventHandler)) {
            mActiveInfo = t0;
        }
    }
}

inline void uGUIMyRoomPopup::cList::resetList() {
    mScrollList.setupList(mMaskHeight, mMaskHeight, 0.0f, mMaskHeight, 0, 0.0f, true);
}

inline void uGUIMyRoomPopup::cList::setFocus(bool isFocus) {
    cItem* const item = static_cast<cItem*>(mScrollList.getCurrentItem());
    if (item != nullptr) {
        item->setFocus(isFocus);
    }
}

inline void uGUIMyRoomPopup::cList::setItemIndex(u32 itemIndex, bool isImmediate) {
    mScrollList.setCurrentPos(itemIndex);
    mScrollList.setListPos(isImmediate);
}

inline uGUIMyRoomPopup::cList::cInfo::cInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f), mListIndex(0u) {
}

inline MtAllocator* uGUIMyRoomPopup::cList::cInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoomPopup::cList::cInfo::DTI);
}

inline uGUIMyRoomPopup::cList::cItem* uGUIMyRoomPopup::cList::cInfo::getItem() {
    return static_cast<cItem*>(mpItem);
}

inline u32 uGUIMyRoomPopup::cList::cInfo::getListSize() const {
    return static_cast<u32>(mList.size());
}

inline MT_CTSTR uGUIMyRoomPopup::cList::cInfo::getListString(u32 listIndex) const {
    MT_CTSTR str = "";
    if (listIndex < mList.size()) {
        str = mList[listIndex];
    }
    return str;
}

inline MT_CTSTR uGUIMyRoomPopup::cList::cInfo::getString() const {
    return mString;
}

inline bool uGUIMyRoomPopup::cList::cInfo::moveEvent(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    bool is_item_active = false;
    cItem* const item = getItem();
    if (item != nullptr) {
        is_item_active = item->moveEvent(owner, list, *this, popupListInputEventHandler);
    }
    return is_item_active;
}

inline bool uGUIMyRoomPopup::cList::cInfo::onDecide(uGUIMyRoomPopup& owner, uGUIMyRoomPopup::cList& list, nGUIMyRoom::cPopupListInputEventHandler* popupListInputEventHandler) {
    bool is_item_activate = false;
    cItem* t0 = getItem();
    if (t0 != nullptr) {
        is_item_activate = t0->onDecide(owner, list, *this, popupListInputEventHandler);
    }
    return is_item_activate;
}

inline void* uGUIMyRoomPopup::cList::cInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIMyRoomPopup::cList::cInfo::DTI.getID());
}

inline void uGUIMyRoomPopup::cList::cInfo::setListIndex(u32 listIndex) {
    mListIndex = listIndex;
}

inline void uGUIMyRoomPopup::cList::cInfo::setString(MT_CTSTR str) {
    mString = str;
}

inline void uGUIMyRoomPopup::cList::cItem::setFocus(bool isFocus) {
    switch (mMode) {
    case MODE_CHECKBOX:
        mCheckbox.setFocus(isFocus);
        break;
    case MODE_PULLDOWN:
        mPulldown.setFocus(isFocus);
        break;
    default:
        break;
    }
}

inline void uGUIMyRoomPopup::cList::cItem::setNullPriority(u32 priority) {
    if (mpINST_Null_list03 != nullptr) {
        mpINST_Null_list03->setPriority(priority);
    }
}

inline void uGUIMyRoomPopup::cTitle::setup(uGUIMyRoomPopup& owner) {
    mpOBJ_msg_poptitile_m_poptitle = static_cast<cGUIObjMessage*>(owner.getObjectFromId(0x15fu, 2u));
}

inline MtAllocator* uGUIMyRoom::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::DTI);
}

inline void uGUIMyRoom::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::DTI)->memFree(p_addr);
}

inline void uGUIMyRoom::setupRefrences() {
    this->mCloseButton.::uGUIBase::cReferenceUICloseBtn::setup(static_cast<uGUIBase*>(this), this->getInstance(262u, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&::uGUIMyRoom::evCtrlCancel));
    this->mButtonGuide.::uGUIBase::cReferenceUIBtnGuide::setup(static_cast<uGUIBase*>(this), this->getInstance(319u, false), 0.0f);
}

inline void* uGUIMyRoom::cList::cItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::cList::cItem::DTI)->memAlloc(sz, align, ::uGUIMyRoom::cList::cItem::DTI.::MtDTI::getID());
}

inline void uGUIMyRoom::cList::cItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::cList::cItem::DTI)->memFree(p_addr);
}

inline void* uGUIMyRoom::cList::cInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::cList::cInfo::DTI)->memAlloc(sz, align, ::uGUIMyRoom::cList::cInfo::DTI.::MtDTI::getID());
}

inline void uGUIMyRoom::cList::cInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoom::cList::cInfo::DTI)->memFree(p_addr);
}

inline void uGUIMyRoomBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoomBase::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIMyRoomPopup::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoomPopup::DTI);
}

inline void uGUIMyRoomPopup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoomPopup::DTI)->memFree(p_addr);
}

inline void uGUIMyRoomPopup::cList::resetDisp() {
    this->mScrollList.::uGUIBase::cScrollList::setupList(this->mMaskHeight, this->mMaskHeight, false);
    this->mScrollList.::uGUIBase::cScrollCtrl::setSliderPos(this->mScrollList.::uGUIBase::cScrollCtrl::getSliderPos(), true);
    this->mScrollList.::uGUIBase::cScrollList::setListPos(true);
}

inline void uGUIMyRoomPopup::cList::cInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoomPopup::cList::cInfo::DTI)->memFree(p_addr);
}

inline void* uGUIMyRoomPopup::cList::cItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIMyRoomPopup::cList::cItem::DTI)->memAlloc(sz, align, ::uGUIMyRoomPopup::cList::cItem::DTI.::MtDTI::getID());
}

inline void uGUIMyRoomPopup::cList::cItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIMyRoomPopup::cList::cItem::DTI)->memFree(p_addr);
}
