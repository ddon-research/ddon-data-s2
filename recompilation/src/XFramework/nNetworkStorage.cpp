// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkStorage.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetStorage2.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetwork::Storage::getDTI() const {
    return nNetwork::Storage::DTI;
}

void* nNetwork::Storage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::Storage::DTI)->memAlloc(sz, align, ::nNetwork::Storage::DTI.mID);
}

nNetwork::Storage::Storage() {
    for (u32 i = 0; i < 8; ++i) {
        mCloser[i].mpStorage = nullptr;
        mCloser[i].mFinal = false;
        mCloser[i].mDrop = false;
    }
    mOption = 0;
    mUserIndex = 0;
    mService = 0;
    mUnlinkComplete = false;
    mListComplete = false;
    mReadComplete = false;
    mWriteComplete = false;
    mCloseComplete = false;
    mDrop = false;
    mFinal = false;
    mClose = false;
    mLastError.mNative = 0;
    mLastError.mNo = 0;
    mLastError.mCause = 0;
    mpList = nullptr;
    mpStorage = nullptr;
    mReqOpen = 0;
    mReqSeq = 0;
    mState = 0;
    mDataLength = 0;
    mpContext = nullptr;
}

nNetwork::Storage::~Storage() {
    if (mpStorage != nullptr) {
        mpStorage->removeListener(this);
        if (mpStorage != nullptr) {
            delete mpStorage;
            mpStorage = nullptr;
        }
    }
    for (u32 i = 0; i < FINAL_SIZE; ++i) {
        if (mCloser[i].mpStorage != nullptr) {
            delete mCloser[i].mpStorage;
            mCloser[i].mpStorage = nullptr;
        }
    }
}

void nNetwork::Storage::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mState", &mState, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUserIndex", &mUserIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mService", &mService, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mOption", &mOption, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "close", static_cast<MT_MFUNC>(&::nNetwork::Storage::close), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "abort", static_cast<MT_MFUNC>(&::nNetwork::Storage::abort), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpStorage", reinterpret_cast<MtObject* *>(&mpStorage), 2u, 0u);
}

MtUI* nNetwork::Storage::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::Storage::move() {
    mUnlinkComplete = false;
    mListComplete = false;
    mReadComplete = false;
    mWriteComplete = false;
    mCloseComplete = false;
    if (mpStorage != nullptr) {
        mpStorage->move();
        if (mClose && mReqSeq == 0) {
            removeDriver();
        }
    }
    for (u32 i = 0; i < 8; i++) {
        if (mCloser[i].mpStorage == nullptr) {
            continue;
        }
        mCloser[i].mpStorage->move();
        if (mCloser[i].mFinal) {
            continue;
        }
        if (mCloser[i].mDrop) {
            continue;
        }
        if (mCloser[i].mpStorage != nullptr) {
            delete mCloser[i].mpStorage;
            mCloser[i].mpStorage = nullptr;
        }
    }
}

void nNetwork::Storage::close() {
    removeDriver();
}

void nNetwork::Storage::abort() {
    if (mReqOpen != 0) {
        mpStorage->abortRequest(mReqOpen);
    }
    if (mReqSeq == 0) {
        return;
    }
    mpStorage->abortRequest(mReqSeq);
}

bool nNetwork::Storage::autoFinal(MtNetContext* pcon) {
    u32 i;
    if (pcon == mpContext) {
        mClose = true;
        return false;
    } else {
        i = 0;
    }
    bool b2_0;
    for (;;) {
        if (mCloser[i].mpStorage != nullptr) {
            if (pcon == mCloser[i].mpContext) {
                return false;
            }
        }
        if ((i + 1u) <= 7u) {
            i += 1u;
        } else {
            b2_0 = true;
            break;
        }
    }
    return b2_0;
}

void nNetwork::Storage::removeDriver() {
    if (mpStorage != nullptr) {
        bool close = true;
        if (mReqSeq == 0) {
            for (u32 i = 0; i < FINAL_SIZE; ++i) {
                if (mCloser[i].mpStorage == nullptr) {
                    mpStorage->removeListener(this);
                    mpStorage->addListener(&mCloser[i]);
                    mCloser[i].mpStorage = mpStorage;
                    mCloser[i].mpContext = mpContext;
                    mCloser[i].mFinal = mFinal;
                    mCloser[i].mDrop = mDrop;
                    if (mCloser[i].mFinal) {
                        mCloser[i].mpStorage->reqFinalize(nullptr);
                    }
                    close = false;
                    break;
                }
            }
        }
        if (close) {
            mpStorage->removeListener(this);
            if (mpStorage != nullptr) {
                delete mpStorage;
                mpStorage = nullptr;
            }
        }
        mpContext = nullptr;
        mpStorage = nullptr;
        mReqOpen = 0;
        mReqSeq = 0;
        mDrop = false;
        mFinal = false;
        mClose = false;
        mCloseComplete = true;
        mState = STATE_CLOSED;
    }
}

void nNetwork::Storage::onNtcDestruct() {
}

void nNetwork::Storage::onNtcFinalize() {
    mDrop = false;
}

void nNetwork::Storage::onNtcDrop(MtNetError* net_err) {
    mDrop = true;
    mFinal = false;
    mClose = true;
    if (mLastError.mNo != 0) {
        return;
    }
    mLastError = *net_err;
}

void nNetwork::Storage::onAnsGetListSucceed(u32 req_seq, MtNetStorageList* storage_list) {
    mReqSeq = 0;
    *mpList = *storage_list;
    mListComplete = true;
    mState = 0;
}

void nNetwork::Storage::onAnsGetListFail(u32 req_seq, MtNetError* net_err) {
    mReqSeq = 0;
    mListComplete = true;
    if (mLastError.mNo == 0) {
        mLastError = *net_err;
    }
    mState = 0;
}

void nNetwork::Storage::onAnsUnlinkSucceed(u32 req_seq) {
    mReqSeq = 0;
    mUnlinkComplete = true;
    mState = 0;
}

void nNetwork::Storage::onAnsUnlinkFail(u32 req_seq, MtNetError* net_err) {
    mReqSeq = 0;
    mUnlinkComplete = true;
    if (mLastError.mNo == 0) {
        mLastError = *net_err;
    }
    mState = 0;
}

void nNetwork::Storage::onAnsOpenSucceed(u32 req_seq) {
    mReqOpen = 0;
}

void nNetwork::Storage::onAnsOpenFail(u32 req_seq, MtNetError* net_err) {
    mReqOpen = 0;
    if (mLastError.mNo != 0) {
        return;
    }
    mLastError = *net_err;
}

void nNetwork::Storage::onAnsFinalize(u32 req_seq) {
}

void nNetwork::Storage::onAnsWriteSucceed(u32 req_seq) {
    mReqSeq = 0;
    mWriteComplete = true;
    mState = 1;
}

void nNetwork::Storage::onAnsWriteFail(u32 req_seq, MtNetError* net_err) {
    mReqSeq = 0;
    mWriteComplete = true;
    mClose = true;
    if (mLastError.mNo != 0) {
        return;
    }
    mLastError = *net_err;
}

void nNetwork::Storage::onAnsReadSucceed(u32 req_seq, s32 data_size) {
    mReqSeq = 0;
    mDataLength = static_cast<u32>(data_size);
    mReadComplete = true;
    mState = 1;
}

void nNetwork::Storage::onAnsReadFail(u32 req_seq, MtNetError* net_err) {
    mReqSeq = 0;
    mReadComplete = true;
    mClose = true;
    if (mLastError.mNo != 0) {
        return;
    }
    mLastError = *net_err;
}

inline nNetwork::Storage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Storage::MyDTI nNetwork::Storage::DTI("nNetwork::Storage", &::MtObject::DTI, 352ul, 0u, 0u);

MtObject* nNetwork::Storage::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Storage;
}

void nNetwork::Storage::Closer::onAnsFinalize(u32 req_seq) {
    mFinal = false;
}

void nNetwork::Storage::Closer::onNtcFinalize() {
    mDrop = false;
}

void nNetwork::Storage::Closer::onNtcDrop(MtNetError* net_err) {
    mDrop = true;
}

