#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cOcdCustomReqInfo.h"
#include "../../generated/shared/nAction.h"
#include "nObjCollision.h"
#include "nObjCondition.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtPropertyList;
class cOcdBase;
class cOcdCustomReqInfo;
class cOcdImmuneParamRes;
class cOcdMsgCtrl2;
class cOcdStatusParamRes;
class cpOcdCtrl;
class uDDOModel;

// Declarations
class cOcdActParam;
class cOcdInfo;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cOcdActParam
{
    friend class cpOcdCtrl;
public:
    u32 getInitLandActNo() const;
    void setInitLandActNo(u32 NewValue);
    nAction::ACT_PRIO getInitLandActPrio() const;
    void setInitLandActPrio(nAction::ACT_PRIO NewValue);
    u32 getInitActionNo() const;
    void setInitActionNo(u32 NewValue);
    nAction::ACT_PRIO getInitActPriority() const;
    void setInitActPriority(nAction::ACT_PRIO NewValue);
    u32 getInitFallActNo() const;
    void setInitFallActNo(u32 NewValue);
    nAction::ACT_PRIO getInitFallActPrio() const;
    void setInitFallActPrio(nAction::ACT_PRIO NewValue);
    u32 getInitDownActNo() const;
    void setInitDownActNo(u32 NewValue);
    nAction::ACT_PRIO getInitDownActPrio() const;
    void setInitDownActPrio(nAction::ACT_PRIO NewValue);
    u32 getEndActionNo() const;
    void setEndActionNo(u32 NewValue);
    nAction::ACT_PRIO getEndActPriority() const;
    void setEndActPriority(nAction::ACT_PRIO NewValue);
    u32 getMainActionNo() const;
    void setMainActionNo(u32 NewValue);
    nAction::ACT_PRIO getMainActPriority() const;
    void setMainActPriority(nAction::ACT_PRIO NewValue);
    u32 getResetActionNo() const;
    void setResetActionNo(u32 NewValue);
    nAction::ACT_PRIO getResetPrority() const;
    void setResetPrority(nAction::ACT_PRIO NewValue);
    u8 getReactionStartTiming() const;
    void setReactionStartTiming(u8 NewValue);
    u8 getTimerStartTiming() const;
    void setTimerStartTiming(u8 NewValue);
    cOcdActParam(u32 InitLandActNo, nAction::ACT_PRIO InitLandPrio, u32 InitActNo, nAction::ACT_PRIO InitPriority, u32 InitFallActNo, nAction::ACT_PRIO InitFallPrio, u32 InitDownActNo, nAction::ACT_PRIO InitDownPrio, u32 ResetActNo, nAction::ACT_PRIO ResetPriority, u32 EndActNo, nAction::ACT_PRIO EndPriority, u32 MainActNo, nAction::ACT_PRIO MainPriority, u8 ReactionStartTiming, u8 TimerStartTiming);
    const cOcdActParam& operator=(const cOcdActParam& src);
private:
    u32 mInitLandActNo;  // offset: 0x0
    nAction::ACT_PRIO mInitLandActPrio;  // offset: 0x4
    u32 mInitActionNo;  // offset: 0x8
    nAction::ACT_PRIO mInitActPriority;  // offset: 0xc
    u32 mInitFallActNo;  // offset: 0x10
    nAction::ACT_PRIO mInitFallActPrio;  // offset: 0x14
    u32 mInitDownActNo;  // offset: 0x18
    nAction::ACT_PRIO mInitDownActPrio;  // offset: 0x1c
    u32 mEndActionNo;  // offset: 0x20
    nAction::ACT_PRIO mEndActPriority;  // offset: 0x24
    u32 mMainActionNo;  // offset: 0x28
    nAction::ACT_PRIO mMainActPriority;  // offset: 0x2c
    u32 mResetActionNo;  // offset: 0x30
    nAction::ACT_PRIO mResetPrority;  // offset: 0x34
    u8 mReactionStartTiming;  // offset: 0x38
    u8 mTimerStartTiming;  // offset: 0x39
};

class cOcdInfo : public MtObject
{
    friend class cOcdMsgCtrl2;
    friend class cpOcdCtrl;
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
    cOcdInfo();
    cOcdInfo(const MtDTI* pDTI, const cOcdActParam& param);
    virtual ~cOcdInfo();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
private:
    void init();
    void setup();
public:
    const cOcdActParam& getOcdActParam() const;
    bool isActive() const;
    void reqChangeOcdMode(nObjCondition::OCD_REQ_MODE mode, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType);
    bool isReqestAbleCustom(s32 priority) const;
    void setCustomReqest(const cOcdCustomReqInfo& reqInfo, s32 priority);
    bool isCustomRequest() const;
    const cOcdCustomReqInfo& getCustomRequest() const;
    void clearCustomReqInfo();
    nObjCondition::OCD_MODE getOcdMode() const;
    void setOcdMode(nObjCondition::OCD_MODE mode);
    nObjCondition::OCD_REQ_MODE getOcdModeReq() const;
    void setOcdModeReq(nObjCondition::OCD_REQ_MODE mode);
    nObjCondition::OCD_MODE_REQ_RESULT getOcdReqResult() const;
    void setOcdReqResult(nObjCondition::OCD_MODE_REQ_RESULT mode);
    void checkCheckOcd();
    void reportCheatOcd();
    u32 getOcdId();
private:
    void turnOffChengeRequest();
    void turnOffReqResult();
    void changeMode(nObjCondition::OCD_MODE mode);
    void setStatusParamRes(const cOcdStatusParamRes& data);
    void setImuuneParamRes(const cOcdImmuneParamRes& data);
    nObjCondition::OCD_MODE getOcdModeCheatCheck() const;
    void setModeCheatCheck(nObjCondition::OCD_MODE mode);
    nObjCondition::OCD_REQ_MODE getOcdModeReqCheatCheck() const;
    void setOcdModeReqCheatCheck(nObjCondition::OCD_REQ_MODE mode);
    nObjCondition::OCD_MODE_REQ_RESULT getOcdReqResultCheatCheck() const;
    void setOcdReqResultCheatCheck(nObjCondition::OCD_MODE_REQ_RESULT mode);
    const MtDTI* getDtiPtr() const;
    void setDtiPtr(const MtDTI* NewValue);
    nObjCondition::OCD_MODE getOcdModePrivate() const;
    void setOcdModePrivate(nObjCondition::OCD_MODE NewValue);
    nObjCondition::OCD_REQ_MODE getOcdModeReqPrivate() const;
    void setOcdModeReqPrivate(nObjCondition::OCD_REQ_MODE NewValue);
    nObjCondition::OCD_MODE_REQ_RESULT getOcdReqResultPrivate() const;
    void setOcdReqResultPrivate(nObjCondition::OCD_MODE_REQ_RESULT NewValue);
    u32 getOcdModeCheatCheckPrivate() const;
    void setOcdModeCheatCheckPrivate(u32 NewValue);
    u32 getOcdModeReqCheatCheckPrivate() const;
    void setOcdModeReqCheatCheckPrivate(u32 NewValue);
    u32 getOcdReqResultCheatCheckPrivate() const;
    void setOcdReqResultCheatCheckPrivate(u32 NewValue);
    bool isBadOcd() const;
private:
    cOcdBase* mpObjCondition;  // offset: 0x8
    u32 mOcdUID;  // offset: 0x10
    cOcdActParam mOcdActParam;  // offset: 0x14
    cOcdCustomReqInfo mOcdCustomReq;  // offset: 0x50
    const MtDTI* mpDTI_Guard;  // offset: 0x68
    cpOcdCtrl* mpOcdCtrl;  // offset: 0x70
    uDDOModel* mpModel;  // offset: 0x78
    nObjCondition::OCD_MODE mOcdMode;  // offset: 0x80
    nObjCondition::OCD_REQ_MODE mOcdModeReq;  // offset: 0x84
    nObjCondition::OCD_MODE_REQ_RESULT mOcdReqResult;  // offset: 0x88
    u32 mOcdModeCheatCheck;  // offset: 0x8c
    u32 mOcdModeReqCheatCheck;  // offset: 0x90
    u32 mOcdReqResultCheatCheck;  // offset: 0x94
public:
    static MyDTI DTI;
};

namespace nEnemy {
extern cOcdInfo EnemyGoodStatusList[27];
}

namespace nEnemy {
extern cOcdInfo EnemyBadStatusList[31];
}

namespace nEnemy {
extern cOcdInfo BigEnemyGoodStatusList[27];
}

namespace nEnemy {
extern cOcdInfo BigEnemyBadStatusList[31];
}

namespace nEnemy {
extern cOcdInfo FlyEnemyGoodStatusList[27];
}

namespace nEnemy {
extern cOcdInfo FlyEnemyBadStatusList[31];
}

namespace nEnemy {
extern cOcdInfo FlyBigEnemyGoodStatusList[27];
}

namespace nEnemy {
extern cOcdInfo FlyBigEnemyBadStatusList[31];
}

namespace nEnemy {
extern cOcdInfo FloatEnemyGoodStatusList[27];
}

namespace nEnemy {
extern cOcdInfo FloatEnemyBadStatusList[31];
}

namespace nEnemy {
extern cOcdInfo ErosionEnemyOrgOcdList[3];
}

namespace nEnemy {
extern cOcdInfo BigEnemyEnemyList[3];
}

namespace nEnemy {
extern cOcdInfo EnemyOcdEnchantList[5];
}

inline u32 cOcdActParam::getMainActionNo() const {
    return this->mMainActionNo;
}

inline nAction::ACT_PRIO cOcdActParam::getMainActPriority() const {
    return this->mMainActPriority;
}

inline void* cOcdInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nObjCondition::OCD_MODE cOcdInfo::getOcdModeCheatCheck() const {
    return static_cast<nObjCondition::OCD_MODE>(this->mOcdModeCheatCheck);
}

inline void cOcdInfo::setModeCheatCheck(nObjCondition::OCD_MODE mode) {
    this->mOcdModeCheatCheck = static_cast<u32>(~mode);
}

inline nObjCondition::OCD_REQ_MODE cOcdInfo::getOcdModeReqCheatCheck() const {
    return static_cast<nObjCondition::OCD_REQ_MODE>(this->mOcdModeReqCheatCheck);
}

inline nObjCondition::OCD_MODE_REQ_RESULT cOcdInfo::getOcdReqResultCheatCheck() const {
    return static_cast<nObjCondition::OCD_MODE_REQ_RESULT>(this->mOcdReqResultCheatCheck);
}

inline void cOcdInfo::setOcdReqResultCheatCheck(nObjCondition::OCD_MODE_REQ_RESULT mode) {
    this->mOcdReqResultCheatCheck = static_cast<u32>(~mode);
}

inline void cOcdInfo::setDtiPtr(const MtDTI* NewValue) {
    this->mpDTI_Guard = NewValue;
}

inline nObjCondition::OCD_MODE cOcdInfo::getOcdModePrivate() const {
    return this->mOcdMode;
}

inline void cOcdInfo::setOcdModePrivate(nObjCondition::OCD_MODE NewValue) {
    this->mOcdMode = NewValue;
}

inline nObjCondition::OCD_REQ_MODE cOcdInfo::getOcdModeReqPrivate() const {
    return this->mOcdModeReq;
}

inline nObjCondition::OCD_MODE_REQ_RESULT cOcdInfo::getOcdReqResultPrivate() const {
    return this->mOcdReqResult;
}

inline void cOcdInfo::setOcdReqResultPrivate(nObjCondition::OCD_MODE_REQ_RESULT NewValue) {
    this->mOcdReqResult = NewValue;
}

inline u32 cOcdInfo::getOcdModeCheatCheckPrivate() const {
    return this->mOcdModeCheatCheck;
}

inline void cOcdInfo::setOcdModeCheatCheckPrivate(u32 NewValue) {
    this->mOcdModeCheatCheck = NewValue;
}

inline u32 cOcdInfo::getOcdModeReqCheatCheckPrivate() const {
    return this->mOcdModeReqCheatCheck;
}

inline u32 cOcdInfo::getOcdReqResultCheatCheckPrivate() const {
    return this->mOcdReqResultCheatCheck;
}

inline void cOcdInfo::setOcdReqResultCheatCheckPrivate(u32 NewValue) {
    this->mOcdReqResultCheatCheck = NewValue;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cOcdActParam::cOcdActParam(u32 InitLandActNo, nAction::ACT_PRIO InitLandPrio, u32 InitActNo, nAction::ACT_PRIO InitPriority, u32 InitFallActNo, nAction::ACT_PRIO InitFallPrio, u32 InitDownActNo, nAction::ACT_PRIO InitDownPrio, u32 ResetActNo, nAction::ACT_PRIO ResetPriority, u32 EndActNo, nAction::ACT_PRIO EndPriority, u32 MainActNo, nAction::ACT_PRIO MainPriority, u8 ReactionStartTiming, u8 TimerStartTiming) {
    setInitLandActNo(InitLandActNo);
    setInitLandActPrio(InitLandPrio);
    setInitActionNo(InitActNo);
    setInitActPriority(InitPriority);
    setInitFallActNo(InitFallActNo);
    setInitFallActPrio(InitFallPrio);
    setInitDownActNo(InitDownActNo);
    setInitDownActPrio(InitDownPrio);
    setResetActionNo(ResetActNo);
    setResetPrority(ResetPriority);
    setEndActionNo(EndActNo);
    setEndActPriority(EndPriority);
    setMainActionNo(MainActNo);
    setMainActPriority(MainPriority);
    setReactionStartTiming(ReactionStartTiming);
    setTimerStartTiming(TimerStartTiming);
}

inline nAction::ACT_PRIO cOcdActParam::getEndActPriority() const {
    return mEndActPriority;
}

inline u32 cOcdActParam::getEndActionNo() const {
    return mEndActionNo;
}

inline nAction::ACT_PRIO cOcdActParam::getInitActPriority() const {
    return mInitActPriority;
}

inline u32 cOcdActParam::getInitActionNo() const {
    return mInitActionNo;
}

inline u32 cOcdActParam::getInitDownActNo() const {
    return mInitDownActNo;
}

inline nAction::ACT_PRIO cOcdActParam::getInitDownActPrio() const {
    return mInitDownActPrio;
}

inline u32 cOcdActParam::getInitFallActNo() const {
    return mInitFallActNo;
}

inline nAction::ACT_PRIO cOcdActParam::getInitFallActPrio() const {
    return mInitFallActPrio;
}

inline u32 cOcdActParam::getInitLandActNo() const {
    return mInitLandActNo;
}

inline nAction::ACT_PRIO cOcdActParam::getInitLandActPrio() const {
    return mInitLandActPrio;
}

inline u8 cOcdActParam::getReactionStartTiming() const {
    return mReactionStartTiming;
}

inline u32 cOcdActParam::getResetActionNo() const {
    return mResetActionNo;
}

inline nAction::ACT_PRIO cOcdActParam::getResetPrority() const {
    return mResetPrority;
}

inline u8 cOcdActParam::getTimerStartTiming() const {
    return mTimerStartTiming;
}

inline const cOcdActParam& cOcdActParam::operator=(const cOcdActParam& src) {
    setInitLandActNo(src.getInitLandActNo());
    setInitLandActPrio(src.getInitLandActPrio());
    setInitActionNo(src.getInitActionNo());
    setInitActPriority(src.getInitActPriority());
    setInitFallActNo(src.getInitFallActNo());
    setInitFallActPrio(src.mInitFallActPrio);
    setInitDownActNo(src.getInitDownActNo());
    setInitDownActPrio(src.getInitDownActPrio());
    setResetActionNo(src.getResetActionNo());
    setResetPrority(src.getResetPrority());
    setEndActionNo(src.getEndActionNo());
    setEndActPriority(src.mEndActPriority);
    setMainActionNo(src.mMainActionNo);
    setMainActPriority(src.mMainActPriority);
    setReactionStartTiming(src.getReactionStartTiming());
    setTimerStartTiming(src.getTimerStartTiming());
    return *this;
}

inline void cOcdActParam::setEndActPriority(nAction::ACT_PRIO NewValue) {
    mEndActPriority = NewValue;
}

inline void cOcdActParam::setEndActionNo(u32 NewValue) {
    mEndActionNo = NewValue;
}

inline void cOcdActParam::setInitActPriority(nAction::ACT_PRIO NewValue) {
    mInitActPriority = NewValue;
}

inline void cOcdActParam::setInitActionNo(u32 NewValue) {
    mInitActionNo = NewValue;
}

inline void cOcdActParam::setInitDownActNo(u32 NewValue) {
    mInitDownActNo = NewValue;
}

inline void cOcdActParam::setInitDownActPrio(nAction::ACT_PRIO NewValue) {
    mInitDownActPrio = NewValue;
}

inline void cOcdActParam::setInitFallActNo(u32 NewValue) {
    mInitFallActNo = NewValue;
}

inline void cOcdActParam::setInitFallActPrio(nAction::ACT_PRIO NewValue) {
    mInitFallActPrio = NewValue;
}

inline void cOcdActParam::setInitLandActNo(u32 NewValue) {
    mInitLandActNo = NewValue;
}

inline void cOcdActParam::setInitLandActPrio(nAction::ACT_PRIO NewValue) {
    mInitLandActPrio = NewValue;
}

inline void cOcdActParam::setMainActPriority(nAction::ACT_PRIO NewValue) {
    mMainActPriority = NewValue;
}

inline void cOcdActParam::setMainActionNo(u32 NewValue) {
    mMainActionNo = NewValue;
}

inline void cOcdActParam::setReactionStartTiming(u8 NewValue) {
    mReactionStartTiming = NewValue;
}

inline void cOcdActParam::setResetActionNo(u32 NewValue) {
    mResetActionNo = NewValue;
}

inline void cOcdActParam::setResetPrority(nAction::ACT_PRIO NewValue) {
    mResetPrority = NewValue;
}

inline void cOcdActParam::setTimerStartTiming(u8 NewValue) {
    mTimerStartTiming = NewValue;
}

inline void cOcdInfo::changeMode(nObjCondition::OCD_MODE mode) {
    setOcdMode(mode);
}

inline const MtDTI* cOcdInfo::getDtiPtr() const {
    return mpDTI_Guard;
}

inline const cOcdActParam& cOcdInfo::getOcdActParam() const {
    return mOcdActParam;
}

inline void cOcdInfo::init() {
    mpOcdCtrl = nullptr;
    mpObjCondition = nullptr;
    mpModel = nullptr;
    setOcdMode(static_cast<nObjCondition::OCD_MODE>(0));
    setOcdModeReq(static_cast<nObjCondition::OCD_REQ_MODE>(0));
    setOcdReqResult(static_cast<nObjCondition::OCD_MODE_REQ_RESULT>(0));
    mOcdUID = 0;
}

inline void cOcdInfo::setOcdModeReq(nObjCondition::OCD_REQ_MODE mode) {
    setOcdModeReqPrivate(mode);
    setOcdModeReqCheatCheck(mode);
}

inline void cOcdInfo::setOcdModeReqCheatCheck(nObjCondition::OCD_REQ_MODE mode) {
    setOcdModeReqCheatCheckPrivate(~static_cast<u32>(mode));
}

inline void cOcdInfo::setOcdModeReqCheatCheckPrivate(u32 NewValue) {
    mOcdModeReqCheatCheck = NewValue;
}

inline void cOcdInfo::setOcdModeReqPrivate(nObjCondition::OCD_REQ_MODE NewValue) {
    mOcdModeReq = NewValue;
}

inline MtAllocator* cOcdInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cOcdInfo::DTI);
}

inline void cOcdInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOcdInfo::DTI)->memFree(p_addr);
}
