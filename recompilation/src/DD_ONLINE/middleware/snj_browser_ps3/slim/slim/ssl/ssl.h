#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "cert.h"
#include "../basis/coll.h"
#include "../crypt/crypt.h"

// Forward declarations
struct TCertDBManager_;
struct TCertDB_;
struct TCryptRandom_;
struct TMemCertStore_;
struct TRomCertStore_;
struct TSSLSessionDBKey_;
struct TSSLSessionDBRecord_;
struct TSpecList_;
struct iTCertList_;
struct iTClientCertList_;
struct iTSSL_;
struct slim_opaque_;
struct slim_time_;

// Declarations
struct TSSLCipherSuitePref_;
struct TSSLClass_;
struct TSSLSessionCache_;
struct TSSLSessionDB_;

// Type aliases from DWARF
using TCertDB = TCertDB_;
using TCertDBManager = TCertDBManager_;
using TCertList = iTCertList_* *;
using iTClientCertList = iTClientCertList_;
using TClientCertList = iTClientCertList* *;
using TCryptRandom = TCryptRandom_;
using TMemCertStore = TMemCertStore_;
using TRomCertStore = TRomCertStore_;
using TSSL = iTSSL_* *;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using TSSLCertListVerifyProc = slim_int(*)(TCertList, slim_opaque);
using TSSLCipherSuite = slim_int;
using TSSLCipherSuitePref = TSSLCipherSuitePref_;
using TSSLClass = TSSLClass_;
using slim_bool = unsigned int;
using TSSLClientCertSelectProc = slim_bool(*)(TSSL, TClientCertList, slim_opaque);
using slim_time = slim_time_;
using TSSLCurrentTimeProc = slim_bool(*)(slim_time*, slim_opaque);
using TSSLDeleteCallback = void(*)(TSSL, slim_opaque);
using TSSLNotifyStateProc = void(*)(TSSL, slim_int, slim_int, slim_opaque);
using slim_byte = unsigned char;
using TSSLPrivateKeyEncryptProc = slim_bool(*)(TSSL, slim_byte*, slim_int, slim_byte*, slim_int, slim_opaque);
using TSSLServerCertConfirmProc = slim_bool(*)(TSSL, slim_int, TCertList, slim_opaque);
using TSSLSessionCache = TSSLSessionCache_;
using TSSLSessionDB = TSSLSessionDB_;
using TSSLSessionDBClearProc = void(*)(slim_opaque);
using TSSLSessionDBKey = TSSLSessionDBKey_;
using TSSLSessionDBDeleteProc = void(*)(slim_opaque, TSSLSessionDBKey*);
using TSSLSessionDBRecord = TSSLSessionDBRecord_;
using TSSLSessionDBFetchProc = slim_int(*)(slim_opaque, TSSLSessionDBKey*, TSSLSessionDBRecord*);
using TSSLSessionDBStoreProc = slim_int(*)(slim_opaque, TSSLSessionDBKey*, TSSLSessionDBRecord*);
using TSSLSessionDBUnregisterProc = void(*)(slim_opaque);
using iTSSL = iTSSL_;
using TSSLStateProc = slim_int(*)(iTSSL*);
using TSpecList = TSpecList_;

struct TSSLCipherSuitePref_
{
public:
    slim_int fV2Size;  // offset: 0x0
    slim_int fV3Size;  // offset: 0x4
    TSSLCipherSuite fV2List[6];  // offset: 0x8
    TSSLCipherSuite fV3List[13];  // offset: 0x20
};

struct TSSLSessionCache_
{
public:
    TSpecList fBase;  // offset: 0x0
    TSSLClass* fClass;  // offset: 0x30
    slim_int fLimitSessions;  // offset: 0x38
    slim_bool fInitialized;  // offset: 0x3c
};

struct TSSLSessionDB_
{
public:
    slim_opaque fUserData;  // offset: 0x0
    TSSLSessionDBStoreProc fStoreProc;  // offset: 0x8
    TSSLSessionDBFetchProc fFetchProc;  // offset: 0x10
    TSSLSessionDBDeleteProc fDeleteProc;  // offset: 0x18
    TSSLSessionDBClearProc fClearProc;  // offset: 0x20
    TSSLSessionDBUnregisterProc fUnregisterProc;  // offset: 0x28
};

struct TSSLClass_
{
public:
    TSSLSessionDB fSessionDB;  // offset: 0x0
    TCertDBManager fCertDBManager;  // offset: 0x30
    TCryptRandom fRandomGenerator;  // offset: 0x58
    TRomCertStore fRomCertStore;  // offset: 0x80
    TMemCertStore fMemCertStore;  // offset: 0xe8
    TCertDB fCertDB;  // offset: 0x150
    TSSLSessionCache fSessionCache;  // offset: 0x168
    TSSL fFirstInstance;  // offset: 0x1a8
    TSSL fLastInstance;  // offset: 0x1b0
    slim_int fFlag;  // offset: 0x1b8
    slim_int fCertCheckFlag;  // offset: 0x1bc
    slim_int fCertLimitLen;  // offset: 0x1c0
    slim_int fCertChainLimitLen;  // offset: 0x1c4
    slim_int fTimeLimit[5];  // offset: 0x1c8
    TSSLCipherSuitePref fCipherSuitePref;  // offset: 0x1dc
    TSSLCertListVerifyProc fCertListVerifyProc;  // offset: 0x230
    TSSLServerCertConfirmProc fServerCertConfirmProc;  // offset: 0x238
    TSSLClientCertSelectProc fClientCertSelectProc;  // offset: 0x240
    TSSLPrivateKeyEncryptProc fPrivateKeyEncryptProc;  // offset: 0x248
    TSSLCurrentTimeProc fCurrentTimeProc;  // offset: 0x250
    TSSLDeleteCallback fDeleteCallback;  // offset: 0x258
    TSSLNotifyStateProc fNotifyStateProc;  // offset: 0x260
    slim_opaque fCertListVerifyAux;  // offset: 0x268
    slim_opaque fServerCertConfirmAux;  // offset: 0x270
    slim_opaque fClientCertSelectAux;  // offset: 0x278
    slim_opaque fPrivateKeyEncryptAux;  // offset: 0x280
    slim_opaque fCurrentTimeAux;  // offset: 0x288
    slim_opaque fDeleteCallbackAux;  // offset: 0x290
    slim_opaque fNotifyStateAux;  // offset: 0x298
    slim_int(*fTCPReadPeer)(slim_int, slim_byte*, slim_int);  // offset: 0x2a0
    slim_int(*fTCPWritePeer)(slim_int, slim_byte*, slim_int);  // offset: 0x2a8
    TSSLStateProc fHandleStateProc;  // offset: 0x2b0
};
