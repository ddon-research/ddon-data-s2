#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/basis/base.h"
#include "../../../slim/slim/basis/guibase.h"

// Forward declarations
struct TNetIPAddr_;
struct TRect_;
struct slim_ip_addr_;
struct slim_opaque_;

// Declarations
struct APPExIMEParam_;
struct TPPPConnectionParam_;
struct TPPPNetParam_;
struct _tAPPExJSParam;

// Type aliases from DWARF
using TNetIPAddr = TNetIPAddr_;
using TRect = TRect_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_ip_addr = slim_ip_addr_;
using slim_opaque = slim_opaque_*;

struct APPExIMEParam_
{
public:
    slim_char* fTemplate;  // offset: 0x0
    slim_int fCharset;  // offset: 0x8
    slim_int fMaxLength;  // offset: 0xc
    slim_char* fFormat;  // offset: 0x10
    slim_int fTextBoxCompoType;  // offset: 0x18
    slim_int fTextBoxCompoUsage;  // offset: 0x1c
    slim_int fEchoChar;  // offset: 0x20
    slim_int fSelectedRangeStart;  // offset: 0x24
    slim_int fSelectedRangeEnd;  // offset: 0x28
    slim_int fSelectedRangeDirection;  // offset: 0x2c
    TRect fTextBoxCompoRect;  // offset: 0x30
    slim_int fFontID;  // offset: 0x40
};

struct TPPPConnectionParam_
{
public:
    slim_char* fOutsideLineCall;  // offset: 0x0
    slim_char* fTelephoneNum;  // offset: 0x8
    slim_char* fUser;  // offset: 0x10
    slim_char* fPassword;  // offset: 0x18
    slim_int fDialType;  // offset: 0x20
    slim_int fAuthMethod;  // offset: 0x24
    slim_bool fVJComp;  // offset: 0x28
    TNetIPAddr* fAddr;  // offset: 0x30
    slim_opaque fUserParam;  // offset: 0x38
};

struct TPPPNetParam_
{
public:
    slim_ip_addr fDns1;  // offset: 0x0
    slim_ip_addr fDns2;  // offset: 0x14
    slim_ip_addr fClientIP;  // offset: 0x28
    slim_ip_addr fServerIP;  // offset: 0x3c
};

struct _tAPPExJSParam
{
public:
    slim_int fType;  // offset: 0x0
    slim_int fCharset;  // offset: 0x4
    slim_int fStatus;  // offset: 0x8
    slim_char* fMessage;  // offset: 0x10
    slim_char* fValue;  // offset: 0x18
};
