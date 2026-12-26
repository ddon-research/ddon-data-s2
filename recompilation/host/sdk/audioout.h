// The host stand-in for the PS4 SDK's `<audioout.h>`: the one call that the
// reconstruction's texts spell (sSound's start), as SDK 2.500's header has it (C
// linkage). It has no definition, so a program's link traps it by name.
#pragma once

#include <cstdint>

extern "C" {
int32_t sceAudioOutInit(void);
}
