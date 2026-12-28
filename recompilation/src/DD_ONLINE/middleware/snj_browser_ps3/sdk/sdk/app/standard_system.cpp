// Reconstructed from the game's DWARF debug information.
#include <new>
#include "appmngr.h"
#include "../../../slim/slim/basis/base.h"
#include "../../../../../../generated/shared/browser.h"
#include "../libbrow/brwlib.h"
#include "netmngr.h"
#include "repository.h"
#include "../../../slim/slim/wave/wave.h"
#include "../../../slim/slim/wave/wvpeer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using TEvent = TEvent_;
using TWave = TWave_;
using slim_opaque = slim_opaque_*;
extern "C" void StandardSystem_EventCommandProc(TWave* in_wave, TEvent* in_event, slim_opaque in_arg);
using TApplicationManager = TApplicationManager_;
using TBrowser = TBrowser_;
using TNetManager = TNetManager_;
using TRepository = TRepository_;
using TWave = TWave_;
extern "C" void StandardSystem_Finalize(TWave* in_wave, TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository);
using TWave = TWave_;
extern "C" void StandardSystem_FinalizeWaveCompo(TWave* in_wave);
using TApplicationManager = TApplicationManager_;
using TBrowser = TBrowser_;
using TBrowserLib = TBrowserLib_;
using TNetManager = TNetManager_;
using TRepository = TRepository_;
using TWave = TWave_;
using slim_bool = unsigned int;
extern "C" slim_bool StandardSystem_Initialize(TWave* in_wave, TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository, TBrowserLib* in_brwlib);
using TWave = TWave_;
extern "C" void StandardSystem_InitializeWaveCompo(TWave* in_wave);
using TNetManager = TNetManager_;
using TRepository = TRepository_;
using TWave = TWave_;
using slim_int = int;
extern "C" void StandardSystem_UpdatePreference(TWave* in_wave, TRepository* in_repository, TNetManager* in_netmngr, slim_int in_prefid);

using TWave = TWave_;
static void StandardSystem_RegisterMouseCursor(TWave* in_wave) __asm__("StandardSystem_RegisterMouseCursor");
using TApplicationManager = TApplicationManager_;
using slim_int = int;
static void StandardSystem_AppMngrNotifyProc(TApplicationManager* in_appmngr, slim_int in_id) __asm__("StandardSystem_AppMngrNotifyProc");
using TRepository = TRepository_;
static void StandardSystem_RepositorySetup(TRepository* in_repository) __asm__("StandardSystem_RepositorySetup");
using TApplicationManager = TApplicationManager_;
using TBrowser = TBrowser_;
using TBrowserLib = TBrowserLib_;
using TNetManager = TNetManager_;
using TRepository = TRepository_;
using slim_bool = unsigned int;
static slim_bool StandardSystem_InitializeApplication(TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository, TBrowserLib* in_brwlib) __asm__("StandardSystem_InitializeApplication");
using TBrowser = TBrowser_;
static void StandardSystem_RegisterPlugin(TBrowser* in_browser) __asm__("StandardSystem_RegisterPlugin");
static void StandardSystem_UnregisterKeyboardProc() __asm__("StandardSystem_UnregisterKeyboardProc");
using TBrowser = TBrowser_;
static void StandardSystem_UnregisterPlugin(TBrowser* in_browser) __asm__("StandardSystem_UnregisterPlugin");
using TApplicationManager = TApplicationManager_;
using TBrowser = TBrowser_;
using TNetManager = TNetManager_;
using TRepository = TRepository_;
static void StandardSystem_FinalizeApplication(TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository) __asm__("StandardSystem_FinalizeApplication");
using TWave = TWave_;
static void StandardSystem_UnregisterMouseCursor(TWave* in_wave) __asm__("StandardSystem_UnregisterMouseCursor");
__attribute__((weak)) slim_bool StandardSystem_Initialize(TWave* in_wave, TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository, TBrowserLib* in_brwlib) {
    DDON_STUB("StandardSystem_Initialize")
    return {};
}

static __attribute__((used)) void StandardSystem_RegisterMouseCursor(TWave* in_wave) {
    DDON_STUB("StandardSystem_RegisterMouseCursor")
    /* stub */
}

static __attribute__((used)) void StandardSystem_AppMngrNotifyProc(TApplicationManager* in_appmngr, slim_int in_id) {
    DDON_STUB("StandardSystem_AppMngrNotifyProc")
    /* stub */
}

static __attribute__((used)) void StandardSystem_RepositorySetup(TRepository* in_repository) {
    DDON_STUB("StandardSystem_RepositorySetup")
    /* stub */
}

static __attribute__((used)) slim_bool StandardSystem_InitializeApplication(TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository, TBrowserLib* in_brwlib) {
    DDON_STUB("StandardSystem_InitializeApplication")
    return {};
}

static __attribute__((used)) void StandardSystem_RegisterPlugin(TBrowser* in_browser) {
    DDON_STUB("StandardSystem_RegisterPlugin")
    /* stub */
}

__attribute__((weak)) void StandardSystem_UpdatePreference(TWave* in_wave, TRepository* in_repository, TNetManager* in_netmngr, slim_int in_prefid) {
    DDON_STUB("StandardSystem_UpdatePreference")
    /* stub */
}

__attribute__((weak)) void StandardSystem_Finalize(TWave* in_wave, TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository) {
    DDON_STUB("StandardSystem_Finalize")
    /* stub */
}

static __attribute__((used)) void StandardSystem_UnregisterKeyboardProc() {
    DDON_STUB("StandardSystem_UnregisterKeyboardProc")
    /* stub */
}

static __attribute__((used)) void StandardSystem_UnregisterPlugin(TBrowser* in_browser) {
}

static __attribute__((used)) void StandardSystem_FinalizeApplication(TApplicationManager* in_appmngr, TBrowser* in_browser, TNetManager* in_netmngr, TRepository* in_repository) {
    DDON_STUB("StandardSystem_FinalizeApplication")
    /* stub */
}

static __attribute__((used)) void StandardSystem_UnregisterMouseCursor(TWave* in_wave) {
    DDON_STUB("StandardSystem_UnregisterMouseCursor")
    /* stub */
}

__attribute__((weak)) void StandardSystem_InitializeWaveCompo(TWave* in_wave) {
    DDON_STUB("StandardSystem_InitializeWaveCompo")
    /* stub */
}

__attribute__((weak)) void StandardSystem_FinalizeWaveCompo(TWave* in_wave) {
    DDON_STUB("StandardSystem_FinalizeWaveCompo")
    /* stub */
}

__attribute__((weak)) void StandardSystem_EventCommandProc(TWave* in_wave, TEvent* in_event, slim_opaque in_arg) {
    DDON_STUB("StandardSystem_EventCommandProc")
    /* stub */
}

