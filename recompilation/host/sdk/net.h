// The host stand-in for the PS4 SDK's `<net.h>`: only
// what the units call, spelled as the SDK does (`libnet/socket.h`, C
// linkage), with `SceNetId` written out as the `int` it names
// (`libnet/nettypes.h`). The definitions are the runtime's (`runtime.cpp`).
// The address types and the send calls are the SDK's `libnet/nettypes.h`,
// `in.h`, `socket.h` and `errno.h`, as MtNet::PS4Psn::Socket::send and
// ::pollConnect name them (`sceNetConnect`: 12.000 `libnet/socket.h:151`,
// 2.500 `:139`); the host sends and connects nothing, so they have no
// definition and the second link traps each by name.
#pragma once

#include <cstddef>
#include <cstdint>

extern "C" {
typedef uint32_t SceNetInAddr_t;
typedef uint16_t SceNetInPort_t;
typedef uint8_t SceNetSaFamily_t;
typedef uint32_t SceNetSocklen_t;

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

int sceNetSocketClose(int s);
int sceNetConnect(int s, const SceNetSockaddr* name, SceNetSocklen_t namelen);
int sceNetSend(int s, const void* msg, size_t len, int flags);
int sceNetSendto(int s, const void* msg, size_t len, int flags, const SceNetSockaddr* to,
                 SceNetSocklen_t to_len);
int* sceNetErrnoLoc(void);
}
