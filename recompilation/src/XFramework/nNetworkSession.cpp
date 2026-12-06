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
#include "nNetworkRoute.h"
#include "nNetworkSessionDriver.h"
#include "nNetworkTagChecker.h"
#include "nNetworkTransport.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nNetwork::Session::getDTI() const {
    return nNetwork::Session::DTI;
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

__attribute__((weak)) void nNetwork::Session::setup() {
    DDON_STUB("nNetwork::Session::setup")
    /* stub */
}

void nNetwork::Session::move() {
    mDriver.move();
    mpMatch->move();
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

__attribute__((weak)) void nNetwork::Session::dbgGetSummary(MtString& sum) {
}

__attribute__((weak)) void nNetwork::Session::dbgPrintLog() {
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

bool nNetwork::Session::addListener(nNetwork::SessionListener* p) {
    // Approximate from the ELF
    bool b0_0;
    nNetwork::SessionListener* * p0_1;
    unsigned int i0_2;
    if (p == nullptr) {
        return true;
    } else {
        b0_0 = true;
        p0_1 = &mpListener[0];
        i0_2 = 0;
    }
    for (;;) {
        if (p == (*p0_1)) {
            return b0_0;
        } else {
            if ((i0_2 + 1u) <= 15u) {
                p0_1 += 1;
                i0_2 += 1u;
            } else {
                break;
            }
        }
    }
    unsigned int i2_1 = 0;
    for (nNetwork::SessionListener* * p2_3 = &mpListener[0]; i2_1 <= 15u; i2_1 += 1u, p2_3 += 1) {
        if ((*p2_3) == nullptr) {
            *p2_3 = p;
            return b0_0;
        }
    }
    return false;
}

void nNetwork::Session::removeListener(nNetwork::SessionListener* p) {
    // Approximate from the ELF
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

__attribute__((weak)) void nNetwork::Session::put(const void* buf, s32 size, s32 dst, u32 option, u32 callback_index) {
    DDON_STUB("nNetwork::Session::put")
    /* stub */
}

__attribute__((weak)) bool nNetwork::Session::checkDst(s32 member_index, s32 dst) const {
    DDON_STUB("nNetwork::Session::checkDst")
    return {};
}

__attribute__((weak)) void nNetwork::Session::updateMute(s32 member_index) {
}

void nNetwork::Session::sendMessage(s32 index, cRemoteCall& call) {
    // Approximate from the ELF
    u8 buffer[1024];
    MtMemoryStream stream(static_cast<void*>(buffer), 1024u, 2u);
    ::cRemoteCall::writeOut(stream, call);
    u8* t2 = stream.mBuffer;
    u32 t3 = stream.::MtMemoryStream::getPosition();
    put(static_cast<const void*>(t2), static_cast<s32>(t3), index, 16u, 3u);
}

__attribute__((weak)) void nNetwork::Session::recvMessage(s32 index, const void* data_ptr, u32 data_size) {
    DDON_STUB("nNetwork::Session::recvMessage")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::removeDriver() {
    DDON_STUB("nNetwork::Session::removeDriver")
    /* stub */
}

void nNetwork::Session::updateUniqueId() {
    MtNetContext* pcon = (::sNetwork::mpInstance)->::sNetwork::getContext(mUserIndex, static_cast<s32>(mService));
    if (pcon == nullptr) {
        return;
    }
    pcon->getUniqueId(&mUniqueId);
}

__attribute__((weak)) void nNetwork::Session::onCreateComplete(bool flag, MtNetError* err) {
    DDON_STUB("nNetwork::Session::onCreateComplete")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onSearchComplete(bool flag, MtNetError* err) {
    DDON_STUB("nNetwork::Session::onSearchComplete")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onJoinComplete(bool flag, MtNetError* err) {
    DDON_STUB("nNetwork::Session::onJoinComplete")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onLockComplete(bool flag, bool lock, MtNetError* err) {
    DDON_STUB("nNetwork::Session::onLockComplete")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onJoinMember(s32 index, MtNetSession::Member* member) {
    DDON_STUB("nNetwork::Session::onJoinMember")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onEntryMember(s32 index, bool entry) {
    DDON_STUB("nNetwork::Session::onEntryMember")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onLeaveMember(s32 index, MtNetSession::Member* member) {
    DDON_STUB("nNetwork::Session::onLeaveMember")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onHostMemberChange(s32 index, MtNetSession::Member* member) {
    DDON_STUB("nNetwork::Session::onHostMemberChange")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onSearchResult(MtNetSession::SearchResultList* list) {
    DDON_STUB("nNetwork::Session::onSearchResult")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onInviteComplete() {
    DDON_STUB("nNetwork::Session::onInviteComplete")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onDrop(MtNetError* err) {
    DDON_STUB("nNetwork::Session::onDrop")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onMatch() {
    DDON_STUB("nNetwork::Session::onMatch")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onTerminate() {
    DDON_STUB("nNetwork::Session::onTerminate")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onGameStart() {
    DDON_STUB("nNetwork::Session::onGameStart")
    /* stub */
}

__attribute__((weak)) void nNetwork::Session::onGameEnd() {
    DDON_STUB("nNetwork::Session::onGameEnd")
    /* stub */
}

inline nNetwork::Session::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Session::MyDTI nNetwork::Session::DTI("nNetwork::Session", &::MtObject::DTI, 8360ul, 0u, 0u);

__attribute__((weak)) MtObject* nNetwork::Session::MyDTI::newInstance() const {
    DDON_STUB("nNetwork::Session::MyDTI::newInstance")
    return nullptr;
}

