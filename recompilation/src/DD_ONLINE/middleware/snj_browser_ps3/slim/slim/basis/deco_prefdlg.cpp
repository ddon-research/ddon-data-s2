// Reconstructed from the game's DWARF debug information.
#include <new>
#include "base.h"
#include "../../../sdk/wave/apps/common/prefdlg.h"
#include "../../../sdk/sdk/app/repository.h"
#include "../wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TDecoDialogCompo_Delete(TWnd self);
using TDecoPrefDialog = TDecoPrefDialog_;
using slim_int = int;
extern "C" slim_int TDecoPrefDialog_DoModal(TDecoPrefDialog* self);
using TDecoPrefDialog = TDecoPrefDialog_;
extern "C" void TDecoPrefDialog_Finalize(TDecoPrefDialog* self);
using TDecoPrefDialog = TDecoPrefDialog_;
using TWave = TWave_;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TDecoPrefDialog_Initialize(TDecoPrefDialog* self, TWave* in_wave, slim_int in_rscid);
using TDecoPrefDialog = TDecoPrefDialog_;
extern "C" void TDecoPrefDialog_Load(TDecoPrefDialog* self);
using TDecoPrefDialog = TDecoPrefDialog_;
extern "C" void TDecoPrefDialog_Save(TDecoPrefDialog* self);
using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TRepository = TRepository_;
using slim_bool = unsigned int;
using slim_int = int;
extern "C" slim_bool TDecoPrefDialog_Setup(TDecoPrefDialog* self, TRepository* in_repository, TDecoPrefDialogItem* in_item, slim_int in_itemlen);

using TDecoPrefDialog = TDecoPrefDialog_;
using slim_bool = unsigned int;
static void TDecoPrefDialog_Tidy(TDecoPrefDialog* self, slim_bool in_new) __asm__("TDecoPrefDialog_Tidy");
static __attribute__((used)) void TDecoPrefDialog_Tidy(TDecoPrefDialog* self, slim_bool in_new) {
    if (in_new == 0) {
    }
    self->fRscID = -1;
    self->fRepository = nullptr;
    self->fItems = nullptr;
    self->fItemLen = 0;
    self->fUserData = nullptr;
    self->fDialogWBP = nullptr;
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TWave = TWave_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static TWnd TDecoPrefDialog_DialogNew(TDecoPrefDialog* self, TWave* in_wave, slim_int in_rscid) __asm__("TDecoPrefDialog_DialogNew");
static __attribute__((used)) TWnd TDecoPrefDialog_DialogNew(TDecoPrefDialog* self, TWave* in_wave, slim_int in_rscid) {
    DDON_STUB("TDecoPrefDialog_DialogNew")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
static void TDecoPrefDialog_ItemTidy(TDecoPrefDialog* self, TWnd in_dlg, TDecoPrefDialogItem* in_item, slim_int in_len) __asm__("TDecoPrefDialog_ItemTidy");
static __attribute__((used)) void TDecoPrefDialog_ItemTidy(TDecoPrefDialog* self, TWnd in_dlg, TDecoPrefDialogItem* in_item, slim_int in_len) {
    DDON_STUB("TDecoPrefDialog_ItemTidy")
    /* stub */
}

using TDecoPrefDialog = TDecoPrefDialog_;
using slim_object = void*;
using TWnd = slim_object;
static void TDecoPrefDialog_DialogDelete(TDecoPrefDialog* self, TWnd in_dialog) __asm__("TDecoPrefDialog_DialogDelete");
static __attribute__((used)) void TDecoPrefDialog_DialogDelete(TDecoPrefDialog* self, TWnd in_dialog) {
    TDecoDialogCompo_Delete(in_dialog);
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogListItem = TDecoPrefDialogListItem_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TDecoPrefDialog_ListSetup(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogListItem* in_item, slim_int in_len, slim_bool in_listcompo) __asm__("TDecoPrefDialog_ListSetup");
static __attribute__((used)) slim_bool TDecoPrefDialog_ListSetup(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogListItem* in_item, slim_int in_len, slim_bool in_listcompo) {
    DDON_STUB("TDecoPrefDialog_ListSetup")
    return {};
}

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_int analyze_input_restriction(slim_opaque in_data, TWnd in_wnd) __asm__("analyze_input_restriction");
static __attribute__((used)) slim_int analyze_input_restriction(slim_opaque in_data, TWnd in_wnd) {
    DDON_STUB("analyze_input_restriction")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using slim_bool = unsigned int;
static void TDecoPrefDialog_LoadSaveItem(TDecoPrefDialog* self, slim_bool in_load) __asm__("TDecoPrefDialog_LoadSaveItem");
static __attribute__((used)) void TDecoPrefDialog_LoadSaveItem(TDecoPrefDialog* self, slim_bool in_load) {
    DDON_STUB("TDecoPrefDialog_LoadSaveItem")
    /* stub */
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TRepositoryData = TRepositoryData_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TDecoPrefDialog_ChoiceDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) __asm__("TDecoPrefDialog_ChoiceDDX");
static __attribute__((used)) slim_bool TDecoPrefDialog_ChoiceDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) {
    DDON_STUB("TDecoPrefDialog_ChoiceDDX")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TRepositoryData = TRepositoryData_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TDecoPrefDialog_RadioDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) __asm__("TDecoPrefDialog_RadioDDX");
static __attribute__((used)) slim_bool TDecoPrefDialog_RadioDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) {
    DDON_STUB("TDecoPrefDialog_RadioDDX")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TRepositoryData = TRepositoryData_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TDecoPrefDialog_CheckBoxDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) __asm__("TDecoPrefDialog_CheckBoxDDX");
static __attribute__((used)) slim_bool TDecoPrefDialog_CheckBoxDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) {
    DDON_STUB("TDecoPrefDialog_CheckBoxDDX")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TRepositoryData = TRepositoryData_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TDecoPrefDialog_ListDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) __asm__("TDecoPrefDialog_ListDDX");
static __attribute__((used)) slim_bool TDecoPrefDialog_ListDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) {
    if (in_load != 0) {
    }
    return 0;
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogItem = TDecoPrefDialogItem_;
using TRepositoryData = TRepositoryData_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
static slim_bool TDecoPrefDialog_TextBoxDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) __asm__("TDecoPrefDialog_TextBoxDDX");
static __attribute__((used)) slim_bool TDecoPrefDialog_TextBoxDDX(TDecoPrefDialog* self, TWnd in_wnd, TDecoPrefDialogItem* in_item, TRepositoryData* inout_data, slim_bool in_load) {
    DDON_STUB("TDecoPrefDialog_TextBoxDDX")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogListItem = TDecoPrefDialogListItem_;
using slim_int = int;
static slim_int TDecoPrefDialog_LookupIndex(TDecoPrefDialog* self, slim_int in_data, TDecoPrefDialogListItem* in_item, slim_int in_len) __asm__("TDecoPrefDialog_LookupIndex");
static __attribute__((used)) slim_int TDecoPrefDialog_LookupIndex(TDecoPrefDialog* self, slim_int in_data, TDecoPrefDialogListItem* in_item, slim_int in_len) {
    DDON_STUB("TDecoPrefDialog_LookupIndex")
    return {};
}

using TDecoPrefDialog = TDecoPrefDialog_;
using TDecoPrefDialogListItem = TDecoPrefDialogListItem_;
using slim_int = int;
static slim_int TDecoPrefDialog_LookupValue(TDecoPrefDialog* self, slim_int in_index, TDecoPrefDialogListItem* in_item) __asm__("TDecoPrefDialog_LookupValue");
static __attribute__((used)) slim_int TDecoPrefDialog_LookupValue(TDecoPrefDialog* self, slim_int in_index, TDecoPrefDialogListItem* in_item) {
    return in_item[in_index].fValue;
}

__attribute__((weak)) slim_bool TDecoPrefDialog_Initialize(TDecoPrefDialog* self, TWave* in_wave, slim_int in_rscid) {
    DDON_STUB("TDecoPrefDialog_Initialize")
    return {};
}

__attribute__((weak)) void TDecoPrefDialog_Finalize(TDecoPrefDialog* self) {
    DDON_STUB("TDecoPrefDialog_Finalize")
    /* stub */
}

__attribute__((weak)) slim_bool TDecoPrefDialog_Setup(TDecoPrefDialog* self, TRepository* in_repository, TDecoPrefDialogItem* in_item, slim_int in_itemlen) {
    DDON_STUB("TDecoPrefDialog_Setup")
    return {};
}

__attribute__((weak)) void TDecoPrefDialog_Load(TDecoPrefDialog* self) {
    DDON_STUB("TDecoPrefDialog_Load")
    /* stub */
}

__attribute__((weak)) void TDecoPrefDialog_Save(TDecoPrefDialog* self) {
    DDON_STUB("TDecoPrefDialog_Save")
    /* stub */
}

__attribute__((weak)) slim_int TDecoPrefDialog_DoModal(TDecoPrefDialog* self) {
    DDON_STUB("TDecoPrefDialog_DoModal")
    return {};
}

