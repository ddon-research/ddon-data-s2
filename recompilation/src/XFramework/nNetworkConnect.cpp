// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkConnect.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetP2p.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cRemoteCall.h"
#include "nNetworkCallback.h"
#include "nNetworkDatabase.h"
#include "nNetworkRemoteCalls.h"
#include "nNetworkRoute.h"
#include "nNetworkSession.h"
#include "nNetworkTransport.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::Connect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Connect::MyDTI nNetwork::Connect::DTI("nNetwork::Connect", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* nNetwork::Connect::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Connect;
}

void* nNetwork::Connect::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::Connect::DTI)->memAlloc(sz, align, ::nNetwork::Connect::DTI.mID);
}

nNetwork::Connect::Connect() {
    mNeedP2pCheck = false;
    mNeedDetour = false;
    mReqNum = 0;
    mpP2p = nullptr;
    mpSession = nullptr;
}

nNetwork::Connect::~Connect() {
}

void nNetwork::Connect::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mpP2p", reinterpret_cast<MtObject* *>(&mpP2p), 6u, 0u);
}

MtUI* nNetwork::Connect::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::Connect::setup(nNetwork::Session* ps) {
    mpSession = ps;
    mReceiver.mpObject = static_cast<MtObject*>(this);
    mReceiver.mpCallback = &::nNetwork::Connect::recvMessage;
    ps->mCallback.set(2, static_cast<nNetwork::ReceiverBase*>(&mReceiver), false, true);
}

__attribute__((weak)) void nNetwork::Connect::move() {
    DDON_STUB("nNetwork::Connect::move")
    /* stub */
}

void nNetwork::Connect::removeRoute(s32 route_index, MtNetError* net_err) {
    if (mpSession == nullptr || static_cast<u32>(route_index) >= 16) {
        return;
    }
    nNetwork::Route& route = mpSession->getRoute(route_index);
    if (route.mReqSession == 0) {
        return;
    }
    for (s32 check_index = 0; check_index < 16; check_index++) {
        nNetwork::Route& check = mpSession->getRoute(check_index);
        if (check.mDirectIndex == route_index) {
            check.mSearchTime = MtNetTime::getInstance()->getTotalTime() + 1000;
            check.mDirectIndex = check_index;
        }
    }
    if (mpSession->mDriver.mpDriver != nullptr) {
        if (route.mActive) {
            if (net_err != nullptr) {
                mpSession->mDriver.mpDriver->onNtcP2pDrop(route_index, net_err);
            }
        } else {
            mpSession->mDriver.mpDriver->onAnsP2pConnectFail(route.mReqSession);
        }
    }
    if (route.mReqPeer != 0 && !route.mAbort) {
        mpP2p->abortRequest(route.mReqPeer);
        route.mAbort = true;
    }
    mpSession->mpTransport->removeRoute(route_index);
    mpSession->mCallback.removeRoute(route_index);
    if (mpP2p != nullptr && route.mPeerEnable) {
        mpP2p->disconnectPeer(route.mPeerId);
    }
    route.clear();
}

void nNetwork::Connect::setForward(s32 route_index, s32 forward_index, u32 ival, const s32* forward, u32 num) {
    if (mNeedDetour) {
        if (num <= 15u) {
            mpSession->mpDatabase->mRouteList[route_index].mDirectIndex = mpSession->mpDatabase->mRouteList[forward_index].mDirectIndex;
        }
    }
}

void nNetwork::Connect::removeDriver() {
    if (mpP2p == nullptr) {
        return;
    }
    delete mpP2p;
    mpP2p = nullptr;
}

void nNetwork::Connect::createRoute(u32 req_seq, const MtNetUniqueId* uniq_id, const MtNetP2pConnectInfo* con_info, s32* connect_id) {
    for (s32 route_index = 0; route_index < 16; route_index++) {
        nNetwork::Route& route = mpSession->mpDatabase->mRouteList[route_index];
        if (route.mReqSession != 0 && route.mUniqueId == *uniq_id) {
            if (connect_id != nullptr) {
                *connect_id = -1;
            }
            mpSession->mDriver.mpDriver->onAnsP2pConnectFail(req_seq);
            return;
        }
    }
    for (s32 route_index = 0; route_index < 16; route_index++) {
        nNetwork::Route& route = mpSession->mpDatabase->mRouteList[route_index];
        bool in_use = route.mReqSession != 0;
        for (s32 member_index = 0; member_index < 16 && !in_use; member_index++) {
            if (mpSession->mpDatabase->mMemberList[member_index].getRouteIndex() == route_index) {
                in_use = true;
            }
        }
        if (!in_use) {
            if (connect_id != nullptr) {
                *connect_id = route_index;
            }
            mpSession->mpTransport->createRoute(route_index);
            route.mDirectIndex = route_index;
            route.mBandwidth = mpSession->mpTransport->getBandwidthStart();
            route.init(req_seq, uniq_id, con_info);
            nNetwork::RpcNetSystem_RouteKey call;
            call.mRouteKey = mpSession->mpDatabase->mSelfKey;
            memcpy(call.mInitConfig, mpSession->mpDatabase->mConfig, sizeof(call.mInitConfig));
            sendMessage(route_index, call);
            route.mConnectTime = MtNetTime::getInstance()->getTotalTime();
            return;
        }
    }
    if (connect_id != nullptr) {
        *connect_id = -1;
    }
    mpSession->mDriver.mpDriver->onAnsP2pConnectFail(req_seq);
}

void nNetwork::Connect::removeRouteAll() {
    removeRoute(0, static_cast<MtNetError*>(nullptr));
    removeRoute(1, static_cast<MtNetError*>(nullptr));
    removeRoute(2, static_cast<MtNetError*>(nullptr));
    removeRoute(3, static_cast<MtNetError*>(nullptr));
    removeRoute(4, static_cast<MtNetError*>(nullptr));
    removeRoute(5, static_cast<MtNetError*>(nullptr));
    removeRoute(6, static_cast<MtNetError*>(nullptr));
    removeRoute(7, static_cast<MtNetError*>(nullptr));
    removeRoute(8, static_cast<MtNetError*>(nullptr));
    removeRoute(9, static_cast<MtNetError*>(nullptr));
    removeRoute(10, static_cast<MtNetError*>(nullptr));
    removeRoute(11, static_cast<MtNetError*>(nullptr));
    removeRoute(12, static_cast<MtNetError*>(nullptr));
    removeRoute(13, static_cast<MtNetError*>(nullptr));
    removeRoute(14, static_cast<MtNetError*>(nullptr));
    removeRoute(15, static_cast<MtNetError*>(nullptr));
}

void nNetwork::Connect::sendPeer(s32 peer_id, const void* data_ptr, s32 data_size) {
    mpP2p->sendPeer(peer_id, data_ptr, data_size);
}

bool nNetwork::Connect::tryFinal() {
    if (mpP2p == nullptr) {
        return true;
    }
    for (s32 route_index = 0; route_index < 16; route_index++) {
        nNetwork::Route& route = mpSession->mpDatabase->mRouteList[route_index];
        if (route.mReqSession == 0) {
            continue;
        }
        if (route.mReqPeer != 0 && !route.mAbort) {
            mpP2p->abortRequest(route.mReqPeer);
            route.mAbort = true;
        }
        if (route.mFatal.mNo == 0 && !route.mActive) {
            MtNetError err;
            err.mNo = 0x80030038;
            err.mCause = 0;
            err.mNative = 0x80000000;
            route.setFatal(err);
        }
    }
    return mReqNum <= 0;
}

void nNetwork::Connect::sendMessage(s32 index, cRemoteCall& call) {
    u8 buffer[1024];
    MtMemoryStream stream(static_cast<void*>(buffer), 1024u, 2u);
    ::cRemoteCall::writeOut(stream, call);
    nNetwork::Session* t2 = mpSession;
    u8* t3 = stream.mBuffer;
    u32 t4 = stream.::MtMemoryStream::getPosition();
    t2->put(static_cast<const void*>(t3), static_cast<s32>(t4), index, 0x30030u, 2u);
}

void nNetwork::Connect::recvMessage(s32 index, const void* data_ptr, u32 data_size) {
    MtMemoryStream stream(const_cast<void*>(data_ptr), data_size, 1u);
    cRemoteCall* prpc = ::cRemoteCall::newInstance(stream);
    if (prpc == nullptr) {
        return;
    }
    process(index, prpc);
    delete prpc;
}

void nNetwork::Connect::process(s32 src, cRemoteCall* prpc) {
    u32 dti = prpc->getDTI().getID();
    if (dti == RpcNetSystem_LinkState::DTI.getID()) {
        procLinkState(*static_cast<RpcNetSystem_LinkState*>(prpc), src);
    } else if (dti == RpcNetSystem_ReqDetour::DTI.getID()) {
        procReqDetour(*static_cast<RpcNetSystem_ReqDetour*>(prpc), src);
    } else if (dti == RpcNetSystem_AnsDetour::DTI.getID()) {
        procAnsDetour(*static_cast<RpcNetSystem_AnsDetour*>(prpc), src);
    } else if (dti == RpcNetSystem_RouteKey::DTI.getID()) {
        procRouteKey(*static_cast<RpcNetSystem_RouteKey*>(prpc), src);
    } else if (dti == RpcNetSystem_RouteKeyAck::DTI.getID()) {
        procRouteKeyAck(*static_cast<RpcNetSystem_RouteKeyAck*>(prpc), src);
    } else if (dti == RpcNetSystem_TryConnect::DTI.getID()) {
        procTryConnect(*static_cast<RpcNetSystem_TryConnect*>(prpc), src);
    } else if (dti == RpcNetSystem_HealthCheck::DTI.getID()) {
        procHealthCheck(*static_cast<RpcNetSystem_HealthCheck*>(prpc), src);
    } else if (dti == RpcNetSystem_Config::DTI.getID()) {
        procConfig(*static_cast<RpcNetSystem_Config*>(prpc), src);
    }
}

void nNetwork::Connect::procLinkState(nNetwork::RpcNetSystem_LinkState& call, s32 route_index) {
    if (!mNeedDetour) {
        return;
    }
    const nNetwork::SessionDatabase* pdb = mpSession->mpDatabase;
    if (pdb->mRouteList[route_index].mMemberIndex > -1) {
        pdb->isValid(0);
        pdb->isValid(1);
        pdb->isValid(2);
        pdb->isValid(3);
        pdb->isValid(4);
        pdb->isValid(5);
        pdb->isValid(6);
        pdb->isValid(7);
        pdb->isValid(8);
        pdb->isValid(9);
        pdb->isValid(10);
        pdb->isValid(11);
        pdb->isValid(12);
        pdb->isValid(13);
        pdb->isValid(14);
        pdb->isValid(15);
    }
}

void nNetwork::Connect::procReqDetour(nNetwork::RpcNetSystem_ReqDetour& call, s32 route_index) {
    if (!mNeedDetour) {
        return;
    }
    const SessionDatabase* pdb = mpSession->mpDatabase;
    MtNetUniqueId uniq_id;
    uniq_id.deserialize(call.mUniqueIdData, sizeof(call.mUniqueIdData));
    for (s32 i = 0; i < 16; i++) {
        const Route& route = mpSession->mpDatabase->mRouteList[i];
        if (route.getUniqueId() == uniq_id) {
            if (route.isActive()) {
                if (pdb->isOnline()) {
                    RpcNetSystem_AnsDetour ans;
                    ans.mForwardNum = 1;
                    ans.mForward[0] = pdb->getSelfIndex();
                    ans.mForwardInterval = pdb->getRoute(i).getRecoveryTime();
                    memcpy(ans.mUniqueIdData, call.mUniqueIdData, sizeof(ans.mUniqueIdData));
                    sendMessage(route_index, ans);
                    return;
                }
            }
        }
    }
    RpcNetSystem_AnsDetour ans;
    ans.mForwardNum = 0;
    sendMessage(route_index, ans);
}

void nNetwork::Connect::procAnsDetour(nNetwork::RpcNetSystem_AnsDetour& call, s32 route_index) {
    if (!mNeedDetour) {
        return;
    }
    MtNetUniqueId uniq_id;
    uniq_id.deserialize(call.mUniqueIdData, sizeof(call.mUniqueIdData));
    for (s32 i = 0; i < 16; i++) {
        nNetwork::Route& route = mpSession->getRoute(i);
        if (route.mUniqueId == uniq_id) {
            if (call.mForwardNum != 0) {
                setForward(i, route_index, call.mForwardInterval, call.mForward, call.mForwardNum);
            } else {
                route.mSearchTime = MtNetTime::getInstance()->getTotalTime() + TIMEOUT_LINKSTATE;
            }
            break;
        }
    }
}

void nNetwork::Connect::procRouteKey(nNetwork::RpcNetSystem_RouteKey& call, s32 route_index) {
    nNetwork::Route& route = mpSession->getRoute(route_index);
    if (mpSession->mpDatabase->findRoute(call.mRouteKey) >= 0 || mpSession->mpDatabase->testKeyHistory(call.mRouteKey)) {
        MtNetError err;
        err.mNo = 0x80030033;
        err.mCause = 0;
        err.mNative = 0x80000000;
        route.setFatal(err);
        return;
    }
    route.mRouteKey = call.mRouteKey;
    route.setInitConfig(call.mInitConfig);
    nNetwork::RpcNetSystem_RouteKeyAck ack;
    sendMessage(route_index, ack);
}

void nNetwork::Connect::procConfig(nNetwork::RpcNetSystem_Config& call, s32 route_index) {
    nNetwork::Route& route = mpSession->getRoute(route_index);
    if (route.getMemberIndex() < 0) {
        u8 conf[64];
        const u8* old = route.getInitConfig();
        for (u32 i = 0; i < 8; ++i) {
            if (call.mDiff & (1 << i)) {
                memcpy(conf + i * 8, call.mConfig + i * 8, 8);
            } else {
                memcpy(conf + i * 8, old + i * 8, 8);
            }
        }
        route.setInitConfig(conf);
    } else {
        u8 conf[64];
        const u8* old = mpSession->mpDatabase->mMemberList[route.getMemberIndex()].getConfig();
        for (u32 i = 0; i < 8; ++i) {
            if (call.mDiff & (1 << i)) {
                memcpy(conf + i * 8, call.mConfig + i * 8, 8);
            } else {
                memcpy(conf + i * 8, old + i * 8, 8);
            }
        }
        mpSession->mpDatabase->mMemberList[route.getMemberIndex()].setConfig(conf);
    }
}

void nNetwork::Connect::onNtcDestruct() {
}

void nNetwork::Connect::onNtcFinalize() {
}

void nNetwork::Connect::onNtcDrop(MtNetError* net_err) {
    if (mpSession->mDriver.mpDriver == nullptr) {
        return;
    }
    mpSession->mDriver.mpDriver->onNtcDrop(net_err);
}

void nNetwork::Connect::onNtcPeerDrop(s32 peer_id, MtNetError* net_err) {
    for (s32 direct_index = 0; direct_index < 16; direct_index++) {
        nNetwork::Route& route = mpSession->mpDatabase->mRouteList[direct_index];
        if (route.mPeerEnable && route.mPeerId == peer_id) {
            route.clearPeerId();
            if (!mNeedDetour) {
                route.setFatal(*net_err);
            } else {
                route.mSearchTime = MtNetTime::getInstance()->getTotalTime();
            }
            break;
        }
    }
}

void nNetwork::Connect::onNtcPeerReceive(s32 peer_id, const void* data_ptr, s32 data_size) {
    mpSession->mpTransport->recvPeer(peer_id, data_ptr, data_size);
}

void nNetwork::Connect::onAnsPeerConnectSucceed(u32 req_seq, s32 peer_id) {
    nNetwork::SessionDatabase* v0_2 = mpSession->mpDatabase;
    for (s32 route_index = 0; route_index <= 15; route_index = route_index + 1) {
        if (v0_2->mRouteList[route_index].mReqPeer == req_seq) {
            v0_2->mRouteList[route_index].registerPeerId(peer_id);
            if (!v0_2->mRouteList[route_index].mActive) {
                v0_2->mRouteList[route_index].mSearchTime = ::MtNetTime::mInstance.getTotalTime() + 3000ul;
            }
            mReqNum = mReqNum - 1;
            return;
        }
    }
    mpP2p->disconnectPeer(peer_id);
    mReqNum = mReqNum - 1;
}

void nNetwork::Connect::onAnsPeerConnectFail(u32 req_seq, MtNetError* net_err) {
    (::sNetwork::mpInstance)->::sNetwork::procError(net_err);
    nNetwork::SessionDatabase* v0_9 = mpSession->mpDatabase;
    for (int i0_0 = 0; i0_0 <= 15; i0_0 = i0_0 + 1) {
        if (v0_9->mRouteList[i0_0].mReqPeer == req_seq) {
            v0_9->mRouteList[i0_0].clearPeerId();
            if (!v0_9->mRouteList[i0_0].mActive) {
                v0_9->mRouteList[i0_0].mSearchTime = ::MtNetTime::mInstance.getTotalTime();
            }
            v0_9->mRouteList[i0_0].mConnectTime = ::MtNetTime::mInstance.getTotalTime() + 60000ul;
            mReqNum = mReqNum - 1;
            return;
        }
    }
    mReqNum = mReqNum - 1;
}

const MtDTI& nNetwork::Connect::getDTI() const {
    return nNetwork::Connect::DTI;
}

inline void nNetwork::Connect::procHealthCheck(nNetwork::RpcNetSystem_HealthCheck& call, s32 route_index) {
    mpSession->getRoute(route_index).recSendLoss(call.mLossRate);
}

inline void nNetwork::Connect::procRouteKeyAck(nNetwork::RpcNetSystem_RouteKeyAck& call, s32 route_index) {
    Route& route = mpSession->getRoute(route_index);
    if (route.isFatal()) {
        return;
    }
    route.activate();
    route.setLinkstateWait(0);
    route.setHealthCheckWait(TIMEOUT_BEACON);
    route.setSearchTime(MtNetTime::getInstance()->getTotalTime() + 9000);
    mpSession->mDriver.mpDriver->onAnsP2pConnectSucceed(route.getReqSession(), route_index);
}

inline void nNetwork::Connect::procTryConnect(nNetwork::RpcNetSystem_TryConnect& call, s32 route_index) {
    if (!mNeedDetour) {
        return;
    }
    nNetwork::Route& route = mpSession->getRoute(route_index);
    route.setConnectTime(MtNetTime::getInstance()->getTotalTime());
}

template void nNetwork::Receiver<nNetwork::Connect>::receive(int, const void*, unsigned int);

