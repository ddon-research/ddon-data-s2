// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdarg.h>
#include <stdlib.h>
#include "MtNetRequest.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtNetRequest::~MtNetRequest() {
    if (mpPointer[0] != nullptr) {
        mpPointer[0] = nullptr;
    }
    if (mpPointer[1] != nullptr) {
        mpPointer[1] = nullptr;
    }
    if (mpPointer[2] != nullptr) {
        mpPointer[2] = nullptr;
    }
    if (mpPointer[3] != nullptr) {
        mpPointer[3] = nullptr;
    }
    if (mpPointer[4] != nullptr) {
        mpPointer[4] = nullptr;
    }
    if (mpPointer[5] != nullptr) {
        mpPointer[5] = nullptr;
    }
    if (mpPointer[6] != nullptr) {
        mpPointer[6] = nullptr;
    }
    if (mpPointer[7] != nullptr) {
        mpPointer[7] = nullptr;
    }
}

void MtNetRequest::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSequence", &mSequence, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", &mStatus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mArgumentNum", &mArgumentNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPhase", &mPhase, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStartTime", &mStartTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLimitTime", &mLimitTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsAbort", &mIsAbort, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsNeedAnswer", &mIsNeedAnswer, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsFinalize", &mIsFinalize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsReentrant", &mIsReentrant, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsMove", &mIsMove, 0u, 0u);
}

s32 MtNetRequest::getId() const {
    return mId;
}

u32 MtNetRequest::getSequence() const {
    return mSequence;
}

void MtNetRequest::setPhase(s32 phase) {
    mPhase = phase;
}

s32 MtNetRequest::getPhase() const {
    return mPhase;
}

bool MtNetRequest::isAbort(u32 abortPoint) const {
    return mIsAbort;
}

bool MtNetRequest::isNeedAnswer() const {
    return mIsNeedAnswer;
}

void MtNetRequest::clearFatal() {
    this->MtNetObject::clearFatal();
}

void MtNetRequest::setFatal(const MtNetError* err) {
    this->MtNetObject::setFatal(err);
    MtNetError e;
    getFatal(&e);
}

void MtNetRequest::setFatal(s32 no, s32 cause, s32 native) {
    this->MtNetObject::setFatal(no, cause, native);
    MtNetError e;
    getFatal(&e);
}

u32 MtNetRequest::mSequenceValue = 1;

MtNetRequestController::MtNetRequestController() {
    mIsNeedFinalize = false;
    mpReqQueue[7] = nullptr;
    mpReqQueue[6] = nullptr;
    mpReqQueue[5] = nullptr;
    mpReqQueue[4] = nullptr;
    mpReqQueue[3] = nullptr;
    mpReqQueue[2] = nullptr;
    mpReqQueue[1] = nullptr;
    mpReqQueue[0] = nullptr;
    mpListener = nullptr;
}

MtNetRequestController::~MtNetRequestController() {
    lock();
    for (s32 i = 0; i < MAX_NUM_REQUEST; i++) {
        MtNetRequest* req = mpReqQueue[i];
        if (req != nullptr) {
            end(req);
            if (mpReqQueue[i] != nullptr) {
                delete mpReqQueue[i];
                mpReqQueue[i] = nullptr;
            }
        }
    }
    unlock();
}

void MtNetRequestController::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

void MtNetRequestController::move() {
    lock();
    s32 id_list[MAX_NUM_REQUEST] = {};
    for (s32 i = 0; i < MAX_NUM_REQUEST; i++) {
        if (mpListener == nullptr) {
            continue;
        }
        MtNetRequest* req = mpReqQueue[i];
        if (req == nullptr) {
            continue;
        }
        if (!req->isReentrant()) {
            s32 j;
            for (j = 0; j < MAX_NUM_REQUEST; j++) {
                if (id_list[j] == req->getId()) {
                    break;
                }
            }
            if (j < MAX_NUM_REQUEST) {
                continue;
            }
        }
        id_list[i] = req->getId();
        switch (req->getStatus()) {
        case MtNetRequest::STATUS_START:
            if (!mpListener->canMoveRequest(req)) {
                break;
            }
            req->setStatus(MtNetRequest::STATUS_MOVE);
        case MtNetRequest::STATUS_MOVE: {
            const s32 ret = mpListener->moveRequest(req);
            req->setMove();
            if (ret != 0) {
                end(req);
            }
            break;
        }
        case MtNetRequest::STATUS_START_FAIL:
            mpListener->startFailRequest(req);
            end(req);
            break;
        }
    }
    for (s32 i = 0; i < MAX_NUM_REQUEST; i++) {
        if (mpReqQueue[i] != nullptr && mpReqQueue[i]->getStatus() == MtNetRequest::STATUS_END) {
            delete mpReqQueue[i];
            mpReqQueue[i] = nullptr;
        }
    }
    for (s32 i = 0, j = 0; i < MAX_NUM_REQUEST; i++) {
        for (; j < MAX_NUM_REQUEST; j++) {
            if (mpReqQueue[j] != nullptr) {
                break;
            }
        }
        if (j == MAX_NUM_REQUEST) {
            mpReqQueue[i] = nullptr;
        } else {
            mpReqQueue[i] = mpReqQueue[j++];
        }
    }
    unlock();
}

void MtNetRequestController::add(u32* req_seq, s32 req_id, u32 attribute, s32 argc, ...) {
    s32 ridx;
    uintptr arg[MtNetRequest::MAX_NUM_ARGUMENT];
    s32 arg_num;
    MtNetRequest* req = new (16u) MtNetRequest(req_id);
    if (req_seq != nullptr) {
        *req_seq = 0;
    }
    if (req == nullptr) {
        return;
    }
    lock();
    for (ridx = 0; ridx < MAX_NUM_REQUEST; ridx++) {
        if (mpReqQueue[ridx] == nullptr) {
            mpReqQueue[ridx] = req;
            break;
        }
    }
    if (ridx >= MAX_NUM_REQUEST) {
        unlock();
        delete req;
        return;
    }
    arg_num = (argc < MtNetRequest::MAX_NUM_ARGUMENT) ? argc : MtNetRequest::MAX_NUM_ARGUMENT;
    va_list va_ptr;
    va_start(va_ptr, argc);
    for (s32 i = 0; i < arg_num; i++) {
        arg[i] = va_arg(va_ptr, uintptr);
    }
    va_end(va_ptr);
    req->setArgument(arg, arg_num);
    req->setStatus(MtNetRequest::STATUS_START);
    if (attribute & ATTR_NEED_ANSWER) {
        req->setNeedAnswer();
    }
    if (attribute & ATTR_IS_FINALIZE) {
        req->setFinalize();
    }
    if (attribute & ATTR_IS_REENTRANT) {
        req->setReentrant();
    }
    if (mpListener != nullptr) {
        if (mpListener->startRequest(req) < 0) {
            req->setStatus(MtNetRequest::STATUS_START_FAIL);
        }
    }
    if (req_seq != nullptr) {
        *req_seq = req->getSequence();
    }
    unlock();
}

bool MtNetRequestController::isMove(s32 req_id) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        mLockCount = mLockCount + 1;
    }
    s32 i = 0;
    s32 v2_0;
    bool b2_3;
    for (;;) {
        if (mpReqQueue[i] != nullptr) {
            if (mpReqQueue[i]->mId == req_id) {
                if (mpReqQueue[i]->mStatus == 2) {
                    v2_0 = i;
                    b2_3 = true;
                    break;
                }
            }
        }
        if ((i + 1) <= 7) {
            i = i + 1;
        } else {
            v2_0 = i + 1;
            b2_3 = false;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            ::abort();
        }
    }
    return b2_3;
}

void MtNetRequestController::end(MtNetRequest* req) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        if (req != nullptr) {
            req->mStatus = 3;
            if (mpListener != nullptr) {
                mpListener->endRequest(req);
            }
            if (req->mIsMove) {
                if (req->mIsFinalize) {
                    mIsNeedFinalize = false;
                } else {
                    mIsNeedFinalize = true;
                }
            }
            if (mIsThreadSafe) {
                mLockCount = mLockCount - 1;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    ::abort();
                }
            }
        } else {
            if (mIsThreadSafe) {
                mLockCount = t0;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    ::abort();
                }
            }
        }
    } else {
        if (req != nullptr) {
            req->mStatus = 3;
            if (mpListener != nullptr) {
                mpListener->endRequest(req);
            }
            if (req->mIsMove) {
                if (req->mIsFinalize) {
                    mIsNeedFinalize = false;
                } else {
                    mIsNeedFinalize = true;
                }
            }
        }
        if (mIsThreadSafe) {
            mLockCount = mLockCount - 1;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                ::abort();
            }
        }
    }
}

bool MtNetRequestController::isExist() {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        mLockCount = mLockCount + 1;
    }
    s32 i = 0;
    s32 v1_0;
    bool b1_3;
    for (;;) {
        if (mpReqQueue[i] != nullptr) {
            v1_0 = i;
            b1_3 = true;
            break;
        } else {
            if ((i + 1) <= 7) {
                i = i + 1;
            } else {
                v1_0 = i + 1;
                b1_3 = false;
                break;
            }
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            ::abort();
        }
    }
    return b1_3;
}

void MtNetRequestController::abort(u32 req_seq) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) == 0) {
            mLockCount = mLockCount + 1;
        } else {
            ::abort();
            return;
        }
    }
    if (mpReqQueue[0] != nullptr) {
        if (mpReqQueue[0]->mSequence == req_seq) {
            mpReqQueue[0]->mIsAbort = true;
        }
    }
    if (mpReqQueue[1] != nullptr) {
        if (mpReqQueue[1]->mSequence == req_seq) {
            mpReqQueue[1]->mIsAbort = true;
        }
    }
    if (mpReqQueue[2] != nullptr) {
        if (mpReqQueue[2]->mSequence == req_seq) {
            mpReqQueue[2]->mIsAbort = true;
        }
    }
    if (mpReqQueue[3] != nullptr) {
        if (mpReqQueue[3]->mSequence == req_seq) {
            mpReqQueue[3]->mIsAbort = true;
        }
    }
    if (mpReqQueue[4] != nullptr) {
        if (mpReqQueue[4]->mSequence == req_seq) {
            mpReqQueue[4]->mIsAbort = true;
        }
    }
    if (mpReqQueue[5] != nullptr) {
        if (mpReqQueue[5]->mSequence == req_seq) {
            mpReqQueue[5]->mIsAbort = true;
        }
    }
    if (mpReqQueue[6] != nullptr) {
        if (mpReqQueue[6]->mSequence == req_seq) {
            mpReqQueue[6]->mIsAbort = true;
        }
    }
    if (mpReqQueue[7] != nullptr) {
        if (mpReqQueue[7]->mSequence == req_seq) {
            mpReqQueue[7]->mIsAbort = true;
        }
    }
    if (!mIsThreadSafe) {
        return;
    }
    mLockCount = mLockCount - 1;
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    ::abort();
}

inline MtNetRequest::MtNetRequest(s32 id) {
    mId = id;
    mSequence = mSequenceValue++;
    if (mSequence == 0) {
        mSequence = mSequenceValue++;
    }
    reset();
}

inline s32 MtNetRequest::getStatus() const {
    return mStatus;
}

inline bool MtNetRequest::isReentrant() const {
    return mIsReentrant;
}

inline void MtNetRequest::reset() {
    // unproven
    mStatus = STATUS_NONE;
    mArgumentNum = 0;
    __builtin_memset(mpArgument, 0, sizeof(mpArgument));
    mPointerNum = 0;
    __builtin_memset(mpPointer, 0, sizeof(mpPointer));
    mPhase = 0;
    mStartTime = 0;
    mLimitTime = 0;
    mIsAbort = false;
    mIsNeedAnswer = false;
    mIsFinalize = false;
    mIsReentrant = false;
    mIsMove = false;
}

inline void MtNetRequest::setArgument(uintptr* arg, s32 num) {
    // unproven
    mArgumentNum = num;
    for (s32 i = 0; i < mArgumentNum; i++) {
        mpArgument[i] = arg[i];
    }
}

inline void MtNetRequest::setFinalize() {
    mIsFinalize = true;
}

inline void MtNetRequest::setMove() {
    mIsMove = true;
}

inline void MtNetRequest::setNeedAnswer() {
    mIsNeedAnswer = true;
}

inline void MtNetRequest::setReentrant() {
    mIsReentrant = true;
}

inline void MtNetRequest::setStatus(s32 status) {
    mStatus = status;
}

