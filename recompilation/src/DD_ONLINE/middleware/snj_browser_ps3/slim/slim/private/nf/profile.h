#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct iTString_;
struct slim_opaque_;
struct slim_vhandle_;

// Declarations
struct TMultiString_;
struct TProfileKey_;
struct TProfileSection_;
struct TProfile_;

// Type aliases from DWARF
using TString = iTString_* *;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_vhandle = slim_vhandle_*;

struct TMultiString_
{
public:
    slim_int fSize;  // offset: 0x0
    TString* fArray;  // offset: 0x8
};

struct TProfileKey_
{
public:
    TProfileKey_* fNext;  // offset: 0x0
    slim_int fType;  // offset: 0x8
    TString fKeyName;  // offset: 0x10
    slim_int fSize;  // offset: 0x18
    union
    {
    public:
        slim_int fInteger;  // offset: 0x0
        TString fString;  // offset: 0x0
        slim_vhandle fBinary;  // offset: 0x0
        TMultiString_ fMultiString;  // offset: 0x0
    } fValue;  // offset: 0x20
};

struct TProfileSection_
{
public:
    TProfileSection_* fParent;  // offset: 0x0
    TProfileSection_* fChildren;  // offset: 0x8
    TProfileSection_* fNext;  // offset: 0x10
    TString fSectionName;  // offset: 0x18
    slim_int fSize;  // offset: 0x20
    slim_int fSizeToLoad;  // offset: 0x24
    TProfileKey_ fKeys;  // offset: 0x28
};

struct TProfile_
{
public:
    slim_int fUseCheckSum;  // offset: 0x0
    slim_bool fDirtyFlag;  // offset: 0x4
    TProfileSection_ fSectionList;  // offset: 0x8
    struct
    {
    public:
        TProfile_* fProfile;  // offset: 0x0
        TProfileSection_* fCurrentSection;  // offset: 0x8
    } fSectionRef;  // offset: 0x60
    slim_opaque(*fOpenFileProc)(slim_char*, slim_int);  // offset: 0x70
    void(*fCloseFileProc)(slim_opaque);  // offset: 0x78
    slim_int(*fWriteFileProc)(slim_opaque, void*, slim_int);  // offset: 0x80
    slim_int(*fReadFileProc)(slim_opaque, void*, slim_int);  // offset: 0x88
};
