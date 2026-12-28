// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkSessionDriver.h"
#include "../MT/MtDTI.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cRemoteCall.h"
#include "nNetworkCallback.h"
#include "nNetworkConnect.h"
#include "nNetworkDatabase.h"
#include "nNetworkMatch.h"
#include "nNetworkMember.h"
#include "nNetworkRemoteCalls.h"
#include "nNetworkSession.h"
#include "nNetworkTagChecker.h"
#include "nNetworkUtil.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::SessionDriver::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::SessionDriver::MyDTI nNetwork::SessionDriver::DTI("nNetwork::SessionDriver", &::MtObject::DTI, 1744ul, 0u, 0u);

MtObject* nNetwork::SessionDriver::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::SessionDriver;
}

nNetwork::SessionDriver::SessionDriver() : mBinaryPtr(mBinary) {
    mpDriver = nullptr;
    mState = 0;
    mDrop = false;
    mFinal = false;
    mCanHost = true;
    mCanHostOld = true;
    mCoreSeq = 0;
    mSelfSeq = 0;
    mJoinNumMax = 8;
    mPrivateNumMax = 4;
    mSearchNumMax = 8;
    mSearchOption = 0;
    memset(&mKeyList, 0, sizeof(mKeyList));
    memset(&mBinary, 0, sizeof(mBinary));
    memset(&mKeyFilterList, 0, sizeof(mKeyFilterList));
    memset(&mJoinInfo, 0, sizeof(mJoinInfo));
    mKeyListPtr.init(mKeyList);
    mKeyFilterListPtr.init(mKeyFilterList);
    mJoinInfoPtr.init(mJoinInfo);
}

nNetwork::SessionDriver::~SessionDriver() {
}

void nNetwork::SessionDriver::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mState", &mState, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCanHost", &mCanHost, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpDriver", reinterpret_cast<MtObject* *>(&mpDriver), 6u, 0u);
}

MtUI* nNetwork::SessionDriver::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::SessionDriver::setup(nNetwork::Session* parent) {
    mpParent = parent;
    mReceiver.mpObject = static_cast<MtObject*>(this);
    mReceiver.mpCallback = &::nNetwork::SessionDriver::receiveCore;
    parent->mCallback.set(1, static_cast<nNetwork::ReceiverBase*>(&mReceiver), false, true);
}

void nNetwork::SessionDriver::receiveCore(s32 route_index, const void* pbuf, u32 length) {
    mpDriver->onNtcP2pReceive(route_index, pbuf, static_cast<s32>(length));
}

void nNetwork::SessionDriver::removeDriver() {
    if (mpDriver != nullptr) {
        delete mpDriver;
        mpDriver = nullptr;
    }
    mDrop = false;
    mFinal = false;
    mState = 0;
}

void nNetwork::SessionDriver::move() {
    if (mpDriver != nullptr) {
        if (mCanHost != mCanHostOld) {
            mpDriver->canHost(mCanHost);
            mCanHostOld = mCanHost;
        }
        mpDriver->move();
    }
    if (mState == Session::STATE_FINAL) {
        if (mFinalTime != 0) {
            if (mFinalTime <= MtNetTime::mInstance.getTotalTime() && mFinalCount <= 0) {
                mpDriver->reqFinalize(&mCoreSeq);
                mFinalTime = 0;
                mFinal = true;
            }
            --mFinalCount;
        }
        if (mpParent->mpConnect->tryFinal() && mFinalTime == 0 && !mFinal && !mDrop) {
            mpParent->removeDriver();
        }
    }
}

bool nNetwork::SessionDriver::tryFinal() {
    if (mpDriver == nullptr) {
        return false;
    }
    if (mState == 6) {
        return false;
    }
    mFinalTime = MtNetTime::mInstance.getTotalTime();
    mFinalCount = 0;
    if (mpParent->mpDatabase->mSessionInfo.mSlotNum.mTotalUse >= 2) {
        nNetwork::RpcNetSystem_Leave rpc;
        mpParent->sendMessage(192, rpc);
        mFinalTime += 200;
        mFinalCount = 10;
    }
    mpParent->mpDatabase->mAttribute &= ~1u;
    mState = 6;
    return true;
}

void nNetwork::SessionDriver::onNtcDestruct() {
}

void nNetwork::SessionDriver::onNtcFinalize() {
    mDrop = false;
}

void nNetwork::SessionDriver::onNtcDrop(MtNetError* err) {
    mDrop = true;
    mFinal = false;
    mFinalTime = 0;
    mFinalCount = 0;
    mpParent->mpDatabase->mAttribute = mpParent->mpDatabase->mAttribute & 0xFFFFFFFEu;
    mpParent->onDrop(err);
    mState = 6;
}

void nNetwork::SessionDriver::onNtcMemberJoin(s32 index, MtNetSession::Member* member) {
    mpParent->mpDatabase->setMemberData(index, member);
    mpParent->mpDatabase->updateSessionInfo(mpDriver, false, false);
    mpParent->mpMatch->onJoinMember(index, member);
    mpParent->updateMute(index);
    mpParent->onJoinMember(index, member);
}

void nNetwork::SessionDriver::onNtcMemberLeave(s32 index, MtNetSession::Member* member) {
    if (mpParent->mpDatabase->mSelfIndex != index) {
        mpParent->mTagChecker.onLeaveMember(index, member);
        mpParent->onLeaveMember(index, member);
        nNetwork::Connect* t0 = mpParent->mpConnect;
        t0->removeRoute((::sNetwork::mpInstance)->::sNetwork::getSessionDatabase()->mMemberList[index].mRouteIndex, static_cast<MtNetError*>(nullptr));
        mpParent->mpDatabase->deleteMemberData(index, member);
        mpParent->mpDatabase->updateSessionInfo(mpDriver, false, false);
    }
}

void nNetwork::SessionDriver::onNtcHostChange(s32 index, MtNetSession::Member* member) {
    mpParent->mpDatabase->changeHostIndex(index, member);
    mpParent->mpDatabase->updateSessionInfo(mpDriver, false, false);
    mpParent->mpMatch->onHostMemberChange(index, member);
    mpParent->updateUniqueId();
    mpParent->onHostMemberChange(index, member);
}

void nNetwork::SessionDriver::onNtcLockChange(bool is_lock) {
    mpParent->mpDatabase->mAttribute = !is_lock ? (mpParent->mpDatabase->mAttribute & 0xFFFFFFFDu) : (mpParent->mpDatabase->mAttribute | 2u);
}

void nNetwork::SessionDriver::onNtcGetSearchResult(MtNetSession::SearchResultList* result) {
    mpParent->mpDatabase->setSearchResult(result);
    mpParent->onSearchResult(result);
}

void nNetwork::SessionDriver::onNtcGetBinary(s32 index, MtNetSessionInfo::Binary* binary) {
    mpParent->mpDatabase->setBinary(index, binary);
}

void nNetwork::SessionDriver::onNtcGetPing(s32 index, MtNetSession::Ping* ping) {
    mpParent->mpDatabase->setPing(index, ping);
}

void nNetwork::SessionDriver::onReqP2pConnect(u32* req_seq, const MtNetUniqueId* uniq_id, const MtNetP2pConnectInfo* con_info) {
    mSelfSeq = mSelfSeq + 1u;
    *req_seq = mSelfSeq;
    mpParent->updateUniqueId();
    mpParent->mpConnect->createRoute(*req_seq, uniq_id, con_info, static_cast<s32*>(nullptr));
}

void nNetwork::SessionDriver::onReqP2pConnect(u32* req_seq, const MtNetUniqueId* uniq_id, const MtNetP2pConnectInfo* con_info, s32* connect_id) {
    mSelfSeq = mSelfSeq + 1u;
    *req_seq = mSelfSeq;
    mpParent->updateUniqueId();
    mpParent->mpConnect->createRoute(*req_seq, uniq_id, con_info, connect_id);
}

void nNetwork::SessionDriver::onNtcP2pSend(s32 route_index, const void* data_ptr, s32 data_size) {
    mpParent->put(data_ptr, data_size, route_index, 0x30030u, 1u);
}

void nNetwork::SessionDriver::onNtcP2pRemove(s32 route_index) {
    mpParent->mpConnect->removeRoute(route_index, static_cast<MtNetError*>(nullptr));
}

void nNetwork::SessionDriver::onAnsCreateSucceed(u32 req_seq, s32 index, MtNetSession::Member* member, MtNetSessionInfo* info) {
    mpParent->mpDatabase->mAttribute = mpParent->mpDatabase->mAttribute | 1u;
    mpParent->mpDatabase->setSelfData(index, member);
    mpParent->mpDatabase->updateSessionInfo(mpDriver, true, false);
    mpParent->updateMute(index);
    if (mState == 3) {
        mState = 2;
    }
    mpParent->onCreateComplete(true, static_cast<MtNetError*>(nullptr));
    mpParent->onJoinMember(index, member);
}

void nNetwork::SessionDriver::onAnsCreateFail(u32 req_seq, MtNetError* err) {
    if (mState == 3) {
        mState = 1;
    }
    mpParent->onCreateComplete(false, err);
}

void nNetwork::SessionDriver::onAnsSearchSucceed(u32 req_seq) {
    if (mState == 4) {
        if ((mpParent->mpDatabase->mAttribute & 1u) != 0) {
            mState = 2;
        } else {
            mState = 1;
        }
    }
    mpParent->onSearchComplete(true, static_cast<MtNetError*>(nullptr));
}

void nNetwork::SessionDriver::onAnsSearchFail(u32 req_seq, MtNetError* err) {
    if (mState == 4) {
        if ((mpParent->mpDatabase->mAttribute & 1u) != 0) {
            mState = 2;
        } else {
            mState = 1;
        }
    }
    mpParent->onSearchComplete(false, err);
}

void nNetwork::SessionDriver::onAnsJoinSucceed(u32 req_seq, s32 index, MtNetSession::Member* member, MtNetSessionInfo* info) {
    mpDriver->canHost(mCanHost);
    mCanHostOld = mCanHost;
    mpParent->mpDatabase->mAttribute = mpParent->mpDatabase->mAttribute | 1u;
    mpParent->mpDatabase->setSelfData(index, member);
    mpParent->mpDatabase->updateSessionInfo(mpDriver, true, false);
    mpParent->updateMute(index);
    if (mState == 5) {
        mState = 2;
    }
    mpParent->onJoinComplete(true, static_cast<MtNetError*>(nullptr));
    mpParent->onJoinMember(index, member);
}

void nNetwork::SessionDriver::onAnsJoinFail(u32 req_seq, MtNetError* err) {
    mpParent->mpConnect->removeRouteAll();
    if (mState == 5) {
        mState = 1;
    }
    mpParent->onJoinComplete(false, err);
}

void nNetwork::SessionDriver::onAnsFinalize(u32 req_seq) {
    mFinal = false;
}

void nNetwork::SessionDriver::onAnsLockSucceed(u32 req_seq, bool is_lock) {
    mpParent->mpDatabase->mAttribute = !is_lock ? (mpParent->mpDatabase->mAttribute & 0xFFFFFFFDu) : (mpParent->mpDatabase->mAttribute | 2u);
    if (static_cast<unsigned int>(mState - 9) <= 1) {
        mState = 2;
    }
    mpParent->onLockComplete(true, is_lock, static_cast<MtNetError*>(nullptr));
}

void nNetwork::SessionDriver::onAnsLockFail(u32 req_seq, MtNetError* err) {
    if (static_cast<unsigned int>(mState - 9) <= 1) {
        mState = 2;
    }
    mpParent->onLockComplete(false, static_cast<bool>((mpParent->mpDatabase->mAttribute & 2u) >> 1), err);
}

void nNetwork::SessionDriver::onAnsInvite(u32 req_seq) {
    if (mState == 11) {
        mState = 2;
    }
    mpParent->onInviteComplete();
}

void nNetwork::SessionDriver::onAnsStart(u32 req_seq) {
    mpParent->mpDatabase->mAttribute = mpParent->mpDatabase->mAttribute | 4u;
    if (mState == 7) {
        mState = 2;
    }
    mpParent->onGameStart();
}

void nNetwork::SessionDriver::onAnsEnd(u32 req_seq) {
    mpParent->mpDatabase->mAttribute = mpParent->mpDatabase->mAttribute & 0xFFFFFFFBu;
    if (mState == 8) {
        mState = 2;
    }
    mpParent->onGameEnd();
}

bool nNetwork::SessionDriver::tryAbort() {
    if (mpDriver != nullptr) {
        if (mCoreSeq != 0) {
            mpDriver->abortRequest(mCoreSeq);
            return true;
        }
    }
    return false;
}

const MtDTI& nNetwork::SessionDriver::getDTI() const {
    return nNetwork::SessionDriver::DTI;
}

template void nNetwork::Receiver<nNetwork::SessionDriver>::receive(int, const void*, unsigned int);

