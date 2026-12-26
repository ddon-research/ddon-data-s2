// The host stand-in for the PS4 SDK's `<libnetctl.h>`: only what the units
// name (MtNetCore), spelled and numbered as SDK 2.500's header does, which
// includes `<net.h>`. The calls have no definition: the host has no network,
// and a program's link traps each by name.
#pragma once

#include <cstdint>

#include "net.h"

#define SCE_NET_CTL_EVENT_TYPE_DISCONNECTED 1
#define SCE_NET_CTL_EVENT_TYPE_IPOBTAINED 3
#define SCE_NET_CTL_INFO_LINK 4
#define SCE_NET_CTL_INFO_IP_ADDRESS 14
#define SCE_NET_CTL_LINK_CONNECTED 1

extern "C" {
typedef struct SceNetEtherAddr {
    uint8_t data[6];
} SceNetEtherAddr;

typedef union SceNetCtlInfo {
    uint32_t device;
    SceNetEtherAddr ether_addr;
    uint32_t mtu;
    uint32_t link;
    SceNetEtherAddr bssid;
    char ssid[32 + 1];
    uint32_t wifi_security;
    int32_t rssi_dbm;
    uint8_t rssi_percentage;
    uint8_t channel;
    uint32_t ip_config;
    char dhcp_hostname[255 + 1];
    char pppoe_auth_name[127 + 1];
    char ip_address[16];
    char netmask[16];
    char default_route[16];
    char primary_dns[16];
    char secondary_dns[16];
    uint32_t http_proxy_config;
    char http_proxy_server[255 + 1];
    uint16_t http_proxy_port;
} SceNetCtlInfo;

int sceNetCtlCheckCallback(void);
int sceNetCtlGetResult(int eventType, int* errorCode);
int sceNetCtlGetInfo(int code, SceNetCtlInfo* info);
}
