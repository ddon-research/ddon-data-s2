#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector2;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class rGUI;
class rGUIMessage;
class uGUISystemMsg;

// Declarations
class uGUIWarehouseSelect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIWarehouseSelect : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_LIST = 1,
        FLOW_CHARA_SELECT_WAIT = 2,
        FLOW_CHARA_SELECT = 3,
        FLOW_MENU = 4,
        FLOW_END = 5,
    };
    enum
    {
        SEL_WAREHOUSE = 0,
        SEL_REWARD = 1,
        SEL_GM_REWARD = 2,
        SEL_EQUIP = 3,
        SEL_NUM = 4,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_ADJUST_CURSOR = 68,
    };
public:
    class MyDTI;
    struct stMain;
    struct stButton;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stButton
    {
    public:
        stButton();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsg;  // offset: 0x8
        cGUIObjPolygon* mpObjPolyMouseCollision;  // offset: 0x10
        cGUIObjNull* mpObjNullPointer;  // offset: 0x18
        bool mIsEnable;  // offset: 0x20
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitleSub;  // offset: 0x8
        uGUIWarehouseSelect::stButton mButton[4];  // offset: 0x10
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0xb0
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
    uGUIWarehouseSelect();
    virtual ~uGUIWarehouseSelect();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 17
private:
    void setFlowId(u32 flow_id);
    void setupWindowActive();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupList();
    void decideList();
    void adjustCursor();
    void setBtnFocus(u32 index);
    void updateCharaSelectWait();
    void setupCharaSelect();
    void updateCharaSelect();
    void setupMenu();
    void updateMenu();
    void eventDecide();
    void eventCancel();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    MT_CTSTR getMsg(u32 index);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    cGUIInstNull* mpInstNull;  // offset: 0x8d8
    uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x8e0
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x938
    MtVector2 mPointerPos;  // offset: 0x9d0
    u32 mFlowId;  // offset: 0x9d8
    stMain mMain;  // offset: 0x9e0
    cControl* mpDecideCtrl;  // offset: 0xae8
    cControl* mpCancelCtrl;  // offset: 0xaf0
    uGUIBase::cVerticalList* mpListCtrl;  // offset: 0xaf8
    uGUIBase* mpMenu;  // offset: 0xb00
    uGUISystemMsg* mpSystemMsg;  // offset: 0xb08
    u32 mPawnId;  // offset: 0xb10
public:
    static MyDTI DTI;
};

inline void* uGUIWarehouseSelect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "sNetworkExt.h"
#include "uGUISystemMsg.h"

inline void uGUIWarehouseSelect::adjustCursor() {
    u32 index = (mpListCtrl != nullptr) ? mpListCtrl->getCurrentPos() : 0;
    setBtnFocus(index);
    if (index < SEL_NUM) {
        mPointerPos = getObjectScreenPos(mMain.mButton[index].mpObjNullPointer, MtVector3::Zero);
    }
}

inline void uGUIWarehouseSelect::decideList() {
    const u32 select = mpListCtrl != nullptr ? mpListCtrl->getCurrentPos() : 0;
    switch (select) {
    case SEL_WAREHOUSE:
    case SEL_REWARD:
    case SEL_GM_REWARD:
        setFlowId(FLOW_MENU);
        break;
    case SEL_EQUIP:
        setFlowId(FLOW_CHARA_SELECT_WAIT);
        break;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
}

inline void uGUIWarehouseSelect::eventAdjustCursor() {
    if (mFlowId == FLOW_LIST) {
        adjustCursor();
    }
}

inline void uGUIWarehouseSelect::eventCancel() {
    if (mFlowId == FLOW_CHARA_SELECT_WAIT) {
        setFlowId(FLOW_LIST);
    } else if (mFlowId == FLOW_LIST) {
        setFlowId(FLOW_END);
    }
}

inline void uGUIWarehouseSelect::eventDecide() {
    if (mFlowId == FLOW_LIST) {
        decideList();
    }
}

inline MtAllocator* uGUIWarehouseSelect::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIWarehouseSelect::DTI);
}

inline MT_CTSTR uGUIWarehouseSelect::getMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline void* uGUIWarehouseSelect::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIWarehouseSelect::DTI.getID());
}

inline void uGUIWarehouseSelect::setupWindowActive() {
    switch (mFlowId) {
        case FLOW_NONE:
        case FLOW_END:
            break;
        case FLOW_CHARA_SELECT:
            if (mpSystemMsg != nullptr && !mpSystemMsg->isWindowActive()) {
                mpSystemMsg->setWindowActive(true);
            }
            break;
        case FLOW_MENU:
            if (mpMenu != nullptr && !mpMenu->isWindowActive()) {
                mpMenu->setWindowActive(true);
            }
            break;
        default:
            setWindowActive(true);
            break;
    }
}

inline uGUIWarehouseSelect::uGUIWarehouseSelect() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpInstNull(nullptr), mPointerPos(MtVector2::Zero), mFlowId(FLOW_NONE), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpListCtrl(nullptr), mpMenu(nullptr), mpSystemMsg(nullptr), mPawnId(0u) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIWarehouseSelect"), 0u, true);
}

inline void uGUIWarehouseSelect::updateCharaSelectWait() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mStatus[cNetGameServer::COM_GET_MYPAWN_LIST] != sNetworkExt::NET_STAT_REQ) {
        setFlowId(FLOW_CHARA_SELECT);
    }
}

inline uGUIWarehouseSelect::stButton::stButton() : mpInstAnim(nullptr), mpObjMsg(nullptr), mpObjPolyMouseCollision(nullptr), mpObjNullPointer(nullptr), mIsEnable(true) {
}

inline uGUIWarehouseSelect::stMain::stMain() : mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr) {
}

inline void uGUIWarehouseSelect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIWarehouseSelect::DTI)->memFree(p_addr);
}
