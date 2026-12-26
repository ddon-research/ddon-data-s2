// Reconstructed from the game's DWARF debug information.
#include <new>
#include "appmngr.h"
#include "../../../slim/slim/basis/base.h"
#include "../../../../../../generated/shared/browser.h"
#include "../../../slim/slim/ssl/cert.h"
#include "../../../slim/slim/inet/content.h"
#include "../../../slim/slim/www/pagesave.h"
#include "../../../slim/slim/www/visit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using slim_int = int;
extern "C" void TAppBrowser_ActivateWindowNth(TAppBrowser self, slim_int in_nth);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TBrowserVisit = TBrowserVisit_;
extern "C" TBrowserVisit* TAppBrowser_BrowserVisit(TAppBrowser self);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using slim_int = int;
extern "C" void TAppBrowser_BrowserWindowDeleteNth(TAppBrowser self, slim_int in_nth);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TCertList = iTCertList_* *;
extern "C" void TAppBrowser_CloseCertDB(TAppBrowser self, TCertList in_certlist);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TBrowserPageSaveInfo = TBrowserPageSaveInfo_;
extern "C" void TAppBrowser_FinalizePageSaveInfo(TAppBrowser self, TBrowserPageSaveInfo* in_info);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
extern "C" void TAppBrowser_FocusPaneNextForIFrame(TAppBrowser self);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TCertList = iTCertList_* *;
extern "C" TCertList TAppBrowser_GetServerCert(TAppBrowser self);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using slim_bool = unsigned int;
extern "C" slim_bool TAppBrowser_HasNextFrame(TAppBrowser self);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TBrowserPageSaveInfo = TBrowserPageSaveInfo_;
extern "C" void TAppBrowser_InitializePageSaveInfo(TAppBrowser self, TBrowserPageSaveInfo* in_info);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TBrowserPageSaveInfo = TBrowserPageSaveInfo_;
using slim_int = int;
extern "C" slim_int TAppBrowser_MakeAndSetupPageSaveInfo(TAppBrowser self, TBrowserPageSaveInfo* in_info, slim_int in_flag);
using TApplication = iTApplication_* *;
using TAppBrowser = TApplication;
using TCertList = iTCertList_* *;
using slim_bool = unsigned int;
extern "C" slim_bool TAppBrowser_OpenCertDB(TAppBrowser self, TCertList* in_certlist);

__attribute__((weak)) void TAppBrowser_ActivateWindowNth(TAppBrowser self, slim_int in_nth) {
    DDON_STUB("TAppBrowser_ActivateWindowNth")
    /* stub */
}

__attribute__((weak)) void TAppBrowser_BrowserWindowDeleteNth(TAppBrowser self, slim_int in_nth) {
    DDON_STUB("TAppBrowser_BrowserWindowDeleteNth")
    /* stub */
}

__attribute__((weak)) TCertList TAppBrowser_GetServerCert(TAppBrowser self) {
    DDON_STUB("TAppBrowser_GetServerCert")
    return {};
}

__attribute__((weak)) slim_bool TAppBrowser_OpenCertDB(TAppBrowser self, TCertList* in_certlist) {
    DDON_STUB("TAppBrowser_OpenCertDB")
    return {};
}

__attribute__((weak)) void TAppBrowser_CloseCertDB(TAppBrowser self, TCertList in_certlist) {
    DDON_STUB("TAppBrowser_CloseCertDB")
    /* stub */
}

__attribute__((weak)) slim_bool TAppBrowser_HasNextFrame(TAppBrowser self) {
    DDON_STUB("TAppBrowser_HasNextFrame")
    return {};
}

__attribute__((weak)) void TAppBrowser_FocusPaneNextForIFrame(TAppBrowser self) {
    DDON_STUB("TAppBrowser_FocusPaneNextForIFrame")
    /* stub */
}

__attribute__((weak)) void TAppBrowser_InitializePageSaveInfo(TAppBrowser self, TBrowserPageSaveInfo* in_info) {
    DDON_STUB("TAppBrowser_InitializePageSaveInfo")
    /* stub */
}

__attribute__((weak)) void TAppBrowser_FinalizePageSaveInfo(TAppBrowser self, TBrowserPageSaveInfo* in_info) {
    DDON_STUB("TAppBrowser_FinalizePageSaveInfo")
    /* stub */
}

__attribute__((weak)) slim_int TAppBrowser_MakeAndSetupPageSaveInfo(TAppBrowser self, TBrowserPageSaveInfo* in_info, slim_int in_flag) {
    DDON_STUB("TAppBrowser_MakeAndSetupPageSaveInfo")
    return {};
}

__attribute__((weak)) TBrowserVisit* TAppBrowser_BrowserVisit(TAppBrowser self) {
    DDON_STUB("TAppBrowser_BrowserVisit")
    return nullptr;
}

