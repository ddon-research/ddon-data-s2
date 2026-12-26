// Reconstructed from the game's DWARF debug information.
#include <new>
#include "dialsel.h"
#include "../../../../slim/slim/wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
extern "C" void TDecoDialogCompo_Delete(TWnd self);
using TDecoDialupSelect = TDecoDialupSelect_;
using slim_int = int;
extern "C" slim_int TDecoDialupSelect_DoModal(TDecoDialupSelect* self);
using TDecoDialupSelect = TDecoDialupSelect_;
extern "C" void TDecoDialupSelect_Finalize(TDecoDialupSelect* self);
using TDecoDialupSelect = TDecoDialupSelect_;
using TWave = TWave_;
using slim_bool = unsigned int;
extern "C" slim_bool TDecoDialupSelect_Initialize(TDecoDialupSelect* self, TWave* in_wave);
using TDecoDialupSelect = TDecoDialupSelect_;
using slim_int = int;
extern "C" slim_int TDecoDialupSelect_SelectedID(TDecoDialupSelect* self);
using TDecoDialupSelect = TDecoDialupSelect_;
using slim_int = int;
extern "C" void TDecoDialupSelect_SetSelectID(TDecoDialupSelect* self, slim_int in_id);

__attribute__((weak)) slim_bool TDecoDialupSelect_Initialize(TDecoDialupSelect* self, TWave* in_wave) {
    DDON_STUB("TDecoDialupSelect_Initialize")
    return {};
}

void TDecoDialupSelect_Finalize(TDecoDialupSelect* self) {
    TDecoDialogCompo_Delete(self->fDialog);
}

__attribute__((weak)) slim_int TDecoDialupSelect_DoModal(TDecoDialupSelect* self) {
    DDON_STUB("TDecoDialupSelect_DoModal")
    return {};
}

__attribute__((weak)) slim_int TDecoDialupSelect_SelectedID(TDecoDialupSelect* self) {
    DDON_STUB("TDecoDialupSelect_SelectedID")
    return {};
}

__attribute__((weak)) void TDecoDialupSelect_SetSelectID(TDecoDialupSelect* self, slim_int in_id) {
    DDON_STUB("TDecoDialupSelect_SetSelectID")
    /* stub */
}

