// Reconstructed from the game's DWARF debug information.
#include <new>
#include <net.h>
#include <string.h>
#include "MtNetPS4PsnSocket.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtNetSocket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtNet::PS4Psn::Socket::~Socket() {
    if (mSocket > -1) {
        ::sceNetSocketClose(mSocket);
        mSocket = -1;
        mIsEnable = false;
    }
}

void MtNet::PS4Psn::Socket::createProperty(MtPropertyList& s) {
    this->::MtNetObject::createProperty(s);
}

__attribute__((weak)) void MtNet::PS4Psn::Socket::setIpAddressAny(MtNetIpAddress* addr) {
    DDON_STUB("MtNet::PS4Psn::Socket::setIpAddressAny")
    /* stub */
}

__attribute__((weak)) bool MtNet::PS4Psn::Socket::isIpAddressAny(const MtNetIpAddress* addr) {
    DDON_STUB("MtNet::PS4Psn::Socket::isIpAddressAny")
    return {};
}

__attribute__((weak)) void MtNet::PS4Psn::Socket::setIpAddressBroadcast(MtNetIpAddress* addr) {
    DDON_STUB("MtNet::PS4Psn::Socket::setIpAddressBroadcast")
    /* stub */
}

__attribute__((weak)) bool MtNet::PS4Psn::Socket::isIpAddressBroadcast(const MtNetIpAddress* addr) {
    DDON_STUB("MtNet::PS4Psn::Socket::isIpAddressBroadcast")
    return {};
}

bool MtNet::PS4Psn::Socket::isEable() const {
    return mIsEnable;
}

__attribute__((weak)) void MtNet::PS4Psn::Socket::getInfoSelf(MtNetAddress* self) const {
    DDON_STUB("MtNet::PS4Psn::Socket::getInfoSelf")
    /* stub */
}

__attribute__((weak)) void MtNet::PS4Psn::Socket::getInfoPeer(MtNetAddress* peer) const {
    DDON_STUB("MtNet::PS4Psn::Socket::getInfoPeer")
    /* stub */
}

s32 MtNet::PS4Psn::Socket::getType() const {
    return mType;
}

__attribute__((weak)) s32 MtNet::PS4Psn::Socket::startConnect(MtNetAddress* peer) {
    DDON_STUB("MtNet::PS4Psn::Socket::startConnect")
    return {};
}

__attribute__((weak)) s32 MtNet::PS4Psn::Socket::pollConnect() {
    if (isFatal()) {
        MtNetError err;
        getFatal(&err);
        return err.mNo;
    }
    
    if (mType == TYPE_UDP) {
        setFatal(MtNetError::SOCKET_NOT_PROVIDED, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        return MtNetError::SOCKET_NOT_PROVIDED;
    }
    
    SceNetSockaddrIn inet_addr = {};
    inet_addr.sin_family = 2;
    __builtin_memcpy(&inet_addr.sin_addr, mAddressPeer.mIpAddress.mData, sizeof(inet_addr.sin_addr));
    inet_addr.sin_port = MtNetByteOrder::hostToNet16(mAddressPeer.mPort.mData);
    s32 ret = ::sceNetConnect(mSocket, reinterpret_cast<const SceNetSockaddr*>(&inet_addr), sizeof(inet_addr));
    if (ret < 0) {
        switch (*::sceNetErrnoLoc()) {
        case 0x24:
        case 0x25:
            return 0;
        case 0x38:
            mIsEnable = true;
            return 1;
        default:
            setFatal(MtNetError::SOCKET_CONNECT, *::sceNetErrnoLoc(), ret);
            return MtNetError::SOCKET_CONNECT;
        }
    }
    return 0;
}

__attribute__((weak)) s32 MtNet::PS4Psn::Socket::listen(MtNetAddress* self) {
    DDON_STUB("MtNet::PS4Psn::Socket::listen")
    return {};
}

__attribute__((weak)) s32 MtNet::PS4Psn::Socket::accept(MtNetSocket* * accept_socket) {
    DDON_STUB("MtNet::PS4Psn::Socket::accept")
    return {};
}

__attribute__((weak)) s32 MtNet::PS4Psn::Socket::receive(MtNetAddress* peer, void* buf_ptr, s32 buf_size) {
    DDON_STUB("MtNet::PS4Psn::Socket::receive")
    return {};
}

__attribute__((weak)) s32 MtNet::PS4Psn::Socket::send(const MtNetAddress* peer, const void* data_ptr, s32 data_size) {
    s32 ret = -1;
    if (mType == TYPE_UDP) {
        if (!peer) {
            setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
            return MtNetError::SOCKET_INVALID_ARGUMENT;
        }
    
        SceNetSockaddrIn inet_addr = {};
        inet_addr.sin_family = 2;
        __builtin_memcpy(&inet_addr.sin_addr, peer->mIpAddress.mData, sizeof(inet_addr.sin_addr));
        inet_addr.sin_port = MtNetByteOrder::hostToNet16(peer->mPort.mData);
        ret = ::sceNetSendto(mSocket, data_ptr, data_size, 0,
                             reinterpret_cast<const SceNetSockaddr*>(&inet_addr), sizeof(inet_addr));
    }
    if (mType == TYPE_TCP) {
        ret = ::sceNetSend(mSocket, data_ptr, data_size, 0);
    }
    
    if (ret < 0) {
        switch (*::sceNetErrnoLoc()) {
        case 0x23:
            return 0;
        case 0x33:
        case 0x40:
            setFatal(MtNetError::SOCKET_SEND_PEER, *::sceNetErrnoLoc(), ret);
            return MtNetError::SOCKET_SEND_PEER;
        default:
            setFatal(MtNetError::SOCKET_SEND_SELF, *::sceNetErrnoLoc(), ret);
            return MtNetError::SOCKET_SEND_SELF;
        }
    }
    return ret;
}

MtNet::PS4Psn::Socket::Socket(s32 type, u32 option) {
    DDON_STUB("MtNet::PS4Psn::Socket::Socket")
    /* stub */
}

__attribute__((weak)) void MtNet::PS4Psn::Socket::setOption() {
    DDON_STUB("MtNet::PS4Psn::Socket::setOption")
    /* stub */
}

