#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct slim_opaque_;

// Declarations
struct TBrowserWindowProgressInfo_;
struct TInvokerInfo_;

// Type aliases from DWARF
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_short = short;

struct TBrowserWindowProgressInfo_
{
public:
    slim_int fDoneFlag;  // offset: 0x0
    slim_int fTotalRequestLength;  // offset: 0x4
    slim_int fTotalRequestSent;  // offset: 0x8
    slim_int fContents;  // offset: 0xc
    slim_int fTotalCurrentLength;  // offset: 0x10
    slim_int fTotalContentLength;  // offset: 0x14
    slim_int fUnknownContents;  // offset: 0x18
    slim_int fUnknownCurrentLength;  // offset: 0x1c
    slim_int fPercent;  // offset: 0x20
};

struct TInvokerInfo_
{
public:
    slim_short fInvoker;  // offset: 0x0
    slim_short fOriginalInvoker;  // offset: 0x2
    slim_int fInvokerExInfo;  // offset: 0x4
    slim_int fOriginalInvokerExInfo;  // offset: 0x8
    slim_opaque fRequester;  // offset: 0x10
    slim_int fInvokerCount;  // offset: 0x18
};
