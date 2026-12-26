#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../basis/coll.h"
#include "jslist.h"
#include "jsobj.h"
#include "../basis/regexp.h"

// Forward declarations
struct THashTableNode_;
struct TI18NConverterClass_;
struct TJSBindHit_;
struct TJSBindListContainer_;
struct TJSBindMiss_;
struct TJSCCodeInfo_;
struct TJSCCodeTable_;
struct TJSDelayCCodeObject_;
struct TJSDelayCConsObject_;
struct TJSDelayObject_;
struct TJSDelayPrototype_;
struct TJSExactTime_;
struct TJSListVisitN_;
struct TJSMarkStack_;
struct TJSObjectClass_;
struct TJSOpaqueContainerList_;
struct TMultiTableHash_;
struct TRegExpClass_;
struct TSpecList_;
struct iTFixedString_;
struct iTJSBind_;
struct iTJSContext_;
struct iTJSString_;
struct iTJSThread_;
struct slim_opaque_;

// Declarations
struct TJSClass_;

// Type aliases from DWARF
using TFixedString = iTFixedString_* *;
using THashTableNode = THashTableNode_;
using TI18NConverterClass = TI18NConverterClass_;
using TJSBindHit = TJSBindHit_;
using TJSBindListContainer = TJSBindListContainer_;
using TJSBindMiss = TJSBindMiss_;
using TJSCCodeInfo = TJSCCodeInfo_;
using TJSCCodeTable = TJSCCodeTable_;
using TJSContext = iTJSContext_* *;
using TJSDelayCCodeObject = TJSDelayCCodeObject_;
using TJSDelayCConsObject = TJSDelayCConsObject_;
using TJSDelayObject = TJSDelayObject_;
using TJSDelayPrototype = TJSDelayPrototype_;
using TJSExactTime = TJSExactTime_;
using TJSListVisitN = TJSListVisitN_;
using TJSMarkStack = TJSMarkStack_;
using TJSObjectClass = TJSObjectClass_;
using TSpecList = TSpecList_;
using TJSObjectList = TSpecList;
using TJSOpaqueContainerList = TJSOpaqueContainerList_;
using TJSString = iTJSString_* *;
using TJSThread = iTJSThread_* *;
using TMultiTableHash = TMultiTableHash_;
using TRegExpClass = TRegExpClass_;
using iTJSBind = iTJSBind_;
using slim_opaque = slim_opaque_*;
using js_ibind_find_proc = void(*)(iTJSBind*, slim_opaque);
using slim_bool = unsigned int;
using js_post_timeout_dialog_proc = slim_bool(*)(slim_opaque);
using js_zap_timeout_related_commands_proc = void(*)(slim_opaque);
using slim_int = int;

struct TJSClass_
{
public:
    slim_int fFlag;  // offset: 0x0
    TJSObjectList fObjList;  // offset: 0x8
    TJSMarkStack fMark;  // offset: 0x38
    TJSListVisitN fObjVisit;  // offset: 0x58
    slim_int fItems;  // offset: 0x90
    slim_int fRemain;  // offset: 0x94
    TJSBindListContainer fBindContainer;  // offset: 0x98
    TMultiTableHash fHash;  // offset: 0xc8
    THashTableNode fTableNode[5];  // offset: 0x118
    js_ibind_find_proc fBindFindProc;  // offset: 0x190
    slim_opaque fBindFindArg;  // offset: 0x198
    TJSBindHit fBindHitTable[32];  // offset: 0x1a0
    TJSBindMiss fBindMissTable[64];  // offset: 0xba0
    TJSContext fContextFirst;  // offset: 0xfa0
    slim_int fUsedContext;  // offset: 0xfa8
    TJSThread fThreadFirst;  // offset: 0xfb0
    TJSThread fProgressThread;  // offset: 0xfb8
    TJSOpaqueContainerList fFunctionContainer;  // offset: 0xfc0
    TFixedString fFS_arguments;  // offset: 0xff0
    TFixedString fFS_toString;  // offset: 0xff8
    TFixedString fFS_valueOf;  // offset: 0x1000
    TFixedString fFS_length;  // offset: 0x1008
    TFixedString fFS_callee;  // offset: 0x1010
    TFixedString fFS_constructor;  // offset: 0x1018
    TFixedString fFS_prototype;  // offset: 0x1020
    TJSString fEmptyJSString;  // offset: 0x1028
    TJSObjectClass* fJSContextObjectClass;  // offset: 0x1030
    TJSObjectClass* fJSArrayObjectClass;  // offset: 0x1038
    TJSDelayCCodeObject* fJSArrayPrototype_BindDelayCCodeObj;  // offset: 0x1040
    slim_int fJSArrayPrototype_Size_BindDelayCCodeObj;  // offset: 0x1048
    TJSDelayCConsObject* fJSDelayCConsObject_Array;  // offset: 0x1050
    TJSObjectClass* fJSBooleanObjectClass;  // offset: 0x1058
    TJSDelayCCodeObject* fJSBooleanPrototype_MethodTable;  // offset: 0x1060
    slim_int fJSBooleanPrototype_Size_MethodTable;  // offset: 0x1068
    TJSDelayCConsObject* fJSDelayCConsObject_Boolean;  // offset: 0x1070
    TJSObjectClass* fJSDateObjectClass;  // offset: 0x1078
    TJSDelayCCodeObject* fJSDate_BindDelayCCodeObj;  // offset: 0x1080
    slim_int fJSDate_Size_BindDelayCCodeObj;  // offset: 0x1088
    TJSDelayCCodeObject* fJSDatePrototype_BindDelayCCodeObj;  // offset: 0x1090
    slim_int fJSDatePrototype_Size_BindDelayCCodeObj;  // offset: 0x1098
    TJSDelayCConsObject* fJSDelayCConsObject_Date;  // offset: 0x10a0
    TJSObjectClass* fJSErrorObjectClass;  // offset: 0x10a8
    TJSDelayCCodeObject* fJSErrorPrototype_BindDelayCCodeObj;  // offset: 0x10b0
    slim_int fJSErrorPrototype_Size_BindDelayCCodeObj;  // offset: 0x10b8
    TJSDelayCConsObject* fJSDelayCConsObject_Error;  // offset: 0x10c0
    TJSDelayCConsObject* fJSDelayCConsObject_EvalError;  // offset: 0x10c8
    TJSDelayCConsObject* fJSDelayCConsObject_RangeError;  // offset: 0x10d0
    TJSDelayCConsObject* fJSDelayCConsObject_ReferenceError;  // offset: 0x10d8
    TJSDelayCConsObject* fJSDelayCConsObject_SyntaxError;  // offset: 0x10e0
    TJSDelayCConsObject* fJSDelayCConsObject_TypeError;  // offset: 0x10e8
    TJSDelayCConsObject* fJSDelayCConsObject_URIError;  // offset: 0x10f0
    TJSObjectClass* fJSArgumentsObjectClass;  // offset: 0x10f8
    TJSDelayObject* fJSDelayObject_Arguments;  // offset: 0x1100
    TJSObjectClass* fJSLocalObjectClass;  // offset: 0x1108
    TJSObjectClass* fJSLocalHashObjectClass;  // offset: 0x1110
    TJSObjectClass* fJSFunctionObjectClass;  // offset: 0x1118
    TJSObjectClass* fJSCCodeObjectClass;  // offset: 0x1120
    TJSCCodeTable* fJSFunctionClass_InitializeTable;  // offset: 0x1128
    TJSDelayCCodeObject* fJSFunctionPrototype_DelayCCodeObjTable;  // offset: 0x1130
    slim_int fJSFunctionPrototype_Size_DelayCCodeObjTable;  // offset: 0x1138
    TJSCCodeInfo* fJSFunctionPrototype;  // offset: 0x1140
    TJSDelayCCodeObject* fJSGlobalObject_BindFunction;  // offset: 0x1148
    slim_int fJSGlobalObject_Size_BindFunction;  // offset: 0x1150
    TJSObjectClass* fJSMathObjectClass;  // offset: 0x1158
    TJSDelayCCodeObject* fJSMathObject_BindFunction;  // offset: 0x1160
    slim_int fJSMathObject_Size_BindFunction;  // offset: 0x1168
    TJSDelayObject* fJSDelayObject_Math;  // offset: 0x1170
    TJSObjectClass* fJSNumberObjectClass;  // offset: 0x1178
    TJSDelayCCodeObject* fJSNumberPrototype_BindMethod;  // offset: 0x1180
    slim_int fJSNumberPrototype_Size_BindMethod;  // offset: 0x1188
    TJSDelayCConsObject* fJSDelayCConsObject_Number;  // offset: 0x1190
    TJSObjectClass* fJSObjectObjectClass;  // offset: 0x1198
    TJSCCodeTable* fJSObjectClass_InitializeTable;  // offset: 0x11a0
    TJSDelayPrototype* fJSDelayPrototype_New;  // offset: 0x11a8
    TJSDelayCCodeObject* fJSObjectPrototype_BindMethod;  // offset: 0x11b0
    slim_int fJSObjectPrototype_Size_BindMethod;  // offset: 0x11b8
    TJSObjectClass* fJSRegExpObjectClass;  // offset: 0x11c0
    TJSDelayCCodeObject* fJSRegExpPrototype_BindMethod;  // offset: 0x11c8
    slim_int fJSRegExpPrototype_Size_BindMethod;  // offset: 0x11d0
    TJSDelayCConsObject* fJSDelayCConsObject_RegExp;  // offset: 0x11d8
    TJSObjectClass* fJSStringObjectClass;  // offset: 0x11e0
    TJSDelayCCodeObject* fJSStringConstructor_BindFunction;  // offset: 0x11e8
    slim_int fJSStringConstructor_Size_BindFunction;  // offset: 0x11f0
    TJSDelayCCodeObject* fJSStringPrototype_BindMethod;  // offset: 0x11f8
    slim_int fJSStringPrototype_Size_BindMethod;  // offset: 0x1200
    TJSDelayCConsObject* fJSDelayCConsObject_String;  // offset: 0x1208
    TJSObjectClass* fJSDormantObjectClass;  // offset: 0x1210
    TJSCCodeInfo* fJSParseScript;  // offset: 0x1218
    TRegExpClass fRegExpClass;  // offset: 0x1220
    TJSExactTime fExactTime;  // offset: 0x1280
    TI18NConverterClass* fI18NConverterClass;  // offset: 0x1290
    slim_int fExecutionTimeout;  // offset: 0x1298
    slim_int fMaxStayTime;  // offset: 0x129c
    slim_int fMaxStayParseSteps;  // offset: 0x12a0
    js_post_timeout_dialog_proc fPostTimeoutDialogProc;  // offset: 0x12a8
    js_zap_timeout_related_commands_proc fZapTimeoutRelatedCommandsProc;  // offset: 0x12b0
    slim_opaque fUserData;  // offset: 0x12b8
    slim_int fGCDelayPeriod;  // offset: 0x12c0
    slim_int fRequestGCTime;  // offset: 0x12c4
    slim_int fGCSweepMaxTime;  // offset: 0x12c8
};
