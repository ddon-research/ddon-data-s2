#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cArcLoader.h"
#include "cContextInterface.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "nNetMsgData.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector3;
class aStage;
class cAction;
class cContextCharacter;
class cContextInstance;
class cContextInterface;
class cCycle01QuestManager;
class cEmActNmlTraceMove;
class cFSMEvent;
class cFSMUnit;
class cGroupParam;
class cLayoutSetEnemy;
class cLayoutSetNpc;
class cOcdSleepChanceTime;
class cOcdSlow;
class cPlayerLoadManager;
class cQuestPersonalData;
class cSeedGameSvConnection;
class cStateActSittingChair;
class cTagArcLoad;
class cTalkStatePawnExpeditionSally;
class cpErosionEnemySmall;
class cpFsmCtrl;
class cpLayout;
class cpTalk;
namespace nLayout { struct stLayoutID; }
namespace nLayout { struct stSplitID; }
namespace nNetBase { class cNetBase; }
namespace nNetMsg { class cNetMsgCtrlAction; }
namespace nNetMsgData { struct stNetPos; }
class rArchive;
class sControlManager;
class sNpcManager;
class sSetManager;
class sTalkManager;
class uCharacter;
class uControlEnemy;
class uControlNpc;
class uDDOModel;
class uEnemy;
class uGUIGaugeNpcBase;
class uGUIMap;
class uNpc;
class uPlayer;
class uStageRevivalPawn;

// Declarations
class uControl;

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
using u8 = unsigned char;

class uControl : public cUnit
{
    friend class aStage;
    friend class cAction;
    friend class cCycle01QuestManager;
    friend class cEmActNmlTraceMove;
    friend class cFSMEvent;
    friend class cFSMUnit;
    friend class cLayoutSetEnemy;
    friend class cLayoutSetNpc;
    friend class cOcdSleepChanceTime;
    friend class cOcdSlow;
    friend class cPlayerLoadManager;
    friend class cQuestPersonalData;
    friend class cSeedGameSvConnection;
    friend class cStateActSittingChair;
    friend class cTalkStatePawnExpeditionSally;
    friend class cpErosionEnemySmall;
    friend class cpFsmCtrl;
    friend class cpLayout;
    friend class cpTalk;
    friend class nNetMsg::cNetMsgCtrlAction;
    friend class sControlManager;
    friend class sNpcManager;
    friend class sSetManager;
    friend class sTalkManager;
    friend class uCharacter;
    friend class uControlEnemy;
    friend class uControlNpc;
    friend class uEnemy;
    friend class uGUIGaugeNpcBase;
    friend class uGUIMap;
    friend class uNpc;
    friend class uPlayer;
    friend class uStageRevivalPawn;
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
    uControl();
    virtual ~uControl();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    static uControl* createControl(u8 ctrlType, u32 gitk, u32 uniqId);
    bool isPlayer();
    bool isPawn();
    bool isNpc();
    bool isEnemy();
    bool isOmModel();
    void setSelfDeleteContextInst(bool Set);
    void sendMasterParam();
protected:
    bool initialize(u32 gitk, u32 uniqId);
public:
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void connectModel(uDDOModel* pModel);
    void disconnectModel(bool IsKillModel);
    void reconnectModel(uDDOModel* pModel);
    void setCtrlType(u8 ctrlType);
    s32 getCtrlType();
    bool isMaster();
    uDDOModel* getObjModel();
    nNetBase::cNetBase* getNetRpc();
    cContextCharacter* getContext();
    cContextInstance* getContextInst();
    void setContextInst(cContextInstance* pContextInst);
    void resetContextInterface();
    void releaseContextInst();
    cContextInterface& getContextInterface();
    bool isCommunicate();
    void setIsCommunicate(bool f);
    void updateBossCondSendInterval();
private:
    void saveNetMessage();
    void sendSaveNetMessage();
    void releaseSaveNetMessage();
    void updateSendInterval();
    void sendNetMessage();
public:
    bool isFirstReceive();
    void onFirstReceive();
    bool isSaveSendAct();
private:
    void offFirstReceive();
    bool isUpdateAction();
    void setIsUpdateAction(bool);
public:
    void setOwner(uDDOModel* pOwner);
    void setUnitInfo(u32 Gitk, u32 UniqueId, u32 UnitId);
    void setNpcId(s32 NpcId);
    u32 getUniqueId();
    u32 getUnitId();
    void setDispEnable(bool Disp);
    bool isDispEnable();
    virtual s32 getNpcId();  // vtable slot 24
    u32 getGitk();
    u32 getLoadPriority() const;
    void setLoadPriority(u32 Priority);
    u32 getPriorityNo() const;
    void setPriorityNo(u32 PriorityNo);
    u32 getBtlBgmReqNo() const;
    void setBtlBgmReqNo(u32);
    bool isAdvantageBgm() const;
    void setIsAdvantageBgm(bool flag);
    bool isBloodEnemy() const;
    void setBloodEnemy(bool flag);
    u32 getNamedParamsId() const;
    void setNamedParamsId(u32 id);
    void setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID msgId);
    void setLayoutId(const nLayout::stLayoutID& layoutID);
    const nLayout::stLayoutID getLayoutId() const;
    void setSetNo(s32 no);
    s32 getSetNo() const;
    void setSplitId(const nLayout::stSplitID& splitID);
    const nLayout::stSplitID getSplitId() const;
    void setGroupParam(const cGroupParam* pParam);
    const cGroupParam* getGroupParam() const;
    void setQuestId(u32 QuestId);
    u32 getQuestId();
    MtVector3 getNetPos();
    void setNetPos(MtVector3& Pos);
    f32 getNetDir();
    void setNetDir(f32 Dir);
    MtVector3 getSetPos() const;
    void setSetPos(const MtVector3& pos);
    f32 getSetDir() const;
    void setSetDir(f32 dir);
    void setUnitMove(bool flag);
    bool getUnitMove();
    void setUnitDraw(bool flag = false);
    bool getUnitDraw();
    bool fadeUnit();
    void setFadeOut();
    bool isFadeOut();
    void setDisableDispTimer(f32 Timer);
    bool isInDisableDispTime();
    void setForceDispTimer(f32 Timer);
    bool isInForceDispTime();
protected:
    void updateArcLoad();
public:
    bool startArcLoad(u32 AddTag);
    void setupArcLoad();
    bool startArcLoad();
    void addArcTag(u32 AddTag);
    virtual bool isArcLoadFinish();  // vtable slot 25
    bool isArcLoadStart();
    rArchive* getArcPtr(u32 idx);
    u32 getArcTagId(u32 idx);
    u8 getArcNum();
    void releaseArchive();
    void finishLoadArcPl();
protected:
    nNetBase::cNetBase* mpNetRpc;  // offset: 0x48
    uDDOModel* mpModel;  // offset: 0x50
    cContextCharacter* mpContext;  // offset: 0x58
    cContextInstance* mpContextInst;  // offset: 0x60
private:
    u8 mCtrlType;  // offset: 0x68
    bool mIsCommunicate;  // offset: 0x69
    bool mIsFirstReceive;  // offset: 0x6a
    bool mIsUpdateAction;  // offset: 0x6b
    nNetMsgData::nCtrl::NET_MSG_ID mForcePeriodic;  // offset: 0x6c
    f32 mSendActIntervalTimer;  // offset: 0x70
    bool mIsSaveSendAct;  // offset: 0x74
    f32 mCorePointSendInterval;  // offset: 0x78
    f32 mBossCondSendInterval;  // offset: 0x7c
    bool mIsSelfDeleteContextInst;  // offset: 0x80
    cContextInterface mContextInterface;  // offset: 0x88
    u32 mAfterEnemyGroupNum;  // offset: 0xa0
    u32 mAfterEnemyStatusGroup[16];  // offset: 0xa4
    u32 mAfterEnemyStatusSubGroup[16];  // offset: 0xe4
    u64 mAfterEnemyBitCtrlCollision;  // offset: 0x128
    u8 mAfterEnemyCtrlRegionSelectNo;  // offset: 0x130
    u64 mAfterEnemyBitCtrlParts;  // offset: 0x138
    u64 mAfterEnemyBitCtrlWorkRate;  // offset: 0x140
    u64 mAfterEnemyBitCtrlScale;  // offset: 0x148
    u64 mAfterEnemyBitCtrlMontage;  // offset: 0x150
    u32 mAfterEnemyBitCtrlSyncBit;  // offset: 0x158
protected:
    u32 mBattleBgmReqNo;  // offset: 0x15c
    u32 mNamedParamsId;  // offset: 0x160
    bool mIsAdvantageBgm;  // offset: 0x164
    bool mIsBloodEnemy;  // offset: 0x165
    bool mIsFadeOut;  // offset: 0x166
    f32 mFadeTimer;  // offset: 0x168
    bool mIsDisp;  // offset: 0x16c
    u32 mGitk;  // offset: 0x170
    u32 mUniqueId;  // offset: 0x174
    u32 mUnitId;  // offset: 0x178
    s32 mNpcId;  // offset: 0x17c
    cpLayout mLayout;  // offset: 0x180
    nNetMsgData::stNetPos mSetPos;  // offset: 0x1f0
    f32 mSetDir;  // offset: 0x208
    u32 mLoadPriority;  // offset: 0x20c
    u32 mPriorityNo;  // offset: 0x210
    bool mUnitMove;  // offset: 0x214
    bool mUnitDraw;  // offset: 0x215
    f32 mDisableDispTimer;  // offset: 0x218
    f32 mForceDispTimer;  // offset: 0x21c
    bool mIsArcLoadEnd;  // offset: 0x220
    bool mIsArcLoadRequest;  // offset: 0x221
    cTagArcLoad mArcLoadMgr;  // offset: 0x228
public:
    static MyDTI DTI;
private:
    static const u32 LOW_PRIORITY_ACT_INTERVAL = 30;
    static const f32 COREPOINT_INTERVAL;
    static const u32 BOSS_CONDITION_INTERVAL = 90;
};

inline void* uControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool uControl::isPlayer() {
    return this->mCtrlType == 0;
}

inline bool uControl::isPawn() {
    return this->mCtrlType == 8;
}

inline bool uControl::isNpc() {
    return this->mCtrlType == 16;
}

inline bool uControl::isEnemy() {
    return this->mCtrlType == 32;
}

inline uDDOModel* uControl::getObjModel() {
    return this->mpModel;
}

inline nNetBase::cNetBase* uControl::getNetRpc() {
    return this->mpNetRpc;
}

inline cContextCharacter* uControl::getContext() {
    return this->mpContext;
}

inline cContextInstance* uControl::getContextInst() {
    return this->mpContextInst;
}

inline void uControl::releaseSaveNetMessage() {
    this->mIsSaveSendAct = false;
}

inline void uControl::updateSendInterval() {
    this->mSendActIntervalTimer = 30.0f;
    this->mIsSaveSendAct = false;
}

inline void uControl::setNpcId(s32 NpcId) {
    this->mNpcId = NpcId;
}

inline u32 uControl::getUniqueId() {
    return this->mUniqueId;
}

inline u32 uControl::getUnitId() {
    return this->mUnitId;
}

inline bool uControl::isDispEnable() {
    return this->mIsDisp;
}

inline u32 uControl::getLoadPriority() const {
    return this->mLoadPriority;
}

inline u32 uControl::getBtlBgmReqNo() const {
    return this->mBattleBgmReqNo;
}

inline bool uControl::isAdvantageBgm() const {
    return this->mIsAdvantageBgm;
}

inline bool uControl::isBloodEnemy() const {
    return this->mIsBloodEnemy;
}

inline u32 uControl::getNamedParamsId() const {
    return this->mNamedParamsId;
}

inline s32 uControl::getSetNo() const {
    return this->mLayout.mSetNo;
}

inline void uControl::setGroupParam(const cGroupParam* pParam) {
    this->mLayout.mpGroupParam = pParam;
}

inline const cGroupParam* uControl::getGroupParam() const {
    return this->mLayout.mpGroupParam;
}

inline u32 uControl::getQuestId() {
    return this->mLayout.mQuestId;
}

inline f32 uControl::getSetDir() const {
    return this->mSetDir;
}

inline void uControl::setUnitDraw(bool flag) {
    this->mUnitDraw = false;
}

inline bool uControl::isFadeOut() {
    return this->mIsFadeOut;
}

inline void uControl::setDisableDispTimer(f32 Timer) {
    this->mDisableDispTimer = Timer;
}

inline void uControl::setForceDispTimer(f32 Timer) {
    this->mForceDispTimer = Timer;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetBase.h"

inline rArchive* uControl::getArcPtr(u32 idx) {
    return mArcLoadMgr.getArcPtr(idx);
}

inline u32 uControl::getArcTagId(u32 idx) {
    return mArcLoadMgr.getArcTag(idx);
}

inline cContextInterface& uControl::getContextInterface() {
    // unproven
    return mContextInterface;
}

inline s32 uControl::getCtrlType() {
    // unproven
    return mCtrlType;
}

inline const nLayout::stLayoutID uControl::getLayoutId() const {
    return mLayout.mLayoutId;
}

__attribute__((used)) inline s32 uControl::getNpcId() {
    return this->mNpcId;
}

inline u32 uControl::getPriorityNo() const {
    return mPriorityNo;
}

inline const nLayout::stSplitID uControl::getSplitId() const {
    return mLayout.mSplitId;
}

inline bool uControl::isArcLoadStart() {
    return this->mArcLoadMgr.isArcLoad();
}

inline bool uControl::isCommunicate() {
    return mIsCommunicate;
}

inline bool uControl::isInForceDispTime() {
    return mForceDispTimer > 0.0f;
}

inline void* uControl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uControl::DTI)->memAlloc(sz, align, ::uControl::DTI.getID());
}

inline void uControl::reconnectModel(uDDOModel* pModel) {
    disconnectModel(false);
    connectModel(pModel);
}

inline void uControl::setBloodEnemy(bool flag) {
    mIsBloodEnemy = flag;
}

inline void uControl::setContextInst(cContextInstance* pContextInst) {
    mpContextInst = pContextInst;
    mContextInterface.setContextInstance(pContextInst);
}

inline void uControl::setCtrlType(u8 ctrlType) {
    mCtrlType = ctrlType;
}

inline void uControl::setDispEnable(bool Disp) {
    mIsDisp = Disp;
}

inline void uControl::setForcePeriodic(nNetMsgData::nCtrl::NET_MSG_ID msgId) {
    mForcePeriodic = msgId;
}

inline void uControl::setIsAdvantageBgm(bool flag) {
    mIsAdvantageBgm = flag;
}

inline void uControl::setIsCommunicate(bool f) {
    mIsCommunicate = f;
}

inline void uControl::setLayoutId(const nLayout::stLayoutID& layoutID) {
    mLayout.setLayoutId(layoutID);
}

inline void uControl::setLoadPriority(u32 Priority) {
    mLoadPriority = Priority;
}

inline void uControl::setNamedParamsId(u32 id) {
    mNamedParamsId = id;
}

inline void uControl::setOwner(uDDOModel* pOwner) {
    this->mpModel = pOwner;
}

inline void uControl::setPriorityNo(u32 PriorityNo) {
    mPriorityNo = PriorityNo;
}

inline void uControl::setQuestId(u32 QuestId) {
    mLayout.setQuestId(QuestId);
    cContextInterface::setQuestId(mpContextInst, nullptr, QuestId);
}

inline void uControl::setSetDir(f32 dir) {
    mSetDir = dir;
}

inline void uControl::setSetNo(s32 no) {
    mLayout.setSetNo(no);
}

inline void uControl::setSplitId(const nLayout::stSplitID& splitID) {
    mLayout.setSplitId(splitID);
}

inline void uControl::setUnitInfo(u32 Gitk, u32 UniqueId, u32 UnitId) {
    mGitk = Gitk;
    mUniqueId = UniqueId;
    mUnitId = UnitId;
}

inline void uControl::setUnitMove(bool flag) {
    mUnitMove = flag;
}

inline void uControl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uControl::DTI)->memFree(p_addr);
}

inline void uControl::sendSaveNetMessage() {
    this->mpNetRpc->sendNetAction(static_cast<nNetMsgData::nCtrl::NET_MSG_ID>(2), static_cast<nNetMsg::MSG_PRIO>(0), static_cast<nNetMsg::MSG_ADR>(2), 0u);
    this->mSendActIntervalTimer = 30.0f;
    this->mIsSaveSendAct = false;
}
