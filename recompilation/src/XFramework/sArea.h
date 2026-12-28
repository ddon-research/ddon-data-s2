#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cSystem.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class aStage;
class cArea;
class cCycleQuestManagerBase;
class cFSMBase;
class cFSMCamEv;
class cFSMEvent;
class cFSMOrder;
class cFSMUnit;
class cFurniture;
class cHumanActLost;
class cLayoutSet;
class cLayoutSetEnemy;
class cMenuPartyList;
class cMenuSubMenu;
class cNetGameServer;
class cQuestTask;
class cSeedGameSvConnection;
class cSplitLot;
class cTalkStateOrbPlPowerUp;
class cTalkStateOrbPlPowerUp2;
class cTalkStatePartnerPawn;
class cTalkStatePawnRevive;
class cpFsmCtrl;
class cpJob10;
class cpOmDropItem;
class cpOmGather;
class cpOmLever;
class cpOmMine;
class cpOmOutPost;
class cpOmPawnDrop;
class cpOmTreasureBox;
class cpOmWarp;
class cpStatusChange;
class cpTalk;
class cpWaypoint;
namespace nFsm { class cCameraCtrl; }
namespace nSessionManager { class cNetSessionManager; }
class sBenchmark;
class sEventManager;
class sGUIExt;
class sGame;
class sItemManager;
class sMarker;
class sMyRoom;
class sNpcManager;
class sOccluderEx;
class sQuestManagerExt;
class sSetManager;
class sSoundExt;
class sSoundManager;
class sTalkManager;
class sWorldOffset;
class uControl;
class uControlNpc;
class uEnemy;
class uGUIAnnounce;
class uGUIAreaMaster;
class uGUIContentsBoard;
class uGUIGaugeEnemy;
class uGUIGaugeEnemyBoss;
class uGUIGaugeNpc;
class uGUIGaugeNpcBase;
class uGUIItemBase01;
class uGUINewspaper;
class uGUIPopTopSel;
class uHuman;
class uShlArrow;
class uStageCraftPawnCtrl;
class uStageJointCtrl;
class uStageJointMdl;
class uStageMyRoom;

// Declarations
class sArea;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

// Functions the classes below befriend, declared first
namespace nDDOUtility { void requestOnTutorialFlg(s32 questTarget); }

class sArea : public cSystem
{
    friend class aStage;
    friend class cCycleQuestManagerBase;
    friend class cFSMBase;
    friend class cFSMCamEv;
    friend class cFSMEvent;
    friend class cFSMOrder;
    friend class cFSMUnit;
    friend class cFurniture;
    friend class cHumanActLost;
    friend class cLayoutSet;
    friend class cLayoutSetEnemy;
    friend class cMenuPartyList;
    friend class cMenuSubMenu;
    friend class cNetGameServer;
    friend class cQuestTask;
    friend class cSeedGameSvConnection;
    friend class cSplitLot;
    friend class cTalkStateOrbPlPowerUp;
    friend class cTalkStateOrbPlPowerUp2;
    friend class cTalkStatePartnerPawn;
    friend class cTalkStatePawnRevive;
    friend class cpFsmCtrl;
    friend class cpJob10;
    friend class cpOmDropItem;
    friend class cpOmGather;
    friend class cpOmLever;
    friend class cpOmMine;
    friend class cpOmOutPost;
    friend class cpOmPawnDrop;
    friend class cpOmTreasureBox;
    friend class cpOmWarp;
    friend class cpStatusChange;
    friend class cpTalk;
    friend class cpWaypoint;
    friend void nDDOUtility::requestOnTutorialFlg(s32 questTarget);
    friend class nFsm::cCameraCtrl;
    friend class nSessionManager::cNetSessionManager;
    friend class sBenchmark;
    friend class sEventManager;
    friend class sGUIExt;
    friend class sGame;
    friend class sItemManager;
    friend class sMarker;
    friend class sMyRoom;
    friend class sNpcManager;
    friend class sOccluderEx;
    friend class sQuestManagerExt;
    friend class sSetManager;
    friend class sSoundExt;
    friend class sSoundManager;
    friend class sTalkManager;
    friend class sWorldOffset;
    friend class uControl;
    friend class uControlNpc;
    friend class uEnemy;
    friend class uGUIAnnounce;
    friend class uGUIAreaMaster;
    friend class uGUIContentsBoard;
    friend class uGUIGaugeEnemy;
    friend class uGUIGaugeEnemyBoss;
    friend class uGUIGaugeNpc;
    friend class uGUIGaugeNpcBase;
    friend class uGUIItemBase01;
    friend class uGUINewspaper;
    friend class uGUIPopTopSel;
    friend class uHuman;
    friend class uShlArrow;
    friend class uStageCraftPawnCtrl;
    friend class uStageJointCtrl;
    friend class uStageJointMdl;
    friend class uStageMyRoom;
public:
    class MyDTI;
    class AreaInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class AreaInfo : public MtObject
    {
        friend class sArea;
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
        AreaInfo();
        MT_CTSTR getName() const;
        const MtDTI& getAreaDTI() const;
        sArea::AreaInfo* getNext();
        sArea::AreaInfo* getPrev();
        sArea::AreaInfo* getParent();
        sArea::AreaInfo* getChild();
    protected:
        MT_CTSTR mName;  // offset: 0x8
        const MtDTI* mpDTI;  // offset: 0x10
        sArea::AreaInfo* mpParent;  // offset: 0x18
        sArea::AreaInfo* mpChild;  // offset: 0x20
        sArea::AreaInfo* mpNext;  // offset: 0x28
        sArea::AreaInfo* mpPrev;  // offset: 0x30
    public:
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
    sArea();
    virtual ~sArea();
    virtual void move();  // vtable slot 7
    virtual void reload();  // vtable slot 10
    virtual void reset();  // vtable slot 6
    virtual void jump(const MtDTI& dti);  // vtable slot 11
    void jumpUp();
    virtual void createMenu(MtPropertyList& s);  // vtable slot 8
    static sArea* getInstance();
    AreaInfo* getAreaInfo(const MtDTI& dti);
    cArea* getArea(u32 pt) const;
    u32 getAreaCount() const;
    u32 getAreaNum() const;
    void setArea(cArea* p, u32 pt);
    void setAreaNum(u32);
protected:
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void createAreaInfo(const MtDTI& dti);
    virtual void setupArea(const MtDTI* pdti);  // vtable slot 12
    void addMenu(MtPropertyList& s, AreaInfo* pinfo);
protected:
    AreaInfo mAreaInfo[512];  // offset: 0x18
    u32 mAreaNum;  // offset: 0x7018
    u32 mAreaPt;  // offset: 0x701c
    const MtDTI* mpJumpArea;  // offset: 0x7020
    cArea* mpArea[8];  // offset: 0x7028
public:
    static MyDTI DTI;
protected:
    static sArea* mpInstance;
    static const s32 MAX_AREAINFO = 512;
    static const s32 MAX_STACK = 8;
};

inline void* sArea::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sArea* sArea::getInstance() {
    return ::sArea::mpInstance;
}

inline cArea* sArea::getArea(u32 pt) const {
    return this->mpArea[pt];
}

inline u32 sArea::getAreaNum() const {
    return 8;
}

inline void sArea::setArea(cArea* p, u32 pt) {
    this->mpArea[pt] = p;
}

inline void* sArea::AreaInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sArea::AreaInfo::AreaInfo() {
    this->mName = "";
    this->mpPrev = nullptr;
    this->mpNext = nullptr;
    this->mpChild = nullptr;
    this->mpParent = nullptr;
    this->mpDTI = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline u32 sArea::getAreaCount() const {
    return mAreaPt;
}

inline const MtDTI& sArea::AreaInfo::getAreaDTI() const {
    return *mpDTI;
}

inline sArea::AreaInfo* sArea::AreaInfo::getChild() {
    return mpChild;
}

inline MT_CTSTR sArea::AreaInfo::getName() const {
    // unproven
    return mName;
}

inline sArea::AreaInfo* sArea::AreaInfo::getNext() {
    return mpNext;
}

inline void sArea::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sArea::DTI)->memFree(p_addr);
}

inline void* sArea::AreaInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sArea::AreaInfo::DTI)->memAlloc(sz, align, ::sArea::AreaInfo::DTI.::MtDTI::mID);
}

inline void sArea::AreaInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sArea::AreaInfo::DTI)->memFree(p_addr);
}
