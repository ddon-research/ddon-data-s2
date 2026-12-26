#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct slim_vhandle_;

// Declarations
struct TContentString_;
struct TIOBuffer_;
struct slim_handle_;
struct slim_ip_addr_;
struct slim_offlen_;
struct slim_opaque_;
struct slim_pix_;
struct slim_split_ss_;

// Type aliases from DWARF
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_vhandle = slim_vhandle_*;

struct TContentString_
{
public:
    slim_vhandle fContentString;  // offset: 0x0
    slim_int fContentStringLen;  // offset: 0x8
    slim_int fContentStringCharSet;  // offset: 0xc
    slim_int fContentStringCloseLen;  // offset: 0x10
    slim_int fContentStringFreeList;  // offset: 0x14
    slim_int fTabWidth;  // offset: 0x18
    slim_int fFlag;  // offset: 0x1c
};

struct TIOBuffer_
{
public:
    slim_byte* fBuffer;  // offset: 0x0
    slim_int fLength;  // offset: 0x8
    slim_int fReadOff;  // offset: 0xc
    slim_int fWriteOff;  // offset: 0x10
};

struct slim_handle_
{
public:
    slim_byte* fData;  // offset: 0x0
};

struct slim_ip_addr_
{
public:
    slim_int fType;  // offset: 0x0
    slim_byte fAddr[16];  // offset: 0x4
};

struct slim_offlen_
{
public:
    slim_int off;  // offset: 0x0
    slim_int len;  // offset: 0x4
};

struct slim_opaque_
{
public:
    slim_int fDummy;  // offset: 0x0
};

struct slim_pix_
{
public:
    slim_int dummy;  // offset: 0x0
};

struct slim_split_ss_
{
public:
    slim_char* s;  // offset: 0x0
    slim_int len;  // offset: 0x8
};
