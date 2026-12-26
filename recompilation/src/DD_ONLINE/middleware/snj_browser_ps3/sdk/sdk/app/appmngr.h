#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../slim/slim/basis/arena.h"

// Forward declarations
struct TDataArena_;
struct TExtEvent_;
struct iTFixedString_;
struct slim_handle_;
struct slim_opaque_;
struct slim_pix_;

// Declarations
struct TApplicationClass_;
struct TApplicationEvent_;
struct TApplicationManager_;
struct iTApplication_;

// Type aliases from DWARF
using TApplication = iTApplication_* *;
using TApplicationClass = TApplicationClass_;
using TApplicationEvent = TApplicationEvent_;
using TApplicationManager = TApplicationManager_;
using TDataArena = TDataArena_;
using TExtEvent = TExtEvent_;
using TFixedString = iTFixedString_* *;
using slim_bool = unsigned int;
using slim_handle = slim_handle_*;
using slim_int = int;
using slim_opaque = slim_opaque_*;
using slim_pix = slim_pix_*;

struct TApplicationClass_
{
public:
    TApplicationManager* fManager;  // offset: 0x0
    TApplication fApplication;  // offset: 0x8
    TApplication(*fNewProc)(TApplicationClass*);  // offset: 0x10
    void(*fDeleteProc)(TApplication);  // offset: 0x18
    slim_bool(*fClassEventProc)(TApplication, TApplicationEvent*);  // offset: 0x20
    slim_bool(*fEventProc)(TApplication, TApplicationEvent*);  // offset: 0x28
    void(*fEventTidyProc)(TApplicationClass*, TApplicationEvent*);  // offset: 0x30
    slim_int(*fProgressProc)(TApplication, slim_int);  // offset: 0x38
};

struct TApplicationEvent_
{
public:
    slim_int fID;  // offset: 0x0
    TApplication fTarget;  // offset: 0x8
    TApplication fOriginator;  // offset: 0x10
    slim_int fSubType;  // offset: 0x18
    slim_int fX;  // offset: 0x1c
    slim_int fY;  // offset: 0x20
    slim_int fModifiers;  // offset: 0x24
    slim_opaque fArg;  // offset: 0x28
};

struct TApplicationManager_
{
public:
    TDataArena fDataArena;  // offset: 0x0
    void(*fGenericNotifyProc)(TApplicationManager*, slim_int);  // offset: 0x28
    void(*fCustomNotifyProc)(TApplicationManager*, slim_int);  // offset: 0x30
    slim_bool(*fTranslatorProc)(TApplicationManager*, TExtEvent*, TApplicationEvent*);  // offset: 0x38
    slim_bool(*fExternalQueueProc)(TApplicationManager*, TApplicationEvent*, slim_opaque);  // offset: 0x40
    slim_opaque fExternalQueueArg;  // offset: 0x48
    slim_pix fAppClassList;  // offset: 0x50
    slim_pix fProgressList;  // offset: 0x58
    slim_pix fTimerList;  // offset: 0x60
    slim_int fTimerSemaphore;  // offset: 0x68
    slim_int fTimerLastCheckTick;  // offset: 0x6c
    slim_int fMinElapse;  // offset: 0x70
    slim_pix fInstanceList;  // offset: 0x78
    slim_pix fActiveList;  // offset: 0x80
    slim_pix fDaemonList;  // offset: 0x88
    slim_int fInstanceSemaphore;  // offset: 0x90
    TApplication fActivateTarget;  // offset: 0x98
    slim_pix fQueue;  // offset: 0xa0
    slim_int fStatus;  // offset: 0xa8
    slim_bool fQuit;  // offset: 0xac
    slim_bool fStop;  // offset: 0xb0
    slim_bool fFirstExecution;  // offset: 0xb4
    TFixedString fDefaultAppName;  // offset: 0xb8
    slim_opaque* fAMS;  // offset: 0xc0
    slim_int fCriticalConditions;  // offset: 0xc8
    slim_int fMemoryCrisis;  // offset: 0xcc
    slim_handle fReserveMemory;  // offset: 0xd0
    slim_int fReserveSize;  // offset: 0xd8
};

struct iTApplication_
{
public:
    TApplicationClass* fClass;  // offset: 0x0
    TApplication fNext;  // offset: 0x8
    slim_bool fTerminate;  // offset: 0x10
    slim_opaque fUserData;  // offset: 0x18
    slim_int fCriticalCondition;  // offset: 0x20
};
