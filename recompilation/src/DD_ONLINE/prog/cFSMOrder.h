#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cFSMBase.h"
#include "nEnemyID.h"

// Forward declarations
struct MT_ENUM;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
namespace nFsm { class cCameraCtrl; }
class uControlEnemy;
class uEnemy;
class uHumanEnemy;

// Declarations
class cFSMOrder;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cFSMOrder : public cFSMBase
{
public:
    enum AHSTARTER_ENUM
    {
        AHSTARTER_PL = 0,
        AHSTARTER_CMC1 = 1,
        AHSTARTER_CMC2 = 2,
        AHSTARTER_CMC3 = 3,
        AHSTARTER_EM = 10,
        AHSTARTER_NONE = 1000,
    };
public:
    class MyDTI;
    class cLotLog;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cLotLog : public MtObject
    {
    public:
        cLotLog(s32 StageNo, s32 LotNo);
    public:
        s32 mStageNo;  // offset: 0x8
        s32 mLotNo;  // offset: 0xc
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
    void setAHStarter(u32 starter);
    u32 getAHStarter() const;
    virtual void callbackUpdate();  // vtable slot 7
    u32 stateUpdateJumpArea(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateJumpPosition(MtObject* pParam, MtObject* pCaller);
    u32 stateJumpPosition(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdatePlayBGM(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateStopBGM(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdatePlayStageBGM(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateCamera(MtObject* pParam, MtObject* pCaller);
    u32 stateCamera(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetLayout(MtObject* pParam, MtObject* pCaller);
    u32 stateCheckLayout(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateCallSchdlEv(MtObject* pParam, MtObject* pCaller);
    u32 stateCallSchdlEv(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateCallFsmEv(MtObject* pParam, MtObject* pCaller);
    u32 stateCallFsmEv(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetAreaHit(MtObject* pParam, MtObject* pCaller);
    u32 stateSetAreaHit(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateStartQuake(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateStopQuake(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateChangeBattleThink(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEffect(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetFade(MtObject* pParam, MtObject* pCaller);
    u32 stateUpdateSetEnemy(MtObject* pParam, MtObject* pCaller);
    uEnemy* createEnemy(nEnemy::ENEMY_ID enemyID, const MtVector3& pos, const MtVector3& angle, u32 uniqueId, MT_CTSTR filePath);
    uControlEnemy* createControlEnemy(u32 enemyId, u32 uniqueId, const MtVector3& pos, const MtVector3& angle, MT_CTSTR filePath);
    uHumanEnemy* createHumanEnemy(nEnemy::ENEMY_ID enemyID, const MtVector3& pos, const MtVector3& angle);
    u32 makeUniqueID();
    u32 makeUniqueID(u32 groupId, u32 layoutId);
protected:
    bool isCameraAnimationEnded() const;
    bool isCameraEnded() const;
    bool isEventEnded() const;
    bool isSceAreaHit() const;
    bool isSceAreaHitOut() const;
    bool isEndJumpPos() const;
    bool isCheckLayout() const;
    bool isNpcUnit(u32 npcId) const;
    u32 getNpcNum() const;
    s32 getStageNo() const;
public:
    cFSMOrder();
    virtual ~cFSMOrder();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 6
protected:
    virtual void createPropertyFSM(MtPropertyList& s);  // vtable slot 9
protected:
    u32 mAHStarter;  // offset: 0xb4
    u32 mGroupID;  // offset: 0xb8
    u32 mLayoutID;  // offset: 0xbc
    nFsm::cCameraCtrl* mpCamCtrl;  // offset: 0xc0
    MtTypedArray<cLotLog> mLotOnLog;  // offset: 0xc8
    bool mIsSceAreaHit;  // offset: 0xe8
    bool mIsSceAreaHitOld;  // offset: 0xe9
    bool mIsEndJumpPos;  // offset: 0xea
    bool mIsChkLot;  // offset: 0xeb
public:
    static MyDTI DTI;
    static const MT_ENUM tblEnumAHStarter[];
protected:
    static const u32 mGroupID_MIN = 257;
    static const u32 mGroupID_MAX = 500;
    static const u32 mLayoutID_MIN = 0;
    static const u32 mLayoutID_MAX = 31;
};

inline void* cFSMOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cFSMOrder::setAHStarter(u32 starter) {
    mAHStarter = starter;
}

inline cFSMOrder::cLotLog::cLotLog(s32 StageNo, s32 LotNo) : mStageNo(StageNo), mLotNo(LotNo) {
}

inline MtAllocator* cFSMOrder::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cFSMOrder::DTI);
}

inline void cFSMOrder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cFSMOrder::DTI)->memFree(p_addr);
}
