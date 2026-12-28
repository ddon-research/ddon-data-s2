#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "nDDOUtility.h"
#include "nGUIKeyConfig.h"
#include "uGUIBase.h"
#include "uGUIBaseExt.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtRect;
class MtString;
class MtVector2;
class cControl;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObjTexture;
namespace nGUIBaseExt { struct ResInfo; }
namespace nGUIKeyConfig { struct Key; }
namespace nGUIKeyConfig { class cCategoryListItems; }
namespace nGUIKeyConfig { class cInputEventHandler; }
namespace nGUIKeyConfig { class cKeyListItems; }
class rGUIMessage;
class rKeyConfigTextTable;

// Declarations
struct ButtonParam;
struct ControlModeParam;
class uGUIKeyConfig;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
namespace nGUIKeyConfig { using CategoryName = MtStringEx<44>; }
namespace nGUIKeyConfig { using KeyDetail = MtString; }
namespace nGUIKeyConfig { using KeyGroupName = MtString; }
using s32 = int;
using size_t = _Sizet;
using time_t = long int;
using t64 = time_t;
using u32 = unsigned int;

struct ButtonParam
{
public:
    u32 mInstId;  // offset: 0x0
    MT_CTSTR mString;  // offset: 0x8
};

class uGUIKeyConfig : public uGUIBaseExtWindow
{
public:
    enum MODE
    {
        MODE_LEFT = 0,
        MODE_RIGHT = 1,
        MODE_INPUT = 2,
        MODE_WAIT = 3,
    };
    enum CONTROL_ID
    {
        CONTROL_ID_BASE = 0,
        CONTROL_ID_CATEGORY = 1,
        CONTROL_ID_LAYOUT = 2,
        CONTROL_ID_PULLDOWN = 3,
        CONTROL_ID_KEY_LIST = 4,
        CONTROL_ID_BUTTON = 5,
        CONTROL_NUM = 6,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum LAYOUT_INDEX
    {
        LAYOUT_PULLDOWN = 0,
        LAYOUT_KEY_LIST = 1,
        LAYOUT_BUTTON = 2,
        LAYOUT_NUM = 3,
    };
    enum GMD_INDEX
    {
        GMD_DEFAULT = 0,
        GMD_GROUP = 1,
        GMD_DETAIL = 2,
    };
    enum RES_INDEX
    {
        RES_TEXTTABLE = 0,
    };
    enum BUTTON_INDEX
    {
        BUTTON_INITIALIZE = 0,
        BUTTON_BLANK_ALL = 1,
        BUTTON_UNDO = 2,
        BUTTON_CLOSE = 3,
        BUTTON_NUM = 4,
    };
    enum INPUTEVENT
    {
        INPUTEVENT_CLOSE = 66,
        INPUTEVENT_DECIDE = 67,
        INPUTEVENT_CANCEL = 68,
        INPUTEVENT_SUBMENU_KEY_LIST = 69,
        INPUTEVENT_LAYOUT_MOVE = 70,
        INPUTEVENT_LAYOUT_MOVE_TO_KEY_LIST_TOP = 71,
        INPUTEVENT_LAYOUT_MOVE_TO_KEY_LIST_BOTTOM = 72,
        INPUTEVENT_BUTTON_MOVE = 73,
    };
public:
    class MyDTI;
    class cButtons;
    class cCategoryItem;
    class cCategoryInfo;
    class cCategoryList;
    class cList;
    class cKeySettingItem;
    class cKeyItem;
    class cKeyInfo;
    class cKeyList;
    class cKeySettingInfo;
    class KeyHistory;
    struct KeyHistoryParam;
public:
    using CategoryItems = nDDOUtility::cArray<uGUIKeyConfig::cCategoryItem, 22>;
    using KeySettingItems = nDDOUtility::cArray<uGUIKeyConfig::cKeySettingItem, 12>;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cButtons
    {
        friend class uGUIKeyConfig;
    public:
        cButtons();
        void setup(uGUIKeyConfig& owner);
        void addMouseTouchList(u32 index, cControl* control);
        void setFocus(u32 index, bool isFocus);
        void setEnable(u32 index, bool isEnable);
    private:
        nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 4> mArray;  // offset: 0x0
    };
public:
    class cCategoryItem : public uGUIBase::cScrollListItemBase
    {
        friend class uGUIKeyConfig;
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
        cCategoryItem();
        virtual ~cCategoryItem() {}
        void setup(uGUIKeyConfig& owner, cGUIInstNull* inst_null_list);
        void show(uGUIKeyConfig::cCategoryInfo& info);
        void hide();
        void setName(MT_CTSTR name);
        void setState(nGUIKeyConfig::CATEGORY_STATE state);
    private:
        cGUIInstNull* mpINST_Null_list;  // offset: 0x58
        cGUIObjMessage* mpOBJ_msg_list_m_txt;  // offset: 0x60
        cGUIObjTexture* mpOBJ_fix_check_f_check;  // offset: 0x68
    public:
        static MyDTI DTI;
    };
public:
    class cCategoryInfo : public uGUIBase::cScrollListInfoBase
    {
        friend class uGUIKeyConfig;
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
        cCategoryInfo();
        virtual ~cCategoryInfo() {}
        MT_CTSTR getName() const;
        void setName(MT_CTSTR name);
        nGUIKeyConfig::CATEGORY_STATE getState() const;
        void setState(nGUIKeyConfig::CATEGORY_STATE state);
    private:
        nGUIKeyConfig::CategoryName mName;  // offset: 0x28
        nGUIKeyConfig::CATEGORY_STATE mState;  // offset: 0x58
    public:
        static MyDTI DTI;
    };
public:
    class cList
    {
        friend class uGUIKeyConfig;
    public:
        cList();
        virtual ~cList();
        uGUIBase::cScrollList& refScrollList();
        const uGUIBase::cScrollList& refScrollList() const;
        bool moveEvent();
        void update(f32 deltaTime);
        virtual void reset(s32 currentPos);  // vtable slot 2
        void setFocus(bool isFocus);
        bool isFocus() const;
    protected:
        virtual void applyFocusToScrollList(bool isFocus);  // vtable slot 3
    protected:
        uGUIBase::cScrollList mScrollList;  // offset: 0x10
        f32 mMaskHeight;  // offset: 0x2c0
        bool mIsFocus;  // offset: 0x2c4
    };
public:
    class cKeyItem : public uGUIBase::cScrollListItemBase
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
        cKeyItem();
        virtual ~cKeyItem() {}
        virtual void setup(uGUIKeyConfig&, cGUIInstNull*) = 0;  // vtable slot 6
        virtual void show(uGUIKeyConfig::cKeyInfo*) = 0;  // vtable slot 7
        virtual void hide() = 0;  // vtable slot 8
    public:
        static MyDTI DTI;
    };
public:
    class cKeyInfo : public uGUIBase::cScrollListInfoBase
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
        cKeyInfo();
        virtual ~cKeyInfo() {}
    public:
        static MyDTI DTI;
    };
public:
    class cKeyList : public uGUIKeyConfig::cList
    {
    public:
        cKeyList();
        virtual ~cKeyList();
        virtual void reset(s32 currentPos);  // vtable slot 2
        void setup(uGUIKeyConfig& owner, uGUIKeyConfig::KeySettingItems& keySettingItems);
        f32 getGroupItemHeight() const;
        f32 getSettingItemHeight() const;
        const uGUIKeyConfig::cKeySettingInfo* getInfo() const;
        uGUIKeyConfig::cKeySettingInfo* getInfo();
        void setIsInput(bool isInput);
        nGUIKeyConfig::Key getKey() const;
        void setKey(u32 itemIndex, nGUIKeyConfig::Key key);
        void setKey(nGUIKeyConfig::Key key);
        nGUIKeyConfig::KEY_STATE getState() const;
        void setState(u32 itemIndex, nGUIKeyConfig::KEY_STATE state);
        void setState(nGUIKeyConfig::KEY_STATE state);
        s32 getOverlapSerialNumber() const;
        void setOverlapSerialNumber(u32 itemIndex, s32 overlapSerialNumber);
        u32 getOption() const;
        bool getToolTipPos(MtVector2& toolTipPos) const;
        bool isHitMouseCollision(f32 x, f32 y) const;
        bool getMouseOverRect(MtRect& rect) const;
    private:
        f32 mGroupItemHeight;  // offset: 0x2c8
        f32 mSettingItemHeight;  // offset: 0x2cc
        cGUIInstAnimation* mpINST_mask01;  // offset: 0x2d0
        cGUIInstNull* mpINST_Null_scroll01;  // offset: 0x2d8
    };
public:
    class cKeySettingInfo : public uGUIKeyConfig::cKeyInfo
    {
        friend class uGUIKeyConfig;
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
        cKeySettingInfo();
        virtual ~cKeySettingInfo();
        virtual void addMouseTouchList(cControl* control, s32 pos);  // vtable slot 6
        s32 getSerialNumber() const;
        void setSerialNumber(s32 serialNumber);
        s32 getGroupId() const;
        MT_CTSTR getGroupName() const;
        void setGroup(s32 groupId, MT_CTSTR groupName);
        nGUIKeyConfig::Key getKey() const;
        void setKey(nGUIKeyConfig::Key key);
        MT_CTSTR getDetail() const;
        void setDetail(MT_CTSTR detail);
        nGUIKeyConfig::KEY_STATE getState() const;
        void setState(nGUIKeyConfig::KEY_STATE state);
        s32 getOverlapSerialNumber() const;
        void setOverlapSerialNumber(s32 overlapSerialNumber);
        u32 getOption() const;
        void setOption(u32 option);
        bool isInput() const;
        void setIsInput(bool isInput);
        bool getToolTipPos(MtVector2& toolTipPos) const;
    private:
        s32 mSerialNumber;  // offset: 0x28
        s32 mGroupId;  // offset: 0x2c
        nGUIKeyConfig::Key mKey;  // offset: 0x30
        nGUIKeyConfig::KEY_STATE mState;  // offset: 0x34
        nGUIKeyConfig::KeyGroupName mGroupName;  // offset: 0x38
        nGUIKeyConfig::KeyDetail mDetail;  // offset: 0x40
        s32 mOverlapSerialNumber;  // offset: 0x48
        u32 mOption;  // offset: 0x4c
        bool mIsInput;  // offset: 0x50
    public:
        static MyDTI DTI;
    };
public:
    struct KeyHistoryParam
    {
    public:
        KeyHistoryParam();
        KeyHistoryParam(nGUIKeyConfig::Key key, u32 keyListIndex);
    public:
        nGUIKeyConfig::Key mKey;  // offset: 0x0
        u32 mKeyListIndex;  // offset: 0x4
    };
public:
    class cCategoryList : public uGUIKeyConfig::cList
    {
    public:
        cCategoryList();
        virtual ~cCategoryList();
        void setup(uGUIKeyConfig& owner, uGUIKeyConfig::CategoryItems& items);
        f32 getItemSpacing() const;
        void setName(u32 itemIndex, MT_CTSTR name);
        void setState(u32 itemIndex, nGUIKeyConfig::CATEGORY_STATE state);
        void setState(nGUIKeyConfig::CATEGORY_STATE state);
    private:
        virtual void applyFocusToScrollList(bool isFocus);  // vtable slot 3
    private:
        f32 mItemSpacing;  // offset: 0x2c8
    };
public:
    class cKeySettingItem : public uGUIKeyConfig::cKeyItem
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
        cKeySettingItem();
        virtual ~cKeySettingItem() {}
        virtual void setup(uGUIKeyConfig& owner, cGUIInstNull* inst_null);  // vtable slot 6
        void addMouseTouchList(cControl* control, s32 pos);
        virtual void show(uGUIKeyConfig::cKeyInfo* info);  // vtable slot 7
        virtual void hide();  // vtable slot 8
        void setSerialNumber(s32 serialNumber);
        void setGroup(s32 groupId, MT_CTSTR groupName);
        void setKey(nGUIKeyConfig::Key key);
        void emptyKey();
        void setDetail(MT_CTSTR detail);
        void setState(nGUIKeyConfig::KEY_STATE state, bool isInput);
        void getToolTipPos(MtVector2& toolTipPos) const;
    private:
        cGUIInstNull* mpINST_Null_keylist;  // offset: 0x58
        cGUIObjMessage* mpOBJ_msg_number_m_number;  // offset: 0x60
        cGUIObjMessage* mpOBJ_msg_key_detail_m_key_detail;  // offset: 0x68
        cGUIInstAnimation* mpINST_msg_fix_key_icon;  // offset: 0x70
        cGUIObjMessage* mpOBJ_msg_fix_key_icon_m_key;  // offset: 0x78
        cGUIObjPolygon* mpOBJ_msg_fix_key_icon_f_basecolor;  // offset: 0x80
        cGUIObjPolygon* mpOBJ_msg_fix_keycategory_f_base_frame;  // offset: 0x88
        cGUIObjPolygon* mpOBJ_msg_fix_keycategory_f_base;  // offset: 0x90
        cGUIObjMessage* mpOBJ_msg_fix_keycategory_m_keycategory;  // offset: 0x98
        cGUIInstNull* mpINST_Null_tip;  // offset: 0xa0
    public:
        static MyDTI DTI;
    };
public:
    class KeyHistory : public nDDOUtility::cArray<uGUIKeyConfig::KeyHistoryParam, 1>
    {
        friend class uGUIKeyConfig;
    public:
        KeyHistory();
        u32 getNum() const;
        void clear();
        void push(nGUIKeyConfig::Key key, u32 keyListIndex);
        bool pop(uGUIKeyConfig::KeyHistoryParam& keyHistoryParam);
    private:
        u32 mStartIndex;  // offset: 0x8
        u32 mNum;  // offset: 0xc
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
    uGUIKeyConfig();
    virtual ~uGUIKeyConfig();
    void setCategoryListItems(const nGUIKeyConfig::cCategoryListItems& categoryListItems);
    void setKeyListItems(const nGUIKeyConfig::cKeyListItems& keyListItems);
    void setInputEventHandler(nGUIKeyConfig::cInputEventHandler* inputEventHandler);
    void setCategoryName(u32 categoryListIndex, MT_CTSTR categoryName);
    void setCategoryState(u32 categoryListIndex, nGUIKeyConfig::CATEGORY_STATE categoryState);
    void setCategoryListStates(const nGUIKeyConfig::cCategoryListItems& categoryListItems);
    void setKey(u32 keyListIndex, nGUIKeyConfig::Key key);
    void setKeyListStates(const nGUIKeyConfig::cKeyListItems& keyListItems);
    void setKeyListKeysAndStates(const nGUIKeyConfig::cKeyListItems& keyListItems);
    void clearKeyHistory(u32 categoryListIndex);
    u32 getCategoryListIndex() const;
    u32 getKeyListIndex() const;
    nGUIKeyConfig::SORT_TYPE getSortType() const;
    const rGUIMessage* getResMsgGroup() const;
    const rGUIMessage* getResMsgDetail() const;
    const rKeyConfigTextTable* getResTextTable() const;
    rKeyConfigTextTable* getResTextTable();
protected:
    virtual MT_CTSTR getLoadArcTagName(u32 arcIndex) const;  // vtable slot 91
    virtual const nGUIBaseExt::ResInfo* getGuiResInfo() const;  // vtable slot 93
    virtual t64 getGuiResUpdateTime() const;  // vtable slot 94
    virtual const nGUIBaseExt::ResInfo* getGmdResInfo(u32 gmdResIndex) const;  // vtable slot 95
    virtual u32 getGmdResNum() const;  // vtable slot 96
    virtual const nGUIBaseExt::ResInfo* getResInfo(u32 gmdResIndex) const;  // vtable slot 97
    virtual u32 getResNum() const;  // vtable slot 98
    virtual void setupAfterLoad();  // vtable slot 100
    virtual void onMoveInput();  // vtable slot 104
    virtual void onMoveEvent();  // vtable slot 105
    virtual void onShow();  // vtable slot 106
    virtual void onHide();  // vtable slot 107
    virtual void onUpdateShow();  // vtable slot 110
    void setDefaultTexts();
    void setupRefrences();
    void setupControls();
    u32 evCtrlClose(cControl::Message* msg);
    void evClose();
    u32 evCtrlDecide(cControl::Message* msg);
    void evDecide();
    u32 evCtrlCancel(cControl::Message* msg);
    void evCancel();
    u32 evCtrlSubMenuKeyList(cControl::Message* msg);
    void evSubMenuKeyList();
    u32 evCtrlLayoutMove(cControl::Message* msg);
    void evLayoutMove();
    void evLayoutMoveToKeyListTop();
    void evLayoutMoveToKeyListBottom();
    u32 evCtrlLayoutClick(cControl::Message* msg);
    u32 evCtrlButtonMove(cControl::Message* msg);
    void evButtonMove();
    u32 evCtrlButtonClick(cControl::Message* msg);
    bool evCtrlScrollListCategory(cControl::Message* msg);
    bool evCtrlScrollListKey(cControl::Message* msg);
    u32 evCtrlScrollListKeyMouseOver(cControl::Message* msg);
    void evScrollListMoveCursor();
    void updateButtonGuide();
    void updateFocus();
    void updateRefrences();
    void updateToolTip();
    void startInputKey();
    void cancelInputKey();
    void moveInputKey();
    void moveWait();
    void showCategoryListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideCategoryListItem(uGUIBase::cScrollListItemBase* pItemBase);
    void showKeyListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideKeyListItem(uGUIBase::cScrollListItemBase* pItemBase);
    void setMode(MODE mode);
protected:
    MODE mMode;  // offset: 0x8fc
    cGUIControlMgr mControlMgr;  // offset: 0x900
    cGUIInstAnimation* mpINST_msg_txtguide;  // offset: 0xdb0
    uGUIBase::cReferenceUICloseBtn mCloseButton;  // offset: 0xdb8
    uGUIBase::cReferenceUIBtnGuide mButtonGuide;  // offset: 0xe10
    nDDOUtility::cArray<uGUIBase::cReferenceUIBtnGuide::stGuideBtnData, 1> mButtonGuideDatas;  // offset: 0xea8
    uGUIBase::cReferenceUITooltip mToolTip;  // offset: 0xed0
    uGUIBase::cReferenceUIPullDown mPulldown;  // offset: 0x1040
    cButtons mButtons;  // offset: 0x1650
    CategoryItems mCategoryItems;  // offset: 0x1c90
    cCategoryList mCategoryList;  // offset: 0x2630
    KeySettingItems mKeySettingItems;  // offset: 0x2900
    cKeyList mKeyList;  // offset: 0x30e0
    nDDOUtility::cArray<KeyHistory, 3> mKeyHistorys;  // offset: 0x33c0
    nGUIKeyConfig::Key mBackupKey;  // offset: 0x33f0
    nGUIKeyConfig::Key mTriggerKey;  // offset: 0x33f4
    nGUIKeyConfig::cInputEventHandler* mInputEventHandler;  // offset: 0x33f8
public:
    static MyDTI DTI;
protected:
    static const u32 BUTTON_GUIDE_BIT_SUB_MENU = 1;
    static const s32 CATEGORY_ITEM_DISP_NUM_MAX = 18;
    static const s32 CATEGORY_ITEM_NUM_MAX = 22;
    static const s32 KEY_ITEM_DISP_NUM_MAX = 8;
    static const s32 KEY_ITEM_NUM_MAX = 12;
    static const u32 KEY_HISTORY_NUM_MAX = 1;
};

struct ControlModeParam
{
public:
    uGUIKeyConfig::CONTROL_ID mControlId;  // offset: 0x0
    uGUIKeyConfig::MODE mMode;  // offset: 0x4
};

inline void* uGUIKeyConfig::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nGUIKeyConfig::SORT_TYPE uGUIKeyConfig::getSortType() const {
    return static_cast<nGUIKeyConfig::SORT_TYPE>(this->mPulldown.mCursorIdx);
}

inline void* uGUIKeyConfig::cCategoryItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIKeyConfig::cCategoryItem::cCategoryItem() {
    this->mpOBJ_fix_check_f_check = nullptr;
    this->mpOBJ_msg_list_m_txt = nullptr;
    this->mpINST_Null_list = nullptr;
}

inline void* uGUIKeyConfig::cCategoryInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MT_CTSTR uGUIKeyConfig::cCategoryInfo::getName() const {
    return &this->mName.mStr[0];
}

inline nGUIKeyConfig::CATEGORY_STATE uGUIKeyConfig::cCategoryInfo::getState() const {
    return this->mState;
}

inline uGUIKeyConfig::cCategoryList::~cCategoryList() {
}

inline uGUIKeyConfig::cList::~cList() {
}

inline void* uGUIKeyConfig::cKeySettingItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIKeyConfig::cKeySettingItem::cKeySettingItem() {
    this->mpINST_Null_tip = nullptr;
    this->mpOBJ_msg_fix_keycategory_m_keycategory = nullptr;
    this->mpOBJ_msg_fix_keycategory_f_base = nullptr;
    this->mpOBJ_msg_fix_keycategory_f_base_frame = nullptr;
    this->mpOBJ_msg_fix_key_icon_f_basecolor = nullptr;
    this->mpOBJ_msg_fix_key_icon_m_key = nullptr;
    this->mpINST_msg_fix_key_icon = nullptr;
    this->mpOBJ_msg_key_detail_m_key_detail = nullptr;
    this->mpOBJ_msg_number_m_number = nullptr;
    this->mpINST_Null_keylist = nullptr;
}

inline void* uGUIKeyConfig::cKeyItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIKeyConfig::cKeyItem::cKeyItem() {
}

inline void* uGUIKeyConfig::cKeyInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIKeyConfig::cKeyInfo::cKeyInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
}

inline uGUIKeyConfig::cKeyList::~cKeyList() {
}

inline void* uGUIKeyConfig::cKeySettingInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIKeyConfig::cKeySettingInfo::~cKeySettingInfo() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIKeyConfig::cancelInputKey() {
    setMode(MODE_WAIT);
    mKeyList.setKey(mBackupKey);
}

inline void uGUIKeyConfig::evCancel() {
    if (mMode == MODE_LEFT) {
        evClose();
    } else if (mMode == MODE_RIGHT) {
        setMode(MODE_LEFT);
    }
}

inline void uGUIKeyConfig::evClose() {
    if (mInputEventHandler != nullptr) {
        mInputEventHandler->onClose(*this);
    }
}

inline void uGUIKeyConfig::evLayoutMoveToKeyListBottom() {
    uGUIBase::cScrollList& scroll_list = mKeyList.refScrollList();
    u32 last_item_index = 0;
    const u32 item_num = scroll_list.length();
    if (item_num > 0) {
        last_item_index = item_num - 1;
    }
    scroll_list.setCurrentPos(last_item_index);
    scroll_list.setListPos(true);
}

inline void uGUIKeyConfig::evLayoutMoveToKeyListTop() {
    uGUIBase::cScrollList& scroll_list = mKeyList.refScrollList();
    scroll_list.setCurrentPos(0);
    scroll_list.setListPos(true);
}

inline void uGUIKeyConfig::evScrollListMoveCursor() {
    uGUIBase::cScrollList& category_scroll_list = mCategoryList.refScrollList();
    if (category_scroll_list.isInputEvent()) {
        if (mInputEventHandler != nullptr) {
            const s32 category_list_index = category_scroll_list.getCurrentPos();
            mInputEventHandler->onChangeCategory(*this, category_list_index);
        }
    }
}

inline void uGUIKeyConfig::evSubMenuKeyList() {
    if (mMode == MODE_LEFT) {
        if (mInputEventHandler != nullptr) {
            const u32 category_list_index = getCategoryListIndex();
            mInputEventHandler->onCategoryListSubMenu(*this, category_list_index);
        }
    } else if (mMode == MODE_RIGHT) {
        const s32 layout_index = mControlMgr.getCurrentPos(CONTROL_ID_LAYOUT);
        if (layout_index == LAYOUT_KEY_LIST) {
            if (mInputEventHandler != nullptr) {
                const u32 category_list_index = getCategoryListIndex();
                const u32 key_list_index = getKeyListIndex();
                mInputEventHandler->onKeyListSubMenu(*this, category_list_index, key_list_index);
            }
        }
    }
}

inline MtAllocator* uGUIKeyConfig::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::DTI);
}

inline void uGUIKeyConfig::moveWait() {
    setMode(MODE_RIGHT);
}

inline void* uGUIKeyConfig::operator new(size_t sz, u32 align) {
    return uGUIKeyConfig::getAllocator()->memAlloc(sz, align, uGUIKeyConfig::DTI.getID());
}

inline void uGUIKeyConfig::startInputKey() {
    setMode(MODE_INPUT);
}

inline void uGUIKeyConfig::updateButtonGuide() {
    u32 disp_bits = 0;
    switch (mMode) {
    case MODE_LEFT:
        disp_bits |= BUTTON_GUIDE_BIT_SUB_MENU;
        break;
    case MODE_RIGHT:
        {
            const LAYOUT_INDEX layout_index = static_cast<LAYOUT_INDEX>(mControlMgr.getCurrentPos(CONTROL_ID_LAYOUT));
            if (layout_index == LAYOUT_KEY_LIST) {
                disp_bits |= BUTTON_GUIDE_BIT_SUB_MENU;
            }
        }
        break;
    default:
        break;
    }
    mButtonGuide.setDispBit(disp_bits);
}

inline void uGUIKeyConfig::updateRefrences() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); ++i) {
        mRefrenceUIArray[i]->update();
    }
}

inline uGUIKeyConfig::KeyHistory::KeyHistory() : mStartIndex(0u), mNum(0u) {
}

inline void uGUIKeyConfig::KeyHistory::clear() {
    mStartIndex = 0;
    mNum = 0;
    __builtin_memset(elems, 0, sizeof(elems));
}

inline u32 uGUIKeyConfig::KeyHistory::getNum() const {
    return mNum;
}

inline bool uGUIKeyConfig::KeyHistory::pop(uGUIKeyConfig::KeyHistoryParam& keyHistoryParam) {
    bool is_pop = false;
    u32 n = mNum;
    if (n > 0) {
        --n;
        const u32 i = 0;
        keyHistoryParam = (*this)[i];
        mNum = n;
        is_pop = true;
    }
    return is_pop;
}

inline uGUIKeyConfig::KeyHistoryParam::KeyHistoryParam() : mKeyListIndex(0u) {
}

inline void uGUIKeyConfig::cButtons::addMouseTouchList(u32 index, cControl* control) {
    mArray[index].addMouseTouchList(control, index, LAYOUT_BUTTON, true);
}

inline uGUIKeyConfig::cButtons::cButtons() {
    // unproven
}

inline void uGUIKeyConfig::cButtons::setEnable(u32 index, bool isEnable) {
    if (index < BUTTON_NUM) {
        uGUIBase::cReferenceUIButton& button = mArray[index];
        button.setEnable(isEnable);
    }
}

inline void uGUIKeyConfig::cButtons::setFocus(u32 index, bool isFocus) {
    if (index < BUTTON_NUM) {
        uGUIBase::cReferenceUIButton& button = mArray[index];
        button.setFocus(isFocus);
    }
}

inline uGUIKeyConfig::cCategoryInfo::cCategoryInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f), mName(), mState(nGUIKeyConfig::CATEGORY_STATE_NONE) {
}

inline MtAllocator* uGUIKeyConfig::cCategoryInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cCategoryInfo::DTI);
}

inline void* uGUIKeyConfig::cCategoryInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIKeyConfig::cCategoryInfo::DTI.::MtDTI::getID());
}

inline void uGUIKeyConfig::cCategoryInfo::setName(MT_CTSTR name) {
    // unproven
    mName = name;
}

inline void uGUIKeyConfig::cCategoryInfo::setState(nGUIKeyConfig::CATEGORY_STATE state) {
    mState = state;
}

inline void uGUIKeyConfig::cCategoryItem::setName(MT_CTSTR name) {
    if (mpOBJ_msg_list_m_txt != nullptr && name != nullptr && name[0] != 0) {
        mpOBJ_msg_list_m_txt->setMessage(name);
    }
}

inline void uGUIKeyConfig::cCategoryItem::setState(nGUIKeyConfig::CATEGORY_STATE state) {
    f32 fix_frame = 0.0f;
    bool visible = true;
    if (state == nGUIKeyConfig::CATEGORY_STATE_NO_OVERLAP) {
        fix_frame = 0.0f;
    } else if (state == nGUIKeyConfig::CATEGORY_STATE_OVERLAPPED) {
        fix_frame = 1.0f;
    } else {
        visible = false;
    }
    if (visible) {
        cGUIUtility::setCurrentFrame(mpOBJ_fix_check_f_check, fix_frame, true);
    }
    cGUIUtility::setVisible(mpOBJ_fix_check_f_check, visible);
}

inline uGUIKeyConfig::cCategoryList::cCategoryList() : mItemSpacing(0.0f) {
}

inline f32 uGUIKeyConfig::cCategoryList::getItemSpacing() const {
    // unproven
    return mItemSpacing;
}

inline void uGUIKeyConfig::cCategoryList::setState(u32 itemIndex, nGUIKeyConfig::CATEGORY_STATE state) {
    cCategoryInfo* info = static_cast<cCategoryInfo*>(mScrollList.getInfo(itemIndex));
    if (info != nullptr) {
        info->setState(state);
        cCategoryItem* item = static_cast<cCategoryItem*>(info->mpItem);
        if (item != nullptr) {
            item->setState(state);
        }
    }
}

inline uGUIKeyConfig::cKeyList::cKeyList() : mGroupItemHeight(0.0f), mSettingItemHeight(0.0f), mpINST_mask01(nullptr), mpINST_Null_scroll01(nullptr) {
}

inline const uGUIKeyConfig::cKeySettingInfo* uGUIKeyConfig::cKeyList::getInfo() const {
    const s32 t1 = mScrollList.getCurrentPos();
    return static_cast<const uGUIKeyConfig::cKeySettingInfo*>(const_cast<uGUIBase::cScrollList&>(mScrollList).getInfo(t1));
}

inline uGUIKeyConfig::cKeySettingInfo* uGUIKeyConfig::cKeyList::getInfo() {
    return const_cast<uGUIKeyConfig::cKeySettingInfo*>(static_cast<const uGUIKeyConfig::cKeyList*>(this)->getInfo());
}

inline nGUIKeyConfig::Key uGUIKeyConfig::cKeyList::getKey() const {
    const uGUIKeyConfig::cKeySettingInfo* const info = getInfo();
    if (info != nullptr) {
        return info->getKey();
    }
    return nGUIKeyConfig::Key();
}

inline u32 uGUIKeyConfig::cKeyList::getOption() const {
    u32 option = 0;
    const cKeySettingInfo* const info = getInfo();
    if (info != nullptr) {
        option = info->getOption();
    }
    return option;
}

inline s32 uGUIKeyConfig::cKeyList::getOverlapSerialNumber() const {
    s32 overlap_serial_number = -1;
    const cKeySettingInfo* const info = getInfo();
    if (info != nullptr) {
        overlap_serial_number = info->getOverlapSerialNumber();
    }
    return overlap_serial_number;
}

inline nGUIKeyConfig::KEY_STATE uGUIKeyConfig::cKeyList::getState() const {
    nGUIKeyConfig::KEY_STATE state = nGUIKeyConfig::KEY_STATE_POSSIBLE_OK;
    const uGUIKeyConfig::cKeySettingInfo* const info = getInfo();
    if (info != nullptr) {
        state = info->getState();
    }
    return state;
}

inline bool uGUIKeyConfig::cKeyList::getToolTipPos(MtVector2& toolTipPos) const {
    bool is_valid = false;
    const cKeySettingInfo* const info = getInfo();
    if (info != nullptr) {
        MtVector2 tmp;
        if (info->getToolTipPos(tmp)) {
            toolTipPos = cGUIUtility::getPos(mpINST_mask01) + cGUIUtility::getPos(mpINST_Null_scroll01);
            toolTipPos += tmp;
            is_valid = true;
        }
    }
    return is_valid;
}

inline void uGUIKeyConfig::cKeyList::setIsInput(bool isInput) {
    uGUIKeyConfig::cKeySettingInfo* const info = getInfo();
    if (info != nullptr) {
        info->setIsInput(isInput);
        uGUIKeyConfig::cKeySettingItem* const item = static_cast<uGUIKeyConfig::cKeySettingItem*>(info->mpItem);
        if (item != nullptr) {
            const nGUIKeyConfig::KEY_STATE state = info->getState();
            item->setState(state, isInput);
        }
    }
}

inline void uGUIKeyConfig::cKeyList::setKey(u32 itemIndex, nGUIKeyConfig::Key key) {
    cKeySettingInfo* info = static_cast<cKeySettingInfo*>(mScrollList.getInfo(itemIndex));
    if (info != nullptr) {
        info->setKey(key);
    }
}

inline void uGUIKeyConfig::cKeyList::setKey(nGUIKeyConfig::Key key) {
    // unproven
    const s32 current_pos = mScrollList.getCurrentPos();
    setKey(current_pos, key);
}

inline void uGUIKeyConfig::cKeyList::setOverlapSerialNumber(u32 itemIndex, s32 overlapSerialNumber) {
    uGUIKeyConfig::cKeySettingInfo* const info = static_cast<uGUIKeyConfig::cKeySettingInfo*>(mScrollList.getInfo(itemIndex));
    if (info != nullptr) {
        info->setOverlapSerialNumber(overlapSerialNumber);
    }
}

inline void uGUIKeyConfig::cKeyList::setState(u32 itemIndex, nGUIKeyConfig::KEY_STATE state) {
    uGUIKeyConfig::cKeySettingInfo* const info = static_cast<uGUIKeyConfig::cKeySettingInfo*>(mScrollList.getInfo(itemIndex));
    if (info != nullptr) {
        info->setState(state);
        uGUIKeyConfig::cKeySettingItem* const item = static_cast<uGUIKeyConfig::cKeySettingItem*>(info->mpItem);
        if (item != nullptr) {
            item->setState(state, info->isInput());
        }
    }
}

inline uGUIKeyConfig::cKeySettingInfo::cKeySettingInfo() : uGUIKeyConfig::cKeyInfo(), mSerialNumber(-1), mGroupId(-1), mKey(), mState(nGUIKeyConfig::KEY_STATE_POSSIBLE_OK), mGroupName(), mDetail(), mOverlapSerialNumber(-1), mOption(0), mIsInput(false) {
}

inline MtAllocator* uGUIKeyConfig::cKeySettingInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cKeySettingInfo::DTI);
}

inline MT_CTSTR uGUIKeyConfig::cKeySettingInfo::getDetail() const {
    return mDetail;
}

inline MT_CTSTR uGUIKeyConfig::cKeySettingInfo::getGroupName() const {
    return mGroupName;
}

inline nGUIKeyConfig::Key uGUIKeyConfig::cKeySettingInfo::getKey() const {
    // unproven
    return mKey;
}

inline s32 uGUIKeyConfig::cKeySettingInfo::getOverlapSerialNumber() const {
    return mOverlapSerialNumber;
}

inline s32 uGUIKeyConfig::cKeySettingInfo::getSerialNumber() const {
    return mSerialNumber;
}

inline nGUIKeyConfig::KEY_STATE uGUIKeyConfig::cKeySettingInfo::getState() const {
    return mState;
}

inline bool uGUIKeyConfig::cKeySettingInfo::getToolTipPos(MtVector2& toolTipPos) const {
    bool is_valid = false;
    cKeySettingItem* const item = static_cast<cKeySettingItem*>(mpItem);
    if (item != nullptr) {
        item->getToolTipPos(toolTipPos);
        is_valid = true;
    }
    return is_valid;
}

inline void* uGUIKeyConfig::cKeySettingInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIKeyConfig::cKeySettingInfo::DTI.::MtDTI::getID());
}

inline void uGUIKeyConfig::cKeySettingInfo::setIsInput(bool isInput) {
    mIsInput = isInput;
}

inline void uGUIKeyConfig::cKeySettingInfo::setKey(nGUIKeyConfig::Key key) {
    mKey = key;
    if (mpItem != nullptr) {
        if (mIsInput && key.mType == 0) {
            static_cast<cKeySettingItem*>(mpItem)->emptyKey();
        } else {
            static_cast<cKeySettingItem*>(mpItem)->setKey(key);
        }
    }
}

inline void uGUIKeyConfig::cKeySettingInfo::setOverlapSerialNumber(s32 overlapSerialNumber) {
    mOverlapSerialNumber = overlapSerialNumber;
}

inline void uGUIKeyConfig::cKeySettingInfo::setState(nGUIKeyConfig::KEY_STATE state) {
    mState = state;
}

inline void uGUIKeyConfig::cKeySettingItem::emptyKey() {
    cGUIUtility::setMessage(mpOBJ_msg_fix_key_icon_m_key, nullptr);
}

inline void uGUIKeyConfig::cKeySettingItem::getToolTipPos(MtVector2& toolTipPos) const {
    MtVector4 tmp = cGUIUtility::getPos(mpINST_Null_keylist) + cGUIUtility::getPos(mpINST_msg_fix_key_icon) + cGUIUtility::getPos(mpINST_Null_tip);
    toolTipPos = tmp;
}

inline void uGUIKeyConfig::cKeySettingItem::setDetail(MT_CTSTR detail) {
    if (mpOBJ_msg_key_detail_m_key_detail != nullptr && detail != nullptr && detail[0] != 0) {
        mpOBJ_msg_key_detail_m_key_detail->setMessage(detail);
    }
}

inline void uGUIKeyConfig::cKeySettingItem::setGroup(s32 groupId, MT_CTSTR groupName) {
    cGUIUtility::setCurrentFrame(mpOBJ_msg_fix_keycategory_f_base_frame, static_cast<f32>(groupId), true);
    cGUIUtility::setCurrentFrame(mpOBJ_msg_fix_keycategory_f_base, static_cast<f32>(groupId), true);
    if (mpOBJ_msg_fix_keycategory_m_keycategory != nullptr && groupName != nullptr && groupName[0] != 0) {
        mpOBJ_msg_fix_keycategory_m_keycategory->setMessage(groupName);
    }
}

inline void uGUIKeyConfig::cKeySettingItem::setSerialNumber(s32 serialNumber) {
    if (serialNumber != -1) {
        MtStringEx<16> tmp;
        tmp.format("%d", serialNumber);
        cGUIUtility::setMessage(mpOBJ_msg_number_m_number, tmp);
    } else {
        cGUIUtility::setMessage(mpOBJ_msg_number_m_number, nullptr);
    }
}

inline void uGUIKeyConfig::cKeySettingItem::setState(nGUIKeyConfig::KEY_STATE state, bool isInput) {
    f32 fix_frame = 0.0f;
    if (!isInput) {
        static const f32 fix_frames[] = {0.0f, 1.0f, 3.0f, 2.0f, 5.0f, 6.0f};
        const s32 index = state;
        if (0 <= index && static_cast<u32>(index) < 6u) {
            fix_frame = fix_frames[index];
            cGUIUtility::setCurrentFrame(mpOBJ_msg_fix_key_icon_f_basecolor, fix_frame, true);
        }
    } else {
        fix_frame = 4.0f;
    }
    cGUIUtility::setCurrentFrame(mpOBJ_msg_fix_key_icon_f_basecolor, fix_frame, true);
}

inline uGUIKeyConfig::cList::cList() : mMaskHeight(0.0f), mIsFocus(false) {
}

inline bool uGUIKeyConfig::cList::isFocus() const {
    // unproven
    return mIsFocus;
}

inline bool uGUIKeyConfig::cList::moveEvent() {
    return mScrollList.moveEvent();
}

inline uGUIBase::cScrollList& uGUIKeyConfig::cList::refScrollList() {
    return mScrollList;
}

inline void uGUIKeyConfig::cList::setFocus(bool isFocus) {
    mIsFocus = isFocus;
}

inline void uGUIKeyConfig::cList::update(f32 deltaTime) {
    // unproven
    applyFocusToScrollList(isFocus());
    mScrollList.update(deltaTime);
}

inline void uGUIKeyConfig::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::DTI)->memFree(p_addr);
}

inline void* uGUIKeyConfig::cCategoryItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cCategoryItem::DTI)->memAlloc(sz, align, ::uGUIKeyConfig::cCategoryItem::DTI.::MtDTI::getID());
}

inline void uGUIKeyConfig::cCategoryItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cCategoryItem::DTI)->memFree(p_addr);
}

inline void uGUIKeyConfig::cCategoryInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cCategoryInfo::DTI)->memFree(p_addr);
}

inline void* uGUIKeyConfig::cKeySettingItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cKeySettingItem::DTI)->memAlloc(sz, align, ::uGUIKeyConfig::cKeySettingItem::DTI.::MtDTI::getID());
}

inline void uGUIKeyConfig::cKeySettingItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cKeySettingItem::DTI)->memFree(p_addr);
}

inline void* uGUIKeyConfig::cKeyInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cKeyInfo::DTI)->memAlloc(sz, align, ::uGUIKeyConfig::cKeyInfo::DTI.::MtDTI::getID());
}

inline void uGUIKeyConfig::cKeyInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cKeyInfo::DTI)->memFree(p_addr);
}

inline void uGUIKeyConfig::cKeySettingInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIKeyConfig::cKeySettingInfo::DTI)->memFree(p_addr);
}
