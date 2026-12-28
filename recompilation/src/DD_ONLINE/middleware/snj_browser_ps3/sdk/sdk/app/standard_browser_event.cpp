// Reconstructed from the game's DWARF debug information.
#include <new>
#include "appmngr.h"
#include "../../../slim/slim/basis/base.h"
#include "../../../../../../generated/shared/browser.h"
#include "netmngr.h"
#include "../../../slim/slim/www/pagesave.h"
#include "repository.h"
#include "../../wave/apps/browser/stdbrwsr.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TApplicationEvent = TApplicationEvent_;
using slim_bool = unsigned int;
extern "C" slim_bool StandardBrowser_EventProc(TAppBrowser in_app, TApplicationEvent* in_event);
using TApplicationClass = TApplicationClass_;
using TApplicationEvent = TApplicationEvent_;
extern "C" void StandardBrowser_EventTidyProc(TApplicationClass* in_class, TApplicationEvent* in_event);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Finalize(TStandardBrowser self);
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
extern "C" slim_bool TStandardBrowser_Stop(TStandardBrowser self);

using TApplicationClass = TApplicationClass_;
using TApplicationEvent = TApplicationEvent_;
using TBrowser = TBrowser_;
static void StandardBrowser_MessageTidy(TApplicationClass* in_class, TApplicationEvent* in_event, TBrowser* in_browser) __asm__("StandardBrowser_MessageTidy");
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TApplicationEvent = TApplicationEvent_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_HandleInitialize(TStandardBrowser self, TAppBrowser in_app, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleInitialize");
using TApplicationEvent = TApplicationEvent_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_HandleStart(TStandardBrowser self, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleStart");
using TApplicationEvent = TApplicationEvent_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_HandleMessage(TStandardBrowser self, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleMessage");
using TApplicationEvent = TApplicationEvent_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_HandleStop(TStandardBrowser self, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleStop");
using TApplicationEvent = TApplicationEvent_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_HandleFinalize(TStandardBrowser self, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleFinalize");
using TApplicationEvent = TApplicationEvent_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static slim_bool TStandardBrowser_HandleActivate(TStandardBrowser self, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleActivate");
using TApplicationEvent = TApplicationEvent_;
using TNetManager = TNetManager_;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TStandardBrowser_HandleNetwork(TStandardBrowser self, TNetManager* in_netmngr, slim_int in_notify, slim_int in_ifid, TApplicationEvent* in_event) __asm__("TStandardBrowser_HandleNetwork");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_bool = unsigned int;
static void TStandardBrowser_NotifyChangeSecureZone(TStandardBrowser self, slim_bool in_secure_zone_in) __asm__("TStandardBrowser_NotifyChangeSecureZone");
using slim_opaque = slim_opaque_*;
using TAWSWindow = slim_opaque;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
static void TStandardBrowser_NotifyWindowActivate(TStandardBrowser self, TAWSWindow in_wnd) __asm__("TStandardBrowser_NotifyWindowActivate");
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
using slim_short = short;
static void TStandardBrowser_NotifyWindowScroll(TStandardBrowser self, slim_short x, slim_short y) __asm__("TStandardBrowser_NotifyWindowScroll");
__attribute__((weak)) void StandardBrowser_EventTidyProc(TApplicationClass* in_class, TApplicationEvent* in_event) {
    DDON_STUB("StandardBrowser_EventTidyProc")
    /* stub */
}

static __attribute__((used)) void StandardBrowser_MessageTidy(TApplicationClass* in_class, TApplicationEvent* in_event, TBrowser* in_browser) {
    DDON_STUB("StandardBrowser_MessageTidy")
    /* stub */
}

__attribute__((weak)) slim_bool StandardBrowser_EventProc(TAppBrowser in_app, TApplicationEvent* in_event) {
    DDON_STUB("StandardBrowser_EventProc")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleInitialize(TStandardBrowser self, TAppBrowser in_app, TApplicationEvent* in_event) {
    DDON_STUB("TStandardBrowser_HandleInitialize")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleStart(TStandardBrowser self, TApplicationEvent* in_event) {
    DDON_STUB("TStandardBrowser_HandleStart")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleMessage(TStandardBrowser self, TApplicationEvent* in_event) {
    DDON_STUB("TStandardBrowser_HandleMessage")
    return {};
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleStop(TStandardBrowser self, TApplicationEvent* in_event) {
    return TStandardBrowser_Stop(self);
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleFinalize(TStandardBrowser self, TApplicationEvent* in_event) {
    return TStandardBrowser_Finalize(self);
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleActivate(TStandardBrowser self, TApplicationEvent* in_event) {
    return 0;
}

static __attribute__((used)) slim_bool TStandardBrowser_HandleNetwork(TStandardBrowser self, TNetManager* in_netmngr, slim_int in_notify, slim_int in_ifid, TApplicationEvent* in_event) {
    DDON_STUB("TStandardBrowser_HandleNetwork")
    return {};
}

static __attribute__((used)) void TStandardBrowser_NotifyChangeSecureZone(TStandardBrowser self, slim_bool in_secure_zone_in) {
    DDON_STUB("TStandardBrowser_NotifyChangeSecureZone")
    /* stub */
}

static __attribute__((used)) void TStandardBrowser_NotifyWindowActivate(TStandardBrowser self, TAWSWindow in_wnd) {
    DDON_STUB("TStandardBrowser_NotifyWindowActivate")
    /* stub */
}

static __attribute__((used)) void TStandardBrowser_NotifyWindowScroll(TStandardBrowser self, slim_short x, slim_short y) {
    DDON_STUB("TStandardBrowser_NotifyWindowScroll")
    /* stub */
}

