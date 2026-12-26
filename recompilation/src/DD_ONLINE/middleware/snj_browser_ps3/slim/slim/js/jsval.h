#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
struct TJSAddr_;
struct TJSCCodeInfo_;
struct TJSClass_;
struct TJSDelayObjectBase_;
struct iTFixedString_;
struct iTJSFunction_;
struct iTJSObject_;
struct iTJSString_;
struct slim_opaque_;

// Declarations
union TJSValue_;
struct TJSValue_Addr_;
struct TJSValue_Addrpair_;
struct TJSValue_Base_;
struct TJSValue_Bool_;
struct TJSValue_CCode_;
struct TJSValue_DelayObject_;
struct TJSValue_Double_;
struct TJSValue_Function_;
struct TJSValue_GetterSetter_;
struct TJSValue_ID_;
struct TJSValue_Int_;
struct TJSValue_Intpair_;
struct TJSValue_Object_;
struct TJSValue_String_;
struct TJSValue_UserData_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using TJSAddr = TJSAddr_*;
using TJSCCodeInfo = TJSCCodeInfo_;
using TJSClass = TJSClass_;
using TJSDelayObjectBase = TJSDelayObjectBase_;
using TJSFunction = iTJSFunction_* *;
using TJSObject = iTJSObject_* *;
using TJSString = iTJSString_* *;
using TJSValue_Addr = TJSValue_Addr_;
using TJSValue_Addrpair = TJSValue_Addrpair_;
using TJSValue_Base = TJSValue_Base_;
using TJSValue_Bool = TJSValue_Bool_;
using TJSValue_CCode = TJSValue_CCode_;
using TJSValue_DelayObject = TJSValue_DelayObject_;
using TJSValue_Double = TJSValue_Double_;
using TJSValue_Function = TJSValue_Function_;
using TJSValue_GetterSetter = TJSValue_GetterSetter_;
using TJSValue_ID = TJSValue_ID_;
using TJSValue_Int = TJSValue_Int_;
using TJSValue_Intpair = TJSValue_Intpair_;
using TJSValue_Object = TJSValue_Object_;
using TJSValue_String = TJSValue_String_;
using TJSValue_UserData = TJSValue_UserData_;
using slim_bool = unsigned int;
using slim_double = double;
using slim_int = int;
using slim_long = long long int;
using slim_opaque = slim_opaque_*;

struct TJSValue_Addr_
{
public:
    slim_long fType;  // offset: 0x0
    TJSAddr fAddr;  // offset: 0x8
    slim_int fDepth;  // offset: 0x10
};

struct TJSValue_Addrpair_
{
public:
    slim_long fType;  // offset: 0x0
    TJSAddr fAddr1;  // offset: 0x8
    TJSAddr fAddr2;  // offset: 0x10
};

struct TJSValue_Base_
{
public:
    slim_long fType;  // offset: 0x0
};

struct TJSValue_Bool_
{
public:
    slim_long fType;  // offset: 0x0
    slim_bool fBool;  // offset: 0x8
};

struct TJSValue_CCode_
{
public:
    TJSCCodeInfo* fCCodeInfo;  // offset: 0x0
    slim_opaque fPreCheckData;  // offset: 0x8
    TJSObject fContextObject;  // offset: 0x10
};

struct TJSValue_DelayObject_
{
public:
    slim_long fType;  // offset: 0x0
    TJSClass* fClass;  // offset: 0x8
    TJSObject fContextObject;  // offset: 0x10
    TJSDelayObjectBase* fDelayObjectBase;  // offset: 0x18
};

struct TJSValue_Double_
{
public:
    slim_long fType;  // offset: 0x0
    slim_double fDouble;  // offset: 0x8
};

struct TJSValue_Function_
{
public:
    slim_long fType;  // offset: 0x0
    TJSFunction fFunction;  // offset: 0x8
    TJSObject fContextObject;  // offset: 0x10
};

struct TJSValue_GetterSetter_
{
public:
    slim_long fType;  // offset: 0x0
    TJSClass* fClass;  // offset: 0x8
    TJSObject fGetter;  // offset: 0x10
    TJSObject fSetter;  // offset: 0x18
};

struct TJSValue_ID_
{
public:
    slim_long fType;  // offset: 0x0
    slim_int fIDFlag;  // offset: 0x8
    TFixedString fID;  // offset: 0x10
    slim_int fLocalIndex;  // offset: 0x18
};

struct TJSValue_Int_
{
public:
    slim_long fType;  // offset: 0x0
    slim_int fInt;  // offset: 0x8
};

struct TJSValue_Intpair_
{
public:
    slim_long fType;  // offset: 0x0
    slim_long fInt1;  // offset: 0x8
    slim_long fInt2;  // offset: 0x10
    slim_long fInt3;  // offset: 0x18
};

struct TJSValue_Object_
{
public:
    slim_long fType;  // offset: 0x0
    TJSClass* fClass;  // offset: 0x8
    TJSObject fObject;  // offset: 0x10
};

struct TJSValue_String_
{
public:
    slim_long fType;  // offset: 0x0
    TJSString fString;  // offset: 0x8
};

struct TJSValue_UserData_
{
public:
    slim_long fType;  // offset: 0x0
    slim_opaque fUserData;  // offset: 0x8
    slim_opaque fUserData2;  // offset: 0x10
};

union TJSValue_
{
public:
    TJSValue_Base uBase;  // offset: 0x0
    TJSValue_String uString;  // offset: 0x0
    TJSValue_Int uInt;  // offset: 0x0
    TJSValue_Bool uBool;  // offset: 0x0
    TJSValue_Double uDouble;  // offset: 0x0
    TJSValue_Object uObject;  // offset: 0x0
    TJSValue_GetterSetter uGetterSetter;  // offset: 0x0
    TJSValue_Function uFunction;  // offset: 0x0
    TJSValue_CCode uCCode;  // offset: 0x0
    TJSValue_ID uID;  // offset: 0x0
    TJSValue_Intpair uIntpair;  // offset: 0x0
    TJSValue_UserData uUserData;  // offset: 0x0
    TJSValue_Addr uAddr;  // offset: 0x0
    TJSValue_Addrpair uAddrpair;  // offset: 0x0
    TJSValue_DelayObject uDelayObject;  // offset: 0x0
};
