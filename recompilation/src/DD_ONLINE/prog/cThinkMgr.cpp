// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "cThinkMgr.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rkThinkData.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cThinkMgrName::cThinkMgrTargetData::MyDTI::newInstance() const {
    return new (16u) ::cThinkMgrName::cThinkMgrTargetData;
}

MtObject* cThinkMgrName::cThinkMgrTargetMgr::MyDTI::newInstance() const {
    return new (16u) cThinkMgrTargetMgr;
}

MtObject* cThinkMgrName::cThinkMgrAct::MyDTI::newInstance() const {
    return new (16u) ::cThinkMgrName::cThinkMgrAct;
}

MtObject* cThinkMgrName::cTargetLink::MyDTI::newInstance() const {
    return new (16u) ::cThinkMgrName::cTargetLink;
}

MtObject* cThinkMgrName::cThinkTblList::MyDTI::newInstance() const {
    return new (16u) ::cThinkMgrName::cThinkTblList;
}

void cThinkMgrName::cThinkTblList::createProperty(MtPropertyList& s) {
}

void cThinkMgrName::cThinkTblList::setThinkTblList(rkThinkData* tblList) {
    mpThinkTblList = nullptr;
    mtblListNum = 0;
    if (mpThinkTblRes != nullptr) {
        mpThinkTblRes->release();
        mpThinkTblRes = nullptr;
    }
    if (tblList != nullptr) {
        tblList->addRef();
        mpThinkTblRes = tblList;
        mtblListNum = tblList->mArrayListNum;
    } else {
        mpThinkTblRes = nullptr;
    }
}

void cThinkMgrName::cTargetLink::createProperty(MtPropertyList& s) {
}

void cThinkMgrName::cThinkMgrTargetData::createProperty(MtPropertyList& s) {
}

void cThinkMgrName::cThinkMgrTargetData::init() {
    mMyPos = ::MtVector3::Zero;
    mTargetPos.x = ::MtVector3::Zero.x;
    mTargetPos.y = ::MtVector3::Zero.y;
    mTargetPos.z = ::MtVector3::Zero.z;
    mYLength = 0.0f;
    mAngle = 0.0f;
    mXyzLength = 0.0f;
    mXzLength = 0.0f;
    mTargetPos.pad_ = 0.0f;
    mTargetAngleY = 0.0f;
    mMotState = 0;
    mPriority = 0.0f;
    mId = 0;
    mStatusBefore = 0;
    mStatus = 0;
    this->mIsTargetDataAll = 0;
    mIsTargetType = 0;
    mTargetId = 0;
    mpTargetChar = nullptr;
    mTargetHandlingTypeThink = 1;
    mTargetHandlingType = 1;
    mLinkID = 0;
    mLinkIdx = 0;
}

void cThinkMgrName::cThinkMgrTargetData::setTargetVectorData(MtObject* pTarget, MtVector3& myPos, MtVector3& targetPos, f32 myAngleYRad, f32 targetYAngleRad) {
    mTargetPos.x = targetPos.x;
    mTargetPos.y = targetPos.y;
    mTargetPos.z = targetPos.z;
    mTargetPos.pad_ = 0.0f;
    mTargetAngleY = targetYAngleRad;
    mpTargetChar = pTarget;
    mMyPos.x = myPos.x;
    mMyPos.y = myPos.y;
    mMyPos.z = myPos.z;
    mMyPos.pad_ = 0.0f;
    f32 t0 = targetPos.x;
    f32 t1 = targetPos.y;
    f32 t2 = myPos.x;
    f32 t3 = myPos.y;
    f32 t4 = targetPos.z;
    f32 t5 = myPos.z;
    mXyzLength = ::__builtin_sqrtf((((t0 - t2) * (t0 - t2)) + ((t1 - t3) * (t1 - t3))) + ((t4 - t5) * (t4 - t5)));
    mXzLength = ::__builtin_sqrtf((0.0f + ((t0 - t2) * (t0 - t2))) + ((t4 - t5) * (t4 - t5)));
    mYLength = t1 - t3;
    f32 target_angle = ::atan2f(t0 - t2, t4 - t5);
    if ((target_angle - myAngleYRad) >= 0.0f) {
        if (((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))) >= 3.1415927f) {
            mAngle = 57.295776f * (-6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))));
        } else {
            mAngle = 57.295776f * ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))));
        }
    } else {
        if ((6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))))) >= 3.1415927f) {
            mAngle = 57.295776f * (-6.2831855f + (6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))))));
        } else {
            mAngle = 57.295776f * (6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))));
        }
    }
    this->mIsTargetDataAll = this->mIsTargetDataAll | 1u;
    mLinkID = 0;
    mLinkIdx = 0;
}

void cThinkMgrName::cThinkMgrTargetData::recalculationTargetVectorData(MtVector3& myPos, f32 myAngleYRad) {
    if ((this->mIsTargetData & 1u) == 0) {
        return;
    }
    uDDOModel* pObjModel = static_cast<uDDOModel*>(mpTargetChar);
    if (pObjModel != nullptr) {
        mTargetPos = pObjModel->getWorldPos();
        MtVector3 frame56(pObjModel->getAngle());
        mTargetAngleY = frame56.y;
        mMyPos.x = myPos.x;
        mMyPos.y = myPos.y;
        mMyPos.z = myPos.z;
        mMyPos.pad_ = 0.0f;
        f32 t1 = myPos.x;
        f32 t2 = myPos.y;
        f32 t3 = myPos.z;
        mXyzLength = ::__builtin_sqrtf((((mTargetPos.x - t1) * (mTargetPos.x - t1)) + ((mTargetPos.y - t2) * (mTargetPos.y - t2))) + ((mTargetPos.z - t3) * (mTargetPos.z - t3)));
        mXzLength = ::__builtin_sqrtf((0.0f + ((mTargetPos.x - t1) * (mTargetPos.x - t1))) + ((mTargetPos.z - t3) * (mTargetPos.z - t3)));
        mYLength = mTargetPos.y - t2;
        f32 target_angle = ::atan2f(mTargetPos.x - t1, mTargetPos.z - t3);
        if ((target_angle - myAngleYRad) >= 0.0f) {
            if (((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))) >= 3.1415927f) {
                mAngle = 57.295776f * (-6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))));
            } else {
                mAngle = 57.295776f * ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))));
            }
        } else {
            if ((6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))))) >= 3.1415927f) {
                mAngle = 57.295776f * (-6.2831855f + (6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))))));
            } else {
                mAngle = 57.295776f * (6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))));
            }
        }
    } else {
        mMyPos.x = myPos.x;
        mMyPos.y = myPos.y;
        mMyPos.z = myPos.z;
        mMyPos.pad_ = 0.0f;
        f32 t1 = myPos.x;
        f32 t2 = myPos.y;
        f32 t3 = myPos.z;
        mXyzLength = ::__builtin_sqrtf((((mTargetPos.x - t1) * (mTargetPos.x - t1)) + ((mTargetPos.y - t2) * (mTargetPos.y - t2))) + ((mTargetPos.z - t3) * (mTargetPos.z - t3)));
        mXzLength = ::__builtin_sqrtf((0.0f + ((mTargetPos.x - t1) * (mTargetPos.x - t1))) + ((mTargetPos.z - t3) * (mTargetPos.z - t3)));
        mYLength = mTargetPos.y - t2;
        f32 target_angle = ::atan2f(mTargetPos.x - t1, mTargetPos.z - t3);
        if ((target_angle - myAngleYRad) >= 0.0f) {
            if (((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))) >= 3.1415927f) {
                mAngle = 57.295776f * (-6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))));
            } else {
                mAngle = 57.295776f * ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))));
            }
        } else {
            if ((6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))))) >= 3.1415927f) {
                mAngle = 57.295776f * (-6.2831855f + (6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f))))));
            } else {
                mAngle = 57.295776f * (6.2831855f + ((target_angle - myAngleYRad) - (6.2831855f * static_cast<float>(static_cast<int>((target_angle - myAngleYRad) / 6.2831855f)))));
            }
        }
    }
}

__attribute__((weak)) void cThinkMgrName::cThinkMgrTargetData::updatePtr() {
    if (mpTargetChar == nullptr) {
        return;
    }
    if (static_cast<cUnit*>(mpTargetChar)->isEnable()) {
        return;
    }
    mpTargetChar = nullptr;
    this->mIsTargetDataAll = this->mIsTargetDataAll & 0xFFFFFFFEu;
}

void cThinkMgrName::cThinkMgrTargetMgr::createProperty(MtPropertyList& s) {
}

void cThinkMgrName::cThinkMgrTargetMgr::setTargetHandlingDataIdx(u32 typeIdxBit, u8 idx) {
    if (typeIdxBit & (1 << 0)) {
        return;
    }
    if (typeIdxBit & (1 << 1)) {
        for (u32 i = 0; i < 16; i++) {
            mTargetHandlingDataIdx[i] = idx;
        }
        return;
    }
    if (typeIdxBit & (1 << 2)) {
        mTargetHandlingDataIdx[2] = idx;
    }
    if (typeIdxBit & (1 << 4)) {
        mTargetHandlingDataIdx[4] = idx;
    }
    if (typeIdxBit & (1 << 5)) {
        mTargetHandlingDataIdx[5] = idx;
    }
    if (typeIdxBit & (1 << 6)) {
        mTargetHandlingDataIdx[6] = idx;
    }
    if (typeIdxBit & (1 << 7)) {
        mTargetHandlingDataIdx[7] = idx;
    }
    if (typeIdxBit & (1 << 8)) {
        mTargetHandlingDataIdx[8] = idx;
    }
    if (typeIdxBit & (1 << 9)) {
        mTargetHandlingDataIdx[9] = idx;
    }
    if (typeIdxBit & (1 << 10)) {
        mTargetHandlingDataIdx[10] = idx;
    }
    if (typeIdxBit & (1 << 11)) {
        mTargetHandlingDataIdx[11] = idx;
    }
    if (typeIdxBit & (1 << 12)) {
        mTargetHandlingDataIdx[12] = idx;
    }
    if (typeIdxBit & (1 << 13)) {
        mTargetHandlingDataIdx[13] = idx;
    }
    if (typeIdxBit & (1 << 14)) {
        mTargetHandlingDataIdx[14] = idx;
    }
    if (typeIdxBit & (1 << 15)) {
        mTargetHandlingDataIdx[15] = idx;
    }
}

void cThinkMgrName::cThinkMgrTargetMgr::initAllTargetData() {
    for (u32 i = 0; i < 23; i++) {
        mTargetData[i].init();
        mPriorityOrder[i] = i;
        mNearOrder[i] = i;
    }
    clrSelectNewTargetIdx();
    clrTargetOrderList();
    initTargetDataRealPosIdx();
    mTargetLink.init();
    clrLinkID();
}

void cThinkMgrName::cThinkMgrTargetMgr::calcTargetData() {
    for (u32 i = 0; i < 8; i++) {
        mNearOrder[i] = i;
        mPriorityOrder[i] = i;
    }
    for (u32 i = 0; i < 7; i++) {
        for (u32 j = 7; j > i; j--) {
            if ((mTargetData[mPriorityOrder[j - 1]].mPriority < mTargetData[mPriorityOrder[j]].mPriority || !mTargetData[mPriorityOrder[j - 1]].isTargetData() || mTargetData[mPriorityOrder[j - 1]].mIsPriority) && mTargetData[mPriorityOrder[j]].isTargetData() && mTargetData[mPriorityOrder[j]].mIsPriority) {
                s8 tempIdx = mPriorityOrder[j - 1];
                mPriorityOrder[j - 1] = mPriorityOrder[j];
                mPriorityOrder[j] = tempIdx;
            }
        }
    }
    for (u32 i = 0; i < 7; i++) {
        for (u32 j = 7; j > i; j--) {
            if ((mTargetData[mNearOrder[j - 1]].mXyzLength > mTargetData[mNearOrder[j]].mXyzLength || !mTargetData[mNearOrder[j - 1]].isTargetData()) && mTargetData[mNearOrder[j]].isTargetData()) {
                s8 tempIdx = mNearOrder[j - 1];
                mNearOrder[j - 1] = mNearOrder[j];
                mNearOrder[j] = tempIdx;
            }
        }
    }
}

void cThinkMgrName::cThinkMgrAct::createProperty(MtPropertyList& s) {
}

MtObject* cThinkMgrName::cThinkMgr::MyDTI::newInstance() const {
    return new (16u) cThinkMgr;
}

cThinkMgrName::cThinkMgr::cThinkMgr() {
    Init();
}

void cThinkMgrName::cThinkMgr::Init() {
    mpThinkTbl = mpThinkTblReset = mpThinkTblMain = nullptr;
    mbStartTableMode = 1;
    mbTargetModeEnable = true;
    mTargetMgr.initAllTargetData();
    mTargetMgr.initTargetHandlingData(23u);
    mfLeng = 0.0f;
    mfDegAng = 0.0f;
    mfHeight = 0.0f;
    InitTimer();
    InitPassCount();
    mbComboFlg = false;
    mbOwFlg = false;
    clrWaitFlg();
    for (s32 ii = 0; ii < 32; ii++) {
        mbCheck[ii] = false;
    }
    mfUserParam[0] = 0.0f;
    mfUserParam[1] = 0.0f;
    mfUserParam[2] = 0.0f;
    mfUserParam[3] = 0.0f;
    mfUserParam[4] = 0.0f;
    mfSystemParam[0] = 0.0f;
    mfSystemParam[1] = 0.0f;
    mfSystemParam[2] = 0.0f;
    mbRetEndEnable = false;
    mbRevTopEnable = false;
    mbRevRetEnable = false;
    InitRetSet();
    InitRev();
    mpTempThinkTbl = nullptr;
    mbNextFlg = false;
    mbUseNext = false;
    mbActTrueFlg = false;
    mbActEndFlg = true;
    mpOldSelectThinkTbl = nullptr;
    mpOldTopSelectThinkTbl = nullptr;
    mpTopSelectThinkTbl = nullptr;
    mOldSelectIdxNo = 0;
    mOldSelectTraceIdxNo = 0;
    mpTempOldSelectThinkTbl = nullptr;
    mpTempOldTopSelectThinkTbl = nullptr;
    mTempOldSelectIdxNo = 0;
    mTempOldSelectTraceIdxNo = 0;
    mbTempNextFlg = false;
    setMtObj(nullptr);
    mActPassNo = -1;
    mbActPassNoFlg = false;
    mIsChangeStatus = 0;
    mIsChangLength = 0;
    mIsChangDegAng = 0;
    mIsChangHeight = 0;
    mIsChangLv = 0;
    mIsMotStatus = 0;
    mbOlgFlag = false;
    clrBit();
    mTblBitOnceCtrl = 0;
    m_pUserChkFunc = nullptr;
    m_pUserFunc = nullptr;
    m_pSetFunc = nullptr;
    m_pTargetType = nullptr;
    m_pTargetFunc = nullptr;
    mFreeWork.work_a = 0;
    mFreeWork.work_b = 0;
    mFreeWork.work_c = 0;
    mFreeWork.work_d = 0;
    mTraceIdx = 0;
    m_pUserFuncRet = nullptr;
    initTableScale();
}

u32 cThinkMgrName::cThinkMgr::getBit() {
    return mTblBitCtrl;
}

void cThinkMgrName::cThinkMgr::NextThinkTimer(f32 rate) {
    for (s32 ii = 0; ii < 32; ii++) {
        if (mkTimer[ii].no != -1 || mkTimer[ii].group != -1) {
            if (mkTimer[ii].mEnable) {
                if (!mkTimer[ii].mIsCountUp) {
                    mkTimer[ii].timer -= rate;
                } else {
                    if (rate > 3.40282347e+38f) {
                        rate = 3000000.0f;
                    }
                    if (mkTimer[ii].timer < 3000000.0f) {
                        mkTimer[ii].timer += rate;
                    }
                }
            }
            if (mkTimer[ii].timer < 0.0f) {
                mkTimer[ii].no = -1;
                mkTimer[ii].group = -1;
                mkTimer[ii].timer = -1.0f;
                mkTimer[ii].mEnable = true;
                mkTimer[ii].mIsCountUp = false;
                mkTimer[ii].mIsCountDown = false;
                mkTimer[ii].mIsProgramReset = false;
            }
        } else {
            mkTimer[ii].timer = -1.0f;
        }
    }
    if (mfWaitTime > 0.0f) {
        mfWaitTime -= rate;
    } else {
        mfWaitTime = 0.0f;
    }
}

s32 cThinkMgrName::cThinkMgr::SetThinkTimer(s32 num, f32 timer, s32 group, bool enable, bool progReset, bool countUp, bool countDown, bool overwrite) {
    if ((num == -1 && group == -1) || group == 0) {
        return -1;
    }
    bool idxenable = false;
    bool freespace = true;
    u32 akiidx = 0;
    for (u32 ii = 0; ii < 32; ii++) {
        if (mkTimer[ii].no == -1 && mkTimer[ii].group == -1) {
            idxenable = true;
            akiidx = ii;
        } else if (mkTimer[ii].group == group && group != -1) {
            idxenable = true;
            freespace = false;
            akiidx = ii;
            break;
        } else if (mkTimer[ii].no == num && group == -1) {
            idxenable = true;
            freespace = false;
            akiidx = ii;
            break;
        }
    }
    if (idxenable && akiidx < 32) {
        if (!overwrite && freespace == false) {
            mkTimer[akiidx].mIsCountUp = countUp;
            mkTimer[akiidx].mIsCountDown = countDown;
            mkTimer[akiidx].mIsProgramReset = progReset;
        } else {
            mkTimer[akiidx].no = num;
            mkTimer[akiidx].timer = timer;
            mkTimer[akiidx].group = group;
            mkTimer[akiidx].mEnable = enable;
            mkTimer[akiidx].mIsCountUp = countUp;
            mkTimer[akiidx].mIsCountDown = countDown;
            mkTimer[akiidx].mIsProgramReset = progReset;
        }
        return akiidx;
    }
    return -1;
}

bool cThinkMgrName::cThinkMgr::setThinkTbl(s32 thinktblIdx, bool chk) {
    kTHINKDATA* thinktbl = mcThinkTblList.getThinkTbl(thinktblIdx);
    if (thinktbl == nullptr) {
        return false;
    }
    if (mpThinkTbl == reinterpret_cast<u8*>(thinktbl)) {
        return false;
    }
    mpThinkTbl = reinterpret_cast<u8*>(thinktbl);
    if (chk) {
        mpTopSelectThinkTbl = reinterpret_cast<u8*>(thinktbl);
    }
    return true;
}

bool cThinkMgrName::cThinkMgr::setResetThinkTbl(s32 thinktblIdx) {
    kTHINKDATA* thinktbl = mcThinkTblList.getThinkTbl(thinktblIdx);
    if (thinktbl == nullptr) {
        return false;
    }
    mpThinkTblReset = reinterpret_cast<u8*>(thinktbl);
    return true;
}

bool cThinkMgrName::cThinkMgr::startMainThinkTbl() {
    flgClr();
    clrWaitFlg();
    InitTimerProgramReset();
    if (mpThinkTblMain == nullptr) {
        return false;
    }
    setResetThinkTbl(mpThinkTblMain);
    return ResetThinkTbl(true);
}

bool cThinkMgrName::cThinkMgr::setMainThinkTbl(s32 thinktblIdx) {
    kTHINKDATA* thinktbl = mcThinkTblList.getThinkTbl(thinktblIdx);
    if (thinktbl == nullptr) {
        return false;
    }
    mpThinkTblMain = reinterpret_cast<u8*>(thinktbl);
    return true;
}

cThinkMgrName::kTHINKRETSET cThinkMgrName::cThinkMgr::rndIdxCnt(u8* pThinkTbl, u32 address, u32 idx, bool rndstart) {
    kTHINKRETSET ret_data;
    ret_data.pThinkTblRet = reinterpret_cast<kTHINKDATA*>(pThinkTbl);
    ret_data.uRetTbl.offset_address = address;
    ret_data.uRetTbl.idx = idx;
    kTHINKDATA* pTbl = reinterpret_cast<kTHINKDATA*>(pThinkTbl + address);
    ret_data.uRetTbl.offset_address += getNexOffsetAdd(pTbl->tbltype);
    ret_data.uRetTbl.idx++;
    if ((mbRndStart || rndstart) && (pTbl->flg & 0x40000000) == 0) {
        while (true) {
            pTbl = reinterpret_cast<kTHINKDATA*>(pThinkTbl + ret_data.uRetTbl.offset_address);
            if (pTbl->tbltype == 0) {
                if (mbNextFlg && (pTbl->flg & 0x80000000)) {
                    break;
                }
                if (pTbl->flg & 0x1) {
                    break;
                }
                if (pTbl->flg & 0x40000000) {
                    mbRndStart = false;
                    ret_data.uRetTbl.offset_address += sizeof(kTHINKDATA);
                    ret_data.uRetTbl.idx++;
                    break;
                }
            }
            ret_data.uRetTbl.offset_address += getNexOffsetAdd(pTbl->tbltype);
            ret_data.uRetTbl.idx++;
        }
    } else {
        mbRndStart = false;
    }
    return ret_data;
}

void cThinkMgrName::cThinkMgr::checkStartTbl() {
    if (isStartTbl()) {
        if (!mbComboFlg) {
            if (mpThinkTblReset != nullptr) {
                mpThinkTbl = mpThinkTblReset;
                mpTopSelectThinkTbl = mpThinkTbl;
            }
        }
    }
}

bool cThinkMgrName::cThinkMgr::setTargetData(MtObject* pTgt, u32 idx, u32 id, const MtVector3& myPos, const MtVector3& targetPos, f32 targetAngleY, f32 xyzlen, f32 xzlen, f32 degang, f32 height, bool isPri, u32 targetHandlingType, f32 pri, u64 status, u64 statusBefore, u32 motState, bool enable) {
    if (!mTargetMgr.setTargetData(pTgt, idx, id, myPos, targetPos, targetAngleY, xyzlen, xzlen, degang, height, isPri, targetHandlingType, pri, status, statusBefore, motState, enable)) {
        return false;
    }
    if (m_pTargetType != nullptr) {
        m_pTargetType(this, pTgt, idx);
    }
    return true;
}

bool cThinkMgrName::cThinkMgr::setTargetData(u32 idx, cThinkMgrName::cThinkMgrTargetData* pTargetData) {
    if (idx >= 23) {
        return false;
    }
    *mTargetMgr.getpTargetData(idx) = *pTargetData;
    if (m_pTargetType != nullptr) {
        m_pTargetType(this, pTargetData->mpTargetChar, idx);
    }
    return true;
}

bool cThinkMgrName::cThinkMgr::setOrder(u32 targetDataIdx, bool setSelectNewTargetEnable) {
    if (targetDataIdx >= 23)
        return false;
    
    u8* t1 = reinterpret_cast<u8*>(&mTargetMgr);
    cThinkMgrTargetData& t2 = reinterpret_cast<cThinkMgrTargetData*>(t1 + 0x10)[targetDataIdx];
    if (!t2.mIsTargetData)
        return false;
    
    if (setSelectNewTargetEnable)
        *reinterpret_cast<u32*>(t1 + 0xdd0) = targetDataIdx;
    u32& t3 = *reinterpret_cast<u32*>(t1 + 0xdd4);
    reinterpret_cast<u32*>(t1 + 0xd74)[t3] = targetDataIdx;
    u32 t4 = t3 + 1;
    if (t4 > 22)
        t3 = 0;
    else
        t3 = t4;
    
    t2.mLinkID = mTargetMgr.mLinkID;
    u32 t5 = mTargetMgr.mLinkIDIdx;
    t2.mLinkIdx = t5;
    mTargetMgr.mLinkIDIdx = t5 + 1;
    return true;
}

__attribute__((weak)) s32 cThinkMgrName::cThinkMgr::GetActionNo(f32 Lv, bool bnextback) {
    DDON_STUB("cThinkMgrName::cThinkMgr::GetActionNo")
    return {};
}

void cThinkMgrName::cThinkMgrTargetMgr::recalculationTargetData(MtVector3& myPos, f32 myAngleYRad) {
    mTargetData[9].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[10].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[11].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[12].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[13].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[14].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[15].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[16].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[17].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[18].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[19].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[20].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[21].recalculationTargetVectorData(myPos, myAngleYRad);
    mTargetData[22].recalculationTargetVectorData(myPos, myAngleYRad);
}

__attribute__((weak)) s32 cThinkMgrName::cThinkMgr::thinkCheck(const kTHINKDATA& tbl) {
    DDON_STUB("cThinkMgrName::cThinkMgr::thinkCheck")
    return {};
}

s32 cThinkMgrName::cThinkMgr::usrFlgCheck(u64 flg) {
    if (flg == 0) {
        return 1;
    }
    if ((flg & 0x1ull) != 0) {
        if (!mbCheck[0]) {
            return -1;
        }
    }
    if ((flg & 0x100000000ull) != 0) {
        if (mbCheck[0]) {
            return -1;
        }
    }
    if ((flg & 0x2ull) != 0) {
        if (!mbCheck[1]) {
            return -1;
        }
    }
    if ((flg & 0x200000000ull) != 0) {
        if (mbCheck[1]) {
            return -1;
        }
    }
    if ((flg & 0x4ull) != 0) {
        if (!mbCheck[2]) {
            return -1;
        }
    }
    if ((flg & 0x400000000ull) != 0) {
        if (mbCheck[2]) {
            return -1;
        }
    }
    if ((flg & 0x8ull) != 0) {
        if (!mbCheck[3]) {
            return -1;
        }
    }
    if ((flg & 0x800000000ull) != 0) {
        if (mbCheck[3]) {
            return -1;
        }
    }
    if ((flg & 0x10ull) != 0) {
        if (!mbCheck[4]) {
            return -1;
        }
    }
    if ((flg & 0x1000000000ull) != 0) {
        if (mbCheck[4]) {
            return -1;
        }
    }
    if ((flg & 0x20ull) != 0) {
        if (!mbCheck[5]) {
            return -1;
        }
    }
    if ((flg & 0x2000000000ull) != 0) {
        if (mbCheck[5]) {
            return -1;
        }
    }
    if ((flg & 0x40ull) != 0) {
        if (!mbCheck[6]) {
            return -1;
        }
    }
    if ((flg & 0x4000000000ull) != 0) {
        if (mbCheck[6]) {
            return -1;
        }
    }
    if ((flg & 0x80ull) != 0) {
        if (!mbCheck[7]) {
            return -1;
        }
    }
    if ((flg & 0x8000000000ull) != 0) {
        if (mbCheck[7]) {
            return -1;
        }
    }
    if ((flg & 0x100ull) != 0) {
        if (!mbCheck[8]) {
            return -1;
        }
    }
    if ((flg & 0x10000000000ull) != 0) {
        if (mbCheck[8]) {
            return -1;
        }
    }
    if ((flg & 0x200ull) != 0) {
        if (!mbCheck[9]) {
            return -1;
        }
    }
    if ((flg & 0x20000000000ull) != 0) {
        if (mbCheck[9]) {
            return -1;
        }
    }
    if ((flg & 0x400ull) != 0) {
        if (!mbCheck[10]) {
            return -1;
        }
    }
    if ((flg & 0x40000000000ull) != 0) {
        if (mbCheck[10]) {
            return -1;
        }
    }
    if ((flg & 0x800ull) != 0) {
        if (!mbCheck[11]) {
            return -1;
        }
    }
    if ((flg & 0x80000000000ull) != 0) {
        if (mbCheck[11]) {
            return -1;
        }
    }
    if ((flg & 0x1000ull) != 0) {
        if (!mbCheck[12]) {
            return -1;
        }
    }
    if ((flg & 0x100000000000ull) != 0) {
        if (mbCheck[12]) {
            return -1;
        }
    }
    if ((flg & 0x2000ull) != 0) {
        if (!mbCheck[13]) {
            return -1;
        }
    }
    if ((flg & 0x200000000000ull) != 0) {
        if (mbCheck[13]) {
            return -1;
        }
    }
    if ((flg & 0x4000ull) != 0) {
        if (!mbCheck[14]) {
            return -1;
        }
    }
    if ((flg & 0x400000000000ull) != 0) {
        if (mbCheck[14]) {
            return -1;
        }
    }
    if ((flg & 0x8000ull) != 0) {
        if (!mbCheck[15]) {
            return -1;
        }
    }
    if ((flg & 0x800000000000ull) != 0) {
        if (mbCheck[15]) {
            return -1;
        }
    }
    if ((flg & 0x10000ull) != 0) {
        if (!mbCheck[16]) {
            return -1;
        }
    }
    if ((flg & 0x1000000000000ull) != 0) {
        if (mbCheck[16]) {
            return -1;
        }
    }
    if ((flg & 0x20000ull) != 0) {
        if (!mbCheck[17]) {
            return -1;
        }
    }
    if ((flg & 0x2000000000000ull) != 0) {
        if (mbCheck[17]) {
            return -1;
        }
    }
    if ((flg & 0x40000ull) != 0) {
        if (!mbCheck[18]) {
            return -1;
        }
    }
    if ((flg & 0x4000000000000ull) != 0) {
        if (mbCheck[18]) {
            return -1;
        }
    }
    if ((flg & 0x80000ull) != 0) {
        if (!mbCheck[19]) {
            return -1;
        }
    }
    if ((flg & 0x8000000000000ull) != 0) {
        if (mbCheck[19]) {
            return -1;
        }
    }
    if ((flg & 0x100000ull) != 0) {
        if (!mbCheck[20]) {
            return -1;
        }
    }
    if ((flg & 0x10000000000000ull) != 0) {
        if (mbCheck[20]) {
            return -1;
        }
    }
    if ((flg & 0x200000ull) != 0) {
        if (!mbCheck[21]) {
            return -1;
        }
    }
    if ((flg & 0x20000000000000ull) != 0) {
        if (mbCheck[21]) {
            return -1;
        }
    }
    if ((flg & 0x400000ull) != 0) {
        if (!mbCheck[22]) {
            return -1;
        }
    }
    if ((flg & 0x40000000000000ull) != 0) {
        if (mbCheck[22]) {
            return -1;
        }
    }
    if ((flg & 0x800000ull) != 0) {
        if (!mbCheck[23]) {
            return -1;
        }
    }
    if ((flg & 0x80000000000000ull) != 0) {
        if (mbCheck[23]) {
            return -1;
        }
    }
    if ((flg & 0x1000000ull) != 0) {
        if (!mbCheck[24]) {
            return -1;
        }
    }
    if ((flg & 0x100000000000000ull) != 0) {
        if (mbCheck[24]) {
            return -1;
        }
    }
    if ((flg & 0x2000000ull) != 0) {
        if (!mbCheck[25]) {
            return -1;
        }
    }
    if ((flg & 0x200000000000000ull) != 0) {
        if (mbCheck[25]) {
            return -1;
        }
    }
    if ((flg & 0x4000000ull) != 0) {
        if (!mbCheck[26]) {
            return -1;
        }
    }
    if ((flg & 0x400000000000000ull) != 0) {
        if (mbCheck[26]) {
            return -1;
        }
    }
    if ((flg & 0x8000000ull) != 0) {
        if (!mbCheck[27]) {
            return -1;
        }
    }
    if ((flg & 0x800000000000000ull) != 0) {
        if (mbCheck[27]) {
            return -1;
        }
    }
    if ((flg & 0x10000000ull) != 0) {
        if (!mbCheck[28]) {
            return -1;
        }
    }
    if ((flg & 0x1000000000000000ull) != 0) {
        if (mbCheck[28]) {
            return -1;
        }
    }
    if ((flg & 0x20000000ull) != 0) {
        if (!mbCheck[29]) {
            return -1;
        }
    }
    if ((flg & 0x2000000000000000ull) != 0) {
        if (mbCheck[29]) {
            return -1;
        }
    }
    if ((flg & 0x40000000ull) != 0) {
        if (!mbCheck[30]) {
            return -1;
        }
    }
    if ((flg & 0x4000000000000000ull) != 0) {
        if (mbCheck[30]) {
            return -1;
        }
    }
    if ((flg & 0x80000000ull) != 0) {
        if (!mbCheck[31]) {
            return -1;
        }
    }
    if ((flg & 0x8000000000000000ull) != 0) {
        if (mbCheck[31]) {
            return -1;
        }
    }
    return 0;
}

bool cThinkMgrName::cThinkMgr::usrThinkCheck(const kTHINKDATA& tbl) {
    return true;
}

__attribute__((weak)) bool cThinkMgrName::cThinkMgr::thinkScriptFlgCheck_Sub(const kTHINKDATA& tbl, u64 flg, u32 functype, u32 value) {
    DDON_STUB("cThinkMgrName::cThinkMgr::thinkScriptFlgCheck_Sub")
    return {};
}

__attribute__((weak)) bool cThinkMgrName::cThinkMgr::thinkScriptSet(const kTHINKDATA& tbl, u64 flg, u32 functype, u32 value, bool& loopscript, bool bOnceBit) {
    DDON_STUB("cThinkMgrName::cThinkMgr::thinkScriptSet")
    return {};
}

void cThinkMgrName::cThinkMgr::firsttimeOrderCount(bool& loopscript) {
    if (loopscript)
        return;
    loopscript = true;
    
    u8* t1 = reinterpret_cast<u8*>(&mTargetMgr);
    *reinterpret_cast<u32*>(t1 + 0xdd4) = 0;
    u32* t2 = reinterpret_cast<u32*>(t1 + 0xd74);
    for (u32 t3 = 0; t3 < 23; ++t3)
        t2[t3] = 23;
}

const MtDTI& cThinkMgrName::cThinkTblList::getDTI() const {
    return cThinkMgrName::cThinkTblList::DTI;
}

const MtDTI& cThinkMgrName::cThinkMgrTargetData::getDTI() const {
    return cThinkMgrName::cThinkMgrTargetData::DTI;
}

const MtDTI& cThinkMgrName::cTargetLink::getDTI() const {
    return cThinkMgrName::cTargetLink::DTI;
}

const MtDTI& cThinkMgrName::cThinkMgrTargetMgr::getDTI() const {
    return cThinkMgrName::cThinkMgrTargetMgr::DTI;
}

const MtDTI& cThinkMgrName::cThinkMgrAct::getDTI() const {
    return cThinkMgrName::cThinkMgrAct::DTI;
}

const MtDTI& cThinkMgrName::cThinkMgr::getDTI() const {
    return cThinkMgrName::cThinkMgr::DTI;
}

void cThinkMgrName::cThinkMgrTargetMgr::updatePtr() {
    mTargetData[0].updatePtr();
    mTargetData[1].updatePtr();
    mTargetData[2].updatePtr();
    mTargetData[3].updatePtr();
    mTargetData[4].updatePtr();
    mTargetData[5].updatePtr();
    mTargetData[6].updatePtr();
    mTargetData[7].updatePtr();
    mTargetData[8].updatePtr();
    mTargetData[9].updatePtr();
    mTargetData[10].updatePtr();
    mTargetData[11].updatePtr();
    mTargetData[12].updatePtr();
    mTargetData[13].updatePtr();
    mTargetData[14].updatePtr();
    mTargetData[15].updatePtr();
    mTargetData[16].updatePtr();
    mTargetData[17].updatePtr();
    mTargetData[18].updatePtr();
    mTargetData[19].updatePtr();
    mTargetData[20].updatePtr();
    mTargetData[21].updatePtr();
    mTargetData[22].updatePtr();
}

inline cThinkMgrName::cThinkMgrTargetData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cThinkMgrName::cThinkMgrTargetData::MyDTI cThinkMgrName::cThinkMgrTargetData::DTI("cThinkMgrTargetData", &::MtObject::DTI, 144ul, 0u, 0u);

inline cThinkMgrName::cThinkMgrTargetMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cThinkMgrName::cThinkMgrTargetMgr::MyDTI cThinkMgrName::cThinkMgrTargetMgr::DTI("cThinkMgrTargetMgr", &::MtObject::DTI, 3584ul, 0u, 0u);

inline cThinkMgrName::cThinkMgrAct::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cThinkMgrName::cThinkMgrAct::MyDTI cThinkMgrName::cThinkMgrAct::DTI("cThinkMgrAct", &::MtObject::DTI, 176ul, 0u, 0u);

inline cThinkMgrName::cTargetLink::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cThinkMgrName::cTargetLink::MyDTI cThinkMgrName::cTargetLink::DTI("cTargetLink", &::MtObject::DTI, 32ul, 0u, 0u);

inline cThinkMgrName::cThinkTblList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cThinkMgrName::cThinkTblList::MyDTI cThinkMgrName::cThinkTblList::DTI("cThinkTblList", &::MtObject::DTI, 32ul, 0u, 0u);

inline cThinkMgrName::cThinkMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cThinkMgrName::cThinkMgr::MyDTI cThinkMgrName::cThinkMgr::DTI("cThinkMgr", &::MtObject::DTI, 4880ul, 0u, 0u);

