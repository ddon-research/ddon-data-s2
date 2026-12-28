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

MtNet::PS4Psn::Socket::Socket(s32 type, u32 option) {
    mAddressPeer.mIpAddress.mData[2] = 0;
    mAddressPeer.mIpAddress.mData[3] = 0;
    mAddressPeer.mPort.mData = 0;
    mAddressSelf.mIpAddress.mData[0] = 0;
    mAddressSelf.mIpAddress.mData[1] = 0;
    mAddressSelf.mIpAddress.mData[2] = 0;
    mAddressSelf.mIpAddress.mData[3] = 0;
    mAddressSelf.mPort.mData = 0;
    mAddressPeer.mIpAddress.mData[0] = 0;
    mAddressPeer.mIpAddress.mData[1] = 0;
    mSocket = -1;
    mType = type;
    mOption = option;
    ::memset(static_cast<void*>(&mTempRecvBuffer[0]), 0, 1537ul);
    if (mFatal.mNo == 0) {
        SceNetId t0 = ::sceNetSocket("PS4PsnSocket", 2, (type == 2) ? 2 : 1, 0);
        if (t0 > -1) {
            mSocket = t0;
        } else {
            setFatal(-2147418063, *::sceNetErrnoLoc(), t0);
        }
        setOption();
    } else {
        setOption();
    }
}

void MtNet::PS4Psn::Socket::setOption() {
    if (isFatal() || mSocket < 0) {
        return;
    }
    int ival = 1;
    s32 ret = sceNetSetsockopt(mSocket, SCE_NET_SOL_SOCKET, SCE_NET_SO_NBIO, &ival, sizeof(ival));
    if (ret < 0) {
        setFatal(MtNetError::SOCKET_SET_OPTION, sce_net_errno, ret);
        return;
    }
    ival = 1;
    ret = sceNetSetsockopt(mSocket, SCE_NET_SOL_SOCKET, SCE_NET_SO_REUSEADDR, &ival, sizeof(ival));
    if (ret < 0) {
        setFatal(MtNetError::SOCKET_SET_OPTION, sce_net_errno, ret);
        return;
    }
    if (mType == TYPE_TCP) {
        if ((mOption & OPTION_TCP_NO_DELAY) != 0) {
            ival = 1;
            ret = sceNetSetsockopt(mSocket, SCE_NET_IPPROTO_TCP, SCE_NET_TCP_NODELAY, &ival, sizeof(ival));
            if (ret < 0) {
                setFatal(MtNetError::SOCKET_SET_OPTION, sce_net_errno, ret);
                return;
            }
        }
        ival = 0x8000;
        ret = sceNetSetsockopt(mSocket, SCE_NET_SOL_SOCKET, SCE_NET_SO_SNDBUF, &ival, sizeof(ival));
        if (ret < 0) {
            setFatal(MtNetError::SOCKET_SET_OPTION, sce_net_errno, ret);
            return;
        }
        ival = 0x8000;
        ret = sceNetSetsockopt(mSocket, SCE_NET_SOL_SOCKET, SCE_NET_SO_RCVBUF, &ival, sizeof(ival));
        if (ret < 0) {
            setFatal(MtNetError::SOCKET_SET_OPTION, sce_net_errno, ret);
            return;
        }
    }
    if (mType == TYPE_UDP) {
        ival = 1;
        ret = sceNetSetsockopt(mSocket, SCE_NET_SOL_SOCKET, SCE_NET_SO_BROADCAST, &ival, sizeof(ival));
        if (ret < 0) {
            setFatal(MtNetError::SOCKET_SET_OPTION, sce_net_errno, ret);
            return;
        }
    }
}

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

void MtNet::PS4Psn::Socket::setIpAddressAny(MtNetIpAddress* addr) {
    if (addr != nullptr) {
        u32 addr_any = 0;
        *reinterpret_cast<u32*>(addr->mData) = addr_any;
    }
}

bool MtNet::PS4Psn::Socket::isIpAddressAny(const MtNetIpAddress* addr) {
    if (addr == nullptr) {
        return false;
    }
    u32 addr_any = 0;
    for (u32 t0 = 0; t0 < sizeof(addr->mData); t0++) {
        if (addr->mData[t0] != reinterpret_cast<const u8*>(&addr_any)[t0]) {
            return false;
        }
    }
    return true;
}

void MtNet::PS4Psn::Socket::setIpAddressBroadcast(MtNetIpAddress* addr) {
    if (addr != nullptr) {
        u32 addr_bro = 0xFFFFFFFF;
        *reinterpret_cast<u32*>(addr->mData) = addr_bro;
    }
}

bool MtNet::PS4Psn::Socket::isIpAddressBroadcast(const MtNetIpAddress* addr) {
    if (addr == nullptr) {
        return false;
    }
    u32 addr_bro = 0xFFFFFFFF;
    for (u32 t0 = 0; t0 < sizeof(addr->mData); t0++) {
        if (addr->mData[t0] != reinterpret_cast<const u8*>(&addr_bro)[t0]) {
            return false;
        }
    }
    return true;
}

bool MtNet::PS4Psn::Socket::isEable() const {
    return mIsEnable;
}

void MtNet::PS4Psn::Socket::getInfoSelf(MtNetAddress* self) const {
    if (self == nullptr) {
        return;
    }
    *self = mAddressSelf;
}

void MtNet::PS4Psn::Socket::getInfoPeer(MtNetAddress* peer) const {
    if (peer == nullptr) {
        return;
    }
    *peer = mAddressPeer;
}

s32 MtNet::PS4Psn::Socket::getType() const {
    return mType;
}

s32 MtNet::PS4Psn::Socket::startConnect(MtNetAddress* peer) {
    s32 ret;
    SceNetSockaddrIn inet_addr;
    SceNetSockInfo info;
    if (isFatal()) {
        MtNetError err;
        getFatal(&err);
        return err.mNo;
    }
    if (mType == TYPE_UDP) {
        setFatal(MtNetError::SOCKET_NOT_PROVIDED, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        return MtNetError::SOCKET_NOT_PROVIDED;
    }
    if (peer == nullptr) {
        setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        return MtNetError::SOCKET_INVALID_ARGUMENT;
    }
    mAddressPeer = *peer;
    memset(&inet_addr, 0, sizeof(inet_addr));
    inet_addr.sin_family = SCE_NET_AF_INET;
    memcpy(&inet_addr.sin_addr, mAddressPeer.mIpAddress.mData, sizeof(inet_addr.sin_addr));
    inet_addr.sin_port = MtNetByteOrder::hostToNet16(mAddressPeer.mPort.mData);
    ret = ::sceNetConnect(mSocket, reinterpret_cast<const SceNetSockaddr*>(&inet_addr), sizeof(inet_addr));
    if (ret < 0) {
        switch (*::sceNetErrnoLoc()) {
        case SCE_NET_EINPROGRESS:
        case SCE_NET_EALREADY:
        case SCE_NET_EISCONN:
            break;
        default:
            setFatal(MtNetError::SOCKET_CONNECT, *::sceNetErrnoLoc(), ret);
            return MtNetError::SOCKET_CONNECT;
        }
    }
    ret = ::sceNetGetSockInfo(mSocket, &info, 1, 0);
    if (ret < 0) {
        setFatal(MtNetError::SOCKET_GET_OPTION, *::sceNetErrnoLoc(), ret);
        return MtNetError::SOCKET_GET_OPTION;
    }
    memcpy(mAddressSelf.mIpAddress.mData, &info.local_adr, sizeof(info.local_adr));
    mAddressSelf.mPort.mData = info.local_port;
    return 1;
}

s32 MtNet::PS4Psn::Socket::pollConnect() {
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

s32 MtNet::PS4Psn::Socket::listen(MtNetAddress* self) {
    if (isFatal()) {
        MtNetError err;
        getFatal(&err);
        return err.mNo;
    }
    if (self == nullptr) {
        setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, 0, MtNetError::GENERAL);
        return MtNetError::SOCKET_INVALID_ARGUMENT;
    }
    mAddressSelf = *self;
    SceNetSockaddrIn inet_addr;
    memset(&inet_addr, 0, sizeof(inet_addr));
    inet_addr.sin_family = SCE_NET_AF_INET;
    memcpy(&inet_addr.sin_addr, &mAddressSelf.mIpAddress, sizeof(inet_addr.sin_addr));
    inet_addr.sin_port = MtNetByteOrder::hostToNet16(mAddressSelf.mPort.mData);
    s32 ret = sceNetBind(mSocket, reinterpret_cast<SceNetSockaddr*>(&inet_addr), sizeof(inet_addr));
    if (ret < 0) {
        setFatal(MtNetError::SOCKET_BIND, sce_net_errno, ret);
        return MtNetError::SOCKET_BIND;
    }
    switch (mType) {
    case TYPE_UDP:
        mIsEnable = true;
        break;
    case TYPE_TCP:
        ret = sceNetListen(mSocket, 3);
        if (ret < 0) {
            setFatal(MtNetError::SOCKET_LISTEN, sce_net_errno, ret);
            return MtNetError::SOCKET_LISTEN;
        }
        break;
    }
    return 1;
}

s32 MtNet::PS4Psn::Socket::accept(MtNetSocket* * accept_socket) {
    s32 ret;
    SceNetSockaddrIn inet_addr;
    SceNetSockInfo info;
    SceNetSocklen_t len;
    MtNet::PS4Psn::Socket* newsock;
    MtNetError err;
    if (isFatal()) {
        getFatal(&err);
        return err.mNo;
    }
    if (mType == TYPE_UDP) {
        setFatal(MtNetError::SOCKET_NOT_PROVIDED, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        return MtNetError::SOCKET_NOT_PROVIDED;
    }
    if (accept_socket == nullptr) {
        setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        return MtNetError::SOCKET_INVALID_ARGUMENT;
    }
    len = sizeof(inet_addr);
    ret = ::sceNetAccept(mSocket, reinterpret_cast<SceNetSockaddr*>(&inet_addr), &len);
    if (ret < 0) {
        if (*::sceNetErrnoLoc() == SCE_NET_EWOULDBLOCK) {
            return 0;
        }
        setFatal(MtNetError::SOCKET_ACCEPT, *::sceNetErrnoLoc(), ret);
        return MtNetError::SOCKET_ACCEPT;
    }
    newsock = new (16u) MtNet::PS4Psn::Socket();
    if (newsock == nullptr) {
        setFatal(MtNetError::SOCKET_CREATE_DESCRIPTOR, MtNetError::ECAUSE_NONE, MtNetError::GENERAL);
        return MtNetError::SOCKET_CREATE_DESCRIPTOR;
    }
    newsock->commonConstructor(mType, mOption);
    newsock->mSocket = ret;
    newsock->setOption();
    newsock->mIsEnable = true;
    ret = ::sceNetGetSockInfo(newsock->mSocket, &info, 1, 0);
    if (ret < 0) {
        delete newsock;
        setFatal(MtNetError::SOCKET_GET_OPTION, *::sceNetErrnoLoc(), ret);
        return MtNetError::SOCKET_GET_OPTION;
    }
    memcpy(newsock->mAddressSelf.mIpAddress.mData, &info.local_adr, sizeof(info.local_adr));
    newsock->mAddressSelf.mPort.mData = info.local_port;
    memcpy(newsock->mAddressPeer.mIpAddress.mData, &info.local_adr + 1, sizeof(info.local_adr));
    newsock->mAddressPeer.mPort.mData = *(&info.local_port + 1);
    *accept_socket = newsock;
    return 1;
}

s32 MtNet::PS4Psn::Socket::receive(MtNetAddress* peer, void* buf_ptr, s32 buf_size) {
    s32 ret = -1;
    SceNetSockaddrIn inet_addr;
    SceNetSocklen_t len;
    MtNetError err;
    if (isFatal()) {
        getFatal(&err);
        return err.mNo;
    }
    if (mType == TYPE_UDP) {
        len = sizeof(inet_addr);
        ret = sceNetRecvfrom(mSocket, mTempRecvBuffer, sizeof(mTempRecvBuffer), 0, reinterpret_cast<SceNetSockaddr*>(&inet_addr), &len);
    }
    if (mType == TYPE_TCP) {
        if (buf_ptr == nullptr) {
            setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, 0, MtNetError::GENERAL);
            return MtNetError::SOCKET_INVALID_ARGUMENT;
        }
        ret = sceNetRecv(mSocket, buf_ptr, buf_size, 0);
    }
    if (ret < 0) {
        if (sce_net_errno == SCE_NET_EWOULDBLOCK) {
            return 0;
        }
        if (sce_net_errno == SCE_NET_EAGAIN) {
            return 0;
        }
        setFatal(MtNetError::SOCKET_RECV_SELF, sce_net_errno, ret);
        return MtNetError::SOCKET_RECV_SELF;
    }
    if (mType == TYPE_UDP) {
        if (ret == 0) {
            return 0;
        }
        if (buf_ptr == nullptr) {
            setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, 0, MtNetError::GENERAL);
            return MtNetError::SOCKET_INVALID_ARGUMENT;
        }
        if (peer == nullptr) {
            setFatal(MtNetError::SOCKET_INVALID_ARGUMENT, 0, MtNetError::GENERAL);
            return MtNetError::SOCKET_INVALID_ARGUMENT;
        }
        if (ret > buf_size) {
            return 0;
        }
        memcpy(buf_ptr, mTempRecvBuffer, ret);
        memcpy(&peer->mIpAddress, &inet_addr.sin_addr, sizeof(inet_addr.sin_addr));
        peer->mPort.mData = MtNetByteOrder::netToHost16(inet_addr.sin_port);
    }
    if (mType == TYPE_TCP) {
        if (ret == 0) {
            setFatal(MtNetError::SOCKET_DISCONNECT_PEER, 0, MtNetError::GENERAL);
            return MtNetError::SOCKET_DISCONNECT_PEER;
        }
        if (ret > buf_size) {
            setFatal(MtNetError::SOCKET_RECV_SELF, 0, MtNetError::GENERAL);
            return MtNetError::SOCKET_RECV_SELF;
        }
        if (peer != nullptr) {
            *peer = mAddressPeer;
        }
    }
    return ret;
}

s32 MtNet::PS4Psn::Socket::send(const MtNetAddress* peer, const void* data_ptr, s32 data_size) {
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

inline MtNet::PS4Psn::Socket::Socket() {
    // unproven
}

inline void MtNet::PS4Psn::Socket::commonConstructor(s32 type, u32 option) {
    // unproven
    mAddressSelf.mIpAddress.mData[0] = 0;
    mAddressSelf.mIpAddress.mData[1] = 0;
    mAddressSelf.mIpAddress.mData[2] = 0;
    mAddressSelf.mIpAddress.mData[3] = 0;
    mAddressSelf.mPort.mData = 0;
    mAddressPeer.mIpAddress.mData[0] = 0;
    mAddressPeer.mIpAddress.mData[1] = 0;
    mAddressPeer.mIpAddress.mData[2] = 0;
    mAddressPeer.mIpAddress.mData[3] = 0;
    mAddressPeer.mPort.mData = 0;
    mSocket = -1;
    mType = type;
    mOption = option;
    ::memset(static_cast<void*>(&mTempRecvBuffer[0]), 0, sizeof(mTempRecvBuffer) + sizeof(mIsEnable));
}

