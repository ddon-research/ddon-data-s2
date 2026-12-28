// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkSession.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetBuffer.h"
#include "../MT/MtNetContext.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtNetSession.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cRemoteCall.h"
#include "nNetworkCallback.h"
#include "nNetworkConnect.h"
#include "nNetworkDatabase.h"
#include "nNetworkMatch.h"
#include "nNetworkProtocol.h"
#include "nNetworkRemoteCalls.h"
#include "nNetworkRoute.h"
#include "nNetworkSessionDriver.h"
#include "nNetworkSessionListener.h"
#include "nNetworkTagChecker.h"
#include "nNetworkTransport.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::Session::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Session::MyDTI nNetwork::Session::DTI("nNetwork::Session", &::MtObject::DTI, 8360ul, 0u, 0u);

MtObject* nNetwork::Session::MyDTI::newInstance() const {
    return new (16u) Session;
}

nNetwork::Session::~Session() {
    (::sNetwork::mpInstance)->::sNetwork::clearReceiveCallback(1u);
    (::sNetwork::mpInstance)->::sNetwork::clearReceiveCallback(3u);
    removeDriver();
    if (mpDatabase != nullptr) {
        delete mpDatabase;
        mpDatabase = nullptr;
    }
    if (mpConnect != nullptr) {
        delete mpConnect;
        mpConnect = nullptr;
    }
    if (mpTransport != nullptr) {
        delete mpTransport;
        mpTransport = nullptr;
    }
    if (mpMatch == nullptr) {
        return;
    }
    delete mpMatch;
    mpMatch = nullptr;
}

void nNetwork::Session::removeDriver() {
    if (mDriver.getState() == 0) {
        return;
    }
    mDriver.removeDriver();
    mpConnect->removeRouteAll();
    mpConnect->removeDriver();
    mpDatabase->deleteMemberDataAll();
    mUserIndex = 0;
    mService = 0;
    mTagChecker.final();
    onFinalize();
}

void nNetwork::Session::setup() {
    mpPool = &sNetwork::mpInstance->mTransportPool;
    mpDatabase = new (16) SessionDatabase;
    mpConnect = new (16) Connect;
    mpTransport = new (16) Transport;
    mpMatch = new (16) Match;
    ProtocolStandard* p_common = new (16) ProtocolStandard("[P00]PROTOCOL_COMMON", false);
    p_common->mRedundancy = 1;
    mpTransport->setProtocol(0, p_common);
    ProtocolStandard* p_system = new (16) ProtocolStandard("[P03]PROTOCOL_SYSTEM", true);
    p_system->mRedundancy = 0;
    mpTransport->setProtocol(3, p_system);
}

void nNetwork::Session::updateUniqueId() {
    MtNetContext* pcon = (::sNetwork::mpInstance)->::sNetwork::getContext(mUserIndex, static_cast<s32>(mService));
    if (pcon == nullptr) {
        return;
    }
    pcon->getUniqueId(&mUniqueId);
}

void nNetwork::Session::move() {
    mDriver.move();
    mpMatch->move();
}

void nNetwork::Session::updateMute(s32 member_index) {
}

void nNetwork::Session::send() {
    if (mpTransport == nullptr) {
        return;
    }
    mpTransport->move();
}

void nNetwork::Session::recv() {
    mCallback.begin();
    if (mpConnect != nullptr) {
        mpConnect->move();
    }
    mCallback.move();
}

void nNetwork::Session::dbgGetSummary(MtString& sum) {
}

void nNetwork::Session::dbgPrintLog() {
}

void nNetwork::Session::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUserIndex", &mUserIndex, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mService", &mService, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDriver", static_cast<MtObject*>(&mDriver), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpDatabase", reinterpret_cast<MtObject* *>(&mpDatabase), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpConnect", reinterpret_cast<MtObject* *>(&mpConnect), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mpTransport", reinterpret_cast<MtObject* *>(&mpTransport), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCallback", static_cast<MtObject*>(&mCallback), 0u, 0u);
}

MtUI* nNetwork::Session::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

bool nNetwork::Session::addListener(nNetwork::SessionListener* p) {
    if (p == nullptr) {
        return true;
    }
    for (u32 i = 0; i < MAX_NUM_LISTENER; i++) {
        if (mpListener[i] == p) {
            return true;
        }
    }
    for (u32 i = 0; i < MAX_NUM_LISTENER; i++) {
        if (mpListener[i] == nullptr) {
            mpListener[i] = p;
            return true;
        }
    }
    return false;
}

void nNetwork::Session::removeListener(nNetwork::SessionListener* p) {
    if (p == mpListener[0]) {
        mpListener[0] = nullptr;
    }
    if (p == mpListener[1]) {
        mpListener[1] = nullptr;
    }
    if (p == mpListener[2]) {
        mpListener[2] = nullptr;
    }
    if (p == mpListener[3]) {
        mpListener[3] = nullptr;
    }
    if (p == mpListener[4]) {
        mpListener[4] = nullptr;
    }
    if (p == mpListener[5]) {
        mpListener[5] = nullptr;
    }
    if (p == mpListener[6]) {
        mpListener[6] = nullptr;
    }
    if (p == mpListener[7]) {
        mpListener[7] = nullptr;
    }
    if (p == mpListener[8]) {
        mpListener[8] = nullptr;
    }
    if (p == mpListener[9]) {
        mpListener[9] = nullptr;
    }
    if (p == mpListener[10]) {
        mpListener[10] = nullptr;
    }
    if (p == mpListener[11]) {
        mpListener[11] = nullptr;
    }
    if (p == mpListener[12]) {
        mpListener[12] = nullptr;
    }
    if (p == mpListener[13]) {
        mpListener[13] = nullptr;
    }
    if (p == mpListener[14]) {
        mpListener[14] = nullptr;
    }
    if (p == mpListener[15]) {
        mpListener[15] = nullptr;
    }
}

void nNetwork::Session::put(const void* buf, s32 size, s32 dst, u32 option, u32 callback_index) {
    s32 tag = 0;
    if ((option & 0x110) == 0x110) {
        if (mpDatabase->isOnline()) {
            tag = sceAtomicIncrement32(reinterpret_cast<s32*>(&mpDatabase->mMemberList[mpDatabase->getSelfIndex()].mTag)) + 1;
        }
    }
    if (option & 0x20) {
        if (static_cast<u32>(dst) < 16) {
            mpTransport->put(buf, size, dst, option, callback_index, tag);
        }
        return;
    }
    if (!mpDatabase->isOnline()) {
        if (dst == SEND_LOCAL || dst == SEND_ALL) {
            mCallback.receive(callback_index, -1, -1, buf, size);
        }
        return;
    }
    if (dst <= SEND_LOCAL) {
        if (dst == mpDatabase->getSelfIndex() || dst == SEND_LOCAL) {
            mCallback.receive(callback_index, -1, mpDatabase->getSelfIndex(), buf, size);
        } else if (mpDatabase->isValid(dst)) {
            s32 route_index = mpDatabase->getRouteIndex(dst);
            if (route_index >= 0) {
                mpTransport->put(buf, size, route_index, option, callback_index, tag);
            }
        }
    } else {
        for (s32 mem = 0; mem < 16; mem++) {
            if (mem != mpDatabase->getSelfIndex() && checkDst(mem, dst)) {
                s32 route_index = mpDatabase->getRouteIndex(mem);
                if (route_index >= 0) {
                    mpTransport->put(buf, size, route_index, option, callback_index, tag);
                }
            }
        }
        if (checkDst(mpDatabase->getSelfIndex(), dst)) {
            mCallback.receive(callback_index, -1, mpDatabase->isOnline() ? mpDatabase->getSelfIndex() : -1, buf, size);
        }
    }
}

bool nNetwork::Session::callback(u32 callback_index, s32 route_index, const void* data_ptr, u32 data_size) {
    if (route_index > -1) {
        return mCallback.receive(callback_index, route_index, mpDatabase->mRouteList[route_index].mMemberIndex, data_ptr, data_size);
    } else {
        if ((mpDatabase->mAttribute & 1u) != 0) {
            return mCallback.receive(callback_index, route_index, mpDatabase->mSelfIndex, data_ptr, data_size);
        } else {
            return mCallback.receive(callback_index, route_index, -1, data_ptr, data_size);
        }
    }
}

bool nNetwork::Session::checkDst(s32 member_index, s32 dst) const {
    if (static_cast<u32>(member_index) >= 16) {
        return false;
    }
    if (!mpDatabase->isValid(member_index)) {
        return false;
    }
    if (dst == SEND_LOCAL) {
        return mpDatabase->isMySelf(member_index);
    }
    if (dst & SEND_X_SELF) {
        if (mpDatabase->isMySelf(member_index)) {
            return false;
        }
    }
    if (dst & SEND_X_MUTE) {
        if (mpDatabase->isMute(member_index)) {
            return false;
        }
    }
    if (dst & SEND_X_REST) {
        if (mpDatabase->isRestrict(member_index)) {
            return false;
        }
    }
    if (dst <= SEND_MEMBER_MASK) {
        return member_index == dst;
    }
    if (dst & SEND_ALL) {
        return true;
    }
    u32 group_attr = (dst & SEND_GROUP_MASK) >> SEND_GROUP_SHIFT;
    return (mpDatabase->getGroup(member_index) & group_attr) != 0;
}

void nNetwork::Session::onDrop(MtNetError* err) {
    if (mDriver.getState() == 6) {
        return;
    }
    if ((mAttr & ATTR_FAIL_BEFORE_DROP) != 0) {
        if (mDriver.getState() == 3) {
            onCreateComplete(false, err);
        }
        if (mDriver.getState() == 4) {
            onSearchComplete(false, err);
        }
        if (mDriver.getState() == 5) {
            onJoinComplete(false, err);
        }
        if (mDriver.getState() == 9) {
            onLockComplete(false, mpDatabase->isLock(), err);
        }
    }
    if (err != nullptr) {
        mLastError = *err;
    }
    sNetwork::getInstance()->procError(err);
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onDrop(err);
        }
    }
}

void nNetwork::Session::onCreateComplete(bool flag, MtNetError* err) {
    if (mDriver.getState() == 6) {
        return;
    }
    if (err != nullptr) {
        mLastError = *err;
    } else {
        memset(&mLastError, 0, sizeof(mLastError));
    }
    sNetwork::getInstance()->procError(err);
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onCreateComplete(flag, err);
        }
    }
}

void nNetwork::Session::onSearchComplete(bool flag, MtNetError* err) {
    if (mDriver.getState() == 6) {
        return;
    }
    if (err != nullptr) {
        mLastError = *err;
    } else {
        memset(&mLastError, 0, sizeof(mLastError));
    }
    sNetwork::getInstance()->procError(err);
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onSearchComplete(flag, err);
        }
    }
}

void nNetwork::Session::onJoinComplete(bool flag, MtNetError* err) {
    if (mDriver.getState() == 6) {
        return;
    }
    if (err != nullptr) {
        mLastError = *err;
    } else {
        memset(&mLastError, 0, sizeof(mLastError));
    }
    sNetwork::getInstance()->procError(err);
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onJoinComplete(flag, err);
        }
    }
}

void nNetwork::Session::onLockComplete(bool flag, bool lock, MtNetError* err) {
    if (mDriver.getState() == 6) {
        return;
    }
    if (err != nullptr) {
        mLastError = *err;
    } else {
        memset(&mLastError, 0, sizeof(mLastError));
    }
    sNetwork::getInstance()->procError(err);
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onLockComplete(flag, lock, err);
        }
    }
}

void nNetwork::Session::onEntryMember(s32 index, bool entry) {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onEntryMember(index, entry);
        }
    }
}

void nNetwork::Session::onLeaveMember(s32 index, MtNetSession::Member* member) {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onLeaveMember(index, member);
        }
    }
}

void nNetwork::Session::onSearchResult(MtNetSession::SearchResultList* list) {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* listener[16];
    memcpy(listener, mpListener, sizeof(listener));
    for (u32 i = 0; i < 16; i++) {
        if (listener[i] != nullptr) {
            listener[i]->onSearchResult(list);
        }
    }
}

void nNetwork::Session::onMatch() {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onMatch();
        }
    }
}

void nNetwork::Session::onTerminate() {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onTerminate();
        }
    }
}

void nNetwork::Session::onGameStart() {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onGameStart();
        }
    }
}

void nNetwork::Session::onGameEnd() {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onGameEnd();
        }
    }
}

void nNetwork::Session::onJoinMember(s32 index, MtNetSession::Member* member) {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onJoinMember(index, member);
        }
    }
}

void nNetwork::Session::onHostMemberChange(s32 index, MtNetSession::Member* member) {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onHostMemberChange(index, member);
        }
    }
}

void nNetwork::Session::onInviteComplete() {
    if (mDriver.getState() == 6) {
        return;
    }
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onInviteComplete();
        }
    }
}

void nNetwork::Session::sendMessage(s32 index, cRemoteCall& call) {
    u8 buffer[1024];
    MtMemoryStream stream(static_cast<void*>(buffer), 1024u, 2u);
    ::cRemoteCall::writeOut(stream, call);
    u8* t2 = stream.mBuffer;
    u32 t3 = stream.::MtMemoryStream::getPosition();
    put(static_cast<const void*>(t2), static_cast<s32>(t3), index, 16u, 3u);
}

void nNetwork::Session::recvMessage(s32 index, const void* data_ptr, u32 data_size) {
    MtNetError t0;
    MtMemoryStream stream(const_cast<void*>(data_ptr), data_size, MtMemoryStream::MODE_READ);
    cRemoteCall* prpc = cRemoteCall::newInstance(stream);
    if (prpc != nullptr) {
        if (prpc->getDTI().getID() == RpcNetSystem_Leave::DTI.getID()) {
            nNetwork::Route& t1 = mpDatabase->mRouteList[mpDatabase->getRouteIndex(index)];
            t0 = MtNetError{MtNetError::SOCKET_DISCONNECT_PEER, MtNetError::ECAUSE_NONE, MtNetError::GENERAL};
            t1.setFatal(t0);
        }
        mpMatch->process(index, prpc);
        mTagChecker.process(index, prpc);
        delete prpc;
    }
}

const MtDTI& nNetwork::Session::getDTI() const {
    return nNetwork::Session::DTI;
}

inline nNetwork::Session::Session() {
    // unproven
    mAttr = ATTR_CHECK_ID_ALL;
    mUserIndex = 0;
    mService = 0;
    mpPool = nullptr;
    mpDatabase = nullptr;
    mpTransport = nullptr;
    mpConnect = nullptr;
    mpMatch = nullptr;
    for (u32 i = 0; i < 16; i++) {
        mpListener[i] = nullptr;
    }
    mCallback.setup(this);
    mReceiver.setup(this, &nNetwork::Session::recvMessage);
    mCallback.set(3, &mReceiver, false, false);
    mDriver.setup(this);
    mTagChecker.setup(this);
}

inline void nNetwork::Session::onFinalize() {
    nNetwork::SessionListener* list[16];
    memcpy(list, mpListener, sizeof(list));
    for (u32 i = 0; i < 16; i++) {
        if (list[i] != nullptr) {
            list[i]->onFinalize();
        }
    }
}

inline void* nNetwork::Session::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::nNetwork::Session::DTI)->memAlloc(sz, align, ::nNetwork::Session::DTI.getID());
}

template void nNetwork::Receiver<nNetwork::Session>::receive(int, const void*, unsigned int);

