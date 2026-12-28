// The host stand-in for the PS4 SDK's `<net.h>`: only
// what the units call, spelled as the SDK does (`libnet/socket.h`, C
// linkage), with `SceNetId` written out as the `int` it names
// (`libnet/nettypes.h`). The definitions are the host's.
// The address types and the send calls are the SDK's `libnet/nettypes.h`,
// `in.h`, `socket.h` and `errno.h`, as MtNet::PS4Psn::Socket::send and
// ::pollConnect name them (`sceNetConnect`: 12.000 `libnet/socket.h:151`,
// 2.500 `:139`), and its `sceNetSocket` opens; the host opens, sends and
// connects nothing, so they have no definition and a program's link traps each
// by name. `libnet/sockinfo.h` and `errno.h` give what ::startConnect reads
// after its connect (0xddc4c0): `SceNetSockInfo`, with `SceUID` written out as
// the `int` it names, `sceNetGetSockInfo` and three of its error numbers.
// `inet.h`, `netmain.h` and `resolver.h` give what MtNetResolver and
// MtNetCore call (the pool, the resolver, `sceNetInetPton`), and
// `socket.h` the options and calls of the rest of MtNet::PS4Psn::Socket.
#pragma once

#include <cstddef>
#include <cstdint>

#define sce_net_errno (*sceNetErrnoLoc())
#define SCE_NET_AF_INET 2
#define SCE_NET_IPPROTO_TCP 6
#define SCE_NET_SOL_SOCKET 0xffff
#define SCE_NET_TCP_NODELAY 1
#define SCE_NET_SO_REUSEADDR 0x00000004
#define SCE_NET_SO_BROADCAST 0x00000020
#define SCE_NET_SO_SNDBUF 0x1001
#define SCE_NET_SO_RCVBUF 0x1002
#define SCE_NET_SO_NBIO 0x1200
#define SCE_NET_EAGAIN 35
#define SCE_NET_EWOULDBLOCK SCE_NET_EAGAIN
#define SCE_NET_EINPROGRESS 36
#define SCE_NET_EALREADY 37
#define SCE_NET_EISCONN 56

extern "C" {
typedef uint32_t SceNetInAddr_t;
typedef uint16_t SceNetInPort_t;
typedef uint8_t SceNetSaFamily_t;
typedef uint32_t SceNetSocklen_t;
typedef int SceNetId;  // the reconstruction has the same alias

typedef struct SceNetInAddr {
    SceNetInAddr_t s_addr;
} SceNetInAddr;

typedef struct SceNetSockaddrIn {
    uint8_t sin_len;
    SceNetSaFamily_t sin_family;
    SceNetInPort_t sin_port;
    SceNetInAddr sin_addr;
    SceNetInPort_t sin_vport;
    char sin_zero[6];
} SceNetSockaddrIn;

typedef struct SceNetSockaddr {
    uint8_t sa_len;
    SceNetSaFamily_t sa_family;
    char sa_data[14];
} SceNetSockaddr;

typedef struct SceNetSockInfo {
    char name[32];
    int pid;
    int s;
    int8_t socket_type;
    int8_t policy;
    int8_t priority;
    int8_t reserved8;
    int recv_queue_length;
    int send_queue_length;
    SceNetInAddr local_adr;
    SceNetInAddr remote_adr;
    SceNetInPort_t local_port;
    SceNetInPort_t remote_port;
    SceNetInPort_t local_vport;
    SceNetInPort_t remote_vport;
    int state;
    int flags;
    int tx_bps;
    int rx_bps;
    int max_tx_bps;
    int max_rx_bps;
    int tx_vbps;
    int rx_vbps;
    int recv_buffer_size;
    int send_buffer_size;
    int reserved6[8];
    int tx_drops;
    int rx_drops;
    int tx_wait;
    int reserved[2];
} SceNetSockInfo;

int sceNetSocketClose(int s);
int sceNetSocket(const char* name, int domain, int type, int protocol);
int sceNetConnect(int s, const SceNetSockaddr* name, SceNetSocklen_t namelen);
int sceNetSend(int s, const void* msg, size_t len, int flags);
int sceNetSendto(int s, const void* msg, size_t len, int flags, const SceNetSockaddr* to,
                 SceNetSocklen_t to_len);
int sceNetAccept(int s, SceNetSockaddr* addr, SceNetSocklen_t* addrlen);
int sceNetBind(int s, const SceNetSockaddr* addr, SceNetSocklen_t addrlen);
int sceNetListen(int s, int backlog);
int sceNetRecv(int s, void* buf, size_t len, int flags);
int sceNetRecvfrom(int s, void* buf, size_t len, int flags, SceNetSockaddr* from,
                   SceNetSocklen_t* fromlen);
int sceNetSetsockopt(int s, int level, int optname, const void* optval, SceNetSocklen_t optlen);
int sceNetInetPton(int af, const char* src, void* dst);
int sceNetPoolCreate(const char* name, int size, int flags);
int sceNetPoolDestroy(int memid);
int sceNetResolverCreate(const char* name, int memid, int flags);
int sceNetResolverStartNtoa(int rid, const char* hostname, SceNetInAddr* addr, int timeout,
                            int retry, int flags);
int sceNetResolverDestroy(int rid);
int* sceNetErrnoLoc(void);
int sceNetGetSockInfo(int s, SceNetSockInfo* info, int n, int flags);
}
