// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <kernel.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetAchievement.h"
#include "MtNetCore.h"
#include "MtNetMediator.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#include "MtSynchronize.h"
#include "MtThread.h"
#include "../generated/shared/np_trophy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceNpServiceLabel = uint32_t;
using __int32_t = int;
using int32_t = __int32_t;
using SceNpTrophyContext = int32_t;
using SceUserServiceUserId = int32_t;
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
extern "C" int sceNpTrophyCreateContext(SceNpTrophyContext*, SceUserServiceUserId, SceNpServiceLabel, uint64_t);
using SceNpTrophyHandle = int;
extern "C" int sceNpTrophyCreateHandle(SceNpTrophyHandle*);
using __int32_t = int;
using int32_t = __int32_t;
using SceNpTrophyContext = int32_t;
extern "C" int sceNpTrophyDestroyContext(SceNpTrophyContext);
using SceNpTrophyHandle = int;
extern "C" int sceNpTrophyDestroyHandle(SceNpTrophyHandle);
using __int32_t = int;
using int32_t = __int32_t;
using SceNpTrophyContext = int32_t;
using SceNpTrophyHandle = int;
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
extern "C" int sceNpTrophyGetTrophyUnlockState(SceNpTrophyContext, SceNpTrophyHandle, SceNpTrophyFlagArray*, uint32_t*);
using __int32_t = int;
using int32_t = __int32_t;
using SceNpTrophyContext = int32_t;
using SceNpTrophyHandle = int;
using __uint64_t = long unsigned int;
using uint64_t = __uint64_t;
extern "C" int sceNpTrophyRegisterContext(SceNpTrophyContext, SceNpTrophyHandle, uint64_t);
using __int32_t = int;
using int32_t = __int32_t;
using SceNpTrophyContext = int32_t;
using SceNpTrophyHandle = int;
using SceNpTrophyId = int;
extern "C" int sceNpTrophyUnlockTrophy(SceNpTrophyContext, SceNpTrophyHandle, SceNpTrophyId, SceNpTrophyId*);
using __int32_t = int;
using int32_t = __int32_t;
using SceUserServiceUserId = int32_t;
extern "C" int32_t sceUserServiceGetInitialUser(SceUserServiceUserId*);

MtNetAchievement* MtNetAchievement::mpInstance;

MtNetAchievement::MtNetAchievement() {
    mpInstance = this;
    mRequestController.mpListener = this;
    mpListener = nullptr;
    memset(mUserInfoTbl, 0, sizeof(mUserInfoTbl));
}

MtNetAchievement::~MtNetAchievement() {
    if (mRequestController.isExist()) {
        setFatal(MtNetError::ACHIEVEMENT_EARLY_DESTRUCT, 0, MtNetError::GENERAL);
        while (mRequestController.isExist()) {
            MtNetCore::getInstance()->move();
            mRequestController.move();
            nativeMove();
            sceKernelUsleep(17000);
        }
    }
    if (mpListener != nullptr) {
        mpListener->onNtcDestruct();
    }
    mpInstance = nullptr;
}

void MtNetAchievement::move() {
    mRequestController.move();
    nativeMove();
}

void MtNetAchievement::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

void MtNetAchievement::addListener(MtNetAchievement::Listener* listener) {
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

void MtNetAchievement::removeListener(MtNetAchievement::Listener* listener) {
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

void MtNetAchievement::nativeMove() {
    if (mUserInfoTbl[0].isValid) {
        updateUser(mUserInfoTbl[0]);
        if (mUserInfoTbl[0].state == TrophyState_NotAvailable) {
            mUserInfoTbl[0].isValid = false;
            mUserInfoTbl[0].isRemove = false;
            mUserInfoTbl[0].isRequest = false;
            mUserInfoTbl[0].sceUserId = -1;
            mUserInfoTbl[0].state = TrophyState_None;
            mUserInfoTbl[0].npContext = -1;
            memset(static_cast<void*>(&mUserInfoTbl[0].unlockNum), 0, 676ul);
        }
    }
    if (mUserInfoTbl[1].isValid) {
        updateUser(mUserInfoTbl[1]);
        if (mUserInfoTbl[1].state == TrophyState_NotAvailable) {
            mUserInfoTbl[1].isValid = false;
            mUserInfoTbl[1].isRemove = false;
            mUserInfoTbl[1].isRequest = false;
            mUserInfoTbl[1].sceUserId = -1;
            mUserInfoTbl[1].state = TrophyState_None;
            mUserInfoTbl[1].npContext = -1;
            memset(static_cast<void*>(&mUserInfoTbl[1].unlockNum), 0, 676ul);
        }
    }
    if (mUserInfoTbl[2].isValid) {
        updateUser(mUserInfoTbl[2]);
        if (mUserInfoTbl[2].state == TrophyState_NotAvailable) {
            mUserInfoTbl[2].isValid = false;
            mUserInfoTbl[2].isRemove = false;
            mUserInfoTbl[2].isRequest = false;
            mUserInfoTbl[2].sceUserId = -1;
            mUserInfoTbl[2].state = TrophyState_None;
            mUserInfoTbl[2].npContext = -1;
            memset(static_cast<void*>(&mUserInfoTbl[2].unlockNum), 0, 676ul);
        }
    }
    if (mUserInfoTbl[3].isValid) {
        updateUser(mUserInfoTbl[3]);
        if (mUserInfoTbl[3].state == TrophyState_NotAvailable) {
            mUserInfoTbl[3].isValid = false;
            mUserInfoTbl[3].isRemove = false;
            mUserInfoTbl[3].isRequest = false;
            mUserInfoTbl[3].sceUserId = -1;
            mUserInfoTbl[3].state = TrophyState_None;
            mUserInfoTbl[3].npContext = -1;
            memset(static_cast<void*>(&mUserInfoTbl[3].unlockNum), 0, 676ul);
        }
    }
}

void MtNetAchievement::reqInit(u32* req_seq) {
    mRequestController.add(req_seq, 1025, 1u, 0);
}

void MtNetAchievement::reqStart(u32* req_seq) {
    mRequestController.add(req_seq, 1026, 1u, 0);
}

void MtNetAchievement::reqAward(u32* req_seq, s32 user_index, s32 id) {
    mRequestController.add(req_seq, REQUEST_ID_AWARD, MtNetRequestController::TMPL_ATTR_NORMAL, 2, user_index, id);
}

bool MtNetAchievement::canMoveRequest(MtNetRequest* req) {
    switch (req->getId()) {
    case REQUEST_ID_INIT:
        if (mRequestController.isMove(REQUEST_ID_START)) {
            return false;
        }
        break;
    case REQUEST_ID_START:
        if (mRequestController.isMove(REQUEST_ID_INIT)) {
            return false;
        }
        break;
    case REQUEST_ID_GET_INFO:
        if (mRequestController.isMove(REQUEST_ID_INIT)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_START)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_AWARD)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_GET_INFO_LIST)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_AWARD_LIST)) {
            return false;
        }
        break;
    case REQUEST_ID_AWARD:
        if (mRequestController.isMove(REQUEST_ID_INIT)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_START)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_GET_INFO)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_GET_INFO_LIST)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_AWARD_LIST)) {
            return false;
        }
        break;
    case REQUEST_ID_GET_INFO_LIST:
        if (mRequestController.isMove(REQUEST_ID_INIT)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_START)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_GET_INFO)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_AWARD)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_AWARD_LIST)) {
            return false;
        }
        break;
    case REQUEST_ID_AWARD_LIST:
        if (mRequestController.isMove(REQUEST_ID_INIT)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_START)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_GET_INFO)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_AWARD)) {
            return false;
        }
        if (mRequestController.isMove(REQUEST_ID_GET_INFO_LIST)) {
            return false;
        }
        break;
    }
    return true;
}

s32 MtNetAchievement::startRequest(MtNetRequest* req) {
    if (req != nullptr) {
        if (isFatal()) {
            MtNetError err;
            getFatal(&err);
            req->setFatal(&err);
            if (static_cast<unsigned int>(req->getId() - 1025) > 5) {
                req->getId();
                return 0;
            } else {
                return -1;
            }
        } else {
            req->getId();
            return 0;
        }
    } else {
        return 0;
    }
}

s32 MtNetAchievement::moveRequest(MtNetRequest* req) {
    if (req != nullptr) {
        switch (static_cast<unsigned int>(req->getId() - 1025)) {
            case 0:
            {
                moveInit(req);
                return 1;
            }
            case 1:
            {
                moveStart(req);
                return 1;
            }
            case 2:
            {
                return moveGetInfo(req);
            }
            case 3:
            {
                return moveAward(req);
            }
            case 4:
            {
                return moveGetInfoList(req);
            }
            case 5:
            {
                return moveAwardList(req);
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

s32 MtNetAchievement::moveInit(MtNetRequest* req) {
    for (s32 i = 0; i < MAX_NUM_USER_INFO; i++) {
        clearUser(mUserInfoTbl[i]);
    }
    cbAnsInitSucceed(req, 0);
    return 1;
}

s32 MtNetAchievement::moveStart(MtNetRequest* req) {
    SceUserServiceUserId user_id;
    ::sceUserServiceGetInitialUser(&user_id);
    addUser(user_id);
    cbAnsStartSucceed(req);
    return 1;
}

__attribute__((weak)) s32 MtNetAchievement::moveGetInfo(MtNetRequest* req) {
    DDON_STUB("MtNetAchievement::moveGetInfo")
    return {};
}

s32 MtNetAchievement::moveAward(MtNetRequest* req) {
    const s32 user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
    const s32 id = 1 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[1]) : 0;
    MtNetError err;
    enum {
        Phase_Check = 0,
        Phase_WriteReq = 1,
        Phase_WriteWait = 2,
        Phase_OkCb = 3,
        Phase_ErrCb = 4,
    };
    MtNetAchievement::TrophyUserInfo* info_ptr = getUser(MtNetMediator::getInstance()->getSceUserId(user_index));
    switch (req->getPhase()) {
        case Phase_Check:
            if (info_ptr == nullptr) {
                req->setFatal(MtNetError::ACHIEVEMENT_INVALID_ARGUMENT, 1, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->isRemove) {
                req->setFatal(MtNetError::ACHIEVEMENT_NOT_INITIALIZED, 0, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->state != TrophyState_Available) {
                if (info_ptr->state == TrophyState_NotAvailable) {
                    req->setFatal(MtNetError::ACHIEVEMENT_NOT_INITIALIZED, 0, static_cast<s32>(0x80551601));
                    req->setPhase(Phase_ErrCb);
                }
                break;
            }
            info_ptr->isRequest = true;
            req->setPhase(Phase_WriteReq);
            break;
        case Phase_WriteReq:
            info_ptr->trophyRequestNum = 0;
            memset(info_ptr->trophyRequestTbl, 0, sizeof(info_ptr->trophyRequestTbl));
            memset(info_ptr->trophyResultTbl, 0, sizeof(info_ptr->trophyResultTbl));
            if ((info_ptr->unlockCache.flagBits[id >> 5] & (1 << (id & (sizeof(SceNpTrophyFlagMask) * 8 - 1)))) == 0) {
                info_ptr->trophyRequestTbl[info_ptr->trophyRequestNum++] = id;
            } else {
                req->setFatal(MtNetError::ACHIEVEMENT_API_RESULT, 0, static_cast<s32>(0x8055160c));
                req->setPhase(Phase_ErrCb);
                break;
            }
            info_ptr->threadResult = 0;
            info_ptr->threadPtr = new (16u) MtNetAchievement::cTrophyWriteThread(info_ptr);
            info_ptr->threadPtr->resume();
            req->setPhase(Phase_WriteWait);
            break;
        case Phase_WriteWait:
            if (info_ptr->threadResult != 0) {
                info_ptr->threadPtr->terminate();
                req->setPhase(Phase_OkCb);
            }
            break;
        case Phase_OkCb:
            if (info_ptr->threadResult < 0) {
                req->setFatal(MtNetError::ACHIEVEMENT_API_RESULT, 0, info_ptr->threadResult);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->trophyResultTbl[0] < 0) {
                req->setFatal(MtNetError::ACHIEVEMENT_API_RESULT, 0, info_ptr->trophyResultTbl[0]);
                if (info_ptr->trophyResultTbl[0] == static_cast<s32>(0x8055160c)) {
                    info_ptr->unlockCache.flagBits[info_ptr->trophyRequestTbl[0] >> 5] |= 1 << (info_ptr->trophyRequestTbl[0] & (sizeof(SceNpTrophyFlagMask) * 8 - 1));
                }
                req->setPhase(Phase_ErrCb);
                break;
            }
            info_ptr->unlockCache.flagBits[info_ptr->trophyRequestTbl[0] >> 5] |= 1 << (info_ptr->trophyRequestTbl[0] & (sizeof(SceNpTrophyFlagMask) * 8 - 1));
            cbAnsAwardSucceed(req, user_index, id);
            info_ptr->isRequest = false;
            if (info_ptr->threadPtr != nullptr) {
                delete info_ptr->threadPtr;
                info_ptr->threadPtr = nullptr;
            }
            return 1;
        case Phase_ErrCb:
            req->getFatal(&err);
            cbAnsAwardFail(req, &err, user_index, id);
            if (info_ptr != nullptr) {
                info_ptr->isRequest = false;
                if (info_ptr->threadPtr != nullptr) {
                    delete info_ptr->threadPtr;
                    info_ptr->threadPtr = nullptr;
                }
            }
            return -1;
    }
    return 0;
}

s32 MtNetAchievement::moveGetInfoList(MtNetRequest* req) {
    const s32 user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
    MtNetAchievement::IdList* id_list = 1 < req->mArgumentNum ? reinterpret_cast<MtNetAchievement::IdList*>(req->mpArgument[1]) : nullptr;
    MtNetError err;
    enum {
        Phase_Check = 0,
        Phase_ReadReq = 1,
        Phase_ReadWait = 2,
        Phase_OkCb = 3,
        Phase_ErrCb = 4,
    };
    MtNetAchievement::TrophyUserInfo* info_ptr = getUser(MtNetMediator::getInstance()->getSceUserId(user_index));
    switch (req->getPhase()) {
        case Phase_Check:
            if (info_ptr == nullptr) {
                req->setFatal(MtNetError::ACHIEVEMENT_INVALID_ARGUMENT, 1, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->isRemove) {
                req->setFatal(MtNetError::ACHIEVEMENT_NOT_INITIALIZED, 0, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (id_list == nullptr) {
                req->setFatal(MtNetError::ACHIEVEMENT_INVALID_ARGUMENT, 2, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->state != TrophyState_Available) {
                if (info_ptr->state == TrophyState_NotAvailable) {
                    req->setFatal(MtNetError::ACHIEVEMENT_NOT_INITIALIZED, 0, static_cast<s32>(0x80551601));
                    req->setPhase(Phase_ErrCb);
                }
                break;
            }
            info_ptr->isRequest = true;
            req->setPhase(Phase_ReadReq);
            break;
        case Phase_ReadReq:
            info_ptr->threadResult = 0;
            info_ptr->threadPtr = new (16u) MtNetAchievement::cTrophyReadThread(info_ptr);
            info_ptr->threadPtr->resume();
            req->setPhase(Phase_ReadWait);
            break;
        case Phase_ReadWait:
            if (info_ptr->threadResult < 0) {
                info_ptr->threadPtr->terminate();
                req->setFatal(MtNetError::ACHIEVEMENT_API_RESULT, 0, info_ptr->threadResult);
                req->setPhase(Phase_ErrCb);
            } else if (info_ptr->threadResult > 0) {
                info_ptr->threadPtr->terminate();
                req->setPhase(Phase_OkCb);
            }
            break;
        case Phase_OkCb:
            for (s32 i = 0; i < id_list->mNum; i++) {
                const s32 id = id_list->mId[i];
                cbNtcGetInfoListSucceed(user_index, id, (info_ptr->unlockCache.flagBits[id >> 5] & (1 << (id & (sizeof(SceNpTrophyFlagMask) * 8 - 1)))) != 0);
            }
            cbAnsGetInfoList(req, user_index);
            info_ptr->isRequest = false;
            if (info_ptr->threadPtr != nullptr) {
                delete info_ptr->threadPtr;
                info_ptr->threadPtr = nullptr;
            }
            return 1;
        case Phase_ErrCb:
            req->getFatal(&err);
            for (s32 i = 0; i < id_list->mNum; i++) {
                cbNtcGetInfoListFail(&err, user_index, id_list->mId[i]);
            }
            cbAnsGetInfoList(req, user_index);
            if (info_ptr != nullptr) {
                info_ptr->isRequest = false;
                if (info_ptr->threadPtr != nullptr) {
                    delete info_ptr->threadPtr;
                    info_ptr->threadPtr = nullptr;
                }
            }
            return -1;
    }
    return 0;
}

s32 MtNetAchievement::moveAwardList(MtNetRequest* req) {
    const s32 user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
    MtNetAchievement::IdList* id_list = 1 < req->mArgumentNum ? reinterpret_cast<MtNetAchievement::IdList*>(req->mpArgument[1]) : nullptr;
    MtNetError err;
    enum {
        Phase_Check = 0,
        Phase_WriteReq = 1,
        Phase_WriteWait = 2,
        Phase_OkCb = 3,
        Phase_ErrCb = 4,
    };
    MtNetAchievement::TrophyUserInfo* info_ptr = getUser(MtNetMediator::getInstance()->getSceUserId(user_index));
    switch (req->getPhase()) {
        case Phase_Check:
            if (info_ptr == nullptr) {
                req->setFatal(MtNetError::ACHIEVEMENT_INVALID_ARGUMENT, 1, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->isRemove) {
                req->setFatal(MtNetError::ACHIEVEMENT_NOT_INITIALIZED, 0, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (id_list == nullptr) {
                req->setFatal(MtNetError::ACHIEVEMENT_INVALID_ARGUMENT, 2, 0);
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (info_ptr->state != TrophyState_Available) {
                if (info_ptr->state == TrophyState_NotAvailable) {
                    req->setFatal(MtNetError::ACHIEVEMENT_NOT_INITIALIZED, 0, static_cast<s32>(0x80551601));
                    req->setPhase(Phase_ErrCb);
                }
                break;
            }
            info_ptr->isRequest = true;
            req->setPhase(Phase_WriteReq);
            break;
        case Phase_WriteReq:
            info_ptr->trophyRequestNum = 0;
            memset(info_ptr->trophyRequestTbl, 0, sizeof(info_ptr->trophyRequestTbl));
            memset(info_ptr->trophyResultTbl, 0, sizeof(info_ptr->trophyResultTbl));
            for (s32 i = 0; i < id_list->mNum; i++) {
                if ((info_ptr->unlockCache.flagBits[id_list->mId[i] >> 5] & (1 << (id_list->mId[i] & (sizeof(SceNpTrophyFlagMask) * 8 - 1)))) == 0) {
                    info_ptr->trophyRequestTbl[info_ptr->trophyRequestNum++] = id_list->mId[i];
                }
            }
            if (info_ptr->trophyRequestNum == 0) {
                req->setFatal(MtNetError::ACHIEVEMENT_API_RESULT, 0, static_cast<s32>(0x8055160c));
                req->setPhase(Phase_ErrCb);
                break;
            }
            if (id_list->mNum > info_ptr->trophyRequestNum) {
                err.mNo = MtNetError::ACHIEVEMENT_API_RESULT;
                err.mCause = 0;
                err.mNative = static_cast<s32>(0x8055160c);
                for (s32 i = 0; i < id_list->mNum; i++) {
                    if ((info_ptr->unlockCache.flagBits[id_list->mId[i] >> 5] & (1 << (id_list->mId[i] & (sizeof(SceNpTrophyFlagMask) * 8 - 1)))) != 0) {
                        cbNtcAwardListFail(&err, user_index, id_list->mId[i]);
                    }
                }
            }
            info_ptr->threadResult = 0;
            info_ptr->threadPtr = new (16u) MtNetAchievement::cTrophyWriteThread(info_ptr);
            info_ptr->threadPtr->resume();
            req->setPhase(Phase_WriteWait);
            break;
        case Phase_WriteWait:
            if (info_ptr->threadResult != 0) {
                info_ptr->threadPtr->terminate();
                req->setPhase(Phase_OkCb);
            }
            break;
        case Phase_OkCb:
            for (s32 i = 0; i < info_ptr->trophyRequestNum; i++) {
                if (info_ptr->threadResult < 0) {
                    err.mNo = MtNetError::ACHIEVEMENT_API_RESULT;
                    err.mCause = 0;
                    err.mNative = info_ptr->threadResult;
                    cbNtcAwardListFail(&err, user_index, info_ptr->trophyRequestTbl[i]);
                } else if (info_ptr->trophyResultTbl[i] < 0) {
                    err.mNo = MtNetError::ACHIEVEMENT_API_RESULT;
                    err.mCause = 0;
                    err.mNative = info_ptr->trophyResultTbl[i];
                    cbNtcAwardListFail(&err, user_index, info_ptr->trophyRequestTbl[i]);
                    if (info_ptr->trophyResultTbl[i] == static_cast<s32>(0x8055160c)) {
                        info_ptr->unlockCache.flagBits[info_ptr->trophyRequestTbl[i] >> 5] |= (1 << (info_ptr->trophyRequestTbl[i] & (sizeof(SceNpTrophyFlagMask) * 8 - 1)));
                    }
                } else {
                    cbNtcAwardListSucceed(user_index, info_ptr->trophyRequestTbl[i]);
                    info_ptr->unlockCache.flagBits[info_ptr->trophyRequestTbl[i] >> 5] |= (1 << (info_ptr->trophyRequestTbl[i] & (sizeof(SceNpTrophyFlagMask) * 8 - 1)));
                }
            }
            cbAnsAwardList(req, user_index);
            info_ptr->isRequest = false;
            if (info_ptr->threadPtr != nullptr) {
                delete info_ptr->threadPtr;
                info_ptr->threadPtr = nullptr;
            }
            return 1;
        case Phase_ErrCb:
            req->getFatal(&err);
            for (s32 i = 0; i < id_list->mNum; i++) {
                cbNtcAwardListFail(&err, user_index, id_list->mId[i]);
            }
            cbAnsAwardList(req, user_index);
            if (info_ptr != nullptr) {
                info_ptr->isRequest = false;
                if (info_ptr->threadPtr != nullptr) {
                    delete info_ptr->threadPtr;
                    info_ptr->threadPtr = nullptr;
                }
            }
            return -1;
    }
    return 0;
}

void MtNetAchievement::endRequest(MtNetRequest* req) {
    if (req == nullptr) {
        return;
    }
    req->getId();
}

void MtNetAchievement::startFailRequest(MtNetRequest* req) {
    s32 user_index;
    s32 id;
    IdList* id_list;
    MtNetError err;
    req->getFatal(&err);
    switch (req->getId()) {
        case REQUEST_ID_INIT:
            if (req->isNeedAnswer()) {
                lock();
                if (mpListener != nullptr) {
                    mpListener->onAnsInitFail(req->getSequence(), &err);
                }
                unlock();
            }
            break;
        case REQUEST_ID_START:
            if (req->isNeedAnswer()) {
                lock();
                if (mpListener != nullptr) {
                    mpListener->onAnsStartFail(req->getSequence(), &err);
                }
                unlock();
            }
            break;
        case REQUEST_ID_GET_INFO:
            user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
            id = 1 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[1]) : 0;
            if (req->isNeedAnswer()) {
                lock();
                if (mpListener != nullptr) {
                    mpListener->onAnsGetInfoFail(req->getSequence(), &err, user_index, id);
                }
                unlock();
            }
            break;
        case REQUEST_ID_AWARD:
            user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
            id = 1 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[1]) : 0;
            cbAnsAwardFail(req, &err, user_index, id);
            break;
        case REQUEST_ID_GET_INFO_LIST:
            user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
            id_list = 1 < req->mArgumentNum ? reinterpret_cast<IdList*>(req->mpArgument[1]) : nullptr;
            if (id_list != nullptr) {
                for (s32 i = 0; i < id_list->mNum; i++) {
                    cbNtcGetInfoListFail(&err, user_index, id_list->mId[i]);
                }
            }
            cbAnsGetInfoList(req, user_index);
            break;
        case REQUEST_ID_AWARD_LIST:
            user_index = 0 < req->mArgumentNum ? static_cast<s32>(req->mpArgument[0]) : 0;
            id_list = 1 < req->mArgumentNum ? reinterpret_cast<IdList*>(req->mpArgument[1]) : nullptr;
            if (id_list != nullptr) {
                for (s32 i = 0; i < id_list->mNum; i++) {
                    cbNtcAwardListFail(&err, user_index, id_list->mId[i]);
                }
            }
            cbAnsAwardList(req, user_index);
            break;
    }
}

void MtNetAchievement::updateUser(MtNetAchievement::TrophyUserInfo& info) {
    s32 ret;
    switch (info.state) {
    case TrophyState_CreateContext:
        ret = ::sceNpTrophyCreateContext(&info.npContext, info.sceUserId, MtNetMediator::getInstance()->getInitParam().mNpServiceLabel, 0);
        if (ret < 0) {
            info.state = TrophyState_NotAvailable;
            break;
        }
        info.state = TrophyState_RegisterContextReq;
        break;
    case TrophyState_RegisterContextReq:
        info.threadResult = 0;
        info.threadPtr = new (16u) cTrophyRegisterContextThread(&info);
        info.threadPtr->resume();
        info.state = TrophyState_RegisterContextWait;
        break;
    case TrophyState_RegisterContextWait:
        if (info.threadResult < 0) {
            info.threadPtr->terminate();
            info.state = TrophyState_DestroyContext;
        } else if (info.threadResult > 0) {
            info.threadPtr->terminate();
            info.state = TrophyState_Available;
        }
        break;
    case TrophyState_Available:
        if (info.isRemove && !info.isRequest) {
            info.state = TrophyState_DestroyContext;
        }
        break;
    case TrophyState_DestroyContext:
        ::sceNpTrophyDestroyContext(info.npContext);
        info.state = TrophyState_NotAvailable;
        break;
    }
}

void MtNetAchievement::cTrophyRegisterContextThread::execute(void* pcontext) {
    TrophyUserInfo* info_ptr = static_cast<TrophyUserInfo*>(pcontext);
    SceNpTrophyHandle handle = -1;
    int t0 = sceNpTrophyCreateHandle(&handle);
    if (t0 > -1) {
        int t1 = sceNpTrophyRegisterContext(info_ptr->npContext, handle, 0ul);
        int t2 = sceNpTrophyDestroyHandle(handle);
        if (t1 > -1) {
            if (t2 > -1) {
                info_ptr->threadResult = 1;
            } else {
                info_ptr->threadResult = t2;
            }
        } else {
            info_ptr->threadResult = t1;
        }
    } else {
        info_ptr->threadResult = t0;
    }
}

void MtNetAchievement::cTrophyWriteThread::execute(void* pcontext) {
    TrophyUserInfo* info_ptr = static_cast<TrophyUserInfo*>(pcontext);
    s32 ret;
    SceNpTrophyHandle handle = -1;
    s32 platinum;
    ret = ::sceNpTrophyCreateHandle(&handle);
    if (ret < 0) {
        info_ptr->threadResult = ret;
        return;
    }
    for (s32 i = 0; i < info_ptr->trophyRequestNum; i++) {
        info_ptr->trophyResultTbl[i] = ::sceNpTrophyUnlockTrophy(info_ptr->npContext, handle, info_ptr->trophyRequestTbl[i], &platinum);
    }
    ret = ::sceNpTrophyDestroyHandle(handle);
    if (ret < 0) {
        info_ptr->threadResult = ret;
        return;
    }
    info_ptr->threadResult = 1;
}

void MtNetAchievement::cTrophyReadThread::execute(void* pcontext) {
    TrophyUserInfo* info_ptr = static_cast<TrophyUserInfo*>(pcontext);
    SceNpTrophyHandle handle = -1;
    int t0 = sceNpTrophyCreateHandle(&handle);
    if (t0 > -1) {
        int t1 = sceNpTrophyGetTrophyUnlockState(info_ptr->npContext, handle, &info_ptr->unlockCache, &info_ptr->unlockNum);
        int t2 = sceNpTrophyDestroyHandle(handle);
        if (t1 > -1) {
            if (t2 > -1) {
                info_ptr->threadResult = 1;
            } else {
                info_ptr->threadResult = t2;
            }
        } else {
            info_ptr->threadResult = t1;
        }
    } else {
        info_ptr->threadResult = t0;
    }
}

inline void MtNetAchievement::addUser(SceUserServiceUserId user_id) {
    for (s32 i = 0; i < MAX_NUM_USER_INFO; i++) {
        if (!mUserInfoTbl[i].isValid) {
            clearUser(mUserInfoTbl[i]);
            mUserInfoTbl[i].isValid = true;
            mUserInfoTbl[i].sceUserId = user_id;
            mUserInfoTbl[i].state = TrophyState_CreateContext;
            break;
        }
    }
}

inline void MtNetAchievement::clearUser(MtNetAchievement::TrophyUserInfo& info) {
    info.isValid = false;
    info.isRemove = false;
    info.isRequest = false;
    info.sceUserId = -1;
    info.state = TrophyState_None;
    info.npContext = -1;
    info.unlockNum = 0;
    SceNpTrophyFlagArray* __fa = &info.unlockCache;
    SceNpTrophyFlagMask __i;
    for (__i = 0; __i < 4; __i++) {
        __fa->flagBits[__i] = 0;
    }
    info.trophyRequestNum = 0;
    memset(info.trophyRequestTbl, 0, sizeof(info.trophyRequestTbl));
    memset(info.trophyResultTbl, 0, sizeof(info.trophyResultTbl));
    info.threadPtr = nullptr;
    info.threadResult = 0;
}

inline MtNetAchievement::TrophyUserInfo* MtNetAchievement::getUser(SceUserServiceUserId user_id) {
    for (s32 i = 0; i < 4; i++) {
        if (mUserInfoTbl[i].isValid && mUserInfoTbl[i].sceUserId == user_id) {
            return &mUserInfoTbl[i];
        }
    }
    return nullptr;
}

