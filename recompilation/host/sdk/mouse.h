// The host stand-in for the PS4 SDK's `<mouse.h>`: the three calls that the
// recorded texts spell (sMouse), as SDK 2.500's header has them (C linkage). A
// unit declares them itself, from their ELF symbols, with the types from DWARF.
// They have no definition, so the second link traps each by name.
#pragma once

#include <cstdint>

struct SceMouseData;
struct SceMouseOpenParam;

extern "C" {
int sceMouseInit(void);
int sceMouseOpen(int32_t userId, int32_t type, int32_t index, const SceMouseOpenParam* pParam);
int sceMouseRead(int32_t handle, SceMouseData* pData, int32_t num);
}
