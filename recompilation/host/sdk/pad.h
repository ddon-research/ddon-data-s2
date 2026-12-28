// The host stand-in for the PS4 SDK's `<pad.h>`: the calls that the reconstruction's
// texts spell (sPad, sUserManager), as SDK 2.500's header has them (C linkage). A
// unit declares them itself, from their ELF symbols, with the types from DWARF.
// They have no definition, so a program's link traps each by name.
#pragma once

#include <cstdint>

struct ScePadVibrationParam;

extern "C" {
int scePadClose(int32_t handle);
int scePadSetVibration(int32_t handle, const ScePadVibrationParam* pParam);
}
