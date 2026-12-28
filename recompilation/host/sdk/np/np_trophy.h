// The host stand-in for the PS4 SDK's `<np/np_trophy.h>`: the calls that the
// reconstruction's texts spell (MtNetAchievement), as SDK 2.500's header has them
// (C linkage), its types written out. They have no definition, so a program's
// link traps each by name.
#pragma once

#include <cstdint>

extern "C" {
int sceNpTrophyCreateHandle(int32_t* handle);
int sceNpTrophyDestroyHandle(int32_t handle);
int sceNpTrophyCreateContext(int32_t* context, int32_t userId, uint32_t serviceLabel,
                             uint64_t options);
int sceNpTrophyDestroyContext(int32_t context);
int sceNpTrophyUnlockTrophy(int32_t context, int32_t handle, int32_t trophyId, int32_t* platinumId);
}
