#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "../basis/coll_s.h"
#include "jsval.h"

// Forward declarations
struct TJSCanPutInfo_;
struct TJSClass_;
struct TJSEnumCookie_;
struct TJSRegArray_;
union TJSValue_;
struct TListVisit_;
struct TList_;
struct TOpaqueArray_;
struct iTFixedString_;
struct iTJSDirectAccessor_;
struct iTJSObject_;
struct iTJSThread_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TJSBindHit_;
struct TJSBindListContainer_;
struct TJSBindMiss_;
struct TJSListVisitN_;
struct TJSMarkStack_;
struct TJSObjectClass_;
struct TJSSingleListContainer_;
struct iTJSBind_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TJSCanPutInfo = TJSCanPutInfo_;
using TJSClass = TJSClass_;
using TJSDirectAccessor = iTJSDirectAccessor_* *;
using TJSEnumCookie = TJSEnumCookie_;
using TJSObject = iTJSObject_* *;
using TJSRegArray = TJSRegArray_;
using TJSSingleListContainer = TJSSingleListContainer_;
using TJSThread = iTJSThread_* *;
using TJSValue = TJSValue_;
using TList = TList_;
using TListVisit = TListVisit_;
using TOpaqueArray = TOpaqueArray_;
using iTJSBind = iTJSBind_;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using js_apply_operator_proc = slim_int(*)(TJSValue*, slim_int, slim_opaque, TJSValue*);
using js_method_apply_operator = slim_int(*)(TJSThread, TJSObject, TFixedString, js_apply_operator_proc, slim_opaque, TJSValue*);
using slim_bool = unsigned int;
using js_method_call = slim_bool(*)(TJSThread, TJSObject, TJSObject, TJSRegArray*);
using js_method_can_put = slim_int(*)(TJSThread, TJSObject, TFixedString, TJSCanPutInfo*);
using js_method_construct = slim_bool(*)(TJSThread, TJSObject, TJSObject, TJSRegArray*);
using js_method_default_value = slim_int(*)(TJSThread, TJSObject, slim_int, slim_int);
using js_method_define_getter_setter = slim_int(*)(TJSThread, TJSObject, TFixedString, TJSObject, TJSObject);
using js_method_delete = slim_bool(*)(TJSThread, TJSObject, TFixedString);
using js_method_enum = slim_int(*)(TJSThread, TJSObject, TJSEnumCookie*, TFixedString*);
using js_method_finalize = void(*)(TJSClass*, TJSObject);
using js_method_first_enum_object = slim_int(*)(TJSThread, TJSObject, TJSObject*);
using js_method_gc_count = slim_int(*)(TJSClass*, TJSObject);
using js_method_gc_mark = void(*)(TJSClass*, TJSObject);
using js_method_get = slim_bool(*)(TJSThread, TJSObject, TFixedString, slim_int, TJSValue*);
using js_method_has_instance = slim_bool(*)(TJSThread, TJSObject, TJSValue*);
using js_method_has_property = slim_bool(*)(TJSThread, TJSObject, TFixedString, slim_int);
using js_method_is_undetectable = slim_bool(*)(TJSClass*, TJSObject);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using js_method_name = slim_char* (*)(TJSClass*, TJSObject);
using js_method_peek_direct_accessor = TJSDirectAccessor(*)(TJSClass*, TJSObject);
using js_method_put = slim_bool(*)(TJSThread, TJSObject, TFixedString, TJSValue*, slim_int);
using js_method_typeof = slim_char* (*)(TJSClass*, TJSObject, slim_int*);
using slim_pix = slim_pix_*;

struct TJSBindMiss_
{
public:
    TJSObject fObject;  // offset: 0x0
    TFixedString fID;  // offset: 0x8
};

struct TJSListVisitN_
{
public:
    TListVisit fMain;  // offset: 0x0
    TListVisit fSub;  // offset: 0x18
    TJSObject fPermanentObj;  // offset: 0x30
};

struct TJSMarkStack_
{
public:
    TOpaqueArray fBase;  // offset: 0x0
    slim_int fLength;  // offset: 0x18
};

struct TJSObjectClass_
{
public:
    slim_int fID;  // offset: 0x0
    js_method_name fNameProc;  // offset: 0x8
    js_method_typeof fTypeofProc;  // offset: 0x10
    js_method_get fGet;  // offset: 0x18
    js_method_put fPut;  // offset: 0x20
    js_method_can_put fCanPut;  // offset: 0x28
    js_method_has_property fHasProperty;  // offset: 0x30
    js_method_delete fDelete;  // offset: 0x38
    js_method_default_value fDefaultValue;  // offset: 0x40
    js_method_first_enum_object fFirstEnumObject;  // offset: 0x48
    js_method_enum fEnumerate;  // offset: 0x50
    js_method_finalize fFinalize;  // offset: 0x58
    js_method_construct fConstruct;  // offset: 0x60
    js_method_call fCall;  // offset: 0x68
    js_method_has_instance fHasInstance;  // offset: 0x70
    js_method_gc_count fGCCount;  // offset: 0x78
    js_method_gc_mark fGCMark;  // offset: 0x80
    js_method_apply_operator fApplyOperator;  // offset: 0x88
    js_method_peek_direct_accessor fPeekDirectAccessor;  // offset: 0x90
    js_method_is_undetectable fIsUndetectable;  // offset: 0x98
    js_method_define_getter_setter fDefineGetterSetter;  // offset: 0xa0
    TJSObjectClass_* fParentClass;  // offset: 0xa8
};

struct TJSSingleListContainer_
{
public:
    TList fBase;  // offset: 0x0
};

struct iTJSBind_
{
public:
    slim_opaque fHashNext;  // offset: 0x0
    TJSObject fObject;  // offset: 0x8
    TFixedString fID;  // offset: 0x10
    slim_int fAttribute;  // offset: 0x18
    TJSValue fValue;  // offset: 0x20
    slim_int fHash;  // offset: 0x40
};

struct TJSBindHit_
{
public:
    iTJSBind fiBind;  // offset: 0x0
    slim_pix fBind;  // offset: 0x48
};

struct TJSBindListContainer_
{
public:
    TJSSingleListContainer fBase;  // offset: 0x0
};
