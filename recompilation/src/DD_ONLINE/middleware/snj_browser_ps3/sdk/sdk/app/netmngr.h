#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/basis/coll_s.h"

// Forward declarations
struct TApplicationManager_;
struct TNetManagerDlgCtrl_;
struct TTree_;
struct iTFixedString_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TNetManager_;

// Type aliases from DWARF
using TApplicationManager = TApplicationManager_;
using TFixedString = iTFixedString_* *;
using TNetManager = TNetManager_;
using TNetManagerDlgCtrl = TNetManagerDlgCtrl_;
using TTree = TTree_;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;

struct TNetManager_
{
public:
    TTree fNetArena;  // offset: 0x0
    slim_int fMaxNetProperties;  // offset: 0x28
    slim_pix fDefaultProperty;  // offset: 0x30
    slim_pix fNetIFPool;  // offset: 0x38
    slim_pix fNetIFPropertyList;  // offset: 0x40
    slim_pix fCurrentConnectProperty;  // offset: 0x48
    slim_int fConnectRef;  // offset: 0x50
    TFixedString fDefaultDNS[2];  // offset: 0x58
    slim_int fInhibit;  // offset: 0x68
    void(*fNotifyProc)(TNetManager*, slim_int, slim_int);  // offset: 0x70
    slim_opaque(*fConnectionDlgNewProc)(TNetManager*);  // offset: 0x78
    void(*fConnectionDlgCtrlProc)(slim_opaque, TNetManager*, TNetManagerDlgCtrl*);  // offset: 0x80
    slim_opaque fConnectionDlgInstance;  // offset: 0x88
    TApplicationManager* fApplicationManager;  // offset: 0x90
};
