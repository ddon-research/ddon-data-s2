#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cGUIInstScissorMask;
class cGUIObjMessage;
namespace nGUI { struct FLOW; }
class rGUI;
class rSoundRequest;

// Declarations
class uGUIJobSelectCommon;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIJobSelectCommon : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_LIST = 1,
        FLOW_OUT = 2,
        FLOW_END = 3,
    };
    enum
    {
        MODE_DEFAULT = 0,
        MODE_JOB_ORB_TREE = 1,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
    };
public:
    class MyDTI;
    struct stVar;
    struct stMain;
    struct stList;
    class cListItem;
    class cListInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stVar
    {
    public:
        stVar();
    public:
        s32 mParam_cursor_y;  // offset: 0x0
        s32 mParam_cursor_x;  // offset: 0x4
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x0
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
        cGUIObjMessage* mpObjMsgLvUnit;  // offset: 0x58
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x60
        cGUIObjMessage* mpObjMsgName;  // offset: 0x68
        cGUIObjMessage* mpObjMsgValue;  // offset: 0x70
        uGUIBase::cReferenceUIIconJob mIcon;  // offset: 0x78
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
        cListInfo();
        virtual ~cListInfo() {}
    public:
        u32 mJobId;  // offset: 0x28
        u32 mLv;  // offset: 0x2c
        u32 mValue;  // offset: 0x30
        s32 mSortId;  // offset: 0x34
        bool mIsEnable;  // offset: 0x38
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstScissorMask* mpInstScissorMask;  // offset: 0x0
        uGUIJobSelectCommon::cListItem mListItem[16];  // offset: 0x8
        uGUIBase::cScrollList mListCtrl;  // offset: 0xd10
        MtTypedArray<uGUIJobSelectCommon::cListInfo> mListInfo;  // offset: 0xfc0
        static const u32 list_num = 16;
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
    uGUIJobSelectCommon();
    virtual ~uGUIJobSelectCommon();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    void setMode(u32 mode = 1);
    void addListInfo(cListInfo* pInfo);
    void clearListInfo();
    void setJobId(u32 job_id);
    u32 getJobId();
    bool isDecide();
private:
    void setFlowId(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupList();
    void setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItem);
    cListInfo* getListInfo();
    cListInfo* getListInfo(u32 index);
    void setupOut();
    virtual void evChangeFlow(const nGUI::FLOW* pNewFlow, const nGUI::FLOW* pNowFlow);  // vtable slot 47
    void eventDecide();
    void eventCancel();
    void adjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    bool evCtrlScrl(cControl::Message* msg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rSoundRequest* mpSoundRes;  // offset: 0x8d0
    u32 mJobId;  // offset: 0x8d8
    bool mIsDecide;  // offset: 0x8dc
    u32 mFlowId;  // offset: 0x8e0
    u32 mMode;  // offset: 0x8e4
    bool mIsOutEnd;  // offset: 0x8e8
    stVar mVar;  // offset: 0x8ec
    stMain mMain;  // offset: 0x8f8
    stList mList;  // offset: 0x900
    cControl* mpDecideCtrl;  // offset: 0x18e0
    cControl* mpCancelCtrl;  // offset: 0x18e8
public:
    static MyDTI DTI;
};

inline void* uGUIJobSelectCommon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIJobSelectCommon::setMode(u32 mode) {
    this->mMode = 1;
}

inline void uGUIJobSelectCommon::setJobId(u32 job_id) {
    this->mJobId = job_id;
}

inline u32 uGUIJobSelectCommon::getJobId() {
    return this->mJobId;
}

inline uGUIJobSelectCommon::stVar::stVar() {
    this->mParam_cursor_y = 0;
    this->mParam_cursor_x = 0;
}

inline void* uGUIJobSelectCommon::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobSelectCommon::cListItem::cListItem() : mpObjMsgValue(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvUnit(static_cast<cGUIObjMessage*>(nullptr)) {
}

inline void* uGUIJobSelectCommon::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobSelectCommon::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mJobId = 0;
    this->mLv = 0;
    this->mValue = 0;
    this->mSortId = -1;
    this->mIsEnable = true;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIJobSelectCommon::addListInfo(uGUIJobSelectCommon::cListInfo* pInfo) {
    mList.mListInfo.add(pInfo);
}

inline bool uGUIJobSelectCommon::isDecide() {
    return mIsDecide;
}

inline void uGUIJobSelectCommon::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) { mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpCancelCtrl != nullptr) { mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (flow_id == FLOW_LIST) {
        if (mpDecideCtrl != nullptr) { mpDecideCtrl->setFocus(true); }
        if (mpCancelCtrl != nullptr) { mpCancelCtrl->setFocus(true); }
        if (mpDecideCtrl != nullptr) { mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpCancelCtrl != nullptr) { mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        setupList();
    }
}

inline uGUIJobSelectCommon::stList::stList() : mpInstScissorMask(nullptr) {
    mListInfo.setAutoDelete(true);
}

inline uGUIJobSelectCommon::stMain::stMain() : mpObjMsgTitle(nullptr) {
}

inline MtAllocator* uGUIJobSelectCommon::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobSelectCommon::DTI);
}

inline void uGUIJobSelectCommon::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobSelectCommon::DTI)->memFree(p_addr);
}

inline void* uGUIJobSelectCommon::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobSelectCommon::cListItem::DTI)->memAlloc(sz, align, ::uGUIJobSelectCommon::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIJobSelectCommon::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobSelectCommon::cListItem::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIJobSelectCommon::cListInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobSelectCommon::cListInfo::DTI);
}
