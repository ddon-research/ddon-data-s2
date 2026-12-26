#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"

// Forward declarations
struct TBrowserVisitInfo_;
struct TDeserializable_;
struct THash_;
struct TSerializable_;
struct TSpecList_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TBrowserVisitClass_;
struct TBrowserVisit_;

// Type aliases from DWARF
using TBrowserVisit = TBrowserVisit_;
using TBrowserVisitClass = TBrowserVisitClass_;
using TBrowserVisitInfo = TBrowserVisitInfo_;
using TDeserializable = TDeserializable_;
using TBrowserVisit_GetDeserializableProc = void(*)(TBrowserVisit*, TDeserializable*);
using TSerializable = TSerializable_;
using TBrowserVisit_GetSerializableProc = void(*)(TBrowserVisit*, TSerializable*);
using slim_int = int;
using slim_pix = slim_pix_*;
using slim_opaque = slim_opaque_*;
using TBrowserVisit_NotifyProc = slim_int(*)(TBrowserVisit*, slim_int, slim_pix, TBrowserVisitInfo*, slim_opaque);
using THash = THash_;
using TSpecList = TSpecList_;
using slim_bool = unsigned int;

struct TBrowserVisitClass_
{
public:
    slim_int fMaxEntries;  // offset: 0x0
    slim_int fDaysToExpire;  // offset: 0x4
    slim_bool fInhibit;  // offset: 0x8
};

struct TBrowserVisit_
{
public:
    TBrowserVisitClass* fClass;  // offset: 0x0
    TSpecList fList;  // offset: 0x8
    THash fHash;  // offset: 0x38
    slim_opaque fHashTable[16];  // offset: 0x80
    slim_opaque fSerializationCtx;  // offset: 0x100
    TBrowserVisit_NotifyProc fNotifyProc;  // offset: 0x108
    slim_opaque fNotifyAux;  // offset: 0x110
    TBrowserVisit_GetSerializableProc fGetSerializableProc;  // offset: 0x118
    TBrowserVisit_GetDeserializableProc fGetDeserializableProc;  // offset: 0x120
};
