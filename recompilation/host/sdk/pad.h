// The host stand-in for the PS4 SDK's `<pad.h>`: the one call that the reconstruction's
// texts spell (sPad), as SDK 2.500's header has it (C linkage). A unit declares
// it itself, from its ELF symbol, with the types from DWARF. It has no
// definition, so a program's link traps it by name.
#pragma once

#include <cstdint>

struct ScePadVibrationParam;

extern "C" int scePadSetVibration(int32_t handle, const ScePadVibrationParam* pParam);
