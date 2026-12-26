// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "nNetworkRoute.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetP2p.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetwork::Route::getDTI() const {
    return nNetwork::Route::DTI;
}

nNetwork::Route::Route() {
    clear();
}

nNetwork::Route::~Route() {
}

void nNetwork::Route::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mPeerId", &mPeerId, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mMemberIndex", &mMemberIndex, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSendSequence", &mSendSequence, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSendElapse", &mSendElapse, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SendInterval", &mSendRate.mIval, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SendRate", &mSendRate.mRate, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRecvSequence", &mRecvSequence, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRecvElapse", &mRecvElapse, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "RecvInterval", &mRecvRate.mIval, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "RecvRate", &mRecvRate.mRate, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "RttQ3", &mRtt.mRttQ3, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Rtt", &mRtt.mRtt, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Iqr", &mRtt.mIqr, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "RecvLoss", &mRecvLoss.mLoss, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "SendLoss", &mSendLoss.mLoss, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "BaseLoss", &mSendLoss.mBase, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mQueueDelay", &mQueueDelay, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBandwidth", &mBandwidth, 0u, 0u);
}

void nNetwork::Route::clear() {
    memset(&mFatal, 0, sizeof(mFatal));
    mFatalElapse = 0;
    mUniqueId.clear();
    memset(&mConnectInfo, 0, sizeof(mConnectInfo));
    mReqSession = 0;
    mReqPeer = 0;
    mPeerId = -1;
    mMemberIndex = -1;
    mRouteKey = 0;
    mPeerSendElapse = 0;
    mPeerRecvElapse = 0;
    mPeerAckElapse = 0;
    mLinkStateWait = 0;
    mHealthCheckWait = 0;
    mSearchTime = 0;
    mConnectTime = 0;
    mPeerEnable = false;
    mActive = false;
    mReady = false;
    mAbort = false;
    memset(mInitConfig, 0, sizeof(mInitConfig));
    mDirectIndex = -1;
    mRecvHop = 0;
    mSendRate.clear();
    mRecvRate.clear();
    mSendElapse = 0;
    mRecvElapse = 0;
    mSendSequence = 1;
    mRecvSequence = 0;
    mBroadcastSequence = 0;
    mSendCount = 0;
    mSendLastSeq = 1;
    mRecvCount = 0;
    mRecvLastSeq = 0;
    mRtt.clear();
    memset(&mRecvLoss, 0, sizeof(mRecvLoss));
    memset(&mSendLoss, 0, sizeof(mSendLoss));
    mQueueDelay = 0;
    mQueueDelayNext = 0;
    mBandwidth = 65536;
    mUtilization = 0.0f;
    mPriority = 0;
    mRecoveryTime = 0;
    mMtu = 512;
    mIncWait = 0;
    mDecWait = 0;
    mDecLevel = 0;
    mSendWait = 0;
    mUpdateWait = 0;
    mSendTotal = 0;
}

void nNetwork::Route::init(u32 req_seq, const MtNetUniqueId* uniq_id, const MtNetP2pConnectInfo* con_info) {
    mReqSession = req_seq;
    mUniqueId = *uniq_id;
    mConnectInfo = *con_info;
}

void nNetwork::Route::update(u32 delta) {
    mSendRate.update(delta);
    mRecvRate.update(delta);
    mUpdateWait -= delta;
    if (mUpdateWait < 0) {
        mSendCount = mSendSequence - mSendLastSeq;
        mSendLastSeq = mSendSequence;
        mRtt.update();
        mRecvLoss.update();
        mSendLoss.update();
        mUtilization = mSendTotal / 1000.0f / mBandwidth;
        mUpdateWait = 1000;
        mSendTotal = 0;
    }
    mQueueDelay = mQueueDelayNext;
    mQueueDelayNext = 0;
    mDecWait -= delta;
    mIncWait -= delta;
    mSendWait -= mBandwidth * delta;
    mLinkStateWait -= delta;
    mHealthCheckWait -= delta;
    mSendElapse += delta;
    mRecvElapse += delta;
    mPeerSendElapse += delta;
    mPeerRecvElapse += delta;
    mPeerAckElapse += delta;
    if (isFatal()) {
        mFatalElapse += delta;
    }
}

void nNetwork::Route::registerPeerId(s32 peer_id) {
    mPeerId = peer_id;
    mReqPeer = 0;
    mPeerEnable = true;
    mAbort = false;
    mPeerRecvElapse = 0;
}

void nNetwork::Route::clearPeerId() {
    mPeerId = -1;
    mReqPeer = 0;
    mPeerEnable = false;
    mAbort = false;
}

void nNetwork::Route::recQueueDelay(u32 delay) {
    if (mQueueDelayNext < delay) {
        mQueueDelayNext = delay;
    }
}

void nNetwork::Route::activate() {
    mActive = true;
}

void nNetwork::Route::recSend(u32 length) {
    mSendRate.mTotalLength = length + mSendRate.mTotalLength;
    mSendRate.mTotalCount = mSendRate.mTotalCount + 1u;
    u32 t0 = mSendRate.mHead;
    mSendRate.mRecord[t0].mTotal = length + mSendRate.mRecord[t0].mTotal;
    mSendRate.mRecord[t0].mCount = mSendRate.mRecord[t0].mCount + 1u;
    mSendElapse = 0;
    mPriority = length + mPriority;
    mReady = false;
}

void nNetwork::Route::recRecv(u32 seq, u32 length, u32 hop) {
    if (mRecvHop != hop) {
        mRecvLoss.clear();
        mRecvLoss.mBase = seq;
    }
    mRecvRate.record(length);
    mRecvLoss.record(seq);
    mRecvElapse = 0;
    mRecvHop = hop;
    mRecvCount++;
}

void nNetwork::Route::ready() {
    if (mReady) {
        return;
    }
    mReady = true;
    if (mRecoveryTime != 0) {
        mRecoveryTime = (mSendElapse + (mRecoveryTime * 15u)) >> 4;
    } else {
        mRecoveryTime = mSendElapse;
    }
}

void nNetwork::Route::recPeerSend(u32 length) {
    if (mSendWait < -static_cast<s32>(mBandwidth * 16)) {
        mSendWait = -static_cast<s32>(mBandwidth * 16);
    }
    mSendWait += length * 8192;
    mSendTotal += length * 8192;
    mPeerSendElapse = 0;
}

void nNetwork::Route::setFatal(const MtNetError& err) {
    if (mFatal.mNo != 0) {
        return;
    }
    mFatal = err;
}

inline nNetwork::Route::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Route::MyDTI nNetwork::Route::DTI("nNetwork::Route", &::MtObject::DTI, 872ul, 0u, 0u);

MtObject* nNetwork::Route::MyDTI::newInstance() const {
    return new (16u) Route;
}

inline void* nNetwork::Route::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::Route::DTI)->memAlloc(sz, align, ::nNetwork::Route::DTI.getID());
}

