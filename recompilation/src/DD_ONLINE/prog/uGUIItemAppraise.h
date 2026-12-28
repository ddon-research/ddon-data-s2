#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/DispelItem.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "sItemManager.h"
#include "uGUIBase.h"

// Forward declarations
class CDataDispelBaseItem;
class CDataDispelBaseItemData;
class CDataDispelCategoryInfo;
class CDataDispelLotData;
class CDataItemUIDList;
class CDataWalletPoint;
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class rGUI;
class rSoundRequest;
class uGUIPopDetail01;
class uGUIPopListDialog;
class uGUISystemMsg;

// Declarations
class uGUIItemAppraise;

// Type aliases from DWARF
using CDispelBaseItem = CDataDispelBaseItem;
using CDispelBaseItemData = CDataDispelBaseItemData;
using CDispelCategoryInfo = CDataDispelCategoryInfo;
using CDispelLotData = CDataDispelLotData;
using CWalletPoint = CDataWalletPoint;
using DispelBaseItemVec = MtTypedArray<CDataDispelBaseItem>;
using ItemUIDListVec = MtTypedArray<CDataItemUIDList>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uGUIItemAppraise : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_WAIT_SERVER = 1,
        FLOW_CATEGORY = 2,
        FLOW_LIST_WAIT = 3,
        FLOW_LIST = 4,
        FLOW_DETAIL = 5,
        FLOW_CREST = 6,
        FLOW_CONFIRM = 7,
        FLOW_RESULT = 8,
        FLOW_END = 9,
    };
    enum
    {
        TAB_COST = 0,
        TAB_TRADE = 1,
        TAB_NUM = 2,
    };
    enum
    {
        BUTTON_BAG = 0,
        BUTTON_BOX = 1,
        BUTTON_NUM = 2,
    };
    enum
    {
        DETAIL_LIST = 0,
        DETAIL_BUTTON = 1,
        DETAIL_NUM = 2,
    };
    enum
    {
        REQ_FLAG_GET_CATEGORY = 0,
        REQ_FLAG_APPRAISE = 1,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_CLOSE = 68,
        INPUTEVENT_ADJUST_TAB = 69,
        INPUTEVENT_ADJUST_DETAIL = 70,
        INPUTEVENT_ADJUST_BUTTON = 71,
    };
    enum
    {
        ITEM_TYPE_COST = 0,
        ITEM_TYPE_ITEM = 1,
    };
public:
    class MyDTI;
    struct stVariable;
    struct stMain;
    struct stList;
    class cCategoryItem;
    class cListItem;
    class cListInfo;
    struct stCost;
    struct stCostItem;
    struct stItemItem;
    struct stTrade;
    struct stTradeItem;
    struct stCrest;
    struct stCrestItem;
    struct stDetail;
    struct stDetailHeader;
    class cCostItem;
    class cItemItem;
    class cItemInfo;
    struct stCrestDetail;
    class cCrestItem;
    class cCrestInfo;
    class cCategoryInfo;
    class cCostInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stVariable
    {
    public:
        stVariable();
    public:
        s32 mParam_cate_list;  // offset: 0x0
        s32 mParam_trade_list;  // offset: 0x4
        s32 mParam_window_list;  // offset: 0x8
        s32 mParam_window_header;  // offset: 0xc
        s32 mParam_item_list;  // offset: 0x10
        s32 mParam_item_header;  // offset: 0x14
        s32 mParam_cr_cate_list_x;  // offset: 0x18
        s32 mParam_cr_trade_list_x;  // offset: 0x1c
        s32 mParam_cr_item_list_x;  // offset: 0x20
        s32 mParam_window_margin;  // offset: 0x24
        s32 mParam_cr_item_list_y;  // offset: 0x28
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstNull* mpInstNullCategory;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x8
        cGUIObjMessage* mpObjMsgSubTitle;  // offset: 0x10
        cGUIObjMessage* mpObjMsgNotice;  // offset: 0x18
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x20
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x78
    };
public:
    class cCategoryItem : public uGUIBase::cScrollListItemBase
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
        cCategoryItem();
        virtual ~cCategoryItem() {}
    public:
        cGUIObjMessage* mpObjMsgCategoryName;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    class cListItem : public uGUIBase::cScrollListItemBase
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
        cListItem();
        virtual ~cListItem() {}
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x58
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x60
        cGUIObjMessage* mpObjMsgLimit;  // offset: 0x68
        static MyDTI DTI;
    };
public:
    class cListInfo : public uGUIBase::cScrollListInfoBase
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
        cListInfo(const CDispelBaseItem* pData);
        virtual ~cListInfo() {}
    public:
        const CDispelBaseItem* mpData;  // offset: 0x28
        bool mIsCheck;  // offset: 0x30
        bool mIsAppraiseEnable;  // offset: 0x31
        bool mIsEnableBag;  // offset: 0x32
        bool mIsEnableBox;  // offset: 0x33
        static MyDTI DTI;
    };
public:
    struct stCostItem
    {
    public:
        stCostItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgName;  // offset: 0x10
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x18
        cGUIObjMessage* mpObjMsgUnit;  // offset: 0x20
    };
public:
    struct stItemItem
    {
    public:
        stItemItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgName;  // offset: 0x10
        cGUIObjMessage* mpObjMsgNeed;  // offset: 0x18
        cGUIObjMessage* mpObjMsgHaveBag;  // offset: 0x20
        cGUIObjMessage* mpObjMsgHaveBox;  // offset: 0x28
    };
public:
    struct stTradeItem
    {
    public:
        stTradeItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgName;  // offset: 0x10
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x18
    };
public:
    struct stCrestItem
    {
    public:
        stCrestItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgName;  // offset: 0x10
    };
public:
    struct stDetailHeader
    {
    public:
        stDetailHeader();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgHeader;  // offset: 0x10
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x18
    };
public:
    class cCostItem : public uGUIBase::cScrollListItemBase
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
        cCostItem();
        virtual ~cCostItem() {}
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIObjMessage* mpObjMsgName;  // offset: 0x60
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x68
        cGUIObjMessage* mpObjMsgUnit;  // offset: 0x70
        static MyDTI DTI;
    };
public:
    class cItemItem : public uGUIBase::cScrollListItemBase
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
        cItemItem();
        virtual ~cItemItem();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIObjMessage* mpObjMsgName;  // offset: 0x60
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x68
        cGUIObjMessage* mpObjMsgNeed;  // offset: 0x70
        cGUIObjMessage* mpObjMsgHaveBag;  // offset: 0x78
        cGUIObjMessage* mpObjMsgHaveBox;  // offset: 0x80
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0x90
        static MyDTI DTI;
    };
public:
    class cItemInfo : public uGUIBase::cScrollListInfoBase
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
        cItemInfo();
        virtual ~cItemInfo() {}
    public:
        const CDispelBaseItemData* mpBaseItemData;  // offset: 0x28
        const CDispelLotData* mpLotData;  // offset: 0x30
        u32 mBagNum;  // offset: 0x38
        u32 mBoxNum;  // offset: 0x3c
        bool mIsEnough;  // offset: 0x40
        static MyDTI DTI;
    };
public:
    class cCrestItem : public uGUIBase::cScrollListItemBase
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
        cCrestItem();
        virtual ~cCrestItem();
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x58
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0x60
        static MyDTI DTI;
    };
public:
    class cCrestInfo : public uGUIBase::cScrollListInfoBase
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
        cCrestInfo();
        virtual ~cCrestInfo() {}
    public:
        u32 mItemId;  // offset: 0x28
        bool mIsHide;  // offset: 0x2c
        static MyDTI DTI;
    };
public:
    class cCategoryInfo : public uGUIBase::cScrollListInfoBase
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
        cCategoryInfo(CDispelCategoryInfo* pData);
        virtual ~cCategoryInfo();
    public:
        CDispelCategoryInfo* mpData;  // offset: 0x28
        DispelBaseItemVec mList;  // offset: 0x30
        bool mIsRequest;  // offset: 0x50
        bool mIsComplete;  // offset: 0x51
        static MyDTI DTI;
    };
public:
    class cCostInfo : public uGUIBase::cScrollListInfoBase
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
        cCostInfo(const CWalletPoint* pData);
        virtual ~cCostInfo() {}
    public:
        const CWalletPoint* mpData;  // offset: 0x28
        bool mIsEnough;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIObjMessage* mpObjMsgHeaderCategory;  // offset: 0x0
        cGUIObjMessage* mpObjMsgHeaderList;  // offset: 0x8
        cGUIObjMessage* mpObjMsgHeaderNum;  // offset: 0x10
        cGUIObjMessage* mpObjMsgHeaderLimit;  // offset: 0x18
        cGUIObjMessage* mpObjMsgNothing;  // offset: 0x20
        uGUIBase::cScrollList mCategoryCtrl;  // offset: 0x30
        uGUIBase::cScrollList mListCtrl;  // offset: 0x2e0
        uGUIItemAppraise::cCategoryItem mCategory[20];  // offset: 0x590
        uGUIItemAppraise::cListItem mList[20];  // offset: 0xd10
        uGUIItemAppraise::cListInfo* mpSelectInfo;  // offset: 0x15d0
        uGUIItemAppraise::cListInfo* mpDispInfo;  // offset: 0x15d8
        static const u32 category_num = 20;
        static const u32 list_num = 20;
    };
public:
    struct stCost
    {
    public:
        stCost();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimCostHeader;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimItemHeader;  // offset: 0x10
        cGUIObjMessage* mpObjMsgCost;  // offset: 0x18
        cGUIObjMessage* mpObjMsgItem;  // offset: 0x20
        cGUIObjMessage* mpObjMsgNeed;  // offset: 0x28
        uGUIItemAppraise::stCostItem mCost[5];  // offset: 0x30
        uGUIItemAppraise::stItemItem mItem[21];  // offset: 0xf8
        MtColor mDefaultCostColor;  // offset: 0x4e8
        MtColor mDefaultItemColor;  // offset: 0x4ec
        static const u32 cost_num = 5;
        static const u32 item_num = 21;
    };
public:
    struct stTrade
    {
    public:
        stTrade();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIObjMessage* mpObjMsgNameHeader;  // offset: 0x8
        cGUIObjMessage* mpObjMsgNumHeader;  // offset: 0x10
        uGUIItemAppraise::stTradeItem mItem[21];  // offset: 0x18
        static const u32 item_num = 21;
    };
public:
    struct stCrest
    {
    public:
        stCrest();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIObjMessage* mpObjMsgHeader;  // offset: 0x8
        uGUIItemAppraise::stCrestItem mCrest[21];  // offset: 0x10
        static const u32 crest_num = 21;
    };
public:
    struct stDetail
    {
    public:
        stDetail();
    public:
        cGUIInstNull* mpInstNullDetail;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimStamp;  // offset: 0x8
        cGUIObjMessage* mpObjMsgName;  // offset: 0x10
        cGUIObjMessage* mpObjMsgGuide;  // offset: 0x18
        cGUIControlMgr mCtrlMgr;  // offset: 0x20
        uGUIBase::cScrollList mListCtrl;  // offset: 0x4d0
        uGUIItemAppraise::stDetailHeader mHeader[2];  // offset: 0x780
        uGUIItemAppraise::cCostItem mCost[5];  // offset: 0x7c0
        uGUIItemAppraise::cItemItem mItem[11];  // offset: 0xa20
        uGUIBase::cReferenceUITab mTab;  // offset: 0x20d0
        uGUIBase::cReferenceUIButton mButton[2];  // offset: 0x2180
        MtColor mDefaultCostColor;  // offset: 0x24a0
        MtColor mDefaultItemColor;  // offset: 0x24a4
        uGUIItemAppraise::cItemInfo* mpSelectInfo;  // offset: 0x24a8
        uGUIItemAppraise::cItemInfo* mpDispInfo;  // offset: 0x24b0
        bool mIsCursorImmediate;  // offset: 0x24b8
        bool mIsResetButtonSelect;  // offset: 0x24b9
        static const u32 header_num = 2;
        static const u32 cost_num = 5;
        static const u32 item_num = 11;
    };
public:
    struct stCrestDetail
    {
    public:
        stCrestDetail();
    public:
        uGUIBase::cScrollList mListCtrl;  // offset: 0x0
        uGUIItemAppraise::cCrestItem mItem[14];  // offset: 0x2b0
        uGUIItemAppraise::cCrestInfo* mpDispInfo;  // offset: 0x1cf0
        static const u32 item_num = 14;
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
    uGUIItemAppraise();
    virtual ~uGUIItemAppraise();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    virtual void adjustScale();  // vtable slot 84
private:
    void setFlowId(u32 flow_id, bool isInit);
    void setProcess(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void createCategory();
    void adjustCategoryCursor();
    void requestList();
    void updateListWait();
    void createList();
    void adjustListCursor();
    void updateTradeWindow();
    void setupCostWindow(cListInfo* pInfo);
    void clearCostWindow();
    void setupTradeWindow(cListInfo* pInfo);
    void clearTradeWindow();
    void getAppraiseName(MtStringEx<256>& temp, const CDispelBaseItem* pData);
    f32 getWalletFrame(u32 wallet_type);
    MT_CTSTR getWalletName(u32 wallet_type);
    MT_CTSTR getWalletUnit(u32 wallet_type);
    u64 getWalletPoint(u32 wallet_type);
    void setupDetail(bool isInit);
    void setupDetailListPos(u32 index, s32& list_pos, uGUIBase::cScrollListInfoBase* pInfo);
    void adjustDetailCursor();
    void updateItemDetail();
    void setupItemDetail(cItemInfo* pInfo);
    void hideItemDetail();
    void setupCrestWindow(cItemInfo* pInfo);
    void clearCrestWindow();
    void setupCrestList();
    void adjustCrestListCursor();
    void updateCrestItemDetail();
    void setupCrestItemDetail(cCrestInfo* pInfo);
    void setupConfirm();
    void updateConfirm();
    void setupResult();
    void updateResult();
    void setupCategoryItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index);
    void hideCategoryItem(uGUIBase::cScrollListItemBase* pItem);
    void setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItem);
    void setupDetailItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index);
    void hideDetailItem(uGUIBase::cScrollListItemBase* pItem);
    void setupCrestItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideCrestItem(uGUIBase::cScrollListItemBase* pItemBase);
    cCategoryInfo* getCategoryInfo();
    cCategoryInfo* getCategoryInfo(u32 index);
    cCategoryInfo* getCategoryInfoFromId(u32 category_id);
    cListInfo* getListInfo();
    cListInfo* getListInfo(u32 index);
    uGUIBase::cScrollListInfoBase* getDetailInfo();
    uGUIBase::cScrollListInfoBase* getDetailInfo(u32 index);
    cCrestInfo* getCrestInfo();
    cCrestInfo* getCrestInfo(u32 index);
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestNext();
    void requestServer(u32 next_flow_id);
    bool requestGetCategory();
    void callbackGetCategory();
    bool requestAppraise();
    void addSendItem(ItemUIDListVec& UIDList, u32 item_id, u32& need_num, sItemManager::cItemBag* pStorage);
    void callbackAppraise();
    void requestGetListFromCategory(u32 category_id);
    bool requestGetList();
    void callbackGetList();
    void eventDecide();
    void eventCancel();
    void eventClose();
    void eventAdjustTab();
    void eventAdjustButton();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlClose(cControl::Message* msg);
    u32 evCtrlAdjustTab(cControl::Message* msg);
    u32 evCtrlAdjustDetail(cControl::Message* msg);
    u32 evCtrlAdjustButton(cControl::Message* msg);
    bool evCtrlScrlCategory(cControl::Message* msg);
    bool evCtrlScrlList(cControl::Message* msg);
    bool evCtrlScrlDetail(cControl::Message* msg);
    bool evCtrlScrlCrest(cControl::Message* msg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rSoundRequest* mpSeRes;  // offset: 0x8d0
    u32 mFlowId;  // offset: 0x8d8
    u32 mNextFlowId;  // offset: 0x8dc
    u32 mRequestFlag;  // offset: 0x8e0
    u32 mRequestCategory;  // offset: 0x8e4
    u32 mRequestCategoryNext;  // offset: 0x8e8
    stVariable mVar;  // offset: 0x8ec
    stMain mMain;  // offset: 0x918
    stList mList;  // offset: 0xa30
    stCost mCost;  // offset: 0x2010
    stTrade mTrade;  // offset: 0x2500
    stCrest mCrest;  // offset: 0x27b8
    stDetail mDetail;  // offset: 0x29c0
    stCrestDetail mCrestDetail;  // offset: 0x4e80
    cControl* mpDecideCtrl;  // offset: 0x6b80
    cControl* mpCancelCtrl;  // offset: 0x6b88
    uGUIBase::cHorizontalList* mpTabCtrl;  // offset: 0x6b90
    uGUIBase::cHorizontalList* mpButtonCtrl;  // offset: 0x6b98
    uGUIBase::cVerticalList* mpDetailCtrl;  // offset: 0x6ba0
    uGUIPopDetail01* mpGUIDetail;  // offset: 0x6ba8
    uGUISystemMsg* mpGUISystemMsg;  // offset: 0x6bb0
    uGUIPopListDialog* mpGUIListDialog;  // offset: 0x6bb8
    MtStringEx<256> mTempStr;  // offset: 0x6bc0
public:
    static MyDTI DTI;
};

inline void* uGUIItemAppraise::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIItemAppraise::cCategoryItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cCategoryItem::cCategoryItem() {
    this->mpObjMsgCategoryName = nullptr;
}

inline void* uGUIItemAppraise::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cListItem::cListItem() {
    this->mpObjMsgLimit = nullptr;
    this->mpObjMsgNum = nullptr;
    this->mpObjMsgName = nullptr;
}

inline void* uGUIItemAppraise::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIItemAppraise::cCostItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cCostItem::cCostItem() {
    this->::uGUIBase::cScrollListItemBase::mItemType = 0;
    this->mpObjMsgUnit = nullptr;
    this->mpObjMsgNum = nullptr;
    this->mpObjMsgName = nullptr;
    this->mpInstAnim = nullptr;
}

inline void* uGUIItemAppraise::cItemItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cItemItem::cItemItem() : mpObjMsgHaveBox(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgHaveBag(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgNeed(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgNum(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnim(static_cast<cGUIInstAnimation*>(nullptr)) {
    this->::uGUIBase::cScrollListItemBase::mItemType = 1;
}

inline uGUIItemAppraise::cItemItem::~cItemItem() {
}

inline void* uGUIItemAppraise::cItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cItemInfo::cItemInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mIsEnough = false;
    this->mBagNum = 0;
    this->mBoxNum = 0;
    this->mpLotData = nullptr;
    this->mpBaseItemData = nullptr;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 1;
}

inline void* uGUIItemAppraise::cCrestItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cCrestItem::cCrestItem() : mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)) {
}

inline uGUIItemAppraise::cCrestItem::~cCrestItem() {
}

inline void* uGUIItemAppraise::cCrestInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIItemAppraise::cCrestInfo::cCrestInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mItemId = 0;
    this->mIsHide = false;
}

inline void* uGUIItemAppraise::cCategoryInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIItemAppraise::cCostInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopListDialog.h"

inline void uGUIItemAppraise::adjustListCursor() {
    mList.mListCtrl.setListPos(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0, false);
    mList.mpSelectInfo = getListInfo();
}

inline void uGUIItemAppraise::clearCrestWindow() {
    cGUIUtility::setVisible(mCrest.mpInstNull, false);
    for (u32 i = 0; i < stCrest::crest_num; i++) {
        stCrestItem& item = mCrest.mCrest[i];
        setObjectMessage(item.mpObjMsgName, "", 0, false);
        cGUIUtility::setExecuteTree(item.mpInstNull, false);
    }
}

inline void uGUIItemAppraise::clearRequest(u32 flag) {
    mRequestFlag &= ~(1u << flag);
}

inline void uGUIItemAppraise::clearTradeWindow() {
    cGUIUtility::setVisible(mTrade.mpInstNull, false);
    for (u32 i = 0; i < stTrade::item_num; i++) {
        stTradeItem& item = mTrade.mItem[i];
        setObjectMessage(item.mpObjMsgName, "", 0, false);
        setObjectMessage(item.mpObjMsgNum, "", 0, false);
        cGUIUtility::setExecuteTree(item.mpInstNull, false);
    }
}

inline uGUIItemAppraise::cCategoryInfo* uGUIItemAppraise::getCategoryInfo() {
    return getCategoryInfo(mList.mCategoryCtrl.getCtrl() != nullptr ? mList.mCategoryCtrl.getCtrl()->getCurrentPos() : 0);
}

inline uGUIItemAppraise::cCategoryInfo* uGUIItemAppraise::getCategoryInfo(u32 index) {
    return static_cast<cCategoryInfo*>(mList.mCategoryCtrl.getInfo(index));
}

inline uGUIItemAppraise::cCategoryInfo* uGUIItemAppraise::getCategoryInfoFromId(u32 category_id) {
    for (u32 i = 0; i < mList.mCategoryCtrl.length(); i++) {
        cCategoryInfo* pInfo = getCategoryInfo(i);
        if (pInfo != nullptr && pInfo->mpData->m_ucCategory == category_id) {
            return pInfo;
        }
    }
    return nullptr;
}

inline uGUIItemAppraise::cCrestInfo* uGUIItemAppraise::getCrestInfo() {
    return getCrestInfo(mCrestDetail.mListCtrl.getCtrl() != nullptr ? mCrestDetail.mListCtrl.getCtrl()->getCurrentPos() : 0);
}

inline uGUIItemAppraise::cCrestInfo* uGUIItemAppraise::getCrestInfo(u32 index) {
    return static_cast<cCrestInfo*>(mCrestDetail.mListCtrl.getInfo(index));
}

inline uGUIBase::cScrollListInfoBase* uGUIItemAppraise::getDetailInfo() {
    return getDetailInfo(mDetail.mListCtrl.getCtrl() != nullptr ? mDetail.mListCtrl.getCtrl()->getCurrentPos() : 0);
}

inline uGUIBase::cScrollListInfoBase* uGUIItemAppraise::getDetailInfo(u32 index) {
    return mDetail.mListCtrl.getInfo(index);
}

inline uGUIItemAppraise::cListInfo* uGUIItemAppraise::getListInfo() {
    return getListInfo(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0);
}

inline uGUIItemAppraise::cListInfo* uGUIItemAppraise::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline u64 uGUIItemAppraise::getWalletPoint(u32 wallet_type) {
    switch (wallet_type) {
    case nCharacter::WALLET_POINT_TYPE_GOLD:
        return sItemManager::getInstance()->getGold();
    case nCharacter::WALLET_POINT_TYPE_RIM:
        return sItemManager::getInstance()->getRim();
    case nCharacter::WALLET_POINT_TYPE_ORB:
        return sItemManager::getInstance()->getDogma();
    case nCharacter::WALLET_POINT_TYPE_TICKET:
        return sItemManager::getInstance()->getTicket();
    case nCharacter::WALLET_POINT_TYPE_SUPPORT:
        return sItemManager::getInstance()->getSupportPt();
    }
    return 0;
}

inline void uGUIItemAppraise::hideItemDetail() {
    mpGUIDetail->setItemParam(nullptr, nullptr, nCharacterData::EQUIP_SLOT_TYPE_START);
    mDetail.mpDispInfo = nullptr;
    mCrestDetail.mpDispInfo = nullptr;
    mMain.mGuide.clearGuide();
}

inline bool uGUIItemAppraise::isRequest(u32 flag) {
    return (mRequestFlag & (1 << flag)) != 0;
}

inline void uGUIItemAppraise::requestGetListFromCategory(u32 category_id) {
    cCategoryInfo* pInfo = getCategoryInfoFromId(category_id);
    if (pInfo != nullptr && !pInfo->mIsRequest) {
        if (mRequestCategory == 0) {
            mRequestCategory = category_id;
            mRequestCategoryNext = 0;
            if (isRequestServerMove()) {
                mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIItemAppraise::requestGetList);
                mServerCommandStatusRsv = cNetGameServer::COM_GET_DISPEL_ITEM_LIST;
                mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIItemAppraise::callbackGetList);
                mpServerFailedFuncRsv = nullptr;
            } else {
                mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIItemAppraise::requestGetList);
                mServerCommandStatus = cNetGameServer::COM_GET_DISPEL_ITEM_LIST;
                mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIItemAppraise::callbackGetList);
                mpServerFailedFunc = nullptr;
                mServerRno = 0;
                mServerResult = 0;
            }
        } else {
            mRequestCategoryNext = category_id;
        }
    }
}

inline void uGUIItemAppraise::requestNext() {
    if (isRequest(REQ_FLAG_GET_CATEGORY)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIItemAppraise::requestGetCategory);
            mServerCommandStatusRsv = 503;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIItemAppraise::callbackGetCategory);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIItemAppraise::requestGetCategory);
            mServerCommandStatus = 503;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIItemAppraise::callbackGetCategory);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_APPRAISE)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIItemAppraise::requestAppraise);
            mServerCommandStatusRsv = 505;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIItemAppraise::callbackAppraise);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIItemAppraise::requestAppraise);
            mServerCommandStatus = 505;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIItemAppraise::callbackAppraise);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mNextFlowId, true);
    }
}

inline void uGUIItemAppraise::requestServer(u32 next_flow_id) {
    mNextFlowId = next_flow_id;
    if (mFlowId != FLOW_WAIT_SERVER) {
        setFlowId(FLOW_WAIT_SERVER, true);
        requestNext();
    }
}

inline void uGUIItemAppraise::setRequest(u32 flag) {
    mRequestFlag |= 1 << flag;
}

inline void uGUIItemAppraise::setupCrestItemDetail(uGUIItemAppraise::cCrestInfo* pInfo) {
    if (mpGUIDetail != nullptr) {
        if (pInfo != nullptr && !pInfo->mIsHide) {
            mpGUIDetail->setItemParam(nullptr, sItemManager::getInstance()->getItemParam(pInfo->mItemId), nCharacterData::EQUIP_SLOT_TYPE_START);
        } else {
            hideItemDetail();
        }
    }
}

inline void uGUIItemAppraise::setupDetailListPos(u32 index, s32& list_pos, uGUIBase::cScrollListInfoBase* pInfo) {
    if (index == 0) {
        pInfo->mTopPos = list_pos;
        pInfo->mBottomPos = list_pos + mVar.mParam_item_header + mVar.mParam_item_list;
        pInfo->mMouseTopPos = list_pos + mVar.mParam_item_header;
        pInfo->mMouseBottomPos = pInfo->mBottomPos;
        list_pos += mVar.mParam_item_header + mVar.mParam_item_list;
    } else {
        pInfo->mTopPos = list_pos;
        pInfo->mBottomPos = list_pos + mVar.mParam_item_list;
        list_pos += mVar.mParam_item_list;
    }
}

inline void uGUIItemAppraise::updateListWait() {
    cCategoryInfo* pInfo = getCategoryInfo();
    if (pInfo != nullptr && pInfo->mIsComplete) {
        setFlowId(FLOW_LIST, true);
    }
}

inline void uGUIItemAppraise::updateResult() {
    if (mpGUIListDialog != nullptr) {
        if (mpGUIListDialog->getResult() != RESULT_EXIT) {
            return;
        }
        mpGUIListDialog->exitGUI();
    }
    mpGUIListDialog = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        pInfo->mIsCheck = false;
    }
    setFlowId(FLOW_DETAIL, false);
}

inline void uGUIItemAppraise::updateTradeWindow() {
    cListInfo* pDispInfo = mList.mpSelectInfo;
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        pDispInfo = getListInfo(pCtrl->getMouseOverPos());
    }
    if (mList.mpDispInfo != pDispInfo) {
        setupCostWindow(pDispInfo);
        setupTradeWindow(pDispInfo);
        mList.mpDispInfo = pDispInfo;
    }
}

inline uGUIItemAppraise::cCategoryInfo::cCategoryInfo(CDispelCategoryInfo* pData) : uGUIBase::cScrollListInfoBase(0.0f, 0.0f), mpData(pData), mIsRequest(false), mIsComplete(false) {
    mList.setAutoDelete(true);
}

inline MtAllocator* uGUIItemAppraise::cCategoryInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCategoryInfo::DTI);
}

inline void* uGUIItemAppraise::cCategoryInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIItemAppraise::cCategoryInfo::DTI.::MtDTI::getID());
}

inline uGUIItemAppraise::cCostInfo::cCostInfo(const CWalletPoint* pData) : uGUIBase::cScrollListInfoBase(0.0f, 0.0f), mpData(pData), mIsEnough(false) {
    mItemType = ITEM_TYPE_COST;
}

inline MtAllocator* uGUIItemAppraise::cCostInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCostInfo::DTI);
}

inline void* uGUIItemAppraise::cCostInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIItemAppraise::cCostInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* uGUIItemAppraise::cCrestInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline MtAllocator* uGUIItemAppraise::cItemInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(uGUIItemAppraise::cItemInfo::DTI);
}

inline uGUIItemAppraise::cListInfo::cListInfo(const CDispelBaseItem* pData) : uGUIBase::cScrollListInfoBase(0.0f, 0.0f), mpData(pData), mIsCheck(false), mIsAppraiseEnable(false), mIsEnableBag(false), mIsEnableBox(false) {
}

inline MtAllocator* uGUIItemAppraise::cListInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cListInfo::DTI);
}

inline void* uGUIItemAppraise::cListInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIItemAppraise::cListInfo::DTI.::MtDTI::getID());
}

inline uGUIItemAppraise::stCost::stCost() : mpInstNull(nullptr), mpInstAnimCostHeader(nullptr), mpInstAnimItemHeader(nullptr), mpObjMsgCost(nullptr), mpObjMsgItem(nullptr), mpObjMsgNeed(nullptr) {
}

inline uGUIItemAppraise::stCostItem::stCostItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgName(nullptr), mpObjMsgNum(nullptr), mpObjMsgUnit(nullptr) {
    // unproven
}

inline uGUIItemAppraise::stCrest::stCrest() : mpInstNull(nullptr), mpObjMsgHeader(nullptr) {
    // unproven
}

inline uGUIItemAppraise::stCrestDetail::stCrestDetail() : mpDispInfo(nullptr) {
}

inline uGUIItemAppraise::stCrestItem::stCrestItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgName(nullptr) {
    // unproven
}

inline uGUIItemAppraise::stDetailHeader::stDetailHeader() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgHeader(nullptr), mpObjMsgNum(nullptr) {
}

inline uGUIItemAppraise::stItemItem::stItemItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgName(nullptr), mpObjMsgNeed(nullptr), mpObjMsgHaveBag(nullptr), mpObjMsgHaveBox(nullptr) {
    // unproven
}

inline uGUIItemAppraise::stList::stList() : mpObjMsgHeaderCategory(nullptr), mpObjMsgHeaderList(nullptr), mpObjMsgHeaderNum(nullptr), mpObjMsgHeaderLimit(nullptr), mpObjMsgNothing(nullptr), mpSelectInfo(nullptr), mpDispInfo(nullptr) {
}

inline uGUIItemAppraise::stMain::stMain() : mpInstNullCategory(nullptr), mpObjMsgTitle(nullptr), mpObjMsgSubTitle(nullptr), mpObjMsgNotice(nullptr) {
}

inline uGUIItemAppraise::stTrade::stTrade() : mpInstNull(nullptr), mpObjMsgNameHeader(nullptr), mpObjMsgNumHeader(nullptr) {
}

inline uGUIItemAppraise::stTradeItem::stTradeItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgName(nullptr), mpObjMsgNum(nullptr) {
    // unproven
}

inline uGUIItemAppraise::stVariable::stVariable() : mParam_window_margin(0), mParam_cr_item_list_y(0), mParam_cr_trade_list_x(0), mParam_cr_item_list_x(0), mParam_item_header(0), mParam_cr_cate_list_x(0), mParam_window_header(0), mParam_item_list(0), mParam_trade_list(0), mParam_window_list(0), mParam_cate_list(0) {
    // unproven
}

inline void* uGUIItemAppraise::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cCategoryItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCategoryItem::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cCategoryItem::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cCategoryItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCategoryItem::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cListItem::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cListItem::DTI)->memFree(p_addr);
}

inline void uGUIItemAppraise::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cListInfo::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cCostItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCostItem::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cCostItem::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cCostItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCostItem::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cItemItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cItemItem::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cItemItem::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cItemItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cItemItem::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cItemInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cItemInfo::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cItemInfo::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cItemInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cItemInfo::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cCrestItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCrestItem::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cCrestItem::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cCrestItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCrestItem::DTI)->memFree(p_addr);
}

inline void* uGUIItemAppraise::cCrestInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCrestInfo::DTI)->memAlloc(sz, align, ::uGUIItemAppraise::cCrestInfo::DTI.::MtDTI::getID());
}

inline void uGUIItemAppraise::cCrestInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCrestInfo::DTI)->memFree(p_addr);
}

inline void uGUIItemAppraise::cCategoryInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCategoryInfo::DTI)->memFree(p_addr);
}

inline void uGUIItemAppraise::cCostInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemAppraise::cCostInfo::DTI)->memFree(p_addr);
}
