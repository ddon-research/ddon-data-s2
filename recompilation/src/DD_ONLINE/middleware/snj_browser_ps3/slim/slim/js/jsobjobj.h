#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TJSDelayObjectBase_;
struct TJSRegArray_;
union TJSValue_;
struct iTFixedString_;
struct iTJSObject_;
struct iTJSThread_;
struct slim_opaque_;

// Declarations
struct TJSCCodeInfo_;
struct TJSDelayCCodeObject_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TJSCCodeInfo = TJSCCodeInfo_;
using TJSDelayObjectBase = TJSDelayObjectBase_;
using TJSObject = iTJSObject_* *;
using TJSRegArray = TJSRegArray_;
using TJSThread = iTJSThread_* *;
using TJSValue = TJSValue_;
using js_ccode = void(*)(TJSThread, TJSObject, TJSObject, TJSRegArray*);
using slim_bool = unsigned int;
using js_proc_new_delay_obj = slim_bool(*)(TJSThread, TJSObject, TFixedString, TJSDelayObjectBase*, TJSValue*);
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_jsccode_precheck_proc = void(*)(TJSThread, TJSObject, TJSObject, TJSRegArray*, slim_opaque);

struct TJSCCodeInfo_
{
public:
    slim_char* fFuncName;  // offset: 0x0
    js_ccode fCCodeProc;  // offset: 0x8
    slim_int fArgc;  // offset: 0x10
    slim_jsccode_precheck_proc fPreCheckProc;  // offset: 0x18
};

struct TJSDelayCCodeObject_
{
public:
    js_proc_new_delay_obj fDelayNewProc;  // offset: 0x0
    slim_char* fName;  // offset: 0x8
    slim_int fLen;  // offset: 0x10
    slim_int fAttr;  // offset: 0x14
    TJSCCodeInfo fCCodeInfo;  // offset: 0x18
};
