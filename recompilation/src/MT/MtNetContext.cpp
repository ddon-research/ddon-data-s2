// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetContext.h"
#include "MtNetCore.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#include "MtNetSession.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtNetContext::MtNetContext(s32 user_index) {
    if (MtNetCore::getInstance() != nullptr) {
        MtNetCore::getInstance()->addDependency(this);
        MtNetCore::getInstance()->addContext(this);
    }
    memset(mpDependObject, 0, sizeof(mpDependObject));
    mRequestController.addListener(this);
    mpListener = nullptr;
    mIsNeedFinalize = false;
    mIsDestructor = false;
    mUserIndex = user_index;
    MtNetServiceError::getInstance()->addTarget(this);
}

MtNetContext::~MtNetContext() {
    lock();
    if (mpListener != nullptr) {
        mpListener->onNtcDestruct();
    }
    for (s32 i = 0; i < MAX_NUM_DEPEND_OBJECT; i++) {
        if (mpDependObject[i] != nullptr) {
            mpDependObject[i] = nullptr;
        }
    }
    unlock();
    if (MtNetCore::getInstance() != nullptr) {
        MtNetCore::getInstance()->removeContext(this);
        MtNetCore::getInstance()->removeDependency(this);
    }
}

void MtNetContext::addDependency(MtNetObject* obj) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        mLockCount = mLockCount + 1;
    }
    MtNetObject* * p0_0 = &mpDependObject[0];
    for (s32 i = 0; i <= 3; p0_0 += 1, i += 1) {
        if ((*p0_0) == nullptr) {
            *p0_0 = obj;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void MtNetContext::removeDependency(MtNetObject* obj) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        mLockCount = mLockCount + 1;
    }
    MtNetObject* * p0_0 = &mpDependObject[0];
    for (s32 i = 0; i <= 3; p0_0 += 1, i += 1) {
        if (obj == (*p0_0)) {
            *p0_0 = nullptr;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void MtNetContext::addListener(MtNetContext::Listener* listener) {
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

void MtNetContext::reqStart(u32* req_seq, s32 sign_in_level) {
    mRequestController.add(req_seq, 257, 1u, 1, static_cast<unsigned int>(sign_in_level));
}

void MtNetContext::reqFinalize(u32* req_seq) {
    (MtNetServiceError::mpInstance)->MtNetServiceError::removeTarget(static_cast<const void*>(this));
    mRequestController.add(req_seq, 258, 3u, 0);
}

void MtNetContext::beginDestruct() {
    mIsDestructor = true;
    if (mRequestController.isExist()) {
        setFatal(-2147483626, 0, static_cast<s32>(-2147483648));
        if (mRequestController.isExist()) {
            for (;;) {
                (MtNetCore::mpInstance)->MtNetCore::move();
                move();
                sceKernelUsleep(17000u);
                if (!mRequestController.isExist()) {
                    break;
                }
            }
        }
    }
    (MtNetServiceError::mpInstance)->MtNetServiceError::removeTarget(static_cast<const void*>(this));
    if (mIsNeedFinalize) {
        mRequestController.add(static_cast<u32*>(nullptr), 258, 2u, 0);
        if (mRequestController.isExist()) {
            for (;;) {
                (MtNetCore::mpInstance)->MtNetCore::move();
                move();
                sceKernelUsleep(17000u);
                if (!mRequestController.isExist()) {
                    break;
                }
            }
        }
    }
}

void MtNetContext::beginMove() {
    if ((MtNetCore::mpInstance) != nullptr) {
        if ((MtNetCore::mpInstance)->isFatal()) {
            if (!isFatal()) {
                MtNetError err;
                (MtNetCore::mpInstance)->getFatal(&err);
                setFatal(&err);
            }
        }
    } else {
        if (!isFatal()) {
            setFatal(-2147483624, 0, static_cast<s32>(-2147483648));
        }
    }
    mRequestController.move();
}

void MtNetContext::endMove() {
}

void MtNetContext::cbNtcSignInChange(s32 sign_in_level, MtNetError* net_err) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        if (mpListener != nullptr) {
            if (!isFatal()) {
                mpListener->onNtcSignInChange(sign_in_level, net_err);
            }
            if (mIsThreadSafe) {
                mLockCount = mLockCount - 1;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mIsThreadSafe) {
                mLockCount = t0;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mpListener != nullptr) {
            if (!isFatal()) {
                mpListener->onNtcSignInChange(sign_in_level, net_err);
            }
        }
        if (mIsThreadSafe) {
            mLockCount = mLockCount - 1;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void MtNetContext::cbNtcFriendListChange(MtNetFriendList* friend_list) {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        if (mpListener != nullptr) {
            if (!isFatal()) {
                mpListener->onNtcFriendListChange(friend_list);
            }
            if (mIsThreadSafe) {
                mLockCount = mLockCount - 1;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mIsThreadSafe) {
                mLockCount = t0;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mpListener != nullptr) {
            if (!isFatal()) {
                mpListener->onNtcFriendListChange(friend_list);
            }
        }
        if (mIsThreadSafe) {
            mLockCount = mLockCount - 1;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void MtNetContext::cbNtcInviteAccept() {
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        if (mpListener != nullptr) {
            if (!isFatal()) {
                mpListener->onNtcInviteAccept();
            }
            if (mIsThreadSafe) {
                mLockCount = mLockCount - 1;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mIsThreadSafe) {
                mLockCount = t0;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        if (mpListener != nullptr) {
            if (!isFatal()) {
                mpListener->onNtcInviteAccept();
            }
        }
        if (mIsThreadSafe) {
            mLockCount = mLockCount - 1;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void MtNetContext::cbNtcInviteAcceptSucceed(MtNetSessionInfo* info) {
    if (mIsThreadSafe) {
        mCS.lock();
        mLockCount++;
    }
    if (mpListener != nullptr && !isFatal()) {
        mpListener->onNtcInviteAcceptSucceed(info);
    }
    if (mIsThreadSafe) {
        mLockCount--;
        mCS.unlock();
    }
}

void MtNetContext::cbAnsStartSucceed(MtNetRequest* req, s32 sign_in_level) {
    if (req->isNeedAnswer()) {
        lock();
        if (mpListener != nullptr) {
            if (isFatal()) {
                u32 sqn = req->getSequence();
                MtNetError argerr;
                getFatal(&argerr);
                mpListener->onAnsStartFail(sqn, &argerr);
            } else {
                mpListener->onAnsStartSucceed(req->getSequence(), sign_in_level);
            }
        }
        unlock();
    }
}

void MtNetContext::cbAnsStartFail(MtNetRequest* req, MtNetError* net_err) {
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
            mpListener->onAnsStartFail(req->getSequence(), &argerr);
        }
        unlock();
    }
}

void MtNetContext::cbAnsFinalize(MtNetRequest* req) {
    // Approximate from the ELF
    if (!req->isNeedAnswer()) {
        return;
    }
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        Listener* t1 = mpListener;
        if (t1 != nullptr) {
            t1->onAnsFinalize(req->getSequence());
            if (mIsThreadSafe) {
                mLockCount = mLockCount - 1;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (mIsThreadSafe) {
                mLockCount = t0;
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
    } else {
        Listener* t1 = mpListener;
        if (t1 != nullptr) {
            t1->onAnsFinalize(req->getSequence());
        }
        if (mIsThreadSafe) {
            mLockCount = mLockCount - 1;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

bool MtNetContext::canMoveRequest(MtNetRequest* req) {
    s32 t0 = req->getId();
    if (t0 == 258) {
        if (mRequestController.isMove(257)) {
            return false;
        }
    } else {
        if (t0 == 257) {
            if (mRequestController.isMove(258)) {
                return false;
            }
        }
    }
    return true;
}

s32 MtNetContext::startRequest(MtNetRequest* req) {
    if (req != nullptr) {
        if ((MtNetCore::mpInstance) == nullptr) {
            if (!isFatal()) {
                setFatal(-2147483624, 0, static_cast<s32>(-2147483648));
            }
        }
        if (isFatal()) {
            MtNetError err;
            getFatal(&err);
            req->setFatal(&err);
            if (req->getId() != 257) {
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

s32 MtNetContext::moveRequest(MtNetRequest* req) {
    if (req != nullptr) {
        s32 t0 = req->getId();
        if (t0 == 258) {
            return moveFinalize(req);
        } else {
            if (t0 == 257) {
                return moveStart(req);
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

void MtNetContext::endRequest(MtNetRequest* req) {
    if (req == nullptr) {
        return;
    }
    req->getId();
    if (req->getId() == 258) {
        mIsNeedFinalize = false;
    } else {
        mIsNeedFinalize = true;
    }
}

void MtNetContext::startFailRequest(MtNetRequest* req) {
    MtNetError err;
    req->getFatal(&err);
    if (req->getId() != 257) {
        return;
    }
    cbAnsStartFail(req, &err);
}

