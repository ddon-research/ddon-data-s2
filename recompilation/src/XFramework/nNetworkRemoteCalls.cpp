// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkRemoteCalls.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cRemoteCall.h"
#include "nNetworkCoder.h"
#include "nNetworkConnect.h"
#include "nNetworkDatabase.h"
#include "nNetworkRoute.h"
#include "nNetworkTransport.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* nNetwork::RpcNetSystem_TryConnect::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_TryConnect;
}

void nNetwork::RpcNetSystem_TryConnect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::RpcNetSystem_TryConnect::DTI)->memFree(p_addr);
}

MtObject* nNetwork::RpcNetSystem_ReqDetour::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_ReqDetour;
}

void nNetwork::RpcNetSystem_ReqDetour::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.write(mUniqueIdData, sizeof(mUniqueIdData));
}

void nNetwork::RpcNetSystem_ReqDetour::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    dec.read(mUniqueIdData, sizeof(mUniqueIdData));
}

MtObject* nNetwork::RpcNetSystem_AnsDetour::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_AnsDetour;
}

void nNetwork::RpcNetSystem_AnsDetour::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.write(mUniqueIdData, sizeof(mUniqueIdData));
    cod.writeU8(static_cast<u8>(mForwardNum));
    cod.writeU32V(mForwardInterval >> 4);
    for (u32 i = 0; i < mForwardNum; i++) {
        cod.writeU8(static_cast<u8>(mForward[i]));
    }
}

void nNetwork::RpcNetSystem_AnsDetour::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    dec.read(mUniqueIdData, sizeof(mUniqueIdData));
    mForwardNum = dec.readU8();
    mForwardInterval = (dec.readU32V() << 4) + 16;
    for (u32 i = 0; i < mForwardNum; i++) {
        mForward[i] = dec.readS8();
    }
}

MtObject* nNetwork::RpcNetSystem_RouteKey::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_RouteKey;
}

void nNetwork::RpcNetSystem_RouteKey::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeU32(mRouteKey);
    if (!cod.mIsOverflow && cod.mStream.getLength() < cod.mStream.getPosition() + static_cast<u32>(sizeof(mInitConfig))) {
        cod.mIsOverflow = true;
    } else {
        cod.mStream.write(mInitConfig, sizeof(mInitConfig));
    }
}

void nNetwork::RpcNetSystem_RouteKey::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mRouteKey = dec.readU32();
    if (dec.mStream.read(mInitConfig, sizeof(mInitConfig)) != sizeof(mInitConfig)) {
        dec.mIsDrain = true;
    }
}

MtObject* nNetwork::RpcNetSystem_RouteKeyAck::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_RouteKeyAck;
}

void nNetwork::RpcNetSystem_RouteKeyAck::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::RpcNetSystem_RouteKeyAck::DTI)->memFree(p_addr);
}

MtObject* nNetwork::RpcNetSystem_LinkState::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_LinkState;
}

void nNetwork::RpcNetSystem_LinkState::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    for (s32 mem = 0; mem < 16; mem++) {
        cod.writeU32V(mRecoveryTime[mem] >> 4);
        cod.writeU32V(mRtt[mem] >> 4);
        cod.writeU8(static_cast<u8>(mHop[mem]));
    }
    cod.writeU8(static_cast<u8>(mForwardNum));
    for (u32 i = 0; i < mForwardNum; i++) {
        cod.writeU32(mForwardKeyList[i]);
        cod.writeU32V(mForwardInterval[i] >> 4);
    }
}

void nNetwork::RpcNetSystem_LinkState::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    for (s32 mem = 0; mem < 16; mem++) {
        mRecoveryTime[mem] = (dec.readU32V() << 4) + 16;
        mRtt[mem] = (dec.readU32V() << 4) + 16;
        mHop[mem] = dec.readU8();
    }
    mForwardNum = dec.readU8();
    for (u32 i = 0; i < mForwardNum; i++) {
        mForwardKeyList[i] = dec.readU32();
        mForwardInterval[i] = (dec.readU32V() << 4) + 16;
    }
}

void nNetwork::RpcNetSystem_LinkState::init(const nNetwork::SessionDatabase* pdb, const nNetwork::Transport* pt) {
    for (s32 mem = 0; mem < 16; mem++) {
        s32 route_index = pdb->getRouteIndex(mem);
        if (route_index < 0) {
            mRecoveryTime[mem] = 0;
            mHop[mem] = 0;
            mRtt[mem] = 0;
            continue;
        }
        const Route& route = pdb->getRoute(route_index);
        mRecoveryTime[mem] = route.getRecoveryTime();
        mHop[mem] = 1;
        mRtt[mem] = route.getRttQ3();
        if (route.getPeerElapse() > Connect::TIMEOUT_LINKSTATE) {
            mHop[mem] = 0;
        }
    }
    mForwardNum = 0;
    for (s32 forward = 0; forward < Transport::MAX_NUM_FORWARD; forward++) {
        s32 route_index = -1;
        u32 key = 0;
        u32 interval = 0;
        pt->getForwardInfo(forward, route_index, key, interval);
        if (route_index < 0) {
            continue;
        }
        if (interval < pdb->getRoute(route_index).getRecoveryTime()) {
            continue;
        }
        mForwardKeyList[mForwardNum] = key;
        mForwardInterval[mForwardNum] = interval;
        mForwardNum++;
    }
}

MtObject* nNetwork::RpcNetSystem_Core::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_Core;
}

void nNetwork::RpcNetSystem_Core::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeU32(mSize);
    cod.write(mBuffer, mSize);
}

void nNetwork::RpcNetSystem_Core::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mSize = dec.readU32();
    dec.read(mBuffer, mSize);
}

MtObject* nNetwork::RpcNetSystem_HealthCheck::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_HealthCheck;
}

void nNetwork::RpcNetSystem_HealthCheck::serialize(MtStream& stream) {
    u8 t1;
    nNetwork::Coder cod(stream);
    t1 = static_cast<u8>(mLossRate * 255.0f);
    // workaround
    MtStream*& t2 = *reinterpret_cast<MtStream**>(&reinterpret_cast<u8*>(&cod)[0x8]);
    bool& t3 = *reinterpret_cast<bool*>(&reinterpret_cast<u8*>(&cod)[0x3d]);
    if (!t3 && reinterpret_cast<u32 (*)(MtStream*)>((*reinterpret_cast<void***>(t2))[0x98 / sizeof(void*)])(t2) <
        reinterpret_cast<u32 (*)(MtStream*)>((*reinterpret_cast<void***>(t2))[0x50 / sizeof(void*)])(t2) + static_cast<u32>(sizeof(t1))) {
        t3 = true;
    } else {
        reinterpret_cast<u32 (*)(MtStream*, const void*, u32)>((*reinterpret_cast<void***>(t2))[0x88 / sizeof(void*)])(t2, &t1, sizeof(t1));
    }
}

void nNetwork::RpcNetSystem_HealthCheck::deserialize(MtStream& stream) {
    u8 t1;
    nNetwork::Decoder dec(stream);
    t1 = 0;
    // workaround
    MtStream& t2 = **reinterpret_cast<MtStream**>(&dec);
    bool& t3 = *reinterpret_cast<bool*>(&reinterpret_cast<u8*>(&dec)[0x35]);
    if (t2.read(&t1, sizeof(t1)) != sizeof(t1)) {
        t3 = true;
    }
    mLossRate = static_cast<f32>(t1) / 255.0f;
}

MtObject* nNetwork::RpcNetSystem_Leave::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_Leave;
}

void nNetwork::RpcNetSystem_Leave::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::nNetwork::RpcNetSystem_Leave::DTI)->memFree(p_addr);
}

MtObject* nNetwork::RpcNetSystem_Entry::MyDTI::newInstance() const {
    return new (16u) RpcNetSystem_Entry(false);
}

void nNetwork::RpcNetSystem_Entry::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeBit32(mEntry, 1u);
}

void nNetwork::RpcNetSystem_Entry::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mEntry = dec.readBit32(1u) == 1;
}

MtObject* nNetwork::RpcNetSystem_Match::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_Match;
}

nNetwork::RpcNetSystem_Match::RpcNetSystem_Match() {
    mMatch = false;
    mList = 0;
    mAttribute = 0;
}

void nNetwork::RpcNetSystem_Match::init(const nNetwork::SessionDatabase* pdb) {
    mMatch = pdb->isSessionMatch();
    mList = 0;
    for (u32 i = 0; i < 16; ++i) {
        if (pdb->isSessionMatch()) {
            if (pdb->isMatch(i)) {
                mList |= 1ul << i;
            }
        } else {
            if (pdb->isEntry(i)) {
                mList |= 1ul << i;
            }
        }
    }
}

void nNetwork::RpcNetSystem_Match::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeBit32(mMatch, 1u);
    cod.writeBit64(mList, 16u);
}

void nNetwork::RpcNetSystem_Match::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mMatch = dec.readBit32(1u) == 1;
    mList = dec.readBit64(16u);
}

MtObject* nNetwork::RpcNetSystem_Terminate::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_Terminate;
}

nNetwork::RpcNetSystem_Terminate::RpcNetSystem_Terminate() {
    mTerminate = false;
    mList = 0;
    mAttribute = 0;
}

void nNetwork::RpcNetSystem_Terminate::init(const nNetwork::SessionDatabase* pdb) {
    mTerminate = pdb->isSessionTerminate();
    mList = 0;
    for (u32 i = 0; i < 16; ++i) {
        if (pdb->isSessionTerminate()) {
            if (pdb->isTerminate(i)) {
                mList |= 1ul << i;
            }
        } else {
            if (pdb->isMatch(i)) {
                mList |= 1ul << i;
            }
        }
    }
}

void nNetwork::RpcNetSystem_Terminate::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeBit32(mTerminate, 1u);
    cod.writeBit64(mList, 16u);
}

void nNetwork::RpcNetSystem_Terminate::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mTerminate = dec.readBit32(1u) == 1;
    mList = dec.readBit64(16u);
}

MtObject* nNetwork::RpcNetSystem_Config::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::RpcNetSystem_Config;
}

void nNetwork::RpcNetSystem_Config::serialize(MtStream& stream) {
    nNetwork::Coder cod(stream);
    cod.writeU8(mDiff);
    for (u32 i = 0; i < 8; i++) {
        if (mDiff & (1 << i)) {
            cod.writeU8(mConfig[i * 8]);
            cod.writeU8(mConfig[i * 8 + 1]);
            cod.writeU8(mConfig[i * 8 + 2]);
            cod.writeU8(mConfig[i * 8 + 3]);
            cod.writeU8(mConfig[i * 8 + 4]);
            cod.writeU8(mConfig[i * 8 + 5]);
            cod.writeU8(mConfig[i * 8 + 6]);
            cod.writeU8(mConfig[i * 8 + 7]);
        }
    }
}

void nNetwork::RpcNetSystem_Config::deserialize(MtStream& stream) {
    nNetwork::Decoder dec(stream);
    mDiff = dec.readU8();
    for (u32 i = 0; i < 8; i++) {
        if (mDiff & (1 << i)) {
            mConfig[i * 8 + 0] = dec.readU8();
            mConfig[i * 8 + 1] = dec.readU8();
            mConfig[i * 8 + 2] = dec.readU8();
            mConfig[i * 8 + 3] = dec.readU8();
            mConfig[i * 8 + 4] = dec.readU8();
            mConfig[i * 8 + 5] = dec.readU8();
            mConfig[i * 8 + 6] = dec.readU8();
            mConfig[i * 8 + 7] = dec.readU8();
        }
    }
}

const MtDTI& nNetwork::RpcNetSystem_ReqDetour::getDTI() const {
    return nNetwork::RpcNetSystem_ReqDetour::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_AnsDetour::getDTI() const {
    return nNetwork::RpcNetSystem_AnsDetour::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_RouteKey::getDTI() const {
    return nNetwork::RpcNetSystem_RouteKey::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_LinkState::getDTI() const {
    return nNetwork::RpcNetSystem_LinkState::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_Core::getDTI() const {
    return nNetwork::RpcNetSystem_Core::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_HealthCheck::getDTI() const {
    return nNetwork::RpcNetSystem_HealthCheck::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_Entry::getDTI() const {
    return nNetwork::RpcNetSystem_Entry::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_Config::getDTI() const {
    return nNetwork::RpcNetSystem_Config::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_Match::getDTI() const {
    return nNetwork::RpcNetSystem_Match::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_Terminate::getDTI() const {
    return nNetwork::RpcNetSystem_Terminate::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_Leave::getDTI() const {
    return nNetwork::RpcNetSystem_Leave::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_RouteKeyAck::getDTI() const {
    return nNetwork::RpcNetSystem_RouteKeyAck::DTI;
}

const MtDTI& nNetwork::RpcNetSystem_TryConnect::getDTI() const {
    return nNetwork::RpcNetSystem_TryConnect::DTI;
}

inline nNetwork::RpcNetSystem_TryConnect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_TryConnect::MyDTI nNetwork::RpcNetSystem_TryConnect::DTI("nNetwork::RpcNetSystem_TryConnect", &::cRemoteCall::DTI, 16ul, 0u, 0u);

inline nNetwork::RpcNetSystem_ReqDetour::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_ReqDetour::MyDTI nNetwork::RpcNetSystem_ReqDetour::DTI("nNetwork::RpcNetSystem_ReqDetour", &::cRemoteCall::DTI, 80ul, 0u, 0u);

inline nNetwork::RpcNetSystem_AnsDetour::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_AnsDetour::MyDTI nNetwork::RpcNetSystem_AnsDetour::DTI("nNetwork::RpcNetSystem_AnsDetour", &::cRemoteCall::DTI, 152ul, 0u, 0u);

inline nNetwork::RpcNetSystem_RouteKey::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_RouteKey::MyDTI nNetwork::RpcNetSystem_RouteKey::DTI("nNetwork::RpcNetSystem_RouteKey", &::cRemoteCall::DTI, 80ul, 0u, 0u);

inline nNetwork::RpcNetSystem_RouteKeyAck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_RouteKeyAck::MyDTI nNetwork::RpcNetSystem_RouteKeyAck::DTI("nNetwork::RpcNetSystem_RouteKeyAck", &::cRemoteCall::DTI, 16ul, 0u, 0u);

inline nNetwork::RpcNetSystem_LinkState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_LinkState::MyDTI nNetwork::RpcNetSystem_LinkState::DTI("nNetwork::RpcNetSystem_LinkState", &::cRemoteCall::DTI, 336ul, 0u, 0u);

inline nNetwork::RpcNetSystem_Core::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_Core::MyDTI nNetwork::RpcNetSystem_Core::DTI("nNetwork::RpcNetSystem_Core", &::cRemoteCall::DTI, 1040ul, 0u, 0u);

inline nNetwork::RpcNetSystem_HealthCheck::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_HealthCheck::MyDTI nNetwork::RpcNetSystem_HealthCheck::DTI("nNetwork::RpcNetSystem_HealthCheck", &::cRemoteCall::DTI, 16ul, 0u, 0u);

inline nNetwork::RpcNetSystem_Leave::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_Leave::MyDTI nNetwork::RpcNetSystem_Leave::DTI("nNetwork::RpcNetSystem_Leave", &::cRemoteCall::DTI, 16ul, 0u, 0u);

inline nNetwork::RpcNetSystem_Entry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_Entry::MyDTI nNetwork::RpcNetSystem_Entry::DTI("nNetwork::RpcNetSystem_Entry", &::cRemoteCall::DTI, 16ul, 0u, 0u);

inline nNetwork::RpcNetSystem_Match::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_Match::MyDTI nNetwork::RpcNetSystem_Match::DTI("nNetwork::RpcNetSystem_Match", &::cRemoteCall::DTI, 24ul, 0u, 0u);

inline nNetwork::RpcNetSystem_Terminate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_Terminate::MyDTI nNetwork::RpcNetSystem_Terminate::DTI("nNetwork::RpcNetSystem_Terminate", &::cRemoteCall::DTI, 24ul, 0u, 0u);

inline nNetwork::RpcNetSystem_Config::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::RpcNetSystem_Config::MyDTI nNetwork::RpcNetSystem_Config::DTI("nNetwork::RpcNetSystem_Config", &::cRemoteCall::DTI, 80ul, 0u, 0u);

inline void* nNetwork::RpcNetSystem_Entry::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::RpcNetSystem_Entry::DTI)->memAlloc(sz, align, ::nNetwork::RpcNetSystem_Entry::DTI.getID());
}

