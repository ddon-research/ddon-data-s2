#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "nDDOUtility.h"
#include "nRegionStatus.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cChildRegionStatus;
class cCorePointMsg;
class cEfcHandle;
class cParentRegionStatus;
class cpHpDamageCtrl;
namespace nRegionStatus { struct stCorePointSlaveMsg; }
class uEnemy;

// Declarations
class cCorePointInfo;
class cCorePointReqestInfo;
class cpCorePointCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cReqesutCashArray = nDDOUtility::cArray<cCorePointReqestInfo, 8>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using time_t = long int;
using t64 = time_t;
using u32 = unsigned int;

class cCorePointInfo : public MtObject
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
    cCorePointInfo();
    void updatePtr();
    void updateEfcHandle();
    void init();
    void move();
    void final();
    void requestErase();
    void executeErase();
    void eraseMyMsgFromContext();
    s32 findMyIndexFromContext();
public:
    cEfcHandle* mpEfcHandle;  // offset: 0x8
    cpCorePointCtrl* mpCorePointCtrl;  // offset: 0x10
    uEnemy* mpEnemy;  // offset: 0x18
    s32 mRegionNo;  // offset: 0x20
    s32 mCorePointID;  // offset: 0x24
    f32 mActiveTimer;  // offset: 0x28
    f32 mActiveTimerMax;  // offset: 0x2c
    nRegionStatus::CORE_POINT_TYPE mCorePointType;  // offset: 0x30
    u32 mParentRegionNo;  // offset: 0x34
    t64 mCreatedTime;  // offset: 0x38
    bool mEraseFlag;  // offset: 0x40
    static MyDTI DTI;
};

class cCorePointReqestInfo : public MtObject
{
    friend class cpCorePointCtrl;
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
    cCorePointReqestInfo();
    void copy(const cCorePointReqestInfo& info);
    void clear();
public:
    s32 mRegionNo;  // offset: 0x8
    f32 mActiveTime;  // offset: 0xc
private:
    s32 mCorePointID;  // offset: 0x10
    t64 mCreatedTime;  // offset: 0x18
    bool mIsReceive;  // offset: 0x20
public:
    static MyDTI DTI;
};

class cpCorePointCtrl : public cpComponent
{
    friend class cCorePointInfo;
public:
    enum SLAVE_MSG_MODE
    {
        MODE_INVALID = 0,
        MODE_NONE = 1,
        MODE_REQUEST = 2,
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
    cpCorePointCtrl();
    virtual ~cpCorePointCtrl();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 8
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void updatePtr();  // vtable slot 9
    virtual void updateEfcHandle();  // vtable slot 10
    void before();
    void update();
    void compMoveAfter();
    bool isCorePoint(u32 regionNo, nRegionStatus::CORE_POINT_TYPE coreType) const;
    bool isCorePoint(const cChildRegionStatus* pRegion, nRegionStatus::CORE_POINT_TYPE coreType) const;
    bool isCorePointActive(u32 regionNo, nRegionStatus::CORE_POINT_TYPE coreType) const;
    bool isCorePointActive(nRegionStatus::CORE_POINT_TYPE coreType) const;
    u32 getCorePointNum(nRegionStatus::CORE_POINT_TYPE coreType) const;
    u32 getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE coreType) const;
    const cCorePointInfo* getActiveCorePointFromIndex(u32 index) const;
    u32 getActiveCorePointArrayNum() const;
    MtVector3 getActiveCorePointPos(const cCorePointInfo* pInfo) const;
    void requestCorePointActive(const cCorePointReqestInfo& info);
    void reqCorePointAllActive(f32 times, nRegionStatus::CORE_POINT_TYPE coreType);
    void requestCorePointAddTime(u32 regionNo, f32 addTime);
    const MtTypedArray<cCorePointInfo>& getCorePointActiveArray() const;
    MtTypedArray<cCorePointInfo>& getCorePointActiveArray();
    u32 getCorePointColNum(nRegionStatus::CORE_POINT_TYPE coreType);
    void corePpointActiveReqOff();
private:
    cpHpDamageCtrl* findHpDamageCtrl() const;
    cChildRegionStatus* findChildRegion(u32 regionNo) const;
    cParentRegionStatus* findParentRegion(u32 regionNo) const;
    bool isEnableCorePointActive(nRegionStatus::CORE_POINT_TYPE coreType) const;
    void registActiveCorePoint(const cCorePointReqestInfo& info, bool isSend);
    void registActiveCorePoint(const cCorePointReqestInfo& info, s32 corePointID, nRegionStatus::CORE_POINT_TYPE coreType, bool isSend);
    void reNewActiveCorePoint(cCorePointInfo* pOldInfo, const cCorePointReqestInfo& info, bool isSend);
    s32 findActiveCorePointIndex(s32 regionNo);
    cCorePointInfo* findActiveCorePoint(u32 regionNo);
    cCorePointInfo* findActiveCorePointFromIndex(s32 index);
    void eraseActiveCorePoint(u32 regionNo);
    void eraseActiveCorePointFromIndex(s32 index);
    void eraseActiveCorePointErosion();
    void checkCorePointID();
    void checkOwnerStatus();
    void checkErase();
    void checkSlaveMsg();
    void checkRequest();
    void checkRequestCore(const cCorePointReqestInfo& info, bool isSend);
    void clearReqestInfo();
    void callUpdate();
public:
    void receiveCorePointMsg(bool recvFlag);
    void receiveCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& msg);
private:
    u32 makeRegionMask() const;
    void checkReceiveMsg();
    void addCorePointMsgToCotext(const cCorePointInfo* pInfo);
    void receiveCorePointMsgSub(cCorePointMsg* pMsg);
    void composeCorePointInfo(const cCorePointInfo* pInfo, cCorePointMsg* pMsg);
    void decomposeCorePointInfo(const cCorePointMsg* pMsg, cCorePointReqestInfo& info);
    f32 calcActiveTime(const cCorePointMsg* pMsg) const;
    void composeToSlaveMsg(const cCorePointReqestInfo& info, nRegionStatus::stCorePointSlaveMsg* pMsg);
    void decomposeSlaveMsgToReq(const nRegionStatus::stCorePointSlaveMsg& msg, cCorePointReqestInfo& info);
private:
    uEnemy* mpEnemy;  // offset: 0x50
    MtTypedArray<cCorePointInfo> mActiveCorePointArray;  // offset: 0x58
    cReqesutCashArray mReqCashArray;  // offset: 0x78
    u32 mCorePointReqestNum;  // offset: 0x1b8
    bool mIsEnableCorePointReq;  // offset: 0x1bc
    bool mIsEnableCorePointReqOld;  // offset: 0x1bd
    bool mIsReceiveMsg;  // offset: 0x1be
    cReqesutCashArray mReceiveCashArray;  // offset: 0x1c0
    SLAVE_MSG_MODE mSlaveMsgMode;  // offset: 0x300
    bool mIsWaitTimerActive;  // offset: 0x304
    f32 mSlaveMsgWaitTimer;  // offset: 0x308
    f32 mSlaveMsgWaitTimeMax;  // offset: 0x30c
public:
    static MyDTI DTI;
};

inline void* cCorePointInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCorePointInfo::cCorePointInfo() {
    this->mRegionNo = -1;
    this->mCorePointID = -1;
    this->mCorePointType = static_cast<nRegionStatus::CORE_POINT_TYPE>(1);
    this->mActiveTimer = 0.0f;
    this->mActiveTimerMax = 0.0f;
    this->mEraseFlag = false;
    this->mCreatedTime = 0;
    this->mpEnemy = nullptr;
    this->mpCorePointCtrl = nullptr;
    this->mpEfcHandle = nullptr;
    this->mParentRegionNo = 11;
}

inline void* cCorePointReqestInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCorePointReqestInfo::cCorePointReqestInfo() {
    this->mRegionNo = -1;
    this->mActiveTime = 0.0f;
    this->mCorePointID = -1;
    this->mIsReceive = false;
    this->mCreatedTime = 0;
}

inline void* cpCorePointCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void cpCorePointCtrl::corePpointActiveReqOff() {
    this->mIsEnableCorePointReq = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cCorePointMsg.h"
#include "cParentRegionStatus.h"
#include "cpErosionEnemy.h"
#include "cpHpDamageCtrl.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "uEnemy.h"

inline void cCorePointInfo::executeErase() {
    eraseMyMsgFromContext();
}

inline void cCorePointInfo::final() {
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 1);
        mpEfcHandle = nullptr;
    }
}

inline s32 cCorePointInfo::findMyIndexFromContext() {
    cContextInterface& context = mpEnemy->mContextInterface;
    const u32 num = cContextInterface::getCorePointMsgNum(context.mpContextInstance, context.mpContextCharacter);
    for (u32 i = 0; i < num; i++) {
        const cCorePointMsg* pMsg = cContextInterface::getCorePointMsg(context.mpContextInstance, context.mpContextCharacter, i);
        if (pMsg != nullptr) {
            const u32 id = static_cast<u16>(pMsg->mRegionCorePointID);
            if (static_cast<s32>(id & 0xff) == mCorePointID && static_cast<s32>(id >> 8) == mRegionNo && pMsg->getCreatedTime() == mCreatedTime) {
                return i;
            }
        }
    }
    return -1;
}

inline void cCorePointInfo::requestErase() {
    mEraseFlag = true;
}

inline void cCorePointInfo::updatePtr() {
    nDDOUtility::updateUnitPtr<uEnemy>(&mpEnemy);
}

inline void cCorePointReqestInfo::clear() {
    // unproven
    mRegionNo = -1;
    mActiveTime = 0.0f;
    mCorePointID = -1;
    mIsReceive = false;
    mCreatedTime = 0;
}

inline void cCorePointReqestInfo::copy(const cCorePointReqestInfo& info) {
    mRegionNo = info.mRegionNo;
    mActiveTime = info.mActiveTime;
    mCorePointID = info.mCorePointID;
    mIsReceive = info.mIsReceive;
    mCreatedTime = info.mCreatedTime;
}

inline void cpCorePointCtrl::addCorePointMsgToCotext(const cCorePointInfo* pInfo) {
    if (mpEnemy == nullptr) {
        return;
    }
    const s32 maxRegionNo = 256;
    const s32 maxCorePointID = 256;
    if (pInfo->mRegionNo < 0 || pInfo->mCorePointID < 0 || pInfo->mRegionNo > maxRegionNo || pInfo->mCorePointID > maxCorePointID) {
        return;
    }
    cCorePointMsg msg;
    composeCorePointInfo(pInfo, &msg);
    mpEnemy->getContextInterface().addCorePointMsg(&msg);
}

inline f32 cpCorePointCtrl::calcActiveTime(const cCorePointMsg* pMsg) const {
    t64 reveiveTime = pMsg->getCreatedTime();
    t64 currentTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLocalSystemTime();
    t64 TimeLag = currentTime - reveiveTime;
    f32 fps = sMain::getInstance()->getFps();
    f32 activeTimeLag = static_cast<f32>(TimeLag) * fps / -1000.0f;
    f32 activeTime = static_cast<f32>(pMsg->getActiveTimer()) * fps + activeTimeLag;
    return activeTime;
}

inline void cpCorePointCtrl::callUpdate() {
    for (s32 i = 0; i < static_cast<s32>(mActiveCorePointArray.length()); i++) {
        if (mActiveCorePointArray[i] == nullptr) {
            continue;
        }
        mActiveCorePointArray[i]->move();
    }
}

inline void cpCorePointCtrl::checkCorePointID() {
    for (s32 i = 0; i < static_cast<s32>(mActiveCorePointArray.length()); i++) {
        if (mActiveCorePointArray[i] == nullptr) {
            continue;
        }
        if (mActiveCorePointArray[i]->mEraseFlag) {
            continue;
        }
        bool isErase = false;
        s32 regionNo = mActiveCorePointArray[i]->mRegionNo;
        const cChildRegionStatus* pRegion = findChildRegion(regionNo);
        if (pRegion == nullptr) {
            isErase = true;
        }
        if (pRegion != nullptr && pRegion->mCorePointID != mActiveCorePointArray[i]->mCorePointID) {
            isErase = true;
        }
        if (isErase) {
            mActiveCorePointArray[i]->requestErase();
        }
    }
}

inline void cpCorePointCtrl::checkErase() {
    for (s32 i = 0; i < static_cast<s32>(mActiveCorePointArray.length()); i++) {
        if (mActiveCorePointArray[i] == nullptr) {
            continue;
        }
        if (mActiveCorePointArray[i]->mEraseFlag) {
            eraseActiveCorePointFromIndex(i);
            i--;
        }
    }
}

inline void cpCorePointCtrl::checkReceiveMsg() {
    for (u32 i = 0; i < 8; i++) {
        if (mReceiveCashArray[i].mIsReceive) {
            checkRequestCore(mReceiveCashArray[i], false);
            mReceiveCashArray[i].clear();
        }
    }
}

inline void cpCorePointCtrl::checkRequest() {
    u32 reqNum = mCorePointReqestNum;
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isMaster()) {
        for (u32 i = 0; i < reqNum; i++) {
            checkRequestCore(mReqCashArray[i], true);
        }
    }
}

inline void cpCorePointCtrl::clearReqestInfo() {
    mCorePointReqestNum = 0;
    u32 num = 8;
    for (u32 i = 0; i < num; i++) {
        mReqCashArray.elems[i].clear();
    }
}

inline void cpCorePointCtrl::composeCorePointInfo(const cCorePointInfo* pInfo, cCorePointMsg* pMsg) {
    u16 coreID = (pInfo->mRegionNo << 8) | pInfo->mCorePointID;
    pMsg->setRegionCorePointID(coreID);
    pMsg->setActiveTimer(pInfo->mActiveTimer / sMain::getInstance()->getFps());
    pMsg->setCreatedTime(pInfo->mCreatedTime);
}

inline void cpCorePointCtrl::composeToSlaveMsg(const cCorePointReqestInfo& info, nRegionStatus::stCorePointSlaveMsg* pMsg) {
    const cChildRegionStatus* pRegin = findChildRegion(info.mRegionNo);
    if (pRegin == nullptr) {
        return;
    }
    s32 corePointID = pRegin->mCorePointID;
    u16 coreID = info.mRegionNo << 8;
    coreID |= corePointID;
    pMsg->mRegionCorePointID = coreID;
    pMsg->mActiveTimer = static_cast<u16>(info.mActiveTime / sMain::getInstance()->getFps());
}

inline void cpCorePointCtrl::decomposeCorePointInfo(const cCorePointMsg* pMsg, cCorePointReqestInfo& info) {
    u16 mask = pMsg->getRegionCorePointID();
    info.mRegionNo = static_cast<u32>(mask) >> 8;
    info.mCorePointID = mask & 0xff;
}

inline cCorePointInfo* cpCorePointCtrl::findActiveCorePoint(u32 regionNo) {
    s32 index = findActiveCorePointIndex(regionNo);
    return findActiveCorePointFromIndex(index);
}

inline cCorePointInfo* cpCorePointCtrl::findActiveCorePointFromIndex(s32 index) {
    if (index < 0) {
        return nullptr;
    }
    return mActiveCorePointArray[index];
}

inline s32 cpCorePointCtrl::findActiveCorePointIndex(s32 regionNo) {
    u32 num = mActiveCorePointArray.length();
    for (u32 i = 0; i < num; i++) {
        cCorePointInfo* pInfo = mActiveCorePointArray[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->mRegionNo == regionNo) {
            return i;
        }
    }
    return -1;
}

inline cChildRegionStatus* cpCorePointCtrl::findChildRegion(u32 regionNo) const {
    cpHpDamageCtrl* pHpDamageCtrl = findHpDamageCtrl();
    if (pHpDamageCtrl == nullptr) {
        return nullptr;
    }
    cChildRegionStatus* pRegion = pHpDamageCtrl->findChildRegionFromNo(regionNo);
    return pRegion;
}

inline cpHpDamageCtrl* cpCorePointCtrl::findHpDamageCtrl() const {
    if (mpEnemy == nullptr) {
        return nullptr;
    }
    return mpEnemy->getHpDamageCtrlPtr();
}

inline bool cpCorePointCtrl::isCorePoint(const cChildRegionStatus* pRegion, nRegionStatus::CORE_POINT_TYPE coreType) const {
    if (pRegion->mCorePointType == nRegionStatus::CORE_POINT_NONE) {
        return false;
    }
    if (pRegion->mCorePointID < 0) {
        return false;
    }
    switch (coreType) {
    case nRegionStatus::CORE_POINT_TYPE_ALL:
        return true;
    case nRegionStatus::CORE_POINT_TYPE_EROSION_ALL:
        if (nRegionStatus::isCorePointErosion(pRegion->mCorePointType)) {
            return true;
        }
        break;
    case nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL:
        if (nRegionStatus::isCorePointErosionTentacle(pRegion->mCorePointType)) {
            return true;
        }
        break;
    }
    return pRegion->mCorePointType == coreType;
}

inline bool cpCorePointCtrl::isEnableCorePointActive(nRegionStatus::CORE_POINT_TYPE coreType) const {
    bool ret = true;
    cpHpDamageCtrl* pHpDamageCtrl = findHpDamageCtrl();
    if (pHpDamageCtrl == nullptr) {
        return false;
    }
    if (nRegionStatus::isCorePointErosion(coreType)) {
        nRegionStatus::P_REGION_CATEGORY category = nRegionStatus::P_REGION_CATEGORY_NORMAL;
        switch (coreType) {
        case nRegionStatus::CORE_POINT_TYPE_EROSION_MASK_1:
            category = nRegionStatus::P_REGION_CATEGORY_EROSION_1;
            break;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_MASK_2:
            category = nRegionStatus::P_REGION_CATEGORY_EROSION_2;
            break;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_MASK_3:
            category = nRegionStatus::P_REGION_CATEGORY_EROSION_3;
            break;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_MASK_4:
            category = nRegionStatus::P_REGION_CATEGORY_EROSION_4;
            break;
        default:
            return ret;
        }
        const cParentRegionStatus* pRegion = pHpDamageCtrl->findRegionFromCategory(category);
        if (pRegion != nullptr) {
            ret = pRegion->isDead();
        }
    }
    return ret;
}

inline void cpCorePointCtrl::receiveCorePointMsgSub(cCorePointMsg* pMsg) {
    pMsg->notifySended();
    f32 activeTime = calcActiveTime(pMsg);
    if (activeTime < 0.0f) {
        pMsg->requestErace();
        return;
    }
    bool isSuccess = false;
    for (u32 i = 0; i < 8; i++) {
        if (!mReceiveCashArray.elems[i].mIsReceive) {
            cCorePointReqestInfo info;
            info.mActiveTime = activeTime;
            decomposeCorePointInfo(pMsg, info);
            info.mCreatedTime = pMsg->getCreatedTime();
            info.mIsReceive = true;
            mReceiveCashArray.elems[i].copy(info);
            isSuccess = true;
            break;
        }
    }
    if (isSuccess) {
        mIsReceiveMsg = true;
    }
}

inline void* cCorePointInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCorePointInfo::DTI)->memAlloc(sz, align, ::cCorePointInfo::DTI.::MtDTI::getID());
}

inline void cCorePointInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCorePointInfo::DTI)->memFree(p_addr);
}

inline void* cCorePointReqestInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCorePointReqestInfo::DTI)->memAlloc(sz, align, ::cCorePointReqestInfo::DTI.::MtDTI::getID());
}

inline void cCorePointReqestInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCorePointReqestInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* cpCorePointCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpCorePointCtrl::DTI);
}

inline void cpCorePointCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpCorePointCtrl::DTI)->memFree(p_addr);
}
