#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"

// Forward declarations
struct TCertFindInfo_;
struct TCertStoreDesc_;
struct TCertStoreItem_;
struct TSpecArray_;
struct slim_handle_;
struct slim_opaque_;

// Declarations
struct TCertDBDesc_;
struct TCertDBManager_;
struct TCertDB_;
struct TCertStore_;
struct TMemCertStore_;
struct TRomCertStore_;
struct iTCertList_;

// Type aliases from DWARF
using TCertDB = TCertDB_;
using TCertDBDesc = TCertDBDesc_;
using TCertDBManager = TCertDBManager_;
using TCertFindInfo = TCertFindInfo_;
using TCertStore = TCertStore_;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using TCertStoreBeginFindProc = slim_int(*)(TCertStore*, slim_opaque, slim_opaque*);
using TCertStoreItem = TCertStoreItem_;
using TCertStoreCloseItemProc = void(*)(TCertStore*, slim_opaque, slim_opaque, TCertStoreItem*);
using TCertStoreCloseProc = void(*)(TCertStore*, slim_opaque);
using TCertStoreDeleteProc = slim_int(*)(TCertStore*, slim_opaque, slim_opaque);
using TCertStoreDesc = TCertStoreDesc_;
using TCertStoreEndFindProc = void(*)(TCertStore*, slim_opaque, slim_opaque);
using TCertStoreFindNextProc = slim_int(*)(TCertStore*, slim_opaque, slim_opaque, TCertFindInfo*, slim_opaque*);
using TCertStoreImportProc = slim_int(*)(TCertStore*, slim_opaque, TCertStoreItem*, slim_opaque*);
using TCertStoreOpenItemProc = slim_int(*)(TCertStore*, slim_opaque, slim_opaque, TCertStoreItem*);
using TCertStoreOpenProc = slim_int(*)(TCertStore*, slim_int, slim_opaque*);
using TCertStoreUpdateProc = slim_int(*)(TCertStore*, slim_opaque, slim_opaque, TCertStoreItem*, slim_int);
using TSpecArray = TSpecArray_;
using slim_handle = slim_handle_*;

struct TCertDBDesc_
{
public:
    slim_opaque fCertStoreDesc[3];  // offset: 0x0
};

struct TCertDBManager_
{
public:
    slim_int fFlag;  // offset: 0x0
    TCertDB* fDB;  // offset: 0x8
    TCertDBDesc fDesc;  // offset: 0x10
};

struct TCertDB_
{
public:
    TCertStore* fStore[3];  // offset: 0x0
};

struct TCertStore_
{
public:
    TCertStoreOpenProc fOpenProc;  // offset: 0x0
    TCertStoreCloseProc fCloseProc;  // offset: 0x8
    TCertStoreImportProc fImportProc;  // offset: 0x10
    TCertStoreDeleteProc fDeleteProc;  // offset: 0x18
    TCertStoreBeginFindProc fBeginFindProc;  // offset: 0x20
    TCertStoreFindNextProc fFindNextProc;  // offset: 0x28
    TCertStoreEndFindProc fEndFindProc;  // offset: 0x30
    TCertStoreOpenItemProc fOpenItemProc;  // offset: 0x38
    TCertStoreCloseItemProc fCloseItemProc;  // offset: 0x40
    TCertStoreUpdateProc fUpdateProc;  // offset: 0x48
};

struct TMemCertStore_
{
public:
    TCertStore fBase;  // offset: 0x0
    slim_handle fItemList;  // offset: 0x50
    slim_int fMaxItems;  // offset: 0x58
    slim_int fCurrentItems;  // offset: 0x5c
    TCertStoreDesc* fHeadDesc;  // offset: 0x60
};

struct TRomCertStore_
{
public:
    TCertStore fBase;  // offset: 0x0
    slim_handle fItemList;  // offset: 0x50
    slim_int fMaxItems;  // offset: 0x58
    slim_int fCurrentItems;  // offset: 0x5c
    TCertStoreDesc* fHeadDesc;  // offset: 0x60
};

struct iTCertList_
{
public:
    TSpecArray fBase;  // offset: 0x0
    slim_int fType;  // offset: 0x20
    TCertDBManager* fManager;  // offset: 0x28
};
