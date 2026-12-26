// Reconstructed from the game's DWARF debug information.
#include <new>
#include "base.h"
#include "guibase.h"
#include "../wave/wave.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using slim_object = void*;
using TWnd = slim_object;
using slim_int = int;
extern "C" TWnd DecoDialogCompo_New(slim_int in_rscid, TWnd in_parent);
using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
extern "C" slim_bool TDecoDialogCompo_DefaultWBP(TWnd self, TEvent* in_event);
using slim_object = void*;
using TWnd = slim_object;
extern "C" void TDecoDialogCompo_Delete(TWnd self);

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
using slim_opaque = slim_opaque_*;
static slim_bool TDecoDialogCompo_HandleAction(TWnd self, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) __asm__("TDecoDialogCompo_HandleAction");
static __attribute__((used)) slim_bool TDecoDialogCompo_HandleAction(TWnd self, slim_int in_action, slim_int in_type, slim_opaque in_arg, TEvent* in_event) {
    DDON_STUB("TDecoDialogCompo_HandleAction")
    return {};
}

using TEvent = TEvent_;
using slim_object = void*;
using TWnd = slim_object;
using slim_bool = unsigned int;
using slim_int = int;
static slim_bool TDecoDialogCompo_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) __asm__("TDecoDialogCompo_HandleKeyPress");
static __attribute__((used)) slim_bool TDecoDialogCompo_HandleKeyPress(TWnd self, slim_int in_keycode, slim_int in_keychar, slim_int in_modifiers, TEvent* in_event) {
    DDON_STUB("TDecoDialogCompo_HandleKeyPress")
    return {};
}

__attribute__((weak)) slim_bool TDecoDialogCompo_DefaultWBP(TWnd self, TEvent* in_event) {
    DDON_STUB("TDecoDialogCompo_DefaultWBP")
    return {};
}

__attribute__((weak)) TWnd DecoDialogCompo_New(slim_int in_rscid, TWnd in_parent) {
    DDON_STUB("DecoDialogCompo_New")
    return {};
}

__attribute__((weak)) void TDecoDialogCompo_Delete(TWnd self) {
    DDON_STUB("TDecoDialogCompo_Delete")
    /* stub */
}

