// The host stand-in for the PS4 SDK's `<video_out.h>`: only what the units
// call (sRender's device reset), spelled as SDK 2.500's header does (C
// linkage). It has no definition, so a program's link traps it by name.
#pragma once

#include <stdint.h>

extern "C" {
int32_t sceVideoOutClose(int32_t handle);
}
