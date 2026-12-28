// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <kernel.h>
#include <np/np_error.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetRanking.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtNetBuffer.h"
#include "MtNetContext.h"
#include "MtNetCore.h"
#include "MtNetDevice.h"
#include "MtNetMediator.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#include "MtObject.h"
#include "MtProfiler.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#include "../generated/shared/_rtc.h"
#include "../generated/shared/np_npid.h"
#include "../generated/shared/np_ranking.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int sceNpScoreAbortRequest(int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int sceNpScoreCreateRequest(int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int sceNpScoreDeleteRequest(int32_t);
using SceNpScoreBoardId = unsigned int;
using _Sizet = long unsigned int;
using __int32_t = int;
using int32_t = __int32_t;
using size_t = _Sizet;
extern "C" int sceNpScoreGetGameDataAsync(int32_t, SceNpScoreBoardId, const SceNpId*, size_t*, size_t, void*, void*);
using SceNpScoreBoardId = unsigned int;
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceNpScoreRankNumber = uint32_t;
using _Sizet = long unsigned int;
using __int32_t = int;
using int32_t = __int32_t;
using size_t = _Sizet;
extern "C" int sceNpScoreGetRankingByNpIdAsync(int32_t, SceNpScoreBoardId, const SceNpId*, size_t, SceNpScorePlayerRankData*, size_t, SceNpScoreComment*, size_t, SceNpScoreGameInfo*, size_t, size_t, SceRtcTick*, SceNpScoreRankNumber*, void*);
using SceNpScoreBoardId = unsigned int;
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceNpScoreRankNumber = uint32_t;
using _Sizet = long unsigned int;
using __int32_t = int;
using int32_t = __int32_t;
using size_t = _Sizet;
extern "C" int sceNpScoreGetRankingByRangeAsync(int32_t, SceNpScoreBoardId, SceNpScoreRankNumber, SceNpScoreRankData*, size_t, SceNpScoreComment*, size_t, SceNpScoreGameInfo*, size_t, size_t, SceRtcTick*, SceNpScoreRankNumber*, void*);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int sceNpScorePollAsync(int32_t, int32_t*);

MtObject* MtNetRanking::Score::MyDTI::newInstance() const {
    return new (16u) Score;
}

MtNetRanking::Score::~Score() {
}

void MtNetRanking::Score::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "UniqueId", static_cast<MtObject*>(&mUniqueId), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rank", &mRank, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Score", &mValue, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "OptionNum", &mOptionNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[0].mKind", &mOption[0].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[0].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 224))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[1].mKind", &mOption[1].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[1].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 240))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[2].mKind", &mOption[2].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[2].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 256))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[3].mKind", &mOption[3].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[3].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 272))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[4].mKind", &mOption[4].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[4].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 288))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[5].mKind", &mOption[5].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[5].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 304))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[6].mKind", &mOption[6].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[6].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 320))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[7].mKind", &mOption[7].mKind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOption[7].mInt64", reinterpret_cast<s64*>(&(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 336))), 0u, 0u);
}

MtNetRanking::ScoreList::~ScoreList() {
}

void MtNetRanking::ScoreList::createProperty(MtPropertyList& s) {
}

MtUI* MtNetRanking::ScoreList::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* MtNetRanking::MyDTI::newInstance() const {
    return new (16u) MtNetRanking;
}

void* MtNetRanking::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtNetRanking::DTI)->memAlloc(sz, align, MtNetRanking::DTI.mID);
}

MtNetRanking::MtNetRanking(MtNetContext* context) {
    mpContext = context;
    if (mpContext != nullptr) {
        mpContext->addDependency(this);
    }
    mRequestController.addListener(this);
    mpListener = nullptr;
    mPhaseAutoFinalize = 0;
    mIsDestructor = false;
    MtNetServiceError::getInstance()->addTarget(this);
    mScoreList.clear();
    MtNetMediator* mediator = MtNetMediator::getInstance();
    mScoreContextId = mediator->getNpScoreContextId(mediator->getSceUserId(mpContext->getUserIndex()));
    mScoreList.clear();
    memset(mRegisterRequestTbl, 0, sizeof(mRegisterRequestTbl));
}

MtNetRanking::~MtNetRanking() {
    mIsDestructor = true;
    if (mRequestController.isExist()) {
        setFatal(MtNetError::METHOD_RANKING_MOVE | MtNetError::CAUSE_COMMON_EARLY_DESTRUCT, 0, MtNetError::GENERAL);
        while (mRequestController.isExist()) {
            MtNetCore::getInstance()->move();
            move();
            sceKernelUsleep(17000);
        }
    }
    MtNetServiceError::getInstance()->removeTarget(this);
    lock();
    if (mpListener != nullptr) {
        mpListener->onNtcDestruct();
    }
    unlock();
    if (mpContext != nullptr) {
        mpContext->removeDependency(this);
    }
}

void MtNetRanking::move() {
    MtNetError err;
    {
        MtNetError err;
        if (mpContext != nullptr) {
            if (mpContext->isFatal() && !isFatal()) {
                mpContext->getFatal(&err);
                setFatal(&err);
            }
        } else if (!isFatal()) {
            setFatal(MtNetError::METHOD_RANKING_MOVE | MtNetError::CAUSE_COMMON_NO_DEPENDENT_OBJECT, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        }
    
        if (isFatal() && mPhaseAutoFinalize == PHASE_AUTO_FINALIZE_NONE) {
            mPhaseAutoFinalize = PHASE_AUTO_FINALIZE_DROP;
        }
        if (mPhaseAutoFinalize == PHASE_AUTO_FINALIZE_DROP) {
            getFatal(&err);
            MtNetServiceError::getInstance()->add(MtNetServiceError::LEVEL_SERVICE, &err, this);
            MtNetServiceError::getInstance()->removeTarget(this);
            lock();
            if (mpListener != nullptr) {
                mpListener->onNtcDrop(&err);
            }
            unlock();
            mPhaseAutoFinalize = PHASE_AUTO_FINALIZE_WAIT;
        }
    }
    
    mRequestController.move();
    
    if (mpContext->isFatal() && !isFatal()) {
        mpContext->getFatal(&err);
        setFatal(&err);
    }
    
    if (mPhaseAutoFinalize == PHASE_AUTO_FINALIZE_WAIT) {
        if (!mRequestController.isExist()) {
            lock();
            if (mpListener != nullptr) {
                mpListener->onNtcFinalize();
            }
            unlock();
            mPhaseAutoFinalize = PHASE_AUTO_FINALIZE_END;
        }
    }
}

void MtNetRanking::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mScoreList", static_cast<MtObject*>(&mScoreList), 4u, 0u);
    this->MtNetObject::createProperty(s);
}

void MtNetRanking::addListener(MtNetRanking::Listener* listener) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mpListener = listener;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mpListener = listener;
    }
}

void MtNetRanking::removeListener(MtNetRanking::Listener* listener) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mpListener = nullptr;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mpListener = nullptr;
    }
}

void MtNetRanking::reqUpdate(u32* req_seq, MtNetRanking::Updater* updater_list, s32 updater_num) {
    mRequestController.add(req_seq, REQUEST_ID_UPDATE, MtNetRequestController::TMPL_ATTR_NORMAL, 2, updater_list, updater_num);
}

void MtNetRanking::reqGetScoreListByRange(u32* req_seq, s32 board_id, s32 offset, s32 max_num) {
    mRequestController.add(req_seq, REQUEST_ID_GET_SCORE_LIST_BY_RANGE, MtNetRequestController::TMPL_ATTR_NORMAL, 3, board_id, offset, max_num);
}

void MtNetRanking::reqGetScoreListByUniqueId(u32* req_seq, s32 board_id, MtNetUniqueId* uniq_id_list, s32 uniq_id_num) {
    mRequestController.add(req_seq, REQUEST_ID_GET_SCORE_LIST_BY_UNIQUE_ID, MtNetRequestController::TMPL_ATTR_NORMAL, 3, board_id, uniq_id_list, uniq_id_num);
}

void MtNetRanking::reqGetAttach(u32* req_seq, s32 board_id, MtNetUniqueId* uniq_id, void* buf_ptr, s32 buf_size) {
    mRequestController.add(req_seq, REQUEST_ID_GET_ATTACH, MtNetRequestController::TMPL_ATTR_NORMAL, 4, board_id, uniq_id, buf_ptr, buf_size);
}

bool MtNetRanking::canMoveRequest(MtNetRequest* req) {
    s32 t0 = req->getId();
    if (t0 == 2307) {
        if (mRequestController.isMove(2306)) {
            return false;
        }
    } else {
        if (t0 == 2306) {
            if (mRequestController.isMove(2307)) {
                return false;
            }
        }
    }
    return true;
}

s32 MtNetRanking::startRequest(MtNetRequest* req) {
    if (req != nullptr) {
        if (mpContext == nullptr) {
            if (!isFatal()) {
                setFatal(-2146893800, 0, static_cast<s32>(-2147483648));
            }
        }
        if (isFatal()) {
            MtNetError err;
            getFatal(&err);
            req->setFatal(&err);
            s32 t0 = req->getId();
            if ((static_cast<unsigned int>(t0 - 2305) <= 4) && (((23u >> (static_cast<unsigned int>(t0 - 2305) & 31)) & 1u) != 0)) {
                return -1;
            }
        }
        req->getId();
    }
    return 0;
}

s32 MtNetRanking::moveRequest(MtNetRequest* req) {
    if (req != nullptr) {
        switch (static_cast<unsigned int>(req->getId() - 2305)) {
            case 0:
            {
                return moveUpdate(req);
            }
            case 1:
            {
                return moveGetScoreListByRange(req);
            }
            case 2:
            {
                return moveGetScoreListByUniqueId(req);
            }
            case 4:
            {
                return moveGetAttach(req);
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) s32 MtNetRanking::moveUpdate(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::moveUpdate")
    return {};
}

s32 MtNetRanking::moveGetScoreListByRange(MtNetRequest* req) {
    const s32 board_id = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
    const s32 offset = 1 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[1]) : 0;
    s32 max_num = 2 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[2]) : 0;
    MtNetError err;
    enum {
        Phase_GetReq = 0,
        Phase_GetWaitWithAbort = 1,
        Phase_GetWait = 2,
        Phase_OkCb = 3,
        Phase_ErrCb = 4,
    };
    s32 ret;
    switch (req->getPhase()) {
        case Phase_GetReq:
            if (max_num > 100) {
                max_num = 100;
            }
            mScoreList.clear();
            mScoreList.setBoardId(board_id);
            mScoreList.setOffset(offset);
            mGetRequestNum = max_num;
            mGetResultNum = 0;
            mGetTotalRec = 0;
            mGetLastDate.tick = 0;
            mRequestId = 0;
            ret = ::sceNpScoreCreateRequest(mScoreContextId);
            if (ret <= 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_RANGE | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
                req->setPhase(Phase_ErrCb);
                break;
            }
            mRequestId = ret;
            ret = ::sceNpScoreGetRankingByRangeAsync(mRequestId, board_id, offset,
                mGetRankData, sizeof(mGetRankData[0]) * mGetRequestNum,
                mGetComment, sizeof(mGetComment[0]) * mGetRequestNum,
                mGetGameInfo, sizeof(mGetGameInfo[0]) * mGetRequestNum,
                mGetRequestNum, &mGetLastDate, &mGetTotalRec, nullptr);
            if (ret < 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_RANGE | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
                req->setPhase(Phase_ErrCb);
                break;
            }
            req->setPhase(Phase_GetWaitWithAbort);
            break;
        case Phase_GetWaitWithAbort:
            if (req->isAbort(0) || isFatal()) {
                if (isFatal()) {
                    getFatal(&err);
                    req->setFatal(&err);
                }
                ::sceNpScoreAbortRequest(mRequestId);
                req->setPhase(Phase_GetWait);
            }
        case Phase_GetWait: {
            int32_t poll_result = 0;
            ret = ::sceNpScorePollAsync(mRequestId, &poll_result);
            if (ret < 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_RANGE | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
                req->setPhase(Phase_ErrCb);
            } else if (ret == 0) {
                if (poll_result == static_cast<s32>(0x80550812)) {
                    mScoreList.setRegistNum(mGetTotalRec);
                    req->setPhase(Phase_OkCb);
                } else if (poll_result < 0) {
                    req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_RANGE | MtNetError::CAUSE_COMMON_NATIVE_API, 0, poll_result);
                    req->setPhase(Phase_ErrCb);
                } else {
                    mGetResultNum = poll_result;
                    mScoreList.setRegistNum(mGetTotalRec);
                    req->setPhase(Phase_OkCb);
                }
            }
            break;
        }
        case Phase_OkCb: {
            ::sceNpScoreDeleteRequest(mRequestId);
            mRequestId = 0;
            for (size_t i = 0; i < mGetResultNum; i++) {
                MtNetRanking::Score* score_info = mScoreList.getScore(i);
                MtNetUniqueId uniq_id;
                MT_CHAR uniq_id_str[64];
                uniq_id.importFrom(MtNetUniqueId::TARGET_PS4_PSN, &mGetRankData[i].npId, sizeof(mGetRankData[i].npId));
                score_info->setUniqueId(&uniq_id);
                uniq_id.exportTo(uniq_id_str, sizeof(uniq_id_str));
                score_info->setName(uniq_id_str);
                score_info->setRank(mGetRankData[i].serialRank);
                score_info->setValue(mGetRankData[i].scoreValue);
                deserializeScoreOption(score_info, &mGetGameInfo[i]);
            }
            mScoreList.setNum(mGetResultNum);
            cbAnsGetScoreListSucceed(req, &mScoreList);
            return 1;
        }
        case Phase_ErrCb: {
            ::sceNpScoreDeleteRequest(mRequestId);
            mRequestId = 0;
            MtNetError err;
            req->getFatal(&err);
            cbAnsGetScoreListFail(req, &err);
            return -1;
        }
    }
    return 0;
}

s32 MtNetRanking::moveGetScoreListByUniqueId(MtNetRequest* req) {
    const s32 board_id = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
    MtNetUniqueId* id_list = 1 < req->mArgumentNum ? reinterpret_cast<MtNetUniqueId*>(req->mpArgument[1]) : nullptr;
    const s32 id_num = 2 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[2]) : 0;
    MtNetError err;
    enum {
        Phase_GetReq = 0,
        Phase_GetWaitWithAbort = 1,
        Phase_GetWait = 2,
        Phase_OkCb = 3,
        Phase_ErrCb = 4,
    };
    s32 ret;
    s32 num;
    switch (req->getPhase()) {
        case Phase_GetReq:
            num = (id_num > 101) ? 101 : id_num;
            mScoreList.clear();
            mScoreList.setBoardId(board_id);
            mScoreList.setOffset(0);
            mGetRequestNum = num;
            mGetResultNum = 0;
            mGetTotalRec = 0;
            mGetLastDate.tick = 0;
            for (size_t i = 0; i < mGetRequestNum; i++) {
                id_list[i].exportTo(&mRequestNpIdTbl[i], sizeof(mRequestNpIdTbl[i]));
            }
            mRequestId = 0;
            ret = ::sceNpScoreCreateRequest(mScoreContextId);
            if (ret <= 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_UNIQUE_ID | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
                req->setPhase(Phase_ErrCb);
                break;
            }
            mRequestId = ret;
            ret = ::sceNpScoreGetRankingByNpIdAsync(mRequestId, board_id, mRequestNpIdTbl, sizeof(mRequestNpIdTbl[0]) * mGetRequestNum,
                mGetPlayerRankData, sizeof(mGetPlayerRankData[0]) * mGetRequestNum,
                mGetComment, sizeof(mGetComment[0]) * mGetRequestNum,
                mGetGameInfo, sizeof(mGetGameInfo[0]) * mGetRequestNum,
                mGetRequestNum, &mGetLastDate, &mGetTotalRec, nullptr);
            if (ret < 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_UNIQUE_ID | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
                req->setPhase(Phase_ErrCb);
                break;
            }
            req->setPhase(Phase_GetWaitWithAbort);
            break;
        case Phase_GetWaitWithAbort:
            if (req->isAbort(0) || isFatal()) {
                if (isFatal()) {
                    getFatal(&err);
                    req->setFatal(&err);
                }
                ::sceNpScoreAbortRequest(mRequestId);
                req->setPhase(Phase_GetWait);
            }
        case Phase_GetWait: {
            int32_t poll_result = 0;
            ret = ::sceNpScorePollAsync(mRequestId, &poll_result);
            if (ret < 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_UNIQUE_ID | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
                req->setPhase(Phase_ErrCb);
            } else if (ret == 0) {
                if (poll_result == static_cast<s32>(0x80550812)) {
                    mGetResultNum = 0;
                    mScoreList.setRegistNum(mGetTotalRec);
                    req->setPhase(Phase_OkCb);
                } else if (poll_result < 0) {
                    req->setFatal(MtNetError::METHOD_RANKING_GET_SCORE_LIST_BY_UNIQUE_ID | MtNetError::CAUSE_COMMON_NATIVE_API, 0, poll_result);
                    req->setPhase(Phase_ErrCb);
                } else {
                    mGetResultNum = mGetRequestNum;
                    mScoreList.setRegistNum(mGetTotalRec);
                    req->setPhase(Phase_OkCb);
                }
            }
            break;
        }
        case Phase_OkCb: {
            ::sceNpScoreDeleteRequest(mRequestId);
            mRequestId = 0;
            s32 validNum = 0;
            for (size_t i = 0; i < mGetResultNum; i++) {
                if (mGetPlayerRankData[i].hasData) {
                    MtNetRanking::Score* score_info = mScoreList.getScore(validNum);
                    MtNetUniqueId uniq_id;
                    MT_CHAR uniq_id_str[64];
                    uniq_id.importFrom(MtNetUniqueId::TARGET_PS4_PSN, &mGetPlayerRankData[i].rankData.npId, sizeof(mGetPlayerRankData[i].rankData.npId));
                    score_info->setUniqueId(&uniq_id);
                    uniq_id.exportTo(uniq_id_str, sizeof(uniq_id_str));
                    score_info->setName(uniq_id_str);
                    score_info->setRank(mGetPlayerRankData[i].rankData.serialRank);
                    score_info->setValue(mGetPlayerRankData[i].rankData.scoreValue);
                    deserializeScoreOption(score_info, &mGetGameInfo[i]);
                    validNum++;
                }
            }
            mScoreList.setNum(validNum);
            cbAnsGetScoreListSucceed(req, &mScoreList);
            return 1;
        }
        case Phase_ErrCb: {
            ::sceNpScoreDeleteRequest(mRequestId);
            mRequestId = 0;
            req->getFatal(&err);
            cbAnsGetScoreListFail(req, &err);
            return -1;
        }
    }
    return 0;
}

s32 MtNetRanking::moveGetAttach(MtNetRequest* req) {
    enum {
        Phase_GetReq = 0,
        Phase_GetWaitWithAbort = 1,
        Phase_GetWait = 2,
        Phase_OkCb = 3,
        Phase_ErrCb = 4,
    };
    const s32 board_id = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
    MtNetUniqueId* uniq_id = 1 < req->mArgumentNum ? reinterpret_cast<MtNetUniqueId*>(req->mpArgument[1]) : nullptr;
    void* buf_ptr = 2 < req->mArgumentNum ? reinterpret_cast<void*>(req->mpArgument[2]) : nullptr;
    const s32 buf_size = 3 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[3]) : 0;
    MtNetError err;
    s32 ret;
    switch (req->getPhase()) {
    case Phase_GetReq:
        uniq_id->exportTo(&mRequestNpIdTbl[0], sizeof(SceNpId));
        mRequestId = 0;
        ret = ::sceNpScoreCreateRequest(mScoreContextId);
        if (ret <= 0) {
            req->setFatal(MtNetError::METHOD_RANKING_GET_ATTACH | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
            req->setPhase(Phase_ErrCb);
            break;
        }
        mRequestId = ret;
        ret = ::sceNpScoreGetGameDataAsync(mRequestId, board_id, &mRequestNpIdTbl[0], &mGetAttachSize, buf_size, buf_ptr, nullptr);
        if (ret < 0) {
            req->setFatal(MtNetError::METHOD_RANKING_GET_ATTACH | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
            req->setPhase(Phase_ErrCb);
            break;
        }
        req->setPhase(Phase_GetWaitWithAbort);
        break;
    case Phase_GetWaitWithAbort:
        if (req->isAbort(0) || isFatal()) {
            if (isFatal()) {
                getFatal(&err);
                req->setFatal(&err);
            }
            ::sceNpScoreAbortRequest(mRequestId);
            req->setPhase(Phase_GetWait);
        }
    case Phase_GetWait: {
        int32_t poll_result = 0;
        ret = ::sceNpScorePollAsync(mRequestId, &poll_result);
        if (ret < 0) {
            req->setFatal(MtNetError::METHOD_RANKING_GET_ATTACH | MtNetError::CAUSE_COMMON_NATIVE_API, 0, ret);
            req->setPhase(Phase_ErrCb);
            break;
        }
        if (ret == 0) {
            if (poll_result == SCE_NP_COMMUNITY_SERVER_ERROR_GAME_RANKING_NOT_FOUND) {
                mAttach.mSize = 0;
                mAttach.mpData = buf_ptr;
                req->setPhase(Phase_OkCb);
            } else if (poll_result < 0) {
                req->setFatal(MtNetError::METHOD_RANKING_GET_ATTACH | MtNetError::CAUSE_COMMON_NATIVE_API, 0, poll_result);
                req->setPhase(Phase_ErrCb);
            } else {
                mAttach.mSize = mGetAttachSize;
                mAttach.mpData = buf_ptr;
                req->setPhase(Phase_OkCb);
            }
        }
        break;
    }
    case Phase_OkCb:
        ::sceNpScoreDeleteRequest(mRequestId);
        mRequestId = 0;
        cbAnsGetAttachSucceed(req, &mAttach);
        return 1;
    case Phase_ErrCb:
        ::sceNpScoreDeleteRequest(mRequestId);
        mRequestId = 0;
        req->getFatal(&err);
        cbAnsGetAttachFail(req, &err);
        return -1;
    }
    return 0;
}

void MtNetRanking::endRequest(MtNetRequest* req) {
    if (req == nullptr) {
        return;
    }
    req->getId();
}

void MtNetRanking::startFailRequest(MtNetRequest* req) {
    MtNetError err;
    req->getFatal(&err);
    switch (req->getId()) {
    case REQUEST_ID_UPDATE:
        cbAnsUpdateFail(req, &err);
        break;
    case REQUEST_ID_GET_SCORE_LIST_BY_RANGE:
    case REQUEST_ID_GET_SCORE_LIST_BY_UNIQUE_ID:
        cbAnsGetScoreListFail(req, &err);
        break;
    case REQUEST_ID_GET_ATTACH:
        cbAnsGetAttachFail(req, &err);
        break;
    }
}

void MtNetRanking::cbAnsUpdateFail(MtNetRequest* req, MtNetError* net_err) {
    MtNetServiceError::getInstance()->add(MtNetServiceError::LEVEL_REQUEST, net_err, this);
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            MtNetError argerr;
            if (isFatal()) {
                getFatal(&argerr);
            } else {
                argerr = *net_err;
            }
            mpListener->onAnsUpdateFail(req->getSequence(), &argerr);
        }
        unlock();
    }
}

void MtNetRanking::cbAnsGetScoreListFail(MtNetRequest* req, MtNetError* net_err) {
    MtNetServiceError::getInstance()->add(MtNetServiceError::LEVEL_REQUEST, net_err, this);
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            MtNetError argerr;
            if (isFatal()) {
                getFatal(&argerr);
            } else {
                argerr = *net_err;
            }
            mpListener->onAnsGetScoreListFail(req->getSequence(), &argerr);
        }
        unlock();
    }
}

void MtNetRanking::cbAnsGetAttachFail(MtNetRequest* req, MtNetError* net_err) {
    MtNetServiceError::getInstance()->add(MtNetServiceError::LEVEL_REQUEST, net_err, this);
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            MtNetError argerr;
            if (isFatal()) {
                getFatal(&argerr);
            } else {
                argerr = *net_err;
            }
            mpListener->onAnsGetAttachFail(req->getSequence(), &argerr);
        }
        unlock();
    }
}

void MtNetRanking::serializeScoreOption(SceNpScoreGameInfo* info, MtNetRanking::ScoreOption* list, s32 num) {
    if (list == nullptr || info == nullptr) {
        return;
    }
    MtNetQueue que;
    u8 d_u8;
    u16 d_u16;
    u32 d_u32;
    u64 d_u64;
    s32 n = num < 8 ? 8 : num;
    que.create(info->data, sizeof(info->data));
    que << (num > 7 ? static_cast<u8>(num) : static_cast<u8>(8));
    for (s32 i = 0; i < n; i++) {
        que << list[i].mKind;
        switch (list[i].mKind) {
        case 1:
            d_u8 = list[i].mInt8;
            que << d_u8;
            break;
        case 2:
            d_u16 = list[i].mInt16;
            que << d_u16;
            break;
        case 3:
            d_u32 = list[i].mInt32;
            que << d_u32;
            break;
        case 5:
            que << list[i].mFloat32;
            break;
        case 6:
            que << list[i].mFloat64;
            break;
        case 4:
        case 7:
            d_u64 = list[i].mTime;
            que << d_u64;
            break;
        }
    }
    info->infoSize = que.getDataLength();
}

void MtNetRanking::cbAnsUpdateSucceed(MtNetRequest* req) {
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            if (isFatal()) {
                u32 sqn = req->getSequence();
                MtNetError argerr;
                getFatal(&argerr);
                mpListener->onAnsUpdateFail(sqn, &argerr);
            } else {
                mpListener->onAnsUpdateSucceed(req->getSequence());
            }
        }
        unlock();
    }
}

void MtNetRanking::deserializeScoreOption(MtNetRanking::Score* score, SceNpScoreGameInfo* info) {
    if (score == nullptr || info == nullptr) {
        return;
    }
    s32 num;
    MtNetQueue que;
    u8 d_u8;
    u16 d_u16;
    u32 d_u32;
    u64 d_u64;
    MtNetRanking::ScoreOption option;
    memset(score->mOption, 0, sizeof(score->mOption));
    que.cast(info->data, static_cast<u32>(info->infoSize));
    que >> d_u8;
    num = d_u8 < 8 ? d_u8 : 8;
    for (s32 i = 0; i < num; i++) {
        memset(&option, 0, sizeof(option));
        que >> option.mKind;
        switch (option.mKind) {
        default:
            option.mInt64 = 0;
            break;
        case 1:
            que >> d_u8;
            option.mInt8 = d_u8;
            break;
        case 2:
            que >> d_u16;
            option.mInt16 = d_u16;
            break;
        case 3:
            que >> d_u32;
            option.mInt32 = d_u32;
            break;
        case 4:
            que >> d_u64;
            option.mInt64 = d_u64;
            break;
        case 5:
            que >> option.mFloat32;
            break;
        case 6:
            que >> option.mFloat64;
            break;
        case 7:
            que >> option.mTime;
            break;
        }
        score->setOption(i, &option);
    }
    score->setOptionNum(num);
}

void MtNetRanking::cbAnsGetScoreListSucceed(MtNetRequest* req, MtNetRanking::ScoreList* list) {
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            if (isFatal()) {
                u32 sqn = req->getSequence();
                MtNetError argerr;
                getFatal(&argerr);
                mpListener->onAnsGetScoreListFail(sqn, &argerr);
            } else {
                mpListener->onAnsGetScoreListSucceed(req->getSequence(), list);
            }
        }
        unlock();
    }
}

void MtNetRanking::cbAnsGetAttachSucceed(MtNetRequest* req, MtNetRanking::Attach* attach) {
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            if (isFatal()) {
                u32 sqn = req->getSequence();
                MtNetError argerr;
                getFatal(&argerr);
                mpListener->onAnsGetAttachFail(sqn, &argerr);
            } else {
                mpListener->onAnsGetAttachSucceed(req->getSequence(), attach);
            }
        }
        unlock();
    }
}

const MtDTI& MtNetRanking::getDTI() const {
    return MtNetRanking::DTI;
}

const MtDTI& MtNetRanking::Score::getDTI() const {
    return MtNetRanking::Score::DTI;
}

MtNetRanking::MtNetRanking() {
}

inline MtNetRanking::Score::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNetRanking::Score::MyDTI MtNetRanking::Score::DTI("MtNetRanking::Score", &::MtNetObject::DTI, 344ul, 0u, 0u);

inline MtNetRanking::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNetRanking::MyDTI MtNetRanking::DTI("MtNetRanking", &::MtNetObject::DTI, 0x16E38ul, 0u, 0u);

inline MtNetRanking::Score::Score() {
    clear();
}

inline void MtNetRanking::Score::clear() {
    mUniqueId.clear();
    memset(mName, 0, sizeof(mName));
    mIsOmittedName = false;
    mRank = 0;
    mValue = 0;
    mOptionNum = 0;
    clearOption();
}

inline void MtNetRanking::Score::clearOption() {
    // unproven
    memset(mOption, 0, sizeof(mOption));
}

inline void* MtNetRanking::Score::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI)->memAlloc(sz, align, DTI.getID());
}

inline void MtNetRanking::Score::setName(MT_CTSTR name) {
    // unproven
    strncpy(mName, name, sizeof(mName));
    mName[sizeof(mName) - 1] = '\0';
}

inline void MtNetRanking::Score::setOption(s32 no, MtNetRanking::ScoreOption* option) {
    // unproven
    if (no >= 0 && no < 8) {
        mOption[no] = *option;
    }
}

inline void MtNetRanking::Score::setOptionNum(s32 num) {
    if (num >= 0 && num <= 8) {
        mOptionNum = num;
    }
}

inline void MtNetRanking::Score::setRank(s32 rank) {
    mRank = rank;
}

inline void MtNetRanking::Score::setUniqueId(MtNetUniqueId* uniq_id) {
    // unproven
    mUniqueId = *uniq_id;
}

inline void MtNetRanking::Score::setValue(s64 value) {
    mValue = value;
}

inline MtNetRanking::ScoreList::ScoreList() {
    // unproven
    clear();
}

inline void MtNetRanking::ScoreList::clear() {
    mBoardId = 0;
    mOffset = 0;
    mNum = 0;
    mRegistNum = 0;
    for (u32 i = 0; i < 101; i++) {
        mScore[i].clear();
    }
}

inline MtNetRanking::Score* MtNetRanking::ScoreList::getScore(s32 no) {
    if (no >= 0 && no < 101) {
        return &mScore[no];
    }
    return nullptr;
}

inline void MtNetRanking::ScoreList::setBoardId(s32 board_id) {
    mBoardId = board_id;
}

inline void MtNetRanking::ScoreList::setNum(s32 num) {
    mNum = num;
}

inline void MtNetRanking::ScoreList::setOffset(s32 offset) {
    mOffset = offset;
}

inline void MtNetRanking::ScoreList::setRegistNum(s32 num) {
    mRegistNum = num;
}

