// The host stand-in for the PS4 SDK's `<np/np_common.h>`: the calls that the
// reconstruction's texts spell (MtNetCore, MtNetMediator), as SDK 2.500's header has
// them (C linkage), with the enum SceNpGamePresenceStatus written out as the
// `unsigned int` under it. A unit declares them itself, from their ELF symbols,
// with the types from DWARF. They have no definition, so a program's link
// traps each by name.
#pragma once

#include <cstdint>

struct SceNpOnlineId;

extern "C" {
int sceNpCheckCallback(void);
int sceNpUnregisterPlusEventCallback(void);
int32_t sceNpGetGamePresenceStatus(SceNpOnlineId* onlineId, unsigned int* status);
}
