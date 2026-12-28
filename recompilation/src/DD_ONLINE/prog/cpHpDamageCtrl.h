#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkInfo.h"
#include "cChildRegionStatus.h"
#include "cDelegate.h"
#include "cParentRegionStatus.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOGame.h"
#include "nDDOUtility.h"
#include "nObjCollision.h"
#include "nOcdMsg.h"
#include "nRegionStatus.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cBlowShrinkDmInfo;
class cBlowShrinkInfo;
class cChildRegionStatus;
class cChildRegionStatusParam;
class cDamageMsg;
class cEmActSwayed;
class cHitInfo;
class cHitInfoAfter;
class cParentRegionStatus;
class cRegionBreakInfo;
class cUnitDieInfo;
class cpEmParamCtrl;
namespace nObjCondition { struct stHolyAbsorpReqInfo; }
namespace nObjCondition { struct stHolyAbsorpReqMsg; }
class rChildRegionStatusParam;
class rParentRegionStatusParam;
class uDDOModel;
class uEm015010;
class uEnemy;

// Declarations
class cDamageEffInfo;
class cDamageSeInfo;
class cpHpDamageCtrl;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using u64 = __uint64_t;
using HP_DATATYPE = u64;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cAbsorpReqArray = nDDOUtility::cArray<nObjCondition::stHolyAbsorpReqInfo, 8>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cDamageEffInfo : public MtObject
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
    cDamageEffInfo();
public:
    uDDOModel* mpAttacker;  // offset: 0x8
    uDDOModel* mpReceiver;  // offset: 0x10
    u32 mPhysTypeEff;  // offset: 0x18
    s32 mJointNo;  // offset: 0x1c
    MtVector3 mHitPos;  // offset: 0x20
    MtVector3 mHitNormal;  // offset: 0x30
    MtVector3 mOffsetFromJoint;  // offset: 0x40
    u32 mSurfaceType;  // offset: 0x50
    u32 mEffectAngle;  // offset: 0x54
    u32 mEffectFlag;  // offset: 0x58
    nDDOGame::ELEMENT_TYPE mElemntType;  // offset: 0x5c
    u32 mEpvType;  // offset: 0x60
    bool mIsDownWeakRegion;  // offset: 0x64
    bool mIsArrow;  // offset: 0x65
    f32 mDamageRatePhys;  // offset: 0x68
    f32 mDamageRatemagic;  // offset: 0x6c
    static MyDTI DTI;
};

class cDamageSeInfo : public MtObject
{
public:
    enum ATTACKER_TYPE
    {
        TYPE_PLAYER_MYSELF = 0,
        TYPE_PLAYER_OTHER = 1,
        TYPE_POWN = 2,
        TYPE_HUMAN_ENEMY = 3,
        TYPE_ENEMY = 4,
        TYPE_NPC = 5,
        TYPE_SHELL = 6,
        TYPE_UNKOWN = 7,
    };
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
    cDamageSeInfo();
    ATTACKER_TYPE getUnitType(uDDOModel* pModel, bool isAttackerShl);
    uDDOModel* getOwnerUnit(uDDOModel* pModel, u32 unitType);
    void copy(const cDamageSeInfo*);
public:
    uDDOModel* mpAttacker;  // offset: 0x8
    uDDOModel* mpDefender;  // offset: 0x10
    uDDOModel* mpAttackerOwner;  // offset: 0x18
    uDDOModel* mpDefenderOwner;  // offset: 0x20
    u32 mAttackType;  // offset: 0x28
    u32 mSurfaceType;  // offset: 0x2c
    bool mIsDownWeakRegion;  // offset: 0x30
    bool mIsThrust;  // offset: 0x31
    u32 mAttackReactionType;  // offset: 0x34
    u32 mAttackLevel;  // offset: 0x38
    bool mIsNoDamage;  // offset: 0x3c
    u32 mWeaponCategory;  // offset: 0x40
    u32 mAttackerType;  // offset: 0x44
    u32 mDefenderType;  // offset: 0x48
    u32 mAttackerBodySize;  // offset: 0x4c
    nDDOGame::ELEMENT_TYPE mElementType;  // offset: 0x50
    u32 mSeType;  // offset: 0x54
    bool mIsNonePhysSe;  // offset: 0x58
    bool mIsNoneElementSe;  // offset: 0x59
    u32 mEnemyWeaponType;  // offset: 0x5c
    u32 mWeaponType;  // offset: 0x60
    MtVector3 mHitPos;  // offset: 0x70
    s32 mJointNo;  // offset: 0x80
    static MyDTI DTI;
};

class cpHpDamageCtrl : public cpComponent
{
    friend class cEmActSwayed;
    friend class cpEmParamCtrl;
    friend class uEm015010;
    friend class uEnemy;
public:
    enum ATDF_CALC_TYPE
    {
        ATDM_CALC_NORMAL = 0,
        ATDM_CALC_PL_SP_AT = 1,
        ATDM_CALC_PL_SP_DF = 2,
    };
    enum RESTRAINT_TYPE
    {
        RESTRAINT_SHRINK = 0,
        RESTRAINT_BLOW = 1,
        RESTRAINT_TYPE_NUM = 2,
    };
    enum RESPAWN_OPTION
    {
        RESPAWN_OPTION_ABILITY_59 = 1,
    };
public:
    class MyDTI;
    struct stReactionRestraint;
    struct stShrinkDamageBounusInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stReactionRestraint
    {
    public:
        stReactionRestraint();
        void clear();
    public:
        bool mIsReactionRestraint;  // offset: 0x0
        f32 mReactionRestraintFrame;  // offset: 0x4
        f32 mReactionRestraintFrameMax;  // offset: 0x8
    };
public:
    struct stShrinkDamageBounusInfo
    {
    public:
        stShrinkDamageBounusInfo();
        void clear();
        void setInfo(const cDamageMsg* pMsg);
        bool isSeted() const;
        const cDamageMsg* getDamageMsg() const;
    private:
        bool mIsSeted;  // offset: 0x0
        const cDamageMsg* mpDamageMsg;  // offset: 0x8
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
    cpHpDamageCtrl();
    virtual ~cpHpDamageCtrl();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 7
    void before();
    void update();
    void compSync();
    void compMoveAfter();
    void checkCalcDamage();
    virtual void updatePtr();  // vtable slot 9
    bool isMainReagionisDead() const;
    bool isDead();
    bool isDead(u32 index) const;
    bool isDeadDying() const;
    HP_DATATYPE getHpRoot() const;
    HP_DATATYPE getHpMaxRoot() const;
    HP_DATATYPE getHp(const u32 index) const;
    HP_DATATYPE getHpMax(const u32 index) const;
    void healHp(const HP_DATATYPE hp, const u32 index, bool isForce);
    void subHp(const HP_DATATYPE hp, const u32 index);
    bool isUsedPRegion(u32 index) const;
    void addDamage(HP_DATATYPE damage, bool isNoDeath, u32 index);
    f32 getHpRate(u32 index) const;
    void requestDie();
    u32 getParentRegionNum() const;
    u32 getChildRegionNum() const;
    bool isDeadCheatCheck(u32 i) const;
    HP_DATATYPE getHpCheatCheck(u32 i) const;
    HP_DATATYPE getHpMaxCheatCheck(u32 i) const;
    cParentRegionStatus* getParentRegion(u32 index) const;
    cChildRegionStatus* getChildRegion(u32 index) const;
    cParentRegionStatus* findParentRegionFromNo(u32 no) const;
    cParentRegionStatus* findParentRegionFromChildNo(u32 childNo, nRegionStatus::PARENT_REGION_TYPE type) const;
    cChildRegionStatus* findChildRegionFromNo(u32 no) const;
    void addChildRegion(cChildRegionStatusParam* pRegionRes);
    void regionRegenerateAll();
    void regionRegenerate(nRegionStatus::P_REGION_TYPE regionNo);
    void regionRegenerateCate(nRegionStatus::P_REGION_CATEGORY category);
    void regionErosionRegenerateCateAll();
    void regionErosionRegenerateCateInit();
    void regionErosionRegeneratePriority();
    void setupRegionDie(nRegionStatus::P_REGION_CATEGORY category);
    void setupRegionDie(nRegionStatus::P_REGION_TYPE regionNo);
    cParentRegionStatus* findRegionFromCategory(nRegionStatus::P_REGION_CATEGORY category) const;
    nRegionStatus::REGION_REGENERATE_PRIORITY getRegenerateProprity(nRegionStatus::P_REGION_TYPE type) const;
    void setShP(f32 shrink, u32 regionNo);
    void setShPMax(f32 shrinkMax, u32 regionNo);
    f32 getShP(u32 regionNo) const;
    f32 getShPMax(u32 regionNo) const;
    void setBlP(f32 blow, u32 regionNo);
    void setBlPMax(f32 blowMax, u32 regionNo);
    f32 getBlP(u32 regionNo) const;
    f32 getBlPMax(u32 regionNo) const;
    cBlowShrinkInfo* getDownInfo();
    cBlowShrinkInfo* getShakeInfo();
    cBlowShrinkInfo* getRageShrinkInfo();
    void resetDownInfo();
    void resetShakeInfo();
    void resetRageShrinkInfo();
    bool isSwitchShakeToDown() const;
    bool isSwitchShakeToDown(uDDOModel* pModel) const;
    void regionSuicide(nRegionStatus::P_REGION_TYPE regionNo);
private:
    void regionRegenerateCore(cParentRegionStatus* pRegion);
    void regionSuicideCore(cParentRegionStatus* pRegion);
    void initParentRegion(rParentRegionStatusParam* pParentParamRes, bool initSet);
    void initChildRegion(rChildRegionStatusParam* pChildParamRes);
    void updateUseRegionBit();
public:
    void setResParentRegionTool(rParentRegionStatusParam* pRes);
    void setResParentRegion(rParentRegionStatusParam* pRes, bool initSet);
    void setResChildRegion(rChildRegionStatusParam* pRes);
    rParentRegionStatusParam* getResParentRegion() const;
    rChildRegionStatusParam* getResChildRegion() const;
    const cRegionBreakInfo* getRegionBreakInfo(nRegionStatus::P_REGION_TYPE regionNo) const;
private:
    bool isDying() const;
public:
    void callbackAbilityEffect(cHitInfoAfter* pHitInfo);
    void callbackHealedAfter_make(cHitInfoAfter* pHitInfo);
    void callbackHealedAfter_calc(cHitInfoAfter* pHitInfo);
    void checkReplaceInfo(cHitInfoAfter& HitInfo);
    void callbackDamageAfter_make(cHitInfoAfter* pHitInfo);
    void callbackDamageAfter_calc(cHitInfoAfter* pHitInfo);
    void callbackDamageAfter_apply(cHitInfoAfter* pHitInfo);
    void callbackGuard_make(cHitInfo* pHitInfo);
    void requestCallBackDie(cHitInfoAfter* pHitInfo);
    void playDamageSe(cHitInfoAfter* pHitInfo);
    virtual void makeDamageEffectInfo(cHitInfoAfter* pHitInfo, cDamageEffInfo* pEffInfo);  // vtable slot 15
    void playDamageEff(cHitInfoAfter* pHitInfo);
    void dispDamageGUI(cHitInfoAfter* pHitInfo);
    void checkFriendHitLocal(cHitInfo* pHitInfo);
    void callDamageSe(const cDamageSeInfo* pSeInfo) const;
    void callDamageAtkSe(const cDamageSeInfo* pSeInfo) const;
    void resetEndurance_ActShrink();
    void resetEndurance_ActBlow();
    void resetEndurance_ActShake();
    void resetEndurance_ActDown();
    void resetEndurance_RageStart();
private:
    void makeDamageAdj(cHitInfoAfter* pHitInfo);
    void calcDamage(cHitInfoAfter* pHitInfo);
    void calcPrepareCommon(cHitInfoAfter* pHitInfo);
    void calcDamagePrepare(cHitInfoAfter* pHitInfo);
    f32 calcFinalAttack(cHitInfoAfter* pHitInfo, bool isEnchant) const;
    f32 calcAtdmRate(cHitInfoAfter* pHitInfo, bool isPhys);
    void makeBlowShrinkDmParam(cBlowShrinkDmInfo* pInfo, uDDOModel* pAttacker, uDDOModel* pDefender);
    void calcBlowShrink(cHitInfoAfter* pHitInfo);
    void calcShakeDamage(cHitInfoAfter* pHitInfo);
    f32 calcShakeDamageCore(cHitInfoAfter* pHitInfo, bool isEnchant) const;
    f32 calcShrinkBounusDamage(cHitInfoAfter* pHitInfo, bool isSwitchEndurance) const;
    f32 calcShakeChanceRate(uEnemy* pEnemy) const;
    void applyDamageToHp(cHitInfoAfter* pHitInfo);
    void checkShrinkBlow(cHitInfoAfter* pHitInfo);
    void applyShrinkBlowDamage(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender);
    void applyShrinkBlowDamage_Shrink(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc);
    void applyShrinkBlowDamage_Blow(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc);
    void applyShrinkBlowDamage_RageShrink(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc);
    void applyShrinkBlowDamage_Shake(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc);
    void applyShrinkBlowDamage_Down(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc);
    f32 calcDamageBottom(cHitInfoAfter* pHitInfo);
    ATDF_CALC_TYPE selectAtdmCalcType(uDDOModel* pAttcker, uDDOModel* pDefender, u32 LvAt, u32 LvDf) const;
    void executeCalcDamage();
    void executeCalcDamageCore(cHitInfoAfter& hitInfo);
    void executeBounusDamage();
    void makePawnDamageAdj(cHitInfoAfter* pHitInfo);
    void makePawnShrinkBlowAdj(cBlowShrinkDmInfo& blowShrinkInfo, const uDDOModel& attacker, const uDDOModel& defender);
    void makePawnHealAdj(cHitInfoAfter* pHitInfo);
    void makePawnGuardAdj(cHitInfo* pHitInfo);
    f32 calcHpDamageAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcHpDamageDefenceAdj(cHitInfoAfter* pHitInfo);
    f32 calcHpDamageFinalAdj(cHitInfoAfter* pHitInfo) const;
    f32 calcShrinkAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcShrinkDefenceAdj(cHitInfoAfter* pHitInfo);
    f32 calcBlowAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcBlowDefenceAdj(cHitInfoAfter* pHitInfo);
    f32 calcDownAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcDownDefenceAdj(cHitInfoAfter* pHitInfo);
    f32 calcShakeAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcShakeDefenceAdj(cHitInfoAfter* pHitInfo);
    f32 calcHpHealAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcHpHealDefenceAdj(cHitInfoAfter* pHitInfo);
    f32 calcStaminaHealAttackAdj(cHitInfoAfter* pHitInfo);
    f32 calcStaminaHealDefenceAdj(cHitInfoAfter* pHitInfo);
public:
    void setRespawn(bool isRescue, u32 option);
    void setDeadRecover(HP_DATATYPE hp);
    bool isDead() const;
    uDDOModel* getDDOModel() const;
    bool isRequestDie() const;
    void setRequestDie(bool flag);
    f32 getLastDamageTime() const;
    void registAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg);
    void receiveAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg);
private:
    void checkHolyAbsorpReq();
    void clearAbsorpReqArray();
public:
    void registSoulAbsorpReqMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg);
    void receiveSoulAbsorpReqNetMsg(const nObjCondition::stHolyAbsorpReqMsg& srcMsg);
private:
    void checkSoulAbsorpReq();
    void clearSoulAbsorpReqArray();
public:
    void startReactionRestraint(RESTRAINT_TYPE type, f32 frame);
    void addDamageCheatCheck(HP_DATATYPE damage);
    void setShrinkBounusInfo(cHitInfoAfter* pHitInfo);
    void cancelShrinkBounusInfo(cHitInfoAfter* pHitInfo, nObjCollision::RESULT_BONOUS_PRIORITY priority);
    void setResultBounusPriority(nObjCollision::RESULT_BONOUS_PRIORITY propriry);
private:
    nObjCollision::RESULT_BONOUS_PRIORITY getResultBounusProproty() const;
    void cheatCheckHpDeadFlag();
    void cheatCheckCallbackDie();
    void updateDamageCheatCheck();
    void resetDamageCheatCheckWork();
    HP_DATATYPE getDamageCheatCheckSum() const;
    void setDamageCheatCheckSum(HP_DATATYPE NewValue);
private:
    MtTypedArray<cParentRegionStatus> mParentRegionStatusArray;  // offset: 0x50
    MtTypedArray<cChildRegionStatus> mChildRegionStatusArray;  // offset: 0x70
    cBlowShrinkInfo mDownInfo;  // offset: 0x90
    cBlowShrinkInfo mShakeInfo;  // offset: 0xc8
    cBlowShrinkInfo mRageShrinkInfo;  // offset: 0x100
    rParentRegionStatusParam* mpParentRegionRes;  // offset: 0x138
    rChildRegionStatusParam* mpChildRegionRes;  // offset: 0x140
    u32 mHpWorkNum;  // offset: 0x148
    uDDOModel* mpModel;  // offset: 0x150
public:
    cDelegate_1<void, cUnitDieInfo&> callbackDie;  // offset: 0x158
    cDelegate_0<void> callbackHpZero;  // offset: 0x170
private:
    bool mIsRequestDie;  // offset: 0x188
    bool mCompleteCallbackHpZero;  // offset: 0x189
    f32 mLastDamageTime;  // offset: 0x18c
    cAbsorpReqArray mAbsorpReqArray;  // offset: 0x190
    cAbsorpReqArray mSoulAbsorpReqArray;  // offset: 0x210
    stReactionRestraint mReactionRestraint[2];  // offset: 0x290
    stShrinkDamageBounusInfo mShrinkBounusInfo;  // offset: 0x2a8
    nObjCollision::RESULT_BONOUS_PRIORITY mResultBounusPriority;  // offset: 0x2b8
    HP_DATATYPE mDamageCheatCheckSum;  // offset: 0x2c0
    f32 mDamageCheatCheckTimer;  // offset: 0x2c8
    f32 mDamageCheatCheckSpan;  // offset: 0x2cc
    HP_DATATYPE mDamageCheat_Threshold;  // offset: 0x2d0
public:
    static MyDTI DTI;
};

inline void* cDamageEffInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cDamageSeInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpHpDamageCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cpHpDamageCtrl::getParentRegionNum() const {
    return this->mParentRegionStatusArray.::MtArray::mLength;
}

inline cBlowShrinkInfo* cpHpDamageCtrl::getDownInfo() {
    return &this->mDownInfo;
}

inline rParentRegionStatusParam* cpHpDamageCtrl::getResParentRegion() const {
    return this->mpParentRegionRes;
}

inline bool cpHpDamageCtrl::isRequestDie() const {
    return this->mIsRequestDie;
}

inline f32 cpHpDamageCtrl::getLastDamageTime() const {
    return this->mLastDamageTime;
}

inline void cpHpDamageCtrl::clearAbsorpReqArray() {
    this->mAbsorpReqArray.elems[0].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[0].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[0].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[0].mIsSeted = false;
    this->mAbsorpReqArray.elems[1].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[1].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[1].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[1].mIsSeted = false;
    this->mAbsorpReqArray.elems[2].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[2].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[2].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[2].mIsSeted = false;
    this->mAbsorpReqArray.elems[3].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[3].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[3].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[3].mIsSeted = false;
    this->mAbsorpReqArray.elems[4].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[4].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[4].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[4].mIsSeted = false;
    this->mAbsorpReqArray.elems[5].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[5].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[5].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[5].mIsSeted = false;
    this->mAbsorpReqArray.elems[6].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[6].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[6].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[6].mIsSeted = false;
    this->mAbsorpReqArray.elems[7].mReqMsg.mAtkUID = 0;
    this->mAbsorpReqArray.elems[7].mReqMsg.mDfdUID = 0;
    this->mAbsorpReqArray.elems[7].mReqMsg.mHealVal = 0;
    this->mAbsorpReqArray.elems[7].mIsSeted = false;
}

inline void cpHpDamageCtrl::clearSoulAbsorpReqArray() {
    this->mSoulAbsorpReqArray.elems[0].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[0].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[0].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[0].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[1].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[1].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[1].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[1].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[2].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[2].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[2].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[2].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[3].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[3].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[3].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[3].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[4].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[4].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[4].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[4].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[5].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[5].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[5].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[5].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[6].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[6].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[6].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[6].mIsSeted = false;
    this->mSoulAbsorpReqArray.elems[7].mReqMsg.mAtkUID = 0;
    this->mSoulAbsorpReqArray.elems[7].mReqMsg.mDfdUID = 0;
    this->mSoulAbsorpReqArray.elems[7].mReqMsg.mHealVal = 0;
    this->mSoulAbsorpReqArray.elems[7].mIsSeted = false;
}

inline void cpHpDamageCtrl::resetDamageCheatCheckWork() {
    this->mDamageCheatCheckSum = 0;
    this->mDamageCheatCheckTimer = 0.0f;
}

inline HP_DATATYPE cpHpDamageCtrl::getDamageCheatCheckSum() const {
    return this->mDamageCheatCheckSum;
}

inline cpHpDamageCtrl::stShrinkDamageBounusInfo::stShrinkDamageBounusInfo() {
    this->mIsSeted = false;
    this->mpDamageMsg = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cCharParamEnemy.h"
#include "cpOcdCtrl.h"
#include "rSoundHitInfo.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uEnemy.h"

inline cDamageSeInfo::ATTACKER_TYPE cDamageSeInfo::getUnitType(uDDOModel* pModel, bool isAttackerShl) {
    if (pModel == nullptr) {
        return TYPE_UNKOWN;
    }
    if (isAttackerShl) {
        return TYPE_SHELL;
    }
    if (pModel->isPlayer()) {
        if (pModel->isMaster()) {
            return TYPE_PLAYER_MYSELF;
        } else {
            return TYPE_PLAYER_OTHER;
        }
    }
    if (pModel->isPawn()) {
        return TYPE_POWN;
    }
    if (pModel->isEnemy()) {
        return TYPE_ENEMY;
    }
    if (pModel->isNpc()) {
        return TYPE_NPC;
    }
    return TYPE_UNKOWN;
}

inline void cpHpDamageCtrl::applyShrinkBlowDamage_Blow(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    bool isForceBlow = false;
    nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
    if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
        invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
    }
    switch (pHitInfo->mBlowShrinkDmInfo.getForceBlowType()) {
    case nObjCollision::FORCE_REACTION_ATTACK_PARAM:
        isForceBlow = true;
        break;
    case nObjCollision::FORCE_REACTION_COMPONENT:
        isForceBlow = true;
        invThroughType = nObjCollision::INV_THROUGH_TYPE_REACT_COMP;
        break;
    default:
        break;
    }
    if (isForceBlow) {
        pRegionP->mBlowInfo.updateEnduranceForceActive();
    } else if (isCalc) {
        pRegionP->mBlowInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mBlowValue);
        if (pHitInfo->mBlowShrinkDmInfo.mBlowCutRate <= FLT_EPSILON) {
            pRegionP->mBlowInfo.holdOneEndurance();
        }
    } else {
        pHitInfo->mBlowShrinkDmInfo.mBlowValue = 0.0f;
    }
    if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_BLOW_REACT, invThroughType)) {
        pRegionP->mBlowInfo.holdOneEndurance();
    }
}

inline void cpHpDamageCtrl::applyShrinkBlowDamage_RageShrink(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
    if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
        invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
    }
    if (isCalc) {
        mRageShrinkInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mRageShrinkValue);
        if (pHitInfo->mBlowShrinkDmInfo.mRageShrinkRate <= FLT_EPSILON) {
            mRageShrinkInfo.holdOneEndurance();
        }
    }
    nObjCollision::DAMAGE_ATTR_ENUM invType = nObjCollision::DAMAGE_NO_BLOW_REACT;
    if (pDefender->isDamageAttrActive_Through(invType, invThroughType)) {
        mRageShrinkInfo.holdOneEndurance();
    }
}

inline void cpHpDamageCtrl::applyShrinkBlowDamage_Shrink(cHitInfoAfter* pHitInfo, cParentRegionStatus* pRegionP, uDDOModel* pDefender, bool isCalc) {
    bool isForceShrink = false;
    nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType = nObjCollision::INV_THROUGH_TYPE_NONE;
    if (pHitInfo->checkAttackParamGuard(nObjCollision::GUARD_ANGLE_NO_GUARD)) {
        invThroughType = nObjCollision::INV_THROUGH_TYPE_NO_GUARD;
    }
    switch (pHitInfo->mBlowShrinkDmInfo.getForceShrinkType()) {
    case nObjCollision::FORCE_REACTION_ATTACK_PARAM:
        isForceShrink = true;
        break;
    case nObjCollision::FORCE_REACTION_COMPONENT:
        isForceShrink = true;
        invThroughType = nObjCollision::INV_THROUGH_TYPE_REACT_COMP;
        break;
    default:
        break;
    }
    if (isForceShrink) {
        pRegionP->mShrinkInfo.updateEnduranceForceActive();
    } else if (isCalc) {
        pRegionP->mShrinkInfo.updateEndurance(pHitInfo->mBlowShrinkDmInfo.mShrinkValue);
        if (pHitInfo->mBlowShrinkDmInfo.mShrinkCutRate <= FLT_EPSILON) {
            pRegionP->mShrinkInfo.holdOneEndurance();
        }
    } else {
        pHitInfo->mBlowShrinkDmInfo.mShrinkValue = 0.0f;
    }
    if (pDefender->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_SHRINK_REACT, invThroughType)) {
        pRegionP->mShrinkInfo.holdOneEndurance();
    }
}

inline f32 cpHpDamageCtrl::calcDamageBottom(cHitInfoAfter* pHitInfo) {
    const cAttackParam* pAttackParam = pHitInfo->mCommonInfo.mpAttackParam;
    if (pAttackParam == nullptr) {
        return 0.0f;
    }
    return static_cast<f32>(pAttackParam->mDamageMin2);
}

inline f32 cpHpDamageCtrl::calcHpDamageAttackAdj(cHitInfoAfter* pHitInfo) {
    return pHitInfo->mHpDamageInfo.calcAttackAdjWithType();
}

inline f32 cpHpDamageCtrl::calcHpDamageDefenceAdj(cHitInfoAfter* pHitInfo) {
    return pHitInfo->mHpDamageInfo.calcDefenceAdjWithType();
}

inline f32 cpHpDamageCtrl::calcHpDamageFinalAdj(cHitInfoAfter* pHitInfo) const {
    f32 adjRate = 1.0f;
    if (!sQuestManagerExt::getInstance()->isEndContentsPlayNow() &&
        !sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
        if (this->mpModel->isHuman()) {
            uHuman* pHuman = static_cast<uHuman*>(this->mpModel);
            cContextPlayerInfo* pInfo = pHuman->getContextPlayerInfo();
            if (pInfo != nullptr) {
                if (pInfo->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_INCOMING_DAMAGE_CUT_OFF)) {
                    f32 rate = static_cast<f32>(pInfo->getChargeEffectParam0(nGpCourse::GP_COURSE_EFFECT_INCOMING_DAMAGE_CUT_OFF)) / 100.0f;
                    adjRate = rate;
                }
            }
        }
    }
    return adjRate;
}

inline void cpHpDamageCtrl::calcPrepareCommon(cHitInfoAfter* pHitInfo) {
    uDDOModel* pAttacker = pHitInfo->mCommonInfo.getAttckerPtr();
    if (pAttacker != nullptr && pAttacker->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(pAttacker);
        pHitInfo->mCommonInfo.mpAtkDmJobAdjParam = sObjCollision::getInstance()->getDmJobAdjParam(pHuman->getJob());
    }
}

inline f32 cpHpDamageCtrl::calcShakeChanceRate(uEnemy* pEnemy) const {
    f32 shakeAdj = 1.0f;
    if (pEnemy->isActiveShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE_SEQUENCE)) {
        const cCharParamEnemy* pParam = pEnemy->getCharaParamEnemyObj();
        if (pParam != nullptr) {
            shakeAdj = pParam->mShakeRateSequence;
        }
    }
    if (pEnemy->isActiveShakeChanceTime(nObjCollision::SHAKE_CHANCE_TYPE_SHRINK)) {
        f32 adj = pEnemy->getOcdCtrlPtr()->getOcdFreeParam(nObjCondition::OCD_ENEMY_RAGE_SHRINK_AFTER_CHANCE, 0);
        if (adj > shakeAdj) {
            shakeAdj = adj;
        }
    }
    return shakeAdj;
}

inline f32 cpHpDamageCtrl::calcShrinkBounusDamage(cHitInfoAfter* pHitInfo, bool isSwitchEndurance) const {
    if (pHitInfo == nullptr) {
        return 0.0f;
    }
    uDDOModel* pModel = pHitInfo->mCommonInfo.mpDfdModel;
    if (pModel == nullptr) {
        return 0.0f;
    }
    if (!pModel->isEnemy()) {
        return 0.0f;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    const cCharParamEnemy* pParam = pEnemy->getCharaParamEnemyObj();
    if (pParam == nullptr) {
        return 0.0f;
    }
    if (!pEnemy->isActiveRageShrink()) {
        return 0.0f;
    }
    cpHpDamageCtrl* pHpDamageCtrl = pEnemy->getHpDamageCtrlPtr();
    if (pHpDamageCtrl == nullptr) {
        return 0.0f;
    }
    f32 bounusRate = pParam->mShrinkBounisShakeRate;
    f32 maxEndurance = pHpDamageCtrl->getShakeInfo()->mEnduranceMax;
    if (isSwitchEndurance) {
        maxEndurance = pHpDamageCtrl->getDownInfo()->mEnduranceMax;
    }
    f32 shakeDamage = bounusRate * maxEndurance;
    return shakeDamage;
}

inline void cpHpDamageCtrl::callDamageAtkSe(const cDamageSeInfo* pSeInfo) const {
    rSoundRequest* pRes;
    rSoundHitInfo::cSoundHitInfo* pData = static_cast<sSoundExt*>(sSound::getInstance())->getHitSeTableResource(pSeInfo->mWeaponType, pSeInfo->mAttackType, pSeInfo->mAttackLevel, pSeInfo->mAttackReactionType, pSeInfo->mEnemyWeaponType, pSeInfo->mIsThrust);
    if (pData == nullptr) {
        return;
    }
    s32 reqNo = pData->getEtc01();
    pRes = static_cast<sSoundExt*>(sSound::getInstance())->getHitSePlAddSrqResource();
    if (reqNo != -1 && pRes != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, reqNo, pSeInfo->mpAttacker, mpModel, pSeInfo->mJointNo);
    }
}

inline void cpHpDamageCtrl::callbackAbilityEffect(cHitInfoAfter* pHitInfo) {
    if (pHitInfo != nullptr) {
        uDDOModel* pAtr = pHitInfo->mCommonInfo.getAttckerPtr();
        if (pAtr != nullptr) {
            if (pAtr->isCharacter() && mpModel->isCharacter()) {
                uCharacter* pCha = static_cast<uCharacter*>(pAtr);
                pCha->callbackWinTarget(pHitInfo);
            }
        }
    }
}

inline void cpHpDamageCtrl::cheatCheckCallbackDie() {
    cheatCheckHpDeadFlag();
}

inline void cpHpDamageCtrl::executeBounusDamage() {
    const cDamageMsg* pDamageMsg = mShrinkBounusInfo.getDamageMsg();
    if (pDamageMsg != nullptr) {
        cHitInfoAfter hitInfo;
        hitInfo.makeInfoFromDmMsg(pDamageMsg, mpModel);
        hitInfo.setHitInfoType(nObjCollision::HIT_INFO_TYPE_SHRINK_BOUNUS);
        executeCalcDamageCore(hitInfo);
    }
}

inline u32 cpHpDamageCtrl::getChildRegionNum() const {
    return mChildRegionStatusArray.length();
}

inline HP_DATATYPE cpHpDamageCtrl::getHpCheatCheck(u32 i) const {
    if (mpModel == nullptr) {
        return 0;
    }
    cContextInterface& pContext = mpModel->getContextInterface();
    return pContext.getHpCheatCheck(i);
}

inline HP_DATATYPE cpHpDamageCtrl::getHpMaxCheatCheck(u32 i) const {
    if (mpModel == nullptr) {
        return 0;
    }
    cContextInterface& pContext = mpModel->getContextInterface();
    return pContext.getHpMaxCheatCheck(i);
}

inline cBlowShrinkInfo* cpHpDamageCtrl::getRageShrinkInfo() {
    return &mRageShrinkInfo;
}

inline cBlowShrinkInfo* cpHpDamageCtrl::getShakeInfo() {
    return &mShakeInfo;
}

inline bool cpHpDamageCtrl::isDead() const {
    const cParentRegionStatus* pRegion = findParentRegionFromNo(0);
    if (pRegion != nullptr) {
        return pRegion->isDead();
    }
    return true;
}

inline bool cpHpDamageCtrl::isDeadCheatCheck(u32 i) const {
    if (mpModel == nullptr) {
        return false;
    }
    cContextInterface& pContext = mpModel->getContextInterface();
    return pContext.getIsDeadCheatCheck(i);
}

inline bool cpHpDamageCtrl::isDying() const {
    if (isDead()) {
        return false;
    }
    const cParentRegionStatus* pRegion = findParentRegionFromNo(0);
    if (pRegion != nullptr && pRegion->getHp() != 0) {
        return mIsRequestDie;
    }
    return true;
}

inline bool cpHpDamageCtrl::isSwitchShakeToDown(uDDOModel* pModel) const {
    if (pModel != nullptr && pModel->isEnemy()) {
        uEnemy* pEnemy = static_cast<uEnemy*>(pModel);
        return pEnemy->isSwitchShakeToDown();
    }
    return false;
}

inline void cpHpDamageCtrl::resetDownInfo() {
    mDownInfo.reset();
}

inline void cpHpDamageCtrl::resetEndurance_ActBlow() {
    for (u32 i = 0; i < mParentRegionStatusArray.length(); i++) {
        if (mParentRegionStatusArray[i] != nullptr) {
            mParentRegionStatusArray[i]->mShrinkInfo.reset();
            if (!mParentRegionStatusArray[i]->mBlowInfo.mIsTimerActive) {
                mParentRegionStatusArray[i]->mBlowInfo.mIsTimerActive = true;
                mParentRegionStatusArray[i]->mBlowInfo.mResetTimer = 0.0f;
            }
        }
    }
}

inline void cpHpDamageCtrl::resetEndurance_ActDown() {
    mDownInfo.reset();
    mShakeInfo.reset();
    for (u32 i = 0; i < mParentRegionStatusArray.length(); i++) {
        if (mParentRegionStatusArray[i] != nullptr) {
            mParentRegionStatusArray[i]->mBlowInfo.reset();
            mParentRegionStatusArray[i]->mShrinkInfo.reset();
        }
    }
}

inline cpHpDamageCtrl::ATDF_CALC_TYPE cpHpDamageCtrl::selectAtdmCalcType(uDDOModel* pAttcker, uDDOModel* pDefender, u32 LvAt, u32 LvDf) const {
    if (pAttcker->isOmModel() || pDefender->isOmModel()) {
        return ATDM_CALC_NORMAL;
    }
    if (pAttcker->isPlayer() || pAttcker->isPawn() || pAttcker->isNpc()) {
        if (LvAt > LvDf) {
            return ATDM_CALC_PL_SP_AT;
        }
    }
    if (pDefender->isPlayer() || pDefender->isPawn() || pDefender->isNpc()) {
        if (LvDf > LvAt) {
            return ATDM_CALC_PL_SP_DF;
        }
    }
    return ATDM_CALC_NORMAL;
}

inline void cpHpDamageCtrl::setDamageCheatCheckSum(HP_DATATYPE NewValue) {
    // unproven
    mDamageCheatCheckSum = NewValue;
}

inline void cpHpDamageCtrl::setRequestDie(bool flag) {
    mIsRequestDie = flag;
}

inline void cpHpDamageCtrl::setResultBounusPriority(nObjCollision::RESULT_BONOUS_PRIORITY propriry) {
    mResultBounusPriority = propriry;
}

inline void cpHpDamageCtrl::updateUseRegionBit() {
    if (!mpModel) {
        return;
    }
    u16 useRegionBit = 0;
    u32 length = mParentRegionStatusArray.length();
    for (u32 i = 0; i < length; i++) {
        if (mParentRegionStatusArray[i]) {
            u32 regionNo = mParentRegionStatusArray[i]->getNo();
            if (regionNo <= 15) {
                useRegionBit |= 1 << regionNo;
            }
        }
    }
    cContextInterface& context = mpModel->getContextInterface();
    context.setUseRegionBit(useRegionBit);
}

inline void cpHpDamageCtrl::stReactionRestraint::clear() {
    mIsReactionRestraint = false;
    mReactionRestraintFrame = 0.0f;
    mReactionRestraintFrameMax = 0.0f;
}

inline cpHpDamageCtrl::stReactionRestraint::stReactionRestraint() {
    clear();
}

inline void cpHpDamageCtrl::stShrinkDamageBounusInfo::clear() {
    // unproven
    mIsSeted = false;
    mpDamageMsg = nullptr;
}

inline const cDamageMsg* cpHpDamageCtrl::stShrinkDamageBounusInfo::getDamageMsg() const {
    return mpDamageMsg;
}

inline void cpHpDamageCtrl::stShrinkDamageBounusInfo::setInfo(const cDamageMsg* pMsg) {
    mIsSeted = true;
    mpDamageMsg = pMsg;
}

inline void* cDamageEffInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDamageEffInfo::DTI)->memAlloc(sz, align, ::cDamageEffInfo::DTI.::MtDTI::getID());
}

inline void cDamageEffInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDamageEffInfo::DTI)->memFree(p_addr);
}

inline cDamageEffInfo::cDamageEffInfo() {
    this->mpReceiver = nullptr;
    this->mpAttacker = nullptr;
    this->mPhysTypeEff = 2;
    this->mJointNo = 0;
    this->mHitPos = ::MtVector3::Zero;
    this->mHitNormal = ::MtVector3::Zero;
    this->mOffsetFromJoint = ::MtVector3::Zero;
    this->mSurfaceType = 0;
    this->mElemntType = static_cast<nDDOGame::ELEMENT_TYPE>(1);
    this->mEffectAngle = 1;
    this->mEffectFlag = 0;
    this->mEpvType = 0;
    this->mIsDownWeakRegion = false;
    this->mIsArrow = false;
    this->mDamageRatePhys = 0.0f;
    this->mDamageRatemagic = 0.0f;
}

inline void* cDamageSeInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDamageSeInfo::DTI)->memAlloc(sz, align, ::cDamageSeInfo::DTI.::MtDTI::getID());
}

inline void cDamageSeInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDamageSeInfo::DTI)->memFree(p_addr);
}

inline cDamageSeInfo::cDamageSeInfo() {
    this->mIsDownWeakRegion = false;
    this->mIsThrust = false;
    this->mAttackType = 0;
    this->mSurfaceType = 0;
    this->mpDefenderOwner = nullptr;
    this->mpAttackerOwner = nullptr;
    this->mpDefender = nullptr;
    this->mpAttacker = nullptr;
    this->mAttackReactionType = 1;
    this->mAttackLevel = 0;
    this->mIsNoDamage = false;
    this->mWeaponCategory = 0;
    this->mAttackerType = 7;
    this->mDefenderType = 7;
    this->mAttackerBodySize = 1;
    this->mElementType = static_cast<nDDOGame::ELEMENT_TYPE>(1);
    this->mEnemyWeaponType = 0xFFFFFFFF;
    this->mWeaponType = 0;
    this->mSeType = 0;
    this->mIsNonePhysSe = false;
    this->mIsNoneElementSe = false;
    this->mHitPos.x = ::MtVector3::Zero.x;
    this->mHitPos.y = ::MtVector3::Zero.y;
    this->mHitPos.z = ::MtVector3::Zero.z;
    this->mHitPos.pad_ = 0.0f;
    this->mJointNo = -1;
}

inline MtAllocator* cpHpDamageCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpHpDamageCtrl::DTI);
}

inline void cpHpDamageCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpHpDamageCtrl::DTI)->memFree(p_addr);
}
