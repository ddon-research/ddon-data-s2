// Reconstructed from the game's DWARF debug information.
#include <new>
#include "browser_clientcert_import_dialog.h"
#include "../../../../../slim/slim/ssl/cert.h"
#include "../stdbrwsr.h"
#include "../../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using iTClientCertImportDialog = iTClientCertImportDialog_;
using TClientCertImportDialog = iTClientCertImportDialog* *;
using iTStandardBrowser = iTStandardBrowser_;
using TStandardBrowser = iTStandardBrowser* *;
extern "C" TClientCertImportDialog ClientCertImportDialog_New(TStandardBrowser in_browser);
using iTClientCertImportDialog = iTClientCertImportDialog_;
using TClientCertImportDialog = iTClientCertImportDialog* *;
extern "C" void TClientCertImportDialog_Delete(TClientCertImportDialog self);
using TCertList = iTCertList_* *;
using iTClientCertImportDialog = iTClientCertImportDialog_;
using TClientCertImportDialog = iTClientCertImportDialog* *;
using slim_int = int;
extern "C" slim_int TClientCertImportDialog_DoModal(TClientCertImportDialog self, TCertList in_list, slim_int* out_result);

using TCertList = iTCertList_* *;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool ClientCertImportDialog_ConfirmProc(TCertList in_list, slim_int in_verify_result, slim_opaque in_arg) __asm__("ClientCertImportDialog_ConfirmProc");
__attribute__((weak)) TClientCertImportDialog ClientCertImportDialog_New(TStandardBrowser in_browser) {
    DDON_STUB("ClientCertImportDialog_New")
    return {};
}

__attribute__((weak)) void TClientCertImportDialog_Delete(TClientCertImportDialog self) {
    DDON_STUB("TClientCertImportDialog_Delete")
    /* stub */
}

__attribute__((weak)) slim_int TClientCertImportDialog_DoModal(TClientCertImportDialog self, TCertList in_list, slim_int* out_result) {
    DDON_STUB("TClientCertImportDialog_DoModal")
    return {};
}

static __attribute__((used)) slim_bool ClientCertImportDialog_ConfirmProc(TCertList in_list, slim_int in_verify_result, slim_opaque in_arg) {
    return 1;
}

