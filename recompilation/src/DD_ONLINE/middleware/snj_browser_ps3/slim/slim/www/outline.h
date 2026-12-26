#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/base.h"
#include "../basis/coll.h"
#include "../basis/coll_s.h"

// Forward declarations
struct TContentString_;
struct THash_;
struct TOutlineNameID_;
struct TTree_;
struct TxxMLSchemaStore_;
struct iTFixedString_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TDocTree_;
struct TPageOutlineClass_;
struct TPageOutline_;

// Type aliases from DWARF
using slim_int = int;
using TOutlineNameID = TOutlineNameID_;
using PageOutline_ItemSizeProc = slim_int(*)(slim_int, TOutlineNameID*, slim_int);
using TContentString = TContentString_;
using TDocTree = TDocTree_;
using TFixedString = iTFixedString_* *;
using THash = THash_;
using TPageOutlineClass = TPageOutlineClass_;
using TTree = TTree_;
using TxxMLSchemaStore = TxxMLSchemaStore_;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;

struct TDocTree_
{
public:
    TTree fBase;  // offset: 0x0
};

struct TPageOutlineClass_
{
public:
    TxxMLSchemaStore* fSchemaStore;  // offset: 0x0
    slim_int fTabWidth;  // offset: 0x8
};

struct TPageOutline_
{
public:
    TDocTree fTree;  // offset: 0x0
    TPageOutlineClass* fClass;  // offset: 0x28
    PageOutline_ItemSizeProc fItemSizeProc;  // offset: 0x30
    slim_int fFlag;  // offset: 0x38
    slim_int fMIMEType;  // offset: 0x3c
    TFixedString fLanguage;  // offset: 0x40
    TFixedString fDocTypeName;  // offset: 0x48
    TFixedString fDocTypePublicID;  // offset: 0x50
    TFixedString fDocTypeSystemID;  // offset: 0x58
    slim_int fContentLen;  // offset: 0x60
    TContentString fContentString;  // offset: 0x68
    slim_int fOriginalCharSet;  // offset: 0x88
    slim_pix fUnreadablePix;  // offset: 0x90
    slim_int fUnreadableDir;  // offset: 0x98
    slim_pix fDOMUnreadablePix;  // offset: 0xa0
    slim_int fDOMUnreadableDir;  // offset: 0xa8
    slim_int fDOMUnreadableOffset;  // offset: 0xac
    slim_pix fUnchainRoot;  // offset: 0xb0
    slim_pix fDeleteRoot;  // offset: 0xb8
    slim_pix fPrefixInfoList;  // offset: 0xc0
    slim_pix fNamedElementTree;  // offset: 0xc8
    THash fNamedElemCIHash;  // offset: 0xd0
    slim_opaque fNamedElemCIHashTable[89];  // offset: 0x118
    THash fNamedElemCSHash;  // offset: 0x3e0
    slim_opaque fNamedElemCSHashTable[89];  // offset: 0x428
    slim_pix fClassedElementTree;  // offset: 0x6f0
    THash fClassedElemCIHash;  // offset: 0x6f8
    slim_opaque fClassedElemCIHashTable[89];  // offset: 0x740
    THash fClassedElemCSHash;  // offset: 0xa08
    slim_opaque fClassedElemCSHashTable[89];  // offset: 0xa50
};
