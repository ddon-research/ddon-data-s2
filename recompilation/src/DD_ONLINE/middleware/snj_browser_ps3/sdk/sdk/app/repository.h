#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/basis/coll_s.h"
#include "../../../slim/slim/private/nf/profile.h"

// Forward declarations
struct TProfile_;
struct TTree_;
struct iTString_;
struct slim_pix_;
struct slim_vhandle_;

// Declarations
struct TRepositoryData_;
struct TRepository_;

// Type aliases from DWARF
using TProfile = TProfile_;
using TString = iTString_* *;
using TTree = TTree_;
using slim_int = int;
using slim_pix = slim_pix_*;
using slim_vhandle = slim_vhandle_*;

struct TRepositoryData_
{
public:
    slim_int fType;  // offset: 0x0
    union
    {
    public:
        slim_int fInteger;  // offset: 0x0
        TString fString;  // offset: 0x0
        slim_vhandle fBinary;  // offset: 0x0
    } fValue;  // offset: 0x8
};

struct TRepository_
{
public:
    TProfile fProfile;  // offset: 0x0
    TProfile fVolatile;  // offset: 0x90
    TProfile* fUserProf;  // offset: 0x120
    TProfile* fVUserProf;  // offset: 0x128
    TProfile fUserWork[2];  // offset: 0x130
    TProfile fVUserWork[2];  // offset: 0x250
    slim_int fCurrentUser;  // offset: 0x370
    slim_int fMaxUsers;  // offset: 0x374
    TTree fTree;  // offset: 0x378
    slim_pix fCollection;  // offset: 0x3a0
    slim_pix fSignal;  // offset: 0x3a8
};
