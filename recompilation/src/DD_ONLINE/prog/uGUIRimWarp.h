#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class CDataFavoriteWarpPoint;
class MtAllocator;
class MtDTI;
struct MtFloat2;
class MtObject;
class MtPropertyList;
class MtVector2;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObjMessage;
class cGUIObjPolygon;
class cWarpLocation;
class cpOmOutPost;
class rGUI;
class rGUIMessage;
class rWarpLocation;
class uGUIGameMenu;
class uGUISystemMsg;

// Declarations
class uGUIRimWarp;

// Type aliases from DWARF
using CFavoriteWarpPoint = CDataFavoriteWarpPoint;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIRimWarp : public uGUIBase
{
    friend class cpOmOutPost;
    friend class uGUIGameMenu;
public:
    enum
    {
        MENU_TYPE_GAMEMENU = 0,
        MENU_TYPE_OUTPOST = 1,
        MENU_TYPE_HOME = 2,
        MENU_TYPE_DUNGEON = 3,
    };
    enum
    {
        FLOW_NONE = 0,
        FLOW_SERVER_WAIT = 1,
        FLOW_INIT = 2,
        FLOW_OUTPOST_TOP = 3,
        FLOW_FAVORITE_LIST = 4,
        FLOW_FAVORITE_WARP_CONFIRM = 5,
        FLOW_PARTY_WARP_CONFIRM = 6,
        FLOW_WARP_LIST = 7,
        FLOW_WARP_CONFIRM = 8,
        FLOW_REGIST_LIST = 9,
        FLOW_REGIST_CONFIRM = 10,
        FLOW_OVERWRITE_CONFIRM = 11,
        FLOW_WARP = 12,
        FLOW_END = 13,
    };
    enum
    {
        WARP_RESULT_DECIDE = 0,
        WARP_RESULT_CANCEL = 1,
    };
    enum
    {
        TAB_MAIN = 0,
        TAB_SUB = 1,
        TAB_FAVORITE = 2,
        TAB_ALL = 3,
        TAB_LOBBY = 4,
        TAB_NUM = 5,
    };
    enum
    {
        REQ_FLAG_GET_WARP_POINT_LIST = 0,
        REQ_FLAG_GET_FAVORITE_WARP_POINT_LIST = 1,
        REQ_FLAG_REGISTER_FAVORITE_WARP = 2,
        REQ_FLAG_WARP = 3,
        REQ_FLAG_AREA_WARP = 4,
        REQ_FLAG_PARTY_WARP = 5,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_ADJUST_CURSOR = 68,
        INPUTEVENT_ADJUST_TAB = 69,
        INPUTEVENT_START_BTN = 70,
    };
    enum
    {
        ITEMTYPE_HEADER = 0,
        ITEMTYPE_LIST = 1,
    };
public:
    class MyDTI;
    struct stMain;
    struct stTop;
    struct stPlace;
    struct stList;
    struct cHeaderItem;
    struct cListItem;
    struct stDialog;
    struct stDialogItem;
    struct stMap;
    class cListInfo;
    class cHeaderInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stTop
    {
    public:
        stTop();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x8
        cGUIObjMessage* mpObjMsgTitleSub;  // offset: 0x10
    };
public:
    struct stPlace
    {
    public:
        stPlace();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsgPlace;  // offset: 0x8
        cGUIObjMessage* mpObjMsgRim;  // offset: 0x10
        cGUIObjMessage* mpObjMsgRimVal;  // offset: 0x18
    };
public:
    struct cHeaderItem : public uGUIBase::cScrollListItemBase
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
        cHeaderItem();
    public:
        cGUIObjMessage* mpObjMsg;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    struct cListItem : public uGUIBase::cScrollListItemBase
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
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIInstAnimation* mpInstAnimIcon;  // offset: 0x60
        cGUIObjMessage* mpObjMsgPlace;  // offset: 0x68
        cGUIObjMessage* mpObjMsgArea;  // offset: 0x70
        cGUIObjMessage* mpObjMsgRim;  // offset: 0x78
        cGUIObjMessage* mpObjMsgRimVal;  // offset: 0x80
        static MyDTI DTI;
    };
public:
    struct stDialogItem
    {
    public:
        stDialogItem();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsg;  // offset: 0x8
    };
public:
    struct stMap
    {
    public:
        stMap();
    public:
        cGUIInstNull* mpInstNullIcon;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimNowPlace;  // offset: 0x10
        cGUIInstAnimation* mpInstAnimPin;  // offset: 0x18
        cGUIInstAnimation* mpInstAnimLoadIcon;  // offset: 0x20
        u32 mDispIndex;  // offset: 0x28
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
        cListInfo();
    public:
        u32 mId;  // offset: 0x28
        u32 mIndex;  // offset: 0x2c
        u32 mLandId;  // offset: 0x30
        u32 mSortId;  // offset: 0x34
        u32 mPrice;  // offset: 0x38
        u32 mSlot;  // offset: 0x3c
        s32 mPos;  // offset: 0x40
        bool mIsLobby;  // offset: 0x44
        bool mIsPartyWarp;  // offset: 0x45
        bool mIsRegist;  // offset: 0x46
        bool mIsDisableClanBase;  // offset: 0x47
        static MyDTI DTI;
    };
public:
    class cHeaderInfo : public uGUIBase::cScrollListInfoBase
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
        cHeaderInfo();
    public:
        u32 mLandId;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimWindow;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimWindowFrame;  // offset: 0x10
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x18
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x70
        uGUIBase::cReferenceUITab mTab;  // offset: 0x110
        uGUIBase::cAdjustableWindow mWindowSizeCtrl;  // offset: 0x1c0
        uGUIRimWarp::stTop mTop;  // offset: 0x260
        uGUIRimWarp::stPlace mPlace;  // offset: 0x278
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        cGUIObjPolygon* mpObjPolyMaskCenter;  // offset: 0x8
        cGUIObjPolygon* mpObjPolyMaskBottom;  // offset: 0x10
        cGUIObjMessage* mpObjMsgNotice;  // offset: 0x18
        uGUIRimWarp::cHeaderItem mHeaderItem[3];  // offset: 0x20
        uGUIRimWarp::cListItem mListItem[18];  // offset: 0x140
        uGUIBase::cScrollList mListCtrl;  // offset: 0xad0
        MtFloat2 mListBasePos;  // offset: 0xd80
        s32 mListOffset;  // offset: 0xd88
        f32 mCursorOffset;  // offset: 0xd8c
        static const u32 header_num = 3;
        static const u32 item_num = 18;
    };
public:
    struct stDialog
    {
    public:
        enum
        {
            LIST_UP = 0,
            LIST_DOWN = 1,
            LIST_NUM = 2,
        };
    public:
        stDialog();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimWindowFrame;  // offset: 0x8
        uGUIRimWarp::stTop mTop;  // offset: 0x10
        uGUIRimWarp::stPlace mPlace;  // offset: 0x28
        uGUIRimWarp::stDialogItem mList[2];  // offset: 0x48
        uGUIBase::cReferenceUIVlCursor mCursor;  // offset: 0x70
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x120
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
    uGUIRimWarp();
    virtual ~uGUIRimWarp();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void setType(u32 menu_type, u32 place_id);
    s32 getStageNo();
    u32 getPosNo();
    u32 getWarpResult();
private:
    void setupTop(stTop& top, cGUIInstance* pInst);
    void setupPlace(stPlace& place, cGUIInstance* pInst);
    void setupDialogItem(stDialogItem& item, cGUIInstance* pInst);
    void setFlowId(u32 flow_id, bool isInit);
    void setPlayFlow(u32 flow_id);
    void setupWindowActive();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupInit();
    void setupEnd();
    void setupDialog();
    bool isAnyEnableWarpPoint();
    void setupList();
    bool isWarpPointFilter(u32 index, u32 slot);
    void addPartyWarp(MtTypedArray<cListInfo>& sort_list);
    void updateFavoriteList();
    void adjustMapPin(bool isUseCtrlPos);
    void adjustListCursor(bool isImmediate);
    void setupRegistList();
    void setupSystemMsg();
    void setup2WayDialog(MT_CTSTR msg, MT_CTSTR ok, MT_CTSTR cancel, MT_CTSTR error_msg, s32 def_pos);
    void updateSystemMsg();
    void setupSystemMsgEnable();
    void setupWarp();
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cListInfo* getListInfo(u32 index);
    cListInfo* getListInfo();
    const CFavoriteWarpPoint* getFavoriteWarpPoint(u32 point_id);
    u32 getFavoriteSlotNo(u32 point_id);
    bool isAlreadyRegisted();
    u32 getRegistNum();
    u32 getRegistMax();
    const cWarpLocation* getLocData(u32 index);
    u32 getDataNum();
    u32 getLobbyDataNum();
    u32 getSortNo(u32 index);
    u32 getAreaId(u32 index);
    u32 getLandId(u32 index);
    u32 getSpotId(u32 index);
    s32 getStageNo(u32 index);
    u32 getPosNo(u32 index);
    u32 getIndexFromId(u32 id);
    u32 getIconType(u32 index);
    f32 getIconFrame(u32 index, u32 slot);
    MT_CTSTR getPlaceName(u32 index);
    MtVector2 getMapPos(u32 index);
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestServer(u32 next_flow_id);
    bool requestGetWarpPointList();
    void callbackGetWarpPointList();
    bool requestGetFavoriteWarpPointList();
    void callbackGetFavoriteWarpPointList();
    bool requestRegisterFavoriteWarpList();
    void callbackRegisterFavoriteWarpList();
    bool requestWarp();
    void callbackWarp();
    bool requestAreaWarp();
    void callbackAreaWarp();
    bool requestPartyWarp();
    void callbackPartyWarp();
    void eventDecide();
    void eventCancel();
    void eventStart();
    void eventAdjustCursor();
    void eventAdjustTab();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlStart(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlAdjustTab(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    MT_CTSTR getMsg(u32 index);
    MT_CTSTR getDlgMsg(u32 index);
    MT_CTSTR getCmnMsg(u32 index);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    rWarpLocation* mpWarpLoc;  // offset: 0x8d8
    rWarpLocation* mpLobbyWarpLoc;  // offset: 0x8e0
    cGUIInstNull* mpInstNull;  // offset: 0x8e8
    u32 mMenuType;  // offset: 0x8f0
    u32 mFlowId;  // offset: 0x8f4
    u32 mNextFlowId;  // offset: 0x8f8
    u32 mWarpResult;  // offset: 0x8fc
    u32 mNowPlaceIndex;  // offset: 0x900
    u32 mWarpPlaceId;  // offset: 0x904
    u32 mWarpPrice;  // offset: 0x908
    u32 mNowPlaceId;  // offset: 0x90c
    u32 mFavoriteSlot;  // offset: 0x910
    u32 mRequestFlag;  // offset: 0x914
    stMain mMain;  // offset: 0x920
    stList mList;  // offset: 0xbc0
    stDialog mDialog;  // offset: 0x1950
    stMap mMap;  // offset: 0x1ad0
    cControl* mpDecideCtrl;  // offset: 0x1b00
    cControl* mpCancelCtrl;  // offset: 0x1b08
    uGUIBase::cVerticalList* mpDialogCtrl;  // offset: 0x1b10
    uGUIBase::cHorizontalList* mpTabCtrl;  // offset: 0x1b18
    uGUISystemMsg* mpSystemMsg;  // offset: 0x1b20
    MtStringEx<256> mTempStr;  // offset: 0x1b28
    u32 mPartyWarpSec;  // offset: 0x1c2c
    u32 mPartyWarpId;  // offset: 0x1c30
    bool mIsPartyWarp;  // offset: 0x1c34
    bool mIsFavoriteFree;  // offset: 0x1c35
    bool mIsPaid;  // offset: 0x1c36
    bool mIsCallOpenSE;  // offset: 0x1c37
public:
    static MyDTI DTI;
};

inline void* uGUIRimWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIRimWarp::cHeaderItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIRimWarp::cHeaderItem::cHeaderItem() {
    this->mpObjMsg = nullptr;
    this->::uGUIBase::cScrollListItemBase::mItemType = 0;
}

inline void* uGUIRimWarp::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIRimWarp::cListItem::cListItem() {
    this->mpObjMsgRimVal = nullptr;
    this->mpObjMsgRim = nullptr;
    this->mpObjMsgArea = nullptr;
    this->mpObjMsgPlace = nullptr;
    this->mpInstAnimIcon = nullptr;
    this->mpInstAnim = nullptr;
    this->::uGUIBase::cScrollListItemBase::mItemType = 1;
}

inline uGUIRimWarp::stMap::stMap() {
    this->mpInstAnimLoadIcon = nullptr;
    this->mpInstAnimPin = nullptr;
    this->mpInstAnimNowPlace = nullptr;
    this->mpInstAnim = nullptr;
    this->mpInstNullIcon = nullptr;
    this->mDispIndex = 0xFFFFFFFF;
}

inline void* uGUIRimWarp::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIRimWarp::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mPos = 0;
    this->mIsLobby = false;
    this->mIsPartyWarp = false;
    this->mIsRegist = false;
    this->mIsDisableClanBase = false;
    this->mPrice = 0;
    this->mSlot = 0;
    this->mLandId = 0;
    this->mSortId = 0;
    this->mId = 0;
    this->mIndex = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 1;
}

inline void* uGUIRimWarp::cHeaderInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIRimWarp::cHeaderInfo::cHeaderInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mLandId = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "rWarpLocation.h"
#include "uGUISystemMsg.h"

inline void uGUIRimWarp::adjustListCursor(bool isImmediate) {
    cListInfo* t1 = getListInfo();
    if (t1 != nullptr) {
        mList.mListCtrl.getCursor()->setPosTargetY(t1->mBottomPos - mList.mListOffset + mList.mCursorOffset, isImmediate);
    }
}

inline void uGUIRimWarp::clearRequest(u32 flag) {
    mRequestFlag &= ~(1u << flag);
}

inline u32 uGUIRimWarp::getAreaId(u32 index) {
    const cWarpLocation* pData = getLocData(index);
    if (pData != nullptr) {
        return pData->mAreaId;
    }
    return 0;
}

inline MT_CTSTR uGUIRimWarp::getCmnMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), index);
}

inline u32 uGUIRimWarp::getDataNum() {
    if (mpWarpLoc != nullptr) {
        return mpWarpLoc->getDataNum();
    }
    return 0;
}

inline MT_CTSTR uGUIRimWarp::getDlgMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), index);
}

inline u32 uGUIRimWarp::getFavoriteSlotNo(u32 point_id) {
    const CFavoriteWarpPoint* pData = getFavoriteWarpPoint(point_id);
    if (pData != nullptr) {
        return pData->m_ulSlotNo;
    }
    return 0;
}

inline const CFavoriteWarpPoint* uGUIRimWarp::getFavoriteWarpPoint(u32 point_id) {
    nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetFavoriteWarpPointListPacket();
    if (pData == nullptr) {
        return nullptr;
    }
    const MtTypedArray<CDataFavoriteWarpPoint>& list = pData->FavoriteWarpPointList();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataFavoriteWarpPoint* pPoint = list[i];
        if (pPoint != nullptr && pPoint->m_ulWarpPointID == point_id) {
            return pPoint;
        }
    }
    return nullptr;
}

inline f32 uGUIRimWarp::getIconFrame(u32 index, u32 slot) {
    const u32 icon_type = getIconType(index);
    if (icon_type == 0) {
        return 112.0f;
    } else if (icon_type == 1) {
        return 150.0f;
    } else if (slot != 0) {
        return 114.0f;
    } else if (icon_type == 2) {
        return 151.0f;
    } else if (icon_type == 3) {
        return 152.0f;
    }
    return 0.0f;
}

inline u32 uGUIRimWarp::getIconType(u32 index) {
    if (index >= getDataNum()) {
        return 0;
    }
    const cWarpLocation* pData = getLocData(index);
    if (pData != nullptr) {
        return pData->mIconType;
    }
    return 0;
}

inline u32 uGUIRimWarp::getIndexFromId(u32 id) {
    if (mpWarpLoc == nullptr) {
        return 0;
    }
    const cWarpLocation* pData;
    const u32 num = mpWarpLoc->getDataNum();
    for (u32 i = 0; i < num; i++) {
        pData = mpWarpLoc->getData(i);
        if (pData != nullptr && pData->mId == id) {
            return i;
        }
    }
    return 0;
}

inline u32 uGUIRimWarp::getLandId(u32 index) {
    return sGame::getInstance()->getLandId(getAreaId(index));
}

inline uGUIRimWarp::cListInfo* uGUIRimWarp::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline uGUIRimWarp::cListInfo* uGUIRimWarp::getListInfo() {
    return getListInfo(mList.mListCtrl.getCurrentPos());
}

inline u32 uGUIRimWarp::getLobbyDataNum() {
    if (mpLobbyWarpLoc != nullptr) {
        return mpLobbyWarpLoc->getDataNum();
    }
    return 0;
}

inline const cWarpLocation* uGUIRimWarp::getLocData(u32 index) {
    u32 num = getDataNum();
    if (index < num) {
        return mpWarpLoc->getData(index);
    }
    index -= num;
    if (index < getLobbyDataNum()) {
        return mpLobbyWarpLoc->getData(index);
    }
    return nullptr;
}

inline MtVector2 uGUIRimWarp::getMapPos(u32 index) {
    const cWarpLocation* pData = getLocData(index);
    if (pData != nullptr) {
        return MtVector2(pData->mMapPosX, pData->mMapPosY);
    }
    return MtVector2::Zero;
}

inline MT_CTSTR uGUIRimWarp::getMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline MT_CTSTR uGUIRimWarp::getPlaceName(u32 index) {
    const u32 spot_id = getSpotId(index);
    return cGUIUtility::GetSpotName(spot_id);
}

inline u32 uGUIRimWarp::getRegistMax() {
    nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetFavoriteWarpPointListPacket();
    if (pData == nullptr) {
        return 0;
    }
    return pData->SlotIDMax() != 0 ? pData->SlotIDMax() - 1 : 0;
}

inline u32 uGUIRimWarp::getRegistNum() {
    nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetFavoriteWarpPointListPacket();
    if (pData == nullptr) {
        return 0;
    }
    u32 num = 0;
    const MtTypedArray<CDataFavoriteWarpPoint>& list = pData->FavoriteWarpPointList();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataFavoriteWarpPoint* pPoint = list[i];
        if (pPoint != nullptr && pPoint->m_ulSlotNo != 0) {
            num++;
        }
    }
    return num != 0 ? num - 1 : 0;
}

inline u32 uGUIRimWarp::getSortNo(u32 index) {
    const cWarpLocation* pData = getLocData(index);
    if (pData != nullptr) {
        return pData->mSortNo;
    }
    return 0;
}

inline u32 uGUIRimWarp::getSpotId(u32 index) {
    const cWarpLocation* pData = getLocData(index);
    if (pData != nullptr) {
        return pData->mSpotId;
    }
    return 0;
}

inline s32 uGUIRimWarp::getStageNo(u32 index) {
    const cWarpLocation* pData = getLocData(index);
    if (pData != nullptr) {
        return pData->mStageNo;
    }
    return 0;
}

inline bool uGUIRimWarp::isAlreadyRegisted() {
    const CFavoriteWarpPoint* pPoint = getFavoriteWarpPoint(mNowPlaceId);
    if (pPoint != nullptr) {
        return pPoint->m_ulSlotNo != 0;
    }
    return false;
}

inline bool uGUIRimWarp::isAnyEnableWarpPoint() {
    nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetWarpPointListPacket();
    if (pData == nullptr) {
        return false;
    }
    const MtTypedArray<CDataWarpPoint>& list = pData->WarpPointList();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataWarpPoint* pPoint = list[i];
        if (pPoint != nullptr && pPoint->m_ulID != mNowPlaceId) {
            return true;
        }
    }
    return false;
}

inline bool uGUIRimWarp::isRequest(u32 flag) {
    return (mRequestFlag & (1u << flag)) != 0;
}

inline void uGUIRimWarp::setRequest(u32 flag) {
    // unproven
    mRequestFlag |= 1 << flag;
}

inline void uGUIRimWarp::setupEnd() {
    setDraw(false);
    setNextFunc(&uGUIRimWarp::updateExit);
}

inline void uGUIRimWarp::setupSystemMsgEnable() {
    if (mpSystemMsg == nullptr || mpSystemMsg->mResult == uGUIBase::RESULT_EXIT) {
        return;
    }
    switch (mFlowId) {
    case FLOW_FAVORITE_WARP_CONFIRM:
    case FLOW_PARTY_WARP_CONFIRM:
    case FLOW_WARP_CONFIRM:
        mpSystemMsg->setChoiceEnable(0, static_cast<sGUIExt*>(sGUI::getInstance())->isEnableRimWarpDecide(true), -1);
        break;
    default:
        break;
    }
}

inline void uGUIRimWarp::setupWarp() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setGameMenuJumpPlace(getStageNo(), getPosNo());
    if (mIsPartyWarp) {
        sGame::getInstance()->setPartyWarpInfo(0, 0);
    }
    mWarpResult = WARP_RESULT_DECIDE;
}

inline void uGUIRimWarp::setupWindowActive() {
    switch (mFlowId) {
    case FLOW_NONE:
    case FLOW_SERVER_WAIT:
    case FLOW_WARP:
    case FLOW_END:
        break;
    case FLOW_FAVORITE_WARP_CONFIRM:
    case FLOW_PARTY_WARP_CONFIRM:
    case FLOW_WARP_CONFIRM:
    case FLOW_REGIST_CONFIRM:
    case FLOW_OVERWRITE_CONFIRM:
        if (mpSystemMsg != nullptr && !mpSystemMsg->mIsWindowActive) {
            mpSystemMsg->setWindowActive(true);
        }
        break;
    default:
        setWindowActive(true);
        break;
    }
}

inline MtAllocator* uGUIRimWarp::cHeaderInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cHeaderInfo::DTI);
}

inline MtAllocator* uGUIRimWarp::cListInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cListInfo::DTI);
}

inline uGUIRimWarp::stDialog::stDialog() : mpInstNull(nullptr), mpInstAnimWindowFrame(nullptr) {
}

inline uGUIRimWarp::stDialogItem::stDialogItem() : mpInstAnim(nullptr), mpObjMsg(nullptr) {
    // unproven
}

inline uGUIRimWarp::stList::stList() : mpInstAnimMask(nullptr), mpObjPolyMaskCenter(nullptr), mpObjPolyMaskBottom(nullptr), mpObjMsgNotice(nullptr), mListOffset(0), mCursorOffset(0.0f), mListBasePos(MtFloat2::Zero) {
}

inline uGUIRimWarp::stMain::stMain() : mpInstNull(nullptr), mpInstAnimWindow(nullptr), mpInstAnimWindowFrame(nullptr) {
}

inline uGUIRimWarp::stPlace::stPlace() : mpInstAnim(nullptr), mpObjMsgPlace(nullptr), mpObjMsgRim(nullptr), mpObjMsgRimVal(nullptr) {
}

inline uGUIRimWarp::stTop::stTop() : mpInstAnim(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr) {
    // unproven
}

inline MtAllocator* uGUIRimWarp::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::DTI);
}

inline void uGUIRimWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::DTI)->memFree(p_addr);
}

inline void* uGUIRimWarp::cHeaderItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cHeaderItem::DTI)->memAlloc(sz, align, ::uGUIRimWarp::cHeaderItem::DTI.::MtDTI::getID());
}

inline void uGUIRimWarp::cHeaderItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cHeaderItem::DTI)->memFree(p_addr);
}

inline void* uGUIRimWarp::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cListItem::DTI)->memAlloc(sz, align, ::uGUIRimWarp::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIRimWarp::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIRimWarp::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cListInfo::DTI)->memAlloc(sz, align, ::uGUIRimWarp::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIRimWarp::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cListInfo::DTI)->memFree(p_addr);
}

inline void* uGUIRimWarp::cHeaderInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cHeaderInfo::DTI)->memAlloc(sz, align, ::uGUIRimWarp::cHeaderInfo::DTI.::MtDTI::getID());
}

inline void uGUIRimWarp::cHeaderInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIRimWarp::cHeaderInfo::DTI)->memFree(p_addr);
}
