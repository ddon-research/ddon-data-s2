#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "cGUIPageList.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"

// Forward declarations
class CDataCharacterName;
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObject;
class rGUI;

// Declarations
class uGUIClanList;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uGUIClanList : public uGUIBase
{
public:
    enum MODE
    {
        MODE_LIST_WAIT = 0,
        MODE_LIST_NONE = 1,
        MODE_LIST_DISP = 2,
        MODE_NUM = 3,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum CONTROL_ID
    {
        CONTROL_TAB = 0,
        CONTROL_LIST = 1,
        CONTROL_PAGE = 2,
    };
    enum
    {
        INPUTEVENT_TAB_MOVE = 66,
    };
public:
    class MyDTI;
    struct cListItem;
    class cListDelegateJoinReq;
    class cListDelegate;
    class cListDelegateInvite;
    class cListDelegateApply;
    class cListDelegateInvited;
    class cListDelegateDirectInvited;
    class cList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct cListItem
    {
    public:
        cListItem();
        void setup(uGUIClanList* owner, cGUIInstNull* inst_null_list, f32 y);
        void init();
        void setCharacterInfo(const CDataCharacterName& characterName, u64 date);
        void setClanInfo(MT_CTSTR clanName, u64 date);
    private:
        void setCharacterName(const CDataCharacterName& characterName);
        void setClanName(MT_CTSTR clanName);
        void setDate(u64 date);
    public:
        uGUIClanList* mOwner;  // offset: 0x0
        cGUIInstNull* mpINST_Null_list;  // offset: 0x8
        cGUIInstAnimation* mpINST_msg_list;  // offset: 0x10
        cGUIObjMessage* mpOBJ_msg_list_m_name;  // offset: 0x18
        cGUIObjMessage* mpOBJ_msg_list_m_clan;  // offset: 0x20
        cGUIObjMessage* mpOBJ_msg_list_m_day;  // offset: 0x28
        cGUIObjPolygon* mpOBJ_msg_list_mouseover;  // offset: 0x30
    };
public:
    class cListDelegate
    {
    protected:
        cListDelegate();
        virtual ~cListDelegate() {}
    public:
        virtual s32 getItemNum() const = 0;  // vtable slot 2
        virtual void setListItem(uGUIClanList::cListItem&, s32) = 0;  // vtable slot 3
        s32 getItemIndex() const;
        void setItemIndex(s32 itemIndex);
    protected:
        s32 mItemIndex;  // offset: 0x8
    };
public:
    class cListDelegateInvite : public uGUIClanList::cListDelegate
    {
    public:
        cListDelegateInvite();
        virtual ~cListDelegateInvite() {}
        virtual s32 getItemNum() const;  // vtable slot 2
        virtual void setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex);  // vtable slot 3
    };
public:
    class cListDelegateApply : public uGUIClanList::cListDelegate
    {
    public:
        cListDelegateApply();
        virtual ~cListDelegateApply() {}
        virtual s32 getItemNum() const;  // vtable slot 2
        virtual void setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex);  // vtable slot 3
    };
public:
    class cListDelegateInvited : public uGUIClanList::cListDelegate
    {
    public:
        cListDelegateInvited();
        virtual ~cListDelegateInvited() {}
        virtual s32 getItemNum() const;  // vtable slot 2
        virtual void setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex);  // vtable slot 3
    };
public:
    class cListDelegateDirectInvited : public uGUIClanList::cListDelegate
    {
    public:
        cListDelegateDirectInvited();
        virtual ~cListDelegateDirectInvited() {}
        virtual s32 getItemNum() const;  // vtable slot 2
        virtual void setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex);  // vtable slot 3
    };
public:
    class cList : public cGUIPageList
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
        cList();
        virtual ~cList() {}
        void setDelegate(uGUIClanList::cListDelegate* listDelegate);
        uGUIClanList::cListDelegate* getDelegate() const;
        virtual s32 getItemNum() const;  // vtable slot 7
        virtual s32 getPageItemNum() const;  // vtable slot 8
        virtual void getMouseCollision(cGUIInstance* & instance, cGUIObject* & object, s32 dispItemIndex) const;  // vtable slot 10
    protected:
        virtual void callbackShowItem(s32 dispItemIndex, s32 itemIndex);  // vtable slot 20
        virtual void callbackHideItem(s32 dispItemIndex);  // vtable slot 21
    protected:
        uGUIClanList::cListDelegate* mpListDelegate;  // offset: 0x48
    public:
        static MyDTI DTI;
    };
public:
    class cListDelegateJoinReq : public uGUIClanList::cListDelegate
    {
    public:
        cListDelegateJoinReq();
        virtual ~cListDelegateJoinReq() {}
        virtual s32 getItemNum() const;  // vtable slot 2
        virtual void setListItem(uGUIClanList::cListItem& listItem, s32 itemIndex);  // vtable slot 3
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
    uGUIClanList();
    virtual ~uGUIClanList();
    void addTab(s32 tabId);
    void initTab(s32 tabId);
protected:
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
private:
    virtual s32 getSMenuCursorX();  // vtable slot 70
    virtual s32 getSMenuCursorY();  // vtable slot 72
    virtual s32 getSMenuTab();  // vtable slot 74
    void initFlow();
    void setupInstances();
    void setupObjects();
    void setupRefrenceUIs();
    void setupControls();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    u32 evCtrlTabMove(cControl::Message* msg);
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    void evTabMove();
    void updateInit();
    void updateWait();
    void updateExit();
    void initMode();
    void updateMode(bool isTabChanged);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    nDDOUtility::cArray<int, 5> mTabIds;  // offset: 0x8d0
    s32 mTabNum;  // offset: 0x8e4
    s32 mInitTabIndex;  // offset: 0x8e8
    MODE mMode;  // offset: 0x8ec
    cGUIControlMgr mControlMgr;  // offset: 0x8f0
    cGUIInstAnimation* mpINST_msg_list;  // offset: 0xda0
    cGUIObjMessage* mpOBJ_msg_nolist_m_nolist;  // offset: 0xda8
    uGUIBase::cReferenceUICloseBtn mCloseButton;  // offset: 0xdb0
    uGUIBase::cReferenceUIBtnGuide mButtonGuide;  // offset: 0xe08
    uGUIBase::cReferenceUITab mTab;  // offset: 0xea0
    uGUIBase::cReferenceUIVlCursor mCursor;  // offset: 0xf50
    uGUIBase::cReferenceUINumPager mNumPager;  // offset: 0x1000
    nDDOUtility::cArray<cListItem, 11> mListItems;  // offset: 0x10a8
    cListDelegateJoinReq mListDelegateJoinReq;  // offset: 0x1310
    cListDelegateInvite mListDelegateInvite;  // offset: 0x1320
    cListDelegateApply mListDelegateApply;  // offset: 0x1330
    cListDelegateInvited mListDelegateInvited;  // offset: 0x1340
    cListDelegateDirectInvited mListDelegateDirectInvited;  // offset: 0x1350
    cList mList;  // offset: 0x1360
public:
    static MyDTI DTI;
    static const s32 LIST_DISP_NUM = 11;
};

inline void* uGUIClanList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanList::cListDelegate::cListDelegate() {
    this->mItemIndex = 0;
}

inline void* uGUIClanList::cList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanList::cList::cList() {
    this->mpListDelegate = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cGUIInstance.h"

inline void uGUIClanList::evTabMove() {
    const s32 tab_index = mControlMgr.getCurrentPos(CONTROL_TAB);
    mTab.setFocus(tab_index, true, true);
    updateMode(true);
}

inline uGUIClanList::cListDelegateApply::cListDelegateApply() {
    // unproven
}

inline uGUIClanList::cListDelegateDirectInvited::cListDelegateDirectInvited() {
    // unproven
}

inline uGUIClanList::cListDelegateInvite::cListDelegateInvite() {
    // unproven
}

inline uGUIClanList::cListDelegateInvited::cListDelegateInvited() {
    // unproven
}

inline uGUIClanList::cListDelegateJoinReq::cListDelegateJoinReq() {
    // unproven
}

inline uGUIClanList::cListItem::cListItem() : mOwner(nullptr), mpINST_Null_list(nullptr), mpINST_msg_list(nullptr), mpOBJ_msg_list_m_name(nullptr), mpOBJ_msg_list_m_clan(nullptr), mpOBJ_msg_list_m_day(nullptr), mpOBJ_msg_list_mouseover(nullptr) {
}

inline void uGUIClanList::cListItem::init() {
    if (mOwner == nullptr) {
        return;
    }
    const u32 seq_id = cGUIUtility::getSequenceId(mOwner->mpINST_msg_list);
    cGUIUtility::setSequenceId(mpINST_msg_list, seq_id, false);
}

inline void uGUIClanList::cListItem::setCharacterInfo(const CDataCharacterName& characterName, u64 date) {
    setCharacterName(characterName);
    setDate(date);
}

inline void uGUIClanList::cListItem::setClanName(MT_CTSTR clanName) {
    if (mOwner != nullptr) {
        mOwner->setObjectMessage(mpOBJ_msg_list_m_clan, clanName, 0, false);
    }
}

inline void uGUIClanList::cListItem::setDate(u64 date) {
    if (mOwner != nullptr) {
        MtString date_str;
        if (date != 0) {
            cGUIUtility::makeDateString(date, date_str);
        }
        mOwner->setObjectMessage(mpOBJ_msg_list_m_day, date_str.ptr(), 0, false);
    }
}

inline MtAllocator* uGUIClanList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanList::DTI);
}

inline void uGUIClanList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanList::DTI)->memFree(p_addr);
}

inline void uGUIClanList::setupInstances() {
    this->mpINST_msg_list = static_cast<cGUIInstAnimation*>(this->getInstance(31u, false));
}

inline void* uGUIClanList::cList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanList::cList::DTI)->memAlloc(sz, align, ::uGUIClanList::cList::DTI.::MtDTI::getID());
}

inline void uGUIClanList::cList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanList::cList::DTI)->memFree(p_addr);
}
