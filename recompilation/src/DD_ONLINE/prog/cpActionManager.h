#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cActList.h"
#include "cDelegate.h"
#include "cpComponent.h"
#include "../../generated/shared/nAction.h"
#include "nActionManager.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cActList;
class cActNetParam;
class cActParam;
class cAction;
class cEmActBase;
class cEmActCaughtEscape;
class cEmActChanceDown;
class cEmActDown;
class cEmActMotPlay;
class cEmActReturnTerritoryWarp;
class cEmActShrink;
class cHitInfoAfter;
class cHmActCaughtEscape;
class cHumanActBaphometEXMWarp;
class cHumanActDown;
class cHumanActEnemyClimbEnd;
class cHumanActErosionRescue;
class cHumanActNpcTurn;
class cHumanActSetMotion;
class cHumanActSetNpcMotMyRoom;
class cHumanActSetNpcMotion;
class cHumanActStone;
class cHumanActWallClimbBase;
class cHumanActWallClimbBegin;
class cHumanActWallClimbBeginTop;
class cJob01Custom13;
class cJob01Custom13CancelAttack;
class cJob09Custom06;
class cJob09Custom08;
class cMockActPauseStop;
class cMockActWait;
namespace nActionManager { struct stActExParam; }
class rActionParam;
class uDDOModel;
class uEm015720;

// Declarations
class cpActionManager;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpActionManager : public cpComponent
{
    friend class cEmActBase;
    friend class cEmActCaughtEscape;
    friend class cEmActChanceDown;
    friend class cEmActDown;
    friend class cEmActMotPlay;
    friend class cEmActReturnTerritoryWarp;
    friend class cEmActShrink;
    friend class cHmActCaughtEscape;
    friend class cHumanActBaphometEXMWarp;
    friend class cHumanActDown;
    friend class cHumanActEnemyClimbEnd;
    friend class cHumanActErosionRescue;
    friend class cHumanActNpcTurn;
    friend class cHumanActSetMotion;
    friend class cHumanActSetNpcMotMyRoom;
    friend class cHumanActSetNpcMotion;
    friend class cHumanActStone;
    friend class cHumanActWallClimbBase;
    friend class cHumanActWallClimbBegin;
    friend class cHumanActWallClimbBeginTop;
    friend class cJob01Custom13;
    friend class cJob01Custom13CancelAttack;
    friend class cJob09Custom06;
    friend class cJob09Custom08;
    friend class cMockActPauseStop;
    friend class cMockActWait;
    friend class uEm015720;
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
    cpActionManager();
    virtual ~cpActionManager();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    void setID(s32 id);
    s32 getID();
    void addActionManager(cpActionManager* pActMgr);
    cpActionManager* getActionManager(u32 id);
    virtual void setup();  // vtable slot 6
    void update();
    virtual void kill();  // vtable slot 8
    virtual void updatePtr();  // vtable slot 9
    virtual void updateEfcHandle();  // vtable slot 10
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 11
    void compMoveAfter();
    void setActionList(u32 bank, const cActList* pTbl, rActionParam* pActionParamRes);
    bool isCommuAction(u32 actNo);
    void callPreInit(u32 actNo);
    void setAction(u32 ActNo, bool replace_act_param, u32 uparam0, u32 uparam1, u32 uparam2, u32 uparam3, f32 fparam0, f32 fparam1, f32 fparam2, f32 fparam3);
    const nActionManager::stActExParam* getActExParam();
    void setActExParam(u32 no, u32 param);
    void setActExParam(u32 no, f32 param);
    cAction* getAction();
    u32 getActionNo();
    u32 getActionNoOld();
    u32 getRequestActionNo();
    void setActionNoOld(u32);
    const cActParam* getActParam();
    const cActParam* getActParam(u32 ActNo);
    const cActNetParam* getActNetParam();
    const cActNetParam* getActNetParam(u32 ActNo);
    u32 getActionNo_PreInit() const;
    u32 getActionNoOld_PreInit() const;
    const cActParam* getActParam_PreInit();
    const cActNetParam* getActNetParam_PreInit();
    const cActParam* getActParamOld_PreInit();
    const cActNetParam* getActNetParamOld_PreInit();
    void clearActPrio();
    void clearActReqPrio();
    nAction::ACT_PRIO getActPrio();
    void setActPrio(nAction::ACT_PRIO prio);
    nAction::ACT_PRIO getActReqPrio();
    void setActReqPrio(nAction::ACT_PRIO prio);
    bool checkPriority(nAction::ACT_PRIO prio, cHitInfoAfter* pHitInfo, bool eqFaild);
    const cActList* getActList(u32 bank) const;
    void setEndAction(bool end);
    bool isEndAction();
    void endAction();
    void endActionNoSend();
protected:
    bool isPreInit() const;
public:
    cDelegate_1<void, cpActionManager*> callbackEndAction;  // offset: 0x50
    cDelegate_1<void, cpActionManager*> callbackChangeAction;  // offset: 0x68
    cDelegate_1<void, int> setState;  // offset: 0x80
protected:
    const cActList* mpActList[16];  // offset: 0x98
    rActionParam* mpActionParam[16];  // offset: 0x118
    uDDOModel* mpModel;  // offset: 0x198
    u32 mActNo;  // offset: 0x1a0
    u32 mActNoOld;  // offset: 0x1a4
    nActionManager::stActExParam mActExParam;  // offset: 0x1a8
    bool mIsUseActExParam;  // offset: 0x1cc
    cActParam mActExParamActList;  // offset: 0x1d0
    nAction::ACT_PRIO mReqPrio;  // offset: 0x1f8
    nAction::ACT_PRIO mPrio;  // offset: 0x1fc
    u32 mRequestActNo;  // offset: 0x200
    cAction* mpAction;  // offset: 0x208
    bool mEndAction;  // offset: 0x210
    bool mIsSetAction;  // offset: 0x211
    u32 mID;  // offset: 0x214
    cpActionManager* mpTop;  // offset: 0x218
    cpActionManager* mpNext;  // offset: 0x220
    bool mIsPreinit;  // offset: 0x228
    u32 mActNo_PreInit;  // offset: 0x22c
    u32 mActNoOld_PreInit;  // offset: 0x230
public:
    static MyDTI DTI;
};

inline void* cpActionManager::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cpActionManager::getRequestActionNo() {
    return this->mRequestActNo;
}

inline void cpActionManager::clearActPrio() {
    this->mPrio = static_cast<nAction::ACT_PRIO>(1);
}

inline nAction::ACT_PRIO cpActionManager::getActPrio() {
    return this->mPrio;
}

inline const cActList* cpActionManager::getActList(u32 bank) const {
    return this->mpActList[bank];
}

inline bool cpActionManager::isEndAction() {
    return this->mEndAction;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sAreaExt.h"

inline void cpActionManager::clearActReqPrio() {
    mReqPrio = nAction::PRIO_LOWEST;
    mPrio = nAction::PRIO_LOWEST;
}

inline void cpActionManager::endAction() {
    // unproven
    setEndAction(true);
    callbackEndAction(this);
}

inline const nActionManager::stActExParam* cpActionManager::getActExParam() {
    // unproven
    return &mActExParam;
}

inline bool cpActionManager::isCommuAction(u32 actNo) {
    const cActNetParam* pParam = getActNetParam(actNo);
    if (pParam != nullptr && pParam->getMsg() != 0) {
        if (pParam->getMsg() != 0x80 || !static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
            return true;
        }
    }
    return false;
}

inline void cpActionManager::setActReqPrio(nAction::ACT_PRIO prio) {
    mReqPrio = prio;
}

inline void cpActionManager::setEndAction(bool end) {
    // unproven
    mEndAction = end;
}

inline MtAllocator* cpActionManager::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpActionManager::DTI);
}

inline void cpActionManager::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpActionManager::DTI)->memFree(p_addr);
}
