// The host stand-in for the PS4 SDK's `<ime_dialog.h>`: the call that the
// recorded texts spell (sKeyboardInterface), as SDK 2.500's header has it (C
// linkage), with the types from DWARF. It has no definition, so a program's link
// traps it by name.
#pragma once

struct SceImeDialogParam;
struct SceImeParamExtended;

extern "C" {
int sceImeDialogInit(const SceImeDialogParam* param, const SceImeParamExtended* extendedParam);
}
