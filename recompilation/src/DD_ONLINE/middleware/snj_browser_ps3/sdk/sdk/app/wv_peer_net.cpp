// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <net.h>
#include <stdlib.h>
#include "apppeer.h"
#include "../../../slim/slim/basis/base.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
extern "C" slim_bool appGetDNSstring(slim_char* out_dns1st, slim_char* out_dns2nd);
using TPPPConnectionParam = TPPPConnectionParam_;
using slim_int = int;
extern "C" slim_int appPPPConnectPeer(TPPPConnectionParam* in_p);
extern "C" void appPPPDisconnectPeer();
extern "C" void appPPPFinalizePeer();
using slim_bool = unsigned int;
extern "C" slim_bool appPPPInitializePeer();
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool appPPPLineStatusPeer(slim_int* out_idle, slim_int* out_connect_time);
using TPPPNetParam = TPPPNetParam_;
using slim_bool = unsigned int;
extern "C" slim_bool appPPPNetParamPeer(TPPPNetParam* out_param);
using slim_int = int;
extern "C" slim_int appPPPStatusPeer();
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_ip_addr = slim_ip_addr_;
using slim_word = unsigned int;
extern "C" slim_int slimGetHostnamePeer(slim_char* in_domainname, slim_ip_addr* out_addr, slim_int in_n, slim_word* out_ttl);
using slim_int = int;
extern "C" slim_int slimNetFinalizePeer();
using slim_int = int;
extern "C" slim_int slimNetInitializePeer();
using slim_int = int;
extern "C" slim_int slimTCPCanReadWritePeer(slim_int in_desc, slim_int in_rw);
using slim_int = int;
extern "C" void slimTCPClosePeer(slim_int in_desc);
using slim_int = int;
using slim_ip_addr = slim_ip_addr_;
extern "C" slim_int slimTCPConnectPeer(slim_int in_desc, slim_ip_addr* in_addr, slim_int in_port);
using slim_int = int;
extern "C" slim_int slimTCPIsConnectedPeer(slim_int in_desc);
using slim_int = int;
extern "C" slim_int slimTCPOpenPeer(slim_int in_domain);
using slim_byte = unsigned char;
using slim_int = int;
extern "C" slim_int slimTCPReadPeer(slim_int in_desc, slim_byte* out_buf, slim_int in_len);
using slim_byte = unsigned char;
using slim_int = int;
extern "C" slim_int slimTCPWritePeer(slim_int in_desc, slim_byte* in_buf, slim_int in_len);
using slim_int = int;
extern "C" slim_int slimUDPClosePeer(slim_int in_desc);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
extern "C" slim_char* slimURLAliasPeer(slim_char* in_url, slim_int in_len);

static void initEpoll() __asm__("initEpoll");
static void termEpoll() __asm__("termEpoll");
static int setEpoll(int desc_in) __asm__("setEpoll");
static int deleteEpoll(int desc_in) __asm__("deleteEpoll");
static void notify_readwrite() __asm__("notify_readwrite");
static void* threadEpoll(void* pArg) __asm__("threadEpoll");
using slim_bool = unsigned int;
static slim_bool updateEpollEventTable(int call_no) __asm__("updateEpollEventTable");
__attribute__((weak)) slim_int slimNetInitializePeer() {
    DDON_STUB("slimNetInitializePeer")
    return {};
}

static __attribute__((used)) void initEpoll() {
    DDON_STUB("initEpoll")
    /* stub */
}

__attribute__((weak)) slim_int slimNetFinalizePeer() {
    DDON_STUB("slimNetFinalizePeer")
    return {};
}

static __attribute__((used)) void termEpoll() {
    DDON_STUB("termEpoll")
    /* stub */
}

__attribute__((weak)) slim_int slimTCPOpenPeer(slim_int in_domain) {
    DDON_STUB("slimTCPOpenPeer")
    return {};
}

static __attribute__((used)) int setEpoll(int desc_in) {
    DDON_STUB("setEpoll")
    return {};
}

__attribute__((weak)) void slimTCPClosePeer(slim_int in_desc) {
    DDON_STUB("slimTCPClosePeer")
    /* stub */
}

static __attribute__((used)) int deleteEpoll(int desc_in) {
    DDON_STUB("deleteEpoll")
    return {};
}

__attribute__((weak)) slim_int slimTCPIsConnectedPeer(slim_int in_desc) {
    DDON_STUB("slimTCPIsConnectedPeer")
    return {};
}

__attribute__((weak)) slim_int slimTCPCanReadWritePeer(slim_int in_desc, slim_int in_rw) {
    DDON_STUB("slimTCPCanReadWritePeer")
    return {};
}

__attribute__((weak)) slim_int slimTCPConnectPeer(slim_int in_desc, slim_ip_addr* in_addr, slim_int in_port) {
    DDON_STUB("slimTCPConnectPeer")
    return {};
}

__attribute__((weak)) slim_int slimTCPReadPeer(slim_int in_desc, slim_byte* out_buf, slim_int in_len) {
    DDON_STUB("slimTCPReadPeer")
    return {};
}

static __attribute__((used)) void notify_readwrite() {
    DDON_STUB("notify_readwrite")
    /* stub */
}

__attribute__((weak)) slim_int slimTCPWritePeer(slim_int in_desc, slim_byte* in_buf, slim_int in_len) {
    DDON_STUB("slimTCPWritePeer")
    return {};
}

slim_int slimUDPClosePeer(slim_int in_desc) {
    abort();
}

__attribute__((weak)) slim_bool appPPPInitializePeer() {
    DDON_STUB("appPPPInitializePeer")
    return {};
}

void appPPPFinalizePeer() {
}

__attribute__((weak)) slim_int appPPPConnectPeer(TPPPConnectionParam* in_p) {
    DDON_STUB("appPPPConnectPeer")
    return {};
}

__attribute__((weak)) void appPPPDisconnectPeer() {
    DDON_STUB("appPPPDisconnectPeer")
    /* stub */
}

__attribute__((weak)) slim_int appPPPStatusPeer() {
    DDON_STUB("appPPPStatusPeer")
    return {};
}

__attribute__((weak)) slim_bool appPPPLineStatusPeer(slim_int* out_idle, slim_int* out_connect_time) {
    DDON_STUB("appPPPLineStatusPeer")
    return {};
}

slim_bool appPPPNetParamPeer(TPPPNetParam* out_param) {
    return 0;
}

__attribute__((weak)) slim_bool appGetDNSstring(slim_char* out_dns1st, slim_char* out_dns2nd) {
    DDON_STUB("appGetDNSstring")
    return {};
}

__attribute__((weak)) slim_int slimGetHostnamePeer(slim_char* in_domainname, slim_ip_addr* out_addr, slim_int in_n, slim_word* out_ttl) {
    DDON_STUB("slimGetHostnamePeer")
    return {};
}

__attribute__((weak)) slim_char* slimURLAliasPeer(slim_char* in_url, slim_int in_len) {
    DDON_STUB("slimURLAliasPeer")
    return nullptr;
}

static __attribute__((used)) void* threadEpoll(void* pArg) {
    DDON_STUB("threadEpoll")
    return nullptr;
}

static __attribute__((used)) slim_bool updateEpollEventTable(int call_no) {
    DDON_STUB("updateEpollEventTable")
    return {};
}

