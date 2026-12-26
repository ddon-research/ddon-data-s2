#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "uGUIBase.h"

// Forward declarations
class CDataCommonU32;
class CDataJobOrbDevoteElement;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cDraw;
class cEfcHandle;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjTexture;
class rEffectProvider;
class rGUI;
class rSoundRequest;
class uGUIJobSelectCommon;
class uGUISystemMsg;

// Declarations
class uGUIJobOrbTree;

// Type aliases from DWARF
using CJobOrbDevoteElement = CDataJobOrbDevoteElement;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uGUIJobOrbTree : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_SERVER_WAIT = 1,
        FLOW_JOB_LIST = 2,
        FLOW_SELECT_WAIT = 3,
        FLOW_SELECT = 4,
        FLOW_CONFIRM = 5,
        FLOW_GET_ANIMATION = 6,
        FLOW_END = 7,
    };
    enum
    {
        GMD_MENU = 0,
        GMD_GAIN_NAME = 1,
        GMD_GAIN_INFO = 2,
        GMD_ABILITY = 3,
    };
    enum
    {
        REQ_FLAG_GET_JOB_ORB_TREE_LIST = 0,
        REQ_FLAG_GET_JOB_ORB_TREE_ELEMENT_LIST = 1,
        REQ_FLAG_RELEASE_JOB_ORB_TREE_ELEMENT = 2,
        REQ_FLAG_NUM = 3,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_ADJUST_CURSOR = 68,
        INPUTEVENT_WARP_CURSOR = 69,
    };
    enum
    {
        ITEM_TYPE_SPHERE = 0,
        ITEM_TYPE_LINE = 1,
    };
public:
    class MyDTI;
    struct stVariable;
    struct stMain;
    struct stList;
    class cSphereItem;
    class cLineItem;
    struct stLineItem;
    struct stLineInfo;
    struct stExplain;
    struct stJob;
    class cSphereInfo;
    class cLineInfo;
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
        s32 mParam_ofst_list_x;  // offset: 0x0
        s32 mParam_ofst_list_y;  // offset: 0x4
        s32 mParam_scrbar;  // offset: 0x8
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIObjMessage* mpObjMsgOrbNum;  // offset: 0x0
        cGUIObjMessage* mpObjMsgHaveOrb;  // offset: 0x8
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x10
    };
public:
    class cSphereItem : public uGUIBase::cScrollListItemBase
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
        cSphereItem();
        virtual ~cSphereItem() {}
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIObjNull* mpObjNullText;  // offset: 0x60
        cGUIObjNull* mpObjNullCategory;  // offset: 0x68
        cGUIObjNull* mpObjNullFocus;  // offset: 0x70
        cGUIObjMessage* mpObjMsgOrbNum;  // offset: 0x78
        uGUIBase::cReferenceUIIconQuest mQuestIcon;  // offset: 0x80
        static MyDTI DTI;
    };
public:
    struct stLineItem
    {
    public:
        stLineItem();
        void setVisible(const uGUIJobOrbTree::stLineInfo& info);
        void hide();
    public:
        cGUIObjTexture* mpObjTex;  // offset: 0x0
        cGUIObjTexture* mpObjTexBase;  // offset: 0x8
        cGUIObjTexture* mpObjTexBG;  // offset: 0x10
    };
public:
    struct stLineInfo
    {
    public:
        stLineInfo();
        void set(bool is_visible, bool is_active);
    public:
        bool mIsVisible;  // offset: 0x0
        bool mIsActive;  // offset: 0x1
    };
public:
    struct stExplain
    {
    public:
        stExplain();
    public:
        cGUIInstAnimation* mpInstAnimOrb;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimExp;  // offset: 0x8
        cGUIObjMessage* mpObjMsgOrb;  // offset: 0x10
        cGUIObjMessage* mpObjMsgName;  // offset: 0x18
        cGUIObjMessage* mpObjMsgExplain;  // offset: 0x20
        cGUIObjMessage* mpObjMsgTotalLevel00;  // offset: 0x28
        cGUIObjMessage* mpObjMsgTotalLevel01;  // offset: 0x30
        u32 mDispElementId;  // offset: 0x38
    };
public:
    struct stJob
    {
    public:
        stJob();
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x0
        cGUIObjMessage* mpObjMsgLv;  // offset: 0x8
        cGUIObjMessage* mpObjMsgLvUnit;  // offset: 0x10
        cGUIObjMessage* mpObjMsgRate;  // offset: 0x18
        u32 mJobId;  // offset: 0x20
        uGUIBase::cReferenceUIIconJob mIcon;  // offset: 0x28
    };
public:
    class cSphereInfo : public uGUIBase::cScrollListInfoBase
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
        cSphereInfo();
        inline virtual ~cSphereInfo();
    public:
        const CJobOrbDevoteElement* mpData;  // offset: 0x28
        MtTypedArray<uGUIJobOrbTree::cSphereInfo> mNext;  // offset: 0x30
        MtTypedArray<uGUIJobOrbTree::cSphereInfo> mPrev;  // offset: 0x50
        u32 mIndex;  // offset: 0x70
        u8 mPosX;  // offset: 0x74
        u8 mPosY;  // offset: 0x75
        bool mIsConnect;  // offset: 0x76
        bool mIsEnoughOrb;  // offset: 0x77
        bool mIsQuestClear;  // offset: 0x78
        static MyDTI DTI;
    };
public:
    class cLineInfo : public uGUIBase::cScrollListInfoBase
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
        cLineInfo();
        virtual ~cLineInfo() {}
    public:
        uGUIJobOrbTree::stLineInfo mUp[7];  // offset: 0x25
        uGUIJobOrbTree::stLineInfo mDown[7];  // offset: 0x33
        uGUIJobOrbTree::stLineInfo mLeft[6];  // offset: 0x41
        uGUIJobOrbTree::stLineInfo mRight[6];  // offset: 0x4d
        static MyDTI DTI;
        static const u32 vertical_num = 7;
        static const u32 horizon_num = 6;
    };
public:
    class cLineItem : public uGUIBase::cScrollListItemBase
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
        cLineItem();
        virtual ~cLineItem() {}
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        uGUIJobOrbTree::stLineItem mUp[7];  // offset: 0x60
        uGUIJobOrbTree::stLineItem mDown[7];  // offset: 0x108
        uGUIJobOrbTree::stLineItem mLeft[6];  // offset: 0x1b0
        uGUIJobOrbTree::stLineItem mRight[6];  // offset: 0x240
        static MyDTI DTI;
        static const u32 vertical_num = 7;
        static const u32 horizon_num = 6;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstNull* mpInstNullFocus;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimFocus;  // offset: 0x8
        cGUIObjPolygon* mpObjPolyMask;  // offset: 0x10
        uGUIBase::cScrollList mListCtrl;  // offset: 0x20
        uGUIJobOrbTree::cSphereItem mSphere[30];  // offset: 0x2d0
        uGUIJobOrbTree::cLineItem mLine[5];  // offset: 0x2c10
        u32 mSetupJobId;  // offset: 0x3a20
        static const u32 x_max = 7;
        static const u32 sphere_num = 30;
        static const u32 line_num = 5;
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
    uGUIJobOrbTree();
    virtual ~uGUIJobOrbTree();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 17
    virtual void draw(cDraw* pDraw);  // vtable slot 12
private:
    void setFlowId(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupJobList();
    bool isReleasedJob(u32 job_id);
    void updateJobList();
    void initJob(u32 job_id);
    void setupPercent();
    void setupHaveOrb();
    void setupExplain(cSphereInfo* pInfo);
    void setupExplain();
    void hideExplain();
    void setupTree();
    void checkEnable();
    bool isConnect(const MtTypedArray<cSphereInfo>& prev_list);
    void setupLine();
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cSphereInfo* getInfo(u32 index);
    cSphereInfo* getCurrentInfo();
    cSphereInfo* getInfoFromElementId(u32 id);
    void adjustTreeCursor();
    void setupConfirm();
    void updateConfirm();
    void setupGetAnimation();
    void updateGetAnimation();
    void requestNotice();
    void eventDecide();
    void eventCancel();
    void eventAdjustCursor();
    void eventWarpCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlWarpCursor(cControl::Message* msg);
    bool evCtrlScrl(cControl::Message* msg);
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestServer(u32 next_flow_id);
    void requestNext();
    bool requestGetJobOrbTreeList();
    void callbackGetJobOrbTreeList();
    bool requestGetJobOrbTreeElementList();
    void callbackGetJobOrbTreeElementList();
    bool requestReleaseJobOrbTreeElement();
    void callbackReleaseJobOrbTreeElement();
    void requestGetJobOrbTreeElementListEx(u32 job_id);
    void callbackGetJobOrbTreeElementListEx();
    void setupReceivedElementList();
    void loadQuestArchive(u32 job_id);
    bool isCompleteLoadQuestArchive(u32 job_id);
protected:
    virtual void adjustScale() {}  // vtable slot 84
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rSoundRequest* mpSoundRes;  // offset: 0x8d0
    rEffectProvider* mpEffectRes;  // offset: 0x8d8
    MtTypedArray<cEfcHandle> mEffectHandle;  // offset: 0x8e0
    u32 mFlowId;  // offset: 0x900
    u32 mFlowIdNext;  // offset: 0x904
    u32 mRequestFlag;  // offset: 0x908
    stVariable mVar;  // offset: 0x90c
    stMain mMain;  // offset: 0x918
    stList mList;  // offset: 0x9c0
    stExplain mExp;  // offset: 0x43f0
    stJob mJob;  // offset: 0x4430
    u32 mRequestJobId;  // offset: 0x44b0
    u32 mNextRequestJobId;  // offset: 0x44b4
    u32 mElementId;  // offset: 0x44b8
    bool mIsLoading;  // offset: 0x44bc
    bool mIsGetOrb;  // offset: 0x44bd
    MtTypedArray<CDataJobOrbDevoteElement> mElementList[10];  // offset: 0x44c0
    MtTypedArray<CDataCommonU32> mQuestIdList[10];  // offset: 0x4600
    cControl* mpDecideCtrl;  // offset: 0x4740
    cControl* mpCancelCtrl;  // offset: 0x4748
    cControl* mpTreeCtrl;  // offset: 0x4750
    uGUIJobSelectCommon* mpJobSelect;  // offset: 0x4758
    uGUISystemMsg* mpSystemMsg;  // offset: 0x4760
    MtStringEx<512> mTempStr;  // offset: 0x4768
public:
    static MyDTI DTI;
};

inline void* uGUIJobOrbTree::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIJobOrbTree::cSphereItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobOrbTree::cSphereItem::cSphereItem() : mpObjMsgOrbNum(static_cast<cGUIObjMessage*>(nullptr)), mpObjNullFocus(static_cast<cGUIObjNull*>(nullptr)), mpObjNullCategory(static_cast<cGUIObjNull*>(nullptr)), mpObjNullText(static_cast<cGUIObjNull*>(nullptr)), mpInstAnim(static_cast<cGUIInstAnimation*>(nullptr)) {
    this->::uGUIBase::cScrollListItemBase::mItemType = 0;
}

inline void* uGUIJobOrbTree::cLineItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobOrbTree::stLineInfo::stLineInfo() {
    this->mIsVisible = false;
    this->mIsActive = false;
}

inline uGUIJobOrbTree::stExplain::stExplain() {
    this->mDispElementId = 0;
    this->mpObjMsgTotalLevel01 = nullptr;
    this->mpObjMsgTotalLevel00 = nullptr;
    this->mpObjMsgExplain = nullptr;
    this->mpObjMsgName = nullptr;
    this->mpObjMsgOrb = nullptr;
    this->mpInstAnimExp = nullptr;
    this->mpInstAnimOrb = nullptr;
}

inline uGUIJobOrbTree::stJob::stJob() : mJobId(0u), mpObjMsgRate(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvUnit(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLv(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)) {
}

inline void* uGUIJobOrbTree::cSphereInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobOrbTree::cSphereInfo::~cSphereInfo() {
}

inline void* uGUIJobOrbTree::cLineInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobOrbTree::cLineInfo::cLineInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->::uGUIBase::cScrollListInfoBase::mItemType = 1;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool uGUIJobOrbTree::isRequest(u32 flag) {
    return (mRequestFlag & (1u << flag)) != 0;
}

inline uGUIJobOrbTree::cLineItem::cLineItem() : mpInstAnim(nullptr) {
    // unproven
    mItemType = ITEM_TYPE_LINE;
}

inline uGUIJobOrbTree::stLineItem::stLineItem() : mpObjTex(nullptr), mpObjTexBase(nullptr), mpObjTexBG(nullptr) {
    // unproven
}

__attribute__((used)) inline uGUIJobOrbTree::stList::stList() : mpInstNullFocus(nullptr), mpInstAnimFocus(nullptr), mpObjPolyMask(nullptr), mSetupJobId(0u) {
    // unproven
}

inline uGUIJobOrbTree::stMain::stMain() : mpObjMsgOrbNum(nullptr), mpObjMsgHaveOrb(nullptr) {
}

inline uGUIJobOrbTree::stVariable::stVariable() : mParam_ofst_list_x(0), mParam_ofst_list_y(0), mParam_scrbar(0) {
    // unproven
}

inline void* uGUIJobOrbTree::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::DTI)->memAlloc(sz, align, ::uGUIJobOrbTree::DTI.::MtDTI::getID());
}

inline void uGUIJobOrbTree::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::DTI)->memFree(p_addr);
}

inline void* uGUIJobOrbTree::cSphereItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::cSphereItem::DTI)->memAlloc(sz, align, ::uGUIJobOrbTree::cSphereItem::DTI.::MtDTI::getID());
}

inline void uGUIJobOrbTree::cSphereItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::cSphereItem::DTI)->memFree(p_addr);
}

inline void uGUIJobOrbTree::cLineItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::cLineItem::DTI)->memFree(p_addr);
}

inline void uGUIJobOrbTree::cSphereInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::cSphereInfo::DTI)->memFree(p_addr);
}

inline void* uGUIJobOrbTree::cLineInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::cLineInfo::DTI)->memAlloc(sz, align, ::uGUIJobOrbTree::cLineInfo::DTI.::MtDTI::getID());
}

inline void uGUIJobOrbTree::cLineInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobOrbTree::cLineInfo::DTI)->memFree(p_addr);
}
