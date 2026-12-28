// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "nNetworkTransport.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtStream.h"
#include "nNetworkCoder.h"
#include "nNetworkConnect.h"
#include "nNetworkDatabase.h"
#include "nNetworkPacket.h"
#include "nNetworkProtocol.h"
#include "nNetworkQueue.h"
#include "nNetworkRoute.h"
#include "nNetworkSession.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::Transport::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Transport::MyDTI nNetwork::Transport::DTI("nNetwork::Transport", &::MtObject::DTI, 1048ul, 0u, 0u);

inline nNetwork::Transport::ForwardQueue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Transport::ForwardQueue::MyDTI nNetwork::Transport::ForwardQueue::DTI("nNetwork::Transport::ForwardQueue", &::nNetwork::BlockQueue::DTI, 120ul, 0u, 0u);

MtObject* nNetwork::Transport::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Transport;
}

void* nNetwork::Transport::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::Transport::DTI)->memAlloc(sz, align, ::nNetwork::Transport::DTI.mID);
}

nNetwork::Transport::Transport() {
    for (u32 i = 0; i < 4; i++) {
        mpProtocol[i] = nullptr;
    }
    mpSession = nullptr;
    mFastTransfer = false;
    mBandwidthMin = 0x2000;
    mBandwidthMax = 0x200000;
    mBandwidthStart = 0x10000;
    mBandwidthTarget = 0x4000;
    mIntervalMin = 32;
    mIntervalMax = 512;
    mBroadcastSendSequence = 1;
    mLastTime = MtNetTime::getInstance()->getTotalTime();
}

nNetwork::Transport::~Transport() {
    for (s32 route_index = 0; route_index < 16; route_index++) {
        removeRoute(route_index);
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpProtocol[i] != nullptr) {
            delete mpProtocol[i];
            mpProtocol[i] = nullptr;
        }
    }
}

void nNetwork::Transport::removeRoute(s32 route_index) {
    for (u32 i = 0; i < MAX_NUM_PROTOCOL; i++) {
        if (mpProtocol[i] != nullptr) {
            mpProtocol[i]->remove(route_index);
        }
    }
    for (s32 i = 0; i < MAX_NUM_FORWARD; i++) {
        if (mForwardQueue[i].mRouteIndex == route_index) {
            mForwardQueue[i].clear();
        }
    }
}

void nNetwork::Transport::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mFastTransfer", &mFastTransfer, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBandwidthMin", &mBandwidthMin, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBandwidthMax", &mBandwidthMax, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBandwidthStart", &mBandwidthStart, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBandwidthTarget", &mBandwidthTarget, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIntervalMin", &mIntervalMin, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIntervalMax", &mIntervalMax, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBroadcastSendSequence", &mBroadcastSendSequence, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mForwardQueue", static_cast<MtObject*>(&mForwardQueue[0]), 32u, 8u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpProtocol", reinterpret_cast<MtObject* *>(&mpProtocol[0]), 32u, 4u);
}

MtUI* nNetwork::Transport::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::Transport::setup(nNetwork::Session* ps) {
    mpSession = ps;
    if (mpProtocol[0] != nullptr) {
        mpProtocol[0]->setup(ps);
    }
    if (mpProtocol[1] != nullptr) {
        mpProtocol[1]->setup(ps);
    }
    if (mpProtocol[2] != nullptr) {
        mpProtocol[2]->setup(ps);
    }
    if (mpProtocol[3] == nullptr) {
        return;
    }
    mpProtocol[3]->setup(ps);
}

void nNetwork::Transport::setProtocol(u32 protocol_index, nNetwork::Protocol* pp) {
    if (mpSession != nullptr) {
        pp->setup(mpSession);
    }
    mpProtocol[protocol_index] = pp;
}

void nNetwork::Transport::put(const void* data_ptr, s32 data_size, s32 route_index, u32 option, u32 callback, s32 tag) {
    u32 protocol = option >> 16;
    u32 param = option & 0xffff;
    nNetwork::Protocol* pprotocol = mpProtocol[protocol];
    if (pprotocol == nullptr) {
        return;
    }
    if (pprotocol->isBroadcast()) {
        pprotocol->put(data_ptr, data_size, route_index, param, callback, tag);
    } else {
        nNetwork::Route& route = mpSession->getRoute(route_index);
        route.lock();
        if (route.getReqSession() != 0 && !route.isFatal()) {
            bool ret = pprotocol->put(data_ptr, data_size, route_index, param, callback, tag);
            if (!ret) {
                MtNetError err;
                err.mNo = 0x80030001;
                err.mCause = 0;
                err.mNative = 0x80000000;
                route.setFatal(err);
            }
        }
        route.unlock();
    }
}

void nNetwork::Transport::move() {
    if (mpSession == nullptr) {
        return;
    }
    updateRoute();
    sendBroadcast();
    for (s32 route_index = 0; route_index < 16; route_index++) {
        u32 time = mFastTransfer ? static_cast<u32>(mBandwidthMax / (sMain::getInstance()->mActualFps * 4096.0f) + 1.0f) : 1;
        for (u32 i = 0; i < time && i < 16; i++) {
            sendUnicast(route_index);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpProtocol[i] != nullptr) {
            mpProtocol[i]->move();
        }
    }
}

void nNetwork::Transport::updateRoute() {
    u32 delta = MtNetTime::getInstance()->getTotalTime() - mLastTime;
    if (delta > 1000) {
        delta = 1000;
    }
    mLastTime = MtNetTime::getInstance()->getTotalTime();
    mpSession->mpDatabase->updateBroadcast(delta);
    for (s32 route_index = 0; route_index < 16; route_index++) {
        nNetwork::Route& route = mpSession->getRoute(route_index);
        if (mFastTransfer) {
            if (route.getReqSession() != 0 && route.getUtilization() != 1.0f) {
                route.setBandwidth(mBandwidthMax);
            }
            if (route.getReqSession() != 0) {
                route.update(delta);
            }
            if (route.isActive()) {
                updateBandwidth(route);
            }
            if (route.getReqSession() != 0) {
                route.setUtilization(1.0f);
            }
        } else {
            if (route.getReqSession() != 0) {
                route.update(delta);
            }
            if (route.isActive()) {
                updateBandwidth(route);
            }
        }
    }
}

void nNetwork::Transport::sendBroadcast() {
    if (!mpSession->mpDatabase->isOnline()) {
        return;
    }
    PacketWriter packet(0x200);
    u32 frame = 0;
    for (u32 protocol = MAX_NUM_PROTOCOL; protocol > 0; protocol--) {
        if (mpProtocol[protocol - 1] == nullptr) {
            continue;
        }
        if (!mpProtocol[protocol - 1]->isBroadcast()) {
            continue;
        }
        FrameHeader fh;
        fh.clear();
        fh.setProtocol(protocol - 1);
        fh.setSrc(mpSession->mpDatabase->getSelfKey());
        fh.setDst(0);
        if (packet.space() < static_cast<s32>(fh.size())) {
            continue;
        }
        if (!fh.reserve(packet.getGameStream())) {
            continue;
        }
        packet.updatePosition();
        if (mpProtocol[protocol - 1]->get(0, packet, 0x200, nullptr)) {
            fh.setGameDataLength(packet.getGameDiff());
            fh.setVoiceDataLength(packet.getVoiceDiff());
            mpSession->mpDatabase->recSendBroadcast(fh.getGameDataLength());
            fh.setSequence(mBroadcastSendSequence++);
            frame++;
        }
        fh.write(packet.getGameStream());
    }
    if (frame == 0) {
        return;
    }
    packet.setNonce(mpSession->mRandom.randomU32());
    u8 ver[64];
    version(ver);
    packet.finalize(ver);
    sendPeer(-1, packet.getGameStream().getBuffer(), packet.getGameStream().getPosition());
}

__attribute__((weak)) void nNetwork::Transport::sendUnicast(s32 direct_index) {
    DDON_STUB("nNetwork::Transport::sendUnicast")
    /* stub */
}

void nNetwork::Transport::recvPeer(s32 peer_id, const void* data_ptr, s32 data_size) {
    receive(data_ptr, data_size, peer_id);
}

bool nNetwork::Transport::FrameHeader::write(MtStream& stream) {
    s32 temp = -1;
    if (mReservePos >= 0) {
        temp = stream.getPosition();
        stream.seek(mReservePos, MtStream::ORG_BEGIN);
    }
    if (getGameDataLength() == 0 && getVoiceDataLength() == 0) {
        return false;
    }
    {
        nNetwork::Coder cod(stream);
        u32 path = (mForwardNum << 4) | mTTL;
        cod.writeU8(mFlag);
        cod.writeU8(path);
        cod.writeU8(mGame);
        cod.writeU8(mVoice);
        cod.writeU32(mSequence);
        if (isSrcUnique()) {
            cod.writeU8(mSrcIdSize);
            cod.write(mSrcIdData, mSrcIdSize);
        } else {
            cod.writeU32(mSrcKey);
        }
        if (isDstUnique()) {
            cod.writeU8(mDstIdSize);
            cod.write(mDstIdData, mDstIdSize);
        } else {
            cod.writeU32(mDstKey);
        }
        for (u32 i = 0; i < mForwardNum; i++) {
            cod.writeU8(mForward[i]);
        }
    }
    if (temp >= 0) {
        stream.seek(temp, MtStream::ORG_BEGIN);
    }
    return true;
}

bool nNetwork::Transport::getForward(s32 forward, nNetwork::PacketWriter& packet) {
    if (forward < 0) {
        return false;
    }
    ForwardQueue& queue = mForwardQueue[forward];
    if (queue.mLastSend != 0) {
        s32 ival = static_cast<s32>(MtNetTime::getInstance()->getTotalTime() - queue.mLastSend);
        if (queue.mInterval != 0) {
            queue.mInterval = (queue.mInterval * 15 + ival) >> 4;
        } else {
            queue.mInterval = ival;
        }
        queue.mLastSend = 0;
    }
    if (queue.length() == 0) {
        return false;
    }
    s32 size_fh = queue.seek(0);
    s32 size_gd = queue.seek(1);
    s32 size_vo = queue.seek(2);
    s32 total = size_fh + size_gd + size_vo;
    if (packet.space() < total) {
        return false;
    }
    queue.mPriority += total;
    queue.mLastSend = MtNetTime::getInstance()->getTotalTime();
    u8 buffer[1024];
    u32 length;
    length = sizeof(buffer);
    queue.shift(buffer, length);
    packet.getGameStream().write(buffer, length);
    length = sizeof(buffer);
    queue.shift(buffer, length);
    packet.getGameStream().write(buffer, length);
    length = sizeof(buffer);
    queue.shift(buffer, length);
    packet.getVoiceStream().write(buffer, length);
    return true;
}

void nNetwork::Transport::receive(const void* data_ptr, s32 data_size, s32 peer_id) {
    nNetwork::PacketReader packet(data_ptr, data_size);
    if (mpSession == nullptr) {
        return;
    }
    if (mpSession->getState() == nNetwork::Session::STATE_FINAL) {
        return;
    }
    u8 ver[64] = {};
    memcpy(ver, "PktFmt_01", 9);
    if (!packet.check(ver)) {
        return;
    }
    s32 direct_index = mpSession->mpDatabase->findDirect(peer_id);
    if (direct_index < 0) {
        return;
    }
    nNetwork::Route& direct_route = mpSession->mpDatabase->mRouteList[direct_index];
    direct_route.resetPeerRecvElapse();
    while (packet.remain() >= static_cast<s32>(FrameHeader::SIZE_MIN)) {
        FrameHeader fh;
        fh.read(packet.getGameStream());
        if (fh.mTTL == 0) {
            if (mpProtocol[fh.getProtocol()] == nullptr) {
                return;
            }
            if (mpProtocol[fh.getProtocol()]->isBroadcast()) {
                if (fh.isSrcUnique()) {
                    return;
                }
                s32 route_index = mpSession->mpDatabase->findRoute(fh.getSrc());
                if (route_index < 0 || route_index != direct_index) {
                    return;
                }
                if (fh.getSequence() < mpSession->mpDatabase->mRouteList[direct_index].getBroadcastSequence()) {
                    return;
                }
                mpSession->mpDatabase->mRouteList[direct_index].setBroadcastSequence(fh.getSequence());
                mpSession->mpDatabase->mRecvBroadcast.record(fh.getGameDataLength());
                mpProtocol[fh.getProtocol()]->receive(direct_index, packet);
            } else {
                if (!recvUnicast(packet, fh, direct_index)) {
                    return;
                }
            }
        } else {
            if (!recvForward(packet, fh, direct_index)) {
                return;
            }
        }
    }
}

bool nNetwork::Transport::FrameHeader::read(MtStream& stream) {
    mReservePos = -1;
    mFlag = 0;
    mGame = 0;
    mVoice = 0;
    mSequence = 0;
    mDstKey = 0;
    mSrcKey = 0;
    mForwardNum = 0;
    mTTL = 0;
    nNetwork::Decoder dec(stream);
    mFlag = dec.readU8();
    u32 path = dec.readU8();
    mGame = dec.readU8();
    mVoice = dec.readU8();
    mForwardNum = path >> 4;
    mTTL = path & 15;
    mSequence = dec.readU32();
    if (isSrcUnique()) {
        memset(mSrcIdData, 0, sizeof(mSrcIdData));
        mSrcIdSize = dec.readU8();
        dec.read(mSrcIdData, mSrcIdSize);
    } else {
        mSrcKey = dec.readU32();
    }
    if (isDstUnique()) {
        memset(mDstIdData, 0, sizeof(mDstIdData));
        mDstIdSize = dec.readU8();
        dec.read(mDstIdData, mDstIdSize);
    } else {
        mDstKey = dec.readU32();
    }
    for (u32 i = 0; i < mForwardNum; i++) {
        mForward[i] = dec.readU8();
    }
    return true;
}

bool nNetwork::Transport::recvUnicast(nNetwork::PacketReader& packet, nNetwork::Transport::FrameHeader& fh, s32 direct_index) {
    const nNetwork::SessionDatabase* pdb = mpSession->getSessionDatabase();
    s32 route_index = -1;
    if (fh.isSrcUnique()) {
        MtNetUniqueId uniq_id;
        fh.getSrc(uniq_id);
        s32 temp_index = pdb->findRoute(uniq_id);
        if (temp_index >= 0) {
            if (!pdb->getRoute(temp_index).isActive()) {
                route_index = temp_index;
            }
        }
    } else {
        s32 temp_index = pdb->findRoute(fh.getSrc());
        if (temp_index >= 0) {
            route_index = temp_index;
        }
    }
    if (route_index < 0) {
        return false;
    }
    if (fh.getForwardNum() != 0) {
        s32 prev_index = pdb->getRouteIndex(fh.getForward(fh.getForwardNum() - 1));
        if (prev_index >= 0 && prev_index != direct_index) {
            return false;
        }
    } else {
        if (route_index != direct_index) {
            return false;
        }
    }
    nNetwork::Route& route = mpSession->getRoute(route_index);
    bool skip;
    if (fh.isDstUnique()) {
        MtNetUniqueId uniq_id;
        fh.getDst(uniq_id);
        skip = !(uniq_id == mpSession->getUniqueId());
    } else {
        skip = pdb->getSelfKey() != fh.getDst();
    }
    if (!skip) {
        skip = fh.getSequence() <= route.getRecvSequence();
    }
    if (!skip) {
        route.setRecvSequence(fh.getSequence());
        route.recRecv(fh.getSequence(), fh.getGameDataLength(), fh.getForwardNum() + 1);
    }
    if (!mpProtocol[fh.getProtocol()]->isSystem() && route.getMemberIndex() < 0) {
        skip = true;
    }
    if (skip) {
        packet.getGameStream().seek(fh.getGameDataLength(), MtStream::ORG_CURRENT);
        packet.getVoiceStream().seek(fh.getVoiceDataLength(), MtStream::ORG_CURRENT);
        return true;
    }
    if (fh.isAck()) {
        route.resetPeerAckElapse();
    }
    if (fh.getForwardNum() != 0 && route.getPeerElapse() > 6000) {
        s32 forward[16];
        fh.getForwardRev(forward);
        u32 ival = pdb->getRoute(direct_index).getRecoveryTime();
        mpSession->getConnect()->setForward(route_index, direct_index, ival, forward, fh.getForwardNum());
        route.setSearchTime(MtNetTime::getInstance()->getTotalTime() + 9000);
    }
    mpProtocol[fh.getProtocol()]->receive(route_index, packet);
    return true;
}

bool nNetwork::Transport::recvForward(nNetwork::PacketReader& packet, nNetwork::Transport::FrameHeader& fh, s32 direct_index) {
    const nNetwork::SessionDatabase* pdb = mpSession->getSessionDatabase();
    s32 prev_index;
    if (fh.mForwardNum == fh.mTTL) {
        if (fh.isSrcUnique()) {
            MtNetUniqueId uniq_id;
            uniq_id.deserialize(fh.mSrcIdData, 64);
            prev_index = pdb->findRoute(uniq_id);
        } else {
            prev_index = pdb->findRoute(fh.getSrc());
        }
    } else if (fh.mForwardNum > fh.mTTL) {
        prev_index = pdb->getRouteIndex(fh.getForward(fh.mForwardNum - fh.mTTL - 1));
    } else {
        return false;
    }
    if (prev_index != direct_index) {
        return false;
    }
    s32 self_index = fh.getForward(fh.mForwardNum - fh.mTTL);
    if (pdb->getSelfIndex() != self_index) {
        return false;
    }
    s32 next_index;
    if (fh.mTTL == 1) {
        if (fh.isDstUnique()) {
            MtNetUniqueId uniq_id;
            uniq_id.deserialize(fh.mDstIdData, 64);
            next_index = pdb->findRoute(uniq_id);
        } else {
            next_index = pdb->findRoute(fh.getDst());
        }
    } else {
        next_index = pdb->getRouteIndex(fh.getForward(fh.mForwardNum - fh.mTTL + 1));
    }
    if (next_index < 0) {
        packet.getGameStream().seek((fh.mFlag & FrameHeader::GAMEDATA_256) ? fh.mGame + 256 : fh.mGame, MtStream::ORG_CURRENT);
        packet.getVoiceStream().seek((fh.mFlag & FrameHeader::VOICEDATA_256) ? fh.mVoice + 256 : fh.mVoice, MtStream::ORG_CURRENT);
    } else {
        putForward(next_index, fh, packet);
    }
    return true;
}

bool nNetwork::Transport::putForward(s32 route_index, nNetwork::Transport::FrameHeader& fh, nNetwork::PacketReader& packet) {
    if (static_cast<u32>(route_index) > 15) {
        return false;
    }
    s32 forward;
    for (forward = 0; forward < 8; forward++) {
        ForwardQueue& queue = mForwardQueue[forward];
        if (queue.mRouteIndex == route_index && queue.mRouteKey == (fh.mSrcKey ^ fh.mDstKey)) {
            break;
        }
    }
    if (forward == 8) {
        for (forward = 0; forward < 16; forward++) {
            ForwardQueue& queue = mForwardQueue[forward];
            if (queue.mPriority == static_cast<u32>(-1)) {
                queue.mRouteIndex = route_index;
                queue.mRouteKey = fh.mDstKey ^ fh.mSrcKey;
                queue.mPriority = 0;
                break;
            }
        }
    }
    u8 buffer[1024];
    u32 total = fh.size() + fh.getGameDataLength() + fh.getVoiceDataLength();
    if (mForwardQueue[forward].mpPool == nullptr) {
        mForwardQueue[forward].BlockBuffer::init(mpSession->mpPool, 4, mForwardQueue[forward].mBlockList);
    }
    if (forward > 7 || mForwardQueue[forward].count() > 17 || !mForwardQueue[forward].adjust(total, 3)) {
        packet.getGameStream().read(buffer, fh.getGameDataLength());
        packet.getVoiceStream().read(buffer, fh.getVoiceDataLength());
        return false;
    }
    MtMemoryStream stream(buffer, sizeof(buffer), MtMemoryStream::MODE_WRITE);
    --fh.mTTL;
    fh.write(stream);
    mForwardQueue[forward].push(stream.getBuffer(), stream.getPosition());
    packet.getGameStream().read(buffer, fh.getGameDataLength());
    mForwardQueue[forward].push(buffer, fh.getGameDataLength());
    packet.getVoiceStream().read(buffer, fh.getVoiceDataLength());
    mForwardQueue[forward].push(buffer, fh.getVoiceDataLength());
    return true;
}

__attribute__((weak)) void nNetwork::Transport::updateBandwidth(nNetwork::Route& route) const {
    DDON_STUB("nNetwork::Transport::updateBandwidth")
    /* stub */
}

void nNetwork::Transport::getForwardInfo(u32 forward, s32& route_index, u32& route_key, u32& interval) const {
    route_index = mForwardQueue[forward].mRouteIndex;
    route_key = mForwardQueue[forward].mRouteKey;
    interval = mForwardQueue[forward].mInterval;
}

void nNetwork::Transport::createRoute(s32 route_index) {
    if (mpProtocol[0] != nullptr) {
        mpProtocol[0]->create(route_index);
    }
    if (mpProtocol[1] != nullptr) {
        mpProtocol[1]->create(route_index);
    }
    if (mpProtocol[2] != nullptr) {
        mpProtocol[2]->create(route_index);
    }
    if (mpProtocol[3] == nullptr) {
        return;
    }
    mpProtocol[3]->create(route_index);
}

MtObject* nNetwork::Transport::ForwardQueue::MyDTI::newInstance() const {
    return new (16u) nNetwork::Transport::ForwardQueue;
}

void nNetwork::Transport::ForwardQueue::createProperty(MtPropertyList& s) {
    this->::nNetwork::BlockQueue::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRouteIndex", &mRouteIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRouteKey", &mRouteKey, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInterval", &mInterval, 0u, 0u);
}

const MtDTI& nNetwork::Transport::ForwardQueue::getDTI() const {
    return nNetwork::Transport::ForwardQueue::DTI;
}

const MtDTI& nNetwork::Transport::getDTI() const {
    return nNetwork::Transport::DTI;
}

inline void nNetwork::Transport::sendPeer(s32 peer_id, const void* data_ptr, s32 data_size) {
    mpSession->mpConnect->sendPeer(peer_id, data_ptr, data_size);
}

inline void nNetwork::Transport::version(u8* ver) const {
    memset(ver, 0, 64);
    memcpy(ver, "PktFmt_01", 9);
}

inline nNetwork::Transport::ForwardQueue::ForwardQueue() {
    // unproven
    clear();
}

inline void nNetwork::Transport::ForwardQueue::clear() {
    mRouteIndex = -1;
    mRouteKey = 0;
    mPriority = 0xFFFFFFFF;
    mLastSend = 0;
    mInterval = 0;
    nNetwork::BlockQueue::clear();
}

inline void* nNetwork::Transport::ForwardQueue::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::nNetwork::Transport::ForwardQueue::DTI.::MtDTI::getID());
}

inline void nNetwork::Transport::FrameHeader::clear() {
    // unproven
    mReservePos = -1;
    mFlag = 0;
    mGame = 0;
    mVoice = 0;
    mSequence = 0;
    mTTL = 0;
    mForwardNum = 0;
}

inline void nNetwork::Transport::FrameHeader::getDst(MtNetUniqueId& id) {
    id.deserialize(mDstIdData, sizeof(mDstIdData));
}

inline s32 nNetwork::Transport::FrameHeader::getForward(u32 index) const {
    return index < mForwardNum ? mForward[index] : -1;
}

inline u32 nNetwork::Transport::FrameHeader::getForwardNum() const {
    return mForwardNum;
}

inline void nNetwork::Transport::FrameHeader::getForwardRev(s32* forward) const {
    for (u32 i = 0; i < mForwardNum; i++) {
        forward[i] = mForward[mForwardNum - i - 1];
    }
}

inline u32 nNetwork::Transport::FrameHeader::getGameDataLength() const {
    return (mFlag & GAMEDATA_256) != 0 ? mGame + 256 : mGame;
}

inline u32 nNetwork::Transport::FrameHeader::getProtocol() const {
    return mFlag & MASK_PROTOCOL;
}

inline void nNetwork::Transport::FrameHeader::getSrc(MtNetUniqueId& id) {
    id.deserialize(mSrcIdData, sizeof(mSrcIdData));
}

inline u32 nNetwork::Transport::FrameHeader::getVoiceDataLength() const {
    return (mFlag & VOICEDATA_256) != 0 ? mVoice + 0x100 : mVoice;
}

inline bool nNetwork::Transport::FrameHeader::reserve(MtStream& stream) {
    mReservePos = stream.getPosition();
    u32 length = size();
    if (stream.getLength() - mReservePos < length) {
        return false;
    }
    stream.seek(length, MtStream::ORG_CURRENT);
    return true;
}

inline void nNetwork::Transport::FrameHeader::setGameDataLength(u32 length) {
    if (length >= 256) {
        mFlag |= GAMEDATA_256;
    }
    mGame = length & 0xFF;
}

inline void nNetwork::Transport::FrameHeader::setProtocol(u32 p) {
    mFlag = (mFlag & ~MASK_PROTOCOL) | (p & MASK_PROTOCOL);
}

inline void nNetwork::Transport::FrameHeader::setVoiceDataLength(u32 length) {
    if (length >= 256) {
        mFlag |= VOICEDATA_256;
    }
    mVoice = length & 0xFF;
}

inline u32 nNetwork::Transport::FrameHeader::size() const {
    u32 length = SIZE_MIN + mForwardNum;
    if (isSrcUnique()) {
        length += mSrcIdSize + 1;
    } else {
        length += 4;
    }
    if (isDstUnique()) {
        length += mDstIdSize + 1;
    } else {
        length += 4;
    }
    return length;
}

