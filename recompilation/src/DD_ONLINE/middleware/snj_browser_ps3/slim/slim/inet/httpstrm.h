#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/base.h"
#include "../basis/coll.h"
#include "../basis/coll_s.h"

// Forward declarations
struct THTTPAuthInfo_;
struct THTTPCookie_;
struct THash_;
struct TOpaqueList_;
struct TSSLClass_;
struct TSSLSocketInfo_;
struct TSpecList_;
struct TTree_;
struct iTCertList_;
struct iTClientCertList_;
struct iTFixedString_;
struct iTHTTPCookieEntry_;
struct iTHTTPStream_;
struct iTSSL_;
struct iTString_;
struct slim_ip_addr_;
struct slim_opaque_;
struct slim_pix_;
struct slim_time_;

// Declarations
struct TDomainNameDB_;
struct THTTPAuthCache_;
struct THTTPCookies_;
struct THTTPHdrRestriction_;
struct THTTPStreamClass_;
struct THTTPStreamPoolEntry_;
struct THTTPStreamPool_;
struct THTTPStreamTimer_;
struct THTTPTCPStream_;
struct TSSLSocketClass_;
struct TSocketClass_;
struct TSocketDescContext_;
struct TSocketDesc_;
struct TTCPSocketClass_;

// Type aliases from DWARF
using slim_opaque = slim_opaque_*;
using HTTPStreamWakeUpCallbackProc = void(*)(slim_opaque);
using TCertList = iTCertList_* *;
using iTClientCertList = iTClientCertList_;
using TClientCertList = iTClientCertList* *;
using TDNS = slim_opaque;
using TSpecList = TSpecList_;
using TDNSCache = TSpecList;
using TDomainNameDB = TDomainNameDB_;
using TFixedString = iTFixedString_* *;
using THTTPAuthCache = THTTPAuthCache_;
using TString = iTString_* *;
using slim_byte = unsigned char;
using slim_int = int;
using THTTPAuthDecodeStringProc = TString(*)(slim_byte*, slim_int, slim_byte*);
using THTTPAuthEncodeStringProc = slim_int(*)(slim_byte*, slim_byte*, slim_byte*);
using THTTPAuthHashKeyProc = slim_int(*)(slim_byte*, slim_byte*);
using THTTPAuthInfo = THTTPAuthInfo_;
using slim_char = slim_byte;
using TURLString = TFixedString;
using THTTPAuthMakeCredProc = TString(*)(slim_int, THTTPAuthInfo*, slim_char*, TURLString, slim_byte*);
using THTTPCookie = THTTPCookie_;
using THTTPCookieEntry = iTHTTPCookieEntry_* *;
using THTTPCookies = THTTPCookies_;
using slim_bool = unsigned int;
using THTTPCookiesCookieCallback = slim_bool(*)(THTTPCookies*, TURLString, slim_char*, slim_int, slim_opaque);
using THTTPCookiesRemoveCandidateCallback = slim_bool(*)(THTTPCookies*, THTTPCookieEntry, THTTPCookieEntry*, THTTPCookieEntry*, THTTPCookieEntry*);
using slim_time = slim_time_;
using THTTPCookies_HandleReceivedCookieProc = slim_int(*)(THTTPCookies*, THTTPCookie*, slim_time*, slim_opaque);
using THTTPHdrRestriction = THTTPHdrRestriction_;
using iTHTTPStream = iTHTTPStream_;
using THTTPStream = iTHTTPStream* *;
using THTTPStreamCustomizeHeaderProc = slim_int(*)(THTTPStream, slim_opaque);
using THTTPStreamNotifyStateProc = slim_bool(*)(THTTPStream, TURLString, slim_int, slim_opaque);
using THTTPStreamPool = THTTPStreamPool_;
using THTTPStreamPoolEntry = THTTPStreamPoolEntry_;
using THTTPStreamTimer = THTTPStreamTimer_;
using THTTPStream_ReqStateProc = slim_int(*)(iTHTTPStream*, slim_int);
using THTTPStream_RspStateProc = slim_int(*)(iTHTTPStream*, slim_int, slim_char*, slim_int, slim_int*);
using THTTPTCPStream = THTTPTCPStream_;
using THash = THash_;
using TOpaqueList = TOpaqueList_;
using TObjectList = TOpaqueList;
using TSSL = iTSSL_* *;
using TSSLClass = TSSLClass_;
using TSSLClientCertSelectProc = slim_bool(*)(TSSL, TClientCertList, slim_opaque);
using TSSLDeleteCallback = void(*)(TSSL, slim_opaque);
using TSSLPrivateKeyEncryptProc = slim_bool(*)(TSSL, slim_byte*, slim_int, slim_byte*, slim_int, slim_opaque);
using TSSLServerCertConfirmProc = slim_bool(*)(TSSL, slim_int, TCertList, slim_opaque);
using TSSLSocketClass = TSSLSocketClass_;
using TSSLSocketInfo = TSSLSocketInfo_;
using TSocketCheckKeepAliveProc = slim_int(*)(slim_opaque, slim_opaque);
using TSocketCheckReadWriteProc = slim_int(*)(slim_opaque, slim_opaque, slim_int);
using TSocketClass = TSocketClass_;
using TSocketCloseProc = void(*)(slim_opaque, slim_opaque);
using slim_ip_addr = slim_ip_addr_;
using TSocketConnectProc = slim_int(*)(slim_opaque, slim_opaque, slim_ip_addr*, slim_int);
using TSocketDesc = TSocketDesc_;
using TSocketDescContext = TSocketDescContext_;
using TSocketDoSSLHandshakeProc = slim_int(*)(slim_opaque, slim_opaque);
using TSocketGetSSLInfoProc = void(*)(slim_opaque, slim_opaque, TSSLSocketInfo*);
using TSocketIsConnectedProc = slim_int(*)(slim_opaque, slim_opaque);
using TSocketOpenProc = slim_int(*)(slim_opaque, slim_int, slim_opaque*);
using TSocketReadProc = slim_int(*)(slim_opaque, slim_opaque, slim_byte*, slim_int);
using TSocketSSLUpgradeProc = slim_int(*)(slim_opaque, slim_opaque, slim_int, slim_char*, slim_int, slim_int);
using TSocketShutdownProc = void(*)(slim_opaque, slim_opaque);
using TSocketWriteProc = slim_int(*)(slim_opaque, slim_opaque, slim_byte*, slim_int);
using TTCPSocketClass = TTCPSocketClass_;
using TTree = TTree_;
using slim_pix = slim_pix_*;
using slim_short = short;
using slim_word = unsigned int;

struct TDomainNameDB_
{
public:
    THash fHashPublicDomains[3];  // offset: 0x0
    slim_opaque fHashTableExactPublicDomains[227];  // offset: 0xd8
    slim_opaque fHashTableWildcardPublicDomains[31];  // offset: 0x7f0
    slim_opaque fHashTableExcludedPublicDomains[41];  // offset: 0x8e8
};

struct THTTPAuthCache_
{
public:
    TTree fBase;  // offset: 0x0
    slim_int fMaxEntries;  // offset: 0x28
    slim_int fCurEntries;  // offset: 0x2c
    slim_pix fEntryHead;  // offset: 0x30
    THTTPAuthMakeCredProc fMakeCredProc[2];  // offset: 0x38
    THTTPAuthHashKeyProc fHashKeyProc;  // offset: 0x48
    THTTPAuthEncodeStringProc fEncodeStringProc;  // offset: 0x50
    THTTPAuthDecodeStringProc fDecodeStringProc;  // offset: 0x58
};

struct THTTPCookies_
{
public:
    slim_int fFlag;  // offset: 0x0
    slim_int fCookieMode;  // offset: 0x4
    slim_opaque fCookieAux;  // offset: 0x8
    THTTPCookiesCookieCallback fCookieCallback;  // offset: 0x10
    THTTPCookiesRemoveCandidateCallback fRemoveCandidateCallback;  // offset: 0x18
    THTTPCookies_HandleReceivedCookieProc fHandleReceivedCookieProc;  // offset: 0x20
    slim_opaque fHandleReceivedCookieAux;  // offset: 0x28
    THTTPCookieEntry fHead;  // offset: 0x30
    THTTPCookieEntry fTail;  // offset: 0x38
    slim_int fMaxTotalCookies;  // offset: 0x40
    slim_int fMaxCookiesPerDomain;  // offset: 0x44
    slim_int fMaxLenPerCookie;  // offset: 0x48
    slim_int fTotalCookiesLen;  // offset: 0x4c
    slim_int fMaxTotalCookiesLen;  // offset: 0x50
    TDomainNameDB* fDomainNameDB;  // offset: 0x58
};

struct THTTPHdrRestriction_
{
public:
    slim_word fWords[2];  // offset: 0x0
};

struct THTTPStreamTimer_
{
public:
    slim_short fSuspend;  // offset: 0x0
    slim_short fEventType;  // offset: 0x2
    slim_int fBaseTick;  // offset: 0x4
    slim_int fSuspendTick;  // offset: 0x8
};

struct THTTPTCPStream_
{
public:
    TSocketClass* fClass;  // offset: 0x0
    slim_opaque fTCPDesc;  // offset: 0x8
    slim_ip_addr fConnectAddr;  // offset: 0x10
    slim_int fConnectPort;  // offset: 0x24
    TFixedString fURLHost;  // offset: 0x28
    slim_int fURLPort;  // offset: 0x30
    slim_int fKeepAliveBaseTick;  // offset: 0x34
    slim_int fKeepAliveTimeout;  // offset: 0x38
    slim_int fKeepAliveMax;  // offset: 0x3c
    slim_char fBuf[2048];  // offset: 0x40
    slim_int fBufOfs;  // offset: 0x840
    slim_int fBufLen;  // offset: 0x844
    slim_short fFlag;  // offset: 0x848
    slim_short fRefCount;  // offset: 0x84a
    slim_int fSSLState;  // offset: 0x84c
    slim_short fWriterNum;  // offset: 0x850
    slim_short fReaderNum;  // offset: 0x852
    slim_short fServerVersion;  // offset: 0x854
};

struct TSocketClass_
{
public:
    slim_opaque fUserData;  // offset: 0x0
    TSocketOpenProc fOpenProc;  // offset: 0x8
    TSocketCloseProc fCloseProc;  // offset: 0x10
    TSocketConnectProc fConnectProc;  // offset: 0x18
    TSocketIsConnectedProc fIsConnectedProc;  // offset: 0x20
    TSocketReadProc fReadProc;  // offset: 0x28
    TSocketWriteProc fWriteProc;  // offset: 0x30
    TSocketCheckReadWriteProc fCheckReadWriteProc;  // offset: 0x38
    TSocketCheckKeepAliveProc fCheckKeepAliveProc;  // offset: 0x40
    TSocketShutdownProc fShutdownProc;  // offset: 0x48
};

struct TSocketDesc_
{
public:
    slim_int fTCPDesc;  // offset: 0x0
    TSSL fSSL;  // offset: 0x8
};

struct TTCPSocketClass_
{
public:
    TSocketClass fBase;  // offset: 0x0
};

struct THTTPStreamPoolEntry_
{
public:
    THTTPTCPStream* fPStream;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    THTTPStreamTimer fTimer;  // offset: 0xc
    slim_short fOrderWrite;  // offset: 0x18
    slim_short fOrderRead;  // offset: 0x1a
};

struct TSSLSocketClass_
{
public:
    TSocketClass fBase;  // offset: 0x0
    TSocketSSLUpgradeProc fUpgradeProc;  // offset: 0x50
    TSocketDoSSLHandshakeProc fDoHandshakeProc;  // offset: 0x58
    TSocketGetSSLInfoProc fGetInfoProc;  // offset: 0x60
};

struct TSocketDescContext_
{
public:
    TSocketDesc fDesc[4];  // offset: 0x0
    TSSLClass* fSSLClass;  // offset: 0x40
};

struct THTTPStreamPool_
{
public:
    TTCPSocketClass fTCPSocketClass;  // offset: 0x0
    TSSLSocketClass fSSLSocketClass;  // offset: 0x50
    TSocketDescContext fSocketDesc;  // offset: 0xb8
    slim_int fMaxStreams;  // offset: 0x100
    slim_int fMaxKeepAliveTimeout;  // offset: 0x104
    slim_int fMaxRefCount;  // offset: 0x108
    THTTPTCPStream fStreams[4];  // offset: 0x110
    THTTPStreamPoolEntry fEntries[16];  // offset: 0x2270
    slim_int fFlag;  // offset: 0x2470
};

struct THTTPStreamClass_
{
public:
    TDNS fDNS;  // offset: 0x0
    THTTPStreamPool fStreamPool;  // offset: 0x8
    THTTPAuthCache fAuthCache;  // offset: 0x2480
    slim_int fFlag;  // offset: 0x24e0
    slim_int fHTTPPort;  // offset: 0x24e4
    slim_int fHTTPSPort;  // offset: 0x24e8
    slim_int fMaxRequestHeader;  // offset: 0x24ec
    slim_int fMaxReqMsgHeader;  // offset: 0x24f0
    slim_int fMaxRequestBody;  // offset: 0x24f4
    TFixedString fProxyHost;  // offset: 0x24f8
    slim_ip_addr fProxyAddr;  // offset: 0x2500
    slim_int fProxyHTTPPort;  // offset: 0x2514
    slim_int fProxyHTTPSPort;  // offset: 0x2518
    TString fNoProxyHosts;  // offset: 0x2520
    TFixedString fUserAgent;  // offset: 0x2528
    TString fDefaultHeaders;  // offset: 0x2530
    TString fDefaultConnectHeaders;  // offset: 0x2538
    TDomainNameDB fDomainNameDB;  // offset: 0x2540
    THTTPCookies fCookie;  // offset: 0x2f70
    TDNSCache fDNSCache;  // offset: 0x2fd0
    slim_int fDNSMaxCacheEntries;  // offset: 0x3000
    slim_int fMaxResponseHeader;  // offset: 0x3004
    slim_int fMax100Continue;  // offset: 0x3008
    THTTPStream_ReqStateProc fReqStateProc;  // offset: 0x3010
    THTTPStream_RspStateProc fRspStateProc;  // offset: 0x3018
    slim_int fTimeLimit[3];  // offset: 0x3020
    THTTPStreamCustomizeHeaderProc fCustomizeHeaderProc;  // offset: 0x3030
    slim_opaque fCustomizeHeaderAux;  // offset: 0x3038
    slim_int(*fTunnelingCallback)(iTHTTPStream*, slim_char*, slim_int, slim_opaque);  // offset: 0x3040
    slim_opaque fTunnelingAux;  // offset: 0x3048
    THTTPHdrRestriction fReqHdrRestriction;  // offset: 0x3050
    THTTPHdrRestriction fRspHdrRestriction;  // offset: 0x3058
    TObjectList fList;  // offset: 0x3060
    HTTPStreamWakeUpCallbackProc fCallbackProc;  // offset: 0x3090
    slim_opaque fCallbackAux;  // offset: 0x3098
    TSSLServerCertConfirmProc fSSLConfirmProc;  // offset: 0x30a0
    slim_opaque fSSLConfirmAux;  // offset: 0x30a8
    TSSLClientCertSelectProc fSSLSelectProc;  // offset: 0x30b0
    slim_opaque fSSLSelectAux;  // offset: 0x30b8
    TSSLDeleteCallback fSSLDeleteProc;  // offset: 0x30c0
    slim_opaque fSSLDeleteAux;  // offset: 0x30c8
    TSSLPrivateKeyEncryptProc fSSLEncryptProc;  // offset: 0x30d0
    slim_opaque fSSLEncryptAux;  // offset: 0x30d8
    THTTPStreamNotifyStateProc fNotifyStateProc;  // offset: 0x30e0
    slim_opaque fNotifyStateAux;  // offset: 0x30e8
};
