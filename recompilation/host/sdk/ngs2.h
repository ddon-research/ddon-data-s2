// The host stand-in for the PS4 SDK's `<ngs2.h>`: the calls that the reconstruction's
// texts spell (sSound's voices), as SDK 2.500's `ngs2/ngs2_system.h`
// has it (C linkage), its handle written out as the `uintptr_t` it names. A
// unit declares the calls itself, since the SDK's header gives types that the
// reconstruction takes from DWARF. They have no definition, so a program's link traps
// each by name.
#pragma once

#include <cstddef>
#include <cstdint>

struct SceNgs2VoiceParamHeader;
struct SceNgs2VoiceState;

extern "C" {
int32_t sceNgs2VoiceControl(uintptr_t voiceHandle, const SceNgs2VoiceParamHeader* paramList);
int32_t sceNgs2VoiceGetState(uintptr_t voiceHandle, SceNgs2VoiceState* outState, size_t stateSize);
}
